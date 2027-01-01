/* Host regression test. Synthetic data only. Build from the repository root:
   gcc -std=gnu11 -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing \
       -Igame -Igame/include tools/tests/render_dense.c game/platform/geom.c \
       game/platform/points.c game/core/mem.c -Wl,--gc-sections -lm -o /tmp/render_dense && /tmp/render_dense */
#include <assert.h>
#include "logic/flight_assist.h"
#include "logic/pose_pair.h"
#include "logic/ports/exe_a/far_terrain.c"
#include "logic/ports/exe_e/horizon.c"
#include "logic/ports/exe_c/model_draw.c"
#include "logic/ports/exe_c/model_polygons.c"
#include "logic/ports/exe_c/model_native.c"
int g_vu_near_grid = 1, g_vu_table_order = 1;
u32 g_tile_mask = 511;

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
u16 g_model_frac[256];
/* (its tiles come here instead of to far_terrain.c) */
static GsRec drawn_state;
GsRec *gr_add(void) { return &drawn_state; }
uint32_t gr_pos(void) { return 0; }
int display_link_records(uint32_t node, uint32_t run) { assert((node & 0xFFFFFF) == 0x4000 + 16376); return 1; }
u32 apply_rot_matrix_lv(u32 v, u32 out) { v3_long_put(out, in_view(v3_long_at(v))); return out; }
#define near_vu_begin tiles_begin
#define near_vu_tile_two tiles_tile
#define near_vu_again tiles_again
#define near_vu_end tiles_end
#define terrain_bound tiles_bound
#include "logic/ports/exe_c/terrain_tiles.c"
#undef near_vu_begin
#undef near_vu_tile_two
#undef near_vu_again
#undef near_vu_end
#undef terrain_bound
struct ac3_state g_ac3;
EpStats ep_stats;
#include "logic/settings.c"
Corner g_corner_beside[256];
s32 g_view_squeeze = 65536, g_haze_shift;
int tv_level(void) { return 0; }
int tv_tile_pos(s32 *x, s32 *z) { return 0; }
void tv_quad(const s32 x[4], const s32 z[4], u32 *a, u32 *b, u32 *c, u32 col[4]) { abort(); }
#include "logic/ports/exe_c/model_prepare.c"
static u8 map_models[512];
const u16 *far_grid_index(void) { return NULL; }
const u8 *far_grid_models(void) { return map_models; }
static int dirty, retired;
u32 read_geom_screen(void) { return 256; }
int g_widescreen, g_terrain_fade; s32 g_terrain_near_cut = 28673;
void display_retire_geometry(void) { ++retired; }
void display_begin_world(u32 ot, u32 buf) { assert(buf < 2 && ot == 0x1000 + buf * 0x4000); }
void display_begin_ground(u32 arena) { assert(arena < 2); }
TickView g_tick_view;
void display_far_written(void) { ++dirty; }
void display_far_range(const void *p, u32 bytes) { assert(p && bytes); ++dirty; }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }

/* terrain_draw: which cells of the outline's rows become tiles, and where */
static struct { u32 index, addr; s32 x, y, z; int clip, cell; V3 other; } tile_seen[512];
static int tiles_seen, tiles_live = 1, tiles_ended, cell_seen;
int tiles_begin(void) { return tiles_live; }
void tiles_again(void) { abort(); }
int tiles_tile(u32 index, u32 addr, V3 at, const V3 *other, int clip)
{
    const s32 x = at.x, y = at.y, z = at.z;
    assert(tiles_seen < 512 && !other == (g_ground != GROUND_TWO));
    if (other) tile_seen[tiles_seen].other = *other;
    tile_seen[tiles_seen].index = index; tile_seen[tiles_seen].addr = addr; tile_seen[tiles_seen].cell = cell_seen;
    tile_seen[tiles_seen].x = x; tile_seen[tiles_seen].y = y; tile_seen[tiles_seen].z = z; tile_seen[tiles_seen++].clip = clip;
    return index != 9;
}
void tiles_end(int main) { assert(main); ++tiles_ended; }
s32 tiles_bound(u32 index, u32 addr) { return 1000; }
int tv_tile(s32 x, s32 z, u32 index, u32 addr) { cell_seen = z * 256 + x; return 0; }
static void sparse_rows(void)
{
    const u32 grid = 0x40000, outline = 0x30000, map = 0x31000, models = 0x32000, world = 0x80020000u;
    mem_w32(G_WORLD, world); mem_w32(world + 100, 0);
    mem_w32(map + 4, grid); mem_w32(map + 8, models);
    for (u32 i = 0; i < 512; ++i) mem_w32(models + 4 * i, 0x80100000u + i);
    mem_w32(outline + O_COLUMNS, 4); mem_w32(outline + O_ROWS, 3);
    mem_w32(outline + O_MASKS, 0xF0 | 15); mem_w32(outline + O_MASKS + 4, 13); mem_w32(outline + O_MASKS + 8, 1);
    mem_w32(outline + O_HEIGHT, 700);
    mem_w32(outline + O_PART_X, 300); mem_w32(outline + O_PART_Z, 200);
    for (u32 j = 0; j < 3; ++j)
        for (u32 i = 0; i < 8; ++i) mem_w16(grid + j*512 + i*2, 10 * j + i + 1);
    mem_w16(grid, 0x8001);                                 /* (flags above the number) */
    mem_w16(grid + 2, 0x4000);                             /* no tile */
    mem_w16(grid + 1024, 9);                               /* one refused */
    mem_w32(K_TILE_ORIGIN_X, (u32)-31744 + 50); mem_w32(K_TILE_ORIGIN_Z, (u32)-31744 + 26000);
    assert(on_map(0xFFFF) == 7 && on_map(3) == 3 && on_map(256) == 248 && on_map(0x1234) == 252);
    memset(geom.rot, 0, sizeof geom.rot);
    geom.rot[0] = geom.rot[4] = geom.rot[8] = 4096;
    const u32 lost = g_tiles_lost;
    terrain_draw(map, outline, 0x80004000u, 0x80005000u);
    static const int cells[7] = { 0, 2, 3, 256, 258, 259, 512 }, index[7] = { 1, 3, 4, 11, 13, 14, 9 };
    int n = 0;
    for (int i = 0; i < 7; ++i) {
        const s32 x = 50 + (cells[i] % 256) * 2048 + 1024 - 300, z = 26000 + (cells[i] / 256) * 2048 + 1024 - 200;
        if (z >= g_terrain_near_cut) continue;
        assert(tile_seen[n].cell == cells[i] && tile_seen[n].index == (u32)index[i] && tile_seen[n].addr == 0x80100000u + (u32)index[i]);
        assert(tile_seen[n].x == x && tile_seen[n].y == -700 && tile_seen[n].z == z && !tile_seen[n].clip);
        ++n;
    }
    assert(n == 3 && tiles_seen == n && tiles_ended == 1 && g_tiles_lost == lost);
    mem_w32(K_TILE_ORIGIN_Z, (u32)-31744 - 3000);          /* about the camera, behind it, in front */
    tiles_seen = 0;
    terrain_draw(map, outline, 0x80004000u, 0x80005000u);
    assert(tiles_seen == 7 && tile_seen[0].clip && tile_seen[3].clip && tile_seen[6].clip && g_tiles_lost == lost + 1);
    mem_w32(K_TILE_ORIGIN_Z, (u32)-31744 - 6000);
    tiles_seen = 0;
    terrain_draw(map, outline, 0x80004000u, 0x80005000u);
    assert(tiles_seen == 1 && tile_seen[0].cell == 512);
    tiles_live = 0; tiles_seen = 0;
    terrain_draw(map, outline, 0x80004000u, 0x80005000u);
    assert(!tiles_seen && tiles_ended == 4);
}

/* One ground for two cameras: of random outlines and cameras, each tile that
 * either would have drawn alone is there once, where both had it, and goes to
 * the program that cuts if it did for either */
static void two_cameras(void)
{
    static struct { u32 index; s32 x, y, z; int clip, cell, used; } alone[2][512];
    const u32 grid = 0x80040000u, map = 0x80031000u, models = 0x80032000u, world = 0x80020000u;
    const u32 outline[2] = { 0x80030000u, 0x80033000u };
    u32 rnd = 99, both = 0, one = 0, spare = 0;
    #define RND(n) ((rnd = rnd * 1664525u + 1013904223u, rnd >> 9) % (n))
    mem_w32(G_WORLD, world); mem_w32(world + 100, 0); mem_w32(map + 4, grid); mem_w32(map + 8, models);
    for (u32 i = 0; i < 64 * 1024; ++i) mem_w16(grid + 2 * i, RND(8) ? 1 + RND(511) : 0);
    tiles_live = 1;
    for (int run = 0; run < 400; ++run) {
        s16 rot[2][9]; s32 from[2][2];
        int n[2];
        const u32 gx = RND(260), gz = RND(260);
        for (int e = 0; e < 2; ++e) {
            const float a = (float)RND(200) / 100.0f + 6.28f * (float)(run % 7) / 7.0f, b = (float)RND(100) / 200.0f;
            const float m[9] = { cosf(a), 0, -sinf(a), sinf(a) * sinf(b), cosf(b), cosf(a) * sinf(b), sinf(a) * cosf(b), -sinf(b), cosf(a) * cosf(b) };
            for (int i = 0; i < 9; ++i) rot[e][i] = (s16)(m[i] * 4096.0f);
            const u32 o = outline[e];
            mem_w32(o + O_HEIGHT, 700 + 40 * (u32)e); mem_w32(o + O_COLUMNS, 8 + RND(8)); mem_w32(o + O_ROWS, 8 + RND(8));
            mem_w32(o + O_X, RND(4)); mem_w32(o + O_Z, RND(4));
            mem_w32(o + O_GRID_X, gx + RND(3)); mem_w32(o + O_GRID_Z, gz - RND(3));
            mem_w32(o + O_PART_X, RND(2048)); mem_w32(o + O_PART_Z, RND(2048));
            for (u32 i = 0; i < 16; ++i) mem_w32(o + O_MASKS + 4 * i, RND(65536) | RND(65536));
            from[e][0] = -31744 - (s32)RND(9000); from[e][1] = -31744 - (s32)RND(9000);
            mem_w32(K_TILE_ORIGIN_X, (u32)from[e][0]); mem_w32(K_TILE_ORIGIN_Z, (u32)from[e][1]);
            memcpy(geom.rot, rot[e], sizeof rot[e]);
            tiles_seen = 0; g_ground = GROUND_ALONE;
            terrain_draw(map, o, 0x80004000u, 0x80005000u);
            n[e] = tiles_seen;
            for (int i = 0; i < n[e]; ++i) {
                alone[e][i].index = tile_seen[i].index; alone[e][i].x = tile_seen[i].x; alone[e][i].y = tile_seen[i].y; alone[e][i].z = tile_seen[i].z;
                alone[e][i].clip = tile_seen[i].clip; alone[e][i].cell = tile_seen[i].cell; alone[e][i].used = 0;
            }
        }
        memcpy(geom.rot, rot[0], sizeof rot[0]); memcpy(g_tick_view.rot, rot[1], sizeof rot[1]);
        mem_w32(K_TILE_ORIGIN_X, (u32)from[0][0]); mem_w32(K_TILE_ORIGIN_Z, (u32)from[0][1]);
        g_other_eye = (OtherEye){ outline[1], from[1][0], from[1][1] };
        tiles_seen = 0; g_ground = GROUND_TWO;
        terrain_draw(map, outline[0], 0x80004000u, 0x80005000u);
        assert(!memcmp(geom.rot, rot[0], sizeof rot[0]));
        for (int i = 0; i < tiles_seen; ++i) {
            int clip = 0, hit = 0;
            for (int e = 0; e < 2; ++e)
                for (int k = 0; k < n[e]; ++k) {
                    const V3 at = e ? tile_seen[i].other : v3(tile_seen[i].x, tile_seen[i].y, tile_seen[i].z);
                    if (alone[e][k].used || alone[e][k].cell != tile_seen[i].cell || alone[e][k].x != at.x || alone[e][k].y != at.y || alone[e][k].z != at.z) continue;
                    assert(alone[e][k].index == tile_seen[i].index);
                    alone[e][k].used = 1; clip |= alone[e][k].clip; hit |= 1 << e;
                    break;
                }
            assert(!clip || tile_seen[i].clip);
            if (hit == 3) ++both; else if (hit) ++one; else ++spare;          /* (outlined for one, in reach of the other) */
        }
        for (int e = 0; e < 2; ++e) for (int k = 0; k < n[e]; ++k) assert(alone[e][k].used);
    }
    g_ground = GROUND_ALONE;
    printf("one ground for two cameras: %u tiles of both, %u of one, each where it was alone (%u spare)\n", both, one, spare);
    assert(both > 3000 && one > 3000 && spare < one);
    #undef RND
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
        for (u32 b = 0; b < FT_VBANDS; ++b) s_vband[b] = FT_NONE;
        FtPick p = { 0, 0, FT_VBANDS };
        for (u32 j = 0; j < 2048; ++j) {
            u32 i = reverse ? 2047 - j : j;
            int k = pick_slot(&p, i / 32);
            if (k >= 0) s_cell[k].x = (s16)i;
        }
        assert(p.count == FT_VTILES && p.first_missing == 32);
        for (u32 b = 0; b < FT_VBANDS; ++b)
            assert(s_sizes[b] == (b < 32 ? 32 : 0));
        u32 seen[FT_VTILES] = {0};
        for (u32 b = 0; b < p.first_missing; ++b)
            for (u32 k = s_vband[b]; k != FT_NONE; k = s_vnext[k] & FT_NONE) {
                assert(k < FT_VTILES && s_cell[k].x / 32 == (s32)b);
                assert(!seen[s_cell[k].x]++);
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
    s_nbuf = 0; s_nfr = &s_nframe[0];
    s_nfr->r[2][2] = 1;
    s_model[0] = (FtModel){ .addr = 1, .nv = 3, .nq = 64, .reach = 512 };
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
    assert(near_vu_tile(0, 1, 0, 0, 8000 - 128, 0));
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
    assert(near_vu_tile(0, 1, 0, 0, 12000, 0));
    assert(s_nn == 1 && s_ntile[0][0].nq == 64 && !s_nq);
    s_model[0].mat_over = 1;
    s_nn = 0;
    for (u32 i = 0; i < 64; ++i) {
        s_vq[i][2] = i << 16;
        s_vq[i][8] = 0x100 | (i & 7);
    }
    assert(near_vu_tile(0, 1, 0, 0, 7872, 0) && s_nn == 18);
    for (u32 i = 0; i < s_nn; ++i) {
        FarVuTile *t = &s_ntile[0][i];
        assert(t->local_mats && !t->material_mask);
        for (u32 j = 0; j < t->nq; ++j) {
            const uint32_t *q = t->quads + j * FAR_VU_QUAD_WORDS;
            assert(q[8] == (0x100 | (j & (FAR_VU_MATS - 1))));
            assert(s_vq[q[0]][8] == (0x100 | (q[0] & 7)));
        }
    }
    /* with the map's numbers: each piece says exactly the materials its quads name (up to FAR_VU_MATS) */
    s_model[0].mat_over = 0; s_model[0].table = 1;
    for (u32 i = 0; i < 64; ++i) s_vq[i][8] = 0x100 | (i * 5 + i / 9) % FAR_VU_MATS;
    s_nn = s_nq = 0;
    assert(near_vu_tile(0, 1, 0, 0, 7872, 0) && s_nn == 18);
    u32 all = 0;
    for (u32 i = 0; i < s_nn; ++i) {
        const FarVuTile *t = &s_ntile[0][i];
        u32 mask = 0;
        for (u32 j = 0; j < t->nq; ++j) mask |= 1u << (t->quads[j * FAR_VU_QUAD_WORDS + 8] & 255);
        assert(!t->local_mats && t->table == 1 && t->material_mask == mask);
        all |= mask;
    }
    assert(all == (1u << FAR_VU_MATS) - 1);
    s_model[0].mat_over = 1; s_model[0].table = 0;
    s_nn = s_nq = 0;
    assert(near_vu_tile(0, 1, 0, 0, 12000, 0) && s_ntile[0][0].local_mats);
    s_model[0].nq = 4097;
    assert(!near_vu_tile(0, 1, 0, 0, 7872, 0) && s_nn == 1);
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
    /* the order: by table, in each those that fade by their depth, equal ones as they came */
    for (int t = 0; t < 50; ++t) {
        const u32 n = 1 + RND(FT_VTILES);
        static struct { u32 key, band, n; } to[FT_VTILES];
        FtPick p = { 0, 0, FT_VBANDS };
        for (u32 b = 0; b < FT_VBANDS; ++b) { s_vband[b] = FT_NONE; s_sizes[b] = 0; }
        for (u32 i = 0; i < n; ++i) {
            const float z = (float)RND(20000);
            const u32 table = RND(4) ? 1 + RND(FT_TABLES) : 0, fade = z > 12000 ? far_vu_fade(z, 18000) : 0;
            const int k = pick_slot(&p, (u32)z * FT_VBANDS / 20000);
            assert(k == (int)i);
            s_cell[k].x = (s16)i; s_cell[k].z = (s16)((u32)z * FT_VBANDS / 20000); s_cell[k].model = (u16)(5 + table); s_table_of[5 + table] = (u8)table;
            s_vnext[k] |= (u16)(fade << 11);
        }
        static u16 at[FAR_VU_ORDERS];
        assert(tile_places(FT_VBANDS, at) == n && at[FAR_VU_ORDERS - 1] == n);
        memset(to, 0xFF, sizeof to);
        for (u32 b = 0; b < FT_VBANDS; ++b)
            for (u32 i = s_vband[b]; i != FT_NONE; i = s_vnext[i] & FT_NONE) {
                const u32 key = far_vu_place(s_vnext[i] >> 11, s_table_of[s_cell[i].model]), place = --at[key];
                assert(place < n && to[place].n == ~0u && s_cell[i].z == (s16)b);
                to[place].key = key; to[place].band = b; to[place].n = (u32)s_cell[i].x;
            }
        for (u32 i = 1; i < n; ++i) {
            assert(to[i].key < FAR_VU_ORDERS && to[i - 1].key <= to[i].key);
            if (to[i - 1].key == to[i].key) assert(to[i - 1].band > to[i].band || (to[i - 1].band == to[i].band && to[i - 1].n > to[i].n));
        }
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
    assert(near_vu_tile(0, 1, 0, 0, 7872, 0));
    const u32 n = s_nn, q = s_nq;
    s_nlive = 0;
    s_nq_end = (q + 80) & ~3u;                       /* (the tail) */
    g_second_view = 1;
    mem_w32(world + 584, 0);                         /* (no map: a list of its own would not begin) */
    assert(near_vu_begin() && s_nlive && s_nn == n && s_nq == q);
    assert(near_vu_tile(0, 1, 0, 0, 7872, 0) && s_nn == 2 * n && s_nq <= s_nq_end);
    for (u32 i = 0; i < n; ++i) {
        assert(s_nslot[0][n + i] == (s_nslot[0][i] | NEAR_PLAIN));
        assert(s_ntile[0][n + i].nq == s_ntile[0][i].nq);
        assert(!memcmp(s_ntile[0][n + i].quads, s_ntile[0][i].quads, 4u * FAR_VU_QUAD_WORDS * s_ntile[0][i].nq));
    }
    const u32 spills = g_quad_spills, full = s_nq;
    /* no room for its quads apart: whole, in its centre's band, as the map has it */
    assert(near_vu_tile(0, 1, 0, 0, 7872, 0) && g_quad_spills == spills + 1 && s_nq == full && s_nn == 2 * n + 1);
    assert(s_ntile[0][2 * n].quads == (const uint32_t *)s_vq[s_model[0].q0] && s_ntile[0][2 * n].nq == 64);
    s_nlive = 0; mem_w32(world + 12, 78);            /* another picture's list: not gone on with */
    assert(!near_vu_begin() && !s_nn && !s_nlive); mem_w32(world + 12, 77);
    g_second_view = 0; s_nq_end = NQ_MAX; s_nlive = 0; s_nn = s_nq = 0;
}

/* what a producer says of its corners (logic/draw.h) */
static void corners(void)
{
    const Spot on = { .xy = (u32)-7 << 16 | (u16)-3, .z = 9, .ex = (-3) * 4096 + 5 * 256 + 17, .ey = (-7) * 4096 + 11 * 256 };
    Corner c = corner_at(&on, 1);
    assert(c.xy == on.xy && c.frac == (5 | 11 << 4) && c.z == 9 && c.zs == 1);
    c = corner_scaled(c, 0);
    assert(c.z == 4 && !c.zs && corner_scaled(corner_at(&on, 8), 0).z == 1);   /* (never none) */
    const Corner e = corner_on(on.ex, on.ey, 4);
    assert(!memcmp(&c, &e, sizeof c));
    const Corner d = corner_on(61 * 4096, -39 * 4096, 1004), m = corner_between(c, d, 2048);
    assert(corner_between(c, d, 0).xy == c.xy && corner_between(c, d, 0).frac == c.frac && corner_between(c, d, 4096).xy == d.xy);
    assert((s16)m.xy == 29 && (m.frac & 15) == 2 && (s32)m.xy >> 16 == -23 && m.frac >> 4 == 5 && m.z == 504);
    GsPoly q = { .n = 4 };
    dr_at4(&q, NOTE_FRACTIONS | NOTE_DEPTHS, c, d, m, c);
    assert(q.notes == (NOTE_FRACTIONS | NOTE_DEPTHS) && q.xy[1] == d.xy && q.z[2] == m.z && q.frac[3] == c.frac && !q.zs);
    /* corners of one model keep their depths as they are; with others among them, the coarsest one's */
    const Corner fine = corner_at(&on, 1);
    dr_at3(&q, NOTE_DEPTHS, fine, fine, fine);
    assert(q.zs == 1 && q.z[0] == 9 && q.z[2] == 9);
    dr_at4(&q, NOTE_DEPTHS, fine, fine, fine, c);
    assert(!q.zs && q.z[0] == 4 && q.z[3] == 4);
}

/* whole streams of vertices against the projection one by one */
static void streams(void)
{
    static const s16 turn[9] = { 3900, -800, 900, 700, 3950, -600, -950, 500, 3920 };
    memcpy(geom.rot, turn, sizeof turn);
    geom_move(300, -200, 20000);
    geom.cx = geom.cy = 0; geom.h = 256; geom.dqa = -4194; geom.dqb = 0x1400000;
    geom_far(0, 0, 0);
    for (int i = 0; i < 1200; ++i) ram[i] = (u8)(i * 37 ^ i >> 3);
    int near_one = 0, all = 0;
    for (int n = 1; n <= 165; ++n) {
        mem_w32(0x80000000u, n);
        memset(scratch, 0x55, sizeof scratch);
        memset(g_model_frac, 0x55, sizeof g_model_frac);
        project_part(0x80000000u, MEM_SCRATCH_BASE, n);
        const int end = (n + 2) / 3 * 3;
        for (int i = 0; i < end; ++i) {
            const u32 g = 0x80000004u + 20u * (u32)(i / 3), k = (u32)(i % 3);
            Spot at;
            geom_project(&at, v3(mem_r16s(g + 4 * k), mem_r16s(g + 4 * k + 2), mem_r16s(g + 12 + 2 * k)));
            const u32 xy = mem_r32(MEM_SCRATCH_BASE + 16 + 4 * (u32)i);
            const s32 z = mem_r16(MEM_SCRATCH_BASE + 676 + 2 * (u32)i);
            assert((g_model_frac[i] & 0xFF00) == 0x100 && AC3_ABS(z - at.z) <= 1);
            if (at.past & (PAST_SCREEN_X | PAST_SCREEN_Y)) { assert(AC3_ABS((s16)xy - (s16)at.xy) <= 1 && AC3_ABS(((s32)xy >> 16) - ((s32)at.xy >> 16)) <= 1); continue; }
            const s32 dx = (s16)xy * 16 + (g_model_frac[i] & 15) - (at.ex >> 8), dy = ((s32)xy >> 16) * 16 + (g_model_frac[i] >> 4 & 15) - (at.ey >> 8);
            ++all; near_one += AC3_ABS(dx) <= 1 && AC3_ABS(dy) <= 1;
            assert(AC3_ABS(dx) <= 8 && AC3_ABS(dy) <= 8);
        }
        assert(g_model_frac[end] == 0x5555 && (end == 165 || mem_r32(MEM_SCRATCH_BASE + 16 + 4 * (u32)end) == 0x55555555u));
    }
    printf("streams: %d of %d vertices within a sixteenth of the exact projection\n", near_one, all);
    assert(near_one > all / 2);                         /* (the exact one drops the view's fractions before it divides) */
}

static int submitted, collected = -1;
static struct { ModelPoly p; u32 table, slot; } s_got[64];
void display_native_poly(u32 ot, u32 slot, const u32 *words, u32 n, const u16 *frac, const u16 *vz, u32 zs)
{
    if (collected >= 0) {
        assert(collected < 64);
        ModelPoly *p = &s_got[collected].p;
        memcpy(p->w, words, 4 * n); memcpy(p->f, frac, sizeof p->f); memcpy(p->vz, vz, sizeof p->vz);
        p->n = (u8)n; p->zs = (u8)(zs & 15);                              /* (and ZS_STANDS) */
        assert(zs & 16);
        s_got[collected].table = ot; s_got[collected++].slot = slot;
        return;
    }
    assert(n == 9 || n == 12);
    ++submitted;
}

/* The six lists: random models, the hash of every polygon's words,
 * fractions, depths and place as the PS1's coprocessor made them (both were
 * compared while the game had it). */
static u32 s_seed = 1;
static u32 roll(u32 n) { s_seed = s_seed * 1664525u + 1013904223u; return (s_seed >> 8) % n; }
static void set_geom_word(int at, u32 v) { memcpy((u8 *)&geom + 4 * at, &v, 4); }       /* (as the PS1 numbered them: light 8, back 13, tint 16, far 21) */
static void model_lists(void)
{
    const u32 work = MEM_SCRATCH_BASE, list = 0x80001000u, normals = 0x80004000u;
    u32 total = 0, hash = 2166136261u;
    #define MIX(v) (hash = (hash ^ (u32)(v)) * 16777619u)
    for (int round = 0; round < 30000; ++round) {
        const int path = (int)roll(3), quad = (int)roll(2), wild = !roll(20), corners = 3 + (int)roll(40);
        const u32 stride = path == Lit ? 6 : quad ? 9 : 8, shift = roll(4), count = 1 + roll(12);
        mem_w32(work, 0x80100000u); mem_w32(work + 4, 0x80200000u - 4096); mem_w32(work + 8, list); mem_w32(work + 12, shift);
        for (int i = 0; i < 180; ++i) {
            if (i < 165) mem_w32(work + 16 + 4 * i, ((roll(900) - 300u) & 0xFFFFu) | (roll(700) - 230u) << 16);
            if (i < 166) mem_w16(work + 676 + 2 * i, i < 2 ? 300u + roll(700) : (300u + roll(wild ? 32000 : 900)) << (wild ? 0 : shift));
            g_model_frac[i] = (u16)(roll(8) ? 0x100 | roll(256) : roll(256));
        }
        mem_w32(work + K_NORMALS, normals); mem_w16(work + K_CENTER_DEPTH, 300u + roll(900)); mem_w32(work + K_LOCAL_ORDER_TABLE, 0x80100100u);
        for (int i = 0; i < 16; ++i) { mem_w32(normals + 8 * i, s_seed ^ roll(1 << 20) << 9); mem_w32(normals + 8 * i + 4, roll(65536)); }
        for (int c = 8; c < 21; ++c) set_geom_word(c, c >= 13 && c < 16 ? roll(4096) : roll(65536) | roll(65536) << 16);
        for (int c = 21; c < 24; ++c) set_geom_word(c, roll(4096));
        geom.zsf3 = 341; g_model_haze = (s32)roll(4097);
        mem_w32(list, count);
        for (u32 i = 0; i < count; ++i)
            for (u32 k = 0; k < stride; ++k) {
                u32 w = roll(1 << 24) ^ roll(1 << 24) << 8;
                if (k == 1) {
                    w = roll(corners) | roll(corners) << 8 | roll(corners) << 16 | (quad ? roll(corners) << 24 : 0);
                    if (!roll(200)) w = (w & ~255u) | 165u;     /* (past the work area: not drawn) */
                }
                if (k == 2 && path == Lit) w &= 0x0F0F0F0Fu;
                mem_w32(list + 4 + 4 * (i * stride + k), w);
            }
        s_model_count = 0; collected = 0;
        memset(s_model_polys, 0, 16 * sizeof *s_model_polys); memset(s_got, 0, sizeof s_got);
        model_lights_forget();
        model_polygon_list(work, quad, (u32)path);
        if (path != Stored) for (u32 i = 0; i < s_model_count; ++i, ++collected) s_got[i].p = s_model_polys[i];
        for (int i = 0; i < collected; ++i) {
            const ModelPoly *a = &s_got[i].p;
            const u32 n = a->n == 12 ? 4 : 3;
            for (u32 k = 0; k < a->n; ++k) MIX(a->w[k]);
            /* (the hashes are of depths in the world's units, never 0) */
            u32 vz[4] = { 0 };
            for (u32 k = 0; k < n; ++k) { vz[k] = a->vz[k] >> a->zs; if (a->vz[k] && !vz[k]) vz[k] = 1; }
            for (u32 k = 0; k < n; ++k) { MIX(vz[k]); MIX(a->f[k]); }
            MIX(a->n); { u32 most = 0; for (u32 k = 0; k < n; ++k) most = AC3_MAX(most, vz[k]); MIX(most); } MIX(a->local); MIX(s_got[i].table); MIX(s_got[i].slot);
        }
        total += (u32)collected;
    }
    s_model_count = 0; collected = -1;
    printf("model lists: %u polygons, %u corners lit, %u found lit, hash %08X\n", total, g_model_lit, g_model_lit_kept, hash);
    assert(hash == 0xFEA50353u);
    assert(total > 25000 && g_model_lit_kept > 2000);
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
    geom.zsf3 = 341;
    mem_w32(list + 8, 0x00020100);
    g_model_frac[2] = 0x180;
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
    /* At scale x2 this face is inside the stored model range. */
    mem_w32(work + 12, 1);
    for (int i = 0; i < 4; ++i) mem_w16(work + 676 + 2*i, i < 2 ? 32760 : 32776);
    collected = 0;
    model_stored_quads(work);
    assert(collected == 1 && s_got[0].slot == 2048);
    collected = -1;
}

static void colours(void)
{
    FarVuFrame f;
    enum { M = FAR_VU_MATS, Q = 2 * M + 2 };
    u32 q[Q * FAR_VU_QUAD_WORDS] = {0};
    for (u32 i = 0; i < Q; ++i) {
        u32 *at = q + i * FAR_VU_QUAD_WORDS;
        at[1] = (i / 2) << 16;
        at[2] = 9u << 16;
        at[4] = i << 24;
        at[8] = 0xab00;
    }
    for (u32 i = 0; i < Q;) {
        u32 *at = q + i * FAR_VU_QUAD_WORDS;
        const u32 n = far_material_run(&f, at, at, Q - i);
        assert(n == (i == 2 * M ? 2 : M));
        assert(far_material_run(&f, at, NULL, Q - i) == n);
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
static int dense_patch(void)
{
    int slots[PATCH], held = 0;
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
    u32 packed = 0;
    for (u32 n = 1; n <= 64; ++n) {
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
    assert(packed == 544);
    for (u32 span = 1; span <= 16; span *= 2) {
        memset(s_nvc, 0, sizeof s_nvc);
        memset(s_nvc_pins, 0, sizeof s_nvc_pins);
        for (int i = 0; i < 8; ++i) {
            int id = near_cache_slot(tile, span, &cached);
            assert(id >= 0 && !cached && !(id & (span - 1)));
            s_nvc_pins[i & 1][id >> 5] |= 1u << ((id + span - 1) & 31);
        }
        assert(near_cache_slot(tile, span, &cached) < 0);          /* (eight places, all in use) */
        memset(s_nvc_pins, 0, sizeof s_nvc_pins);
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

    DetailTag key = {1, 1, 42, 3, 2, 37, -5, 6};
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

/* land_hide.h: whatever it hides, no ray from the eye reaches. Random land of
 * plateaus (all of a tile solid, or its middle alone), random cameras; each tile
 * that is hidden is looked at again with rays to its highest point, which must
 * all pass somewhere under the lowest point of something solid. */
static s16 hide_foot[256], hide_middle[256];
int far_land_floor(u32 index, int whole) { return whole ? hide_foot[index] : hide_middle[index]; }
static u32 hide_rand(void) { static u32 r = 4711; r = r * 1664525u + 1013904223u; return r >> 8; }
static int under_ground(const u16 *grid, const float eye[3], const float to[3])
{
    for (int i = 1; i < 2000; ++i) {
        const float k = (float)i / 2000.0f, x = eye[0] + (to[0] - eye[0]) * k, y = eye[1] + (to[1] - eye[1]) * k, z = eye[2] + (to[2] - eye[2]) * k;
        const s32 tx = (s32)floorf(x / FT_TILE), tz = (s32)floorf(z / FT_TILE);
        const u32 model = grid[256 * (tz + 128) + tx + 128];
        if (y > hide_foot[model]) return 1;
        if (fabsf(x - ((float)tx + 0.5f) * FT_TILE) <= 512.0f && fabsf(z - ((float)tz + 0.5f) * FT_TILE) <= 512.0f && y > hide_middle[model]) return 1;
    }
    return 0;
}
static void land_hides(void)
{
    static u16 grid[256 * 256];
    static s16 top[256];
    u32 hid = 0, asked = 0;
    for (int world = 0; world < 120; ++world) {
        s32 highest = 0;
        hide_foot[0] = hide_middle[0] = 0x7FFF; top[0] = 0;
        for (int m = 1; m < 256; ++m) {
            const int kind = (int)(hide_rand() % 4);              /* open, its middle alone, solid */
            const s16 foot = (s16)-(s32)(hide_rand() % 9000);
            hide_foot[m] = kind > 1 ? foot : 0x7FFF;
            hide_middle[m] = kind ? (s16)(foot - (s32)(hide_rand() % 800)) : 0x7FFF;
            top[m] = (s16)(foot - 800 - (s32)(hide_rand() % 3000));
            if (top[m] < highest) highest = top[m];
        }
        const u32 dense = 2 + hide_rand() % 6;
        for (u32 i = 0; i < 256 * 256; ++i) grid[i] = hide_rand() % dense ? 0 : (u16)(1 + hide_rand() % 255);
        for (int view = 0; view < 12; ++view) {
            const s32 cam[3] = { (s32)(hide_rand() % 40000) - 20000, -(s32)(100 + hide_rand() % 7000), (s32)(hide_rand() % 40000) - 20000 };
            const float yaw = (float)(hide_rand() % 6283) / 1000.0f, pitch = (float)((s32)(hide_rand() % 1200) - 600) / 1000.0f, roll = (float)(hide_rand() % 6283) / 1000.0f;
            const float cy = cosf(yaw), sy = sinf(yaw), cp = cosf(pitch), sp = sinf(pitch), cr = cosf(roll), sr = sinf(roll);
            const float right[3] = { cy, 0, -sy }, down[3] = { sy * sp, cp, cy * sp }, ahead[3] = { sy * cp, -sp, cy * cp };
            float r[3][3];
            for (int i = 0; i < 3; ++i) { r[0][i] = cr * right[i] + sr * down[i]; r[1][i] = cr * down[i] - sr * right[i]; r[2][i] = ahead[i]; }
            Hide *const h = &s_hides[view & 1];
            hide_begin(h, grid, r, cam[0], cam[1], cam[2], 0, 0.62f, 0.47f, highest);
            if (!h->on) continue;
            const float eye[3] = { (float)cam[0], (float)cam[1], (float)cam[2] };
            for (s32 tz = -40; tz < 40; ++tz) for (s32 tx = -40; tx < 40; ++tx) {
                const u32 model = grid[256 * (tz + 128) + tx + 128];
                const float mx = ((float)tx + 0.5f) * FT_TILE, mz = ((float)tz + 0.5f) * FT_TILE;
                const float w = (mx - eye[0]) * h->fx + (mz - eye[2]) * h->fz;
                if (!model || w < FT_TILE) continue;
                ++asked;
                if (!hidden(h, mx - eye[0], mz - eye[2], top[model], 1449.0f)) continue;
                ++hid;
                for (int i = 0; i < 25; ++i) {
                    const float to[3] = { mx + (float)(i % 5 - 2) * 512.0f, top[model], mz + (float)(i / 5 - 2) * 512.0f };
                    const float tw = (to[0] - eye[0]) * h->fx + (to[2] - eye[2]) * h->fz, tv = (to[2] - eye[2]) * h->fx - (to[0] - eye[0]) * h->fz;
                    if (fabsf(tv) > h->side * tw) continue;    /* (beside the picture) */
                    assert(under_ground(grid, eye, to));
                }
            }
        }
    }
    printf("land that hides land: %u of %u tiles, none of them in sight\n", hid, asked);
    assert(hid > 2000 && hid < asked);
}

int main(void)
{
    dr_trail_line(0x302010, (Corner){.xy=21, .z=1234, .zs=3},
                  0x403020, (Corner){.xy=33, .z=4401, .zs=5});
    assert(drawn_state.kind == GR_LINE && drawn_state.line.trail && drawn_state.line.op == 0x52);
    assert(drawn_state.line.z[0] == 1234 && drawn_state.line.z[1] == 4401);
    assert(drawn_state.line.zs[0] == 3 && drawn_state.line.zs[1] == 5);
    GsRec prior_line = drawn_state;
    assert(gs_rec_same(&prior_line, &drawn_state));
    drawn_state.line.zs[1]--;
    assert(!gs_rec_same(&prior_line, &drawn_state));
    dr_line(0x52302010, 21, 0x403020, 33);
    assert(!gs_rec_same(&prior_line, &drawn_state));
    assert(!drawn_state.line.trail && !drawn_state.line.z[0] && !drawn_state.line.z[1]);
    setting_values();
    settings_defaults();
    assert(settings_graphics() == GRAPHICS_ENHANCED);
    settings_graphics_set(GRAPHICS_ORIGINAL);
    assert(settings_graphics() == GRAPHICS_ORIGINAL && !g_setting[SET_SMOOTH_SKY] && !g_setting[SET_VIEW_DISTANCE] && g_setting[SET_DITHER]);
    assert(g_setting[SET_FRAME_RATE] == k_settings[SET_FRAME_RATE].def);       /* (none of its business) */
    settings_set(SET_SMOOTH_SKY, 1);
    assert(settings_graphics() == GRAPHICS_CUSTOM);
    settings_graphics_set(GRAPHICS_ENHANCED);
    for (int i = 0; i < SETTING_COUNT; ++i) assert(g_setting[i] == k_settings[i].def);
    assert(settings_parse_line("smooth_sky=0") && !g_setting[SET_SMOOTH_SKY]);
    char cfg[1024];
    assert(settings_format(cfg, sizeof cfg) < sizeof cfg - 1);
    assert(strstr(cfg, "smooth_sky=0\n"));
    settings_defaults();
    const int held = dense_patch();
    printf("4-quad patch, pinned on replay: %d of %d\n", held, PATCH);
    assert(held > PATCH * 9 / 10);
    detail_lifetime();
    land_hides();
    s_nvc_pins[0][7] = 0x80000001u;
    s_nvc_pins[1][7] = 0x80000000u;
    terrain_begin_picture(0x5000,1);                     /* (a picture alone gives nothing back: new lists do) */
    assert(cache_pinned(224) && cache_pinned(255));
    s_nbuf = 1; ground_arena_next();
    assert(!s_nbuf && !cache_pinned(224) && cache_pinned(255));
    ground_arena_next();
    assert(s_nbuf == 1 && !cache_pinned(255));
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
        assert((rudder_autopilot(actions, 1) >> 31) == ((held & 12) == 12));
    }
    assert(throttle_pedals(128, 128) == (PEDAL_BRAKE | PEDAL_THROTTLE));
    assert(throttle_pedals(255, 127) == PEDAL_THROTTLE && throttle_pedals(127, 255) == PEDAL_BRAKE);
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
    enum { BOTH = PEDAL_BRAKE | PEDAL_THROTTLE, G = 5571 };
    assert(throttle_pedals(128, 127) == PEDAL_THROTTLE && throttle_pedals(255, 128) == BOTH);
    assert(!highg_step(&ticks, HIGH_G_OFF, BOTH, 4096, 0, G));
    assert(!highg_step(&ticks, HIGH_G_TYPE_A, BOTH, 1023, 0, G));
    assert(!highg_step(&ticks, HIGH_G_TYPE_A, BOTH, -4096, 0, G));
    assert(!highg_step(&ticks, HIGH_G_TYPE_A, PEDAL_BRAKE, 4096, 0, G));
    assert(!highg_step(&ticks, HIGH_G_TYPE_B, PEDAL_THROTTLE, 4096, 0, G));
    assert(!highg_step(&ticks, HIGH_G_TYPE_A, BOTH, 4096, 1, G) && !ticks);     /* (too slow to begin) */
    assert(highg_step(&ticks, HIGH_G_TYPE_A, BOTH, 4096, 0, G) == 4096 + 1475 / 3);
    assert(highg_step(&ticks, HIGH_G_TYPE_A, BOTH, 4096, 0, G) == 4096 + 2 * 1475 / 3);
    for (int j = 0; j < 100000; ++j) assert(highg_step(&ticks, HIGH_G_TYPE_A, BOTH, 4096, 0, G) == G);     /* (no clock) */
    assert(!highg_step(&ticks, HIGH_G_TYPE_A, BOTH, 4096, 1, G));               /* the speed is gone */
    assert(!highg_step(&ticks, HIGH_G_TYPE_A, BOTH, 4096, 0, G));               /* not again before the buttons were let go */
    assert(!highg_step(&ticks, HIGH_G_TYPE_A, PEDAL_THROTTLE, 4096, 0, G) && !ticks);
    assert(highg_step(&ticks, HIGH_G_TYPE_B, PEDAL_BRAKE, 4096, 0, G) > 4096);
    mem_w32(0x10000, 166);
    assert(!model_count(0x10000));
    mem_w32(0x10000, 0);
    assert(!model_count(0x10000));
    colours();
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
    two_cameras();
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
    corners();
    streams();
    thin_faces();
    model_lists();
    tables();
    assert(model_area(0, 10, 5, 0, 0, 0) == 0);
    assert(model_area(0, 10, 5, 0x100, 0x100, 0x180) > 0);
    assert(model_area(0, 5, 10, 0x100, 0x180, 0x100) < 0);
    assert(model_area(0, 10, 5, 0, 0, 0x80) == 0);
    puts("Dense terrain, streams, winding and 250000 lighting comparisons passed");
}
