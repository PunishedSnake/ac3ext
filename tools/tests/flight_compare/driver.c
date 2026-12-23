/*
 * flight_compare/driver.c - two builds of the game's own code side by side:
 * the same RAM image, the same buttons, picture by picture, and everything
 * each would draw compared in order (flight_compare.py builds and runs it).
 *
 * A picture is what the renderer would see: polygons, rectangles, lines,
 * copies and uploads with their words, the drawing state each one meets, and
 * for polygons the sub-pixel fractions and depths found for their corners.
 * How it got there is each build's own affair: packets in an ordering table
 * in guest RAM, or draw records in the picture's draw list (a plain model of
 * runtime/src/gpu/draw_list.c is below; the real one is checked against the
 * table by tools/tests/render_list.c).
 *
 *   driver A.so B.so pictures LIST NATIVE FAST COUNT SEED image...
 *   driver A.so B.so units    LIST NATIVE FAST COUNT SEED image
 *
 * LIST 1: B's flight goes through the draw list, 0: through guest RAM as
 * A's. NATIVE 1: terrain and models leave the packets' way (they are drawn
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
    int list;                   /* its flight goes through the draw list */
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
int g_draw_list, g_ordered_queue;
int g_native_links, g_flight_links;     /* (builds before the draw list) */
u32 mem_slow_read(u32 a, u32 n) { (void)a; (void)n; ++s_outside; return 0; }
void mem_slow_write(u32 a, u32 v, u32 n) { (void)a; (void)v; (void)n; ++s_outside; }
void rt_log(const char *fmt, ...) { (void)fmt; }

/* ---- the draw list, plainly ---- */
enum { ITEMS = 8192, RECORDS = 16384, WORDS = 65536, TABLES = 64 };
typedef struct { int next, kind; u32 a, n; } Item;
static struct {
    u32 ot, table_at[TABLES];
    int open, built, items, tables, head[4096], table[TABLES][39];
    Item item[ITEMS];
} list;
static GsRec s_rec[RECORDS];
static uint32_t s_word[WORDS], s_recs, s_words;
static u32 peak_items, peak_recs, peak_words;
GsRec *gr_add(void)
{
    if (s_recs == RECORDS) die("too many records");
    GsRec *r = &s_rec[s_recs++];
    if (s_recs > peak_recs) peak_recs = s_recs;
    return memset(r, 0xCD, sizeof *r);          /* (what a producer forgets shows) */
}
uint32_t gr_pos(void) { return s_recs; }
GsRec *gr_at(uint32_t n) { return &s_rec[n]; }
void gr_drop(uint32_t n) { s_recs = n; if (!n) s_words = 0; }
uint32_t *gr_words(uint32_t n, uint32_t *at)
{
    if (s_words + n > WORDS) die("too many words");
    *at = s_words;
    s_words += n;
    if (s_words > peak_words) peak_words = s_words;
    return &s_word[*at];
}
const uint32_t *gr_words_at(uint32_t at, uint32_t n) { return at + n <= WORDS ? &s_word[at] : NULL; }
int display_list_open(uint32_t ot)
{
    if (!g_draw_list) return 1;
    list.ot = ot & 0xFFFFFF;
    list.items = list.tables = 0;
    memset(list.head, 0, sizeof list.head);
    list.open = list.built = 1;
    gr_drop(0);
    return 1;
}
void display_list_close(void) { list.open = 0; }
static int *node_head(u32 node)
{
    u32 o = (node & 0xFFFFFF) - list.ot;
    if (o < 4 * 4096) return &list.head[o >> 2];
    for (int t = list.tables; t-- > 0; ) {
        o = (node & 0xFFFFFF) - list.table_at[t];
        if (o < 4 * 39) return &list.table[t][o >> 2];
    }
    return NULL;
}
static int add_item(u32 node, int kind, u32 a, u32 n)
{
    int *h = list.open && cur->list ? node_head(node) : NULL;
    if (!h) return 0;
    if (list.items == ITEMS) die("too many items");
    list.item[list.items] = (Item){ *h, kind, a, n };
    *h = ++list.items;
    if ((u32)list.items > peak_items) peak_items = (u32)list.items;
    return 1;
}
int display_link_records(uint32_t node, uint32_t start) { return add_item(node, 0, start, s_recs - start); }
int display_link_chain(uint32_t node, uint32_t first, uint32_t last)
{
    if (!add_item(node, 1, first & 0xFFFFFF, 0)) return 0;
    wr(cur, last, rd(cur, last) | 0xFFFFFF);
    return 1;
}
int display_table_open(uint32_t addr)
{
    if (!list.open || !cur->list || list.tables == TABLES) return 0;
    memset(list.table[list.tables], 0, sizeof list.table[0]);
    list.table_at[list.tables++] = addr & 0xFFFFFF;
    return 1;
}
int display_table_link(uint32_t node, uint32_t addr)
{
    for (int t = list.tables; list.open && t-- > 0; )
        if (list.table_at[t] == (addr & 0xFFFFFF)) return add_item(node, 2, (u32)t, 0);
    return 0;
}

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
    case GR_COPY: p = add(P_COPY, from); push(p, r->transfer.source); push(p, r->transfer.dest); push(p, r->transfer.size); return;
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
static void draw_items(int first)
{
    for (int i = first; i; i = list.item[i - 1].next) {
        const Item *t = &list.item[i - 1];
        if (t->kind == 0) for (u32 k = 0; k < t->n; ++k) draw(&s_rec[t->a + k], 0x1000000 + t->a + k, 0);
        else if (t->kind == 1) {
            u32 p = t->a;
            for (int guard = 0; ; ++guard) {
                const u32 tag = rd(cur, p);
                if (guard > 5000) die("%s: a chain without an end at %06X", cur->name, t->a);
                draw_packet(p, tag >> 24);
                if (tag & 0x800000) break;
                p = tag & 0xFFFFFF;
            }
        } else for (int k = 38; k >= 0; --k) draw_items(list.table[t->a][k]);
    }
}
void dev_gpu_draw_otag(u32 ot)
{
    u32 a = ot & 0xFFFFFF;
    memset(cur->state, 0, sizeof cur->state);
    for (int guard = 0; ; ++guard) {
        if (guard > 200000) die("%s: an ordering table without an end, from %06X", cur->name, ot);
        if (cur->list && list.built && a == list.ot + 4 * 4095) {
            for (int e = 4095; e >= 0; --e) {
                if (e && rd(cur, list.ot + 4 * (u32)e) != list.ot + 4 * ((u32)e - 1)) {
                    if (s_raw++ < 16) printf("%s: a link written into guest RAM at entry %d\n", cur->name, e);
                }
                draw_items(list.head[e]);
            }
            list.built = list.open = 0;
            gr_drop(0);
            a = list.ot;
        }
        const u32 tag = rd(cur, a);
        draw_packet(a, tag >> 24);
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
    if (argc < 10) die("usage: driver A.so B.so pictures|units LIST NATIVE FAST COUNT SEED image...");
    const int with_list = atoi(argv[4]), native = atoi(argv[5]), count = atoi(argv[7]);
    const u32 seed = (u32)atoi(argv[8]);
    s_fast = atoi(argv[6]);
    signal(SIGSEGV, on_signal); signal(SIGFPE, on_signal);
    for (int k = 0; k < 2; ++k) {
        Game *g = &game[k];
        g->name = k ? "B" : "A";
        g->list = k && with_list;
        g->lib = dlopen(argv[1 + k], RTLD_NOW | RTLD_LOCAL);
        if (!g->lib) die("%s", dlerror());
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
    const int bad = strcmp(argv[3], "units") ? pictures(count, seed, argc - 9, argv + 9) : units_all(count, argv[9]);
    if (s_outside) printf("%u accesses outside RAM\n", s_outside);
    return bad || s_raw ? 1 : 0;
}
