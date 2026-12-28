/* A picture's tables (runtime/src/gpu/draw_tables.c, draw_list.c) against a
 * plain model of what the PS1's ordering tables mean: random pictures of
 * records, tables in tables and the world's waiting polygons, built through
 * the producers' own calls, must be drawn in the model's order. Then the
 * limits: full lists are counted, never written past. And the rest of the
 * front end: records of the drawing state, images between guest RAM and VRAM
 * pixel by pixel.
 * Built by ps2_runtime_regression.py with core/mem.c and platform/ps2/gpu.c. */
#include <assert.h>
#define AC3_GS 1
#include "../../runtime/src/gpu.c"
#include "logic/draw.h"
#include "platform/machine.h"
#include "platform/ps2/hardware_stats.h"
uint8_t g_ram[PSX_RAM_SIZE] __attribute__((aligned(16)));
u8 *g_mem_ram = g_ram, *g_mem_scratch;
u32 mem_slow_read(u32 a, u32 n) { (void)a; (void)n; abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { (void)a; (void)v; (void)n; abort(); }
int g_gs_dropped;
static int s_drop;                      /* everything to the software rasteriser */
static int s_logs;
void rt_log(const char *fmt, ...) { s_logs += !strncmp(fmt, "draw ", 5); }
void rt_fatal(const char *fmt, ...) { (void)fmt; abort(); }

/* what is drawn, in order */
static uint32_t s_log[2][65536], s_n[2];
static void event(int way, uint32_t what) { assert(s_n[way] < 65536); s_log[way][s_n[way]++] = what; }
static void ev(uint32_t what) { event(1, what); }
void gsb_poly(RasterState *s, const GsPoly *p) { (void)s; g_gs_dropped = s_drop; ev(0x1000000u | p->rgb[0]); }
void gsb_rect_rec(RasterState *s, const GsRect *r) { (void)s; g_gs_dropped = s_drop; ev(0x2000000u | r->rgb); }
int gsb_dots(RasterState *s, const uint32_t *w, uint32_t n) { (void)s; (void)w; (void)n; return 0; }
void gsb_line(RasterState *s, uint32_t c, uint32_t a, uint32_t d, uint32_t b, int g, int t) { (void)s; (void)a; (void)d; (void)b; (void)g; (void)t; g_gs_dropped = s_drop; ev(0x3000000u | (c & 0xFFFFFF)); }
void gsb_native_polys(RasterState *r, const NativePoly *p, uint16_t h, uint8_t *d)
{
    (void)r;
    for (; h; h = p[h - 1].next) { assert(!d[h - 1]); d[h - 1] = 1; ev(0x4000000u | (p[h - 1].w[0] & 0xFFFFFF)); }
}
static int s_z;
void gsb_set_world_z(int on) { s_z = on; }
int gsb_world_z(void) { return s_z; }
void gsb_z_frame(void) {}
/* EDGE SMOOTHING: the world is drawn again when it ends, before the effects over it */
static int drawn_again;
void gsb_world_begin(void) {}
void gsb_world_again(void) { drawn_again = 1; }
void gsb_post_world(void) { assert(drawn_again); drawn_again = 0; ev(0x5000003u); }
void gsb_acquire_picture(uint32_t bit) { (void)bit; }
void gsb_set_mirrored(int v) { (void)v; }
void gsb_set_dither(int v) { (void)v; }
void gsb_note_image(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
void gsb_fill(int x, int y, int w, int h, uint32_t c, uint16_t mask[8]) { (void)x; (void)y; (void)w; (void)h; (void)c; (void)mask; }
int gsb_copy(int a, int b, int x, int y, int w, int h, int m) { (void)w; (void)h; (void)m; if (!s_drop) ev(0x6000000u | (uint32_t)((a ^ b * 3 ^ x * 5 ^ y * 7) & 0xFFFF)); return 0; }
int gsb_vu_far_ready(void) { return 0; }
void gsb_set_entry(int slot) { (void)slot; }
void gsb_post_sun(int x, int y, int on) { (void)x; (void)y; (void)on; }
void gsb_vu_far_near(int near) { (void)near; }
void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n) { (void)rs; (void)f; (void)tiles; (void)n; abort(); }
void gsb_far_mesh(RasterState *r, const FarMeshVert *v, uint32_t n, const uint16_t *s, uint32_t ns, const FarMeshFrame *f) { (void)r; (void)v; (void)n; (void)s; (void)ns; (void)f; abort(); }
void gsb_far_land(RasterState *r, const FarLandStrip *s, uint32_t n, const FarMeshFrame *f) { (void)r; (void)s; (void)n; (void)f; abort(); }
uint32_t prof_now(void) { return 0; }
void prof_add(int b, uint32_t t) { (void)b; (void)t; }
int gsb_sync_ee(int a, int b, int w, int h) { (void)a; (void)b; (void)w; (void)h; return 0; }
void gsb_note_fog_copy(int a, int b, int c, int d, int w, int h) { (void)a; (void)b; (void)c; (void)d; (void)w; (void)h; }
void gsb_note_copy_dest(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
int gsb_fog_copy(int a, int b, int c, int d, int w, int h) { (void)a; (void)b; (void)c; (void)d; (void)w; (void)h; return 0; }
int gsb_fog_flat(int x, int y, int w, int h, uint16_t px) { (void)x; (void)y; (void)w; (void)h; (void)px; return 0; }
void gsb_world_quad(RasterState *rs, const GsWorldQuad *q) { (void)rs; (void)q; }
void gsb_puffs(RasterState *rs, const GsPuff *p, int n) { (void)rs; (void)p; (void)n; }

struct hardware_stats hw_stats;
int texpack_trim_cold(void) { return 0; }
uint32_t g_mdec_decodes;
void display_present(uint32_t s, uint32_t m, int off) { (void)s; (void)m; (void)off; }
void prof_frame(void) {}

static uint32_t s_rnd;
static uint32_t rnd(uint32_t n) { s_rnd = s_rnd * 1103515245u + 12345u; return (s_rnd >> 8) % n; }

enum { SCREEN0 = 0x80010000, SCREEN1 = 0x80010100, WORLD0 = 0x80020000, WORLD1 = 0x80030000, LOCALS = 0x80100000 };
static u32 s_id;
static u32 colour(void) { return ++s_id & 0xFFFFFF; }

/* ---- the model: an entry is a list of things, the last linked first ---- */
enum { M_EVENTS = 1, M_TABLE, M_POLY };
typedef struct Thing { int kind, n; u32 ev[80], from[80]; struct Table *table; struct Thing *older; } Thing;
typedef struct Table { u32 addr, n; Thing **entry, **first; struct Table *next; } Table;   /* (first: polygons that found the entry empty) */
static Table *s_tables;
static Thing *thing(u32 node, int kind)
{
    for (Table *t = s_tables; t; t = t->next)
        if (node - t->addr < 4 * t->n) {
            Thing *a = calloc(1, sizeof *a);
            a->kind = kind; a->older = t->entry[(node - t->addr) / 4];
            return t->entry[(node - t->addr) / 4] = a;
        }
    abort();
}
static Table *table_new(u32 addr, u32 n)
{
    Table *t = calloc(1, sizeof *t);
    *t = (Table){ addr, n, calloc(n, sizeof(Thing *)), calloc(n, sizeof(Thing *)), s_tables };
    return s_tables = t;
}
static Table *table_at(u32 addr) { Table *t = s_tables; while (t->addr != addr) t = t->next; return t; }
/* At the HUD's entry, the world's first, the world is over. */
static void expect(const Table *t)
{
    const int world = t->n == 4096;
    for (u32 e = t->n; e-- > 0; ) {
        if (world && !e) event(0, 0x5000003u);
        for (const Thing *a = t->first[e]; a; a = a->older) event(0, a->ev[0]);
        for (const Thing *a = t->entry[e]; a; a = a->older) {
            if (a->kind == M_TABLE) expect(a->table);
            else for (int i = 0; i < a->n; ++i) event(0, a->ev[i]);
        }
    }
}

static uint32_t copied(u32 x, u32 y) { return 0x6000000u | ((x ^ y * 3 ^ 320 * 5 ^ 256 * 7) & 0xFFFF); }
static Thing *link_records(u32 node)
{
    Thing *a = thing(node, M_EVENTS);
    const u32 run = gr_pos();
    for (u32 k = 1 + rnd(4); k; --k) {
        const u32 c = colour();
        switch (rnd(6)) {
        case 0: case 1: dr_xy4(dr_poly(0x28000000u | c), 0x10001, 0x10030, 0x300001, 0x300030); a->ev[a->n++] = 0x1000000u | c; break;
        case 2: dr_rect(0x60000000u | c, 0x20002, 0x100010); a->ev[a->n++] = 0x2000000u | c; break;
        case 3: dr_line(0x52000000u | c, 0x10001, 0, 0x100010); a->ev[a->n++] = 0x3000000u | c; break;
        case 4: {
            GsRec *d = dr_dots();
            for (u32 i = 1 + rnd(15); i; --i) { const u32 dot = colour(); dr_dot(d, 0x68000000u | dot, i << 16 | i); a->ev[a->n++] = 0x2000000u | dot; }
            break; }
        case 5: {
            const u32 x = rnd(200), y = rnd(200);
            dr_state(0xE1000200u | rnd(2)); dr_copy(x | y << 16, 0x01000140u, 0x00100010u);
            a->from[a->n] = x | y << 16;
            a->ev[a->n++] = copied(x, y);
            break; }
        }
    }
    dr_link(node, run, 0);
    return a;
}
/* a polygon of the world: before the newest thing its entry has by now, or,
 * if it has none, first of all there; in an aircraft's table always first */
static void waiting(u32 ot, u32 slot, u32 node)
{
    static const uint16_t frac[4];
    uint32_t w[12] = { 0x2C000000u | colour() };
    Table *t = s_tables;
    while (node ? node - t->addr >= 4 * t->n : t->addr != ot) t = t->next;
    const u32 e = node ? (node - t->addr) / 4 : slot + 1;
    Thing **at = node || !t->entry[e] ? &t->first[e] : &t->entry[e], *a = calloc(1, sizeof *a);
    a->kind = M_POLY; a->n = 1; a->ev[0] = 0x4000000u | (w[0] & 0xFFFFFF); a->older = *at; *at = a;
    if (node) display_native_local((ot + 4) & 0xFFFFFF, slot, node, w, 9, frac, NULL, 0);
    else display_native_poly((ot + 4) & 0xFFFFFF, slot, w, 9, frac, NULL, 0);
}

/* What a tick links itself, before the rest; with FRAME RATE 60 the tick's
 * second picture, in the other buffer, has it again (again: that one). */
static struct { u32 node; const Thing *made; } s_tick[8];
static u32 s_ticks, s_again;
static void picture(uint32_t seed, u32 buffer, int aircraft, int ops, int tick, int again)
{
    const u32 ot = buffer ? WORLD1 : WORLD0, SCREEN = buffer ? SCREEN1 : SCREEN0;
    s_rnd = seed;
    s_tables = NULL;                                    /* (the last picture's: left to the end of the test) */
    gpu_vblank();
    display_picture_begin();
    draw_table_open(SCREEN, 8); Table *screen = table_new(SCREEN, 8);
    display_begin_world(ot & 0xFFFFFF, buffer);
    draw_world_open(ot); table_new(ot, 4096);
    assert(display_link_table(SCREEN + 16, ot)); thing(SCREEN + 16, M_TABLE)->table = table_at(ot);
    display_hud_hint(ot & 0xFFFFFF, 0, 0, 320, 240, 0x10000, 0x10000, 120);
    if (again) {
        const u32 from = buffer ? WORLD0 : WORLD1, screen_from = buffer ? SCREEN0 : SCREEN1;
        display_tick_again((const uint32_t[2]){ from, screen_from }, (const uint32_t[2]){ ot, SCREEN }, buffer ? 256 : -256);
        for (u32 i = 0; i < s_ticks; ++i) {
            const u32 node = s_tick[i].node;
            Thing *a = thing(node - from < 4 * 4096 ? ot + (node - from) : SCREEN + (node - screen_from), M_EVENTS);
            a->n = s_tick[i].made->n; memcpy(a->ev, s_tick[i].made->ev, sizeof a->ev);
            for (int k = 0; k < a->n; ++k)                             /* (a place in the picture: the same in the other buffer) */
                if (a->ev[k] >> 24 == 6) { const u32 at = s_tick[i].made->from[k]; a->ev[k] = copied(at & 0xFFFF, (at >> 16) + 256); }
            ++s_again;
        }
    } else {
        s_ticks = tick ? rnd(9) : 0;
        for (u32 i = 0; i < s_ticks; ++i) {
            s_tick[i].node = rnd(3) ? ot + 4 * (rnd(2) ? rnd(3) : rnd(4096)) : SCREEN + 4 * rnd(8);
            s_tick[i].made = link_records(s_tick[i].node);
        }
        if (tick) display_tick_noted();
    }
    const u32 few[4] = { rnd(4094) + 1, rnd(4094) + 1, rnd(60) + 1, 4095 };
    u32 local = LOCALS, left = 0;                                       /* (left: what tables never linked hold) */
    for (int k = 0; k < ops; ++k) {
        const u32 e = rnd(3) ? few[rnd(4)] : rnd(4095) + 1, node = ot + 4 * e;
        switch (rnd(aircraft ? 8 : 6)) {
        case 0: case 1: link_records(node); break;
        case 2: link_records(ot); break;                               /* the HUD's entry */
        case 3: link_records(rnd(4) ? ot : SCREEN + 4 * rnd(8)); break;  /* or the screen's own table */
        default: if (e > 1 && e < 4095) waiting(ot, e - 1, 0); break;
        case 7: {                                                      /* a table of 1 to 64 entries, perhaps never linked */
            const u32 n = 1 + rnd(64), at = local;
            local += 4 * n;
            draw_table_open(at, n); Table *t = table_new(at, n);
            const uint32_t before = s_dl.live;
            const int polys = e > 1 && e < 4095, lost = !polys && rnd(8) == 0;
            for (u32 i = rnd(12); i; --i) switch (rnd(3)) {
            case 0: case 1: link_records(at + 4 * rnd(n)); break;
            case 2: if (polys) waiting(ot, e - 1, at + 4 * rnd(n)); break;
            }
            if (lost) { left += s_dl.live - before; break; }
            const u32 parent = polys || rnd(3) ? node : SCREEN + 4 * rnd(8);
            assert(display_link_table(parent, at)); thing(parent, M_TABLE)->table = t;
            break; }
        }
    }
    display_list_close();
    link_records(SCREEN + 4 * rnd(8));                                  /* (after it, as the frame's last) */
    event(0, 0x7000000u); ev(0x7000000u);
    expect(screen);
    gpu_draw_table(SCREEN + 28);
    assert(s_dl.live == left);
}

static void orders(void)
{
    long events = 0;
    for (uint32_t round = 0; round < 400; ++round) {
        s_n[0] = s_n[1] = 0; s_id = round * 100000u;
        memset(g_ram, round & 1 ? 0x5A : 0, sizeof g_ram);
        if (round % 5 == 4) {                           /* one never drawn first */
            display_picture_begin();
            display_begin_world(WORLD0 & 0xFFFFFF, 0);
            draw_world_open(WORLD0); s_tables = NULL; table_new(WORLD0, 4096);
            s_rnd = round;
            for (int k = 0; k < 40; ++k) link_records(WORLD0 + 4 * (1 + rnd(4095)));
            display_list_close();
        }
        for (u32 p = 0; p < 4; ++p)                     /* (from 200 on, two pictures a tick) */
            picture(round * 7919u + p, p & 1, round % 3 != 0, 20 + (int)(round % 7) * 60, round >= 200, round >= 200 && (p & 1));
        if (s_n[0] != s_n[1] || memcmp(s_log[0], s_log[1], 4 * s_n[0])) {
            uint32_t i = 0;
            while (i < s_n[0] && i < s_n[1] && s_log[0][i] == s_log[1][i]) ++i;
            printf("round %u: %u events expected, %u drawn; first difference at %u: %08X %08X\n", round, s_n[0], s_n[1], i, s_log[0][i], s_log[1][i]);
            for (uint32_t j = i > 4 ? i - 4 : 0; j < i + 8; ++j) printf("  %u %08X %08X\n", j, s_log[0][j], s_log[1][j]);
            exit(1);
        }
        events += s_n[0];
    }
    assert(!g_dl_lost && !g_gr_lost && g_dl_pictures == 4 * 400 + 80 && !s_logs);
    assert(g_dl_items[DI_RECORDS] && g_dl_items[DI_TABLE]);
    assert(s_again > 500);
    printf("tables: 1600 pictures, %u runs of a tick in both of its pictures, %ld events in the model's order\n", s_again, events);
}

static void limits(void)
{
    /* what no table has is not linked; a table opened again is empty */
    display_picture_begin();
    assert(!display_link_records(SCREEN0, 0) && !display_link_records(WORLD0 + 4, 0) && !display_link_table(SCREEN0, WORLD0));
    draw_world_open(WORLD0);
    draw_table_open(LOCALS, 16);
    assert(display_link_records(WORLD0 + 4, 0) && !display_link_table(WORLD0 + 4, LOCALS + 64));
    dr_state(0xE6000000u);
    assert(display_link_records(LOCALS + 60, 0) && s_dl.live == 1);
    draw_table_open(LOCALS, 16);
    assert(!s_dl.live && s_dl.tables == 1 && !s_dl.head[s_dl.table[0].at + 15]);
    draw_table_open(LOCALS, 8);                         /* (and one of another size) */
    assert(s_dl.tables == 1 && s_dl.table[0].n == 8 && !display_link_records(LOCALS + 32, 0));
    display_list_close();
    assert(!display_link_records(WORLD0 + 4, 0) && display_link_records(LOCALS, 0));
    const uint32_t rejected = g_dl_lost;
    assert(rejected == 6);
    /* full: what does not fit is counted, the rest drawn */
    display_picture_begin();
    draw_world_open(WORLD0);
    dr_state(0xE6000000u);
    for (uint32_t k = 0; k < DL_ITEMS + 10; ++k)
        assert(display_link_records(WORLD0 + 4 * (1 + k % 4000), 0) == (k < DL_ITEMS));
    assert(g_dl_lost == rejected + 10 && s_dl.n == DL_ITEMS);
    for (uint32_t k = 0; k < DL_TABLES + 3; ++k) draw_table_open(LOCALS + 4 * k, 1);
    assert(g_dl_lost == rejected + 13 && s_dl.tables == DL_TABLES);
    display_picture_begin();
    for (uint32_t k = 0; k < 20; ++k) draw_table_open(LOCALS + 4096 * k, 1000);
    assert(s_dl.tables == DL_ENTRIES / 1000 && g_dl_lost == rejected + 13 + 20 - DL_ENTRIES / 1000);
    for (uint32_t k = 0; k < GR_N + 5; ++k) dr_poly(0x20000000u);
    assert(gr_pos() == GR_N && g_gr_lost == 5 && gr_at(GR_N + 4) == &s_gr[GR_N]);
    uint32_t at;
    s_grw_pos = GRW_N - 2;
    assert(gr_words(2, &at) == &s_grw[GRW_N - 2] && at == GRW_N - 2 && gr_words_at(at, 2));
    assert(gr_words(8, &at) && g_gr_lost == 6 && !gr_words_at(at, 8) && !gr_words(GRW_N, &at));
    gr_drop(0);
    GsRec *dots = dr_dots();
    s_grw_pos = GRW_N - 6;
    for (u32 k = 0; k < 5; ++k) dr_dot(dots, 0x68000000u | k, k);
    assert(dots->dots.n == 3 && gr_words_at(dots->dots.at, 6)[4] == 0x68000002u);
    display_picture_begin();
}

/* every register of the drawing state, from random words */
static void states(void)
{
    s_rnd = 0x23671234;
    for (unsigned j = 0; j < 256; ++j) {
        uint32_t start = gr_pos(), w[6];
        for (unsigned i = 0; i < 6; ++i) {
            w[i] = (0xE1u + i) << 24 | rnd(1 << 12) << 12 | rnd(1 << 12);
            dr_state(w[i]);
            assert(gs_state_word(gr_at(start + i)->state) == w[i]);
        }
        gpu_draw_now(start);
        assert(gr_pos() == start && s_texpage == (w[0] & 0x3fff) && s_rs.flip_x == (int)((w[0] >> 12) & 1));
        assert(s_rs.tp_depth == (int)((w[0] >> 7) & 3));
        assert(s_rs.tw_off_y == (int)((w[1] >> 15) & 31));
        assert(s_rs.clip_x0 == (int)(w[2] & 1023) && s_rs.clip_y1 == (int)((w[3] >> 10) & 511));
        assert(s_rs.off_x == (int)((w[4] + 1024) & 2047) - 1024 && s_rs.off_y == (int)(((w[4] >> 11) + 1024) & 2047) - 1024);
        assert(s_rs.mask_set == (int)(w[5] & 1) && s_rs.mask_check == (int)((w[5] >> 1) & 1));
    }
}

/* what lies outside every target: a plain rectangle fills the texture store,
 * copies, uploads and fills go on, the rest is not drawn and counted */
static void outside(void)
{
    s_drop = 1;
    memset(g_vram, 0x11, sizeof g_vram);
    memset(g_outside, 0, sizeof g_outside);
    const uint32_t start = gr_pos();
    dr_state(0xE3000000u | 5u << 10 | 4u); dr_state(0xE4000000u | 511u << 10 | 1023u); dr_state(0xE5000000u); dr_state(0xE6000000u);
    dr_rect(0x600000ffu, 0x00030003, 0x00110017); dr_state(0xE6000001u);
    dr_rect(0x6000ff00u, 0x00600300, 0x00010001);
    dr_line(0x5E0000ffu, 0x00010001, 0x00ff00, 0x00160001); dr_state(0xE6000000u);
    dr_xy3(dr_poly(0x20ff7090u), 0x00080008, 0x00100020, 0x001f0012); dr_copy(0, 0x00400040, 0x00200020);
    uint32_t *up = dr_upload(0x00500005, 0x00010003); up[0] = 0x11112222; up[1] = 0xeeee3333;
    GsRec *f = gr_add(); f->kind = GR_FILL; f->transfer = (GsTransfer){ .color = 0x204060, .dest = 0x00800080, .size = 0x00100010 };
    gpu_draw_now(start);
    for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x)
            assert(g_vram[y * 1024 + x] == (x >= 4 && x < 3 + 23 && y >= 5 && y < 3 + 17 ? 0x001F : 0x1111));
    assert(g_vram[96 * 1024 + 768] == (0x8000 | 31 << 5) && g_vram[(64 + 6) * 1024 + 64 + 6] == 0x001F);
    assert(g_vram[80 * 1024 + 5] == 0x2222 && g_vram[80 * 1024 + 7] == 0x3333 && g_vram[128 * 1024 + 128] == (0x60 >> 3 | (0x40 >> 3) << 5 | (0x20 >> 3) << 10));
    assert(g_outside[0] == 2 && g_outside[1] == 2);
    puts("outside every target: two rectangles filled, a line and a polygon left out");
    s_drop = 0;
}

/* LoadImage, StoreImage, MoveImage and ClearImage as the game calls them,
 * against loops of single pixels: odd sizes, bands, VRAM's and RAM's edges */
void texpack_note(int x, int y, int w, int h, uint32_t addr) { (void)x; (void)y; (void)w; (void)h; (void)addr; }
static uint16_t s_vram[VRAM_W * VRAM_H];
static uint8_t s_ram[PSX_RAM_SIZE];
static uint16_t *px(uint32_t x, uint32_t y) { return &s_vram[(y & 511) * 1024 + (x & 1023)]; }
static void images(void)
{
    const uint32_t rect = 0x80140000, src = 0x801ffffd, dst = 0x801ffecc;
    static const unsigned sizes[][2] = { {1,1}, {3,7}, {64,37}, {65,17}, {257,143}, {993,51}, {1024,512} };
    s_drop = 1;
    for (unsigned i = 0; i < AC3_COUNT(sizes); ++i) {
        const uint32_t w = sizes[i][0], h = sizes[i][1];
        for (unsigned j = 0; j < sizeof g_ram; ++j) g_ram[j] = (uint8_t)(j * 131u + (j >> 8));
        memset(g_vram, 0x55, sizeof g_vram);
        const uint32_t start = gr_pos();
        dr_state(0xE100320Fu); dr_state(0xE3000001u); dr_state(0xE407EDA0u); dr_state(0xE5000003u); dr_state(0xE6000003u);
        gpu_draw_now(start);
        mem_w32(rect, 510u << 16 | 1019); mem_w32(rect + 4, h << 16 | w);
        memcpy(s_ram, g_ram, sizeof s_ram); memcpy(s_vram, g_vram, sizeof s_vram);
        dev_gpu_load_image(rect, src);
        for (uint32_t k = 0; k < w * h; ++k) memcpy(px(1019 + k % w, 510 + k / w), &s_ram[((src & 0x1FFFFC) + 2 * k) & 0x1FFFFF], 2);
        dev_gpu_store_image(rect, dst);
        for (uint32_t k = 0; k < w * h; ++k) memcpy(&s_ram[((dst & 0x1FFFFC) + 2 * k) & 0x1FFFFF], px(1019 + k % w, 510 + k / w), 2);
        if (w * h & 1) memset(&s_ram[((dst & 0x1FFFFC) + 2 * w * h) & 0x1FFFFF], 0, 2);
        assert(!memcmp(s_ram, g_ram, sizeof s_ram) && !memcmp(s_vram, g_vram, sizeof s_vram));
        if (w < 1024) {                                 /* (a whole turn of VRAM overlaps itself: the order of pixels would matter) */
            dev_gpu_move_image(rect, 100, 200);
            for (uint32_t k = 0; k < w * h; ++k) *px(100 + k % w, 200 + k / w) = *px(1019 + k % w, 510 + k / w);
            if (w < 100 && h < 100) assert(!memcmp(s_vram, g_vram, sizeof s_vram));
        }
        memcpy(s_vram, g_vram, sizeof s_vram);
        for (int k = 0; k < 2; ++k) {                   /* 64 pixels wide where a fill can do it, and where not */
            mem_w32(rect, 10u << 16 | (k ? 73u : 64u)); mem_w32(rect + 4, 5u << 16 | 64u);
            dev_gpu_clear_image(rect, 0xFF, 0x60, k ? 0x08 : 0x40);
            for (uint32_t p = 0; p < 320; ++p) *px((k ? 73 : 64) + p % 64, 10 + p / 64) = (uint16_t)(31 | 12 << 5 | (k ? 1 : 8) << 10);
            assert(!memcmp(s_vram, g_vram, sizeof s_vram));
        }
        assert(s_texpage == 0x20f && !s_mask_bits && s_draw_area_tl == 1 && s_draw_area_br == 0x7eda0 && s_draw_offset == 3);
    }
    assert(g_image_calls[0] == 7 && g_image_calls[1] == 7 && g_image_calls[2] == 6 && g_image_calls[3] == 14);
    s_drop = 0;
}

/* A letterbox: the tick sets the area drawn into, a place in the buffer. */
static void letterbox(void)
{
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 y = 256 * buffer, z = 256 - y;
        gpu_vblank();
        display_picture_begin();
        draw_table_open(SCREEN0, 8);
        const u32 run = gr_pos();
        dr_state(0xE3000000u | (y + 32) << 10 | 5); dr_state(0xE4000000u | (y + 191) << 10 | 319); dr_state(0xE5000000u | (y + 120) << 11 | 160);
        dr_copy(7 | (y + 9) << 16, 300 | (y + 239) << 16, 0x00100010u);
        dr_copy((y + 240) << 16, 320 | 100 << 16, 0x00100010u);        /* (the rows below the picture, the texture area: not the picture's) */
        dr_rect(0x60000000u, 0x20002, 0x100010);
        dr_link(SCREEN0, run, 0);
        display_tick_noted();
        s_drop = 1; gpu_draw_table(SCREEN0 + 28); s_drop = 0;
        display_picture_begin();
        draw_table_open(SCREEN1, 8);
        display_tick_again((const uint32_t[2]){ WORLD0, SCREEN0 }, (const uint32_t[2]){ WORLD0, SCREEN1 }, buffer ? -256 : 256);
        assert(gr_at(run)->state.value == ((z + 32) << 10 | 5) && gr_at(run + 1)->state.value == ((z + 191) << 10 | 319));
        assert(gr_at(run + 2)->state.value == ((z + 120) << 11 | 160));
        assert(gr_at(run + 3)->transfer.source == (7 | (z + 9) << 16) && gr_at(run + 3)->transfer.dest == (300 | (z + 239) << 16));
        assert(gr_at(run + 4)->transfer.source == (y + 240) << 16 && gr_at(run + 4)->transfer.dest == (320 | 100 << 16));
        assert(gr_at(run + 5)->rect.xy == 0x20002);
        s_drop = 1; gpu_draw_table(SCREEN1 + 28); s_drop = 0;
    }
}

int main(void)
{
    s_rs = (RasterState){ .clip_x1 = 1023, .clip_y1 = 511 };
    orders();
    limits();
    states();
    gpu_set_texpage(&s_rs, UNIT_PAGE | 7);
    assert(s_rs.tp_depth == UNIT_DEPTH && s_rs.semi_mode == 0);
    const u32 run = gr_pos();
    dr_additive();
    gpu_draw_now(run);
    assert(s_rs.tp_depth == 0 && s_rs.semi_mode == 1);
    outside();
    images();
    letterbox();
    puts("front end: limits, drawing state, packets and images as they should be");
    return 0;
}
