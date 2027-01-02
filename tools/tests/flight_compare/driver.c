/*
 * flight_compare/driver.c - two builds of the game's own code side by side:
 * the same RAM image, the same buttons, picture by picture, and everything
 * each would draw compared in order (flight_compare.py builds and runs it).
 *
 * A picture is what the renderer would see: polygons, rectangles, lines,
 * copies and uploads with their words, the drawing state each one meets, and
 * for polygons the sub-pixel fractions and depths found for their corners.
 * The picture's tables are the renderer's own (runtime/src/gpu/draw_tables.c,
 * compiled in here). Revisions before c322d97 are for that revision's copy
 * of this tool; c322d97 itself still had the PS1's coprocessor, whose
 * renderer looked for corners by their pixel (Game.notes_given).
 *
 *   driver A.so B.so pictures COUNT SEED image...
 *   driver A.so B.so units    COUNT SEED image
 *
 * FUZZ=1 in the environment changes the mission's sky, weather and effects
 * at random (SKY=1..4: that kind).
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
#include "ac3/far_vu.h"
#include "ac3/gs_rec.h"
#include "ac3/types.h"
#include "core/state.h"
#include "platform/machine.h"

enum { RAM = 0x200000, MAX_PRIMS = 60000 };
typedef enum { P_POLY = 1, P_RECT, P_LINE, P_COPY, P_UPLOAD, P_FILL, P_TILE } Class;
static const char *const class_name[] = { "?", "polygon", "rectangle", "line", "copy", "upload", "fill", "ground tile" };

typedef struct {
    u32 cls, n, w[14];          /* its words, those that matter */
    u32 state[6];               /* the drawing registers it meets */
    u32 from;                   /* the record's number */
    int fine, z[4];             /* its corners: have they their place in the pixel, and what depths (-1: none) */
    u8 fx[4], fy[4];
} Prim;

typedef struct {
    void *lib;
    const char *name;
    u8 *ram, *scratch;
    struct ac3_state *ac3;
    struct psx_machine *machine;
    bool (*phase_run)(u32);
    int scaled;                 /* its models' polygons say how much larger their depths are */
    u32 (*frame_begin)(void), (*main_loop_step)(u32);
    void (*machine_init)(void);
    /* until c322d97 the renderer looked for what a producer did not say of a
     * corner by its pixel; the two functions of such a build, or NULL */
    int (*notes_given)(int, const u8 *, const u16 *, const u32 *, int, int *, int *, int *, int *);
    void (*next_picture)(void);
    Prim *prim;
    int n;
    u32 state[6];
} Game;
static Game game[2], *cur;
static bool s_between;          /* B with FRAME RATE 60 */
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
#include "../../../runtime/src/gpu/draw_tables.c"
#undef s_dl
#undef s_gr
#undef s_grw
#undef display_picture_begin
#undef draw_table_open
#undef draw_world_open
#undef display_link_records
#undef display_link_table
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
    if (dl_find(addr & 0xFFFFFF, &e) < 0) return;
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
    for (u32 i = start; i < s_gr_pos; ++i) if ((*gr_now)[i].kind == 0) die("%s: a record without a kind", cur->name);
    return tables_records(node, start);
}
int display_link_table(uint32_t node, uint32_t addr) { return tables_table(node, addr); }
/* the terrain's and the models' polygons, which the renderer keeps beside
 * the list: here records like the others, at their entry */
/* a depth in the terrain's scale (compared so: until 8178af6 the producers
 * brought models' depths down to it themselves) */
static u16 plain_depth(u16 z, u32 zs) { const u32 d = (u32)z >> (zs & 15); return (u16)(z && !d ? 1 : d); }
static void native_poly(u32 node, const u32 *words, u32 n, const u16 *frac, const u16 *z, u32 zs)
{
    const u32 run = s_gr_pos;
    GsRec *r = gr_add();
    (void)n;
    if (!gs_rec_from_words(r, words)) die("%s: a native polygon %08X", cur->name, words[0]);
    int fine = 1;
    for (int i = 0; i < r->poly.n; ++i) { fine &= frac[i] >> 8; r->poly.frac[i] = (u8)frac[i]; r->poly.z[i] = z ? plain_depth(z[i], cur->scaled ? zs : 0) : 0; }
    r->poly.notes = (u8)(cur->notes_given ? (fine ? 4 : 0) | (z ? 1 : 0) : (fine ? NOTE_FRACTIONS : 0) | (z ? NOTE_DEPTHS : 0));
    if (!tables_records(node, run)) die("%s: a native polygon at no table's entry %06X", cur->name, node);
}
void display_native_poly(u32 ot, u32 slot, const u32 *words, u32 n, const u16 *frac, const u16 *z, u32 zs)     /* (until 8178af6: six arguments) */
{ native_poly(ot + 4 * slot, words, n, frac, z, zs); }
void display_native_local(u32 ot, u32 slot, u32 node, const u32 *words, u32 n, const u16 *frac, const u16 *z, u32 zs)
{ (void)ot; (void)slot; native_poly(node, words, n, frac, z, zs); }
static Prim *add(Class cls, u32 from);
static void push(Prim *p, u32 w);
/* the ground's tiles, as VU1 gets them: how many, of what, where, in which order */
static u32 words_sum(const void *at, u32 n) { u32 sum = n; for (u32 i = 0; i < n; ++i) sum = sum * 31 + ((const u32 *)at)[i]; return sum; }
static void tiles(const FarVuFrame *f, const FarVuTile *t, const u16 *slots, u32 n)
{
    if (!n) return;
    Prim *p = add(P_TILE, n);
    push(p, words_sum(f, offsetof(FarVuFrame, mat_key) / 4)); push(p, words_sum(f->mat_key, FAR_VU_MATS)); push(p, f->fog); push(p, f->fogcol);
    for (u32 i = 0; i < n; ++i, ++t) {
        p = add(P_TILE, i);
        push(p, slots ? slots[i] : 0);
        for (int k = 0; k < 3; ++k) { u32 o; memcpy(&o, &t->o[k], 4); push(p, o); }
        push(p, t->nq | (u32)t->nv << 16); push(p, t->fade | t->clip << 8 | t->table << 16 | t->local_mats << 24);
        push(p, words_sum(t->quads, FAR_VU_QUAD_WORDS * t->nq));
    }
}
/* (no pool: blocks from the heap, never given back; weak, for revisions that bring their own) */
#include "ac3/emotion_pool.h"
__attribute__((weak)) EpStats ep_stats;
__attribute__((weak)) int ep_group(EpHandle *h, void **parts, const uint32_t *sizes, unsigned count, unsigned tag)
{
    (void)tag;
    for (unsigned i = 0; i < count; ++i) { parts[i] = calloc(1, sizes[i]); h[i] = 1; }
    return 1;
}
__attribute__((weak)) void ep_group_release(EpHandle *h, unsigned count) { memset(h, 0, count * sizeof *h); }
__attribute__((weak)) u32 display_spare(u32 steady, u32 least, u32 most) { (void)least; (void)most; return steady; }   /* (no time to spare: the same work in both) */
static struct { void *at; uint32_t bytes; } s_owned[32];
__attribute__((weak)) void *ep_open(EpHandle *owner, unsigned tag, uint32_t bytes)
{
    (void)tag;
    for (u32 i = 1; i < 32; ++i) if (!s_owned[i].at) { s_owned[i].at = calloc(1, bytes); s_owned[i].bytes = bytes; *owner = i; return s_owned[i].at; }
    return NULL;
}
__attribute__((weak)) void *ep_pin(EpHandle owner) { return s_owned[owner].at; }
__attribute__((weak)) int ep_unpin(EpHandle owner) { (void)owner; return 1; }
__attribute__((weak)) int ep_release(EpHandle *owner) { free(s_owned[*owner].at); s_owned[*owner].at = NULL; *owner = 0; return 1; }
static struct { FarVuTile t[1024]; u16 slot[1024]; u32 n; } s_last;
void display_near_vu(u32 at, const FarVuFrame *f, const FarVuTile *t, const u16 *slots, u32 n)
{
    (void)at; tiles(f, t, slots, n);
    s_last.n = n <= 1024 ? n : 0;
    if (s_last.n) { memcpy(s_last.t, t, n * sizeof *t); memcpy(s_last.slot, slots, n * sizeof *slots); }
}
int display_near_again(u32 at, const FarVuFrame *f, const float (*o)[3], u32 n)
{
    (void)at;
    if (n != s_last.n) return 0;
    for (u32 i = 0; i < n; ++i) memcpy(s_last.t[i].o, o[i], sizeof o[i]);
    tiles(f, s_last.t, s_last.slot, n);
    return 1;
}
void display_far_vu(u32 base, u32 at, const FarVuFrame *f, const FarVuTile *t, u32 n) { (void)base; (void)at; tiles(f, t, NULL, n); }
/* ---- a picture as primitives ---- */
static Prim *add(Class cls, u32 from)
{
    if (cur->n == MAX_PRIMS) die("too many primitives");
    Prim *p = &cur->prim[cur->n++];
    memset(p, 0, sizeof *p);
    p->cls = cls; p->from = from;
    if (cls != P_TILE) memcpy(p->state, cur->state, sizeof p->state);     /* (the ground comes while the picture is built) */
    return p;
}
static void push(Prim *p, u32 w) { p->w[p->n++] = w; }

static void draw(const GsRec *r, u32 from)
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
    case GR_POLY:
    case GR_WORLD_QUAD: {
        GsPoly q = r->poly;
        const int by_pixel = cur->notes_given && r->kind == GR_POLY;
        if (r->kind == GR_WORLD_QUAD) gs_world_quad_poly(&r->quad, &q);
        if ((q.op & 4) && ((q.tpage >> 7) & 3) >= 2) q.clut = 0;             /* (15-bit texels: no palette, its word is whatever was there) */
        p = add(P_POLY, from);
        p->n = (u32)gs_poly_words(&q, p->w);
        if (q.op & 4) cur->state[0] = (cur->state[0] & ~0x9FFu) | (q.tpage & 0x9FF);
        int fx[4] = { 0 }, fy[4] = { 0 };
        for (int i = 0; i < 4; ++i) p->z[i] = -1;
        if (by_pixel) { int farthest; p->fine = (cur->notes_given(q.notes, q.frac, q.z, q.xy, q.n, fx, fy, &farthest, p->z) & 15) == q.n; }
        else {
            p->fine = (q.notes & NOTE_FRACTIONS) != 0;
            for (int i = 0; i < q.n; ++i) {
                if (p->fine) { fx[i] = q.frac[i] & 15; fy[i] = q.frac[i] >> 4; }
                if (q.notes & (NOTE_DEPTHS | NOTE_PERSPECTIVE)) p->z[i] = plain_depth(q.z[i], q.zs);
                else if (q.notes & NOTE_SPRITE_Z) p->z[i] = q.z[0];
            }
        }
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
#ifdef AC3_GS_PUFFS
    case GR_PUFFS: {
        const GsPuff *q = (const GsPuff *)gr_words_at(r->dots.at, r->dots.n * sizeof *q / 4);
        for (unsigned k = 0; k < r->dots.n; ++k, ++q) {
            const u32 *w = (const u32 *)(const void *)q;
            p = add(P_FILL, from);
            push(p, 0x50554646u);
            u32 sum = 2166136261u;
            for (unsigned i = 0; i < sizeof *q / 4; ++i) sum = (sum ^ w[i]) * 16777619u;
            push(p, w[0]); push(p, w[2]); push(p, sum);
        }
        return;
    }
#endif
    default: die("a record of kind %d", r->kind);
    }
}
static void draw_table(int t, u32 from);
static void draw_items(u32 first)
{
    for (u32 i = first; i; i = dl_now->item[i - 1].next) {
        const DrawItem *t = &dl_now->item[i - 1];
        if (t->kind == DI_RECORDS) for (u32 k = 0; k < t->count; ++k) draw(&(*gr_now)[t->a + k], t->a + k);
        else draw_table(t->count, t->a);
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
/* With FRAME RATE 60 (--between) B draws two pictures a tick, one into each
 * buffer; A's one goes into this and that one in turn. The tick's own picture
 * is compared when it is in the buffer A's is in; with g_smooth_same the one
 * between is the tick's own as well, and then one of the two always is. */
static u32 buffer_of(const Game *g) { return rd(g, rd(g, 0x800BCE60u) + 4) & 1u; }
static u32 s_a_buffer, s_pairs, s_skipped;
static int s_kept;                      /* the picture in cur->prim is the one between */
static bool s_no_match;                 /* neither of B's is in A's buffer */
static int s_from;                      /* the picture's first: its ground came while it was built */
static void draw_picture(u32 at);
void dev_gpu_draw_table(u32 at)
{
    const int n = s_from, *between = dlsym(cur->lib, "g_smooth_shown"), *same = dlsym(cur->lib, "g_smooth_same");
    const u32 buffer = buffer_of(cur);
    draw_picture(at);
    if (cur == &game[0]) { s_a_buffer = buffer; s_kept = 0; s_no_match = false; return; }
    if (!s_between) return;
    if (*between) { ++s_pairs; s_kept = *same && buffer == s_a_buffer; if (!s_kept) cur->n = n; }
    else if (s_kept) cur->n = n;        /* (walked, so that its lists end, and forgotten) */
    else s_no_match = buffer != s_a_buffer;
    s_from = cur->n;
}
static void draw_picture(u32 at)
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
/* polygons that differ in a corner's place within its pixel, or in its depth,
 * alone: counted when one of the two builds looked for them by the pixel */
static long s_fractions, s_depths;
static bool one_apart(u32 a, u32 b)
{
    return abs((s16)a - (s16)b) <= 1 && abs(((s32)a >> 16) - ((s32)b >> 16)) <= 1;
}
static bool same(const Prim *a, const Prim *b)
{
    if (a->cls != b->cls || a->n != b->n || memcmp(a->state, b->state, sizeof a->state)) return false;
    const bool by_pixel = !game[0].notes_given != !game[1].notes_given;
    const u32 gouraud = a->w[0] >> 28 & 1, step = 1 + gouraud + (a->w[0] >> 26 & 1);
    for (u32 i = 0; i < a->n; ++i) if (a->w[i] != b->w[i]) {
        /* (a corner beside a point, with the point's fraction added: it may be the next pixel) */
        if (!by_pixel || a->cls != P_POLY || i % step != 1 || !one_apart(a->w[i], b->w[i])) return false;
    }
    const bool fractions = memcmp(a->fx, b->fx, 4) || memcmp(a->fy, b->fy, 4), depths = memcmp(a->z, b->z, sizeof a->z) != 0;
    if (!by_pixel) return !fractions && !depths;
    s_fractions += fractions; s_depths += depths;
    return true;
}
static void show(const char *who, const Prim *p)
{
    printf("  %s %s from %07X:", who, class_name[p->cls], p->from);
    for (u32 i = 0; i < p->n; ++i) printf(" %08X", p->w[i]);
    printf("  state");
    for (int i = 0; i < 6; ++i) printf(" %X", p->state[i]);
    if (p->cls == P_POLY) {
        printf("  %s:", p->fine ? "fine" : "whole pixels");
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
static u32 *view_of(Game *g) { u32 *old = dlsym(g->lib, "g_gte_file"); return old ? old + 32 : sym(g, "geom"); }
static s32 between(s32 lo, s32 hi) { const u64 r = (u64)rnd() << 16 | rnd(); return lo + (s32)(r % (u32)(hi - lo + 1)); }

#include "pictures.h"
#include "units.h"

int main(int argc, char **argv)
{
    if (argc < 7) die("usage: driver A.so B.so pictures|units COUNT SEED image...");
    const int count = atoi(argv[4]);
    const u32 seed = (u32)atoi(argv[5]);
    signal(SIGSEGV, on_signal); signal(SIGFPE, on_signal);
    for (int k = 0; k < 2; ++k) {
        Game *g = &game[k];
        g->name = k ? "B" : "A";
        g->lib = dlopen(argv[1 + k], RTLD_NOW | RTLD_LOCAL);
        if (!g->lib) die("%s", dlerror());
        g->ram = calloc(1, RAM + 4096); g->scratch = calloc(1, 4096); g->prim = malloc(sizeof(Prim) * MAX_PRIMS);
        *(u8 **)sym(g, "g_mem_ram") = g->ram;
        *(u8 **)sym(g, "g_mem_scratch") = g->scratch;
        g->ac3 = sym(g, "g_ac3"); g->machine = sym(g, "g_psx"); g->machine_init = sym(g, "psx_machine_init");
        g->phase_run = sym(g, "phase_run"); g->frame_begin = sym(g, "frame_begin"); g->main_loop_step = sym(g, "main_loop_step");
        *(void **)&g->notes_given = dlsym(g->lib, "gte_poly_notes_given");
        *(void **)&g->next_picture = dlsym(g->lib, "gte_subpixel_frame");
        if (g->notes_given) {
            *(int *)sym(g, "gte_fast_on") = *(int *)sym(g, "gte_subpixel_on") = *(int *)sym(g, "gte_note_on") = 1;
        }
        g->scaled = k || getenv("SCALED_DEPTHS");
        cur = g;
        ((void (*)(void))sym(g, "settings_defaults"))();     /* (the game as it comes) */
        int (*const set)(const char *) = (int (*)(const char *))sym(g, "settings_parse_line");
        if (set("frame_rate=0")) { set("filter=1"); set("smooth_sky=1"); }      /* (whose defaults changed between the revisions compared) */
        set("enemies=0");                                   /* (the original's: logic/dogfight.c is another game) */
        if (k && getenv("BETWEEN")) {
            s_between = true;
            if (!set("frame_rate=1")) die("no frame_rate setting");
            *(int *)sym(g, "g_smooth_same") = atoi(getenv("BETWEEN")) == 2;
        }
        ((void (*)(void))sym(g, "settings_apply"))();
        cur = NULL;
    }
    const int bad = strcmp(argv[3], "units") ? pictures(count, seed, argc - 6, argv + 6) : units_all(count, argv[6]);
    if (s_outside) printf("%u accesses outside RAM\n", s_outside);
    return bad || s_raw ? 1 : 0;
}
