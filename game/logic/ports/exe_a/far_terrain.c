/*
 * ports/exe_a/far_terrain.c - draw distance beyond the original terrain cut.
 *
 * The game draws the terrain tiles of its outline (terrain_outline_build)
 * whose view depth is under 28673 and nothing past it, so the ground ends in a
 * ragged line of whole tiles that pop in as the plane moves. With the
 * VIEW DISTANCE EXTENDED this draws the land behind that cut, out to FT_REACH
 * times the original distance, from the same map grid and tile models the
 * game uses:
 *
 *   - tiles are chosen by view depth of their centre (the game's own test)
 *     inside a frustum widened by the tile's reach, nearest-first so the
 *     budget always keeps the nearby ring;
 *   - vertices are projected in floating point (geom_project's depth is 16 bits and
 *     its divide only reaches 2x the projection plane distance), with the
 *     widescreen squeeze and sub-pixel fractions;
 *   - colours get the game's haze towards geom.far, as its own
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
#include "ac3/emotion_pool.h"
#include "logic/split.h"
#include <stdlib.h>
#include <string.h>
#include "terrain_rows.h"
#include "logic/terrain_variety.h"
extern int g_tv_tile;   /* (terrain_tiles.c) */

#include <math.h>

void display_far_mesh(u32 ot_entry, const FarMeshVert *v, u32 nv, const u16 *strips, u32 nstrips);
void display_near_vu(u32 ot_entry, const FarVuFrame *frame, const FarVuTile *tiles, const u16 *slots, u32 n);
extern int g_terrain_fade;
void far_mesh(u32 ot_entry, const FarMeshView *v);
int far_mesh_again(u32 ot_entry, const FarMeshView *v);

/* Test builds rework a share of the kept quads. Not in timing builds. */
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)
#define FT_CHECK
#endif
#define FT_TILE        2048
#define FT_TILE_REACH  2200.0f   /* centre to farthest corner, with height */
#define FT_TILE_MIDDLE 1500      /* typical height of the tile's middle */
#define FT_CUT         28673     /* the game's terrain depth cut */
#define FT_REACH 4.0f           /* times that: where the far mesh ends, and the haze (VIEW_REACH, port.h) */
#define FT_DETAIL 1.75f         /* times that: how far the game's own tiles go on (FAR DETAIL) */
#define FT_BUDGET      (295000u * 4)       /* EE cycles: 4 ms */
#define FT_FIELD       4915200u            /* EE cycles in a 60 Hz field */

int g_view_distance;          /* VIEW DISTANCE: 0 the original's, 1 extended */
/* Tile models decoded once per map into native arrays (the guest layout
 * costs more to unpack than to project). */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) FtVertex;   /* (a VU0 vector) */
typedef struct { u8 idx[4]; u32 uv0, uv1, uv23, rgbc, col[3]; } FtQuad;
typedef struct { u32 addr, v0, q0; u16 nv, nq, flat_count : 15, mat_over : 1, packed, material_mask; u8 table, radius256; s8 top, foot; float reach; /* its quads' centres, from its origin */ } FtModel;
#define FT_VPOOL 24576
#define FT_QPOOL 16384
_Static_assert(FT_QPOOL <= UINT16_MAX, "FarVuTile quad count");
static FtModel s_model[MAP_TILES];
static FtVertex s_vpool[FT_VPOOL];
/* A bounded secondary pool. Keep floats for the EE and odd-length runs.
 * Index zero means fallback. Both pools retire under models_sync. */
static FarVertexRef s_packed[4096] __attribute__((aligned(64)));
static u32 s_pused = 1;
static void pack_model(FtModel *m)
{
    const u32 n = m->nv;
    m->packed = 0;
    if ((n & 1) || !n || s_pused + 1 + n/2 > 4096) return;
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
 * its own numbers and its place in the order. */
#define FT_TABLES FAR_VU_TABLES
u32 g_tables, g_table_materials, g_table_models, g_table_alone;   /* (of the map; the last: models without one) */
static FarVuTable s_table[FT_TABLES];
static u8 s_table_n[FT_TABLES], s_table_of[MAP_TILES];
static u16 s_table_uses[MAP_TILES];      /* a model's materials, bits of its table */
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
    memset(s_table_uses, 0, sizeof s_table_uses);
    memset(s_table_n, 0, sizeof s_table_n);
    g_tables = g_table_materials = g_table_models = g_table_alone = 0;
    typedef struct { u32 key[FAR_VU_MATS]; u8 op[FAR_VU_MATS], n; } Set;   /* a model's materials */
    const u32 tiles = g_tile_mask + 1u;
    Set *sets = calloc(tiles, sizeof *sets);
    if (!sets) return;
    far_grid_index();                          /* (reads the map if nothing has) */
    const u8 *used = far_grid_models();
    static struct { u32 key[FAR_VU_MATS + 1]; u8 op[FAR_VU_MATS + 1]; } all;   /* (the map's first ones) */
    u32 nall = 0;
    for (u32 i = 1; used && i < tiles; ++i) {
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
            for (u32 i = 1; i < tiles; ++i) {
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
    for (u32 t = 1; t < g_tables; ++t)
        ep_stats.material_moves+=far_align_table(&s_table[t-1],s_table_n[t-1],&s_table[t],s_table_n[t]);
    for (u32 i = 1; i < tiles; ++i)
        for (u32 j = 0; s_table_of[i] && j < sets[i].n; ++j)
            s_table_uses[i] |= 1u << table_slot(s_table_of[i] - 1u, sets[i].key[j], sets[i].op[j]);
    free(sets);
}

/* The map's own profile of its start: which ground lies about the camera in the
 * first picture says whose smaller levels are made first (gs_mip_cells.c). */
void gsb_mip_map_vote(u32 page, u32 clut, u32 n) __attribute__((weak));
static void start_votes(const u16 *grid, s32 cx, s32 cz)
{
    static u32 generation;
    if (generation == g_map_generation || !gsb_mip_map_vote || !grid) return;
    generation = g_map_generation;
    /* (each material once, as the draws will ask for it: once a picture and table, however many tiles show it) */
    enum { ABOUT = 24 };
    static u32 uses[FT_TABLES];
    memset(uses, 0, sizeof uses);
    for (s32 tz = cz - ABOUT; tz <= cz + ABOUT; ++tz) for (s32 tx = cx - ABOUT; tx <= cx + ABOUT; ++tx) {
        const u32 model = grid[256 * ((u32)tz & 255u) + ((u32)tx & 255u)];
        if (model && s_table_of[model]) uses[s_table_of[model] - 1] |= s_table_uses[model];
    }
    for (u32 t = 0; t < g_tables; ++t)
        for (u32 bits = uses[t]; bits; bits &= bits - 1) {
            const u32 key = s_table[t].key[ac3_low_bit(bits)];
            gsb_mip_map_vote(key & 0xFFFFu, key >> 16, 1);
        }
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
    /* Include padded vertices, even those used only by a split band.
     * A signed 16-bit XYZ vector fits in 222 units of 256. The byte
     * occupies model padding and travels with every copy of the tile. */
    m->radius256 = 0;
    {
        float r2 = 0, around = 0, top = 0, foot = 0;
        for (u32 j = 0; j < nverts; ++j) {
            const FtVertex *v = &s_vpool[s_vused + j];
            const float across = v->x*v->x + v->z*v->z, d = across + v->y*v->y;
            if (d > r2) r2 = d;
            if (across > around) around = across;
            if (v->y < top) top = v->y;
            if (v->y > foot) foot = v->y;
        }
        m->radius256 = (u8)(1 + ((u32)(sqrtf(r2) + 4.f) >> 8));
        far_vu_heights(around, top, foot, &m->top, &m->foot);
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
    for (u32 i = 0; i < MAP_TILES; ++i) s_model[i].addr = 0;
    s_vused = s_qused = 0;
    s_pused = 1;
    s_nmat = 0;
    ++s_nvc_gen;
    plan_tables(models);
}

/* ---- the game's own tiles on VU1 (terrain_tiles.c) ----
 * Tiles that need no clipping or subdivision (all their polygons past the
 * game's subdivision depth and in front of the camera) skip the EE's projection and the
 * per-polygon work: the tile's model, decoded once (model_of), goes whole to
 * the far terrain's VU1 program with its view-space origin, which projects,
 * culls, depth-cues and (in the terrain fade band) fades it. */
#define NT_MAX 1024
#define NQ_MAX 6144          /* (the fullest picture seen took 2,036: "terrain peak" in AC3LOG) */
static FarVuTile s_ntile[2][NT_MAX];
static u16 s_nslot[2][NT_MAX];
u32 g_near_quad_peak, g_detail_quad_peak, g_quad_peak, g_quad_spills;
static u32 s_nquad[2][NQ_MAX][FAR_VU_QUAD_WORDS] __attribute__((aligned(16)));   /* the tiles' quads, grouped by palette band (each group from a group of four: 16 bytes) */
static u32 s_near_written[2]; /* high water since each arena's preceding far pass */
static float s_nother[NT_MAX][3];        /* GROUND_TWO: each one's origin for the tick's own picture */
static FarVuFrame s_nframe[2], *s_nfr = s_nframe;     /* (a picture's: by its buffer, not by the lists' arena) */
static u32 s_nn, s_nq, s_nbuf, s_nlive;  /* s_nbuf: the arena */
/* The second terrain view (world flag 8: the other half of the map drawn
 * 3072 lower, Ghosts of the Past's walls mirrored in the river) goes the
 * same way: the same rotation, projection, palettes and fade, its tiles
 * after the first view's in the same list. It was projected and handed over
 * quad by quad on the EE, about 3 ms a frame. Its quads may use what the far
 * tiles left of the arena (s_nq_end, their tail). Drawn without GROUND
 * DETAIL (NEAR_PLAIN). */
/* A tile whose centre just crossed the ground's cut has its nearest corner
 * about FADE_REACH in front of it: the ground is gone from there on and all
 * there FADE_LENGTH nearer, so tiles come gradually, not as squares. */
#define FADE_REACH  1500
#define FADE_LENGTH 6000
int g_second_view;            /* (frame_draw.c) the tiles being drawn are that view's */
static u32 s_nq_end = NQ_MAX;
static u32 s_nview_ot, s_nview_tick;   /* the frame the list belongs to */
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
    return (count + NVC_Q - 1) / NVC_Q;
}
typedef struct { s32 tx, tz; u32 addr, gen; } NvCache;
static NvCache s_nvc[NVC];
static u32 s_near_data[NVC * NVC_Q][FAR_VU_QUAD_WORDS] __attribute__((aligned(64)));
/* Avoid rejecting dense city models solely on map material count. */
u32 g_near_hit, g_near_miss, g_near_busy, g_near_local_tiles, g_near_retry, g_near_bad;
/* A cached model can be referenced by either or both picture lists.
 * Clear just the reclaimed arena's pins after the GPU releases its REFs. */
static u32 s_nvc_pins[2][NVC / 32];
void terrain_begin_picture(u32 ot, u32 buf)
{
    display_begin_world(ot, buf);
}
/* New lists: in the ground's other arena, once nothing reads it any more */
static void ground_arena_next(void)
{
    s_nbuf ^= 1u;
    display_begin_ground(s_nbuf);
    memset(s_nvc_pins[s_nbuf], 0, sizeof s_nvc_pins[s_nbuf]);
    s_nq = 0;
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

u32 g_near_extra;
/* An immutable model can share a live REF on a full tag match. Keep
 * looking past free victims for a hit including the secondary probes. */
static int near_cache_slot(NvCache key, u32 span, int *hit)
{
    const u32 bits = ((u32)key.tx * 0x9E3779B1u ^ (u32)key.tz * 0x85EBCA77u ^
                      key.addr * 0x2C1B3C6Du) >> (32 - NVC_LOG2);
    const u32 probes = 8u;
    int free_slot = -1;
    *hit = 0;
    for (u32 probe = 0; probe < probes; ++probe) {
        const u32 id = cache_probe(bits, probe, span, span);
        u32 i = id;
        do {
            const NvCache *t = &s_nvc[i];
            if (t->tx != key.tx || t->tz != key.tz || t->addr != key.addr || t->gen != key.gen)
                break;
        } while (++i < id + span);
        if (i == id + span) {
            g_near_extra += probe >= 4;
            *hit = 1;
            return id;
        }
        if (free_slot >= 0) continue;
        const u32 pins = s_nvc_pins[0][id >> 5] | s_nvc_pins[1][id >> 5];
        if (!(pins & near_pin_mask(id, span))) free_slot = id;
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

/* ---- one ground for both pictures of a tick ----
 * FRAME RATE 60 draws two pictures a tick from two cameras that are both known
 * when the first is begun. 97 to 99 % of the ground's tiles are in both. So
 * the first picks the tiles that either sees and works out their origins for
 * both, and the tick's own takes the lists as they are. What the lists decide
 * by depth is decided so that it holds for both (what is cut, what fades),
 * but for one thing: the fog's palette band is the first picture's, half a
 * tick old in the other, as it is a whole one without FRAME RATE 60.
 *
 * The lists are for one camera only if anything they come from is not as it
 * was: everything goes into a key. */
int g_ground;
u32 g_ground_two, g_ground_again, g_ground_missed;       /* (cumulative: lists for two, taken again, made again) */
int g_ground_pair_off;                                   /* tests: every picture its own */
typedef struct {
    u32 world, tick, map, grid, revision, models, settings, generation;
    s32 near_cut, h, squeeze, lift, haze;
    s32 pos[3]; s16 rot[9], bands[17];
} GroundKey;
static struct { GroundKey key; int near, far; u32 near_n, far_n; float gap; } s_pair;
static void ground_key(GroundKey *k, const s32 pos[3], const s16 rot[9], s32 near_cut)
{
    const u32 world = mem_r32(G_WORLD), buckets = mem_r32(world + 648);
    memset(k, 0, sizeof *k);
    k->world = world; k->tick = mem_r32(world + 12); k->map = g_map_generation;
    k->grid = mem_r32(world + 584); k->revision = g_grid_revision; k->models = mem_r32(world + 588);
    k->settings = (u32)g_setting[SET_FAR_DETAIL] | (u32)g_terrain_fade << 8 | (u32)tv_level() << 16; k->generation = s_nvc_gen;
    k->near_cut = near_cut; k->h = (s32)read_geom_screen(); k->squeeze = g_view_squeeze;
    k->lift = mem_r32s(world + 100); k->haze = g_haze_shift;
    memcpy(k->pos, pos, sizeof k->pos); memcpy(k->rot, rot, sizeof k->rot);
    for (u32 i = 0; buckets && i < 17; ++i) k->bands[i] = mem_r16s(buckets + 2 * i);
}
/* What the ground of this picture is (g_ground). can: the far tiles are asked
 * for, and the map has nothing that forbids it. */
int ground_pair(s32 near_cut, bool can)
{
    if (!can || g_ground_pair_off) { s_pair.near = s_pair.far = 0; return GROUND_ALONE; }
    if (g_smooth_now) {
        s_pair.near = s_pair.far = 0;
        if (!g_tick_view.known) return GROUND_ALONE;
        ground_key(&s_pair.key, g_tick_view.pos, g_tick_view.rot, near_cut);
        return GROUND_TWO;
    }
    if (!s_pair.near || !s_pair.far) return GROUND_ALONE;
    s_pair.near = s_pair.far = 0;
    const u32 world = mem_r32(G_WORLD), view = mem_r32(world + 40);
    s32 pos[3]; s16 rot[9];
    for (u32 k = 0; k < 3; ++k) pos[k] = mem_r32s(view + 4 + 4 * k);
    for (u32 k = 0; k < 9; ++k) rot[k] = mem_r16s(world + 76 + 2 * k);
    GroundKey now;
    ground_key(&now, pos, rot, near_cut);
    if (!memcmp(&now, &s_pair.key, sizeof now)) { ++g_ground_again; return GROUND_AGAIN; }
    ++g_ground_missed;
    return GROUND_ALONE;
}

/* the ground's numbers for this picture (not its lists') */
static void near_frame(void);

/* the ground's start (terrain_draw): 0 if there is no map */
int near_vu_begin(void)
{
    /* the second view goes on after the first one's tiles, if this picture has them */
    if (g_second_view && s_nview_ot && s_nview_ot == mem_r32(mem_r32(G_WORLD) + 16) && s_nview_tick == mem_r32(mem_r32(G_WORLD) + 12)) {
        s_nlive = 1;
        return 1;
    }
    s_nlive = 0; s_nn = 0; s_nq = 0; s_nq_end = NQ_MAX; s_nview_ot = 0;
    const u32 world = mem_r32(G_WORLD), map = world + 580;
    const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
    if (!grid || !models) return 0;
    models_sync(grid, models, mem_r32(world + 600));
    ground_arena_next();
    near_frame();
    s_nlive = 1;
    s_nview_ot = mem_r32(world + 16); s_nview_tick = mem_r32(world + 12);
    return 1;
}

static void near_frame(void)
{
    const u32 world = mem_r32(G_WORLD);
    FarVuFrame *fr = s_nfr = &s_nframe[mem_r32(mem_r32(G_SCENE) + 4) & 1u];
    fr->arena_bit = GROUND_ARENA << s_nbuf;
    for (u32 i = 0; i < 3; ++i)
        for (u32 j = 0; j < 3; ++j) fr->r[i][j] = (float)mem_r16s(world + 76 + 2 * (3 * i + j)) / 4096.0f;
    float h = (float)(s32)read_geom_screen();
    fr->h = h < 1.0f ? 1.0f : h;
    fr->ofx = (float)geom.cx / 65536.0f; fr->ofy = (float)geom.cy / 65536.0f;
    fr->squeeze = (float)g_view_squeeze / 65536.0f;
    const float dqa = (float)(s16)geom.dqa, dqb = (float)geom.dqb;
    fr->A = fr->h * 65536.0f; fr->qmax = 131071.0f; fr->K1 = dqa * (float)(1 << g_haze_shift) / 4096.0f; fr->K0 = dqb / 4096.0f;
    for (u32 c = 0; c < 3; ++c) fr->fc[c] = geom.far[c];
    /* TERRAIN EDGE: the ground's last tiles fade out */
    fr->fog = 0;
    if (g_terrain_fade) { fr->farthest = (float)(g_terrain_near_cut - FADE_REACH); fr->fade_from = fr->farthest - FADE_LENGTH; }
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
static inline u32 band_entry(s32 s)
{
    if (s < 0 || s >= (s32)s_near_limit) return s_near_limit;
    u32 k = s_band_hint[(u32)s >> 5];
    while (k < s_nbands && s_band_slot[k] > s) ++k;
    return k && (u32)s_band_slot[k - 1] <= s_near_limit ?
        (u32)s_band_slot[k - 1] - 1 : s_near_limit;
}

/* A tile all in one band: its quads read by the DMA where they lie, in the
 * model or in the variety cache */
static const V3 *s_other;                /* (GROUND_TWO: where the tile is for the tick's own picture) */
static inline void other_origin(u32 i)
{
    if (!s_other) return;
    s_nother[i][0] = (float)s_other->x; s_nother[i][1] = (float)s_other->y; s_nother[i][2] = (float)s_other->z;
}
static inline u8 near_fade(s32 oz, int clip)
{
    const float z = (float)(s_other ? AC3_MAX(oz, s_other->z) : oz);
    return !clip && z + FT_TILE_REACH > s_nfr->fade_from ? far_vu_fade(z, s_nfr->farthest) : 0;
}
static void near_tile_whole(const FtModel *m, const u32 (*quads)[FAR_VU_QUAD_WORDS], s32 ox, s32 oy, s32 oz, u32 slot, u32 mask, int clip)
{
    FarVuTile *t = &s_ntile[s_nbuf][s_nn];
    other_origin(s_nn);
    t->local_mats = m->mat_over;
    t->table = m->table; t->clip = (u8)clip;
    t->material_mask = (u16)mask;
    g_near_local_tiles += m->mat_over;
    s_nslot[s_nbuf][s_nn++] = (u16)slot;
    t->o[0] = (float)ox; t->o[1] = (float)oy; t->o[2] = (float)oz;
    t->fade = near_fade(oz, clip);
    t->packed = 0;
    t->verts = &s_vpool[m->v0].x; t->nv = m->nv; t->radius = m->radius256; t->top = m->top; t->foot = m->foot;
    t->quads = (const uint32_t *)quads[0]; t->nq = m->nq;
}

/* Some of the tile is nearer than where the depth's two curves meet
 * (gs_core.c, Z_MEET) and some farther: its quads are cut there, by the
 * program that cuts. That one does not fade, so a tile in the fog's last
 * stretch stays with the plain one. */
static inline int across_meet(const FtModel *m, float oz, const float r[3])
{
    enum { MEET = 2048 };
    if (AC3_ABS(oz - MEET) >= 2 * FT_TILE_REACH) return 0;
    const float half = 1024.0f * (fabsf(r[0]) + fabsf(r[2])) + fabsf(r[1]) * m->reach;
    return oz - half < MEET && oz + half > MEET && oz + FT_TILE_REACH <= s_nfr->fade_from;
}

/* A tile (its model's grid index and address, its origin in view space):
 * 1 if VU1 takes it. Its quads are grouped by the palette band their depth
 * falls in, each group a tile record of its own, filed at that band. clip:
 * some of it lies behind the camera or past the GS's range (vu1_clip.vsm). */
int near_vu_tile(u32 index, u32 addr, s32 ox, s32 oy, s32 oz, int clip)
{
    if (!s_nlive || s_nn >= NT_MAX) return 0;
    const FtModel *m = model_of(index & (MAP_TILES - 1u), addr);
    if (!m || m->nv > 256 || !m->nq) {
        ++g_near_retry;
        return 0;
    }
    if (!clip) clip = across_meet(m, (float)oz, s_nfr->r[2]);
    if (!clip && s_other) {
        const float r[3] = { (float)g_tick_view.rot[6] / 4096.0f, (float)g_tick_view.rot[7] / 4096.0f, (float)g_tick_view.rot[8] / 4096.0f };
        clip = across_meet(m, (float)s_other->z, r);
    }
    /* The two source lists can each have 4096 quads. Never overrun qe. */
    static u16 qe[4096];
    if (m->nq > sizeof qe / sizeof qe[0]) return 0;
    const u32 plain = g_second_view ? NEAR_PLAIN : 0u;
    const float r20 = s_nfr->r[2][0], r21 = s_nfr->r[2][1], r22 = s_nfr->r[2][2];
    /* the tile's quads as TERRAIN VARIETY changes them, kept (NvCache) */
    const u32 (*quads)[FAR_VU_QUAD_WORDS] = &s_vq[m->q0];
    int tv = g_tv_tile;
    s32 tx, tz;
    if (tv && m->nq <= 64 && tv_tile_pos(&tx, &tz)) {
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
            if (ne == NEAR_GROUPS) goto one_band;         /* (there are no more bands than that) */
            masks[ne] = size[ne] = 0;
            first[k] = q;
            direct[k] = !tv && !(q & 3u);
            entries[ne++] = e;
        } else if (qe[q - 1] != k) direct[k] = 0;
        qe[q] = (u16)k;
        masks[k] |= 1u << (quads[q][8] & (FAR_VU_MATS - 1u));
        ++size[k];
    }
    if (!tv && ne == 1) {
        near_tile_whole(m, quads, ox, oy, oz, entries[0] | plain, m->mat_over ? 0 : masks[0], clip);
        return 1;
    }
    /* Stable scatter into aligned ranges. Validate the entire reservation
     * before publishing any tile. */
    if (s_nn + ne > NT_MAX) goto one_band;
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
    if (end > s_nq_end) { ++g_quad_spills; goto one_band; }
    if (end > g_near_quad_peak) g_near_quad_peak = end;
    if (end > g_quad_peak) g_quad_peak = end;
    if (end != s_nq)
        display_far_range(&s_nquad[s_nbuf][s_nq], (end - s_nq) * sizeof s_nquad[0][0]);
    if (end > s_near_written[s_nbuf]) s_near_written[s_nbuf] = end;
    s_nq = end;
    for (u32 k = 0; k < ne; ++k) {
        FarVuTile *t = &s_ntile[s_nbuf][s_nn];
        other_origin(s_nn);
        t->local_mats = m->mat_over;
        t->table = m->table; t->clip = (u8)clip;
        t->material_mask = m->mat_over ? 0 : masks[k];
        s_nslot[s_nbuf][s_nn++] = (u16)(entries[k] | plain);
        t->o[0] = (float)ox; t->o[1] = (float)oy; t->o[2] = (float)oz;
        t->fade = near_fade(oz, clip);
        t->packed = 0;
        t->verts = &s_vpool[m->v0].x; t->nv = m->nv; t->radius = m->radius256; t->top = m->top; t->foot = m->foot;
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
one_band:       /* no room for its quads apart: all of it in its centre's band, as the map has them */
    near_tile_whole(m, &s_vq[m->q0], ox, oy, oz, band_entry(oz < 0 ? 0 : oz >> 3) | plain, m->mat_over ? 0 : m->material_mask, clip);
    return 1;
}

/* the same for both pictures of a tick: where it lies in the other one */
int near_vu_tile_two(u32 index, u32 addr, V3 at, const V3 *other, int clip)
{
    s_other = other;
    const int taken = near_vu_tile(index, addr, at.x, at.y, at.z, clip);
    s_other = NULL;
    return taken;
}

static void near_materials(void)
{
    FarVuFrame *fr = s_nfr;
    for (u32 i = 0; i < s_nmat; ++i) { fr->mat_key[i] = s_mat_key[i]; fr->mat_op[i] = s_mat_op[i]; }
    fr->nmat = s_nmat;
    fr->tables = s_table;
}
static inline u32 near_entry(void) { return (mem_r32(mem_r32(G_WORLD) + 16) + 4 + 4 * 4093) & 0x00FFFFFFu; }

/* the near ground of the tick's own picture: the lists of the one before it */
void near_vu_again(void)
{
    near_frame();
    near_materials();
    if (s_pair.near_n) display_near_again(near_entry(), s_nfr, (const float (*)[3])s_nother, s_pair.near_n);
    else display_near_vu(near_entry(), NULL, NULL, NULL, 0);
}

/* the frame's end: the tiles to the renderer (the materials are the map's) */
void near_vu_end(int main)
{
    if (!s_nlive) {   /* (nothing this frame: the renderer forgets the last list) */
        if (main) display_near_vu(near_entry(), NULL, NULL, NULL, 0);
        return;
    }
    near_materials();
    display_near_vu(near_entry(), s_nfr, s_ntile[s_nbuf], s_nslot[s_nbuf], s_nn);
    if (g_ground == GROUND_TWO) { s_pair.near = 1; s_pair.near_n = s_nn; }
    s_nlive = 0;
}

#define FT_VTILES 1024
#define FT_VBANDS 64
/* Only vary retained tiles. The near list is complete by now, so use
 * the spare tail of its frame buffer, nearest first. Keep DMA sources
 * immutable and fall back to the original model for a whole tile on overflow. */
/* Only transient CPU lists live here. The guest owns the first KiB.
 * No pointer to this workspace may survive the terrain walk.
 * A tile picked: its place in the grid, its model (the model's table is
 * s_table_of[]), and in next[] the tile picked before it in its band | its
 * fade << 11. */
#define FT_NONE 0x7FFu
typedef struct {
    struct { s16 x, z; u16 model; } cells[FT_VTILES];
    u16 sizes[FT_VBANDS], heads[FT_VBANDS], next[FT_VTILES];
} FtWork;
_Static_assert(sizeof(FtWork) <= SPR_TERRAIN_BYTES && FT_VTILES < FT_NONE && FAR_VU_TABLES < 128, "terrain scratch overflow");
#ifndef _EE
static FtWork s_regular;
#endif
#ifdef _EE
#define FT_WORK ((FtWork *)SPR_TERRAIN)
#else
#define FT_WORK (&s_regular)
#endif
#define s_cell (FT_WORK->cells)
#define s_sizes (FT_WORK->sizes)
#define s_vband (FT_WORK->heads)
#define s_vnext (FT_WORK->next)

/* ---- the varied tiles ----
 * TERRAIN VARIETY turns and tints a tile by its place, so its quads are a copy
 * of the model's, the same in every picture of a map. They are kept here, once
 * for both pictures' lists: VU1 reads them by reference while the EE makes the
 * next list, so what the last two pictures used stays as it is. (Each list had
 * a store of its own: everything was made and looked for twice.)
 *
 * A tile is found by its place in a directory of sets of four; its quads lie
 * in a run of blocks, and each block knows its tile. New runs are taken in
 * turn round the store, from tiles two pictures old or more. */
enum { VT_TILES = 1024, VT_BLOCKS = 2048, VT_LOOK = 96 };
typedef struct { u32 gen, addr; s16 x, z; u16 index, start; u32 seen; u8 level, count; } VariedTile;
static VariedTile s_vt[VT_TILES];
static u16 s_vt_of[VT_BLOCKS];           /* 1 + the tile a block belongs to */
static u32 s_vt_quads[VT_BLOCKS * NVC_Q][FAR_VU_QUAD_WORDS] __attribute__((aligned(64)));
static u32 s_detail_frame, s_vt_next;    /* (the picture's number; the next run is looked for from there) */
u32 g_detail_hits, g_detail_fills, g_detail_tail, g_detail_checks, g_detail_bad;
u32 g_tail_single, g_tail_multi, g_tail_large, g_tail_quads;
static inline int vt_busy(const VariedTile *t) { return s_detail_frame - t->seen < 2; }
static void vt_drop(VariedTile *t)
{
    for (u32 i = 0; t->count && i < cache_span(t->count); ++i) s_vt_of[t->start + i] = 0;
    t->count = 0;
}
/* span free blocks in a row; VT_BLOCKS: none within reach */
static u32 vt_run(u32 span)
{
    u32 at = s_vt_next, run = 0;
    for (u32 looked = 0; looked < VT_LOOK + span; ++looked, ++at) {
        if (at + span - run > VT_BLOCKS) { at = 0; run = 0; }
        const u32 of = s_vt_of[at];
        if (of && vt_busy(&s_vt[of - 1])) { run = 0; continue; }
        if (++run < span) continue;
        at -= span - 1;
        for (u32 i = 0; i < span; ++i) if (s_vt_of[at + i]) vt_drop(&s_vt[s_vt_of[at + i] - 1]);
        s_vt_next = at + span;
        return at;
    }
    return VT_BLOCKS;
}
/* The tile's own quads: 1 they are in t, 0 t is a place to make them in (its
 * run taken), -1 no room. */
static int vt_find(s32 x, s32 z, u32 addr, u32 index, u32 level, u32 n, VariedTile **at)
{
    VariedTile *const set = &s_vt[(((u32)x * 17u + (u32)z * 61u) & (VT_TILES / 4 - 1)) * 4], *old = NULL;
    for (u32 i = 0; i < 4; ++i) {
        VariedTile *t = &set[i];
        if (t->x == x && t->z == z && t->count == n && t->gen == s_nvc_gen && t->addr == addr && t->index == index && t->level == level) {
            t->seen = s_detail_frame; *at = t;
            return 1;
        }
        if (!t->count) { if (!old || old->count) old = t; }
        else if (!vt_busy(t) && (!old || (old->count && s_detail_frame - t->seen > s_detail_frame - old->seen))) old = t;
    }
    if (!old) return -1;
    vt_drop(old);
    const u32 span = cache_span(n), start = vt_run(span);
    if (start == VT_BLOCKS) return -1;
    *old = (VariedTile){ s_nvc_gen, addr, (s16)x, (s16)z, (u16)index, (u16)start, s_detail_frame, (u8)level, (u8)n };
    for (u32 i = 0; i < span; ++i) s_vt_of[start + i] = (u16)(old - s_vt + 1);
    *at = old;
    return 0;
}

/* The tail is filled downwards. Identical ranges from the last pass
 * in THIS arena can remain read-only. Track near writes even on frames
 * that never reach the far pass. No older allocation may be reused. */
typedef struct { u32 gen, frame, addr; u16 index; u8 level, count; s16 x, z; } DetailTag;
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

static void vary_detail(FarVuTile *tile, const FtModel *m, s32 x, s32 z, u32 buf, u32 *end)
{
    const u32 n = tile->nq, index = (u32)(m - s_model);
    VariedTile *t;
    if (n <= 64) {
        const int known = vt_find(x, z, m->addr, index, tv_level(), n, &t);
        if (known >= 0) {
            u32 (*const data)[FAR_VU_QUAD_WORDS] = &s_vt_quads[t->start * NVC_Q];
            if (!known) {
                if (!tv_tile(x, z, index, m->addr)) { vt_drop(t); return; }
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
    if (start < s_nq) { ++g_quad_spills; return; }
    u32 (*out)[FAR_VU_QUAD_WORDS] = &s_nquad[buf][start];
    if (!tv_tile(x, z, index, m->addr)) return;
    if (n <= 255) {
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

static FarVuTile s_vsorted[2][FT_VTILES];       /* (by the picture's buffer: GROUND_TWO fills both) */
static FarVuFrame s_vframe[2];

/* Empty lists use the address only to identify the owning frame. */
static u32 s_owner[2];

/* Only the sorted copy escapes far_terrain. Reuse an unsorted slot from
 * the deepest band on overflow. A partially covered band is replaced
 * entirely by the mesh, so traversal order cannot decide which side wins. */
typedef struct { u32 count, deepest, first_missing; } FtPick;
static inline int pick_slot(FtPick *p, u32 band)
{
    u32 slot;
    if (p->count < FT_VTILES) slot = p->count++;
    else {
        while (p->deepest && s_vband[p->deepest] == FT_NONE) --p->deepest;
        const u32 lost = AC3_MAX(band, p->deepest);
        if (lost < p->first_missing) p->first_missing = lost;
        if (band >= p->deepest) return -1;
        --s_sizes[p->deepest];
        slot = s_vband[p->deepest];
        s_vband[p->deepest] = s_vnext[slot] & FT_NONE;
    }
    if (band > p->deepest) p->deepest = band;
    ++s_sizes[band];
    s_vnext[slot] = s_vband[band];
    s_vband[band] = (u16)slot;
    return (int)slot;
}

/* Where the tiles picked go. In the end the farthest band is first, each
 * band's tiles last to first as they came, and all that table by table
 * (far_vu_order). Counted here: at[key] is the place after the key's last
 * tile, and the bands' chains are turned round, so that a walk from the
 * nearest band on takes every tile's place as --at[its key]. */
static u32 tile_places(u32 bands, u16 at[FAR_VU_ORDERS])
{
    u32 n = 0;
    memset(at, 0, FAR_VU_ORDERS * sizeof *at);
    for (u32 b = 0; b < bands; ++b) {
        u32 before = FT_NONE;
        n += s_sizes[b];
        for (u32 i = s_vband[b]; i != FT_NONE;) {
            const u32 link = s_vnext[i];
            s_vnext[i] = (u16)((link & ~FT_NONE) | before);
            ++at[far_vu_place(link >> 11, s_table_of[s_cell[i].model])];
            before = i; i = link & FT_NONE;
        }
        s_vband[b] = (u16)before;
    }
    for (u32 k = 0, sum = 0; k < FAR_VU_ORDERS; ++k) { sum += at[k]; at[k] = (u16)sum; }
    return n;
}

static s32 border(s32 index)
{
    if ((s16)index < 0) index &= 7;
    if ((s16)index >= 256) index = (index & 7) | 248;
    return (s16)index;
}

static s32 floor_div(s32 a, s32 b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }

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

/* Narrows [lo, hi] to the x where k x + c <= bound. */
static inline void clip_run(float *lo, float *hi, float k, float c, float bound)
{
    if (k > 1e-6f) { const float x = (bound - c) / k; if (x < *hi) *hi = x; }
    else if (k < -1e-6f) { const float x = (bound - c) / k; if (x > *lo) *lo = x; }
    else if (c > bound) { *lo = 1.0f; *hi = 0.0f; }
}

#include "land_hide.h"

/* A camera the far tiles are picked for: its axes and place, and what one row
 * of the grid makes of them. */
typedef struct {
    float r[3][3];
    s32 x, y, z;
    float ry, my;                        /* the ground's height, and a tile's middle's, from it */
    FtVertex bias, slope;
    float rz, rz2, rz_x, rz_y, rz_z, ry_z, my_x, my_y, my_z;
    float rx, depth, gap;                /* the tile looked at; the nearest one missing */
    Hide *hide;
    int row;                             /* some of the row can be seen */
} FarEye;
static void far_eye(FarEye *e, const float r[3][3], const s32 at[3], s32 lift, float gap, Hide *hide)
{
    memcpy(e->r, r, sizeof e->r);
    e->x = at[0]; e->y = at[1]; e->z = at[2];
    e->ry = (float)(lift - at[1]); e->my = e->ry - FT_TILE_MIDDLE;
    /* X, Y, Z of the tile middle and depth of the origin. Keep
     * per-tile edge tests and the projection on the original scalar path. */
    e->bias = (FtVertex){r[0][1]*e->my, r[1][1]*e->my, r[2][1]*e->my, r[2][1]*e->ry};
    e->slope = (FtVertex){r[0][2], r[1][2], r[2][2], r[2][2]};
    e->ry_z = r[2][1] * e->ry; e->my_x = r[0][1] * e->my; e->my_y = r[1][1] * e->my; e->my_z = r[2][1] * e->my;
    e->gap = gap; e->hide = hide;
}

static inline void tile_origin(const FarEye *e, s32 x, s32 z, float o[3])
{
    const float rx = (float)((x - 128) * FT_TILE + FT_TILE / 2 - e->x), rz = (float)((z - 128) * FT_TILE + FT_TILE / 2 - e->z);
    for (u32 i = 0; i < 3; ++i) o[i] = e->r[i][0] * rx + e->r[i][1] * e->ry + e->r[i][2] * rz;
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
typedef struct { u32 addr, generation; s32 radius, top; float side, around; } TerrainBound;   /* (top: its highest point, y down; around: its corners' reach, flat) */
static TerrainBound s_bounds[MAP_TILES];
static float s_side_max = FT_TILE_REACH;
static s32 s_top_all;                    /* the map's highest point */
u32 g_prewarm_models, g_pre_ticks;
s32 terrain_bound(u32 index, u32 addr)
{
    TerrainBound *b = &s_bounds[index];
    if (b->addr == addr && b->generation == g_map_generation && b->radius) return b->radius;
    const u32 stream = mem_r32(addr + 4);
    s32 n = mem_r32s(stream);
    if (n > 255) n = 255;
    float radial = 0, side = 0, around = 0;
    s32 top = 0x7FFF;
    for (s32 i = 0; i < n; ++i) {
        const u32 p = stream + 4 + 20u * (i / 3), xy = mem_r32(p + 4 * (i % 3));
        const float x = (s16)xy, y = (s16)(xy >> 16), z = mem_r16s(p + 12 + 2 * (i % 3));
        if (x*x + z*z > around) around = x*x + z*z;
        if ((s16)(xy >> 16) < top) top = (s16)(xy >> 16);
        const float xz = x*x + z*z, dy = y + FT_TILE_MIDDLE;
        if (xz + y*y > radial) radial = xz + y*y;
        if (xz + dy*dy > side) side = xz + dy*dy;
    }
    *b = (TerrainBound){addr, g_map_generation, (s32)sqrtf(radial)+4, top, sqrtf(side)+4.0f, sqrtf(around)+4.0f};
    return b->radius;
}

static void prepare_bounds(const u16 *grid, u32 models)
{
    static u32 generation, revision, table;
    if (!grid || (generation == g_map_generation && revision == g_grid_revision && table == models)) return;
    generation = g_map_generation; revision = g_grid_revision; table = models;
    s_side_max = FT_TILE_REACH;
    s_top_all = 0;
    extern const u8 *far_grid_models(void);
    const u8 *used = far_grid_models();
    for (u32 i = 1; i < MAP_TILES; ++i) if (used[i]) {
        const u32 addr = tile_model(models, i);
        if (!addr) continue;
        terrain_bound(i, addr);
        if (s_bounds[i].top < s_top_all) s_top_all = s_bounds[i].top;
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
    for (u32 i = 1; i < MAP_TILES; ++i) {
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
    prepare_bounds(grid, mem_r32(mem_r32(G_WORLD)+588));
    g_pre_ticks += ft_cycles() - t;
}

void far_terrain(u32 position, bool on, s32 near_cut)
{
    const u32 t_start = ft_cycles();
    const u32 world = mem_r32(G_WORLD), map = world + 580;
    const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
    const u32 buf = mem_r32(mem_r32(G_SCENE) + 4) & 1u;
    const u32 ot_entry = (mem_r32(world + 16) + 4 + 4 * 4093) & 0x00FFFFFFu;
    if (!on || !grid || !models) { display_far_list(ot_entry, &s_owner[buf]); display_far_mesh(ot_entry, NULL, 0, NULL, 0); return; }
    models_sync(grid, models, mem_r32(world + 600));
    const u32 t_models = ft_cycles();
    /* the grid as far_mesh.c keeps it (native, read once per map), and each
     * model's address read once a frame, not once a tile */
    extern const u16 *far_grid_index(void);
    const u16 *gidx = far_grid_index();
    const u32 t_grid = ft_cycles();
    prepare_bounds(gidx, models);
    const u32 t_bounds = ft_cycles();
    (void)t_models; (void)t_grid; (void)t_bounds;
    const float row_bound = s_side_max;
    /* what the walk needs of a model, looked up once a frame: its sides'
     * reach, whether VU1 can draw it, its table */
    static struct { u32 frame; float ex, ey; u8 known; } s_use[MAP_TILES];
    static u32 s_frame;
    ++s_frame;

    float r[3][3];
    for (u32 i = 0; i < 3; ++i)
        for (u32 j = 0; j < 3; ++j) r[i][j] = (float)mem_r16s(world + 76 + 2 * (3 * i + j)) / 4096.0f;
    const s32 camX = mem_r32s(position) >> 12, camY = mem_r32s(position + 4) >> 12, camZ = mem_r32s(position + 8) >> 12;
    const s32 lift = mem_r32s(world + 100);
    const u32 view = mem_r32(world + 40);
    float h = (float)(s32)read_geom_screen();
    if (h < 1.0f) h = 1.0f;
    const float ofx = (float)geom.cx / 65536.0f, ofy = (float)geom.cy / 65536.0f;
    const float squeeze = (float)g_view_squeeze / 65536.0f;
    float half_w = (float)(mem_r16s(view + 32) >> 1), half_h = (float)(mem_r16s(view + 34) >> 1);
    half_w /= squeeze;
    const float tan_x = TERRAIN_GUARD_SCALE * half_w / h, tan_y = TERRAIN_GUARD_SCALE * half_h / h;
    const float sec_x = sqrtf(1.0f + tan_x * tan_x), sec_y = sqrtf(1.0f + tan_y * tan_y);
    const float dqa = (float)(s16)geom.dqa, dqb = (float)geom.dqb;
    FarMeshView mesh = { .eye = { .x = camX, .y = camY, .z = camZ }, .arena = s_nbuf, .buf = buf, .lift = lift, .h = h, .ofx = ofx, .ofy = ofy,
                         .squeeze = squeeze, .dqa = dqa, .dqb = dqb, .fc = geom.far, .outer = (float)FT_CUT * FT_REACH, .tan_x = tan_x, .tan_y = tan_y };
    memcpy(mesh.eye.r, r, sizeof r);

    /* The land past the game's cut is the far mesh (far_mesh.c): a coarse
     * height field fading into the haze, out to FT_REACH times the cut, the
     * way Ace Combat 5 and Zero draw theirs. It starts under the game's own
     * tiles where the terrain fade (frame_draw.c) blends them into it. The
     * detailed far tiles below (more of the game's tiles, ring by ring) come
     * first with FAR DETAIL (on VU1, mipmapped), the mesh past their fade. */
    if (!g_setting[SET_FAR_DETAIL]) {
        display_far_list(ot_entry, &s_owner[buf]);
        mesh.fog_k = (float)(1 << g_haze_shift); mesh.inner = (float)near_cut - 8192.0f;
        far_mesh(ot_entry, &mesh);
        return;
    }
    /* With the terrain fade the game's last tiles blend out over these: the
     * far tiles start under that fade, so no tile edge shows at the cut. */
    const float nearest = (float)near_cut - 64.0f - (g_terrain_fade ? (float)(FADE_REACH + FADE_LENGTH) : 0.0f);
    /* time budget: the reach shrinks while the last frames ran over it and
     * grows back while there is room (the fade always sits at the edge) */
    static float s_scale = 1.0f;
    static u32 scale_generation;
    static u32 last_mode;
    const u32 mode = mem_r32(world + 4);
    const int reset_scale = scale_generation != g_map_generation || last_mode != mode;
    last_mode = mode;
    if (reset_scale) { s_scale = 1.0f; scale_generation = g_map_generation; }
    /* the detailed tiles reach FT_DETAIL times the cut; the low-detail mesh
     * (far_mesh.c) takes the land on from their fade to FT_REACH times it,
     * where the haze (moved out to match, frame_draw.c) ends */
    const float full = (float)FT_CUT * FT_DETAIL - 128.0f;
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
    const float fog_k = (float)(1 << g_haze_shift);

    const int again = g_ground == GROUND_AGAIN;
    const u32 eyes = g_ground == GROUND_TWO ? 2 : 1;
    static FarEye eye[2];
    float apart = 0.0f;                          /* how much a tile's depth can differ between the two, within reach */
    {
        const s32 at[3] = {camX, camY, camZ};
        far_eye(&eye[0], r, at, lift, farthest, &s_hides[0]);
    }
    if (eyes == 2) {
        float other[3][3];
        for (u32 i = 0; i < 9; ++i) other[i / 3][i % 3] = (float)g_tick_view.rot[i] / 4096.0f;
        const s32 at[3] = {g_tick_view.pos[0] >> 12, g_tick_view.pos[1] >> 12, g_tick_view.pos[2] >> 12};
        far_eye(&eye[1], other, at, lift, farthest, &s_hides[1]);
        float turn = 0.0f, way = 0.0f;
        for (u32 i = 0; i < 3; ++i) {
            const float d = other[2][i] - r[2][i], m = (float)(at[i] - (i == 0 ? camX : i == 1 ? camY : camZ));
            turn += d * d; way += m * m;
        }
        apart = sqrtf(turn) * (reach + fabsf(eye[0].ry)) + sqrtf(way);
    }
    u32 st_verts = 0, st_quads = 0;
    /* VU1: the tiles as they are, far to near by their centre's depth */
    FtPick pick = { 0, 0, FT_VBANDS };
    const float band_width = (farthest - pick_from + 1.0f) / FT_VBANDS;
    const float band_scale = 1.0f / band_width;
    for (u32 i = 0; i < FT_VBANDS; ++i) { s_vband[i] = FT_NONE; s_sizes[i] = 0; }

    const s32 cx = floor_div(camX, FT_TILE) + 128, cz = floor_div(camZ, FT_TILE) + 128;
    const int clusters = gidx != NULL;
    extern u32 g_land_grid_epoch;
    if (!again) {
    if (clusters) cluster_begin(gidx, g_map_generation, g_grid_revision, grid, g_land_grid_epoch);
    start_votes(gidx, cx, cz);
    for (u32 k = 0; k < eyes; ++k) hide_begin(eye[k].hide, gidx, eye[k].r, eye[k].x, eye[k].y, eye[k].z, lift, tan_x, tan_y, s_top_all);
    const s32 span = (s32)reach / FT_TILE + 2;
    const float reach2 = reach * reach;
    /* Row by row: each test below is linear in the tile's X offset, so the
     * tiles that can pass them form one run per row; only that run is
     * visited (the square around the camera is mostly behind or beside it). */
    for (s32 tz = cz - span; tz <= cz + span; ++tz) {
        s32 tx0 = cx + span + 1, tx1 = cx - span - 1;
        for (u32 k = 0; k < eyes; ++k) {
            FarEye *const e = &eye[k];
            e->row = 0;
            const float rz = (float)((tz - 128) * FT_TILE + FT_TILE / 2 - e->z);
            const float half = reach2 - rz * rz;
            if (half <= 0.0f) continue;
            float lo = -sqrtf(half), hi = -lo;
            /* depth: nearest - margin <= r20 rx + (r21 ry + r22 rz) < farthest */
            FtVertex row;
#ifdef _EE
            {
                union { float f; u32 u; } z = {rz};
                __asm__ volatile(
                    "lqc2 $vf1, 0(%1)\n"
                    "lqc2 $vf2, 0(%2)\n"
                    "qmtc2 %3, $vf3\n"
                    "vmulx.xyzw $vf4, $vf2, $vf3x\n"
                    "vadd.xyzw $vf4, $vf4, $vf1\n"
                    "sqc2 $vf4, 0(%0)\n"
                    : : "r"(&row), "r"(&e->bias), "r"(&e->slope), "r"(z.u) : "memory");
            }
#else
            row = (FtVertex){e->bias.x + e->slope.x*rz, e->bias.y + e->slope.y*rz,
                             e->bias.z + e->slope.z*rz, e->bias.w + e->slope.w*rz};
#endif
            const float (*const r)[3] = e->r;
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
            const s32 a = AC3_MAX(cx - span, floor_div((s32)lo + e->x - FT_TILE / 2, FT_TILE) + 128 - 1);
            const s32 b = AC3_MIN(cx + span, floor_div((s32)hi + e->x - FT_TILE / 2, FT_TILE) + 128 + 1);
            if (a > b) continue;
            tx0 = AC3_MIN(tx0, a); tx1 = AC3_MAX(tx1, b);
            e->row = 1;
            e->rz = rz; e->rz2 = rz * rz;
            e->rz_x = r[0][2] * rz; e->rz_y = r[1][2] * rz; e->rz_z = r[2][2] * rz;
        }
        if (tx0 > tx1) continue;
        const u16 *const row_models = gidx ? gidx + 256 * (u32)border(tz) : NULL;
        const u32 occupied=clusters ? cluster_row((u32)border(tz)) : ~0u;
        for (s32 tx = tx0; tx <= tx1; ++tx) {
            if (occupied!=~0u && !(occupied & (1u<<((u32)border(tx)>>3)))) {
                const s32 last=AC3_MIN(tx1,tx|7);
                ep_stats.cluster_tiles+=(u32)(last-tx+1);
                tx=last;
                continue;
            }
            /* The first eye that sees it takes it: the other is asked only
             * about what the first does not see. */
            const FarEye *by = NULL;
            u32 index = 0;
            for (u32 k = 0; k < eyes; ++k) {
                FarEye *const e = &eye[k];
                if (!e->row) continue;
                e->rx = (float)((tx - 128) * FT_TILE + FT_TILE / 2 - e->x);
                if (e->rx * e->rx + e->rz2 > reach2) continue;
                e->depth = e->r[2][0] * e->rx + e->ry_z + e->rz_z;
                if (e->depth < pick_from || e->depth >= pick_to) continue;
                if (!index) index = row_models ? row_models[border(tx)] : (u32)mem_r16s(grid + (u32)(512 * border(tz) + 2 * border(tx))) & g_tile_mask;
                if (!index) break;
                if (s_use[index].frame != s_frame) {
                    const float extent = s_bounds[index].side > FT_TILE_REACH ? s_bounds[index].side : FT_TILE_REACH;
                    s_use[index].ex = extent * sec_x; s_use[index].ey = extent * sec_y;
                    /* Revalidate the model address lazily on the first visible
                     * tile. A near draw may have replaced it in the meantime. */
                    s_use[index].frame = s_frame; s_use[index].known = 0;
                }
                const float vx = e->r[0][0] * e->rx + e->my_x + e->rz_x;
                const float vy = e->r[1][0] * e->rx + e->my_y + e->rz_y;
                const float vz = e->r[2][0] * e->rx + e->my_z + e->rz_z;
                if (fabsf(vx) > vz * tan_x + s_use[index].ex || fabsf(vy) > vz * tan_y + s_use[index].ey) continue;
                if (e->hide->on && hidden(e->hide, e->rx, e->rz, s_bounds[index].top, s_bounds[index].around)) continue;
                by = e;
                break;
            }
            if (!by) continue;
            if (s_use[index].known != 1) {
                /* (decoded when first in view; asked again if there was no room) */
                const FtModel *m = s_use[index].known ? NULL : model_of(index, mem_r32(models + 4 * index));
                if (!m || m->nv > 256 || !m->nq) {
                    if (m) s_use[index].known = 2;
                    for (u32 k = 0; k < eyes; ++k) eye[k].gap = AC3_MIN(eye[k].gap, by->depth - (float)k * apart);
                    continue;
                }
                s_use[index].known = 1;
            }
            const float depth = by->depth, deepest = depth + apart;     /* (in either view: apart is the most they differ) */
            const u32 band = AC3_MIN((u32)((depth - pick_from) * band_scale), FT_VBANDS - 1u);
            const int slot = pick_slot(&pick, band);
            if (slot < 0) continue;
            s_cell[slot].x = (s16)tx;
            s_cell[slot].z = (s16)tz;
            s_cell[slot].model = (u16)index;
            if (deepest + FT_TILE_REACH > fade_from) s_vnext[slot] |= (u16)(far_vu_fade(deepest, farthest) << 11);
        }
    }
    }

    const u32 t_out = ft_cycles();
    u32 n_out = 0;
    {   /* VU1 draws them (gs_vu1_far.c): the frame's constants, the tiles far to near */
        const int lost = !again && pick.first_missing < FT_VBANDS;    /* (the fades are of another edge then: one picture's alone) */
        if (lost) {
            /* The nearest corner of any missing tile must already be
             * inside the coarse cover. Leave a nonzero blend interval. */
            farthest = AC3_MAX(nearest + 1.0f, pick_from + band_width * pick.first_missing - FT_TILE_REACH);
            fade_from = AC3_MAX(nearest, farthest - 6000.0f);
        }
        FarVuFrame *fr = &s_vframe[buf];
        fr->arena_bit = GROUND_ARENA << s_nbuf;
        for (u32 i = 0; i < 3; ++i) for (u32 j = 0; j < 3; ++j) fr->r[i][j] = r[i][j];
        fr->h = h; fr->squeeze = squeeze; fr->ofx = ofx; fr->ofy = ofy;
        fr->A = h * 65536.0f; fr->qmax = 131071.0f; fr->K1 = dqa * fog_k / 4096.0f; fr->K0 = dqb / 4096.0f;
        for (u32 c = 0; c < 3; ++c) fr->fc[c] = geom.far[c];
        fr->fog = 0;
        if (g_setting[SET_FAR_DETAIL]) {
            /* One fog with the mesh and the tiles in front: the game's fog
             * palettes lerp the texels towards the sky's ground band colour
             * by depth band; these tiles get the palette of the farthest band
             * (at the cut), so GS fog carries on from there to the mesh's
             * haze (far_mesh.c: linear over the bands' range, out to its
             * horizon) in the same colour. The PS1 colour cue (towards the
             * PS1's grey, on vertex colours: never the haze on texels) is off.
             * Each shared corner must have the same F, independent of the
             * quad's cue index or the current adaptive detail radius. */
            s32 bn, bf;
            fog_band_range(&bn, &bf);
            const float outer = (float)FT_CUT * FT_REACH;
            if ((float)bf > outer) bf = (s32)outer;
            if (bf <= bn) bf = bn + 1;
            const float b0 = (float)bn, binv = 1.0f / (float)(bf - bn);
            #define FT_MIX(d) ((d) <= b0 ? 0.0f : ((d) - b0) * binv >= 1.0f ? 1.0f : ((d) - b0) * binv)
            const float mc = FT_MIX((float)near_cut), keep = mc < 0.999f ? 1.0f / (1.0f - mc) : 0.0f;
            #undef FT_MIX
            fr->A = fr->qmax = 0.0f;
            fr->K1 = -4080.0f * binv * keep;
            fr->K0 = 4080.0f - fr->K1 * AC3_MAX(b0, (float)near_cut);
            /* (the haze ends before these tiles: they are all haze. Their palettes
             * say so too, but times the tiles' own colours: a dark band) */
            if (keep == 0.0f) fr->K0 = 0.0f;
            const u32 haze = mem_r32(mem_r32(mem_r32(G_WORLD) + 580) + 8);   /* (horizon_colours: as far_mesh.c) */
            fr->fogcol = haze & 0xFFFFFFu;
            fr->fog = 1;
        }
        fr->fade_from = fade_from; fr->farthest = farthest;
        for (u32 i = 0; i < s_nmat; ++i) { fr->mat_key[i] = s_mat_key[i]; fr->mat_op[i] = s_mat_op[i]; }
        fr->nmat = s_nmat;
        fr->tables = s_table;
        if (lost) for (u32 i = 0; i < pick.count; ++i) {
            const float rx = (float)((s_cell[i].x - 128) * FT_TILE + FT_TILE / 2 - camX), rz = (float)((s_cell[i].z - 128) * FT_TILE + FT_TILE / 2 - camZ);
            const float depth = r[2][0] * rx + r[2][1] * eye[0].ry + r[2][2] * rz;
            s_vnext[i] = (u16)((s_vnext[i] & FT_NONE) | (depth + FT_TILE_REACH > fade_from ? far_vu_fade(depth, farthest) << 11 : 0));
        }
        /* Every tile is written once, at its place, the nearest band first:
         * variation has room for so many, and the nearest get it. */
        const int varied = again ? 0 : tv_level();
        if (varied) { ++s_detail_frame; tail_begin(s_nbuf); }
        u32 end = NQ_MAX;
        static u16 at[FAR_VU_ORDERS];
        n_out = again ? s_pair.far_n : tile_places(pick.first_missing, at);
        if (again) eye[0].gap = s_pair.gap;
        for (u32 b = 0; b < (again ? 0 : pick.first_missing); ++b)
            for (u32 i = s_vband[b]; i != FT_NONE; i = s_vnext[i] & FT_NONE) {
                const s32 x = s_cell[i].x, z = s_cell[i].z;
                const FtModel *m = &s_model[s_cell[i].model];
                const u32 fade = s_vnext[i] >> 11;
                const u32 place = --at[far_vu_place(fade, m->table)];
                FarVuTile *dst = &s_vsorted[buf][place];
                tile_origin(&eye[0], x, z, dst->o);
                dst->local_mats = m->mat_over;
                dst->material_mask = m->mat_over ? 0 : m->material_mask;
                dst->packed = m->packed != 0;            /* (a place in the pool, into one bit) */
                dst->fade = (u8)fade;
                dst->verts = dst->packed ? (const void *)&s_packed[m->packed] : (const void *)&s_vpool[m->v0];
                dst->nv = m->nv; dst->radius = m->radius256; dst->top = m->top; dst->foot = m->foot; dst->table = m->table; dst->clip = 0;
                dst->quads = (const uint32_t *)s_vq[m->q0]; dst->nq = m->nq;
                st_verts += m->nv; st_quads += m->nq;
                if (varied) vary_detail(dst, m, x, z, s_nbuf, &end);
                if (eyes == 2) { FarVuTile *two = &s_vsorted[buf ^ 1u][place]; *two = *dst; tile_origin(&eye[1], x, z, two->o); }
            }
        if (varied) {
            s_nq_end = end & ~3u;
            const u32 detail = NQ_MAX - end, total = detail + s_nq;
            if (detail > g_detail_quad_peak) g_detail_quad_peak = detail;
            if (total > g_quad_peak) g_quad_peak = total;
            if (s_tail_dirty < NQ_MAX)
                display_far_range(&s_nquad[s_nbuf][s_tail_dirty], (NQ_MAX-s_tail_dirty) * sizeof s_nquad[0][0]);
            s_near_written[s_nbuf] = 0;
        }
        if (eyes == 2) {
            s_pair.far = !lost; s_pair.far_n = n_out; s_pair.gap = eye[1].gap;
            ++g_ground_two;
        }
        display_far_list(ot_entry, &s_owner[buf]);   /* (the mesh's) */
        const u32 base = (mem_r32(world + 16) + 4) & 0xFFFFFFu;
        const u32 slot = fr->fog && !(mem_r32(world) & 0x200u)
            ? detail_entry(mem_r32(world + 648), near_cut) : 4093;
        const u32 tile_entry = (base + 4 * slot) & 0xFFFFFFu;
        if (tile_entry != ot_entry) display_far_list(tile_entry, &s_owner[buf]);
        display_far_vu(base, tile_entry, fr, s_vsorted[buf], n_out);
    }
    /* (gap: a model without room needs coarse ground behind it) */
    /* A circular tile search ends sooner in view depth at the screen
     * corners. Keep the coarse mesh underneath that boundary at any roll. */
    const float safe_depth = (reach - FT_TILE_REACH) /
        sqrtf(1.0f + tan_x * tan_x + tan_y * tan_y);
    const int for_two = g_ground == GROUND_TWO && s_pair.far;
    const float gap = for_two ? AC3_MIN(eye[0].gap, eye[1].gap) : eye[0].gap;
    const float cover = AC3_MIN(safe_depth, AC3_MIN(fade_from, gap - FT_TILE_REACH));
    const u32 t_mesh = ft_cycles();   /* (the mesh is not the tiles' budget) */
    mesh.fog_k = fog_k; mesh.inner = cover - 2048.0f;
    FarEyeAt second;
    if (for_two) { memcpy(second.r, eye[1].r, sizeof second.r); second.x = eye[1].x; second.y = eye[1].y; second.z = eye[1].z; mesh.other = &second; }
    if (g_ground != GROUND_AGAIN || !far_mesh_again(ot_entry, &mesh)) {
        /* (its own after all: not where the list is that it still draws from) */
        if (g_ground == GROUND_AGAIN) { ground_arena_next(); mesh.arena = s_nbuf; }
        far_mesh(ot_entry, &mesh);
    }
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
            rt_log("far: tiles %u verts %u quads %u, out %u us\n", n_out, st_verts, st_quads, (ft_cycles() - t_out) / 295),
            rt_log("far: interval %u us; %u us, near %d far %d (x%d%%), fc %d %d %d, dq %d %d, h %d ofs %d %d\n",
                   s_last_interval / 295, (ft_cycles() - t_start) / 295,
                   (s32)nearest, (s32)farthest, (s32)(s_scale * 100), geom.far[0], geom.far[1], geom.far[2], (s32)dqa, (s32)dqb,
                   (s32)h, (s32)ofx, (s32)ofy);
    }
#endif
}

/* Builds the PC renderer's shoreline mesh upstream: nothing to do here. */
void water_shore(void) {}
