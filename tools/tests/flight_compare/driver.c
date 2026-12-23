/*
 * flight_compare/driver.c - two builds of the game's own code side by side:
 * the same RAM image, the same buttons, picture by picture, and everything
 * each would draw compared in order (flight_compare.py builds and runs it).
 *
 * A picture is what the renderer would see: polygons, rectangles, lines,
 * copies and uploads with their words, the drawing state each one meets, and
 * for polygons the sub-pixel fractions and depths found for their corners.
 * How it got there is each build's own affair: builds from before the
 * picture's tables (runtime/src/gpu/draw_tables.c, which is compiled in here)
 * order packets in guest RAM, and their way is walked.
 *
 *   driver A.so B.so pictures NATIVE FAST COUNT SEED image...
 *   driver A.so B.so units    NATIVE FAST COUNT SEED image
 *
 * NATIVE 1: terrain and models leave the packets' way (they are drawn
 * by the renderer's native paths and not compared). FAST 1: the native
 * build's projection notes. FUZZ=1 in the environment changes the mission's
 * sky, weather and effects at random (SKY=1..4: that kind).
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ac3/gs_rec.h"
#include "ac3/types.h"
#include "core/state.h"
#include "platform/machine.h"

enum { RAM = 0x200000, MAX_PRIMS = 60000 };
typedef enum { P_POLY = 1, P_RECT, P_LINE, P_COPY, P_UPLOAD, P_FILL } Class;
static const char *const class_name[] = { "?", "polygon", "rectangle", "line", "copy", "upload", "fill" };

typedef struct {
    u32 cls, n, w[14];          /* its words, those that matter */
    u32 state[6];               /* the drawing registers it meets */
    u32 from;                   /* the packet's address, or 0x1000000 + the record's number */
    int found, zmax, z[4];      /* gte_poly_notes*: what the renderer finds for its corners */
    u8 fx[4], fy[4];
} Prim;

typedef struct {
    void *lib;
    const char *name;
    u8 *ram, *scratch;
    struct ac3_state *ac3;
    struct psx_machine *machine;
    bool (*phase_run)(u32);
    u32 (*frame_begin)(void), (*main_loop_step)(u32);
    void (*machine_init)(void);
    int (*notes)(u32, const u32 *, int, int *, int *, int *, int *);
    int (*notes_given)(int, const u8 *, const u16 *, const u32 *, int, int *, int *, int *, int *);
    void (*next_picture)(void), (*notes_clear)(void);
    int list;                   /* it has the picture's tables; else ordering tables in guest RAM */
    Prim *prim;
    int n;
    u32 state[6];
} Game;
static Game game[2], *cur;
static int s_fast;
static u32 s_raw;               /* links written into a table the list stands for */
static u32 s_outside;           /* accesses outside RAM and the scratchpad */

static u32 rd(const Game *g, u32 a) { u32 v; memcpy(&v, g->ram + (a & 0x1FFFFC), 4); return v; }
static void wr(Game *g, u32 a, u32 v) { memcpy(g->ram + (a & 0x1FFFFC), &v, 4); }
static void die(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt); vprintf(fmt, ap); va_end(ap);
    printf("\n"); fflush(stdout);
    exit(2);
}

/* ---- what the game's code expects of its host ---- */
int g_draw_list, g_ordered_queue;       /* (builds with both ways: 0, guest RAM) */
int g_native_links, g_flight_links;     /* (builds before the draw list) */
u32 mem_slow_read(u32 a, u32 n) { (void)a; (void)n; ++s_outside; return 0; }
void mem_slow_write(u32 a, u32 v, u32 n) { (void)a; (void)v; (void)n; ++s_outside; }
void rt_log(const char *fmt, ...)
{
    static int told;
    if (strncmp(fmt, "draw ", 5) || told++ > 16) return;
    va_list ap;
    va_start(ap, fmt); printf("%s: ", cur->name); vprintf(fmt, ap); va_end(ap);
}

/* ---- the picture's tables: the renderer's own, one set for each game ---- */
#define g_ram (cur->ram)
#define s_dl (*dl_now)
#define s_gr (*gr_now)
#define s_grw (*grw_now)
#define display_picture_begin tables_begin
#define draw_table_open tables_open
#define draw_world_open tables_world
#define display_link_records tables_records
#define display_link_table tables_table
#define display_link_chain tables_chain
#include "../../../runtime/src/gpu/draw_tables.c"
#undef s_dl
#undef s_gr
#undef s_grw
#undef display_picture_begin
#undef draw_table_open
#undef draw_world_open
#undef display_link_records
#undef display_link_table
#undef display_link_chain
static struct { void *dl, *gr, *grw; uint32_t pos, words; } s_set[2];
static u32 peak_items, peak_recs, peak_words;
static void game_is(int k)
{
    if (cur) { s_set[cur - game].pos = s_gr_pos; s_set[cur - game].words = s_grw_pos; }
    else for (int i = 0; i < 2; ++i) {
        s_set[i].dl = calloc(1, sizeof *dl_now); s_set[i].gr = calloc(1, sizeof *gr_now); s_set[i].grw = calloc(1, sizeof *grw_now);
    }
    cur = &game[k];
    dl_now = s_set[k].dl; gr_now = s_set[k].gr; grw_now = s_set[k].grw;
    s_gr_pos = s_set[k].pos; s_grw_pos = s_set[k].words;
}
/* nothing may be written where a table is named: its links would be lost.
 * (B is built with AC3_WATCH_TABLES: core/mem.h asks here at every store) */
int g_ot_watch = 1;
void ot_watch_write(uint32_t addr, uint32_t value)
{
    u32 e;
    if (!cur->list || dl_find(addr & 0xFFFFFF, &e) < 0) return;
    Dl_info at = { 0 };
    dladdr(__builtin_return_address(0), &at);
    if (s_raw++ < 16) printf("%s: %s writes %08X into the table entry %06X\n", cur->name, at.dli_sname ? at.dli_sname : "?", value, addr & 0xFFFFFF);
}
enum { UNTOUCHED = 0xDEADBEEFu };
static void mark(u32 addr, u32 n) { for (u32 i = 0; i < n; ++i) wr(cur, addr + 4 * i, UNTOUCHED); }
static void check(u32 addr, u32 n)
{
    for (u32 i = 0; i < n; ++i)
        if (rd(cur, addr + 4 * i) != UNTOUCHED && s_raw++ < 16) printf("%s: %08X in guest RAM at entry %u of the table %06X\n", cur->name, rd(cur, addr + 4 * i), i, addr);
}
void display_picture_begin(void) { tables_begin(); }
void draw_table_open(uint32_t addr, uint32_t n) { tables_open(addr, n); mark(addr, n); }
void draw_world_open(uint32_t addr) { tables_world(addr); mark(addr, DL_WORLD); }
int display_link_records(uint32_t node, uint32_t start)
{
    if (!cur->list) return 0;
    for (u32 i = start; i < s_gr_pos; ++i) if ((*gr_now)[i].kind == 0) die("%s: a record without a kind", cur->name);
    return tables_records(node, start);
}
int display_link_table(uint32_t node, uint32_t addr) { return cur->list && tables_table(node, addr); }
int display_link_chain(uint32_t node, uint32_t first, uint32_t last) { return cur->list && tables_chain(node, first, last); }
/* (builds with both ways) */
int display_list_open(uint32_t ot) { (void)ot; return 1; }
int display_table_open(uint32_t addr) { (void)addr; return 0; }
int display_table_link(uint32_t node, uint32_t addr) { (void)node; (void)addr; return 0; }

/* ---- a picture as primitives ---- */
static Prim *add(Class cls, u32 from)
{
    if (cur->n == MAX_PRIMS) die("too many primitives");
    Prim *p = &cur->prim[cur->n++];
    memset(p, 0, sizeof *p);
    p->cls = cls; p->from = from;
    memcpy(p->state, cur->state, sizeof p->state);
    return p;
}
static void push(Prim *p, u32 w) { p->w[p->n++] = w; }

/* cmd: the guest address of a packet's command word, 0 for a record */
static void draw(const GsRec *r, u32 from, u32 cmd)
{
    static const u32 used[6] = { 0x3FFF, 0xFFFFF, 0xFFFFF, 0xFFFFF, 0x3FFFFF, 3 };
    Prim *p;
    switch (r->kind) {
    case GR_STATE:
        if (r->state.reg <= GS_DRAW_MASK) cur->state[r->state.reg] = r->state.value & used[r->state.reg];
        return;
    case GR_DOTS: {
        const uint32_t *w = gr_words_at(r->dots.at, 2 * r->dots.n);
        for (u32 i = 0; i < r->dots.n; ++i, w += 2) { p = add(P_RECT, from); push(p, w[0]); push(p, w[1]); }
        return;
    }
    case GR_POLY: {
        GsPoly q = r->poly;
        if ((q.op & 4) && ((q.tpage >> 7) & 3) >= 2) q.clut = 0;             /* (15-bit texels: no palette, its word is whatever was there) */
        p = add(P_POLY, from);
        p->n = (u32)gs_poly_words(&q, p->w);
        if (q.op & 4) cur->state[0] = (cur->state[0] & ~0x9FFu) | (q.tpage & 0x9FF);
        if (!s_fast) return;
        int fx[4] = { 0 }, fy[4] = { 0 };
        p->found = 0x3F0 & (!cmd && q.notes ? cur->notes_given(q.notes, q.frac, q.z, q.xy, q.n, fx, fy, &p->zmax, p->z)
                                            : cur->notes(cmd, q.xy, q.n, fx, fy, &p->zmax, p->z));
        for (int i = 0; i < 4; ++i) { p->fx[i] = (u8)fx[i]; p->fy[i] = (u8)fy[i]; }
        return;
    }
    case GR_RECT: {
        GsRect q = r->rect;
        if (((cur->state[0] >> 7) & 3) >= 2) q.clut = 0;
        p = add(P_RECT, from);
        p->n = (u32)gs_rect_words(&q, p->w);
        return;
    }
    case GR_LINE:
        p = add(P_LINE, from);
        push(p, (u32)r->line.op << 24 | r->line.rgb[0]); push(p, r->line.xy[0]);
        push(p, r->line.rgb[(r->line.op & 0x10) != 0]); push(p, r->line.xy[1]);
        return;
    case GR_COPY:
        if (r->transfer.source == r->transfer.dest) return;                  /* (the game's way to wait for the GPU) */
        p = add(P_COPY, from); push(p, r->transfer.source); push(p, r->transfer.dest); push(p, r->transfer.size); return;
    case GR_FILL: p = add(P_FILL, from); push(p, r->transfer.color); push(p, r->transfer.dest); push(p, r->transfer.size); return;
    case GR_UPLOAD: {
        const u32 texels = gs_upload_pixels(r->transfer.size), n = (texels + 1) / 2;
        const uint32_t *w = gr_words_at(r->transfer.at, n);
        u32 sum = 0;
        for (u32 i = 0; i < n; ++i) sum = sum * 31 + ((texels & 1) && i == n - 1 ? w[i] & 0xFFFF : w[i]);
        p = add(P_UPLOAD, from); push(p, r->transfer.dest); push(p, r->transfer.size); push(p, sum);
        return;
    }
    default: die("a record of kind %d", r->kind);
    }
}
/* the commands of the packet at a, n words */
static void draw_packet(u32 a, u32 n)
{
    uint32_t w[256];
    memcpy(w, cur->ram + (a & 0x1FFFFC) + 4, 4 * n);
    for (u32 i = 0; i < n; ) {
        const u32 op = w[i] >> 24, cmd = (a & 0xFFFFFF) + 4 + 4 * i;
        GsRec r;
        memset(&r, 0, sizeof r);
        if (op >= 0x40 && op < 0x60) {                  /* a line, or several: each its own record */
            u32 c = w[i++] & 0xFFFFFF, xy = w[i++];
            do {
                if ((op & 8) && (w[i] & 0xF000F000u) == 0x50005000u) { ++i; break; }
                r.kind = GR_LINE; r.line.op = (u8)(op & ~12u);   /* (its texture bit means nothing) */
                r.line.rgb[0] = c; r.line.xy[0] = xy;
                if (op & 0x10) c = w[i++] & 0xFFFFFF;
                xy = w[i++];
                r.line.rgb[1] = c; r.line.xy[1] = xy;
                draw(&r, a, 0);
            } while ((op & 8) && i < n);
        } else if (gs_rec_from_words(&r, w + i)) {
            const u32 textured = (op >> 2) & 1, corners = op & 8 ? 4 : 3;
            draw(&r, a, cmd);
            i += r.kind == GR_STATE ? 1 : r.kind == GR_RECT ? 2 + textured + !(op & 0x18)
                                        : corners * (1 + textured) + (op & 0x10 ? corners : 1);
        } else if (op == 0x02) {
            r.kind = GR_FILL; r.transfer = (GsTransfer){ .color = w[i] & 0xFFFFFF, .dest = w[i + 1], .size = w[i + 2] };
            draw(&r, a, 0); i += 3;
        } else if (op == 0x80) {
            r.kind = GR_COPY; r.transfer = (GsTransfer){ .source = w[i + 1], .dest = w[i + 2], .size = w[i + 3] };
            draw(&r, a, 0); i += 4;
        } else if (op == 0xA0) {
            const u32 k = (gs_upload_pixels(w[i + 2]) + 1) / 2;
            uint32_t at;
            memcpy(gr_words(k, &at), w + i + 3, 4 * k);
            r.kind = GR_UPLOAD; r.transfer = (GsTransfer){ .dest = w[i + 1], .size = w[i + 2], .at = at };
            draw(&r, a, 0); i += 3 + k;
        } else ++i;                                     /* (a no-op) */
    }
}
static void draw_table(int t, u32 from);
static void draw_items(u32 first)
{
    for (u32 i = first; i; i = dl_now->item[i - 1].next) {
        const DrawItem *t = &dl_now->item[i - 1];
        if (t->kind == DI_RECORDS) for (u32 k = 0; k < t->count; ++k) draw(&(*gr_now)[t->a + k], 0x1000000 + t->a + k, 0);
        else if (t->kind == DI_TABLE) draw_table(t->count, t->a);
        else {
            u32 p = t->a, e;
            for (int guard = 0; ; ++guard) {
                const int in = dl_find(p, &e);
                if (in >= 0) { draw_table(in, e); break; }
                const u32 tag = rd(cur, p);
                if (guard > 5000) die("%s: a chain without an end at %06X", cur->name, t->a);
                draw_packet(p, tag >> 24);
                if (tag & 0x800000) break;
                p = tag & 0xFFFFFF;
            }
        }
    }
}
static void draw_table(int t, u32 from)
{
    const u32 addr = t < DL_TABLES ? dl_now->table[t].addr : dl_now->ot, n = t < DL_TABLES ? dl_now->table[t].n : DL_WORLD;
    uint16_t *head = t < DL_TABLES ? &dl_now->head[dl_now->table[t].at] : dl_now->world;
    check(addr, n);
    for (int e = (int)from; e >= 0; --e) {
        const u32 first = head[e];
        head[e] = 0;
        draw_items(first);
    }
}
void dev_gpu_draw_table(u32 at)
{
    u32 e;
    const int t = dl_find(at & 0xFFFFFF, &e);
    memset(cur->state, 0, sizeof cur->state);
    if (t < 0) { printf("%s: no table at %08X\n", cur->name, at); ++s_raw; return; }
    draw_table(t, e);
    if (dl_now->n > peak_items) peak_items = dl_now->n;
    if (s_gr_pos > peak_recs) peak_recs = s_gr_pos;
    if (s_grw_pos > peak_words) peak_words = s_grw_pos;
}
/* an ordering table in guest RAM */
void dev_gpu_draw_otag(u32 ot)
{
    u32 a = ot & 0xFFFFFF;
    memset(cur->state, 0, sizeof cur->state);
    for (int guard = 0; ; ++guard) {
        if (guard > 200000) { printf("%s: an ordering table without an end, from %06X\n", cur->name, ot); raise(SIGSEGV); }
        const u32 tag = rd(cur, a);
        draw_packet(a, tag >> 24);
        if (getenv("ALL") && guard < 700) printf("  walk %06X: %08X\n", a, tag);
        if (tag & 0x800000) return;
        a = tag & 0xFFFFFF;
    }
}

static bool same(const Prim *a, const Prim *b)
{
    return a->cls == b->cls && a->n == b->n && !memcmp(a->w, b->w, 4 * a->n) && !memcmp(a->state, b->state, sizeof a->state) &&
           a->found == b->found && a->zmax == b->zmax && !memcmp(a->z, b->z, sizeof a->z) &&
           !memcmp(a->fx, b->fx, 4) && !memcmp(a->fy, b->fy, 4);
}
static void show(const char *who, const Prim *p)
{
    printf("  %s %s from %07X:", who, class_name[p->cls], p->from);
    for (u32 i = 0; i < p->n; ++i) printf(" %08X", p->w[i]);
    printf("  state");
    for (int i = 0; i < 6; ++i) printf(" %X", p->state[i]);
    if (s_fast && p->cls == P_POLY) {
        printf("  found %X zmax %d:", p->found, p->zmax);
        for (int i = 0; i < 4; ++i) printf(" %d,%X%X", p->z[i], p->fx[i], p->fy[i]);
    }
    printf("\n");
}
/* the first primitive that differs, or -1 */
static int first_difference(void)
{
    int i = 0;
    while (i < game[0].n && i < game[1].n && same(&game[0].prim[i], &game[1].prim[i])) ++i;
    return i < game[0].n || i < game[1].n ? i : -1;
}
static void show_difference(int at)
{
    printf("  %d and %d primitives, the first difference at %d\n", game[0].n, game[1].n, at);
    if (at < game[0].n) show("A", &game[0].prim[at]);
    if (at < game[1].n) show("B", &game[1].prim[at]);
    if (getenv("ALL")) for (int k = 0; k < 2; ++k) for (int i = 0; i < game[k].n; ++i) show(game[k].name, &game[k].prim[i]);
}

static void *sym(Game *g, const char *name)
{
    void *p = dlsym(g->lib, name);
    if (!p) die("%s has no %s", g->name, name);
    return p;
}
static sigjmp_buf s_crash;
static int s_signal;
static void on_signal(int s) { s_signal = s; siglongjmp(s_crash, 1); }

static u32 s_seed;
static u32 rnd(void) { s_seed = s_seed * 1103515245u + 12345u; return s_seed >> 16; }
static s32 between(s32 lo, s32 hi) { const u64 r = (u64)rnd() << 16 | rnd(); return lo + (s32)(r % (u32)(hi - lo + 1)); }

#include "pictures.h"
#include "units.h"

int main(int argc, char **argv)
{
    if (argc < 9) die("usage: driver A.so B.so pictures|units NATIVE FAST COUNT SEED image...");
    const int native = atoi(argv[4]), count = atoi(argv[6]);
    const u32 seed = (u32)atoi(argv[7]);
    s_fast = atoi(argv[5]);
    signal(SIGSEGV, on_signal); signal(SIGFPE, on_signal);
    for (int k = 0; k < 2; ++k) {
        Game *g = &game[k];
        g->name = k ? "B" : "A";
        g->lib = dlopen(argv[1 + k], RTLD_NOW | RTLD_LOCAL);
        if (!g->lib) die("%s", dlerror());
        g->list = !dlsym(g->lib, "gpu_clear_otag_r");
        g->ram = calloc(1, RAM + 4096); g->scratch = calloc(1, 4096); g->prim = malloc(sizeof(Prim) * MAX_PRIMS);
        *(u8 **)sym(g, "g_mem_ram") = g->ram;
        *(u8 **)sym(g, "g_mem_scratch") = g->scratch;
        g->ac3 = sym(g, "g_ac3"); g->machine = sym(g, "g_psx"); g->machine_init = sym(g, "psx_machine_init");
        g->phase_run = sym(g, "phase_run"); g->frame_begin = sym(g, "frame_begin"); g->main_loop_step = sym(g, "main_loop_step");
        g->notes = sym(g, "gte_poly_notes"); g->notes_given = sym(g, "gte_poly_notes_given");
        g->next_picture = sym(g, "gte_subpixel_frame"); g->notes_clear = sym(g, "gte_notes_clear");
        *(int *)sym(g, "gte_fast_on") = *(int *)sym(g, "gte_subpixel_on") = *(int *)sym(g, "gte_note_on") = s_fast;
        *(int *)sym(g, "g_native_polys") = native;
        /* (clouds, flecks and rain by the GTE, which is what can be compared to
         * the bit: as world quads their corners lie up to an eighth of a pixel
         * beside its own, whose division has 16 bits) */
        int *quads = dlsym(g->lib, "g_world_quads_on");
        if (quads) *quads = 0;
    }
    const int bad = strcmp(argv[3], "units") ? pictures(count, seed, argc - 8, argv + 8) : units_all(count, argv[8]);
    if (s_outside) printf("%u accesses outside RAM\n", s_outside);
    return bad || s_raw ? 1 : 0;
}
