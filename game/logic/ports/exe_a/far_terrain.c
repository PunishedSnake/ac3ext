/*
 * ports/exe_a/far_terrain.c - draw distance beyond the original terrain cut.
 *
 * The game draws the terrain tiles of its outline (terrain_outline_build)
 * whose view depth is under 28673 and nothing past it, so the ground ends in a
 * ragged line of whole tiles that pop in as the plane moves. With the
 * view_distance option (AC3EXT.CFG) this draws the tiles behind that cut,
 * out to 2x, 4x or 8x the original distance, from the same map grid and tile
 * models the game uses:
 *
 *   - tiles are chosen by view depth of their centre (the game's own test)
 *     inside a frustum widened by the tile's reach, nearest-first so the
 *     budget always keeps the nearby ring;
 *   - vertices are projected in floating point (the GTE's SZ is 16 bits and
 *     its divide only reaches 2x the projection plane distance), with the
 *     widescreen squeeze and sub-pixel fractions;
 *   - colours get the game's depth cue towards the GTE far colour, as its own
 *     terrain does;
 *   - the last stretch fades out with GS alpha, so the edge of the world
 *     dissolves into the haze instead of ending in squares.
 *
 * The polygons are PS1 GPU commands kept outside guest RAM, sorted far to
 * near; the GPU front end draws them when the ordering-table walk reaches the
 * world's farthest entry (after the sky, before the game's own terrain).
 * Nothing in guest memory changes, so game logic is unaffected.
 *
 * Mesh layout (terrain tile models, from upstream AC3-decomp's reading of
 * them): +4 vertex stream (count, then 20-byte groups of three s16 vertices),
 * +12 flat textured quads (count, 36 bytes each), +16 Gouraud textured quads
 * (count, 48 bytes each); a quad has its four vertex indices at +16, UVs with
 * CLUT and texture page at +20/+24/+28, code and colour at +32 and the other
 * three colours at +36.
 */
#include "ac3/scratchpad.h"
#include "ac3/tile_model.h"
#include "logic/port.h"
#include "logic/terrain_variety.h"
extern int g_tv_tile;   /* (terrain_tiles.c) */

#include <math.h>

void display_far_mesh(u32 ot_entry, const FarMeshVert *v, u32 nv, const u16 *strips, u32 nstrips);
void display_near_vu(u32 ot_entry, const FarVuFrame *frame, const FarVuTile *tiles, const u16 *slots, u32 n);
extern int g_terrain_fade;
void far_mesh(u32 ot_entry, u32 buf, const float r[3][3], s32 cam_x, s32 cam_y, s32 cam_z, s32 lift,
              float h, float ofx, float ofy, float squeeze, float dqa, float dqb, float fog_k, const s32 fc[3],
              float inner, float outer, float tan_x, float tan_y);

/* Test builds rework a share of the kept quads. Not in timing builds. */
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)
#define FT_CHECK
#endif
#define FT_TILE        2048
#define FT_TILE_REACH  2200.0f   /* centre to farthest corner, with height */
#define FT_TILE_MIDDLE 1500      /* typical height of the tile's middle */
#define FT_CUT         28673     /* the game's terrain depth cut */
#define FT_MAX_POLYS   12288
#define FT_BUCKETS     1024
#define FT_BUDGET      (295000u * 4)       /* EE cycles: 4 ms */
#define FT_FIELD       4915200u            /* EE cycles in a 60 Hz field */

int g_view_distance;          /* 0 off, 1..3: 2x, 4x, 8x (AC3EXT.CFG) */
int g_far_tiles = 0;              /* 1: the detailed far tiles drawn by the EE too (the earlier view distance).
                                   * Unmipmapped they shimmered in hatched patterns in the haze (several
                                   * texels a pixel), so FAR DETAIL takes them on VU1 alone, where
                                   * the ground pages carry smaller levels (gs_vu1_far.c). */

typedef struct { u32 w[13]; u16 depth; u8 n, fade; u16 frac[4]; u16 vz[4]; } FarPoly;

/* Tile models decoded once per map into native arrays (the guest layout
 * costs more to unpack than to project). */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) FtVertex;   /* (a VU0 vector) */
typedef struct { u8 idx[4]; u32 uv0, uv1, uv23, rgbc, col[3]; } FtQuad;
typedef struct { u32 addr, v0, q0; u16 nv, nq, flat_count, packed; u8 mat_over, material_mask, table; float reach; /* its quads' centres, from its origin */ } FtModel;
#define FT_VPOOL 24576
#define FT_QPOOL 16384
static FtModel s_model[512];
static FtVertex s_vpool[FT_VPOOL];
/* A bounded secondary pool. Keep floats for the EE and odd-length runs.
 * Index zero means fallback. Both pools retire under models_sync. */
static FarVertexRef s_packed[4096] __attribute__((aligned(64)));
static u32 s_pused = 1;
int g_far_packed = 1;
static void pack_model(FtModel *m)
{
    const u32 n = m->nv;
    m->packed = 0;
    if (!g_far_packed || (n & 1) || !n || s_pused + 1 + n/2 > 4096) return;
    m->packed = (u16)s_pused;
    FarVertexRef *ref = &s_packed[s_pused];
    *ref = far_vertex_ref((uintptr_t)(ref + 1), n);
    for (u32 i = 0; i < n; i += 2) {
        const FtVertex *v = &s_vpool[m->v0 + i];
        const s16 pair[8] = {(s16)v[0].x,(s16)v[0].y,(s16)v[0].z,1,
                             (s16)v[1].x,(s16)v[1].y,(s16)v[1].z,1};
        memcpy(&ref[1+i/2], pair, sizeof pair);
    }
    s_pused += 1 + n/2;
}
/* EE reads the same packed words as VU1. Flat quads decode first. */
static u32 s_vq[FT_QPOOL][FAR_VU_QUAD_WORDS] __attribute__((aligned(16)));   /* the same quads as words for VU1 (ac3/far_vu.h) */
static float s_qc[FT_QPOOL][3];                 /* each quad's centre (model space) */
u32 g_map_generation, g_grid_revision;
static u32 s_vused, s_qused, s_key[3];
static u32 s_mat_key[FAR_VU_MATS], s_nmat;   /* the map's quad materials (ids in s_vq) */
static u8 s_mat_op[FAR_VU_MATS];

/* ---- the map's material tables ----
 * VU1 holds FAR_VU_MATS materials. Each model of a map with more numbered its
 * own from 0, so two tiles with other models could rarely share a call: a
 * city's view made some 400 of them, each setting up its constants, texture
 * pages, palettes and levels again, 10 ms of EE time (AC3LOG 22 Dec 2026,
 * mission 8). Here the models share tables: a model's materials all lie in
 * one table, chosen when the map loads for the fewest tables. The city's 125
 * materials make 22, the canyon's 39 make 8; a view's opaque tiles, drawn by
 * table (the Z buffer sorts them), need one call for each table in it.
 * A model with more than FAR_VU_MATS materials or a translucent one keeps
 * its own numbers and its place in the order. g_material_tables 0
 * (native_batch +4096): all of them do. */
#define FT_TABLES FAR_VU_TABLES
int g_material_tables = 1;
u32 g_tables, g_table_materials, g_table_models, g_table_alone;   /* (of the map; the last: models without one) */
static FarVuTable s_table[FT_TABLES];
static u8 s_table_n[FT_TABLES], s_table_of[512];
static u32 s_table_generation = ~0u, s_table_models;
extern const u8 *far_grid_models(void);
extern const u16 *far_grid_index(void);

static inline u32 table_slot(u32 t, u32 key, u32 op)
{
    u32 i = 0;
    while (i < s_table_n[t] && (s_table[t].key[i] != key || s_table[t].op[i] != op)) ++i;
    return i;
}

static void plan_tables(u32 models)
{
    if (s_table_generation == g_map_generation && s_table_models == models) return;
    s_table_generation = g_map_generation; s_table_models = models;
    memset(s_table_of, 0, sizeof s_table_of);
    memset(s_table_n, 0, sizeof s_table_n);
    g_tables = g_table_materials = g_table_models = g_table_alone = 0;
    if (!g_material_tables) return;
    typedef struct { u32 key[FAR_VU_MATS]; u8 op[FAR_VU_MATS], n; } Set;   /* a model's materials */
    Set *sets = calloc(512, sizeof *sets);
    if (!sets) return;
    far_grid_index();                          /* (reads the map if nothing has) */
    const u8 *used = far_grid_models();
    static struct { u32 key[FAR_VU_MATS + 1]; u8 op[FAR_VU_MATS + 1]; } all;   /* (the map's first nine) */
    u32 nall = 0;
    for (u32 i = 1; used && i < 512; ++i) {
        const u32 addr = used[i] ? tile_model(models, i) : 0;
        if (!addr) continue;
        Set *s = &sets[i];
        int fits = 1;
        for (u32 k = 0; k < 2; ++k) {
            const u32 list = mem_r32(addr + 12 + 4 * k), stride = k ? 48u : 36u;
            const s32 count = mem_r32s(list);
            for (u32 q = 0, p = list + 4; q < (u32)AC3_CLAMP(count, 0, 4096); ++q, p += stride) {
                const u32 key = (mem_r32(p + 24) >> 16) | (mem_r32(p + 20) >> 16) << 16, op = (mem_r32(p + 32) >> 24) & 3u;
                u32 j = 0;
                while (j < s->n && (s->key[j] != key || s->op[j] != op)) ++j;
                if (j < s->n) continue;
                if (nall <= FAR_VU_MATS) {
                    u32 a = 0;
                    while (a < nall && (all.key[a] != key || all.op[a] != op)) ++a;
                    if (a == nall) { all.key[a] = key; all.op[a] = (u8)op; ++nall; }
                }
                if (j == FAR_VU_MATS || (op & 2u)) { fits = 0; continue; }
                s->key[j] = key; s->op[j] = (u8)op; ++s->n;
            }
        }
        if (!fits) { s->n = 0; ++g_table_alone; }
    }
    /* few enough for one table: the frame's materials do (model_of) */
    if (nall > FAR_VU_MATS)
        for (u32 n = FAR_VU_MATS; n; --n)          /* the models with most materials first */
            for (u32 i = 1; i < 512; ++i) {
                const Set *s = &sets[i];
                if (s->n != n) continue;
                u32 best = FT_TABLES, least = FAR_VU_MATS + 1;
                for (u32 t = 0; t < g_tables && least; ++t) {
                    u32 more = 0;
                    for (u32 j = 0; j < n; ++j) more += table_slot(t, s->key[j], s->op[j]) == s_table_n[t];
                    if (s_table_n[t] + more <= FAR_VU_MATS &&
                        (more < least || (more == least && s_table_n[t] > s_table_n[best]))) { best = t; least = more; }
                }
                if (best == FT_TABLES) {
                    if (g_tables == FT_TABLES) { ++g_table_alone; continue; }
                    best = g_tables++;
                }
                for (u32 j = 0; j < n; ++j) {
                    const u32 at = table_slot(best, s->key[j], s->op[j]);
                    if (at < s_table_n[best]) continue;
                    s_table[best].key[at] = s->key[j]; s_table[best].op[at] = s->op[j];
                    ++s_table_n[best]; ++g_table_materials;
                }
                s_table_of[i] = (u8)(best + 1);
                ++g_table_models;
            }
    free(sets);
}

/* Where each of n tiles goes when they are drawn by table: key[i] its
 * far_vu_order, place[i] its number then, the tiles of one key in their order */
static void order_by_table(const u16 *key, u16 *place, u32 n)
{
    u16 count[FAR_VU_ORDERS] = {0};
    for (u32 i = 0; i < n; ++i) ++count[key[i]];
    for (u32 k = 0, at = 0; k < FAR_VU_ORDERS; ++k) { const u32 c = count[k]; count[k] = (u16)at; at += c; }
    for (u32 i = 0; i < n; ++i) place[i] = count[key[i]]++;
}

static const FtModel *model_of(u32 index, u32 addr)
{
    FtModel *m = &s_model[index];
    if (m->addr == addr) return m;
    const u32 stream = mem_r32(addr + 4);
    s32 nv = mem_r32s(stream);
    if (nv < 1) nv = 1;
    if (nv > 255) nv = 255;
    const u32 nverts = 3 * (((u32)nv + 2) / 3);
    u32 nq = 0;
    for (u32 gouraud = 0; gouraud < 2; ++gouraud) {
        s32 n = mem_r32s(mem_r32(addr + (gouraud ? 16 : 12)));
        nq += (u32)(n < 0 ? 0 : n > 4096 ? 4096 : n);
    }
    s_qused = (s_qused + 3) & ~3u;   /* (a model's quads start on 16 bytes: the renderer's DMA reads them in place) */
    display_far_written();           /* (and the cache is written back before it does: gs_core.c) */
    if (s_vused + nverts > FT_VPOOL || s_qused + nq > FT_QPOOL) return NULL;
    m->addr = addr; m->v0 = s_vused; m->q0 = s_qused; m->nv = (u16)nverts; m->nq = 0; m->mat_over = m->material_mask = 0; m->flat_count = 0;
    m->table = s_table_of[index];
    for (u32 g = 0; 3 * g < nverts; ++g) {
        const u32 at = stream + 4 + 20 * g;
        const u32 w0 = mem_r32(at), w1 = mem_r32(at + 4), w2 = mem_r32(at + 8);
        const u32 w3 = mem_r32(at + 12), w4 = mem_r32(at + 16);
        FtVertex *v = &s_vpool[s_vused + 3 * g];
        v[0].x = (s16)w0; v[0].y = (s16)(w0 >> 16); v[0].z = (s16)w3;
        v[1].x = (s16)w1; v[1].y = (s16)(w1 >> 16); v[1].z = (s16)(w3 >> 16);
        v[2].x = (s16)w2; v[2].y = (s16)(w2 >> 16); v[2].z = (s16)w4;
        v[0].w = v[1].w = v[2].w = 1.0f;
    }
    pack_model(m);
    s_vused += nverts;
    for (u32 gouraud = 0; gouraud < 2; ++gouraud) {
        const u32 list = mem_r32(addr + (gouraud ? 16 : 12)), stride = gouraud ? 48u : 36u;
        s32 n = mem_r32s(list);
        if (n > 4096) n = 4096;
        for (s32 i = 0; i < n; ++i) {
            const u32 p = list + 4 + stride * (u32)i;
            const u32 indices = mem_r32(p + 16);
            FtQuad scratch, *q = &scratch;
            int good = 1;
            for (u32 j = 0; j < 4; ++j) {
                q->idx[j] = (u8)(indices >> (8 * j));
                if (q->idx[j] >= nverts) good = 0;
            }
            if (!good) continue;
            if (!gouraud) ++m->flat_count;
            q->uv0 = mem_r32(p + 20); q->uv1 = mem_r32(p + 24); q->uv23 = mem_r32(p + 28);
            q->rgbc = mem_r32(p + 32);
            if (gouraud) for (u32 k = 0; k < 3; ++k) q->col[k] = mem_r32(p + 36 + 4 * k);
            for (u32 c = 0; c < 3; ++c) {
                const float *v0 = &s_vpool[s_vused - nverts + q->idx[0]].x, *v1 = &s_vpool[s_vused - nverts + q->idx[1]].x;
                const float *v2 = &s_vpool[s_vused - nverts + q->idx[2]].x, *v3 = &s_vpool[s_vused - nverts + q->idx[3]].x;
                s_qc[s_qused][c] = 0.25f * (v0[c] + v1[c] + v2[c] + v3[c]);
            }
            u32 *vq = s_vq[s_qused];
            vq[0] = indices; vq[1] = q->uv0; vq[2] = q->uv1; vq[3] = q->uv23; vq[4] = q->rgbc;
            for (u32 k = 0; k < 3; ++k) vq[5 + k] = gouraud ? q->col[k] : q->rgbc;
            u32 mat = 0;
            {
                const u32 key = (q->uv1 >> 16) | (q->uv0 >> 16) << 16, op = (q->rgbc >> 24) & 3u;
                if (m->table) {
                    mat = table_slot(m->table - 1u, key, op);
                    if (mat == s_table_n[m->table - 1u]) {   /* (not the model the map loaded with: numbers of its own) */
                        s_table_of[index] = 0;
                        s_vused = m->v0; s_qused = m->q0; m->addr = 0;
                        return model_of(index, addr);
                    }
                } else while (mat < s_nmat && (s_mat_key[mat] != key || s_mat_op[mat] != op)) ++mat;
                if (!m->table && mat == s_nmat) {
                    if (s_nmat < FAR_VU_MATS) { s_mat_key[mat] = key; s_mat_op[mat] = (u8)op; ++s_nmat; }
                    else m->mat_over = 1;   /* assign local ids below */
                }
            }
            if (mat < FAR_VU_MATS) m->material_mask |= 1u << mat;
            vq[8] = AC3_MIN(3 * (q->idx[0] / 3u) + 2u, nverts - 1u) << 8 | mat;   /* the cue vertex, as below */
            ++s_qused; ++m->nq;
        }
    }
    float reach = 0.0f;
    for (u32 q = 0; q < m->nq; ++q) {
        const float *c = s_qc[m->q0 + q], d = c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
        if (d > reach) reach = d;
    }
    m->reach = sqrtf(reach) + 1.0f;
    if (m->mat_over) {
        FarVuFrame local;
        for (u32 i = 0; i < m->nq;) {
            /* EE u32 and newlib uint32_t use distinct 32-bit base types. */
            uint32_t *q = (uint32_t *)s_vq[m->q0 + i];
            i += far_material_run(&local, q, q, m->nq - i);
        }
    }
    return m;
}

static u32 s_nvc_gen = 1;   /* near tiles' kept quads (NvCache): bumped when the models or the variety level change */
static void models_sync(u32 grid, u32 models, u32 table)
{
    static u32 generation;
    if (generation == g_map_generation && s_key[0] == grid && s_key[1] == models && s_key[2] == table) return;
    if (s_vused || s_qused) display_retire_geometry();
    generation = g_map_generation;
    s_key[0] = grid; s_key[1] = models; s_key[2] = table;
    for (u32 i = 0; i < 512; ++i) s_model[i].addr = 0;
    s_vused = s_qused = 0;
    s_pused = 1;
    s_nmat = 0;
    ++s_nvc_gen;
    plan_tables(models);
}

/* ---- the game's own tiles on VU1 (terrain_tiles.c) ----
 * Tiles that need no clipping or subdivision (all their polygons past the
 * game's subdivision depth and in front of the camera) skip the GTE and the
 * per-polygon work: the tile's model, decoded once (model_of), goes whole to
 * the far terrain's VU1 program with its view-space origin, which projects,
 * culls, depth-cues and (in the terrain fade band) fades it. */
#define NT_MAX 1024
#define NQ_MAX 16384
static FarVuTile s_ntile[2][NT_MAX];
static u16 s_nslot[2][NT_MAX];
u32 g_near_quad_peak, g_detail_quad_peak, g_quad_peak, g_quad_spills;
static u32 s_nquad[2][NQ_MAX][FAR_VU_QUAD_WORDS] __attribute__((aligned(16)));   /* the tiles' quads, grouped by palette band (each group from a group of four: 16 bytes) */
static u32 s_near_written[2]; /* high water since each arena's preceding far pass */
static FarVuFrame s_nframe[2];
static u32 s_nn, s_nq, s_nbuf, s_nlive;
/* The second terrain view (world flag 8: the other half of the map drawn
 * 3072 lower, Ghosts of the Past's walls mirrored in the river) goes the
 * same way: the same rotation, projection, palettes and fade, its tiles
 * after the first view's in the same list. It was projected and handed over
 * quad by quad on the EE, about 3 ms a frame. Its quads may use what the far
 * tiles left of the arena (s_nq_end, their tail). Drawn as before without
 * GROUND DETAIL (NEAR_PLAIN). g_second_vu 0 (native_batch +512): the EE. */
int g_second_vu = 1;
int g_second_view;            /* (frame_draw.c) the tiles being drawn are that view's */
static u32 s_nq_end = NQ_MAX;
static u32 s_nview_ot, s_nview_tick;   /* the frame the list belongs to */
u32 g_second_tiles;           /* (cumulative) */
#define NEAR_PLAIN 0x8000u    /* in a tile's slot (runtime/src/gpu/gpu_hooks.c) */
static s32 s_band_slot[17];                         /* the palette bands' entries, far to near */
static u32 s_nbands;

/* TERRAIN VARIETY changes a tile's quads (colours, mirrored UVs) by where
 * it lies only: each tile's changed quads are kept by position across
 * frames (most tiles have a few quads), not worked out again every frame */
/* Four nine-word quads are the smallest group with a whole-qword
 * stride. Baseline probes start every eight quads, the wider policy can
 * fill both halves. A city's view needs more than 512 lines: 45 tiles a
 * picture found all their lines in use and were made again. (A debug build
 * has no room for more.) */
#ifdef AC3_DEBUG
#define NVC_LOG2 9
#else
#define NVC_LOG2 10
#endif
#define NVC (1 << NVC_LOG2)
#define NVC_Q 4
_Static_assert((NVC_Q * FAR_VU_QUAD_WORDS) % 4 == 0, "unaligned terrain REF");
int g_cache_rescue;
u32 g_rescue_near, g_rescue_detail, g_rescue_busy;
int g_compact_spans = 1;
u32 g_compact_saved;
/* Exact spans use fixed non-overlapping lanes within each pin word.
 * Never match a suffix of a previous allocation as if it were its head. */
static inline u32 cache_probe(u32 hash, u32 probe, u32 stride, u32 span)
{
    const u32 mix = hash + probe * 67u * stride;
    if (!(span & (span - 1))) return mix & (NVC - 1) & ~(span - 1);
    static const unsigned char lanes[17] = {0,32,16,10,8,6,5,4,4,3,3,2,2,2,2,2,2};
    const u32 word = ((hash >> 5) + probe * 7) & (NVC / 32 - 1);
    return word * 32 + (((mix & 31) * lanes[span]) >> 5) * span;
}
static inline u32 cache_span(u32 count)
{
    u32 span = 1;
    if (g_compact_spans) return (count + NVC_Q - 1) / NVC_Q;
    while (span * NVC_Q < count) span *= 2;
    return span;
}
typedef struct { s32 tx, tz; u32 addr, gen; } NvCache;
static NvCache s_nvc[NVC];
static u32 s_near_data[NVC * NVC_Q][FAR_VU_QUAD_WORDS] __attribute__((aligned(64)));
/* Avoid rejecting dense city models solely on map material count. */
int g_near_dense = 1, g_near_local = 1;
u32 g_near_hit, g_near_miss, g_near_busy, g_near_local_tiles, g_near_retry, g_near_bad;
/* A cached model can be referenced by either or both picture lists.
 * Clear just the reclaimed arena's pins after the GPU releases its REFs. */
static u32 s_nvc_pins[2][NVC / 32];
void terrain_begin_picture(u32 ot, u32 buf)
{
    display_begin_world(ot, buf);
    memset(s_nvc_pins[buf], 0, sizeof s_nvc_pins[buf]);
    s_nq = 0;
    s_nbuf = buf;
}

static inline int cache_pinned(u32 cell)
{
    return ((s_nvc_pins[0][cell >> 5] | s_nvc_pins[1][cell >> 5]) >> (cell & 31)) & 1u;
}

/* cache_probe puts the complete span in one pin word. */
static inline u32 near_pin_mask(u32 id, u32 span)
{
    return ((1u << span) - 1u) << (id & 31);
}

int g_near_wide = 1;
u32 g_near_extra;
/* An immutable model can share a live REF on a full tag match. Keep
 * looking past free victims for a hit including the secondary probes. */
static int near_cache_slot(NvCache key, u32 span, int *hit)
{
    const u32 bits = ((u32)key.tx * 0x9E3779B1u ^ (u32)key.tz * 0x85EBCA77u ^
                      key.addr * 0x2C1B3C6Du) >> (32 - NVC_LOG2);
    const u32 hash = g_near_wide ? bits : bits & ~1u;
    const u32 stride = !g_near_wide && span == 1 ? 2 : span;
    u32 probes = !g_near_dense ? 1u : g_near_wide ? 8u : 4u;
    int free_slot = -1;
    *hit = 0;
    for (u32 probe = 0; probe < probes; ++probe) {
        const u32 id = cache_probe(hash, probe, stride, span);
        u32 i = id;
        do {
            const NvCache *t = &s_nvc[i];
            if (t->tx != key.tx || t->tz != key.tz || t->addr != key.addr || t->gen != key.gen)
                break;
        } while (++i < id + span);
        if (i == id + span) {
            g_near_extra += probe >= 4;
            g_rescue_near += probe >= 8;
            *hit = 1;
            return id;
        }
        if (free_slot >= 0) continue;
        const u32 pins = s_nvc_pins[0][id >> 5] | s_nvc_pins[1][id >> 5];
        if (!(pins & near_pin_mask(id, span))) free_slot = id;
        else if (probe == 7 && g_cache_rescue) probes = 16;
    }
    if (probes == 16) {
        if (free_slot < 0) ++g_rescue_busy;
        else ++g_rescue_near;
    }
    return free_slot;
}

/* sky_copy_strips uploads sixteen textured palettes and then schedules
 * a solid fog fill (index 16). The walk descends and hooks precede packets.
 * The cut can fall beyond the last real upload, especially on short maps. */
static u32 s_near_limit = 4093;
static u32 detail_entry(u32 buckets, s32 cut)
{
    s32 next = 0, last = 0;
    if (!buckets) return 4093;
    const s32 slot = (cut + 128) >> 3;
    for (u32 i = 0; i < 16; ++i) {
        const s32 b = mem_r16s(buckets + 2 * i);
        if (b <= 0 || b > 4094) continue;
        if (b > slot && (!next || b < next)) next = b;
        if (b > last) last = b;
    }
    return next ? next - 1 : last ? last - 1 : 4093;
}

/* Index the 17 sorted upload depths by blocks of 32 OT entries.
 * Each hint skips exactly the boundaries strictly above its block. */
static u8 s_band_hint[128] AC3_HOT;
static void index_bands(void)
{
    u32 k = 0;
    for (int b = 127; b >= 0; --b) {
        while (k < s_nbands && s_band_slot[k] > 32 * b + 31) ++k;
        s_band_hint[b] = (u8)k;
    }
}

/* the frame's start (terrain_draw_tiles): 0 if VU1 cannot take tiles now */
int near_vu_begin(void)
{
    if (g_second_view) {   /* on after the first view's, if this frame has one */
        if (!g_second_vu || !display_far_vu_ok() || !s_nview_ot || s_nview_ot != mem_r32(mem_r32(G_WORLD) + 16) ||
            s_nview_tick != mem_r32(mem_r32(G_WORLD) + 12)) return 0;
        s_nlive = 1;
        return 1;
    }
    s_nlive = 0; s_nn = 0; s_nq = 0; s_nq_end = NQ_MAX; s_nview_ot = 0;
    if (!display_far_vu_ok() || !(g_view_distance || g_setting[SET_TERRAIN_DRAW])) return 0;
    const u32 world = mem_r32(G_WORLD), map = world + 580;
    const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
    if (!grid || !models) return 0;
    models_sync(grid, models, mem_r32(world + 600));
    s_nbuf = mem_r32(mem_r32(G_SCENE) + 4) & 1u;
    FarVuFrame *fr = &s_nframe[s_nbuf];
    fr->arena_bit = 1u << s_nbuf;
    for (u32 i = 0; i < 3; ++i)
        for (u32 j = 0; j < 3; ++j) fr->r[i][j] = (float)mem_r16s(world + 76 + 2 * (3 * i + j)) / 4096.0f;
    float h = (float)(s32)read_geom_screen();
    fr->h = h < 1.0f ? 1.0f : h;
    fr->ofx = (float)(s32)gte_cfc2(24) / 65536.0f; fr->ofy = (float)(s32)gte_cfc2(25) / 65536.0f;
    fr->squeeze = (float)g_gte_x_squeeze / 65536.0f;
    const float dqa = (float)(s16)gte_cfc2(27), dqb = (float)(s32)gte_cfc2(28);
    fr->A = fr->h * 65536.0f; fr->qmax = 131071.0f; fr->K1 = dqa * (float)(1 << gte_fog_shift) / 4096.0f; fr->K0 = dqb / 4096.0f;
    for (u32 c = 0; c < 3; ++c) fr->fc[c] = (s32)gte_cfc2(21 + c);
    /* the terrain fade band, when the renderer has it on (gs_fade.c's numbers) */
    fr->fog = 0;
    if (g_terrain_fade) { fr->farthest = (float)(g_terrain_near_cut - 1500); fr->fade_from = fr->farthest - 6000.0f; }
    else { fr->farthest = 1e9f; fr->fade_from = 1e9f; }
    /* The game swaps the terrain's palettes per depth band: band i's go in
     * at entry buckets[i] (palette_depth.c, sky_copy.c), so a polygon at
     * entry s is drawn with the band whose entry is the nearest at or past
     * it. Here: those entries, far to near (without duplicates). */
    s_nbands = 0;
    const u32 buckets = mem_r32(world + 648);
    s_near_limit = g_view_distance && g_setting[SET_FAR_DETAIL] && !(mem_r32(world) & 0x200u)
        ? detail_entry(buckets, g_terrain_near_cut) : 4093;
    if (buckets) {
        s32 b[17];
        for (u32 i = 0; i < 17; ++i) b[i] = mem_r16s(buckets + 2 * i);
        for (u32 i = 0; i < 17; ++i)          /* (sort, far first) */
            for (u32 j = i + 1; j < 17; ++j) if (b[j] > b[i]) { const s32 t = b[i]; b[i] = b[j]; b[j] = t; }
        for (u32 i = 0; i < 17; ++i)
            if (b[i] > 0 && b[i] < 4096 && (!s_nbands || b[i] != s_band_slot[s_nbands - 1])) s_band_slot[s_nbands++] = b[i];
    }
    index_bands();
    s_nlive = 1;
    s_nview_ot = mem_r32(world + 16); s_nview_tick = mem_r32(world + 12);
    return 1;
}

static void vary_quad(const FtModel *m, u32 *dst)
{
    s32 cx[4], cz[4];
    for (u32 k = 0; k < 4; ++k) {
        const FtVertex *v = &s_vpool[m->v0 + ((dst[0] >> (8 * k)) & 255u)];
        cx[k] = (s32)v->x; cz[k] = (s32)v->z;
    }
    tv_quad(cx, cz, &dst[1], &dst[2], &dst[3], &dst[4]);
}

/* The hook at slot b runs BEFORE the packet that changes the palette
 * there. A quad at b still uses the old palette. Group lower slots at
 * b-1, after the upload, without crossing another palette change.
 */
#define NEAR_GROUPS 18u  /* 17 changes plus the initial palette */
int g_near_bands = 1;
static inline u32 band_entry(s32 s)
{
    if (s < 0 || s >= (s32)s_near_limit) return s_near_limit;
    if (!g_near_bands) return (u32)s;
    u32 k = s_band_hint[(u32)s >> 5];
    while (k < s_nbands && s_band_slot[k] > s) ++k;
    return k && (u32)s_band_slot[k - 1] <= s_near_limit ?
        (u32)s_band_slot[k - 1] - 1 : s_near_limit;
}

/* A tile all in one band: its quads read by the DMA where they lie, in the
 * model or in the variety cache */
static void near_tile_whole(const FtModel *m, const u32 (*quads)[FAR_VU_QUAD_WORDS], s32 ox, s32 oy, s32 oz, u32 slot, u32 mask, int clip)
{
    const FarVuFrame *fr = &s_nframe[s_nbuf];
    FarVuTile *t = &s_ntile[s_nbuf][s_nn];
    t->local_mats = m->mat_over;
    t->table = m->table; t->clip = (u8)clip;
    t->material_mask = (u8)mask;
    g_near_local_tiles += m->mat_over;
    s_nslot[s_nbuf][s_nn++] = (u16)slot;
    t->o[0] = (float)ox; t->o[1] = (float)oy; t->o[2] = (float)oz;
    t->fade = !clip && (float)oz + FT_TILE_REACH > fr->fade_from ? far_vu_fade((float)oz, fr->farthest) : 0;
    t->packed = 0;
    t->verts = &s_vpool[m->v0].x; t->nv = m->nv;
    t->quads = (const uint32_t *)quads[0]; t->nq = m->nq;
}

/* A tile (its model's grid index and address, its origin in view space):
 * 1 if VU1 takes it. Its quads are grouped by the palette band their depth
 * falls in, each group a tile record of its own, filed at that band. clip:
 * some of it lies behind the camera or past the GS's range (vu1_clip.vsm). */
int g_near_clip = 1;          /* 0 (native_batch +32768): those on the EE, in patches */
int near_vu_tile(u32 index, u32 addr, s32 ox, s32 oy, s32 oz, int clip)
{
    extern int g_vu_near_grid;
    if (!s_nlive || (clip && !(g_near_clip && g_vu_near_grid))) return 0;
    const FtModel *m = model_of(index & 511u, addr);
    if (!m || (m->mat_over && !g_near_local) || m->nv > 256 || !m->nq) {
        ++g_near_retry;
        return 0;
    }
    /* The two source lists can each have 4096 quads. Never overrun qe. */
    static u16 qe[4096];
    if (m->nq > sizeof qe / sizeof qe[0] || s_nn >= NT_MAX) return 0;
    const u32 plain = g_second_view ? NEAR_PLAIN : 0u;
    g_second_tiles += plain != 0;
    const FarVuFrame *fr = &s_nframe[s_nbuf];
    const float r20 = fr->r[2][0], r21 = fr->r[2][1], r22 = fr->r[2][2];
    /* the tile's quads as TERRAIN VARIETY changes them, kept (NvCache) */
    const u32 (*quads)[FAR_VU_QUAD_WORDS] = &s_vq[m->q0];
    int tv = g_tv_tile;
    s32 tx, tz;
    if (tv && m->nq <= (g_near_dense ? 64 : 8) && tv_tile_pos(&tx, &tz)) {
        static int s_level = -1;
        if (s_level != tv_level()) { s_level = tv_level(); ++s_nvc_gen; }
        const u32 span = cache_span(m->nq);
        const NvCache key = {tx, tz, addr, s_nvc_gen};
        int hit;
        const int cell = near_cache_slot(key, span, &hit);
        if (cell >= 0) {
            if (span & (span-1)) g_compact_saved += (span < 4 ? 4 : span < 8 ? 8 : 16) - span;
            u32 (*data)[FAR_VU_QUAD_WORDS] = s_near_data + cell * NVC_Q;
            if (!hit) {
                ++g_near_miss;
                memcpy(data, quads, m->nq * sizeof *data);
                for (u32 q = 0; q < m->nq; ++q) vary_quad(m, data[q]);
                display_far_range(data, m->nq * sizeof *data);
            } else {
                ++g_near_hit;
#ifdef FT_CHECK
                if ((g_near_hit & 63) == 1) {
                    for (u32 q = 0; q < m->nq; ++q) {
                        u32 ref[FAR_VU_QUAD_WORDS];
                        memcpy(ref, quads[q], sizeof ref);
                        vary_quad(m, ref);
                        if (memcmp(ref, data[q], sizeof ref)) { ++g_near_bad; break; }
                    }
                }
#endif
            }
            if (!hit)
                for (u32 i = cell; i < cell + span; ++i) s_nvc[i] = key;
            s_nvc_pins[s_nbuf][cell >> 5] |= near_pin_mask(cell, span);
            quads = (const u32 (*)[FAR_VU_QUAD_WORDS])data;
            tv = 0;
        } else ++g_near_busy;
    }
    /* most tiles lie in one palette band whole: the same quads and materials
     * as the model's, nothing to go through */
    if (!tv) {
        const s32 near = (s32)((float)oz - m->reach) + 128, far = (s32)((float)oz + m->reach) + 129;
        const u32 e = band_entry(near < 0 ? 0 : near >> 3);
        if (e == band_entry(far < 0 ? 0 : far >> 3)) {
            near_tile_whole(m, quads, ox, oy, oz, e | plain, m->mat_over ? 0 : m->material_mask, clip);
            return 1;
        }
    }
    /* each quad's band entry, then a counting pass per band */
    u32 first[NEAR_GROUPS], direct[NEAR_GROUPS];
    u32 masks[NEAR_GROUPS], entries[NEAR_GROUPS], size[NEAR_GROUPS], cursor[NEAR_GROUPS], ne = 0;
    for (u32 q = 0; q < m->nq; ++q) {
        const float *c = s_qc[m->q0 + q];
        const s32 d = (s32)((float)oz + r20 * c[0] + r21 * c[1] + r22 * c[2]) + 128;
        const u32 e = band_entry(d < 0 ? 0 : d >> 3);   /* (a quad about the camera: the nearest band) */
        u32 k = q ? qe[q - 1] : 0;
        if (k && entries[k] != e) k = 0;
        while (k < ne && entries[k] != e) ++k;
        if (k == ne) {
            if (ne == NEAR_GROUPS) return 0;  /* retry the entire tile on the original path */
            masks[ne] = size[ne] = 0;
            first[k] = q;
            direct[k] = !tv && !(q & 3u);
            entries[ne++] = e;
        } else if (qe[q - 1] != k) direct[k] = 0;
        qe[q] = (u16)k;
        masks[k] |= 1u << (quads[q][8] & 7u);
        ++size[k];
    }
    if (!tv && ne == 1) {
        near_tile_whole(m, quads, ox, oy, oz, entries[0] | plain, m->mat_over ? 0 : masks[0], clip);
        return 1;
    }
    /* Stable scatter into aligned ranges. Validate the entire reservation
     * before publishing any tile, so fallback cannot duplicate a group. */
    if (s_nn + ne > NT_MAX) return 0;
    /* A palette band already contiguous and DMA aligned needs no
     * reservation. Track the first source quad and reject split runs. */
    /* A palette split can reorder or remove local materials. Rebuild
     * those IDs in owned storage only, never in the shared model. */
    if (m->mat_over) memset(direct, 0, ne * sizeof *direct);
    u32 end = s_nq;
    for (u32 k = 0; k < ne; ++k) {
        if (direct[k]) continue;
        cursor[k] = (end + 3) & ~3u;
        end = cursor[k] + size[k];
    }
    if (end > s_nq_end) { ++g_quad_spills; return 0; }
    if (end > g_near_quad_peak) g_near_quad_peak = end;
    if (end > g_quad_peak) g_quad_peak = end;
    if (end != s_nq)
        display_far_range(&s_nquad[s_nbuf][s_nq], (end - s_nq) * sizeof s_nquad[0][0]);
    if (end > s_near_written[s_nbuf]) s_near_written[s_nbuf] = end;
    s_nq = end;
    for (u32 k = 0; k < ne; ++k) {
        FarVuTile *t = &s_ntile[s_nbuf][s_nn];
        t->local_mats = m->mat_over;
        t->table = m->table; t->clip = (u8)clip;
        t->material_mask = m->mat_over ? 0 : masks[k];
        s_nslot[s_nbuf][s_nn++] = (u16)(entries[k] | plain);
        t->o[0] = (float)ox; t->o[1] = (float)oy; t->o[2] = (float)oz;
        t->fade = !clip && (float)oz + FT_TILE_REACH > fr->fade_from ? far_vu_fade((float)oz, fr->farthest) : 0;
        t->packed = 0;
        t->verts = &s_vpool[m->v0].x; t->nv = m->nv;
        t->quads = direct[k] ? (const uint32_t *)quads[first[k]]
                              : (const uint32_t *)s_nquad[s_nbuf][cursor[k]];
        t->nq = size[k];
    }
    for (u32 q = 0; q < m->nq; ++q) {
        if (direct[qe[q]]) continue;
        const u32 *src = quads[q];
        u32 *dst = s_nquad[s_nbuf][cursor[qe[q]]++];
        for (u32 w = 0; w < FAR_VU_QUAD_WORDS; ++w) dst[w] = src[w];
        if (tv) vary_quad(m, dst);
    }
    if (m->mat_over) {
        ++g_near_local_tiles;
        for (u32 k = 0; k < ne; ++k) {
            FarVuFrame local;
            uint32_t *data = (uint32_t *)s_nquad[s_nbuf][cursor[k] - size[k]];
            for (u32 q = 0; q < size[k]; ) {
                uint32_t *part = data + q * FAR_VU_QUAD_WORDS;
                q += far_material_run(&local, part, part, size[k] - q);
            }
        }
    }
    return 1;
}

/* the frame's end: the tiles to the renderer (the materials are the map's) */
void near_vu_end(int main)
{
    if (!s_nlive) {   /* (nothing this frame: the renderer forgets the last list) */
        if (main) display_near_vu((mem_r32(mem_r32(G_WORLD) + 16) + 4 + 4 * 4093) & 0x00FFFFFFu, NULL, NULL, NULL, 0);
        return;
    }
    FarVuFrame *fr = &s_nframe[s_nbuf];
    for (u32 i = 0; i < s_nmat; ++i) { fr->mat_key[i] = s_mat_key[i]; fr->mat_op[i] = s_mat_op[i]; }
    fr->nmat = s_nmat;
    fr->tables = s_table;
    const u32 world = mem_r32(G_WORLD);
    display_near_vu((mem_r32(world + 16) + 4 + 4 * 4093) & 0x00FFFFFFu, fr, s_ntile[s_nbuf], s_nslot[s_nbuf], s_nn);
    s_nlive = 0;
}

/* Only the EE fallback expands tiles into polygons. Its staging space is
 * never submitted by reference. Keep it off the normal VU1 memory budget. */
typedef struct { FarPoly polys[FT_MAX_POLYS]; u16 next[FT_MAX_POLYS]; } FtScratch;
static FtScratch *s_ee;
#define FT_VTILES 1024
#define FT_VBANDS 64
/* Only vary retained tiles. The near list is complete by now, so use
 * the spare tail of its frame buffer, nearest first. Keep DMA sources
 * immutable and fall back to the original model for a whole tile on overflow. */
int g_far_variety = 1;
int g_far_detail_cache = 1;
/* Only transient CPU lists live here. The guest owns the first KiB.
 * No pointer to this workspace may survive the terrain walk. */
typedef struct {
    struct { s16 x, z; u16 index; } cells[FT_VTILES];
    u16 sizes[FT_VBANDS], heads[FT_VBANDS], next[FT_VTILES];
} FtWork;
_Static_assert(sizeof(FtWork) <= SPR_TERRAIN_BYTES, "terrain scratch overflow");
static FtWork s_regular;
#ifdef _EE
int g_far_scratch = 1;
int g_far_row_vu0 = 1;
#define FT_WORK (g_far_scratch ? (FtWork *)SPR_TERRAIN : &s_regular)
#else
#define FT_WORK (&s_regular)
#endif
#define s_cell (FT_WORK->cells)
#define s_sizes (FT_WORK->sizes)
#define s_vband (FT_WORK->heads)
#define s_vnext (FT_WORK->next)

/* A one-quad cell would otherwise occupy four quad slots for alignment.
 * Retain its complete DMA line until the same scene buffer comes back.
 * Probe alternate lines before spilling into the normal tail. */
typedef struct {
    u32 q[FAR_VU_QUAD_WORDS];
    u32 addr, gen, frame;
    s16 x, z;
    u32 level, index, pad;
} DetailCell;
_Static_assert(sizeof(DetailCell) == 64, "detail cache line");
static DetailCell s_detail_cells[2][512] __attribute__((aligned(64)));
static u32 s_detail_frame, s_detail_dirty[16];

/* One tag per four quads. A large tile owns a contiguous span so the
 * VIF REF remains a single transfer. Smaller fills may have replaced any
 * part of an old span, so validate every tag before using the payload. */
/* Coordinates and index have the same widths as FtWork.cells. */
typedef struct { u32 gen, frame, addr; u16 index; u8 level, count; s16 x, z; } DetailTag;
_Static_assert(sizeof(DetailTag) == 20, "detail tag budget");
int g_dense_cache = 1;
u32 g_detail_hits, g_detail_fills, g_detail_tail, g_detail_checks, g_detail_bad;

int g_detail_wide = 1;
u32 g_detail_alt, g_tail_single, g_tail_multi, g_tail_large, g_tail_quads;

/* The primary index repeats every 32 x 16 cells. Mix the high coordinate
 * bits into the odd stride so repeated blocks spread out. The current
 * picture owns every line it has touched until arena retirement. */
static DetailCell *detail_single(u32 buf, s32 x, s32 z, u32 addr, u32 index, u32 level)
{
    const u32 base = ((u32)x & 31u) | (((u32)z & 15u) << 5);
    const u32 step = (((u32)x >> 5) * 173u + ((u32)z >> 4) * 67u + 97u) | 1u;
    DetailCell *victim = NULL;
    u32 oldest = 0;
    u32 probes = g_detail_wide ? 4u : 1u;
    for (u32 p = 0; p < probes; ++p) {
        DetailCell *e = &s_detail_cells[buf][(base + p * step) & 511u];
        const u32 age = s_detail_frame - e->frame;
        if (!age) {
            if (p == 3 && !victim && g_cache_rescue) probes = 8;
            continue;
        }
        if (e->gen == s_nvc_gen && e->addr == addr && e->index == index &&
            e->x == x && e->z == z && e->level == level) {
            victim = e;
            break;
        }
        if (age > oldest) { oldest = age; victim = e; }
    }
    if (probes == 8) {
        if (!victim) ++g_rescue_busy;
        else ++g_rescue_detail;
    }
    if (victim && victim != &s_detail_cells[buf][base]) ++g_detail_alt;
    return victim;
}

static int detail_slot(DetailTag *tags, DetailTag key, u32 span, int *hit)
{
    const u32 bits = (u32)key.x * 17u + (u32)key.z * 61u;
    const u32 hash = g_detail_wide ? bits : bits << 1;
    const u32 stride = !g_detail_wide && span == 1 ? 2 : span;
    int victim = -1;
    u32 oldest = 0;
    *hit = 0;
    u32 probes = !g_dense_cache ? 1u : g_detail_wide ? 8u : 4u;
    for (u32 probe = 0; probe < probes; ++probe) {
        const u32 id = cache_probe(hash, probe, stride, span);
        u32 age = ~0u;
        int same = 1;
        for (u32 q = 0; q < span; ++q) {
            const DetailTag *t = &tags[id + q];
            if (t->frame == key.frame) { age = 0; same = 0; break; }
            if (key.frame - t->frame < age) age = key.frame - t->frame;
            if (same && (t->gen != key.gen || t->addr != key.addr || t->index != key.index ||
                t->count != key.count || t->level != key.level || t->x != key.x || t->z != key.z))
                same = 0;
            if (!same && age <= oldest) break;
        }
        if (same) { if (probe >= 8) ++g_rescue_detail; *hit = 1; return (int)id; }
        if (age > oldest) { oldest = age; victim = (int)id; }
        if (probe == 7 && victim < 0 && g_cache_rescue) probes = 16;
    }
    if (probes == 16) {
        if (victim < 0) ++g_rescue_busy;
        else ++g_rescue_detail;
    }
    return victim;
}

/* The tail is filled downwards. Identical ranges from the last pass
 * in THIS arena can remain read-only. Track near writes even on frames
 * that never reach the far pass. No older allocation may be reused. */
typedef struct { DetailTag key; u32 start; } TailRange;
static TailRange s_tail[2][256];
static u32 s_tail_pass[2], s_tail_dirty;
u32 g_tail_reused, g_tail_saved;

static void tail_begin(u32 buf)
{
    if (!++s_tail_pass[buf]) {
        memset(s_tail[buf],0,sizeof s_tail[buf]);
        s_tail_pass[buf] = 1;
    }
    s_tail_dirty = NQ_MAX;
}

static int tail_match(u32 buf, u32 start, DetailTag key)
{
    TailRange *r = &s_tail[buf][((start >> 2) * 2654435761u) >> 24];
    const DetailTag *p = &r->key;
    const int hit = start >= s_near_written[buf] && r->start == start &&
        p->frame && p->frame + 1 == key.frame && p->gen == key.gen &&
        p->addr == key.addr && p->index == key.index && p->count == key.count &&
        p->level == key.level && p->x == key.x && p->z == key.z;
    *r = (TailRange){key,start};
    return hit;
}

static void vary_detail(FarVuTile *tile, u32 slot, u32 buf, u32 *end)
{
    const u32 n = tile->nq, index = s_cell[slot].index;
    const FtModel *m = &s_model[index];
    const s32 x = s_cell[slot].x, z = s_cell[slot].z;
    if (n == 1 && s_detail_frame) {
        const u32 level = tv_level();
        DetailCell *e = detail_single(buf, x, z, m->addr, index, level);
        if (e) {
            if (e->gen != s_nvc_gen || e->addr != m->addr || e->index != index ||
                e->x != x || e->z != z || e->level != level) {
                if (!tv_tile(x, z, index, m->addr)) return;
                memcpy(e->q, tile->quads, sizeof e->q);
                vary_quad(m, e->q);
                e->x = x; e->z = z; e->addr = m->addr; e->index = index; e->gen = s_nvc_gen; e->level = level;
                const u32 id = (u32)(e - s_detail_cells[buf]);
                s_detail_dirty[id >> 5] |= 1u << (id & 31);
#ifdef FT_CHECK
            } else if (((slot + s_detail_frame) & 63) == 1 && tv_tile(x, z, index, m->addr)) {
                u32 ref[FAR_VU_QUAD_WORDS];
                ++g_detail_checks;
                memcpy(ref, tile->quads, sizeof ref);
                vary_quad(m, ref);
                if (memcmp(ref, e->q, sizeof ref)) ++g_detail_bad;
#endif
            }
            e->frame = s_detail_frame;
            tile->quads = (const uint32_t *)e->q;
            return;
        }
    }
    /* Each list owns its cache until terrain_begin_picture retires that
     * arena's DMA. Never evict a line already referenced in this picture.
     * Keep CPU tags separate from the DMA payload so a hit dirties no REF. */
    if (g_far_detail_cache && n >= 2 && n <= (g_dense_cache ? 64 : 8) && s_detail_frame) {
        static DetailTag tags[2][NVC];
        static u32 payload[2][NVC * NVC_Q][FAR_VU_QUAD_WORDS] __attribute__((aligned(64)));
        const DetailTag key = {s_nvc_gen, s_detail_frame, m->addr, index, tv_level(), n, x, z};
        const u32 span = cache_span(n);
        int hit;
        const int id = detail_slot(tags[buf], key, span, &hit);
        if (id >= 0) {
            if (span & (span-1)) g_compact_saved += (span < 4 ? 4 : span < 8 ? 8 : 16) - span;
            u32 (*data)[FAR_VU_QUAD_WORDS] = payload[buf] + id * NVC_Q;
            if (!hit) {
                if (!tv_tile(x, z, index, m->addr)) return;
                memcpy(data, tile->quads, n * sizeof *data);
                for (u32 q = 0; q < n; ++q) vary_quad(m, data[q]);
                display_far_range(data, n * sizeof *data);
                ++g_detail_fills;
            } else {
                ++g_detail_hits;
#ifdef FT_CHECK
                if ((g_detail_hits & 63) == 1 && tv_tile(x, z, index, m->addr)) {
                    ++g_detail_checks;
                    for (u32 q = 0; q < n; ++q) {
                        u32 ref[FAR_VU_QUAD_WORDS];
                        memcpy(ref, tile->quads + q * FAR_VU_QUAD_WORDS, sizeof ref);
                        vary_quad(m, ref);
                        if (memcmp(ref, data[q], sizeof ref)) { ++g_detail_bad; break; }
                    }
                }
#endif
            }
            for (u32 q = 0; q < span; ++q) {
                if (!hit) tags[buf][id + q] = key;
                else tags[buf][id + q].frame = s_detail_frame;
            }
            tile->quads = (const uint32_t *)data;
            return;
        }
    }
    ++g_detail_tail;
    if (n == 1) ++g_tail_single;
    else if (n <= 64) ++g_tail_multi;
    else ++g_tail_large;
    if (n > *end) { ++g_quad_spills; return; }
    const u32 start = (*end - n) & ~3u;
    if (buf == s_nbuf && start < s_nq) { ++g_quad_spills; return; }
    u32 (*out)[FAR_VU_QUAD_WORDS] = &s_nquad[buf][start];
    if (!tv_tile(x, z, index, m->addr)) return;
    if (g_compact_spans && n <= 255) {
        const DetailTag key = {s_nvc_gen,s_tail_pass[buf],m->addr,index,tv_level(),n,x,z};
        if (tail_match(buf,start,key)) {
#ifdef FT_CHECK
            ++g_detail_checks;
            for (u32 q=0; q<n; ++q) {
                u32 ref[FAR_VU_QUAD_WORDS];
                memcpy(ref,tile->quads+q*FAR_VU_QUAD_WORDS,sizeof ref);
                vary_quad(m,ref);
                if (memcmp(ref,out[q],sizeof ref)) { ++g_detail_bad; break; }
            }
#endif
            ++g_tail_reused;
            g_tail_saved += n;
            tile->quads = (const uint32_t *)out;
            *end = start;
            return;
        }
    }
    s_tail_dirty = start;
    memcpy(out, tile->quads, n * sizeof *out);
    for (u32 q = 0; q < n; ++q) vary_quad(m, out[q]);
    tile->quads = (const uint32_t *)out;
    g_tail_quads += n;
    *end = start;
}

static FarVuTile s_vtile[FT_VTILES], s_vsorted[2][FT_VTILES];
static FarVuFrame s_vframe[2];

/* Empty lists use the address only to identify the owning frame. */
static u32 s_owner[2];
static u16 s_bucket_head[FT_BUCKETS];

/* Only the sorted copy escapes far_terrain. Reuse an unsorted slot from
 * the deepest band on overflow. A partially covered band is replaced
 * entirely by the mesh, so traversal order cannot decide which side wins. */
typedef struct { u32 count, deepest, first_missing; } FtPick;
static inline int pick_slot(FtPick *p, u32 band)
{
    u32 slot;
    if (p->count < FT_VTILES) slot = p->count++;
    else {
        while (p->deepest && s_vband[p->deepest] == 0xFFFF) --p->deepest;
        const u32 lost = AC3_MAX(band, p->deepest);
        if (lost < p->first_missing) p->first_missing = lost;
        if (band >= p->deepest) return -1;
        --s_sizes[p->deepest];
        slot = s_vband[p->deepest];
        s_vband[p->deepest] = s_vnext[slot];
    }
    if (band > p->deepest) p->deepest = band;
    ++s_sizes[band];
    s_vnext[slot] = s_vband[band];
    s_vband[band] = (u16)slot;
    return (int)slot;
}

static s32 border(s32 index)
{
    if ((s16)index < 0) index &= 7;
    if ((s16)index >= 256) index = (index & 7) | 248;
    return (s16)index;
}

static s32 floor_div(s32 a, s32 b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }

static inline u32 clampu8(s32 v) { return (u32)(v < 0 ? 0 : v > 255 ? 255 : v); }

/* The game's depth cue: colour towards the far colour by ir0 (0..4096). */
static u32 cue(u32 colour, s32 ir0, const s32 far[3])
{
    u32 out = colour & 0xFF000000u;
    for (u32 c = 0; c < 3; ++c) {
        const s32 v = (s32)((colour >> (8 * c)) & 0xFFu) * 16;
        out |= clampu8((v + ir0 * (far[c] - v) / 4096) / 16) << (8 * c);
    }
    return out;
}

/* Depth of a tile's centre at the map's ground height (the game's test). */
double far_tile_depth(u32 position)
{
    const u32 world = mem_r32(G_WORLD), view = mem_r32(world + 40);
    const s32 camX = mem_r32s(view + 4) >> 12, camY = mem_r32s(view + 8) >> 12, camZ = mem_r32s(view + 12) >> 12;
    const s32 tx = floor_div(mem_r32s(position) >> 12, FT_TILE), tz = floor_div(mem_r32s(position + 8) >> 12, FT_TILE);
    const double rel[3] = { (double)(tx * FT_TILE + FT_TILE / 2 - camX), (double)(mem_r32s(world + 100) - camY),
                            (double)(tz * FT_TILE + FT_TILE / 2 - camZ) };
    double z = 0;
    for (u32 j = 0; j < 3; ++j) z += (double)mem_r16s(world + 76 + 2 * (6 + j)) * rel[j];
    return z / 4096.0;
}

/* Projection constants for the frame (set by far_terrain). */
static float s_h, s_ofx, s_ofy, s_squeeze;

/* Notes a projected vertex: packed screen word, sub-pixel fractions, depth.
 * x16, y16: screen position in 1/16 pixel, biased by +2048 pixels. */
static u16 s_vfrac[258];   /* the tile's vertices' sub-pixel fractions (0x100 | fx | fy << 4) */
static inline int ft_store(u32 i, s32 x16, s32 y16, float pz, u32 *word, float *vzs, u8 *ok)
{
    vzs[i] = pz;
    ok[i] = 0;
    if (pz < 121.0f) return 0;
    if (x16 < (2048 - 1024) * 16 || x16 >= (2048 + 1024) * 16 || y16 < (2048 - 1024) * 16 || y16 >= (2048 + 1024) * 16)
        return 0;
    const s32 ix = (x16 >> 4) - 2048, iy = (y16 >> 4) - 2048;
    word[i] = ((u32)ix & 0xFFFFu) | ((u32)iy << 16);
    gte_note_vertex(word[i], x16 & 15, y16 & 15);
    s_vfrac[i] = (u16)(0x100 | (x16 & 15) | (y16 & 15) << 4);
    ok[i] = 1;
    return 1;
}

#ifdef _EE
/* VU0 (macro mode): per vertex, the view position is R * v + origin (four
 * multiply-adds on whole vectors), the perspective divide runs on the VU's
 * divider (Q), and the screen position is converted straight to 12.4 fixed
 * point (VFTOI4), which is the sub-pixel format the GS takes.
 *   vf4..vf6  rotation columns  vf7  tile origin (view space)
 *   vf8       (h, 0, 0, 0)        vf9  (squeeze, 1, 1, 1)
 *   vf10      (ofx + 2048, ofy + 2048, 0, 0) */
static void project_tile(const FtVertex *vs, u32 n, float r[3][3], float ox, float oy, float oz,
                         u32 *word, float *vzs, u8 *ok)
{
    static float c[7][4] __attribute__((aligned(16)));
    c[0][0] = r[0][0]; c[0][1] = r[1][0]; c[0][2] = r[2][0]; c[0][3] = 0;
    c[1][0] = r[0][1]; c[1][1] = r[1][1]; c[1][2] = r[2][1]; c[1][3] = 0;
    c[2][0] = r[0][2]; c[2][1] = r[1][2]; c[2][2] = r[2][2]; c[2][3] = 0;
    c[3][0] = ox; c[3][1] = oy; c[3][2] = oz; c[3][3] = 0;
    c[4][0] = s_h; c[4][1] = c[4][2] = c[4][3] = 0;
    c[5][0] = s_squeeze; c[5][1] = c[5][2] = c[5][3] = 1.0f;
    c[6][0] = s_ofx + 2048.0f; c[6][1] = s_ofy + 2048.0f; c[6][2] = c[6][3] = 0;
    __asm__ volatile(
        "lqc2 $vf4, 0x00(%0)\n"
        "lqc2 $vf5, 0x10(%0)\n"
        "lqc2 $vf6, 0x20(%0)\n"
        "lqc2 $vf7, 0x30(%0)\n"
        "lqc2 $vf8, 0x40(%0)\n"
        "lqc2 $vf9, 0x50(%0)\n"
        "lqc2 $vf10, 0x60(%0)\n"
        : : "r"(c) : "memory");
    static float view[4] __attribute__((aligned(16)));
    static s32 fix[4] __attribute__((aligned(16)));
    for (u32 i = 0; i < n; ++i) {
        __asm__ volatile(
            "lqc2       $vf1, 0(%0)\n"
            "vmulax.xyz  $ACC, $vf4, $vf1\n"
            "vmadday.xyz $ACC, $vf5, $vf1\n"
            "vmaddaz.xyz $ACC, $vf6, $vf1\n"
            "vmaddw.xyz  $vf2, $vf7, $vf0\n"         /* view position (vf0.w = 1) */
            "vdiv        $Q, $vf8x, $vf2z\n"
            "vwaitq\n"
            "vmulq.xy    $vf3, $vf2, $Q\n"
            "vmul.xy     $vf3, $vf3, $vf9\n"
            "vadd.xy     $vf3, $vf3, $vf10\n"
            "vftoi4.xy   $vf3, $vf3\n"              /* 12.4 fixed point (positive: floor) */
            "sqc2        $vf2, 0(%1)\n"
            "sqc2        $vf3, 0(%2)\n"
            : : "r"(&vs[i]), "r"(view), "r"(fix) : "memory");
        ft_store(i, fix[0], fix[1], view[2], word, vzs, ok);
    }
}
#else
static void project_tile(const FtVertex *vs, u32 n, float r[3][3], float ox, float oy, float oz,
                         u32 *word, float *vzs, u8 *ok)
{
    for (u32 i = 0; i < n; ++i) {
        const float px = ox + r[0][0] * vs[i].x + r[0][1] * vs[i].y + r[0][2] * vs[i].z;
        const float py = oy + r[1][0] * vs[i].x + r[1][1] * vs[i].y + r[1][2] * vs[i].z;
        const float pz = oz + r[2][0] * vs[i].x + r[2][1] * vs[i].y + r[2][2] * vs[i].z;
        s32 x16 = 0, y16 = 0;
        if (pz >= 121.0f) {
            const float k = s_h / pz;
            const float sx = s_ofx + px * k * s_squeeze + 2048.0f, sy = s_ofy + py * k + 2048.0f;
            x16 = sx > 0 && sx < 4096.0f ? (s32)(sx * 16.0f) : -1;
            y16 = sy > 0 && sy < 4096.0f ? (s32)(sy * 16.0f) : -1;
        }
        ft_store(i, x16, y16, pz, word, vzs, ok);
    }
}
#endif

/* Texture pages seen this frame, numbered in order of appearance (the far
 * list groups by them inside each depth band). */
static u32 s_pages[15], s_page_count;
static inline u32 page_group(u32 page)
{
    for (u32 i = 0; i < s_page_count; ++i) if (s_pages[i] == page) return i;
    if (s_page_count < 15) { s_pages[s_page_count] = page; return s_page_count++; }
    return 15;
}

static inline u16 vz4(float z) { const s32 v = (s32)z >> 2; return (u16)(v < 0 ? 0 : v > 65535 ? 65535 : v); }

/* Narrows [lo, hi] to the x where k x + c <= bound. */
static inline void clip_run(float *lo, float *hi, float k, float c, float bound)
{
    if (k > 1e-6f) { const float x = (bound - c) / k; if (x < *hi) *hi = x; }
    else if (k < -1e-6f) { const float x = (bound - c) / k; if (x > *lo) *lo = x; }
    else if (c > bound) { *lo = 1.0f; *hi = 0.0f; }
}

static u32 s_last_interval;
static inline u32 ft_cycles(void)
{
#if defined(_EE)
    u32 c;
    __asm__ volatile("mfc0 %0, $9" : "=r"(c));
    return c;
#else
    return 0;
#endif
}

/* Shared with the close pass. Vertical walls can be taller than the
 * nominal sphere. Only inspect models actually referenced by this map. */
typedef struct { u32 addr, generation; s32 radius; float side; } TerrainBound;
static TerrainBound s_bounds[512];
static float s_side_max = FT_TILE_REACH;
u32 g_prewarm_models, g_pre_ticks;
s32 terrain_bound(u32 index, u32 addr)
{
    TerrainBound *b = &s_bounds[index];
    if (b->addr == addr && b->generation == g_map_generation && b->radius) return b->radius;
    const u32 stream = mem_r32(addr + 4);
    s32 n = mem_r32s(stream);
    if (n > 255) n = 255;
    float radial = 0, side = 0;
    for (s32 i = 0; i < n; ++i) {
        const u32 p = stream + 4 + 20u * (i / 3), xy = mem_r32(p + 4 * (i % 3));
        const float x = (s16)xy, y = (s16)(xy >> 16), z = mem_r16s(p + 12 + 2 * (i % 3));
        const float xz = x*x + z*z, dy = y + FT_TILE_MIDDLE;
        if (xz + y*y > radial) radial = xz + y*y;
        if (xz + dy*dy > side) side = xz + dy*dy;
    }
    *b = (TerrainBound){addr, g_map_generation, (s32)sqrtf(radial)+4, sqrtf(side)+4.0f};
    return b->radius;
}

static void prepare_bounds(const u16 *grid, u32 models)
{
    static u32 generation, revision, table;
    if (!grid || (generation == g_map_generation && revision == g_grid_revision && table == models)) return;
    generation = g_map_generation; revision = g_grid_revision; table = models;
    s_side_max = FT_TILE_REACH;
    extern const u8 *far_grid_models(void);
    const u8 *used = far_grid_models();
    for (u32 i = 1; i < 512; ++i) if (used[i]) {
        const u32 addr = tile_model(models, i);
        if (!addr) continue;
        terrain_bound(i, addr);
        if (s_bounds[i].side > s_side_max) s_side_max = s_bounds[i].side;
        ++g_prewarm_models;
    }
}

/* Which palette shows each part of each terrain page, for the pages' smaller
 * levels (runtime/src/gs/gs_mip_cells.c): every quad of the models the map
 * uses. Weak: host tests and the reference build have no such renderer. */
void gsb_mip_map_begin(void) __attribute__((weak));
void gsb_mip_map_quad(u32 uv0, u32 uv1, u32 uv2) __attribute__((weak));
void gsb_mip_map_end(void) __attribute__((weak));
void gsb_terrain_pages(void) __attribute__((weak));
static void prepare_levels(const u16 *grid, u32 models)
{
    static u32 generation, revision, table;
    if (!gsb_mip_map_begin || !grid || (generation == g_map_generation && revision == g_grid_revision && table == models)) return;
    generation = g_map_generation; revision = g_grid_revision; table = models;
    extern const u8 *far_grid_models(void);
    const u8 *used = far_grid_models();
    gsb_mip_map_begin();
    for (u32 i = 1; i < 512; ++i) {
        const u32 addr = used[i] ? tile_model(models, i) : 0;
        if (!addr) continue;
        for (u32 k = 0; k < 2; ++k) {
            const u32 list = mem_r32(addr + 12 + 4 * k), count = mem_r32(list), stride = k ? 48 : 36;
            if (count > 4096) continue;
            for (u32 q = 0, p = list + 4; q < count; ++q, p += stride) gsb_mip_map_quad(mem_r32(p + 20), mem_r32(p + 24), mem_r32(p + 28));
        }
    }
    gsb_mip_map_end();
    if (gsb_terrain_pages) gsb_terrain_pages();
}
/* at a mission's start (mission_init.c), whatever the view distance */
void terrain_prepare_levels(void)
{
    const u32 models = mem_r32(mem_r32(G_WORLD) + 588);
    prepare_levels(far_grid_index(), models);
    if (models) plan_tables(models);
}

void terrain_prepare_grid(void)
{
    extern const u16 *far_grid_index(void);
    const u32 t = ft_cycles();
    const u16 *grid = far_grid_index();
    if (g_setting[SET_NATIVE_BATCH] & 2) prepare_bounds(grid, mem_r32(mem_r32(G_WORLD)+588));
    g_pre_ticks += ft_cycles() - t;
}

void far_terrain(u32 position, u32 rings, s32 near_cut)
{
    const u32 t_start = ft_cycles();
    if (rings > 3) rings = 3;
    const u32 world = mem_r32(G_WORLD), map = world + 580;
    const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
    const u32 buf = mem_r32(mem_r32(G_SCENE) + 4) & 1u;
    const u32 ot_entry = (mem_r32(world + 16) + 4 + 4 * 4093) & 0x00FFFFFFu;
    if (!rings || !grid || !models) { display_far_list(ot_entry, &s_owner[buf], 0); display_far_mesh(ot_entry, NULL, 0, NULL, 0); return; }
    models_sync(grid, models, mem_r32(world + 600));
    const u32 t_models = ft_cycles();
    /* the grid as far_mesh.c keeps it (native, read once per map), and each
     * model's address read once a frame, not once a tile */
    extern const u16 *far_grid_index(void);
    const u16 *gidx = far_grid_index();
    const u32 t_grid = ft_cycles();
    const int bounded = (g_setting[SET_NATIVE_BATCH] & 2) != 0;
    if (bounded) prepare_bounds(gidx, models);
    const u32 t_bounds = ft_cycles();
    (void)t_models; (void)t_grid; (void)t_bounds;
    const float row_bound = bounded ? s_side_max : FT_TILE_REACH;
    static u32 s_maddr[512], s_mframe[512], s_frame;
    ++s_frame;

    float r[3][3];
    for (u32 i = 0; i < 3; ++i)
        for (u32 j = 0; j < 3; ++j) r[i][j] = (float)mem_r16s(world + 76 + 2 * (3 * i + j)) / 4096.0f;
    const s32 camX = mem_r32s(position) >> 12, camY = mem_r32s(position + 4) >> 12, camZ = mem_r32s(position + 8) >> 12;
    const s32 lift = mem_r32s(world + 100);
    const u32 view = mem_r32(world + 40);
    float h = (float)(s32)read_geom_screen();
    if (h < 1.0f) h = 1.0f;
    const float ofx = (float)(s32)gte_cfc2(24) / 65536.0f, ofy = (float)(s32)gte_cfc2(25) / 65536.0f;
    const float squeeze = (float)g_gte_x_squeeze / 65536.0f;
    s_h = h; s_ofx = ofx; s_ofy = ofy; s_squeeze = squeeze;
    float half_w = (float)(mem_r16s(view + 32) >> 1), half_h = (float)(mem_r16s(view + 34) >> 1);
    half_w /= squeeze;
    const float tan_x = TERRAIN_GUARD_SCALE * half_w / h, tan_y = TERRAIN_GUARD_SCALE * half_h / h;
    const float sec_x = sqrtf(1.0f + tan_x * tan_x), sec_y = sqrtf(1.0f + tan_y * tan_y);
    const float dqa = (float)(s16)gte_cfc2(27), dqb = (float)(s32)gte_cfc2(28);
    const s32 far_colour[3] = { (s32)gte_cfc2(21), (s32)gte_cfc2(22), (s32)gte_cfc2(23) };

    /* The land past the game's cut is the far mesh (far_mesh.c): a coarse
     * height field fading into the haze, out to 4x, 8x or 16x the cut, the
     * way Ace Combat 5 and Zero draw theirs. It starts under the game's own
     * tiles where the terrain fade (frame_draw.c) blends them into it. The
     * detailed far tiles below (more of the game's tiles, ring by ring) come
     * first with FAR DETAIL (on VU1, mipmapped), the mesh past their fade. */
    static const float k_mesh[4] = { 1.0f, 4.0f, 8.0f, 16.0f };
    const int vu = display_far_vu_ok();
    if (vu && s_ee) { free(s_ee); s_ee = NULL; }
    if (!vu && g_far_tiles && !s_ee) s_ee = malloc(sizeof *s_ee);
    if ((!g_far_tiles && !(g_setting[SET_FAR_DETAIL] && vu)) || (!vu && !s_ee)) {
        display_far_list(ot_entry, &s_owner[buf], 0);
        far_mesh(ot_entry, buf, r, camX, camY, camZ, lift, h, ofx, ofy, squeeze, dqa, dqb, (float)(1 << gte_fog_shift),
                 far_colour, (float)near_cut - 8192.0f, (float)FT_CUT * k_mesh[rings], tan_x, tan_y);
        return;
    }
    /* With the terrain fade the game's last tiles blend out over these: the
     * far tiles start under that fade (the renderer's FADE_REACH and
     * FADE_LENGTH, gs_fade.c), so no tile edge shows at the cut. */
    const float nearest = (float)near_cut - 64.0f - (g_terrain_fade ? 1500.0f + 6000.0f : 0.0f);
    /* time budget: the reach shrinks while the last frames ran over it and
     * grows back while there is room (the fade always sits at the edge) */
    static float s_scale = 1.0f;
    static u32 scale_generation;
    static u32 last_rings, last_mode;
    const u32 mode = mem_r32(world + 4);
    const int reset_scale = scale_generation != g_map_generation || last_rings != rings || last_mode != mode;
    last_rings = rings; last_mode = mode;
    if (reset_scale) { s_scale = 1.0f; scale_generation = g_map_generation; }
    /* the detailed tiles reach 1.75x, 2x or 2.5x the cut; the low-detail
     * mesh (far_mesh.c) takes the land on from their fade to 4x, 8x or 16x,
     * where the haze (moved out to match, frame_draw.c) ends */
    static const float k_detail[4] = { 1.0f, 1.75f, 2.0f, 2.5f };
    const float full = (float)FT_CUT * k_detail[rings] - 128.0f;
    /* Freeze reach for both pictures, even when the first changes s_scale. */
    static u32 scale_tick, scale_world, scale_grid;
    static float tick_scale;
    const u32 tick = mem_r32(world + 12);
    const int new_tick = reset_scale || scale_world != world || scale_tick != tick ||
                         scale_grid != g_grid_revision;
    if (new_tick) {
        scale_tick = tick; scale_world = world; scale_grid = g_grid_revision;
        tick_scale = s_scale;
    }
    float farthest = nearest + (full - nearest) * tick_scale;
    /* the last quarter fades out, at least 6000 units of it (the game's
     * own terrain fade length): a short reach no longer cuts off in steps */
    float fade_from = farthest - (farthest - nearest) * 0.25f;
    if (farthest - fade_from < 6000.0f) fade_from = farthest - 6000.0f;
    if (fade_from < nearest) fade_from = nearest;
    /* Tiles are picked by their centre's depth; one whose centre is past
     * the edge still reaches into the fade with its near corners, so tiles
     * are taken out to a tile's reach past it (their vertices past the
     * edge fade to nothing): the land ends in a gradient, not in squares. */
    /* The near fade is per vertex too. Include tiles straddling its start. */
    const float pick_from = nearest - (g_terrain_fade ? FT_TILE_REACH : 0.0f);
    const float pick_to = farthest + FT_TILE_REACH;
    const float reach = pick_to + FT_TILE_REACH;
    const float fog_k = (float)(1 << gte_fog_shift);
    const float bucket_k = FT_BUCKETS / (reach - pick_from + 4096.0f);

    u32 st_proj = 0;
    float first_gap = farthest;
    u32 count = 0, st_tiles = 0, st_verts = 0, st_quads = 0, st_bad = 0, st_back = 0;
    /* VU1: the tiles as they are, far to near by their centre's depth */
    FtPick pick = { 0, 0, FT_VBANDS };
    const float band_width = (farthest - pick_from + 1.0f) / FT_VBANDS;
    const float band_scale = 1.0f / band_width;
    if (vu) for (u32 i = 0; i < FT_VBANDS; ++i) { s_vband[i] = 0xFFFF; s_sizes[i] = 0; }
    if (!vu) for (u32 i = 0; i < FT_BUCKETS; ++i) s_bucket_head[i] = 0xFFFF;
    s_page_count = 0;

    const s32 cx = floor_div(camX, FT_TILE) + 128, cz = floor_div(camZ, FT_TILE) + 128;
    const s32 span = (s32)reach / FT_TILE + 2;
    const float ry = (float)(lift - camY), my = ry - FT_TILE_MIDDLE;
    /* X, Y, Z of the tile middle and depth of the origin. Keep
     * per-tile edge tests and the projection on the original scalar path. */
    const FtVertex bias = {r[0][1]*my, r[1][1]*my, r[2][1]*my, r[2][1]*ry};
    const FtVertex slope = {r[0][2], r[1][2], r[2][2], r[2][2]};
    /* Row by row: each test below is linear in the tile's X offset, so the
     * tiles that can pass them form one run per row; only that run is
     * visited (the square around the camera is mostly behind or beside it). */
    for (s32 tz = cz - span; tz <= cz + span && count < FT_MAX_POLYS; ++tz) {
        {
            const float rz = (float)((tz - 128) * FT_TILE + FT_TILE / 2 - camZ);
            const float half = reach * reach - rz * rz;
            if (half <= 0.0f) continue;
            float lo = -sqrtf(half), hi = -lo;
            /* depth: nearest - margin <= r20 rx + (r21 ry + r22 rz) < farthest */
            FtVertex row;
#ifdef _EE
            if (g_far_row_vu0) {
                union { float f; u32 u; } z = {rz};
                __asm__ volatile(
                    "lqc2 $vf1, 0(%1)\n"
                    "lqc2 $vf2, 0(%2)\n"
                    "qmtc2 %3, $vf3\n"
                    "vmulx.xyzw $vf4, $vf2, $vf3x\n"
                    "vadd.xyzw $vf4, $vf4, $vf1\n"
                    "sqc2 $vf4, 0(%0)\n"
                    : : "r"(&row), "r"(&bias), "r"(&slope), "r"(z.u) : "memory");
            } else
#endif
            row = (FtVertex){bias.x + slope.x*rz, bias.y + slope.y*rz,
                             bias.z + slope.z*rz, bias.w + slope.w*rz};
            const float d0 = row.w;
            clip_run(&lo, &hi, r[2][0], d0, pick_to);
            clip_run(&lo, &hi, -r[2][0], -d0, -pick_from);
            /* sides: |vx| <= vz tan_x + reach sec_x, vx and vz at the tile middle */
            const float x0 = row.x, z0 = row.z;
            const float m = row_bound * sec_x;
            clip_run(&lo, &hi, r[0][0] - tan_x * r[2][0], x0 - tan_x * z0, m);
            clip_run(&lo, &hi, -r[0][0] - tan_x * r[2][0], -x0 - tan_x * z0, m);
            /* Reject whole offscreen spans in steep banks too. Retain the
             * padded endpoint tiles and exact per-tile tests below. */
            if (lo > hi) continue;
            const float y0 = row.y;
            const float margin = row_bound * sec_y + 4.0f;
            clip_run(&lo, &hi, r[1][0] - tan_y * r[2][0], y0 - tan_y * z0, margin);
            clip_run(&lo, &hi, -r[1][0] - tan_y * r[2][0], -y0 - tan_y * z0, margin);
            if (lo > hi) continue;
            const s32 tx0 = AC3_MAX(cx - span, floor_div((s32)lo + camX - FT_TILE / 2, FT_TILE) + 128 - 1);
            const s32 tx1 = AC3_MIN(cx + span, floor_div((s32)hi + camX - FT_TILE / 2, FT_TILE) + 128 + 1);
            for (s32 tx = tx0; tx <= tx1; ++tx) {
                const float rx = (float)((tx - 128) * FT_TILE + FT_TILE / 2 - camX);
                if (rx * rx + rz * rz > reach * reach) continue;
                const float depth = r[2][0] * rx + r[2][1] * ry + r[2][2] * rz;
                if (depth < pick_from || depth >= pick_to) continue;
                const float vx = r[0][0] * rx + r[0][1] * my + r[0][2] * rz;
                const float vy = r[1][0] * rx + r[1][1] * my + r[1][2] * rz;
                const float vz = r[2][0] * rx + r[2][1] * my + r[2][2] * rz;
                const u32 index = gidx ? gidx[256 * (u32)border(tz) + (u32)border(tx)] : (u32)mem_r16s(grid + (u32)(512 * border(tz) + 2 * border(tx))) & 511u;
                if (!index) continue;
                const float extent = bounded && s_bounds[index].side > FT_TILE_REACH ? s_bounds[index].side : FT_TILE_REACH;
                if (fabsf(vx) > vz * tan_x + extent * sec_x || fabsf(vy) > vz * tan_y + extent * sec_y) continue;
                if (s_mframe[index] != s_frame) { s_mframe[index] = s_frame; s_maddr[index] = mem_r32(models + 4 * index); }
                const FtModel *m = model_of(index, s_maddr[index]);
                if (!m) {
                    if (depth < first_gap) first_gap = depth;
                    continue;
                }
                ++st_tiles;
                const float ox = r[0][0] * rx + r[0][1] * ry + r[0][2] * rz;
                const float oy = r[1][0] * rx + r[1][1] * ry + r[1][2] * rz;
                const float oz = depth;
                if (vu) {
                    if (m->nv > 256 || !m->nq) {
                        if (depth < first_gap) first_gap = depth;
                        continue;
                    }
                    const u32 band = AC3_MIN((u32)((depth - pick_from) * band_scale), FT_VBANDS - 1u);
                    const int slot = pick_slot(&pick, band);
                    if (slot < 0) continue;
                    s_cell[slot].x = (s16)tx;
                    s_cell[slot].z = (s16)tz;
                    s_cell[slot].index = (u16)index;
                    FarVuTile *vt = &s_vtile[slot];
                    vt->o[0] = ox; vt->o[1] = oy; vt->o[2] = oz;
                    vt->local_mats = m->mat_over;
                    vt->table = m->table; vt->clip = 0;
                    vt->material_mask = m->mat_over ? 0 : m->material_mask;
                    vt->fade = 0;   /* finalised once coverage is known */
                    vt->packed = g_far_packed && m->packed;
                    vt->verts = vt->packed ? (const void *)&s_packed[m->packed] : (const void *)&s_vpool[m->v0];
                    vt->nv = m->nv;
                    vt->quads = (const uint32_t *)s_vq[m->q0]; vt->nq = m->nq;
                    st_verts += m->nv; st_quads += m->nq;
                    continue;
                }

                /* Only the EE projection needs a timer per tile. */
                const u32 t_tile = ft_cycles();
                static u32 word[258];
                static float vzs[258];
                static u8 ok[258];
                const FtVertex *vs = &s_vpool[m->v0];
                project_tile(vs, m->nv, r, ox, oy, oz, word, vzs, ok);
                st_verts += m->nv;
                st_proj += ft_cycles() - t_tile;


                for (u32 i = 0; i < m->nq && count < FT_MAX_POLYS; ++i) {
                    const u32 *qd = s_vq[m->q0 + i];
                    ++st_quads;
                    const u32 k0 = qd[0] & 255, k1 = (qd[0] >> 8) & 255;
                    const u32 k2 = (qd[0] >> 16) & 255, k3 = qd[0] >> 24;
                    if (!(ok[k0] & ok[k1] & ok[k2] & ok[k3])) { ++st_bad; continue; }
                    /* back faces (either triangle of the quad facing us keeps it) */
                    const s32 x0 = (s16)word[k0], y0 = (s16)(word[k0] >> 16);
                    const s32 x1 = (s16)word[k1], y1 = (s16)(word[k1] >> 16);
                    const s32 x2 = (s16)word[k2], y2 = (s16)(word[k2] >> 16);
                    const s32 x3 = (s16)word[k3], y3 = (s16)(word[k3] >> 16);
                    const s32 t0 = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
                    const s32 t1 = (x1 - x3) * (y2 - y3) - (y1 - y3) * (x2 - x3);
                    if (!(t0 > 0 || t1 < 0)) { ++st_back; continue; }
                    float zmax = vzs[k0];
                    if (vzs[k1] > zmax) zmax = vzs[k1];
                    if (vzs[k2] > zmax) zmax = vzs[k2];
                    if (vzs[k3] > zmax) zmax = vzs[k3];
                    /* fade: per vertex, opaque until fade_from and gone at
                     * farthest (the GS interpolates it across the polygon) */
                    float zmin = vzs[k0];
                    if (vzs[k1] < zmin) zmin = vzs[k1];
                    if (vzs[k2] < zmin) zmin = vzs[k2];
                    if (vzs[k3] < zmin) zmin = vzs[k3];
                    if (zmin >= farthest) continue;
                    const u32 fade = 0;
                    /* depth cue from the quad's last-group vertex, as upstream */
                    const u32 last = qd[8] >> 8;
                    float q = h * 65536.0f / (vzs[last] > 1.0f ? vzs[last] : 1.0f);
                    if (q > 131071.0f) q = 131071.0f;
                    q *= fog_k;                                   /* (view-distance haze) */
                    const float ir = (dqb + dqa * q) * (1.0f / 4096.0f);
                    const s32 ir0 = ir < 0.0f ? 0 : ir > 4096.0f ? 4096 : (s32)ir;
                    const u32 code = qd[4] & 0xFF000000u;
                    FarPoly *f = &s_ee->polys[count];
                    if (i >= m->flat_count) {
                        f->w[0] = cue(qd[4], ir0, far_colour);
                        f->w[1] = word[k0]; f->w[2] = qd[1];
                        f->w[3] = (cue(qd[5], ir0, far_colour) & 0xFFFFFFu) | code;
                        f->w[4] = word[k1]; f->w[5] = qd[2];
                        f->w[6] = (cue(qd[6], ir0, far_colour) & 0xFFFFFFu) | code;
                        f->w[7] = word[k2]; f->w[8] = qd[3];
                        f->w[9] = (cue(qd[7], ir0, far_colour) & 0xFFFFFFu) | code;
                        f->w[10] = word[k3]; f->w[11] = qd[3] >> 16;
                        f->n = 12;
                    } else {
                        f->w[0] = cue(qd[4], ir0, far_colour);
                        f->w[1] = word[k0]; f->w[2] = qd[1];
                        f->w[3] = word[k1]; f->w[4] = qd[2];
                        f->w[5] = word[k2]; f->w[6] = qd[3];
                        f->w[7] = word[k3]; f->w[8] = qd[3] >> 16;
                        f->n = 9;
                    }
                    f->fade = (u8)fade;
                    f->frac[0] = s_vfrac[k0]; f->frac[1] = s_vfrac[k1]; f->frac[2] = s_vfrac[k2]; f->frac[3] = s_vfrac[k3];
                    f->vz[0] = vz4(vzs[k0]); f->vz[1] = vz4(vzs[k1]); f->vz[2] = vz4(vzs[k2]); f->vz[3] = vz4(vzs[k3]);
                    /* 64 depth bands, and within a band 16 groups by texture
                     * page and palette: far tiles barely overlap, and the GS
                     * then changes texture far less often */
                    u32 band = (u32)(s32)((zmax - pick_from) * bucket_k) >> 4;
                    if (band > 63) band = 63;
                    const u32 b = band * 16 + page_group(qd[2] >> 16);
                    f->depth = (u16)b;
                    s_ee->next[count] = s_bucket_head[b];
                    s_bucket_head[b] = (u16)count;
                    ++count;
                }
            }
        }
    }

    const u32 t_out = ft_cycles();
    u32 n_out = 0;
    if (vu) {   /* VU1 draws them (gs_vu1_far.c): the frame's constants, the tiles far to near */
        if (pick.first_missing < FT_VBANDS) {
            /* The nearest corner of any missing tile must already be
             * inside the coarse cover. Leave a nonzero blend interval. */
            farthest = AC3_MAX(nearest + 1.0f, pick_from + band_width * pick.first_missing - FT_TILE_REACH);
            fade_from = AC3_MAX(nearest, farthest - 6000.0f);
        }
        FarVuFrame *fr = &s_vframe[buf];
        fr->arena_bit = 1u << buf;
        for (u32 i = 0; i < 3; ++i) for (u32 j = 0; j < 3; ++j) fr->r[i][j] = r[i][j];
        fr->h = h; fr->squeeze = squeeze; fr->ofx = ofx; fr->ofy = ofy;
        fr->A = h * 65536.0f; fr->qmax = 131071.0f; fr->K1 = dqa * fog_k / 4096.0f; fr->K0 = dqb / 4096.0f;
        for (u32 c = 0; c < 3; ++c) fr->fc[c] = far_colour[c];
        fr->fog = 0;
        if (g_setting[SET_FAR_DETAIL]) {
            /* One fog with the mesh and the tiles in front: the game's fog
             * palettes lerp the texels towards the sky's ground band colour
             * by depth band; these tiles get the palette of the farthest band
             * (at the cut), so GS fog carries on from there to the mesh's
             * haze (far_mesh.c: linear over the bands' range, out to its
             * horizon) in the same colour. The PS1 colour cue (towards the
             * GTE grey, on vertex colours: never the haze on texels) is off.
             * Each shared corner must have the same F, independent of the
             * quad's cue index or the current adaptive detail radius. */
            s32 bn, bf;
            fog_band_range(&bn, &bf);
            const float outer = (float)FT_CUT * k_mesh[rings];
            if ((float)bf > outer) bf = (s32)outer;
            if (bf <= bn) bf = bn + 1;
            const float b0 = (float)bn, binv = 1.0f / (float)(bf - bn);
            #define FT_MIX(d) ((d) <= b0 ? 0.0f : ((d) - b0) * binv >= 1.0f ? 1.0f : ((d) - b0) * binv)
            const float mc = FT_MIX((float)near_cut), keep = mc < 0.999f ? 1.0f / (1.0f - mc) : 0.0f;
            #undef FT_MIX
            fr->A = fr->qmax = 0.0f;
            fr->K1 = -4080.0f * binv * keep;
            fr->K0 = 4080.0f - fr->K1 * AC3_MAX(b0, (float)near_cut);
            const u32 haze = mem_r32(mem_r32(mem_r32(G_WORLD) + 580) + 8);   /* (horizon_colours: as far_mesh.c) */
            fr->fogcol = haze & 0xFFFFFFu;
            fr->fog = 1;
        }
        fr->fade_from = fade_from; fr->farthest = farthest;
        for (u32 i = 0; i < s_nmat; ++i) { fr->mat_key[i] = s_mat_key[i]; fr->mat_op[i] = s_mat_op[i]; }
        fr->nmat = s_nmat;
        fr->tables = s_table;
        /* Reserve bands backwards, fill each forwards. Variation still
         * favours the nearest cells and ties retain their original order. */
        const int varied = g_far_variety && tv_level();
        if (varied) { ++s_detail_frame; tail_begin(buf); }
        u32 end = NQ_MAX;
        for (u32 b = 0; b < pick.first_missing; ++b) n_out += s_sizes[b];
        static u16 key[FT_VTILES], place[FT_VTILES];
        for (u32 pass = 0; pass < 2; ++pass) {
            u32 cursor = n_out;
            for (u32 b = 0; b < pick.first_missing; ++b) {
                cursor -= s_sizes[b];
                u32 at = cursor;
                for (u32 i = s_vband[b]; i != 0xFFFF; i = s_vnext[i], ++at) {
                    const FarVuTile *from = &s_vtile[i];
                    if (!pass) {
                        s_vtile[i].fade = from->o[2] + FT_TILE_REACH > fade_from ? far_vu_fade(from->o[2], farthest) : 0;
                        key[at] = (u16)far_vu_order(from);
                        continue;
                    }
                    FarVuTile *dst = &s_vsorted[buf][place[at]];
                    *dst = *from;
                    if (varied) vary_detail(dst, i, buf, &end);
                }
            }
            if (!pass) order_by_table(key, place, n_out);
        }
        if (varied) {
            /* Submit adjacent cache lines in order before testing the range limit. */
            for (u32 w = 0; w < 16; ++w) {
                u32 bits = s_detail_dirty[w];
                s_detail_dirty[w] = 0;
                while (bits) {
                    const unsigned first = ac3_low_bit(bits);
                    const u32 rest = ~(bits >> first);
                    const unsigned run = rest ? (unsigned)ac3_low_bit(rest) : 32u;
                    DetailCell *e = &s_detail_cells[buf][32 * w + first];
                    display_far_range(e, run * sizeof *e);
                    bits = first + run == 32 ? 0 : bits & (~0u << (first + run));
                }
            }
            if (buf == s_nbuf) s_nq_end = end & ~3u;
            const u32 detail = NQ_MAX - end, total = detail + (buf == s_nbuf ? s_nq : 0);
            if (detail > g_detail_quad_peak) g_detail_quad_peak = detail;
            if (total > g_quad_peak) g_quad_peak = total;
            if (s_tail_dirty < NQ_MAX)
                display_far_range(&s_nquad[buf][s_tail_dirty], (NQ_MAX-s_tail_dirty) * sizeof s_nquad[0][0]);
            s_near_written[buf] = 0;
        }
        display_far_list(ot_entry, &s_owner[buf], 0);   /* (the mesh's) */
        const u32 base = (mem_r32(world + 16) + 4) & 0xFFFFFFu;
        const u32 slot = fr->fog && !(mem_r32(world) & 0x200u)
            ? detail_entry(mem_r32(world + 648), near_cut) : 4093;
        const u32 tile_entry = (base + 4 * slot) & 0xFFFFFFu;
        if (tile_entry != ot_entry) display_far_list(tile_entry, &s_owner[buf], 0);
        display_far_vu(base, tile_entry, fr, s_vsorted[buf], n_out);
        count = n_out;
    } else {
    /* to the GPU front end: native polygons on the world's farthest entry,
     * which draws a list in the reverse order of insertion: nearest first in,
     * so the farthest is drawn first */
    const u32 world_ot = (mem_r32(world + 16) + 4) & 0x00FFFFFFu;
    display_far_band((s32)fade_from >> 2, (s32)farthest >> 2);
    for (s32 b = 0; b < FT_BUCKETS; ++b)
        for (u32 i = s_bucket_head[b]; i != 0xFFFF; i = s_ee->next[i]) {
            const FarPoly *f = &s_ee->polys[i];
            display_native_poly(world_ot, 4093, f->w, f->n, f->frac, 0x7FFFFFFF, f->fade, f->vz, 2);
            ++n_out;
        }
    display_far_list(ot_entry, &s_owner[buf], 0);
    }
    /* Missing decoded models and a full legacy EE polygon list also
     * need coarse ground behind the uncovered area. */
    if (!vu && count == FT_MAX_POLYS) first_gap = nearest;
    /* A circular tile search ends sooner in view depth at the screen
     * corners. Keep the coarse mesh underneath that boundary at any roll. */
    const float safe_depth = (reach - FT_TILE_REACH) /
        sqrtf(1.0f + tan_x * tan_x + tan_y * tan_y);
    const float cover = AC3_MIN(safe_depth, AC3_MIN(fade_from, first_gap - FT_TILE_REACH));
    const u32 t_mesh = ft_cycles();   /* (the mesh is not the tiles' budget) */
    far_mesh(ot_entry, buf, r, camX, camY, camZ, lift, h, ofx, ofy, squeeze, dqa, dqb, fog_k, far_colour,
             cover - 2048.0f, (float)FT_CUT * k_mesh[rings], tan_x, tan_y);
/* Test-script builds keep the full reach: the reach follows the EE time a
 * frame took, so a faster build would draw a different picture and A/B
 * comparisons could not tell a real change from a speed change (and the
 * checks there slow the EE down). AC3_ADAPTIVE_REACH turns it back on. */
#if defined(_EE) && (!defined(AC3_TEST_SCRIPT) || defined(AC3_ADAPTIVE_REACH))
    if (new_tick) {
        /* Flight always targets two fields. Never learn sustained overload
         * as the new cadence. Only apply pressure if tiles cost >= 1 ms. */
        static u32 s_last;
        const u32 spent = t_mesh - t_start, interval = reset_scale ? 0 : t_start - s_last;
        s_last = t_start;
        const u32 fields = interval / FT_FIELD + (interval % FT_FIELD >= FT_FIELD / 2);
        const int missed = fields > 2 && fields < 8 && spent >= FT_BUDGET / 4;
        s_last_interval = interval;
        /* Ignore isolated stalls. Recover only after sustained headroom. */
        static u32 pressure, smooth;
        if (reset_scale || fields >= 8) pressure = smooth = 0;
        if (missed || spent > FT_BUDGET) {
            smooth = 0;
            if (++pressure >= 3 || spent > 2 * FT_BUDGET) {
                s_scale = AC3_MAX(0.25f, s_scale * 0.9f);
                pressure = 0;
            }
        } else {
            pressure = 0;
            if (spent >= FT_BUDGET * 3 / 4) smooth = 0;
            else if (smooth < 30) ++smooth;
            else s_scale = AC3_MIN(1.0f, s_scale * 1.005f);
        }
    }
#endif
#ifdef AC3_TEST_SCRIPT
    {
        extern void rt_log(const char *fmt, ...);
        const u32 t_end = ft_cycles();
        if (t_end - t_start > 8000 * 295)   /* (a slow frame: where it went) */
            rt_log("far slow frame: %u us: models %u grid %u bounds %u tiles %u output %u mesh %u\n", (t_end - t_start) / 295,
                   (t_models - t_start) / 295, (t_grid - t_models) / 295, (t_bounds - t_grid) / 295,
                   (t_out - t_bounds) / 295, (t_mesh - t_out) / 295, (t_end - t_mesh) / 295);
    }
    {
        extern void rt_log(const char *fmt, ...);
        static u32 calls;
        if (!(calls++ % 120))
            rt_log("far: tiles %u verts %u quads %u bad %u back %u; proj %u us, out %u us\n", st_tiles, st_verts, st_quads,
                   st_bad, st_back, st_proj / 295, (ft_cycles() - t_out) / 295),
            rt_log("far: interval %u us; %u us, %u polys, %u words, near %d far %d (x%d%%), fc %d %d %d, dq %d %d, h %d ofs %d %d\n",
                   s_last_interval / 295, (ft_cycles() - t_start) / 295, count, n_out,
                   (s32)nearest, (s32)farthest, (s32)(s_scale * 100), far_colour[0], far_colour[1], far_colour[2], (s32)dqa, (s32)dqb,
                   (s32)h, (s32)ofx, (s32)ofy);
    }
#endif
}

/* Builds the PC renderer's shoreline mesh upstream: nothing to do here. */
void water_shore(void) {}
