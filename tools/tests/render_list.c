/* The flight picture's draw list (runtime/src/gpu/draw_list.c) against the
 * ordering table in guest RAM it stands for (g_draw_list 0): random pictures
 * of packets, draw records, native polygons and aircraft tables, built
 * through the producers' own calls, must be drawn in the same order. Then
 * its limits: full lists are counted, never written past.
 * Built by ps2_runtime_regression.py with gpu_raster.c, draw_records.c and
 * core/mem.c. */
#include <assert.h>
#define AC3_GS 1
#include "../../runtime/src/gpu.c"
#define display_init game_display_init   /* (the game's own of that name) */
#include "logic/draw.h"
#include "platform/ps2/hardware_stats.h"
uint8_t g_ram[PSX_RAM_SIZE] __attribute__((aligned(16)));
u8 *g_mem_ram = g_ram, *g_mem_scratch;
u32 mem_slow_read(u32 a, u32 n) { (void)a; (void)n; abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { (void)a; (void)v; (void)n; abort(); }
int gte_fast_on, gte_terrain_tag;
void gte_packet_note_depth(u32 a, const u16 *f, const u16 *z, int n, int kind) { (void)a; (void)f; (void)z; (void)n; (void)kind; abort(); }
/* (as logic/gauges.c) */
void ot_link_chain(u32 ot, u32 first, u32 last)
{
    if (display_link_chain(ot, first, last)) return;
    mem_w32(last, (mem_r32(last) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (first & 0x00FFFFFFu));
}
uint32_t g_prof_gp0;
int g_gs_dropped;
static int s_logs;
void rt_log(const char *fmt, ...) { (void)fmt; ++s_logs; }
void rt_fatal(const char *fmt, ...) { (void)fmt; abort(); }
void irq_raise(int n) { (void)n; abort(); }

/* what is drawn, in order */
static uint32_t s_log[2][65536], s_n[2];
static int s_way;
static void ev(uint32_t what) { assert(s_n[s_way] < 65536); s_log[s_way][s_n[s_way]++] = what; }
void gsb_poly(RasterState *s, const GsPoly *p) { (void)s; ev(0x1000000u | p->rgb[0]); }
void gsb_rect_rec(RasterState *s, const GsRect *r) { (void)s; ev(0x2000000u | r->rgb); }
void gsb_line(RasterState *s, uint32_t c, uint32_t a, uint32_t d, uint32_t b, int g, int t) { (void)s; (void)a; (void)d; (void)b; (void)g; (void)t; ev(0x3000000u | (c & 0xFFFFFF)); }
void gsb_native_polys(RasterState *r, const NativePoly *p, uint16_t h, uint8_t *d)
{
    (void)r;
    for (; h; h = p[h - 1].next) { assert(!d[h - 1]); d[h - 1] = 1; ev(0x4000000u | (p[h - 1].w[0] & 0xFFFFFF)); }
}
void gsb_native_world(RasterState *r, const NativePoly *p, int n, uint8_t *d) { (void)r; (void)p; (void)n; (void)d; abort(); }
static int s_z;
void gsb_set_world_z(int on) { if (on != s_z) ev(on ? 0x5000001u : 0x5000000u); s_z = on; }
int gsb_world_z(void) { return s_z; }
void gsb_z_frame(void) { ev(0x5000002u); }
void gsb_post_world(void) { ev(0x5000003u); }
void gsb_acquire_picture(uint32_t bit) { (void)bit; }
void gsb_set_mirrored(int v) { (void)v; }
void gsb_set_dither(int v) { (void)v; }
void gsb_vram_written(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
void gsb_note_image(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
void gsb_fill(int x, int y, int w, int h, uint32_t c, uint16_t mask[8]) { (void)x; (void)y; (void)w; (void)h; (void)c; (void)mask; }
int gsb_copy(int a, int b, int x, int y, int w, int h, int m) { (void)w; (void)h; (void)m; ev(0x6000000u | (uint32_t)((a ^ b * 3 ^ x * 5 ^ y * 7) & 0xFFFF)); return 0; }
int gsb_vu_far_ready(void) { return 0; }
void gsb_set_entry(int slot) { (void)slot; }
void gsb_set_fade(int alpha) { (void)alpha; }
void gsb_post_sun(int x, int y, int on) { (void)x; (void)y; (void)on; }
void gsb_vu_far_near(int near) { (void)near; }
void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n) { (void)rs; (void)f; (void)tiles; (void)n; abort(); }
int gsb_vu_terrain_ok(void) { return 1; }
void gsb_vu_terrain(RasterState *r, const VutQuad *const *q, int n, const VutMaterials *m) { (void)r; (void)q; (void)n; (void)m; abort(); }
void gsb_far_mesh(RasterState *r, const FarMeshVert *v, uint32_t n, const uint16_t *s, uint32_t ns, const FarMeshFrame *f) { (void)r; (void)v; (void)n; (void)s; (void)ns; (void)f; abort(); }
void gsb_far_land(RasterState *r, const FarLandStrip *s, uint32_t n, const FarMeshFrame *f) { (void)r; (void)s; (void)n; (void)f; abort(); }
void gsb_set_terrain_fade(int c) { (void)c; }
uint32_t prof_now(void) { return 0; }
void prof_add(int b, uint32_t t) { (void)b; (void)t; }
int gsb_sync_ee(int a, int b, int w, int h) { (void)a; (void)b; (void)w; (void)h; return 0; }
void gsb_note_fog_copy(int a, int b, int c, int d, int w, int h) { (void)a; (void)b; (void)c; (void)d; (void)w; (void)h; }
void gsb_note_copy_dest(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
int gsb_fog_copy(int a, int b, int c, int d, int w, int h) { (void)a; (void)b; (void)c; (void)d; (void)w; (void)h; return 0; }
int gsb_fog_flat(int x, int y, int w, int h, uint16_t px) { (void)x; (void)y; (void)w; (void)h; (void)px; return 0; }
void gsb_world_quad(RasterState *rs, const GsWorldQuad *q) { (void)rs; (void)q; }

struct hardware_stats hw_stats;
int texpack_trim_cold(void) { return 0; }
uint32_t g_mdec_decodes;
void display_present(uint32_t s, uint32_t m, int off) { (void)s; (void)m; (void)off; }
void prof_frame(void) {}

static uint32_t s_rnd;
static uint32_t rnd(uint32_t n) { s_rnd = s_rnd * 1103515245u + 12345u; return (s_rnd >> 8) % n; }

enum { FRONT = 0x80010000, WORLD0 = 0x80020000, WORLD1 = 0x80030000, PACKETS = 0x80040000, LOCALS = 0x80100000 };
static u32 s_id, s_packet;
static u32 colour(void) { return ++s_id & 0xFFFFFF; }

/* a packet of one or two primitives, as the HUD's templates */
static u32 packet(void)
{
    const u32 p = s_packet;
    u32 n = 4;
    mem_w32(p + 4, 0x20000000u | colour());
    for (u32 i = 2; i < 5; ++i) mem_w32(p + 4 * i, i * 0x30004u);
    if (rnd(2)) { mem_w32(p + 20, 0x68000000u | colour()); mem_w32(p + 24, 0x00100010u); n = 6; }
    mem_w32(p, n << 24);
    s_packet += 4 * (n + 1);
    return p;
}
static void link_packets(u32 node)
{
    const u32 first = packet();
    u32 last = first;
    for (u32 more = rnd(3); more; --more) { const u32 p = packet(); mem_w32(last, (mem_r32(last) & 0xFF000000u) | (p & 0xFFFFFF)); last = p; }
    ot_link_chain(node, first, last);
}
static void link_records(u32 node)
{
    const u32 run = gr_pos();
    for (u32 k = 1 + rnd(4); k; --k) switch (rnd(6)) {
    case 0: case 1: { GsPoly *q = dr_poly(0x28000000u | colour()); dr_xy4(q, 0x10001, 0x10030, 0x300001, 0x300030); break; }
    case 2: dr_rect(0x60000000u | colour(), 0x20002, 0x100010); break;
    case 3: dr_line(0x52000000u | colour(), 0x10001, 0, 0x100010); break;
    case 4: { GsRec *d = dr_dots(); for (u32 i = 1 + rnd(19); i; --i) dr_dot(d, 0x68000000u | colour(), i << 16 | i); break; }
    case 5: dr_state(0xE1000200u | rnd(2)); dr_copy(rnd(200) | rnd(200) << 16, 0x01000140u, 0x00100010u); break;
    }
    s_packet = dr_link(node, run, s_packet);
}
static void native(u32 ot, u32 slot, u32 node)
{
    static const uint16_t frac[4];
    uint32_t w[12] = { 0x2C000000u | colour() };
    if (node) display_native_local((ot + 4) & 0xFFFFFF, slot, node, w, 9, frac, (int32_t)slot * 8, NULL);
    else display_native_poly((ot + 4) & 0xFFFFFF, slot, w, 9, frac, (int32_t)slot * 8, 0, NULL, 0);
}

static void picture(uint32_t seed, u32 buffer, int aircraft, int ops)
{
    const u32 ot = buffer ? WORLD1 : WORLD0;
    s_rnd = seed;
    s_packet = PACKETS;
    gpu_vblank();
    /* the frame's own table, then the world's behind its entry 4 (frame.c) */
    for (u32 i = 0; i < 8; ++i) mem_w32(FRONT + 4 * i, i ? (FRONT + 4 * (i - 1)) & 0xFFFFFF : 0xFFFFFF);
    display_begin_world(ot & 0xFFFFFF, buffer);
    if (display_list_open(ot)) for (u32 i = 0; i < 4096; ++i) mem_w32(ot + 4 * i, i ? (ot + 4 * (i - 1)) & 0xFFFFFF : 0xFFFFFF);
    ot_link_chain(FRONT + 16, ot + 16380, ot);
    display_hud_hint(ot & 0xFFFFFF, 0, 0, 320, 240, 0x10000);
    const u32 few[4] = { rnd(4094) + 1, rnd(4094) + 1, rnd(60) + 1, 4095 };
    u32 local = LOCALS;
    for (int k = 0; k < ops; ++k) {
        const u32 e = rnd(3) ? few[rnd(4)] : rnd(4095) + 1, node = ot + 4 * e;
        switch (rnd(aircraft ? 8 : 6)) {
        case 0: link_packets(node); break;
        case 1: link_records(node); break;
        case 2: link_records(ot); break;                              /* the HUD's entry */
        case 3: link_packets(rnd(4) ? ot : FRONT + 4 * rnd(8)); break;  /* or the frame's own table */
        default: if (e > 1 && e < 4095) native(ot, e - 1, 0); break;
        case 7: {
            const u32 table = local;
            local += 156;
            const int listed = display_table_open(table);
            if (!listed) for (u32 i = 0; i < 39; ++i) mem_w32(table + 4 * i, i ? (table + 4 * (i - 1)) & 0xFFFFFF : 0xFFFFFF);
            if (e >= 4095) break;                                     /* (too far or behind: never linked) */
            if (listed) assert(display_table_link(node, table)); else ot_link_chain(node, table + 152, table);
            for (u32 n = rnd(12); n; --n) {
                const u32 at = table + 4 * rnd(38);                    /* (38, where the world's polygons before it are too in guest RAM) */
                const u32 what = rnd(4);
                if (what == 0) link_records(at); else if (what == 1) link_packets(at); else if (e > 1) native(ot, e - 1, at);
            }
            break; }
        }
    }
    display_list_close();
    link_records(FRONT + 4 * rnd(8));                                 /* (after it, as the frame's last: in guest RAM) */
    ev(0x7000000u);
    gpu_dma_linked_list_impl((FRONT + 28) & 0xFFFFFF);
    assert(!s_in_hud || s_z == 0);
}

int main(void)
{
    s_rs = (RasterState){ .clip_x1 = 1023, .clip_y1 = 511 };
    long events = 0;
    for (uint32_t round = 0; round < 400; ++round) {
        for (s_way = 0; s_way < 2; ++s_way) {
            g_draw_list = s_way;
            g_ordered_queue = 0;
            s_n[s_way] = 0; s_z = 0; s_id = round * 100000u;
            memset(g_ram, round & 1 ? 0x5A : 0, sizeof g_ram);
            /* a list never drawn first (a picture dropped), then two that are */
            if (round % 5 == 4) {
                const uint32_t n = s_n[s_way];
                s_packet = PACKETS;
                display_begin_world(WORLD0 & 0xFFFFFF, 0);
                if (display_list_open(WORLD0)) for (u32 i = 0; i < 4096; ++i) mem_w32(WORLD0 + 4 * i, i ? (WORLD0 + 4 * (i - 1)) & 0xFFFFFF : 0xFFFFFF);
                s_rnd = round;
                for (int k = 0; k < 40; ++k) link_records(WORLD0 + 4 * (1 + rnd(4095)));
                display_list_close();
                s_n[s_way] = n;
            }
            for (u32 p = 0; p < 3; ++p) picture(round * 7919u + p, p & 1, round % 3 != 0, 20 + (int)(round % 7) * 60);
        }
        if (s_n[0] != s_n[1] || memcmp(s_log[0], s_log[1], 4 * s_n[0])) {
            uint32_t i = 0;
            while (i < s_n[0] && i < s_n[1] && s_log[0][i] == s_log[1][i]) ++i;
            printf("round %u: %u events walking the table, %u from the list; first difference at %u: %08X %08X\n", round, s_n[0], s_n[1], i, s_log[0][i], s_log[1][i]);
            for (uint32_t j = i > 4 ? i - 4 : 0; j < i + 8; ++j) printf("  %u %08X %08X\n", j, s_log[0][j], s_log[1][j]);
            return 1;
        }
        events += s_n[0];
    }
    assert(!g_dl_lost && !g_gr_lost && g_dl_pictures == 3 * 400 + 80);
    assert(g_dl_items[DI_RECORDS] && g_dl_items[DI_PACKETS] && g_dl_items[DI_TABLE]);
    /* the game's own table is made once for each address, and again after a
     * pause; nothing is written there or read from it in between */
    g_draw_list = 1; s_way = 1; s_n[1] = 0;
    s_frame += 100;
    assert(display_list_open(WORLD0) && display_list_open(WORLD1));
    s_frame += 2;
    assert(!display_list_open(WORLD0) && !display_list_open(WORLD1));
    s_frame += 40;
    assert(display_list_open(WORLD0));
    g_draw_list = 0;
    assert(display_list_open(WORLD0) && !display_link_records(WORLD0, 0));
    g_draw_list = 1;
    assert(display_list_open(WORLD0));                                /* (and after the game's own way) */
    /* links the list does not take: another table's, none open */
    assert(!display_link_chain(FRONT, PACKETS, PACKETS) && !display_table_link(WORLD0 + 4, LOCALS));
    display_list_close();
    assert(!display_link_records(WORLD0 + 4, 0) && !display_table_open(LOCALS));
    /* full: what does not fit is counted, the rest drawn */
    display_list_open(WORLD0);
    mem_w32(PACKETS, 0x01000000u); mem_w32(PACKETS + 4, 0xE6000000u);
    for (uint32_t k = 0; k < DL_ITEMS + 10; ++k) assert(display_link_chain(WORLD0 + 4 * (1 + k % 4000), PACKETS, PACKETS));
    assert(g_dl_lost == 10 && s_dl.n == DL_ITEMS);
    for (uint32_t k = 0; k < DL_TABLES + 3; ++k) assert(display_table_open(LOCALS + 156 * k) == (k < DL_TABLES));
    assert(g_dl_lost == 10);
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
    printf("draw list: 1200 pictures, %ld events in the ordering table's order\n", events);
    return 0;
}
