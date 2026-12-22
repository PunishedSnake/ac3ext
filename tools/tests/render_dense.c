/* Host regression test. Synthetic data only. Build from the repository root:
   gcc -std=gnu11 -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing \
       -Igame -Igame/include tools/tests/render_dense.c game/platform/gte.c \
       game/core/mem.c -Wl,--gc-sections -lm -o /tmp/render_dense && /tmp/render_dense */
#include <assert.h>
#include "logic/flight_assist.h"
#include "logic/pose_pair.h"
#include "logic/ports/exe_a/far_terrain.c"
#include "logic/ports/exe_e/horizon.c"
#include "logic/ports/exe_c/model_draw.c"
#include "logic/ports/exe_c/model_polygons.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
u16 g_model_frac[256];
#include "logic/ports/exe_c/terrain_tiles.c"
struct ac3_state g_ac3;
#include "logic/settings.c"
void tv_note_entry(u32 entry, s32 x, s32 z) {}
int gte_terrain_tag;
s32 gte_x_squeeze = 65536, gte_fog_shift;
int tv_level(void) { return 0; }
int tv_tile_pos(s32 *x, s32 *z) { return 0; }
void tv_quad(const s32 x[4], const s32 z[4], u32 *a, u32 *b, u32 *c, u32 col[4]) { abort(); }
#include "logic/ports/exe_c/model_prepare.c"
static u8 map_models[512];
const u16 *far_grid_index(void) { return NULL; }
const u8 *far_grid_models(void) { return map_models; }
static int dirty, retired;
int display_far_vu_ok(void) { return 1; }
u32 read_geom_screen(void) { return 256; }
int g_terrain_fade; s32 g_terrain_near_cut = 28673;
void display_retire_geometry(void) { ++retired; }
void display_begin_world(u32 ot, u32 buf) { assert(buf < 2 && ot == 0x1000 + buf * 0x4000); }
void display_far_written(void) { ++dirty; }
void display_far_range(const void *p, u32 bytes) { assert(p && bytes); ++dirty; }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }

static void sparse_rows(void)
{
    const u32 grid = 0x40000, outline = 0x30000, out = 0x31000;
    g_ac3.sp = 0x801f0000;
    mem_w32(outline + 88, 4);
    mem_w32(outline + 92, 2);
    mem_w32(outline + 96, 15);
    mem_w32(outline + 100, 13);
    for (u32 j = 0; j < 2; ++j)
        for (u32 i = 0; i < 4; ++i) mem_w16(grid + j*512 + i*2, 1);
    mem_w16(grid, 0x8001);
    mem_w16(grid + 2, 0);
    assert(terrain_tile_list(grid, outline, out) == out + 7*12);
    assert(mem_r32(out + 8) == (K_FIRST_IN_ROW | 0x8001));
    assert(mem_r32(out + 12 + 8) == 0x00020001);
    assert(mem_r32(out + 24 + 8) == 0x08030001);
    assert(mem_r32(out + 36 + 8) == (K_FIRST_IN_ROW | 1));
    assert(mem_r32(out + 48 + 8) == 0x00020001);
    assert(mem_r32(out + 60 + 8) == 0x0e030001);
    assert(mem_r32(out + 72 + 8) == K_END_TILES);
}

static void packed_refs(void)
{
    FtModel model = {.nv = 6};
    for (int i = 0; i < 6; ++i)
        s_vpool[i] = (FtVertex){-32768 + i, 32767 - i, -i, 1};
    pack_model(&model);
    FarVertexRef *ref = &s_packed[model.packed];
    assert(model.packed == 1 && ref->tag == 0x30000003 && ref->nop == 0);
    assert(ref->unpack == 0x6d060000 && !((uintptr_t)(ref+1) & 15));
    assert(ref->address == ((uintptr_t)(ref+1) & 0x7ffffff0u));
    s16 lanes[24];
    memcpy(lanes, ref + 1, sizeof lanes);
    for (int i = 0; i < 6; ++i) {
        assert(lanes[4*i] == -32768+i && lanes[4*i+1] == 32767-i);
        assert(lanes[4*i+2] == -i && lanes[4*i+3] == 1);
    }
    model.nv = 3;
    pack_model(&model);
    assert(!model.packed && s_pused == 5);
    model.nv = 6;
    s_pused = 4093;
    pack_model(&model);
    assert(!model.packed && s_pused == 4093);
    s_pused = 1;
    memset(s_vpool, 0, 6*sizeof *s_vpool);
}

static void coverage(void)
{
    /* 32 tiles per band in either scan direction, plus one tile at the
     * boundary. Never publish a partial band after exhausting the list. */
    for (int reverse = 0; reverse < 2; ++reverse) {
        memset(s_sizes, 0, sizeof s_sizes);
        memset(s_vband, 0xff, sizeof s_vband);
        FtPick p = { 0, 0, FT_VBANDS };
        for (u32 j = 0; j < 2048; ++j) {
            u32 i = reverse ? 2047 - j : j;
            int k = pick_slot(&p, i / 32);
            if (k >= 0) s_vtile[k].nv = i;
        }
        assert(p.count == FT_VTILES && p.first_missing == 32);
        for (u32 b = 0; b < FT_VBANDS; ++b)
            assert(s_sizes[b] == (b < 32 ? 32 : 0));
        u32 seen[FT_VTILES] = {0};
        for (u32 b = 0; b < p.first_missing; ++b)
            for (u32 k = s_vband[b]; k != 0xffff; k = s_vnext[k]) {
                assert(k < FT_VTILES && s_vtile[k].nv / 32 == b);
                assert(!seen[s_vtile[k].nv]++);
            }
        for (u32 i = 0; i < FT_VTILES; ++i) assert(seen[i] == 1);
        assert(pick_slot(&p, 31) < 0 && p.first_missing == 31);
    }
}

static void bands(void)
{
    const u32 table = 0x10000;
    mem_w16(table + 32, 4094); /* solid fog */
    mem_w16(table, 3400);
    mem_w16(table + 2, 3600);
    assert(detail_entry(table, 28672) == 3599);
    mem_w16(table + 4, 3800);
    s_near_limit = detail_entry(table, 28672);
    assert(s_near_limit == 3799); /* 3600 itself precedes the upload */
    s_nbands = 4;
    s_band_slot[0] = 4094; s_band_slot[1] = 3800;
    s_band_slot[2] = 3600; s_band_slot[3] = 3400;
    index_bands();
    assert(band_entry(4093) == 3799 && band_entry(3600) == 3799);
    assert(band_entry(3599) == 3599 && band_entry(3300) == 3399);
    s_near_limit = 4093;
    s_nlive = 1;
    s_nframe[0].r[2][2] = 1;
    s_model[0] = (FtModel){ .addr = 1, .nv = 3, .nq = 64 };
    for (int i = 0; i < 64; ++i) {
        s_qc[i][2] = 8 * i;
        s_vq[i][0] = i;
    }
    s_nbands = 17;
    for (int i = 0; i < 17; ++i) s_band_slot[i] = 1051 - 3 * i;
    index_bands();
    for (int s = 0; s <= 4093; ++s) {
        const int e = band_entry(s);
        assert(e >= s && e <= 4093);
        for (int i = 0; i < 17; ++i)
            assert((e < s_band_slot[i]) == (s < s_band_slot[i]));
    }
    assert(near_vu_tile(0, 1, 0, 0, 8000 - 128));
    assert(s_nn == 18 && dirty == 1);
    int seen[64] = {0};
    for (u32 i = 0; i < s_nn; ++i) {
        FarVuTile *t = &s_ntile[0][i];
        assert(!((uintptr_t)t->quads & 15));
        for (u32 j = 0; j < t->nq; ++j) {
            u32 id = t->quads[j * FAR_VU_QUAD_WORDS];
            assert(id < 64 && s_nslot[0][i] == band_entry(1000 + id));
            if (j) assert(t->quads[(j-1) * FAR_VU_QUAD_WORDS] < id);
            ++seen[id];
        }
    }
    for (int i = 0; i < 64; ++i) assert(seen[i] == 1);
    assert(s_nq < 80 && s_ntile[0][0].quads == (const uint32_t *)s_vq[0]);
    s_nn = s_nq = 0;
    g_near_bands = 0;
    assert(!near_vu_tile(0, 1, 0, 0, 7872) && !s_nn && !s_nq);
    g_near_bands = 1;
    assert(near_vu_tile(0, 1, 0, 0, 12000));
    assert(s_nn == 1 && s_ntile[0][0].nq == 64 && !s_nq);
    s_model[0].mat_over = 1;
    g_near_local = 0;
    assert(!near_vu_tile(0, 1, 0, 0, 7872) && s_nn == 1);
    g_near_local = 1;
    s_nn = 0;
    for (u32 i = 0; i < 64; ++i) {
        s_vq[i][2] = i << 16;
        s_vq[i][8] = 0x100 | (i & 7);
    }
    assert(near_vu_tile(0, 1, 0, 0, 7872) && s_nn == 18);
    for (u32 i = 0; i < s_nn; ++i) {
        FarVuTile *t = &s_ntile[0][i];
        assert(t->local_mats && !t->material_mask);
        for (u32 j = 0; j < t->nq; ++j) {
            const uint32_t *q = t->quads + j * FAR_VU_QUAD_WORDS;
            assert(q[8] == (0x100 | (j & 7)));
            assert(s_vq[q[0]][8] == (0x100 | (q[0] & 7)));
        }
    }
    s_nn = s_nq = 0;
    assert(near_vu_tile(0, 1, 0, 0, 12000) && s_ntile[0][0].local_mats);
    s_model[0].nq = 4097;
    assert(!near_vu_tile(0, 1, 0, 0, 7872) && s_nn == 1);
}

/* The map's material tables: over random maps every model with no more than
 * FAR_VU_MATS opaque materials finds them all in its table and is decoded
 * with its numbers, the others keep their own, and a map of one table's
 * worth has none; then the order a list of tiles is drawn in */
static void tables(void)
{
    u32 r = 77;
    #define RND(n) ((r = r * 1664525u + 1013904223u), (u32)((r >> 8) % (n)))
    const u32 pointers = 0x80040000u;
    u32 most = 0, alone = 0, shared = 0;
    for (int map = 0; map < 40; ++map) {
        const u32 materials = map < 4 ? 8 : 9 + RND(150), nmodels = 1 + RND(120);
        u32 at = 0x80050000u;
        memset(map_models, 0, sizeof map_models);
        for (u32 i = 1; i <= nmodels; ++i) {
            const u32 addr = at, stream = addr + 20;
            mem_w32(pointers + 4 * i, addr);
            map_models[i] = 1;
            mem_w32(addr + 4, stream);
            mem_w32(stream, 6);
            for (u32 k = 0; k < 10; ++k) mem_w32(stream + 4 + 4 * k, RND(0x1000000));
            u32 list = stream + 44;
            const u32 base = RND(materials), span = 1 + RND(map & 1 ? 5 : 11), glass = map > 30 && !RND(20);
            for (u32 k = 0; k < 2; ++k) {
                const u32 n = RND(9), stride = k ? 48 : 36;
                mem_w32(addr + 12 + 4 * k, list);
                mem_w32(list, n);
                for (u32 q = 0, p = list + 4; q < n; ++q, p += stride) {
                    const u32 m = (base + RND(span)) % materials;
                    mem_w32(p + 16, 0x05030201u); mem_w32(p + 20, (256 + m / 3) << 22 | 20u << 16); mem_w32(p + 24, (6 + m % 3) << 16); mem_w32(p + 28, 0);
                    mem_w32(p + 32, 0x2C000000u | (glass ? 0x02000000u : 0));
                    for (u32 c = 0; k && c < 3; ++c) mem_w32(p + 36 + 4 * c, 0);
                }
                list += 4 + n * stride;
            }
            at = (list + 3) & ~3u;
        }
        assert(at < 0x80100000u);
        ++g_map_generation;
        models_sync(1, pointers, map);
        assert(map >= 4 || (!g_tables && !g_table_alone));
        assert(g_tables <= FT_TABLES);
        most = AC3_MAX(most, g_tables);
        for (u32 i = 1; i <= nmodels; ++i) {
            const FtModel *m = model_of(i, mem_r32(pointers + 4 * i));
            assert(m && (!m->table || !m->mat_over) && (!g_tables || m->table || !m->nq || m->mat_over || m->material_mask));
            u32 key[24], op[24], n = 0;
            int glass = 0;
            for (u32 q = 0; q < m->nq; ++q) {
                const u32 *w = s_vq[m->q0 + q], k = (w[2] >> 16) | (w[1] & 0xFFFF0000u), o = (w[4] >> 24) & 3, id = w[8] & 255;
                glass |= o & 2;
                u32 j = 0;
                while (j < n && (key[j] != k || op[j] != o)) ++j;
                if (j == n) { key[n] = k; op[n++] = o; }
                if (!m->table) continue;
                assert(id < s_table_n[m->table - 1] && s_table[m->table - 1].key[id] == k && s_table[m->table - 1].op[id] == o && (m->material_mask >> id & 1));
            }
            assert(!m->table || (n <= FAR_VU_MATS && !glass && g_tables));
            if (g_tables && n && n <= FAR_VU_MATS && !glass && g_tables < FT_TABLES) assert(m->table);
            if (m->table) ++shared; else if (g_tables) ++alone;
        }
    }
    assert(most > 10 && shared > 1000 && alone > 20);
    /* the order: those that fade by their depth, then by table, equal ones as they came */
    static FarVuTile from[600], to[600];
    for (int t = 0; t < 50; ++t) {
        const u32 n = 1 + RND(600);
        for (u32 i = 0; i < n; ++i) {
            from[i] = (FarVuTile){ .o = { (float)i, 0, (float)RND(20000) }, .table = (uint16_t)(RND(4) ? 1 + RND(FT_TABLES) : 0) };
            from[i].fade = from[i].o[2] > 12000 ? far_vu_fade(from[i].o[2], 18000) : 0;
        }
        assert(order_by_table(from, to, n) || n < 3);
        for (u32 i = 1; i < n && n >= 3; ++i) {
            const u32 a = far_vu_order(&to[i - 1]), b = far_vu_order(&to[i]);
            assert(a < b || (a == b && to[i - 1].o[0] < to[i].o[0]));
            assert(b < FAR_VU_ORDERS);
            if (to[i].fade && to[i - 1].fade) assert(to[i].o[2] < to[i - 1].o[2] + 2048 || (to[i].fade == 4 && to[i - 1].fade == 4) || (to[i].fade == 1 && to[i - 1].fade == 1));
        }
        if (n >= 3) assert(!order_by_table(to, from, n));
    }
    #undef RND
    memset(map_models, 0, sizeof map_models);
    ++g_map_generation;
}

/* Every setting takes each of its values from AC3EXT.CFG and holds the
 * others to its range (a mask past 255 values once wrapped to -1) */
static void setting_values(void)
{
    for (int i = 0; i < SETTING_COUNT; ++i) {
        const int n = k_settings[i].count, def = k_settings[i].def;
        assert(n > 0 && def < n);
        const int tries[] = { 0, 1, def, n / 2, n - 1, n, n + 100, -1, -5000, 1 << 20 };
        for (unsigned t = 0; t < sizeof tries / sizeof tries[0]; ++t) {
            char line[96];
            snprintf(line, sizeof line, "%s=%d", k_settings[i].key, tries[t]);
            assert(settings_parse_line(line));
            assert(g_setting[i] == AC3_CLAMP(tries[t], 0, n - 1));
        }
        g_setting[i] = def;
    }
    assert(k_settings[SET_NATIVE_BATCH].count == 32768);
}

/* The second terrain view (g_second_view): on in the first one's list and
 * arena, up to where the far tiles' tail starts; refused in another picture */
static void second_view(void)
{
    const u32 world = 0x80020000u;
    mem_w32(G_WORLD, world);
    mem_w32(world + 16, 0x80030000u); mem_w32(world + 12, 77);
    s_model[0].nq = 64; s_model[0].mat_over = 0;
    s_nbuf = 0; s_nn = s_nq = 0; s_nq_end = NQ_MAX; s_nlive = 1;
    s_nview_ot = 0x80030000u; s_nview_tick = 77;
    assert(near_vu_tile(0, 1, 0, 0, 7872));
    const u32 n = s_nn, q = s_nq;
    s_nlive = 0;
    s_nq_end = (q + 80) & ~3u;                       /* (the tail) */
    g_second_view = 1;
    g_second_vu = 0; assert(!near_vu_begin() && !s_nlive); g_second_vu = 1;
    mem_w32(world + 12, 78); assert(!near_vu_begin()); mem_w32(world + 12, 77);
    mem_w32(world + 16, 0x80034000u); assert(!near_vu_begin()); mem_w32(world + 16, 0x80030000u);
    assert(near_vu_begin() && s_nlive && s_nn == n && s_nq == q);
    assert(near_vu_tile(0, 1, 0, 0, 7872) && s_nn == 2 * n && s_nq <= s_nq_end);
    for (u32 i = 0; i < n; ++i) {
        assert(s_nslot[0][n + i] == (s_nslot[0][i] | NEAR_PLAIN));
        assert(s_ntile[0][n + i].nq == s_ntile[0][i].nq);
        assert(!memcmp(s_ntile[0][n + i].quads, s_ntile[0][i].quads, 4u * FAR_VU_QUAD_WORDS * s_ntile[0][i].nq));
    }
    const u32 spills = g_quad_spills, full = s_nq;
    assert(!near_vu_tile(0, 1, 0, 0, 7872) && g_quad_spills == spills + 1 && s_nq == full && s_nn == 2 * n);
    g_second_view = 0; s_nq_end = NQ_MAX; s_nlive = 0; s_nn = s_nq = 0;
}

int gte_poly_notes_given(int notes, const uint8_t *frac, const uint16_t *own, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z);
int gte_packet_take(uint32_t cmd_addr, int n, uint8_t f[4], uint16_t z[4]);
void gte_stage_begin(void);
extern uint32_t g_stage_notes_full;
extern int gte_note_on, gte_subpixel_on;
/* What a staged polygon knows of its corners against what their whole
 * pixels say: another object projected to the same pixel changes nothing */
static void corner_notes(void)
{
    const u32 at = GR_STAGE_BASE + 0x40 + 4;
    const u16 fr[4] = { 0x100 | 0x21, 0x100 | 0x43, 0x100 | 0x65, 0x100 | 0x87 }, z[4] = { 4000, 4100, 4200, 4300 };
    uint8_t f[4]; uint16_t own[4]; int fx[4], fy[4], tz, vz[4];
    gte_note_on = gte_subpixel_on = 1;
    gte_stage_begin();
    assert(!gte_packet_take(at, 4, f, own));
    gte_packet_note_depth(at, fr, z, 4, NOTE_DEPTH_OWN);
    gte_packet_note_depth(at + 0x30, fr, NULL, 4, NOTE_DEPTH_ENTRY);
    gte_packet_note(at + 0x60, fr, 4);
    gte_packet_note_depth(at + 0x90, NULL, z, 3, NOTE_DEPTH_OWN);
    const u16 part[4] = { 0x121, 0, 0x165, 0x187 };
    gte_packet_note(at + 0xC0, part, 4);                                      /* (incomplete: as if none) */
    gte_packet_note_depth(at + 0xF0, part, z, 4, NOTE_DEPTH_OWN);
    /* corners on pixels where the player's aircraft was projected last, SZ 240 */
    u32 xy[4];
    for (int i = 0; i < 4; ++i) {
        xy[i] = (u32)(10 + i) << 16 | (u32)(20 + i);
        g_gte_file[14] = 0;
        extern void gte_note_vertex(uint32_t key, int fx, int fy);
        gte_note_vertex(xy[i], 9, 9);
    }
    int k = gte_packet_take(at, 4, f, own);
    assert(k == (NOTE_FRACTIONS | NOTE_DEPTH_OWN) && !gte_packet_take(at, 4, f, own));
    for (int i = 0; i < 4; ++i) { f[i] = (u8)fr[i]; own[i] = z[i]; }
    int r = gte_poly_notes_given(k, f, own, xy, 4, fx, fy, &tz, vz);
    assert(r == (4 | 0xF0 | 0x100) && tz == -1);
    for (int i = 0; i < 4; ++i) assert(vz[i] == z[i] && fx[i] == (fr[i] & 15) && fy[i] == ((fr[i] >> 4) & 15));
    r = gte_poly_notes_given(k | NOTE_TERRAIN, f, own, xy, 4, fx, fy, &tz, vz);
    assert((r & 0x200) && tz == 4300);
    k = gte_packet_take(at + 0x30, 4, f, own);
    assert(k == (NOTE_FRACTIONS | NOTE_DEPTH_ENTRY));
    gte_poly_notes_given(k, f, own, xy, 4, fx, fy, &tz, vz);
    for (int i = 0; i < 4; ++i) assert(vz[i] == -1 && fx[i] == (fr[i] & 15));
    k = gte_packet_take(at + 0x60, 4, f, own);
    assert(k == NOTE_FRACTIONS);
    gte_poly_notes_given(k, f, own, xy, 4, fx, fy, &tz, vz);
    for (int i = 0; i < 4; ++i) assert(vz[i] == 0);                            /* (by position: whatever is there) */
    k = gte_packet_take(at + 0x90, 3, f, own);
    assert(k == NOTE_DEPTH_OWN);
    r = gte_poly_notes_given(k, f, own, xy, 3, fx, fy, &tz, vz);
    assert((r & 15) == 3 && !(r & 0x100));
    for (int i = 0; i < 3; ++i) assert(vz[i] == z[i] && fx[i] == 9);           /* (fractions by position) */
    assert(!gte_packet_take(at + 0xC0, 4, f, own));
    assert(gte_packet_take(at + 0xF0, 4, f, own) == NOTE_DEPTH_OWN);
    /* the next stage starts clean; more polygons than notes: the rest by position, counted */
    gte_packet_note_depth(at, fr, z, 4, NOTE_DEPTH_OWN);
    gte_stage_begin();
    assert(!gte_packet_take(at, 4, f, own));
    const u32 before = g_stage_notes_full;
    for (u32 i = 0; i < 3072 + 5; ++i) gte_packet_note_depth(GR_STAGE_BASE + 16 * i + 4, fr, z, 4, NOTE_DEPTH_OWN);
    assert(g_stage_notes_full == before + 5 && !gte_packet_take(GR_STAGE_BASE + 16 * 3073 + 4, 4, f, own));
    assert(gte_packet_take(GR_STAGE_BASE + 16 * 3071 + 4, 4, f, own) == (NOTE_FRACTIONS | NOTE_DEPTH_OWN));
    gte_stage_begin();
    /* a packet in guest RAM: the same by its address, once, never from a
     * picture more than two lists old, never another packet's */
    extern int gte_poly_notes(uint32_t cmd_addr, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z);
    extern void gte_subpixel_frame(void);
    extern uint32_t g_guest_own_polys, g_guest_entry_polys, g_guest_notes_lost;
    const u32 guest = 0x80123404u;
    gte_packet_note_depth(guest, fr, z, 4, NOTE_DEPTH_OWN);
    r = gte_poly_notes(guest & 0xFFFFFF, xy, 4, fx, fy, &tz, vz);
    assert(r == (4 | 0xF0 | 0x100 | 0x400) && tz == -1 && g_guest_own_polys == 1);
    for (int i = 0; i < 4; ++i) assert(vz[i] == z[i] && fx[i] == (fr[i] & 15) && fy[i] == ((fr[i] >> 4) & 15));
    r = gte_poly_notes(guest & 0xFFFFFF, xy, 4, fx, fy, &tz, vz);           /* (taken: by position now) */
    assert(!(r & 0x400) && vz[0] != z[0]);
    gte_packet_note_depth(guest, fr, NULL, 4, NOTE_DEPTH_ENTRY);
    r = gte_poly_notes(guest & 0xFFFFFF, xy, 4, fx, fy, &tz, vz);
    assert((r & 0x400) && g_guest_entry_polys == 1);
    for (int i = 0; i < 4; ++i) assert(vz[i] == -1);
    gte_packet_note_depth(guest, NULL, z, 3, NOTE_DEPTH_OWN);                   /* (no fractions: by position, the depths its own) */
    r = gte_poly_notes(guest & 0xFFFFFF, xy, 3, fx, fy, &tz, vz);
    assert((r & 0x400) && !(r & 0x100) && vz[2] == z[2]);
    gte_packet_note_depth(guest, fr, z, 4, NOTE_DEPTH_OWN);
    assert(!(gte_poly_notes((guest + 0x8000) & 0xFFFFFF, xy, 4, fx, fy, &tz, vz) & 0x400));
    gte_packet_note_depth(guest + 0x8000, fr, z, 4, NOTE_DEPTH_OWN);
    assert(g_guest_notes_lost == 1 && !(gte_poly_notes(guest & 0xFFFFFF, xy, 4, fx, fy, &tz, vz) & 0x400));
    for (int k = 0; k < 3; ++k) gte_subpixel_frame();
    assert(!(gte_poly_notes((guest + 0x8000) & 0xFFFFFF, xy, 4, fx, fy, &tz, vz) & 0x400));
    gte_note_on = gte_subpixel_on = 0;
}

static void streams(void)
{
    u32 start[64] = {0}, expected[64];
    start[32] = start[34] = start[36] = 4096;
    start[39] = 20000;
    start[58] = 256;
    gte_fast_on = 1;
    for (int i = 4; i < 1200; ++i) ram[i] = (u8)(i * 37);
    for (int n = 1; n <= 165; ++n) {
        mem_w32(0x80000000u, n);
        u8 buf[1024];
        u16 frac[256];
        for (g_model_stream = 0; g_model_stream <= 1; ++g_model_stream) {
            memcpy(g_gte_file, start, sizeof start);
            memset(scratch, 0x55, sizeof scratch);
            memset(g_model_frac, 0x55, sizeof g_model_frac);
            model_project_vertices(0x80000000u, MEM_SCRATCH_BASE, false);
            if (!g_model_stream) {
                memcpy(expected, g_gte_file, sizeof expected);
                memcpy(buf, scratch, sizeof buf);
                memcpy(frac, g_model_frac, sizeof frac);
            } else {
                assert(!memcmp(expected, g_gte_file, sizeof expected));
                assert(!memcmp(buf, scratch, sizeof buf));
                assert(!memcmp(frac, g_model_frac, sizeof frac));
            }
        }
    }
}

static int submitted;
int g_native_polys = 1;
void ot_link(u32 ot, u32 packet) { abort(); } /* native cases must never fall back */
void display_native_poly(u32 ot, u32 slot, const u32 *words, u32 n, const u16 *frac, s32 depth,
                         u32 fade, const u16 *vz, u32 band)
{
    assert(depth == 512 && (n == 9 || n == 12));
    ++submitted;
}

static void thin_faces(void)
{
    const u32 work = MEM_SCRATCH_BASE, list = 0x80001000u;
    memset(scratch, 0, sizeof scratch);
    mem_w32(work + 8, list);
    mem_w32(list, 1);
    mem_w32(work + 16, 0);
    mem_w32(work + 20, 10);
    mem_w32(work + 24, 5);
    mem_w32(work + 28, 8);
    for (int i = 0; i < 4; ++i) {
        mem_w16(work + 676 + 2 * i, 512);
        g_model_frac[i] = 0x100;
    }
    gte_ctc2(29, 341);
    mem_w32(list + 8, 0x00020100);
    g_model_frac[2] = 0x180;
    g_model_subpixel_cull = 0;
    model_stored_triangles(work);
    assert(submitted == 0);
    g_model_subpixel_cull = 1;
    model_stored_triangles(work);
    assert(submitted == 1);
    mem_w32(list + 8, 0x00010200);
    model_stored_triangles(work);
    assert(submitted == 1);
    /* Only the second half of this strip faces the viewer. */
    mem_w32(list + 8, 0x03020100);
    g_model_frac[2] = 0x100;
    g_model_frac[3] = 0x180;
    model_stored_quads(work);
    assert(submitted == 2);
}

/* Compare all registers, including the colour FIFO, saturation and
 * overflow flags, for full-range inputs and normal gameplay ranges. */
static void lighting(void)
{
    u32 seed = 0xc300u, input[64], ref[64];
    for (int i = 0; i < 50000; ++i) {
        for (int j = 0; j < 64; ++j) {
            seed = seed * 1664525u + 1013904223u;
            input[j] = seed;
            if (i & 1) input[j] &= 0x0fff0fffu;
            if (i == 0) input[j] = 0x80008000u;
            if (i == 1) input[j] = 0x7fff7fffu;
        }
        gte_fast_on = 1;
        memcpy(g_gte_file, input, sizeof input);
        gte_op_slow(0x480012u);
        memcpy(ref, g_gte_file, sizeof ref);
        memcpy(g_gte_file, input, sizeof input);
        gte_k_480012();
        assert(!memcmp(ref, g_gte_file, sizeof ref));
        static const struct { u32 op; void (*run)(void); } cases[] = {
#define CHECK_OP(x) {0x##x##u, gte_k_##x}
            CHECK_OP(486012), CHECK_OP(49E012), CHECK_OP(4A6412), CHECK_OP(496012),
            CHECK_OP(48E012), CHECK_OP(41E012), CHECK_OP(158002D), CHECK_OP(168002E),
            CHECK_OP(780010), CHECK_OP(F8002A), CHECK_OP(4DA412), CHECK_OP(1400006),
            CHECK_OP(190003D), CHECK_OP(198003D), CHECK_OP(980011), CHECK_OP(A00428),
            CHECK_OP(A80428), CHECK_OP(1A8003E), CHECK_OP(108041B), CHECK_OP(680029), CHECK_OP(178000C)
#undef CHECK_OP
        };
        for (unsigned j=0; j<sizeof cases/sizeof cases[0]; ++j) {
            memcpy(g_gte_file,input,sizeof input);
            gte_op_slow(cases[j].op);
            memcpy(ref,g_gte_file,sizeof ref);
            memcpy(g_gte_file,input,sizeof input);
            cases[j].run();
            if (memcmp(ref,g_gte_file,sizeof ref)) { fprintf(stderr,"op %x case %d\n",cases[j].op,i); abort(); }
        }
        if (i % 5 == 0) { input[2] = input[0]; input[3] = input[1] ^ 0xffff0000u; }
        if (i % 7 == 0) { input[4] = input[2]; input[5] = input[3]; }
        if (i % 11 == 0) { input[4] = input[0]; input[5] = input[1] ^ 0xAAAA0000u; }
        /* Carry the normal across a lighting change at a list boundary. */
        if (i % 13 < 2) input[0] = input[1] = 0;
        gte_light_list(1);
        for (int pass = 0; pass < 4; ++pass) {
            const int triple = pass == 1 || pass == 2;
            if (pass == 2) {
                input[6] ^= 0xA5000000u;
                input[20] ^= 0x5555u;
                input[21] ^= 0xAAAAu;
                input[22] ^= 0xFFFFFFFFu;
            }
            if (pass == 3) {
                input[0] = input[4];
                input[1] = input[5];
            }
            memcpy(g_gte_file, input, sizeof input);
            gte_op_slow(triple ? 0xD80420u : 0xC8041Eu);
            memcpy(ref, g_gte_file, sizeof ref);
            memcpy(g_gte_file, input, sizeof input);
            if (triple) gte_k_D80420();
            else gte_k_C8041E();
            assert(!memcmp(ref, g_gte_file, sizeof ref));
        }
        gte_light_list(0);
        memcpy(g_gte_file, input, sizeof input);
        gte_k_C8041E();
        assert(!memcmp(ref, g_gte_file, sizeof ref));
    }
    extern uint32_t g_light_list_hits, g_light_list_misses;
    assert(g_light_list_hits >= 50000 && g_light_list_misses >= 50000);
}

static void colours(void)
{
    FarVuFrame f;
    u32 q[18 * FAR_VU_QUAD_WORDS] = {0};
    for (u32 i = 0; i < 18; ++i) {
        u32 *at = q + i * FAR_VU_QUAD_WORDS;
        at[1] = (i / 2) << 16;
        at[2] = 9u << 16;
        at[4] = i << 24;
        at[8] = 0xab00;
    }
    for (u32 i = 0; i < 18;) {
        u32 *at = q + i * FAR_VU_QUAD_WORDS;
        const u32 n = far_material_run(&f, at, at, 18 - i);
        assert(n == (i == 16 ? 2 : 8));
        assert(far_material_run(&f, at, NULL, 18 - i) == n);
        for (u32 j = 0; j < n; ++j) {
            assert(at[j * FAR_VU_QUAD_WORDS + 8] == (0xab00 | j));
            assert(f.mat_key[j] == (((i + j) / 2) << 16 | 9));
            assert(f.mat_op[j] == ((i + j) & 3));
        }
        i += n;
    }
    const u32 w = 0x12000;
    mem_w32(w + 248, 0x101010);
    mem_w32(w + 252, 0x202020);
    mem_w32(w + 256, 0x303030);
    g_view_distance = 0;
    dark_sky_ramp(w, 256, 2);
    assert(!mem_r16(w + 46));
    g_view_distance = 1;
    dark_sky_ramp(w, 256, 2);
    assert(mem_r16s(w + 54) == -1535 && mem_r16s(w + 46) == -3070);
    assert(!mem_r16(w + 62));
    g_setting[SET_SMOOTH_SKY] = 1;
    mem_w16(w + 46, (u16)-8192);
    dark_sky_ramp(w, 256, 2);
    assert(mem_r16s(w + 46)==-8192 && mem_r16s(w + 54)==-3455 && !mem_r16(w + 62));
    assert(mem_r32(w + 252)==0x202020);
    for (int i = 0; i < 2; ++i) {
        mem_w32(w + 252, i ? 0x282828 : 0x181818);
        mem_w16(w + 54, (u16)-4096);
        dark_sky_ramp(w, 256, 2);
        assert(mem_r16s(w + 54) == (i ? -2560 : -5632));
        assert(mem_r16s(w + 46) == -8192 && !mem_r16(w + 62));
    }
    mem_w32(w + 252, 0x303030);
    mem_w16(w + 54, (u16)-1535);
    dark_sky_ramp(w, 256, 2);
    assert(mem_r16s(w + 54)==-1535);
    g_setting[SET_RENDER_RECOVERY]=32;
    mem_w16(w + 54,(u16)-4096);
    dark_sky_ramp(w,256,2);
    assert(mem_r16s(w+54)==-2560 && mem_r16s(w+46)==-8192 && !mem_r16(w+62));
    mem_w32(w+248,0x303030);
    dark_sky_ramp(w,256,2);
    assert(mem_r16s(w+54)==-2560);
    /* Equal RGB distance. Green below deserves more height than blue above. */
    mem_w32(w+248,0); mem_w32(w+252,0x200000); mem_w32(w+256,0x202000);
    mem_w16(w+54,(u16)-4096);
    dark_sky_ramp(w,256,2);
    assert(mem_r16s(w+54)==-5632 && mem_r32(w+252)==0x200000);
    mem_w32(w+256,0x303030);
    g_setting[SET_RENDER_RECOVERY]=0;
    mem_w32(w + 252, 0x202020);
    g_setting[SET_SMOOTH_SKY] = 0;
    s32 prev = -1535;
    for (int level = 48; level <= 80; ++level) {
        mem_w32(w + 248, level);
        mem_w16(w + 46, 0);
        mem_w16(w + 54, 0);
        dark_sky_ramp(w, 256, 2);
        s32 y = mem_r16s(w + 54);
        assert(y >= prev && y - prev <= 48);
        prev = y;
    }
    mem_w32(w + 248, 0xff0000);
    mem_w16(w + 46, 0);
    dark_sky_ramp(w, 256, 2);
    assert(!mem_r16(w + 46));
    g_view_distance = 0;
}

/* A patch of three quarters of the lines, 24 tiles wide, four quads per tile. The first list stays
 * live while the second replays every key. No victim may touch it. */
#define PATCH (NVC * 3 / 4)
static int dense_patch(int wide)
{
    int slots[PATCH], held = 0;
    g_near_wide = wide;
    memset(s_nvc, 0, sizeof s_nvc);
    memset(s_nvc_pins, 0, sizeof s_nvc_pins);
    for (int list = 0; list < 2; ++list) {
        for (int i = 0; i < PATCH; ++i) {
            const NvCache tile = {i % 24 - 12, i / 24 - PATCH / 48, 0x123400 + (i % 7) * 64, 42};
            int hit;
            const int id = near_cache_slot(tile, cache_span(4), &hit);
            if (!list) {
                slots[i] = id;
                assert(!hit);
                if (id < 0) continue;
                assert(!cache_pinned(id));
                s_nvc[id] = tile;
                ++held;
            } else {
                assert(id == slots[i] && hit == (id >= 0));
                if (id < 0) continue;
                assert(!memcmp(&s_nvc[id], &tile, sizeof tile));
            }
            s_nvc_pins[list][id >> 5] |= near_pin_mask(id, 1);
        }
    }
    memset(s_nvc_pins, 0, sizeof s_nvc_pins);
    memset(s_nvc, 0, sizeof s_nvc);
    return held;
}

static void detail_lifetime(void)
{
    const NvCache tile = {-3, 7, 42, 1};
    int cached;
    u32 rounded = 0, packed = 0;
    for (u32 n = 1; n <= 64; ++n) {
        g_compact_spans = 0;
        rounded += cache_span(n);
        g_compact_spans = 1;
        const u32 span = cache_span(n);
        packed += span;
        for (u32 h = 0; h < NVC; ++h)
            for (u32 p = 0; p < 8; ++p) {
                u32 id = cache_probe(h, p, span, span);
                assert(id+span <= NVC && (id&31)+span <= 32);
                assert((id&31)%span == 0);
                assert(__builtin_popcount(near_pin_mask(id,span)) == span);
            }
        assert(span * NVC_Q >= n && span <= 16 && span * NVC_Q - n < 4);
    }
    printf("1..64 quad requests in four-quad cells %u -> %u\n",rounded,packed);
    assert(packed == 544 && packed < rounded);
    for (u32 span = 1; span <= 16; span *= 2) {
        memset(s_nvc, 0, sizeof s_nvc);
        memset(s_nvc_pins, 0, sizeof s_nvc_pins);
        g_near_wide = 0;
        for (int i = 0; i < 4; ++i) {
            int id = near_cache_slot(tile, span, &cached);
            assert(id >= 0 && !cached && !(id & (span - 1)));
            s_nvc_pins[i & 1][id >> 5] |= 1u << ((id + span - 1) & 31);
        }
        assert(near_cache_slot(tile, span, &cached) < 0);
        g_near_wide = 1;
        int id = near_cache_slot(tile, span, &cached);
        assert(id >= 0 && !cached);
        for (u32 j = 0; j < span; ++j) s_nvc[id + j] = tile;
        memset(s_nvc_pins, 0, sizeof s_nvc_pins);
        assert(near_cache_slot(tile, span, &cached) == id && cached);
    }
    memset(s_nvc, 0, sizeof s_nvc);
    int slot = near_cache_slot(tile, 8, &cached);
    assert(slot >= 0 && !(slot & 7) && !cached);
    for (int j = slot; j < slot+8; ++j) s_nvc[j] = tile;
    s_nvc_pins[1][slot >> 5] |= 1u << ((slot+4) & 31);
    assert(near_cache_slot(tile, 8, &cached) == slot && cached);
    ++s_nvc[slot+5].gen;
    assert(near_cache_slot(tile, 8, &cached) != slot && !cached);
    memset(s_nvc_pins, 0xff, sizeof s_nvc_pins);
    assert(near_cache_slot(tile, 8, &cached) < 0 && !cached);
    memset(s_nvc_pins, 0, sizeof s_nvc_pins);

    /* Competing one-quad tiles. A tag hit in a later probe beats a
     * reusable but stale primary once this arena has retired. */
    s_detail_frame = 1;
    g_detail_wide = 0;
    DetailCell *first = detail_single(0, -32, 16, 42, 3, 2);
    assert(first);
    first->frame = 1;
    assert(!detail_single(0, -32, 16, 42, 3, 2));
    g_detail_wide = 1;
    DetailCell *alt = detail_single(0, -32, 16, 42, 3, 2);
    assert(alt && alt != first);
    *alt = (DetailCell){.x=-32, .z=16, .addr=42, .gen=s_nvc_gen, .frame=1, .index=3, .level=2};
    for (int i = 0; i < 2; ++i) {
        DetailCell *other = detail_single(0, -32, 16, 42, 3, 2);
        assert(other && other != first && other != alt);
        other->frame = 1;
    }
    assert(!detail_single(0, -32, 16, 42, 3, 2));
    g_cache_rescue = 1;
    assert(detail_single(0,-32,16,42,3,2) && g_rescue_detail);
    g_cache_rescue = 0;
    assert(detail_single(1, -32, 16, 42, 3, 2));
    ++s_detail_frame;
    assert(detail_single(0, -32, 16, 42, 3, 2) == alt);
    assert(detail_single(0, -32, 16, 42, 4, 2) == first);

    DetailTag tags[NVC] = {0}, key = {1, 1, 42, 3, 2, 37, -5, 6};
    int hit;
    int id = detail_slot(tags, key, 16, &hit);
    assert(id >= 0 && !(id & 15) && !hit);
    for (int i = 0; i < 16; ++i) tags[id+i] = key;
    assert(detail_slot(tags, key, 16, &hit) != id && !hit);
    ++key.frame;
    assert(detail_slot(tags, key, 16, &hit) == id && hit);
    ++tags[id+6].gen;
    detail_slot(tags, key, 16, &hit);
    assert(!hit);
    for (int i = 0; i < NVC; ++i) tags[i].frame = key.frame;
    assert(detail_slot(tags, key, 16, &hit) == -1 && !hit);
    g_cache_rescue=1;
    assert(detail_slot(tags,key,16,&hit)==-1 && !hit);
    u32 free_id=cache_probe((u32)key.x*17u+(u32)key.z*61u,8,16,16);
    for (u32 j=0;j<16;++j) tags[free_id+j]=(DetailTag){0};
    assert(detail_slot(tags,key,16,&hit)==(int)free_id && !hit);
    g_cache_rescue=0;
    for (u32 pass=1;pass<=6;pass++) {
        tail_begin(0);
        key.frame=s_tail_pass[0];
        if (pass==3) s_near_written[0]=1001;
        if (pass==4) s_near_written[0]=1000;
        if (pass==5) key.gen++;
        if (pass==6) key.x++;
        assert(tail_match(0,1000,key)==(pass==2 || pass==4));
    }
    tail_begin(1);
    key.frame=s_tail_pass[1];
    assert(!tail_match(1,1000,key));
    tail_begin(1);
    tail_begin(1);
    key.frame=s_tail_pass[1];
    assert(!tail_match(1,1000,key));
    s_tail_pass[1]=~0u;
    tail_begin(1);
    key.frame=s_tail_pass[1];
    assert(!tail_match(1,1000,key));
    memset(s_near_written,0,sizeof s_near_written);
}

#include "render_records.h"
int main(void)
{
    setting_values();
    settings_defaults();
    assert(g_setting[SET_RENDER_BATCH] == 127 && !g_setting[SET_SMOOTH_SKY]);
    assert(!g_setting[SET_TEXCACHE]);
    assert(settings_parse_line("render_batch=0") && !g_setting[SET_RENDER_BATCH]);
    assert(settings_parse_line("smooth_sky=1") && g_setting[SET_SMOOTH_SKY]);
    char cfg[1024];
    assert(settings_format(cfg, sizeof cfg) < sizeof cfg - 1);
    assert(strstr(cfg, "render_batch=0\n") && strstr(cfg, "smooth_sky=1\n"));
    settings_defaults();
    const int base = dense_patch(0);
    const int wide = dense_patch(1);
    g_cache_rescue = 1;
    const int rescue = dense_patch(1);
    printf("4-quad patch, pressure probes %d -> %d of %d\n",wide,rescue,PATCH);
    assert(rescue >= wide && g_rescue_near);
    g_cache_rescue = 0;
    assert(base <= NVC / 2 && wide > base);
    printf("4-quad patch, pinned on replay out of %d: baseline %d, wide %d\n", PATCH, base, wide);
    detail_lifetime();
    record_tests();
    s_nvc_pins[0][7] = 0x80000001u;
    s_nvc_pins[1][7] = 0x80000000u;
    terrain_begin_picture(0x1000,0);
    assert(!cache_pinned(224) && cache_pinned(255));
    terrain_begin_picture(0x1000,0);
    assert(cache_pinned(255));
    terrain_begin_picture(0x5000,1);
    assert(!cache_pinned(255));
    terrain_begin_picture(0x1000,0);
    assert(AC3_CTZ32(0)==32 && AC3_CLZ32(0)==32 && AC3_CTO32(~0u)==32);
    for (unsigned i=0; i<64; ++i) {
        assert(ac3_low_bit64(1ull << i)==i);
        if (i<32) {
            assert(AC3_CTZ32(1u << i)==i && AC3_CLZ32(1u << i)==31-i);
            assert(AC3_CTO32((1u << i)-1)==i);
        }
    }
    for (unsigned held = 0; held < 16; ++held) {
        const unsigned actions = held << 27;
        assert(mapped_throttle_chord(actions) == ((held & 3) == 3));
        assert((rudder_autopilot(actions, 1) >> 31) == ((held & 12) == 12));
    }
    assert(throttle_chord(128, 128));
    assert(!throttle_chord(255, 127) && !throttle_chord(127, 255));
    assert(rudder_autopilot(0x60000001u, 1) == 0x80000001u);
    assert(rudder_autopilot(0x20000000u, 1) == 0x20000000u);
    assert(rudder_autopilot(0x60000000u, 0) == 0x60000000u);
    RenderPose a0 = { .identity = 1, .xyz = {2147483647,-2147483647,0}, .rot = {16380,4,8190} };
    RenderPose b0 = { .identity = 1, .xyz = {2147483645,-2147483645,6}, .rot = {4,16380,-8190} }, mid;
    assert(pose_midpoint(&mid, &a0, &b0));
    assert(mid.xyz[0] == 2147483646 && mid.xyz[1] == -2147483646 && mid.xyz[2] == 3);
    assert(!mid.rot[0] && !mid.rot[1] && mid.rot[2] == -8192);
    b0.model = 42;
    assert(!pose_midpoint(&mid, &a0, &b0));
    b0.model = 0;
    b0.identity = 2;
    assert(!pose_midpoint(&mid, &a0, &b0));
    b0.identity = 1; b0.xyz[2] = 769 << 12;
    assert(!pose_midpoint(&mid, &a0, &b0));
    unsigned ticks = 0;
    assert(highg_pitch_rate(80, 9216) == 180);
    assert(highg_pitch_rate(80, 4096) == 80);
    assert(highg_pitch_rate(-80, 9216) == -80);
    assert(highg_pitch_rate(0, 9216) == 0);
    assert(highg_pitch_rate(20000, 9216) == 32767);
    assert(!highg_step(&ticks, 0, 1, 4096, 0));
    assert(!highg_step(&ticks, 1, 1, 1023, 0));
    assert(!highg_step(&ticks, 1, 1, -4096, 0));
    assert(!highg_step(&ticks, 1, 1, 4096, 1));
    for (int j = 0; j < 45; ++j) assert(highg_step(&ticks, 1, 1, 4096, 0) == 9216);
    int prior_gain = 9216;
    for (int j = 0; j < 15; ++j) {
        int gain = highg_step(&ticks, 1, 1, 4096, 0);
        assert(gain == 9216 - (j + 1) * 320);
        assert(highg_pitch_rate(256, gain) == 576 - (j + 1) * 20);
        assert(gain < prior_gain && gain > 4096);
        prior_gain = gain;
    }
    assert(ticks == 60 && !highg_step(&ticks, 1, 1, 4096, 0));
    assert(!highg_step(&ticks, 1, 0, 4096, 0) && !ticks);
    for (int j = 0; j < 180; ++j) assert(highg_step(&ticks, 2, 1, 4096, 0) == 9216);
    mem_w32(0x10000, 166);
    assert(!model_fits(0x10000));
    mem_w32(0x10000, 0);
    assert(!model_fits(0x10000));
    colours();
    assert(terrain_fade_band(1) == 1 && terrain_fade_band(0) == 0);
    models_sync(1,2,3);
    const s16 rot[9] = {2896,0,-2896, -1672,3344,-1672, 2365,2365,2365};
    s32 origin[3];
    /* L1 = 42000, but the centre is visible at about 24250 SZ. */
    assert(scenery_origin((s32[]){14000,14000,14000}, rot, origin, 4096, 256, 160, 120));
    assert(origin[2] == 24250 && scenery_slot(origin[2]) == 3031);
    assert(scenery_origin((s32[]){24000,24000,24000}, rot, origin, 4096, 256, 160, 120));
    assert(origin[2] > 32767 && scenery_slot(origin[2]) == 4093);
    assert(!scenery_origin((s32[]){-14000,-14000,-14000}, rot, origin, 4096, 256, 160, 120));
    assert(!scenery_origin((s32[]){60000,0,-30000}, rot, origin, 4096, 256, 160, 120));
    s_vused = 3;
    s_model[1].addr = 42;
    models_sync(1,2,3);
    assert(s_model[1].addr == 42 && !retired);
    ++g_map_generation;
    models_sync(1,2,3);
    assert(!s_model[1].addr && retired == 1);
    sparse_rows();
    mem_w32(0x70004,0x70100);
    mem_w32(0x70100,2);
    mem_w32(0x70104,3000u | (4000u<<16));
    mem_w32(0x70108,0); mem_w32(0x70110,0);
    assert(terrain_bound(11,0x70000)==5004);
    mem_w32(0x70104,0); ++g_map_generation;
    assert(terrain_bound(11,0x70000)==4);
    packed_refs();
    coverage();
    bands();
    second_view();
    corner_notes();
    streams();
    thin_faces();
    tables();
    lighting();
    assert(model_area(0, 10, 5, 0, 0, 0) == 0);
    assert(model_area(0, 10, 5, 0x100, 0x100, 0x180) > 0);
    assert(model_area(0, 5, 10, 0x100, 0x180, 0x100) < 0);
    assert(model_area(0, 10, 5, 0, 0, 0x80) == 0);
    puts("Dense terrain, streams, winding and 250000 lighting comparisons passed");
}
