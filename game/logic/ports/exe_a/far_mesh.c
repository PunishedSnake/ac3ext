/*
 * ports/exe_a/far_mesh.c - the land past the detailed terrain, as far as the
 * eye goes (view distance option).
 *
 * Ace Combat 5 and Zero draw their far land as a coarse height field that
 * melts into the haze, not as more of the near tiles. This does the same
 * from the game's own map: every tile model (the grid's) is summed up
 * once per map into the heights of its four corners and its average colour
 * (its textures' texels, read through the renderer, times its quads'
 * colours, weighted by area), and every tile corner into the mean of the
 * tiles meeting there (level 1 of the grids, 264 x 264: outside the map the border's
 * tiles repeat every 8). The mesh's cells grow with distance: 1 tile out to
 * 2x the game's terrain cut, 2 to 6x, 4 to 12x, 8 beyond; each ring starts
 * a cell and a half under the next one in, so the seams leave no gaps.
 *
 * Baked per map, all of it within the first few frames: heights halfway
 * between each tile corner's nearest vertex and the highest in that quarter
 * of the tile (ridges and peaks still lift it), colours with TERRAIN
 * VARIETY's macro colour at each corner (as the tiles have it). Colours go
 * into the haze (the sky's ground band colour) as the terrain's fog bands
 * do (fog_table: with the view distance they start a quarter farther and
 * end at the mesh's horizon), linearly by view depth, and the last 15%
 * fades out with alpha into the sky; from a table made per frame.
 * VU1 projects and hazes it (runtime/src/vu/vu1_mesh.vsm): the EE hands
 * over the corners relative to the camera; without VU1 (a screen fade) the
 * EE projects on VU0 (macro mode) and hazes from the table, as before. The mesh starts under the detailed
 * tiles (the game's, and far_terrain.c's out to 1.75x/2x/2.5x), whose fades
 * blend them into it.
 *
 * It is drawn first in the world, behind everything, without the Z buffer:
 * rows are emitted far to near along the grid axis nearest the view
 * direction, which is the order the land overlaps itself in. Nothing in
 * guest memory changes.
 */
#include "ac3/tile_model.h"
#include "logic/port.h"
#include "logic/split.h"
#include "ac3/far_mesh.h"
#if defined(_EE) && defined(AC3_NATIVE_PS2)
#include "ac3/emotion_pool.h"
#endif
#include "logic/terrain_variety.h"
#include "logic/tile_sets.h"

#include "tile_pages.h"
#include <math.h>
#include <stdlib.h>
#include <malloc.h>

#define FM_TILE       2048
#define FM_CUT        28673
#define FM_MAX_VERTS  12288
#define FM_MAX_STRIPS 1536
#define FM_SPAN       320            /* columns a row can span (the coarsest ring's reach) */
#define FM_W          512
/* (a power of two: column -> slot is a mask) */

/* the renderer's texel lookup (runtime/src/gpu.c): RGB, bit 24 transparent */
u32 display_texel(u32 tpage, u32 clut, u32 u, u32 v);
void display_far_mesh(u32 ot_entry, const FarMeshVert *v, u32 nv, const u16 *strips, u32 nstrips);
void display_palette(u32 clut, u32 out[16]);
u32 display_index4(u32 tpage, u32 u, u32 v);

/* corners: (-x,-z) (+x,-z) (-x,+z) (+x,+z); edge: the same from the nearest
 * vertex alone; top, foot: the model's height extremes (y down) */
typedef struct { u32 addr; s16 corner[4], edge[4]; u32 rgb; s16 top, foot; u8 state, cliff; } FmModel;
static FmModel s_fm[MAP_TILES];
int g_land_topology = 1;
int g_land_recovery;
u32 g_land_lower, g_land_hidden;
s32 g_land_view[6];
u32 g_land_tick;
u32 g_land_special, g_land_fallback, g_land_full;
/* (topology telemetry, cumulative: whole land passes redone without
 * patches, cells left coarse by the patch budget, back faces of cliff
 * models left out, quads patched; EE cycles in far_mesh and its calls) */
u32 g_land_restarts, g_land_budget, g_land_culled, g_land_patch_quads, g_land_calls;
u32 g_land_ring_patches[4], g_land_ring_quads[4];
u64 g_land_cycles, g_land_patch_cycles;
static float s_height_bound;
static u32 s_fm_key[3];
/* the deepest the far land goes, y down from the map's ground level (the
 * waterline vertices sit at +16/+17); g_land_skirt: model vertices raised
 * to it, cumulative */
#define FM_UNDER 32
#define FM_STEEP 1024    /* a vertex this far off its tile's corner quad: faces instead */
u32 g_land_skirt, g_land_steep;
extern int g_land_rules;
/* The banks (g_land_banks; native_batch +256: as at 214310b), the walls of
 * Ghosts of the Past deeper in. Every patched cell that has nothing to show
 * from here is settled, not handed to a coarse quad that slopes from the rim
 * to the water and came and went as the last face turned away; tiles out of
 * view cost no budget; the budget is the whole idle arena and is kept for
 * the nearest cells (fl_plan); a bank's skirt is cut at the waterline, not
 * folded up to it; and the coarse land meets a patched tile where that
 * tile's own edge is. */
int g_land_banks = 1;

static inline u32 clampu8(s32 v) { return (u32)(v < 0 ? 0 : v > 255 ? 255 : v); }

/* quad_colour's palette: read again each tick (the game changes them) */
static u32 s_pal_clut;
static int s_pal_ok;
/* The mean colour of the terrain quad at p (its texels times its colours)
 * at 4 x 4 points, summed into qs; the points that show anything. None: the
 * quad is invisible. The canyon of Ghosts of the Past has 190 such faces,
 * a fifth of its walls (a palette all transparent): solid to the game, never
 * drawn, most of them lying on the visible face of the next tile. */
static u32 quad_colour(u32 p, u32 gouraud, float qs[3])
{
    const u32 uv0 = mem_r32(p + 20), uv1 = mem_r32(p + 24), uv23 = mem_r32(p + 28), rgbc = mem_r32(p + 32);
    u32 col[4] = { rgbc, rgbc, rgbc, rgbc };
    if (gouraud) for (u32 j = 0; j < 3; ++j) col[j + 1] = mem_r32(p + 36 + 4 * j);
    const int raw = (rgbc >> 24) & 1;
    const s32 u[4] = { (s32)(uv0 & 255), (s32)(uv1 & 255), (s32)(uv23 & 255), (s32)((uv23 >> 16) & 255) };
    const s32 v[4] = { (s32)((uv0 >> 8) & 255), (s32)((uv1 >> 8) & 255), (s32)((uv23 >> 8) & 255), (s32)((uv23 >> 24) & 255) };
    const u32 tpage = uv1 >> 16, clut = uv0 >> 16 | (tile_page_named(tpage) ? TILE_PALETTE : 0u);
    /* a 4-bit page: its palette read once (quads come in runs of one), the
     * texels as indices */
    static u32 pal[16];
    const int small = !((tpage >> 7) & 3);
    if (small && (s_pal_clut != clut || !s_pal_ok)) { display_palette(clut, pal); s_pal_clut = clut; s_pal_ok = 1; }
    float vc[3];
    for (u32 c = 0; c < 3; ++c) vc[c] = (float)((rgbc >> (8 * c)) & 255);
    u32 hits = 0;
    qs[0] = qs[1] = qs[2] = 0;
    for (s32 sy = 1; sy < 8; sy += 2)
        for (s32 sx = 1; sx < 8; sx += 2) {
            /* (the point's weights in 64ths, exact) */
            const s32 w0 = (8 - sx) * (8 - sy), w1 = sx * (8 - sy), w2 = (8 - sx) * sy, w3 = sx * sy;
            const u32 tu = (u32)(w0 * u[0] + w1 * u[1] + w2 * u[2] + w3 * u[3]) >> 6;
            const u32 tv = (u32)(w0 * v[0] + w1 * v[1] + w2 * v[2] + w3 * v[3]) >> 6;
            const u32 t = small ? pal[display_index4(tpage, tu, tv) & 15] : display_texel(tpage, clut, tu, tv);
            if (t >> 24) continue;
            for (u32 c = 0; c < 3; ++c) {
                float tc = (float)((t >> (8 * c)) & 255);
                if (!raw) {
                    if (gouraud)
                        vc[c] = (float)(w0 * (s32)((col[0] >> (8 * c)) & 255) + w1 * (s32)((col[1] >> (8 * c)) & 255) +
                                        w2 * (s32)((col[2] >> (8 * c)) & 255) + w3 * (s32)((col[3] >> (8 * c)) & 255)) * (1.0f / 64.0f);
                    tc = tc * vc[c] / 128.0f;
                    if (tc > 255.0f) tc = 255.0f;
                }
                qs[c] += tc;
            }
            ++hits;
        }
    return hits;
}

/* A tile model's corners and colour, from the guest model (as far_terrain.c
 * reads it). Returns 0 if it has nothing to show. */
static int summarize(FmModel *m, u32 addr)
{
    if (!tile_model_ok(addr)) return 0;
    const u32 stream = mem_r32(addr + 4);
    s32 nv = mem_r32s(stream);
    if (nv < 1) return 0;
    if (nv > 255) nv = 255;
    const u32 nverts = 3 * (((u32)nv + 2) / 3);
    static s16 vx[258], vy[258], vz[258];
    for (u32 g = 0; 3 * g < nverts; ++g) {
        const u32 at = stream + 4 + 20 * g;
        const u32 w0 = mem_r32(at), w1 = mem_r32(at + 4), w2 = mem_r32(at + 8);
        const u32 w3 = mem_r32(at + 12), w4 = mem_r32(at + 16);
        vx[3 * g] = (s16)w0; vy[3 * g] = (s16)(w0 >> 16); vz[3 * g] = (s16)w3;
        vx[3 * g + 1] = (s16)w1; vy[3 * g + 1] = (s16)(w1 >> 16); vz[3 * g + 1] = (s16)(w3 >> 16);
        vx[3 * g + 2] = (s16)w2; vy[3 * g + 2] = (s16)(w2 >> 16); vz[3 * g + 2] = (s16)w4;
    }
    /* colour: texels sampled over each quad, times its colour, by area */
    float sum[3] = { 0, 0, 0 }, weight = 0;
    static u8 seen[258];
    const int banks = g_land_banks && g_land_rules;
    memset(seen, !banks, sizeof seen);
    for (u32 gouraud = 0; gouraud < 2; ++gouraud) {
        const u32 list = mem_r32(addr + (gouraud ? 16 : 12)), stride = gouraud ? 48u : 36u;
        s32 n = mem_r32s(list);
        if (n > 4096) n = 4096;
        for (s32 i = 0; i < n; ++i) {
            const u32 p = list + 4 + stride * (u32)i;
            const u32 idx = mem_r32(p + 16);
            u32 k[4];
            int good = 1;
            for (u32 j = 0; j < 4; ++j) { k[j] = (idx >> (8 * j)) & 255u; if (k[j] >= nverts) good = 0; }
            if (!good) continue;
            const float ax = (float)(vx[k[3]] - vx[k[0]]), az = (float)(vz[k[3]] - vz[k[0]]);
            const float bx = (float)(vx[k[2]] - vx[k[1]]), bz = (float)(vz[k[2]] - vz[k[1]]);
            const float area = fabsf(ax * bz - az * bx) * 0.5f + 1.0f;
            float qs[3];
            const u32 hits = quad_colour(p, gouraud, qs);
            if (!hits) continue;
            for (u32 j = 0; j < 4; ++j) seen[k[j]] = 1;
            for (u32 c = 0; c < 3; ++c) sum[c] += qs[c] / (float)hits * area;
            weight += area;
        }
    }
    /* (g_land_banks) the heights from what shows, not from the solid but
     * invisible faces: only the vertices a visible face uses count */
    if (banks) {
        s32 kept = 0;
        for (s32 i = 0; i < nv; ++i) if (seen[i]) { vx[kept] = vx[i]; vy[kept] = vy[i]; vz[kept++] = vz[i]; }
        nv = kept;
        if (!nv) return 0;
    }
    /* (g_land_rules) Nothing of the far land below the ground level. Some
     * maps' banks carry skirts far under the waterline (Ghosts of the Past:
     * canyon walls from y -2944 down to +4096, the water at +16). Drawn
     * without depth after the sky, the far land's corners there (halfway
     * between such a skirt and the rim: +576..+2056) hung below the
     * horizon over the water as grey wedges, and its patches as walls
     * standing in it. The sea's surface hides them: clamp to it. */
    s32 deep = 0, shown = 0;
    if (g_land_rules)
        for (s32 i = 0; i < nv; ++i) {
            if (vy[i] <= FM_UNDER) { ++shown; continue; }
            if (vy[i] > FM_UNDER + 256) ++deep;
            vy[i] = FM_UNDER; ++g_land_skirt;
        }
    /* (g_land_banks) All of it under the water (the level tiles at +4096
     * between the canyon's walls): nothing to show. Raised to the waterline
     * they drew pale squares of land on the river. */
    if (g_land_banks && g_land_rules && !shown) return 0;
    m->cliff = 0;
    /* A tall face with two depths at one planar point cannot be
     * expressed by the shared height field. Look only at real vertices. */
    if (g_land_topology) {
        for (s32 i = 0; i < nv && !m->cliff; ++i)
            for (s32 j = 0; j < i; ++j)
                if (vx[i] == vx[j] && vz[i] == vz[j] &&
                    (vy[i] - vy[j] > 512 || vy[j] - vy[i] > 512)) {
                    m->cliff = 1;
                    break;
                }
    }
    /* corners: halfway between the nearest vertex's height and the highest
     * in the tile's quarter at that corner (y is down: the least y), so a
     * ridge or peak inside the tile still lifts the coarse mesh (from the
     * nearest vertex alone, mountains far off came out as low swells) */
    for (u32 c = 0; c < 4; ++c) {
        const s32 cx = (c & 1) ? FM_TILE / 2 : -FM_TILE / 2, cz = (c & 2) ? FM_TILE / 2 : -FM_TILE / 2;
        u32 best = 0xFFFFFFFFu;
        s32 y = 0, top = 0x7FFF;
        for (u32 i = 0; i < (u32)nv; ++i) {
            const s32 dx = vx[i] - cx, dz = vz[i] - cz;
            const u32 d = (u32)dx * dx + (u32)dz * dz;
            if (d < best || (m->cliff && d == best && vy[i] > y)) { best = d; y = vy[i]; }
            if ((vx[i] >= 0) == (cx > 0) && (vz[i] >= 0) == (cz > 0) && vy[i] < top) top = vy[i];
        }
        m->corner[c] = (s16)(m->cliff || top == 0x7FFF ? y : (y + top) / 2);
        m->edge[c] = (s16)y;
        const float height = fabsf((float)m->corner[c]);
        if (height > s_height_bound) s_height_bound = height;
    }
    /* (g_land_rules, with topology) A bank too steep for the corners: no
     * vertical pair, but its vertices stand far off the quad the corners
     * make (the canyon walls of Ghosts of the Past: a face from the rim to
     * the waterline inside one tile). Its faces, not a slope across it. */
    if (g_land_topology && g_land_rules && !m->cliff) {
        s32 worst = 0;
        for (s32 i = 0; i < nv; ++i) {
            const float fx = ((float)vx[i] + FM_TILE / 2) / FM_TILE, fz = ((float)vz[i] + FM_TILE / 2) / FM_TILE;
            const float y = (1 - fz) * ((1 - fx) * m->corner[0] + fx * m->corner[1]) + fz * ((1 - fx) * m->corner[2] + fx * m->corner[3]);
            const s32 off = (s32)fabsf((float)vy[i] - y);
            if (off > worst) worst = off;
        }
        /* (and one standing on a deep skirt, however low: a quay, a sill at
         * a canyon's end. Four corners at the skirt's edge say nothing of it.) */
        if (worst > FM_STEEP || (g_land_banks && deep)) { m->cliff = 1; ++g_land_steep; }
    }
    if (m->cliff) for (s32 i = 0; i < nv; ++i) {
        const float h = fabsf((float)vy[i]);
        if (h > s_height_bound) s_height_bound = h;
    }
    m->top = 0x7FFF; m->foot = -0x8000;
    for (s32 i = 0; i < nv; ++i) { if (vy[i] < m->top) m->top = vy[i]; if (vy[i] > m->foot) m->foot = vy[i]; }
    if (weight <= 0) return 0;
    m->rgb = clampu8((s32)(sum[0] / weight)) | clampu8((s32)(sum[1] / weight)) << 8 | clampu8((s32)(sum[2] / weight)) << 16;
    return 1;
}

static inline s32 border(s32 index)
{
    if ((u32)index < 256u) return index;
    return index < 0 ? (index & 7) : ((index & 7) | 248);
}
static s32 floor_div(s32 a, s32 b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }

static inline u32 fm_cycles(void)
{
#if defined(_EE)
    u32 c;
    __asm__ volatile("mfc0 %0, $9" : "=r"(c));
    return c;
#elif defined(FM_HOST_CYCLES)
    extern u32 host_cycles(void);   /* (host tests: a clock that moves) */
    return host_cycles();
#else
    return 0;
#endif
}

static u32 s_grid, s_models, s_new_left, s_st_proj;
static u8 s_map_used[MAP_TILES];
static u16 s_index[256][256];          /* the map grid's tile models (read once per map) */

/* the tile at map position (tx, tz) (0..255 inside the map, the border's
 * tiles repeat outside), summed up on first use (a few a frame: the first
 * frames on a map show what is ready). *ready: 0 if not summed up yet. */
/* (test builds: where a frame's far land time goes while the bake is
 * pending: models summed up, corners baked, bake steps) */
static u32 s_ph_sum, s_ph_nsum, s_ph_corner, s_ph_ncorner, s_ph_step;
static inline const FmModel *tile(s32 tx, s32 tz, int *ready)
{
    tx = border(tx); tz = border(tz);
    const u32 index = s_index[tz][tx];
    if (!index) return NULL;
    FmModel *m = &s_fm[index];
    if (__builtin_expect(!m->state, 0)) {
        if (!s_new_left) { *ready = 0; return NULL; }
        --s_new_left;
        m->addr = mem_r32(s_models + 4 * index);
        const u32 t = fm_cycles();
        m->state = summarize(m, m->addr) ? 1 : 2;
        s_ph_sum += fm_cycles() - t; ++s_ph_nsum;
    }
    return m->state == 1 ? m : NULL;
}

/* The mesh's vertices, one per tile corner, worked out once per map: the
 * mean height and colour of the tiles meeting there. Outside the map the
 * border's tiles repeat every 8, so corners there fold onto 8 extra rows
 * and columns (264 x 264). */
typedef struct { s16 y; u8 state; u8 pad; u32 rgb; } FmCorner;   /* state: 0 not yet, 1 land, 2 none */
#define FM_CG 264

/* The grids of the land on VU1 (below: 'the far land on VU1'): per level
 * (1, 2, 4, 8 tiles a cell) and vertex, the height | the coarser level's
 * height there << 16 (s16 each), the colour | a state byte << 24 (level 1's
 * is the corner's: 0 not baked yet, 1 land, 2 none; other levels' 1 land,
 * 2 none), and the coarser level's colour there. Level 1 is where the
 * corners are kept. Rows padded to 4. */
#define FL_N 93056          /* 264^2 + 132^2 + 68^2 + 36^2, + 16 */
static const u32 k_fl_dim[4] = { 264, 132, 68, 36 }, k_fl_off[4] = { 0, 69696, 87120, 91744 };
static uint32_t s_fl_h[FL_N] __attribute__((aligned(16)));
static uint32_t s_fl_c[FL_N] __attribute__((aligned(16)));
static uint32_t s_fl_cc[FL_N] __attribute__((aligned(16)));
/* levels 2, 4 and 8 again, transposed (z along memory): rows that run
 * along z are read in place too (level 1's are copied) */
#define FLT_N 23360
static const u32 k_flt_off[4] = { 0, 0, 17424, 22048 };
static uint32_t s_flt_h[FLT_N] __attribute__((aligned(16)));
static uint32_t s_flt_c[FLT_N] __attribute__((aligned(16)));
static uint32_t s_flt_cc[FLT_N] __attribute__((aligned(16)));
static inline s32 corner_key(s32 g) { return (u32)g <= 256u ? g : g < 0 ? (g & 7) : 256 + (g & 7); }
static u32 s_corner_new;

/* (the baking out of line: in corner() it made every lookup save and
 * restore sixteen registers) */
static __attribute__((noinline)) FmCorner corner_bake(u32 at, s32 kx, s32 kz);
static inline FmCorner corner(s32 gx, s32 gz)
{
    const u32 at = (u32)corner_key(gz) * FM_CG + (u32)corner_key(gx);
    const u32 w = s_fl_c[at];
    if (__builtin_expect(w >> 24 != 0, 1)) return (FmCorner){ (s16)s_fl_h[at], (u8)(w >> 24), 0, w & 0xFFFFFFu };
    return corner_bake(at, corner_key(gx), corner_key(gz));
}
static FmCorner corner_bake_(u32 at, s32 kx, s32 kz);
static FmCorner corner_bake(u32 at, s32 kx, s32 kz)
{
    const u32 t = fm_cycles(), sum = s_ph_sum;
    const FmCorner c = corner_bake_(at, kx, kz);
    s_ph_corner += fm_cycles() - t - (s_ph_sum - sum); ++s_ph_ncorner;
    return c;
}
static FmCorner corner_bake_(u32 at, s32 kx, s32 kz)
{
    FmCorner cv = { 0, 0, 0, 0 }, *c = &cv;
    if (!s_corner_new) return cv;
    --s_corner_new;
    s32 h = 0, n = 0, c0 = 0, c1 = 0, c2 = 0;
    /* In Y-down space two adjacent flat tiles at the lowest elevation
     * constrain a bank edge. A diagonal pair alone supplies no edge. */
    s32 low = -32769, high = 32768;
    u32 flats = 0;
    int ready = 1, bank = 0;
    const FmModel *around[4];
    for (u32 k = 0; k < 4; ++k) {
        around[k] = tile(kx - 1 + (s32)(k & 1), kz - 1 + (s32)(k >> 1), &ready);
        if (around[k] && around[k]->cliff && g_land_banks && g_land_rules) bank = 1;
    }
    for (u32 k = 0; k < 4; ++k) {
        const FmModel *m = around[k];
        if (!m) continue;
        if (g_land_recovery & 1) {
            const s32 y = m->corner[3-k];
            if (y < high) high = y;
            if (y > low) { low = y; flats = 0; }
            if (y == low && !m->cliff && m->corner[0] == y && m->corner[1] == y &&
                m->corner[2] == y && m->corner[3] == y) flats |= 1u << k;
        }
        /* this corner of that tile: the one facing (gx, gz). Beside a tile
         * drawn from its own faces, the vertex itself: lifted halfway to the
         * quarter's highest the land stood off the wall's rim. */
        h += bank ? m->edge[3 - k] : m->corner[3 - k];
        c0 += (s32)(m->rgb & 255); c1 += (s32)((m->rgb >> 8) & 255); c2 += (s32)((m->rgb >> 16) & 255);
        ++n;
    }
    if (!ready) return cv;   /* (a tile still to sum up: again later) */
    if (!n) { c->state = 2; s_fl_c[at] = 2u << 24; return cv; }
    c->y = (s16)(h / n);
    if (low - high > 512 && ((flats & (flats >> 2)) || (flats & (flats >> 1) & 5u))) {
        c->y = (s16)low;
        ++g_land_lower;
    }
    c0 /= n; c1 /= n; c2 /= n;
    if (tv_level()) {   /* TERRAIN VARIETY: the tiles' macro colour at this corner, as they have it */
        s32 fv[3];
        tv_factor(kx * 2048, kz * 2048, fv);
        c0 = c0 * fv[0] >> 8; c1 = c1 * fv[1] >> 8; c2 = c2 * fv[2] >> 8;
    }
    c->rgb = clampu8(c0) | clampu8(c1) << 8 | clampu8(c2) << 16;
    c->state = 1;
    s_fl_h[at] = (u32)(u16)c->y;
    s_fl_c[at] = c->rgb | 1u << 24;
    return cv;
}

static FarMeshVert s_verts[2][FM_MAX_VERTS] __attribute__((aligned(64)));
static u16 s_strips[2][FM_MAX_STRIPS];

/* a projected grid vertex of the current edge rows */
typedef struct { s32 x16, y16; u32 rgba; u8 ok; float rx, ry, rz; } FmPoint;   /* (VU1: rx, ry, rz and the colour in rgba) */

/* VU1 projects and hazes the mesh (runtime/src/vu/vu1_mesh.vsm) when the
 * renderer can: the EE only finds the land's corners. 0: the EE does it all,
 * as before. */
#ifndef FAR_MESH_VU
#define FAR_MESH_VU 1
#endif
int g_far_mesh_vu = FAR_MESH_VU;
static int s_vu;
int display_far_mesh_vu_ok(void);
void display_far_mesh_frame(u32 ot_entry, const FarMeshFrame *f);
void display_far_land(u32 ot_entry, const FarLandStrip *s, u32 n);

typedef struct {
    float r[3][3], h, ofx, ofy, squeeze;
    float ry;                       /* the map's ground level relative to the camera */
    s32 cam_x, cam_z;
    float dqa, dqb, fog_k;
    s32 fc[3];                      /* geom.far */
    float fog0, fog1, alpha0;       /* horizon fog from fog0 to fog1, alpha fade from alpha0 (view depth) */
    float band0, band_inv;          /* the terrain's fog bands: from band0, 1 / their length */
    float fog_inv, alpha_inv, fc8[3];
    u32 fc8i[3];
    float sun[3], tint[3];          /* aerial perspective toward the sun (FarMeshFrame) */
} FmFrame;

/* ---- aerial perspective toward the sun (Re-Sublimation) ----
 * After Hoffman & Preetham (GDC 2002): in-scattering is strongest looking
 * toward the sun, so the far land's haze turns warmer and brighter there:
 * per vertex, haze += (warm - haze) x cos^2 (angle to the sun) x the haze
 * amount, warm being the haze moved 80% of the way to the sun's colour.
 * effects_draw.c hands over the sun each frame (sun_flare's record). */
#ifdef NO_AERIAL_SUN
int g_aerial_sun = 0;   /* (test builds: A/B) */
#else
int g_aerial_sun = 1;                 /* (0: one haze colour everywhere, as before) */
#endif
static s32 s_sun_dir[3], s_sun_rgb, s_sun_ok;
void far_mesh_sun(s32 dx, s32 dy, s32 dz, u32 rgb, int ok)
{
    s_sun_dir[0] = dx; s_sun_dir[1] = dy; s_sun_dir[2] = dz;
    s_sun_rgb = (s32)rgb;
    s_sun_ok = ok;
}
static void sun_frame(FmFrame *f)
{
    for (u32 c = 0; c < 3; ++c) f->sun[c] = f->tint[c] = 0.0f;
    if (!g_aerial_sun || !s_sun_ok) return;
    const float x = (float)s_sun_dir[0], y = (float)s_sun_dir[1], z = (float)s_sun_dir[2];
    const float len = sqrtf(x * x + y * y + z * z);
    if (len <= 0.0f) return;
    f->sun[0] = x / len; f->sun[1] = y / len; f->sun[2] = z / len;
    const u32 sc = s_sun_rgb ? (u32)s_sun_rgb : 0xC8F0FFu;   /* (no colour: a warm white) */
    for (u32 c = 0; c < 3; ++c) {
        const float hz = (float)f->fc8i[c], sun = (float)((sc >> (8 * c)) & 255u);
        f->tint[c] = (sun - hz) * 0.8f;
    }
}

/* Colour mix (into the far colour, 0..256) and alpha by view depth, for
 * the frame: the game's depth cue and the horizon fog both depend on depth
 * alone, so a table replaces their arithmetic per vertex. */
#define FM_LUT 256
static u16 s_lut_mix[FM_LUT];
static u8 s_lut_alpha[FM_LUT];
static float s_lut_k, s_lut_z0;
static void lut_build(const FmFrame *f, float z0, float z1)
{
    s_lut_z0 = z0; s_lut_k = (float)(FM_LUT - 1) / (z1 - z0);
    for (u32 i = 0; i < FM_LUT; ++i) {
        const float vz = z0 + (float)i / s_lut_k;
        float q = f->h * 65536.0f / vz;
        if (q > 131071.0f) q = 131071.0f;
        (void)q;
        /* the terrain's fog bands (fog_table, moved out with the view
         * distance): linear from their start to their end, as the 16
         * palettes step it on the tiles in front */
        float mix = (vz - f->band0) * f->band_inv;
        mix = mix < 0.0f ? 0.0f : mix > 1.0f ? 1.0f : mix;
        s_lut_mix[i] = (u16)(mix * 256.0f + 0.5f);
        float a = (vz - f->alpha0) * f->alpha_inv;
        a = a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
        s_lut_alpha[i] = (u8)(s32)(128.0f * (1.0f - a * a * (3.0f - 2.0f * a)) + 0.5f);
    }
}

#ifdef _EE
/* VU0 (macro mode) constants for the frame: rotation columns vf4..vf6,
 * (h, 0, 0, 0) vf8, (squeeze, 1, 1, 1) vf9, (ofx, ofy, 0, 0) vf10 */
static void vu0_frame(const FmFrame *f)
{
    static float c[7][4] __attribute__((aligned(16)));
    for (u32 j = 0; j < 3; ++j) { c[j][0] = f->r[0][j]; c[j][1] = f->r[1][j]; c[j][2] = f->r[2][j]; c[j][3] = 0; }
    c[4][0] = f->h; c[4][1] = c[4][2] = c[4][3] = 0;
    c[5][0] = f->squeeze; c[5][1] = c[5][2] = c[5][3] = 1.0f;
    c[6][0] = f->ofx; c[6][1] = f->ofy; c[6][2] = c[6][3] = 0;
    __asm__ volatile(
        "lqc2 $vf4, 0x00(%0)\n" "lqc2 $vf5, 0x10(%0)\n" "lqc2 $vf6, 0x20(%0)\n"
        "lqc2 $vf8, 0x40(%0)\n" "lqc2 $vf9, 0x50(%0)\n" "lqc2 $vf10, 0x60(%0)\n"
        : : "r"(c) : "memory");
}
#endif

/* ---- the rings morph into the next one out (Re-Sublimation) ----
 * After CDLOD (Strugar 2009): toward a ring's outer edge each vertex moves,
 * height and colour, onto the surface of the next ring's coarser cells
 * (bilinear between that grid's corners), reaching it a cell before the
 * edge; so where the coarser ring takes over, the shape is already its own
 * and the change of cell size no longer pops. Per ring: where the morph
 * starts and its inverse length (view depth), and the coarser step (0: the
 * outermost ring, no morph). */
#ifdef NO_RING_MORPH
int g_ring_morph = 0;   /* (test builds: A/B) */
#else
int g_ring_morph = 1;   /* (0: rings switch cell size outright, as before) */
#endif
static float s_morph0, s_morph_inv, s_morph_inv2;
static s32 s_morph_step2;   /* (a power of two) */

/* the coarser cell last met, its four corners as floats (y, r, g, b): a
 * row's vertices come in runs that share one */
static float s_cc[4][4] __attribute__((aligned(16)));
static s32 s_cc_x = 0x7FFFFFFF, s_cc_z, s_cc_s2;
static u32 s_st_morph, s_st_cc;

static inline int fl_mixed(s32 x, s32 z, s32 step);
static int fl_fixed(s32 gx, s32 gz, s32 s2);

/* the morphed height and colour of corner (gx, gz) at view depth vz */
static void morph(s32 gx, s32 gz, float vz, const FmCorner *cr, float *y, u32 *rgb)
{
    *y = (float)cr->y; *rgb = cr->rgb;
    const s32 s2 = s_morph_step2;
    if (!s2 || vz <= s_morph0) return;
    float t = (vz - s_morph0) * s_morph_inv;
    if (t > 1.0f) t = 1.0f;
    const s32 x0 = gx & -s2, z0 = gz & -s2;   /* (the coarser cell's corner; indices can be < 0) */
    if (x0 == gx && z0 == gz) return;   /* (a vertex of the coarser grid too) */
    if (g_land_topology && fl_fixed(gx, gz, s2)) return;
    if (x0 != s_cc_x || z0 != s_cc_z || s2 != s_cc_s2) {
        const FmCorner c[4] = { corner(x0, z0), corner(x0 + s2, z0), corner(x0, z0 + s2), corner(x0 + s2, z0 + s2) };
        if (c[0].state != 1 || c[1].state != 1 || c[2].state != 1 || c[3].state != 1) return;   /* (not kept: may be ready later) */
        for (u32 k = 0; k < 4; ++k) {
            s_cc[k][0] = (float)c[k].y;
            for (u32 ch = 0; ch < 3; ++ch) s_cc[k][1 + ch] = (float)((c[k].rgb >> (8 * ch)) & 255u);
        }
        s_cc_x = x0; s_cc_z = z0; s_cc_s2 = s2; ++s_st_cc;
    }
    ++s_st_morph;
    const float fx = (float)(gx - x0) * s_morph_inv2, fz = (float)(gz - z0) * s_morph_inv2;
    static float in[3][4] __attribute__((aligned(16)));
    static s32 out[2][4] __attribute__((aligned(16)));
    in[0][0] = (1.0f - fx) * (1.0f - fz); in[0][1] = fx * (1.0f - fz); in[0][2] = (1.0f - fx) * fz; in[0][3] = fx * fz;
    in[1][0] = (float)cr->y;
    for (u32 ch = 0; ch < 3; ++ch) in[1][1 + ch] = (float)((cr->rgb >> (8 * ch)) & 255u);
    in[2][0] = t; in[2][1] = 0.5f;
#ifdef _EE
    /* VU0: the four corners weighted (one matrix by vector), then toward
     * them from this vertex by t; the colour rounded */
    __asm__ volatile(
        "lqc2         $vf11, 0x00(%0)\n" "lqc2 $vf12, 0x10(%0)\n" "lqc2 $vf13, 0x20(%0)\n" "lqc2 $vf14, 0x30(%0)\n"
        "lqc2         $vf15, 0x00(%1)\n" "lqc2 $vf16, 0x10(%1)\n" "lqc2 $vf17, 0x20(%1)\n"
        "vmulax.xyzw  $ACC, $vf11, $vf15x\n"
        "vmadday.xyzw $ACC, $vf12, $vf15y\n"
        "vmaddaz.xyzw $ACC, $vf13, $vf15z\n"
        "vmaddw.xyzw  $vf18, $vf14, $vf15w\n"    /* the coarser surface here */
        "vsub.xyzw    $vf18, $vf18, $vf16\n"
        "vmulx.xyzw   $vf18, $vf18, $vf17x\n"
        "vadd.xyzw    $vf18, $vf18, $vf16\n"     /* morphed: y, r, g, b */
        "vaddy.yzw    $vf19, $vf18, $vf17y\n"
        "vftoi0.yzw   $vf19, $vf19\n"
        "sqc2         $vf18, 0x00(%2)\n"
        "sqc2         $vf19, 0x10(%2)\n"
        : : "r"(s_cc), "r"(in), "r"(out) : "memory");
    *y = ((const float *)out[0])[0];
    *rgb = (u32)out[1][1] | (u32)out[1][2] << 8 | (u32)out[1][3] << 16 | (cr->rgb & 0xFF000000u);
#else
    float o[4];
    for (u32 c = 0; c < 4; ++c) {
        const float vc = s_cc[0][c] * in[0][0] + s_cc[1][c] * in[0][1] + s_cc[2][c] * in[0][2] + s_cc[3][c] * in[0][3];
        o[c] = in[1][c] + (vc - in[1][c]) * t;
    }
    (void)out;
    *y = o[0];
    *rgb = (u32)(s32)(o[1] + 0.5f) | (u32)(s32)(o[2] + 0.5f) << 8 | (u32)(s32)(o[3] + 0.5f) << 16 | (cr->rgb & 0xFF000000u);
#endif
}

static void project(const FmFrame *f, s32 gx, s32 gz, s32 step, FmPoint *out)
{
    (void)step;
    ++s_st_proj;
    out->ok = 0;
    const FmCorner crv = corner(gx, gz), *cr = &crv;
    if (cr->state != 1) return;
    static float rel[4] __attribute__((aligned(16)));
    rel[0] = (float)((gx - 128) * FM_TILE - f->cam_x);
    rel[1] = f->ry + (float)cr->y;
    rel[2] = (float)((gz - 128) * FM_TILE - f->cam_z);
    u32 mrgb = cr->rgb;
    if (s_morph_step2) {   /* (the ring's outer part: toward the next ring's surface) */
        float my;
        morph(gx, gz, f->r[2][0] * rel[0] + f->r[2][1] * rel[1] + f->r[2][2] * rel[2], cr, &my, &mrgb);
        rel[1] = f->ry + my;
    }
    if (s_vu) {   /* (VU1 does the rest; only what is behind the eye is dropped here) */
        if (f->r[2][0] * rel[0] + f->r[2][1] * rel[1] + f->r[2][2] * rel[2] < 256.0f) return;
        out->rx = rel[0]; out->ry = rel[1]; out->rz = rel[2];
        out->rgba = mrgb;
        out->ok = 1;
        return;
    }
    float vz, sx, sy;
#ifdef _EE
    static float o[8] __attribute__((aligned(16)));
    __asm__ volatile(
        "lqc2        $vf1, 0(%0)\n"
        "vmulax.xyz  $ACC, $vf4, $vf1\n"
        "vmadday.xyz $ACC, $vf5, $vf1\n"
        "vmaddz.xyz  $vf2, $vf6, $vf1\n"          /* view position */
        "vdiv        $Q, $vf8x, $vf2z\n"
        "vwaitq\n"
        "vmulq.xy    $vf3, $vf2, $Q\n"
        "vmul.xy     $vf3, $vf3, $vf9\n"
        "vadd.xy     $vf3, $vf3, $vf10\n"         /* screen position */
        "sqc2        $vf2, 0(%1)\n"
        "sqc2        $vf3, 16(%1)\n"
        : : "r"(rel), "r"(o) : "memory");
    vz = o[2]; sx = o[4]; sy = o[5];
#else
    const float vx = f->r[0][0] * rel[0] + f->r[0][1] * rel[1] + f->r[0][2] * rel[2];
    const float vy = f->r[1][0] * rel[0] + f->r[1][1] * rel[1] + f->r[1][2] * rel[2];
    vz = f->r[2][0] * rel[0] + f->r[2][1] * rel[1] + f->r[2][2] * rel[2];
    const float k = vz > 1.0f ? f->h / vz : 0.0f;
    sx = f->ofx + vx * k * f->squeeze; sy = f->ofy + vy * k;
#endif
    if (vz < 256.0f) return;
    if (sx < -1500.0f || sx > 1500.0f || sy < -1500.0f || sy > 1500.0f) return;
    out->x16 = (s32)(sx * 16.0f);
    out->y16 = (s32)(sy * 16.0f);
    s32 li = (s32)((vz - s_lut_z0) * s_lut_k);
    li = li < 0 ? 0 : li >= FM_LUT ? FM_LUT - 1 : li;
    const u32 m = s_lut_mix[li], im = 256u - m;
    const u32 rgb = mrgb;
    s32 hz[3] = { (s32)f->fc8i[0], (s32)f->fc8i[1], (s32)f->fc8i[2] };
    if (f->tint[0] != 0.0f || f->tint[1] != 0.0f || f->tint[2] != 0.0f) {   /* (toward the sun: aerial perspective) */
        float cs = (f->sun[0] * rel[0] + f->sun[1] * rel[1] + f->sun[2] * rel[2]) / vz;
        if (cs > 0.0f) {
            cs *= cs;
            for (u32 c = 0; c < 3; ++c) hz[c] += (s32)(f->tint[c] * cs);
        }
    }
    const u32 r = ((rgb & 255u) * im + (u32)hz[0] * m) >> 8;
    const u32 g = (((rgb >> 8) & 255u) * im + (u32)hz[1] * m) >> 8;
    const u32 b = (((rgb >> 16) & 255u) * im + (u32)hz[2] * m) >> 8;
    out->rgba = r | g << 8 | b << 16 | (u32)s_lut_alpha[li] << 24;
    out->ok = 1;
}

/* ---- the far land on VU1 from baked grids (Re-Sublimation) ----
 * The mesh's vertices for each ring's cell size (level 1, 2, 4, 8 tiles),
 * baked once per map: height, colour, and where the ring morph takes them
 * (the coarser level's surface there, as morph() works it out). A strip is
 * then two grid rows that the renderer's DMA reads in place (REF tags) and
 * VU1 places, morphs, projects and hazes (vu1_land.vsm): the EE only picks
 * the rows' runs of cells, as before. Rows the grids cannot give as they
 * lie (across the map's edge, or across memory when the rows run along x)
 * are copied into a per-frame scratch area first. Corners bake a few rows a
 * frame after a map loads; until then the mesh is built as before. */
#ifndef FAR_LAND
#define FAR_LAND 1
#endif
int g_far_land = FAR_LAND;   /* (0: the EE builds every vertex, as before) */
static u32 s_fl_stage;      /* corner rows baked, then grid rows filled: FL_DONE when ready */
static u32 s_fl_ticks;      /* spent on this map's bake */
static u32 s_fl_col;        /* (the corner row in progress: its next column) */
#define FL_DONE (FM_CG + 264 + 132 + 68 + 36)
/* each level's land flags as bits, by rows along x and (transposed) along
 * z: a row's runs of land cells come from a few word operations */
static const u32 k_fl_row0[4] = { 0, 264, 396, 464 };
static u64 s_fl_bx[500][6], s_fl_bz[500][6];
/* Parallel masks identify runs that must retain source connectivity.
 * Layout matches both orientations of the coverage grid. */
static u64 s_mix_x[500][6], s_mix_z[500][6];
static inline int fl_mixed(s32 x, s32 z, s32 step)
{
    int have = 0, gap = 0;
    for (s32 j = 0; j < step; ++j) {
        const u16 *row = s_index[border(z+j)];
        for (s32 i = 0; i < step; ++i) {
            const u32 id = row[border(x+i)];
            if (!id || s_fm[id].state == 2) gap = 1;
            else if (s_fm[id].cliff) return 1;
            else have = 1;
            if (have && gap) return 1;
        }
    }
    return 0;
}
/* vertex (gx, gz) must keep its own height: one of the coarser cells (step
 * s2) it belongs to is drawn from its tiles, which do not morph. Only the
 * cell to its lower right was asked: along a patched cell's far edges the
 * neighbour's vertices sank away from it as the ring's edge drew near. */
static int fl_fixed(s32 gx, s32 gz, s32 s2)
{
    const s32 x0 = gx & -s2, z0 = gz & -s2;
    if (fl_mixed(x0, z0, s2)) return 1;
    if (!g_land_banks || !g_land_rules) return 0;
    if (gx == x0 && fl_mixed(x0 - s2, z0, s2)) return 1;
    return gz == z0 && fl_mixed(x0, z0 - s2, s2);
}
static u32 s_budget_tick, s_budget_world;
static u32 s_fl_faces_next, s_fill_kept[4];
/* the part of the map baked first, round the camera (tiles; multiples of 8):
 * see fl_build_step */
static struct { s32 x0, x1, z0, z1, cx, cz; u32 stage, li, row, ready; } s_fl_win;
static void fl_reset(void) { memset(&s_fl_win, 0, sizeof s_fl_win); s_fill_kept[3] = ~0u; s_fl_faces_next = 0; s_budget_world = 0; s_fl_ticks = 0; s_fl_stage = 0; s_fl_col = 0; memset(s_mix_x,0,sizeof s_mix_x); memset(s_mix_z,0,sizeof s_mix_z); memset(s_fl_bx, 0, sizeof s_fl_bx); memset(s_fl_bz, 0, sizeof s_fl_bz); }

/* vertex (gx, gz) of level L (multiples of L, any position: the border
 * repeats) as the grids keep it; 0 if no land there */
static int fl_vertex(s32 gx, s32 gz, s32 L, int fixed, uint32_t *h, uint32_t *c, uint32_t *cc)
{
    const FmCorner crv = corner(gx, gz), *cr = &crv;
    if (cr->state != 1) { *h = *c = *cc = 0; return 0; }
    s32 cy = cr->y;
    u32 crgb = cr->rgb & 0xFFFFFFu;
    if (L < 8) {   /* (the outermost ring does not morph) */
        const s32 s2 = 2 * L, x0 = gx & -s2, z0 = gz & -s2;
        if ((x0 != gx || z0 != gz) && (!g_land_topology || !(fixed < 0 ? fl_fixed(gx, gz, s2) : fixed))) {
            const FmCorner k[4] = { corner(x0, z0), corner(x0 + s2, z0), corner(x0, z0 + s2), corner(x0 + s2, z0 + s2) };
            if (k[0].state == 1 && k[1].state == 1 && k[2].state == 1 && k[3].state == 1) {
                const float fx = (float)(gx - x0) / (float)s2, fz = (float)(gz - z0) / (float)s2;
                const float w[4] = { (1.0f - fx) * (1.0f - fz), fx * (1.0f - fz), (1.0f - fx) * fz, fx * fz };
                float yc = 0.0f, v[3] = { 0.0f, 0.0f, 0.0f };
                for (u32 i = 0; i < 4; ++i) {
                    yc += (float)k[i].y * w[i];
                    for (u32 ch = 0; ch < 3; ++ch) v[ch] += (float)((k[i].rgb >> (8 * ch)) & 255u) * w[i];
                }
                cy = (s32)floorf(yc + 0.5f);
                crgb = 0;
                for (u32 ch = 0; ch < 3; ++ch) crgb |= (u32)(s32)(v[ch] + 0.5f) << (8 * ch);
            }
        }
    }
    *h = (u32)(u16)cr->y | (u32)(u16)cy << 16;
    *c = cr->rgb & 0xFFFFFFu;
    *cc = crgb;
    return 1;
}

static int fl_record(s32 gx, s32 gz, s32 L, uint32_t *h, uint32_t *c, uint32_t *cc) { return fl_vertex(gx, gz, L, -1, h, c, cc); }

/* What a row of cells is made of, a byte a cell: the or of its tiles'
 * classes. fl_mixed and cell_covered ask the same of one cell, tile by
 * tile, and a row of the bake asked each of them of every cell and of the
 * coarser cells round every vertex: two thirds of its time. */
enum { TILE_LAND = 1, TILE_GAP = 2, TILE_BANK = 4 };
static inline int class_mixed(u32 f) { return (f & TILE_BANK) || (f & (TILE_LAND | TILE_GAP)) == (TILE_LAND | TILE_GAP); }
static u8 s_tile_class[MAP_TILES];
static void class_models(void)
{
    for (u32 id = 0; id < MAP_TILES; ++id)
        s_tile_class[id] = !id || s_fm[id].state == 2 ? TILE_GAP : s_fm[id].cliff ? TILE_BANK : TILE_LAND;
}
static void class_row(s32 step, s32 zc, s32 x0, s32 x1, u8 *out)   /* cells x0..x1-1 of row zc */
{
    static u8 tiles[FM_CG + 32];
    const s32 t0 = x0 * step, n = (x1 - x0) * step;
    memset(tiles, 0, (size_t)n);
    for (s32 j = 0; j < step; ++j) {
        const u16 *row = s_index[border(zc * step + j)];
        s32 i = 0;
        for (; i < n && t0 + i < 0; ++i) tiles[i] |= s_tile_class[row[border(t0 + i)]];
        const s32 in = AC3_MIN(n, 256 - t0);
        for (; i < in; ++i) tiles[i] |= s_tile_class[row[t0 + i]];
        for (; i < n; ++i) tiles[i] |= s_tile_class[row[border(t0 + i)]];
    }
    const u8 *t = tiles;
    for (s32 x = 0; x < x1 - x0; ++x, t += step)
        out[x] = step == 1 ? t[0] : step == 2 ? t[0] | t[1] : step == 4 ? t[0] | t[1] | t[2] | t[3]
               : t[0] | t[1] | t[2] | t[3] | t[4] | t[5] | t[6] | t[7];
}

/* A coarse cell is one quad from its four corners: it can only stand for
 * land where every source tile under it has land to show (a model with
 * vertices; fl_mixed's rule). The old test, land in every row and every
 * column, passed a channel of empty tiles crossing the cell diagonally (and
 * a bay entering from one side), and the quad bridged it with land. Empty
 * tiles are rare in the game's maps (a few cells on missions 13 and 14;
 * none in 1, 8, 9-12, 28), but the Mission Builder paints EMPTY (all sea)
 * maps and shores. Such a cell is mixed: no quad; with LAND TOPOLOGY
 * fl_patch draws its tiles instead, and without it the sky's ground band
 * (the sea's colour) shows through. */
int g_land_rules = 1;   /* (0: the land as at cd731a4, native_batch +32: this cell rule and fl_patch's) */
static inline int cell_covered(s32 x, s32 z, s32 step)
{
    if (!g_land_rules && step > 1) {
        u32 columns = 0;
        for (s32 j = 0; j < step; ++j) {
            const u16 *row = s_index[border(z + j)];
            u32 bits = 0;
            for (s32 i = 0; i < step; ++i)
                if (row[border(x + i)]) bits |= 1u << i;
            if (!bits) return 0;
            columns |= bits;
        }
        return columns == (1u << step) - 1u;
    }
    for (s32 j = 0; j < step; ++j) {
        const u16 *row = s_index[border(z + j)];
        for (s32 i = 0; i < step; ++i) {
            const u32 id = row[border(x + i)];
            if (!id || s_fm[id].state == 2) return 0;
        }
    }
    return 1;
}

static void fl_fill(u32 li, u32 row, u32 begin, u32 end, int repair)
{
    const u32 D = k_fl_dim[li], L = 1u << li, at = k_fl_off[li] + row * D;
    /* the cells up and left of the row's vertices, and the coarser cells its
     * vertices lie in (cx0: the coarser column of cu[0]) */
    static u8 cells[FM_CG + 2], coarse[2][FM_CG / 2 + 4], *cu[2] = { coarse[0], coarse[1] };
    u32 *const kept = s_fill_kept;   /* (what cu[0] holds: rows come in order, the coarser one serves two and is the next pair's upper) */
    const int rows = g_land_banks && g_land_rules && g_land_topology;
    const s32 cx0 = (s32)(begin >> 1) - 1;
    if (rows) {
        if (!repair && (!row || kept[3] != row || kept[0] != li)) class_models();   /* (a repair: fl_repair did) */
        if (row) class_row((s32)L, (s32)row - 1, (s32)begin - 1, (s32)end - 1, cells);
        if (li < 3) {
            const int next = !repair && kept[0] == li && kept[1] == begin && kept[2] == end && kept[3] == row && row;
            if (next && !(row & 1)) { u8 *const t = cu[0]; cu[0] = cu[1]; cu[1] = t; }
            if (!next || !(row & 1)) class_row((s32)(2 * L), (s32)(row >> 1), cx0, (s32)(end >> 1) + 1, cu[0]);
            if (!next && !(row & 1)) class_row((s32)(2 * L), (s32)(row >> 1) - 1, cx0, (s32)(end >> 1) + 1, cu[1]);
        }
        kept[0] = li; kept[1] = begin; kept[2] = end; kept[3] = repair ? ~0u : row + 1;
    }
    for (u32 ix = begin; ix < end; ++ix) {
        const s32 gx = (s32)(ix * L), gz = (s32)(row * L);
        uint32_t h, c, cc;
        if (gx >= FM_CG || gz >= FM_CG) { s_fl_h[at + ix] = s_fl_cc[at + ix] = 0; s_fl_c[at + ix] = 2u << 24; continue; }
        int fixed = -1;
        if (rows && li < 3) {   /* (fl_fixed, from the rows) */
            const s32 k = (s32)(ix >> 1) - cx0;
            fixed = class_mixed(cu[0][k]) || (!(ix & 1) && class_mixed(cu[0][k - 1])) || (!(row & 1) && class_mixed(cu[1][k]));
        }
        const int ok = fl_vertex(gx, gz, (s32)L, fixed, &h, &c, &cc);
        s_fl_cc[at + ix] = cc;
        /* Store finished cell masks, with the current corner at bottom
         * right. Both traversal directions then need one bit fetch. */
        if (repair && row && ix) {
            const u32 x = ix - 1, z = row - 1;
            s_fl_bx[k_fl_row0[li] + z][x >> 6] &= ~(1ull << (x & 63));
            s_fl_bz[k_fl_row0[li] + x][z >> 6] &= ~(1ull << (z & 63));
        }
        const u32 cell = rows ? cells[ix - begin] : 0;
        if (g_land_topology && row && ix) {
            const u32 x = ix-1, z = row-1;
            u64 *a = &s_mix_x[k_fl_row0[li]+z][x>>6], *b = &s_mix_z[k_fl_row0[li]+x][z>>6];
            const u64 mx = 1ull<<(x&63), mz = 1ull<<(z&63);
            if (rows ? class_mixed(cell) : fl_mixed(gx-(s32)L, gz-(s32)L, (s32)L)) { *a |= mx; *b |= mz; }
            else { *a &= ~mx; *b &= ~mz; }
        }
        if (ok && row && ix && (s_fl_c[at + ix - 1] >> 24) == 1 &&
            (s_fl_c[at + ix - D] >> 24) == 1 && (s_fl_c[at + ix - D - 1] >> 24) == 1 &&
            (rows ? !(cell & TILE_GAP) : cell_covered(gx - (s32)L, gz - (s32)L, (s32)L))) {
            const u32 x = ix - 1, z = row - 1;
            s_fl_bx[k_fl_row0[li] + z][x >> 6] |= 1ull << (x & 63);
            s_fl_bz[k_fl_row0[li] + x][z >> 6] |= 1ull << (z & 63);
        }
        if (li == 0) { s_fl_h[at + ix] = h | (s_fl_h[at + ix] & 0xFFFFu); continue; }   /* (level 1: the corner stays as baked) */
        s_fl_h[at + ix] = h; s_fl_c[at + ix] = c | (ok ? 1u : 2u) << 24;
        const u32 t = k_flt_off[li] + ix * D + row;
        s_flt_h[t] = h; s_flt_c[t] = s_fl_c[at + ix]; s_flt_cc[t] = cc;
    }
}

/* A part of the bake each tick: the corners first, then the levels'
 * grids. The bake of a map cost ~250 ms of EE time (Ghosts of the Past:
 * 278 models summed up at ~240 us, 69,696 corners, 500 grid rows), most of
 * it before the flight's first CLUT is in place, so it cannot move to the
 * load. Forty rows a tick made the first flight frame 32 ms (85 models in
 * the first rows) and the next twenty 6-27 ms more. Now (g_land_rules) it
 * stops after FL_STEP_US, checked every 16 corners; the old path draws the
 * far land until it is done (~3 s). native_batch +32: forty rows again.
 *
 * g_land_banks: what this view can reach comes first, a square round the
 * camera (a third of the corners at 4x), and the land draws from it as soon
 * as it is there; the rest follows at FL_REST_US a tick behind the flight.
 * Until then the coarse old path drew the canyon without its walls, and
 * they all came at once three seconds in. The second pass goes over the
 * whole grid; where the square was it finds the same values.
 *
 * A mission fades in from black, half a second to a second in which the EE
 * has little to do and nothing is seen: the first ticks take FL_DARK_US.
 * (A city's square took 4.3 s of FL_STEP_US, and the old path that draws in
 * the meantime costs 2 ms a picture more than the grids.) */
#define FL_DARK_US 14000
#define FL_DARK_TICKS 30u
#define FL_STEP_US 3000
#define FL_REST_US 1000
#define FL_WIN_SLACK 16     /* tiles the camera may move before the whole map is needed */
static int fl_faces(const FmModel *m, u32 id);
u32 g_land_bake_ticks, g_land_bake_peak, g_land_warmed, g_land_window_ticks;
/* the banks' faces: baked at a cell's first patch, a new stretch of canyon
 * cost its frame the texels of a dozen walls. One model; 1 if it took time */
static int fl_bake_faces(void)
{
    const u32 id = s_fl_faces_next++;
    if (!s_map_used[id] || s_fm[id].state != 1 || !s_fm[id].cliff || !g_land_topology) return 0;
    (void)fl_faces(&s_fm[id], id);
    return 1;
}
/* the square first: 1 while it is not done */
static int fl_window_step(u32 t0, u32 budget)
{
    const s32 W = s_fl_win.x1 - s_fl_win.x0, H = s_fl_win.z1 - s_fl_win.z0;
    while (s_fl_win.stage < (u32)H) {
        const s32 z = s_fl_win.z0 + (s32)s_fl_win.stage;
        while (s_fl_col < (u32)W) {
            (void)corner(s_fl_win.x0 + (s32)s_fl_col++, z);
            if (!(s_fl_col & 15) && fm_cycles() - t0 > budget) return 1;
        }
        s_fl_col = 0; ++s_fl_win.stage;
    }
    while (s_fl_faces_next < MAP_TILES)
        if (fl_bake_faces() && fm_cycles() - t0 > budget) return 1;
    for (; s_fl_win.li < 4; ++s_fl_win.li, s_fl_win.row = 0) {
        const u32 li = s_fl_win.li, up = (1u << li) - 1u;
        const u32 r0 = (u32)s_fl_win.z0 >> li, r1 = ((u32)s_fl_win.z1 + up) >> li;
        for (; r0 + s_fl_win.row < r1; ++s_fl_win.row) {
            if (fm_cycles() - t0 > budget) return 1;
            fl_fill(li, r0 + s_fl_win.row, (u32)s_fl_win.x0 >> li, ((u32)s_fl_win.x1 + up) >> li, 0);
        }
    }
    display_far_written();
    s_fl_win.ready = 1;
    s_fl_faces_next = 0;      /* (the rest's own) */
    s_fl_col = 0;
    g_land_window_ticks = g_land_bake_ticks + 1;
    return 0;
}
/* cx, cz: the camera's tile; reach: tiles any side the view can take land from */
static void fl_build_step(s32 cx, s32 cz, s32 reach)
{
    const int banks = g_land_banks && g_land_rules;
    const u32 keep_new = s_new_left, keep_corner = s_corner_new, t0 = fm_cycles();
    const u32 budget = (banks && s_fl_win.ready ? FL_REST_US : banks && s_fl_ticks < FL_DARK_TICKS ? FL_DARK_US : FL_STEP_US) * 295;
    ++s_fl_ticks;
    s_new_left = MAP_TILES; s_corner_new = 0x7FFFFFFF;   /* (every tile summed up on the way) */
    if (banks && !s_fl_win.ready) {
        if (!s_fl_win.x1) {
            const s32 r = reach + FL_WIN_SLACK;
            /* (outside the map the border's eight columns repeat, kept at
             * 256..263 on the far side and 0..7 on the near) */
            s_fl_win.x0 = AC3_CLAMP(cx - r, 0, 248) & ~7; s_fl_win.x1 = (AC3_CLAMP(cx + r, 8, FM_CG) + 7) & ~7;
            s_fl_win.z0 = AC3_CLAMP(cz - r, 0, 248) & ~7; s_fl_win.z1 = (AC3_CLAMP(cz + r, 8, FM_CG) + 7) & ~7;
            s_fl_win.cx = cx; s_fl_win.cz = cz;
        }
        if (fl_window_step(t0, budget)) goto out;
    }
    for (u32 n = 0; s_fl_stage < FL_DONE; ++n) {
        if (g_land_rules ? (n || banks) && fm_cycles() - t0 > budget : n >= 40) break;
        if (s_fl_stage < FM_CG) {
            while (s_fl_col < FM_CG) {
                (void)corner((s32)s_fl_col++, (s32)s_fl_stage);
                if (g_land_rules && !(s_fl_col & 15) && fm_cycles() - t0 > budget) goto out;
            }
            s_fl_col = 0; ++s_fl_stage;
            continue;
        }
        if (banks && s_fl_faces_next < MAP_TILES) { (void)fl_bake_faces(); continue; }
        u32 row = s_fl_stage - FM_CG, li = 0;
        while (row >= k_fl_dim[li]) row -= k_fl_dim[li++];
        fl_fill(li, row, 0, k_fl_dim[li], 0);
        if (s_fl_stage + 1 == FL_DONE) display_far_written();   /* (the renderer's DMA reads them from memory) */
        ++s_fl_stage;
    }
out:
    s_new_left = keep_new; s_corner_new = keep_corner;
    const u32 spent = fm_cycles() - t0;
    if (spent > g_land_bake_peak) g_land_bake_peak = spent;
    ++g_land_bake_ticks;
}
/* the land can be drawn from the grids: all of them, or the square while
 * the camera is near where it was */
static int fl_ready(s32 cx, s32 cz)
{
    if (s_fl_stage == FL_DONE) return 1;
    return s_fl_win.ready && AC3_ABS(cx - s_fl_win.cx) <= FL_WIN_SLACK && AC3_ABS(cz - s_fl_win.cz) <= FL_WIN_SLACK;
}

/* a vertex's land flag (any position) */
static inline int fl_ok(s32 gx, s32 gz, u32 li)
{
    if ((u32)gx < (u32)FM_CG && (u32)gz < (u32)FM_CG)
        return s_fl_c[k_fl_off[li] + (u32)(gz >> li) * k_fl_dim[li] + (u32)(gx >> li)] >> 24 == 1;
    return corner(gx, gz).state == 1;
}

/* this frame's strips and the rows copied for them */
#define FL_MAX_STRIPS 512
#define FL_SCR 8192
static FarLandStrip s_fl_strip[2][FL_MAX_STRIPS];
/* (Three rows written side by side: 32 KB apart they shared one set of the
 * EE's two-way cache, and every write went out to memory. A third of a way
 * between them.) */
#define FL_SKEW 336
_Static_assert(((FL_SCR + FL_SKEW) * 4) % 4096 == 1344 && FL_SKEW % 16 == 0, "three rows, three places in the data cache");
static uint32_t s_fl_scr[2][3][FL_SCR + FL_SKEW] __attribute__((aligned(64)));
static u32 s_fl_ns, s_fl_scr_used, s_fl_copied;

/* row data for columns b0..b0+n-1 (cell units of the level) of grid row a:
 * in place (here: the caller found it lies so), else copied; out: the three arrays and the
 * first column's index in them */
static int fl_row(u32 buf, u32 li, int here, int along_z, s32 a, s32 b0, u32 n, const uint32_t *out[3], u16 *skip)
{
    const s32 L = 1 << li, ga = a * L, gb0 = b0 * L;
    if (here) {   /* (inside the grid, columns in memory order) */
        const u32 at = (along_z ? k_fl_off[li] : k_flt_off[li]) + (u32)(ga >> li) * k_fl_dim[li];
        if (along_z) { out[0] = &s_fl_h[at]; out[1] = &s_fl_c[at]; out[2] = &s_fl_cc[at]; }
        else { out[0] = &s_flt_h[at]; out[1] = &s_flt_c[at]; out[2] = &s_flt_cc[at]; }
        *skip = (u16)(gb0 >> li);
        return 1;
    }
    const u32 need = (n + 3) & ~3u;
    if (s_fl_scr_used + need > FL_SCR) return 0;
    uint32_t *h = &s_fl_scr[buf][0][s_fl_scr_used], *c = &s_fl_scr[buf][1][s_fl_scr_used], *cc = &s_fl_scr[buf][2][s_fl_scr_used];
    for (u32 i = 0; i < n; ++i) {
        const s32 gb = gb0 + (s32)i * L, gx = along_z ? gb : ga, gz = along_z ? ga : gb;
        if ((u32)gx < (u32)FM_CG && (u32)gz < (u32)FM_CG) {
            const u32 at = k_fl_off[li] + (u32)(gz >> li) * k_fl_dim[li] + (u32)(gx >> li);
            h[i] = s_fl_h[at]; c[i] = s_fl_c[at]; cc[i] = s_fl_cc[at];
        } else (void)fl_record(gx, gz, L, &h[i], &c[i], &cc[i]);
    }
    s_fl_scr_used += need;
    s_fl_copied = 1;
    out[0] = h; out[1] = c; out[2] = cc;
    *skip = 0;
    return 1;
}

/* n (<= 57) land flags from bit `at` of a row's bits */
static inline u64 fl_bits(const u64 *w, u32 at, u32 n)
{
    const u32 i = at >> 6, sh = at & 63;
    u64 v = w[i] >> sh;
    if (sh) v |= w[i + 1] << (64 - sh);
    return v & ((1ull << n) - 1);
}

/* one strip: cells start..start+ncol-2 of the rows rA, rB (cell units of
 * level li); 0 when the frame's room is spent */
/* the view's four sides, widened as the rows' are: a point is outside past
 * n . p = 0; reach: what half a tile adds to it */
typedef struct { float n[4][3], reach[4], fwd[3]; } FlSides;
typedef struct { u32 buf, li; int along_z, in_place; s32 rA, rB, step; float ab, col, ry; s32 cam_x, cam_z; const FlSides *sides; float from; } FlRows;   /* from: tiles nearer than this are the next ring's in */
static int fl_strip(const FlRows *w, s32 start, u32 ncol)
{
    if (s_fl_ns >= FL_MAX_STRIPS) return 0;
    FarLandStrip *st = &s_fl_strip[w->buf][s_fl_ns];
    const s32 step = w->step, gA = w->rA * step;
    const int here = w->in_place && start * step >= 0 && (start + (s32)ncol - 1) * step < FM_CG;
    const uint32_t *pa[3], *pb[3];
    u16 sa, sb;
    if (!fl_row(w->buf, w->li, here, w->along_z, w->rA, start, ncol, pa, &sa) || !fl_row(w->buf, w->li, here, w->along_z, w->rB, start, ncol, pb, &sb)) return 0;
    for (u32 k = 0; k < 2; ++k) { st->h[k] = k ? pb[0] : pa[0]; st->c[k] = k ? pb[1] : pa[1]; st->cc[k] = k ? pb[2] : pa[2]; }
    st->skip = sa; st->cols = (u16)ncol;
    const s32 gx0 = w->along_z ? start * step : gA, gz0 = w->along_z ? gA : start * step;
    st->org[0] = (float)((gx0 - 128) * FM_TILE - w->cam_x); st->org[1] = w->ry; st->org[2] = (float)((gz0 - 128) * FM_TILE - w->cam_z); st->org[3] = 0.0f;
    st->ab[0] = w->along_z ? 0.0f : w->ab; st->ab[1] = 0.0f; st->ab[2] = w->along_z ? w->ab : 0.0f; st->ab[3] = 0.0f;
    st->ba[0] = (w->along_z ? w->col : 0.0f) - st->ab[0]; st->ba[1] = 0.0f; st->ba[2] = (w->along_z ? 0.0f : w->col) - st->ab[2]; st->ba[3] = 0.0f;
    st->morph[0] = st->morph[1] = 0.0f;
    st->morph[2] = s_morph_step2 ? s_morph0 : 0.0f; st->morph[3] = s_morph_step2 ? s_morph_inv : 0.0f;
    ++s_fl_ns;
    return 1;
}

/* During baked land rendering the ordinary mesh arena is idle. Use it
 * for exceptional strips, in place in the row order. Degenerate pairs
 * separate quads so no triangle ever crosses an empty source tile.
 *
 * The patch rules (g_land_rules; native_batch +32 restores the old ones):
 * - patches are a budget, not a right: at most half the strips and half the
 *   arena (ring 1, built first, three quarters of that, so ring 0 has
 *   room), so the ordinary runs always fit; a cell over budget stays coarse,
 *   counted;
 * - patching stops at ring 1 (cells of two tiles, out to 6x the cut; the
 *   caller): past it a cliff tile is a few pixels in the haze and a 4 or 8
 *   tile cell would be 16 or 64 tiles of faces; nor does ring 1 patch the
 *   cell and a half that lies under ring 0 (fl_patch_here), which draws the
 *   same tiles again later: a wall patched there stood out of its ground;
 * - a cliff model's faces facing away are left out. They are drawn without
 *   depth in the model's own order, so a mesa's far wall came over its near
 *   one. Tile models wind front faces one way ((v1-v0) x (v2-v0) points into
 *   the model, y down: 1,509 of 1,519 level faces in the mesa map face up
 *   that way);
 * - the faces come from a bake (fl_faces), not from the guest model each
 *   frame, which cost about 1,800 EE cycles a face: 4.3 ms a frame over the
 *   mesa map (mission 28) for a picture all but equal to the coarse one. */
static u32 s_patch_used;
/* (the patch rules) a cliff model's faces, baked on first use per map:
 * model-space vertices and, per face, its four vertex numbers and plane
 * (n from the diagonals, d = n.v0), so a frame's patch tests n.o + d > 0
 * for a tile at o (relative to the camera) and adds o to four vertices:
 * no guest reads, no divisions. */
typedef struct { float n[3], d; u16 k[4]; u32 rgb; } FlFace;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) FlVert;   /* (whole numbers; a VU0 vector) */
#define FL_FACES 4096
#define FL_FVERTS 4096
#define FL_FOLDED 0x8000u
_Static_assert(FL_FVERTS <= FL_FOLDED, "reserve the high bit of the first vertex number");
u32 g_land_fold_tests, g_land_fold_partial;
u32 g_land_unseen;    /* faces left out of the bake: every texel transparent */

/* Mark a non-coplanar strip once at bake time. Even with signed 16-bit
 * vertices the triple product can exceed 32 bits. No larger face table. */
static int fl_folded(const FlVert *a, const FlVert *b, const FlVert *c, const FlVert *d)
{
    const int64_t x = (int64_t)(b->x - a->x), y = (int64_t)(b->y - a->y), z = (int64_t)(b->z - a->z);
    const int64_t u = (int64_t)(c->x - a->x), v = (int64_t)(c->y - a->y), w = (int64_t)(c->z - a->z);
    return (y*w - z*v) * (int64_t)(d->x - a->x) + (z*u - x*w) * (int64_t)(d->y - a->y)
         + (x*v - y*u) * (int64_t)(d->z - a->z) != 0;
}

static float fl_triangle(const FlVert *a, const FlVert *b, const FlVert *c,
                         float ox, float oy, float oz)
{
    const float x = b->x - a->x, y = b->y - a->y, z = b->z - a->z;
    const float u = c->x - a->x, v = c->y - a->y, w = c->z - a->z;
    return (y*w - z*v) * (ox + a->x) + (z*u - x*w) * (oy + a->y)
         + (x*v - y*u) * (oz + a->z);
}

/* (allocated on the first patch, 370 KB: the debug build sits at the EE's
 * memory limit, and only LAND TOPOLOGY needs them; without the memory
 * patches give their cells up to the coarse land, counted) */
static FlFace *s_fl_face;
static FlVert *s_fl_fv;
/* The same faces as the VIF takes them (FarPatchRun): the corners' places in
 * the model, 2048 beside the first two of a face, and its colour for each. A
 * picture names the runs of them that face the camera and touches no corner. */
typedef struct { s16 v[4][4]; } __attribute__((aligned(16))) FlQuad;
typedef struct { uint32_t c[4]; } __attribute__((aligned(16))) FlQuadRgb;
static FlQuad *s_fl_quad;
static FlQuadRgb *s_fl_rgb;
#ifdef AC3_EMOTION_POOL_H
static EpHandle s_cliff_owner[4];
static int fl_pool_open(void)
{
    const uint32_t sizes[] = { FL_FACES * sizeof *s_fl_face, FL_FVERTS * sizeof *s_fl_fv,
                               FL_FACES * sizeof *s_fl_quad, FL_FACES * sizeof *s_fl_rgb };
    void *parts[4];
    if (!ep_group(s_cliff_owner, parts, sizes, 4, EP_LAND)) return 0;
    s_fl_face = parts[0]; s_fl_fv = parts[1];
    s_fl_quad = parts[2]; s_fl_rgb = parts[3];
    return 1;
}

/* No map generation is a DMA fence. Keep the old quad and colour
 * sources pinned through display_retire_geometry, including SSAA replay.
 * No interrupt calls the allocator. If a pin fails keep ownership until
 * after the drain. */
static void fl_pool_retire(void)
{
    EpHandle tickets[4] = {0};
    for (int i = 0; i < 4; ++i)
        if (s_cliff_owner[i] && ep_pin(s_cliff_owner[i])) {
            tickets[i] = s_cliff_owner[i];
            ep_release(&s_cliff_owner[i]);
        }
    display_retire_geometry();
    for (int i = 0; i < 4; ++i)
        if (tickets[i]) ep_unpin(tickets[i]);
    ep_group_release(s_cliff_owner, 4);
    s_fl_face = NULL; s_fl_fv = NULL; s_fl_quad = NULL; s_fl_rgb = NULL;
}
#endif
static int s_fl_nomem;
static u32 s_fl_nface, s_fl_nfv;
static u16 s_fl_model[MAP_TILES][3];   /* first face, faces, 1 baked / 2 cannot (0: not yet) */
u32 g_land_bake_full, g_land_faces_baked;
static void fl_faces_reset(void) { s_fl_nomem = 0; s_fl_nface = s_fl_nfv = 0; g_land_faces_baked = 0; memset(s_fl_model, 0, sizeof s_fl_model); }
/* A face that goes under the waterline ends there (g_land_banks). Its under
 * vertices used to be raised to it where they stood: a wall that leans out
 * to a skirt 4,096 down put its foot where the skirt ended, hundreds of
 * units out on the river, and drew back to the true line as the detailed
 * tiles took over. From the vertex above to the one below always, so two
 * faces that share an edge end it at the same point. */
static s32 fl_cut_vertex(u32 above, u32 below)
{
    if (s_fl_nfv >= FL_FVERTS) return -1;
    const FlVert a = s_fl_fv[above], b = s_fl_fv[below];
    const float t = ((float)FM_UNDER - a.y) / (b.y - a.y);
    s_fl_fv[s_fl_nfv] = (FlVert){ floorf(a.x + (b.x - a.x) * t + 0.5f), (float)FM_UNDER, floorf(a.z + (b.z - a.z) * t + 0.5f), 0.0f };
    return (s32)s_fl_nfv++;
}
/* f's corners as a strip (triangles 012 and 213), cut; the faces now at f
 * (1 or 2, the same plane), 0 without room */
static u32 fl_cut(FlFace *f, int room)
{
    /* the same strip begun at another corner, by the one that is alone:
     * [k] puts corner k last (the winding stays) */
    static const u8 last[4][4] = { { 3, 2, 1, 0 }, { 2, 0, 3, 1 }, { 1, 3, 0, 2 }, { 0, 1, 2, 3 } };
    u32 under = 0, n = 0;
    for (u32 k = 0; k < 4; ++k) if (s_fl_fv[f->k[k]].y > FM_UNDER) { under |= 1u << k; ++n; }
    if (!n || n == 4) return 1;
    u16 *v = f->k;
    if (n == 2) {
        static const u8 pairs[4][5] = { { 3, 0, 2, 1, 3 }, { 12, 2, 0, 3, 1 }, { 5, 0, 1, 2, 3 }, { 10, 1, 0, 3, 2 } };   /* under; (under, above) twice */
        for (u32 i = 0; i < 4; ++i) if (pairs[i][0] == under) {
            const s32 a = fl_cut_vertex(v[pairs[i][2]], v[pairs[i][1]]), b = fl_cut_vertex(v[pairs[i][4]], v[pairs[i][3]]);
            if (a < 0 || b < 0) return 0;
            v[pairs[i][1]] = (u16)a; v[pairs[i][3]] = (u16)b;
            return 1;
        }
        return 1;   /* (opposite corners: raised, as before; none in the game's maps) */
    }
    const u32 one = n == 1 ? under : ~under & 15u;
    u32 alone = 0;
    while (!(one >> alone & 1)) ++alone;
    u16 q[4];
    for (u32 k = 0; k < 4; ++k) q[k] = v[last[alone][k]];
    if (n == 3) {   /* one above: a triangle, its two edges cut */
        const s32 a = fl_cut_vertex(q[3], q[1]), b = fl_cut_vertex(q[3], q[2]);
        if (a < 0 || b < 0) return 0;
        v[0] = v[1] = (u16)a; v[2] = (u16)b; v[3] = q[3];
        return 1;
    }
    /* one under: five corners, a quad and a triangle */
    if (!room) return 0;
    const s32 a = fl_cut_vertex(q[1], q[3]), b = fl_cut_vertex(q[2], q[3]);
    if (a < 0 || b < 0) return 0;
    f[1] = f[0];
    f[0].k[0] = q[0]; f[0].k[1] = q[1]; f[0].k[2] = q[2]; f[0].k[3] = (u16)a;
    f[1].k[0] = q[2]; f[1].k[1] = (u16)a; f[1].k[2] = f[1].k[3] = (u16)b;
    return 2;
}
/* a face's corners k in the VIF's form */
static void fl_corners(FlQuad *q, FlQuadRgb *c, const u16 k[4], u32 rgb)
{
    for (u32 i = 0; i < 4; ++i) {
        const FlVert *p = &s_fl_fv[k[i]];
        q->v[i][0] = (s16)p->x; q->v[i][1] = (s16)p->y; q->v[i][2] = (s16)p->z;
        q->v[i][3] = i < 2 ? 2048 : 0;               /* (no triangle ends at the first two: vu1_mesh.vsm) */
        c->c[i] = rgb;
    }
}
static int fl_faces(const FmModel *m, u32 id)
{
    u16 *e = s_fl_model[id];
    if (e[2]) return e[2] == 1;
    if (!s_fl_face) {
        if (s_fl_nomem) { ++g_land_bake_full; return 0; }
#ifdef AC3_EMOTION_POOL_H
        if (ep_mode & EP_POOL) {
            if (!fl_pool_open()) { s_fl_nomem = 1; ++g_land_bake_full; return 0; }
        } else
#endif
        {
            s_fl_face = malloc(FL_FACES * sizeof *s_fl_face);
            s_fl_fv = memalign(16, FL_FVERTS * sizeof *s_fl_fv);
            s_fl_quad = memalign(64, FL_FACES * sizeof *s_fl_quad);
            s_fl_rgb = memalign(64, FL_FACES * sizeof *s_fl_rgb);
            if (!s_fl_face || !s_fl_fv || !s_fl_quad || !s_fl_rgb) {
                free(s_fl_face); free(s_fl_fv); free(s_fl_quad); free(s_fl_rgb);
                s_fl_face = NULL; s_fl_fv = NULL; s_fl_quad = NULL; s_fl_rgb = NULL;
                s_fl_nomem = 1; ++g_land_bake_full; return 0;
            }
        }
    }
    e[2] = 2;
    const u32 stream = mem_r32(m->addr + 4), count = mem_r32(stream);
    if (!count || count > 255) return 0;
    const u32 nverts = 3 * ((count + 2) / 3), v0 = s_fl_nfv, f0 = s_fl_nface;
    if (v0 + nverts > FL_FVERTS) { ++g_land_bake_full; return 0; }
    s_fl_nfv += nverts;   /* (the cuts' own vertices follow) */
    for (u32 g = 0; 3 * g < nverts; ++g) {
        const u32 p = stream + 4 + 20 * g;
        for (u32 k = 0; k < 3; ++k) {
            const u32 xy = mem_r32(p + 4 * k);
            s_fl_fv[v0 + 3 * g + k] = (FlVert){ (float)(s16)xy, (float)(s16)(xy >> 16), (float)mem_r16s(p + 12 + 2 * k), 0.0f };
        }
    }
    u32 nf = 0;
    for (u32 kind = 0; kind < 2; ++kind) {
        const u32 list = mem_r32(m->addr + 12 + 4 * kind), nq = mem_r32(list);
        if (nq > 4096) return 0;
        for (u32 q = 0; q < nq; ++q) {
            if (f0 + nf >= FL_FACES) { ++g_land_bake_full; return 0; }
            const u32 idx = mem_r32(list + 20 + q * (kind ? 48 : 36));
            FlFace *f = &s_fl_face[f0 + nf];
            f->rgb = m->rgb;
            if (g_land_banks && g_land_rules) {   /* its own colour, and nothing for a face that never shows */
                float qs[3];
                const u32 hits = quad_colour(list + 4 + q * (kind ? 48 : 36), kind, qs);
                if (!hits) { ++g_land_unseen; continue; }
                const float k = 1.0f / (float)hits;
                f->rgb = clampu8((s32)(qs[0] * k)) | clampu8((s32)(qs[1] * k)) << 8 | clampu8((s32)(qs[2] * k)) << 16;
            }
            for (u32 k = 0; k < 4; ++k) {
                const u32 vi = (idx >> (8 * k)) & 255;
                if (vi >= nverts) return 0;   /* (as the guest walk: a bad index gives the cell up) */
                f->k[k] = (u16)(v0 + vi);
            }
            const FlVert *p0 = &s_fl_fv[f->k[0]], *p1 = &s_fl_fv[f->k[1]], *p2 = &s_fl_fv[f->k[2]], *p3 = &s_fl_fv[f->k[3]];
            if (g_land_rules && p0->y > FM_UNDER && p1->y > FM_UNDER && p2->y > FM_UNDER && p3->y > FM_UNDER)
                continue;   /* (a skirt face wholly under the ground level: summarize) */
            const float d0[3] = { p3->x - p0->x, p3->y - p0->y, p3->z - p0->z };
            const float d1[3] = { p2->x - p1->x, p2->y - p1->y, p2->z - p1->z };
            f->n[0] = d0[1] * d1[2] - d0[2] * d1[1]; f->n[1] = d0[2] * d1[0] - d0[0] * d1[2]; f->n[2] = d0[0] * d1[1] - d0[1] * d1[0];
            f->d = f->n[0] * p0->x + f->n[1] * p0->y + f->n[2] * p0->z;
            const u32 made = g_land_banks && g_land_rules ? fl_cut(f, f0 + nf + 1 < FL_FACES) : 1;
            if (!made) { ++g_land_bake_full; return 0; }
            for (u32 k = 0; k < made; ++k, ++f)
                if ((g_land_recovery & 2) && fl_folded(s_fl_fv + f->k[0], s_fl_fv + f->k[1], s_fl_fv + f->k[2], s_fl_fv + f->k[3]))
                    f->k[0] |= FL_FOLDED;
            nf += made;
        }
    }
    if (g_land_rules)   /* (planes above from the model as it is; what fl_cut did not cut, clamped as summarize's) */
        for (u32 i = 0; i < nverts; ++i) if (s_fl_fv[v0 + i].y > FM_UNDER) s_fl_fv[v0 + i].y = FM_UNDER;
    for (u32 i = f0; i < f0 + nf; ++i) {
        const FlFace *f = &s_fl_face[i];
        fl_corners(&s_fl_quad[i], &s_fl_rgb[i], (const u16[4]){ f->k[0] & ~FL_FOLDED, f->k[1], f->k[2], f->k[3] }, f->rgb);
    }
    if (nf) { display_far_range(&s_fl_quad[f0], nf * sizeof *s_fl_quad); display_far_range(&s_fl_rgb[f0], nf * sizeof *s_fl_rgb); }
    s_fl_nface += nf; g_land_faces_baked = s_fl_nface;
    e[0] = (u16)f0; e[1] = (u16)nf; e[2] = 1;
    return 1;
}
/* a tile (its centre at ox, oz; the ground at ry) wholly outside one side */
static inline int fl_outside(const FlSides *s, const FmModel *m, float ox, float ry, float oz)
{
    const float mid = 0.5f * (float)(m->top + m->foot), half = 0.5f * (float)(m->foot - m->top) + 8.0f;
    for (u32 i = 0; i < 4; ++i)
        if (s->n[i][0] * ox + s->n[i][1] * (ry + mid) + s->n[i][2] * oz > s->reach[i] + fabsf(s->n[i][1]) * half) return 1;
    return 0;
}
u32 g_land_nodata;    /* (cumulative: cells whose faces could not be baked) */
u32 g_land_outside;   /* (cumulative: tiles of patched cells left out so) */
#define FL_PATCH_STRIPS (FL_MAX_STRIPS / 2)
#define FL_PATCH_VERTS (FM_MAX_VERTS / 2)
typedef struct { float from, row_depth, slope, cell, origin; } FlPatchWhere;
static inline float fl_depth(const FlPatchWhere *pw, s32 b) { return pw->row_depth + pw->slope * (((float)b + 0.5f) * pw->cell - pw->origin); }
static inline int fl_patch_here(const FlPatchWhere *pw, s32 b)
{
    /* (g_land_banks: every mixed cell is its tiles, and each tile is one
     * ring's, by its own centre: fl_patch_. By the cell's centre, a tile past
     * the ring's edge in a cell before it was in neither ring, and the cell's
     * coarse quad lay on the river in place of its wall.) */
    if (pw->from < -1e29f || g_land_banks) return 1;
    return pw->row_depth + pw->slope * (((float)b + 0.5f) * pw->cell - pw->origin) >= pw->from;
}
/* (g_land_banks: the whole arena, idle while the land comes from the grids,
 * and which cells get it is settled before the first is built, fl_plan) */
/* What a picture makes itself: the faces that are in no bake (a bank tile
 * from the grid's corners, the visible half of a folded quad), and the runs. */
#define FL_BANK_VERTS 9600
#define FL_MADE (FL_BANK_VERTS / 4)
typedef struct { FlQuad quad[FL_MADE]; FlQuadRgb rgb[FL_MADE]; FarPatchRun run[FL_MADE]; } FlArena;
_Static_assert(sizeof(FlArena) <= FM_MAX_VERTS * sizeof(FarMeshVert), "the mesh's arena, idle meanwhile");
static inline FlArena *fl_arena(u32 buf) { return (FlArena *)s_verts[buf]; }
static u32 s_fl_runs, s_fl_made;                     /* used of this picture's */
static inline u32 fl_cap(u32 li) { return g_land_banks ? FL_BANK_VERTS : li ? FL_PATCH_VERTS * 3 / 4 : FL_PATCH_VERTS; }
static inline int fl_over(u32 li, u32 pending)
{
    const u32 strips = li ? FL_PATCH_STRIPS * 3 / 4 : FL_PATCH_STRIPS;
    return s_fl_ns + pending + 3 > strips || s_patch_used + 6 > fl_cap(li);
}

/* Avoid cutting an open strip at each special cell once its replacement
 * is guaranteed to fail. Account for the pending strip before the check. */
u32 g_land_presplit;
static inline int fl_attempt(u32 li, int pending)
{
    if (!(g_land_recovery & 16) || !g_land_rules || !fl_over(li, pending)) return 1;
    ++g_land_presplit;
    ++g_land_budget;
    ++g_land_fallback;
    return 0;
}

/* a face's four corners at the tile's origin (VU0's vf11 / fl_at: fl_origin)
 * after the strip so far, joined to it by two repeats; the new length */
static float s_fl_at[4] __attribute__((aligned(16)));
static inline void fl_origin(float x, float y, float z)
{
    s_fl_at[0] = x; s_fl_at[1] = y; s_fl_at[2] = z;
#ifdef _EE
    __asm__ volatile("lqc2 $vf11, 0(%0)\n" : : "r"(s_fl_at) : "memory");
#endif
}
static inline u32 fl_quad(FarMeshVertV *v, u32 end, int join, const u16 k[4], u32 rgb)
{
    FarMeshVertV *const o = &v[join ? end + 2 : end];
    const FlVert *a = &s_fl_fv[k[0]], *b = &s_fl_fv[k[1]], *c = &s_fl_fv[k[2]], *d = &s_fl_fv[k[3]];
#ifdef _EE
    __asm__ volatile(
        "lqc2     $vf1, 0(%1)\n" "lqc2 $vf2, 0(%2)\n"
        "vadd.xyz $vf1, $vf1, $vf11\n"
        "lqc2     $vf3, 0(%3)\n"
        "vadd.xyz $vf2, $vf2, $vf11\n"
        "lqc2     $vf12, 0(%4)\n"
        "vadd.xyz $vf3, $vf3, $vf11\n"
        "vadd.xyz $vf12, $vf12, $vf11\n"
        "sqc2     $vf1, 0x00(%0)\n" "sqc2 $vf2, 0x10(%0)\n" "sqc2 $vf3, 0x20(%0)\n" "sqc2 $vf12, 0x30(%0)\n"
        : : "r"(o), "r"(a), "r"(b), "r"(c), "r"(d) : "memory");
    o[0].rgb = o[1].rgb = o[2].rgb = o[3].rgb = rgb;
    if (join)   /* (whole vertices, 16 bytes each) */
        __asm__ volatile("lq $8, -0x30(%0)\n" "lq $9, 0(%0)\n" "sq $8, -0x20(%0)\n" "sq $9, -0x10(%0)\n" : : "r"(o) : "$8", "$9", "memory");
#else
    const FlVert *p[4] = { a, b, c, d };
    for (u32 i = 0; i < 4; ++i) o[i] = (FarMeshVertV){ s_fl_at[0] + p[i]->x, s_fl_at[1] + p[i]->y, s_fl_at[2] + p[i]->z, rgb };
    if (join) { o[-2] = o[-3]; o[-1] = o[0]; }
#endif
    return join ? end + 6 : end + 4;
}

/* A cell's tiles as runs of faces (g_land_banks), each tile where the ring
 * and the view want it. 1: drawn; 2: every tile looked at, nothing of it
 * shows; 0: no room or no data, the cell stays coarse and nothing is kept. */
static int fl_tiles(const FlRows *w, s32 b, int dir)
{
    const s32 step = w->step, a = (w->rA < w->rB ? w->rA : w->rB) * step;
    FarLandStrip *last = s_fl_ns ? &s_fl_strip[w->buf][s_fl_ns - 1] : NULL;
    const int merge = last && !last->cols;
    if (!merge && s_fl_ns >= FL_MAX_STRIPS) return 0;
    if (fl_over(w->li, 0)) { ++g_land_budget; return 0; }
    FlArena *const to = fl_arena(w->buf);
    const u32 room = (fl_cap(w->li) - s_patch_used) / 4;
    u32 quads = 0, runs = s_fl_runs, made = s_fl_made;
    for (s32 row = 0; row < step; ++row) for (s32 col = 0; col < step; ++col) {
        const s32 i = a + (dir < 0 ? step - 1 - row : row), j = b * step + col;
        const s32 x = w->along_z ? j : i, z = w->along_z ? i : j;
        const u32 id = s_index[border(z)][border(x)];
        const FmModel *m = &s_fm[id];
        if (!id || m->state != 1) continue;
        const s32 at[3] = { (x - 128) * FM_TILE + FM_TILE / 2 - w->cam_x, (s32)w->ry, (z - 128) * FM_TILE + FM_TILE / 2 - w->cam_z };
        const float ox = (float)at[0], oz = (float)at[2];
        if (w->sides->fwd[0] * ox + w->sides->fwd[1] * w->ry + w->sides->fwd[2] * oz < w->from) continue;
        if (fl_outside(w->sides, m, ox, w->ry, oz)) { ++g_land_outside; continue; }
        if (!m->cliff) {                             /* its four corners are the grid's */
            if (quads >= room) { ++g_land_budget; return 0; }
            FlQuad *q = &to->quad[made];
            FlQuadRgb *c = &to->rgb[made];
            for (u32 k = 0; k < 4; ++k) {
                const FmCorner g = corner(x + (k & 1), z + (k >> 1));
                if (g.state != 1) return 0;
                q->v[k][0] = k & 1 ? FM_TILE / 2 : -FM_TILE / 2; q->v[k][1] = (s16)g.y;
                q->v[k][2] = k >> 1 ? FM_TILE / 2 : -FM_TILE / 2; q->v[k][3] = k < 2 ? 2048 : 0;
                c->c[k] = g.rgb;
            }
            to->run[runs++] = (FarPatchRun){ q->v[0], c->c, 4, { at[0], at[1], at[2] } };
            ++made; ++quads;
            continue;
        }
        if (!fl_faces(m, id)) { ++g_land_nodata; return 0; }
        const u16 *e = s_fl_model[id];
        const FlFace *f = &s_fl_face[e[0]];
        FarPatchRun *open = NULL;                    /* the run the face before ended */
        for (u32 q = 0; q < e[1]; ++q, ++f) {
            const u16 k0 = f->k[0] & ~FL_FOLDED;
            float facing;
            int half = 0;
            if (f->k[0] & FL_FOLDED) {               /* two triangles (012, 213), each with a side of its own */
                const FlVert *p1 = s_fl_fv + f->k[1], *p2 = s_fl_fv + f->k[2];
                const float t0 = fl_triangle(s_fl_fv + k0, p1, p2, ox, w->ry, oz);
                const float t1 = fl_triangle(p2, p1, s_fl_fv + f->k[3], ox, w->ry, oz);
                ++g_land_fold_tests;
                half = (t0 > 0) != (t1 > 0) ? t0 > 0 ? 1 : 2 : 0;
                g_land_fold_partial += half != 0;
                facing = t0 > 0 ? t0 : t1 > 0 ? t1 : t0 + t1;
            } else facing = f->n[0] * ox + f->n[1] * w->ry + f->n[2] * oz + f->d;
            if (facing <= 0.0f) { ++g_land_culled; open = NULL; continue; }
            if (quads >= room) { ++g_land_budget; return 0; }
            ++quads;
            if (open && !half) { open->n += 4; continue; }
            FarPatchRun *r = &to->run[runs++];
            *r = (FarPatchRun){ s_fl_quad[e[0] + q].v[0], s_fl_rgb[e[0] + q].c, 4, { at[0], at[1], at[2] } };
            open = r;
            if (!half) continue;
            /* the hidden triangle's own corner onto its neighbour: no area */
            fl_corners(&to->quad[made], &to->rgb[made], (const u16[4]){ half == 1 ? k0 : f->k[1], f->k[1], f->k[2], half == 1 ? f->k[2] : f->k[3] }, f->rgb);
            r->corners = to->quad[made].v[0]; r->rgb = to->rgb[made].c;
            ++made;
            open = NULL;
        }
    }
    if (!quads) { ++g_land_hidden; return 2; }
    if (merge) { last->skip += (u16)(4 * quads); last->nruns += runs - s_fl_runs; }
    else {
        FarLandStrip *s = &s_fl_strip[w->buf][s_fl_ns++];
        s->cols = 0; s->skip = (u16)(4 * quads);
        s->patch = NULL; s->runs = &to->run[s_fl_runs]; s->nruns = runs - s_fl_runs;
    }
    s_fl_runs = runs; s_fl_made = made; s_patch_used += 4 * quads;
    g_land_patch_quads += quads;
    ++g_land_special;
    return 1;
}

static int fl_patch_(const FlRows *w, s32 b, int dir);
static int fl_patch(const FlRows *w, s32 b, int dir)
{
    const u32 t = fm_cycles(), q0 = g_land_patch_quads;
    const int ok = g_land_banks && g_land_rules ? fl_tiles(w, b, dir) : fl_patch_(w, b, dir);
    g_land_patch_cycles += fm_cycles() - t;
    if (ok == 1) { ++g_land_ring_patches[w->li & 3]; g_land_ring_quads[w->li & 3] += g_land_patch_quads - q0; }
    return ok;
}
static int fl_patch_(const FlRows *w, s32 b, int dir)
{
    const s32 step = w->step, a = (w->rA < w->rB ? w->rA : w->rB) * step;
    FarLandStrip *last = s_fl_ns ? &s_fl_strip[w->buf][s_fl_ns-1] : NULL;
    const int merge = last && !last->cols;
    const u32 start = s_patch_used;
    FarMeshVertV *v = (FarMeshVertV *)s_verts[w->buf];
    u32 end = start;
    int back_only = 0;
    const int rules = g_land_rules;
    const u32 cap = rules ? fl_cap(w->li) : FM_MAX_VERTS;
    if (!merge && s_fl_ns >= FL_MAX_STRIPS) return 0;
    if (rules && fl_over(w->li, 0)) { ++g_land_budget; return 0; }
    for (s32 row = 0; row < step; ++row) for (s32 col = 0; col < step; ++col) {
        const s32 i = a + (dir < 0 ? step-1-row : row), j = b*step + col;
        const s32 x = w->along_z ? j : i, z = w->along_z ? i : j;
        const u32 id = s_index[border(z)][border(x)];
        const FmModel *m = &s_fm[id];
        if (!id || m->state != 1) continue;
        const float ox = (float)((x-128)*FM_TILE + FM_TILE/2 - w->cam_x);
        const float oz = (float)((z-128)*FM_TILE + FM_TILE/2 - w->cam_z);
        if (rules && m->cliff) {   /* (the baked faces, those facing the camera) */
            if (!fl_faces(m, id)) { ++g_land_nodata; return 0; }
            const u16 *e = s_fl_model[id];
            const FlFace *f = &s_fl_face[e[0]];
            fl_origin(ox, w->ry, oz);
            for (u32 q = 0; q < e[1]; ++q, ++f) {
                const u16 *indices = f->k;
                u16 split[4];
                float facing;
                if (f->k[0] & FL_FOLDED) {
                    /* The two strip triangles wind 012 and 213. Collapse
                     * only the outside endpoint of a hidden triangle,
                     * before stitching. Never edit a shared model. */
                    const u16 k0 = f->k[0] & ~FL_FOLDED;
                    const FlVert *p1 = s_fl_fv + f->k[1], *p2 = s_fl_fv + f->k[2];
                    const float t0 = fl_triangle(s_fl_fv+k0, p1, p2, ox, w->ry, oz);
                    const float t1 = fl_triangle(p2, p1, s_fl_fv+f->k[3], ox, w->ry, oz);
                    ++g_land_fold_tests;
                    if ((t0 > 0) != (t1 > 0)) ++g_land_fold_partial;
                    split[0] = t0 > 0 ? k0 : f->k[1];
                    split[1] = f->k[1]; split[2] = f->k[2];
                    split[3] = t1 > 0 ? f->k[3] : f->k[2];
                    indices = split;
                    facing = t0 > 0 ? t0 : t1 > 0 ? t1 : t0 + t1;
                } else {
                    facing = f->n[0] * ox + f->n[1] * w->ry + f->n[2] * oz + f->d;
                }
                if (facing <= 0.0f) {
                    if (facing < 0.0f) back_only = 1;
                    ++g_land_culled;
                    continue;
                }
                if (end + 6 > cap) { ++g_land_budget; return 0; }
                end = fl_quad(v, end, merge || end != start, indices, f->rgb);
            }
            continue;
        }
        /* Split mixed coast cells into individual bank tiles. For a
         * vertical model retain the indexed positions of both layers. */
        const u32 stream = m->cliff ? mem_r32(m->addr+4) : 0;
        const u32 count = stream ? mem_r32(stream) : 0;
        if (stream && (!count || count > 255)) return 0;
        for (int kind = 0; kind <= (int)m->cliff; ++kind) {
            const u32 list = stream ? mem_r32(m->addr+12+4*kind) : 0;
            const u32 nq = stream ? mem_r32(list) : 1;
            if (nq > 4096) return 0;
            for (u32 q = 0; q < nq; ++q) {
                if (end + 6 > cap) { if (rules) ++g_land_budget; return 0; }
                const u32 idx = stream ? mem_r32(list+20+q*(kind ? 48 : 36)) : 0;
                const int join = merge || end != start;
                if (join) { v[end] = v[end-1]; end += 2; }
                for (u32 k = 0; k < 4; ++k) {
                    if (stream) {
                        const u32 vi = (idx >> (8*k)) & 255;
                        if (vi >= 3*((count+2)/3)) return 0;
                        const u32 p = stream+4+20*(vi/3), xy = mem_r32(p+4*(vi%3));
                        v[end++] = (FarMeshVertV){ox+(s16)xy, w->ry+(s16)(xy>>16),
                            oz+mem_r16s(p+12+2*(vi%3)), m->rgb};
                    } else {
                        const s32 gx = x+(k&1), gz = z+(k>>1);
                        const FmCorner c = corner(gx,gz);
                        if (c.state != 1) return 0;
                        v[end++] = (FarMeshVertV){(float)((gx-128)*FM_TILE-w->cam_x),
                            w->ry+c.y,(float)((gz-128)*FM_TILE-w->cam_z),c.rgb};
                    }
                }
                if (join) v[end-5] = v[end-4];
            }
        }
    }
    if (end == start) {
        /* A resolved, invisible cell closes a run just like a visible
         * patch. Returning failure would draw a new coarse quad instead. */
        if (back_only && (g_land_recovery & 2)) { ++g_land_hidden; return 2; }
        return 0;
    }
    g_land_patch_quads += (end - start + (merge ? 0 : 2)) / 6;
    if (merge) last->skip += (u16)(end-start);
    else {
        FarLandStrip *s = &s_fl_strip[w->buf][s_fl_ns++];
        s->cols = 0;
        s->skip = (u16)(end-start);
        s->patch = v+start; s->nruns = 0;
    }
    s_patch_used = end;
    ++g_land_special;
    return 1;
}

/* ---- a row of cells (g_land_banks) ----
 * Sorted out first, built after: runs of coarse cells and cells drawn from
 * their tiles, then emitted from both ends of the row towards the camera's
 * own column. Without a depth buffer left to right was far to near only on
 * the camera's left: on its right a wall was painted over by the tile
 * behind it in the same row.
 *
 * Which cells get tiles is a matter of depth alone (patch_limit): out to
 * where the arena last sufficed. The land is built far to near, so a budget
 * spent as it came left the nearest banks without, a different few each
 * frame. When it runs out the pass starts again with a nearer limit, worked
 * out from what the far part took, and the limit goes back out half a tile
 * a tick once there is room. */
u32 g_land_limit_cuts;      /* passes started again with a nearer limit */
u32 g_land_limited;         /* mixed cells past the limit, drawn coarse */
u32 g_land_wrapped;         /* rows across the map's edge */
typedef struct { s16 b, n; } FlOp;    /* n: cells of a run; 0: one cell from its tiles */
typedef enum { FL_ROW_OK, FL_ROW_STRIPS, FL_ROW_BUDGET } FlRowResult;

#ifdef AC3_EMOTION_POOL_H
/* X. Diagnostic only. Walk the completed patch list in reverse painter
 * order. A convex face can cover a cell only with all four corners
 * strictly inside. Each depth is an upper bound in units of eight.
 * This never returns a visibility decision to the drawing code. */
enum { PROBE_W = 64, PROBE_H = 48, PROBE_FACES = 96, PROBE_VISITS = 1024 };
static struct { u16 *depth; EpHandle owner; int tried; u32 left; int focus; } s_probe;
static void probe_reset(void)
{
    if (s_probe.owner) ep_release(&s_probe.owner);
    s_probe.depth = NULL;
    s_probe.tried = 0;
}
static void probe_quad(const FarMeshFrame *f, const FarPatchRun *r, u32 v,
                       u32 strip, u32 run, u32 tick)
{
    float x[4], y[4], dx[4], dy[4], near_z=524288.f, far_z=0;
    float x0=PROBE_W, x1=0, y0=PROBE_H, y1=0;
    for (u32 j=0; j<4; ++j) {
        const s16 *p = r->corners + 4*(v + (j ^ (j >> 1)));  /* strip perimeter 0,1,3,2 */
        const float a = (float)r->at[0]+p[0], b = (float)r->at[1]+p[1], c = (float)r->at[2]+p[2];
        const float z = a*f->r[2][0]+b*f->r[2][1]+c*f->r[2][2];
        if (!(z>128 && z<524240 && z+16.f<f->alpha0)) return;
        const float k = (f->h * (s_probe.focus ? 0.4f : 0.2f)) / z;
        x[j] = 32.f + (a*f->r[0][0]+b*f->r[0][1]+c*f->r[0][2])*k*f->squeeze;
        y[j] = 24.f + (a*f->r[1][0]+b*f->r[1][1]+c*f->r[1][2])*k;
        if (!(x[j]>0.25f && y[j]>0.25f && x[j]<63.75f && y[j]<47.75f)) return;
        if (x[j]<x0) x0=x[j];
        if (x[j]>x1) x1=x[j];
        if (y[j]<y0) y0=y[j];
        if (y[j]>y1) y1=y[j];
        if (z<near_z) near_z=z;
        if (z>far_z) far_z=z;
    }
    float sign=1;
    for (int j=0; j<4; ++j) {
        const int next=(j+1)&3, other=(j+2)&3;
        const float a=x[next]-x[j], b=y[next]-y[j];
        const float cross=a*(y[other]-y[j])-b*(x[other]-x[j]);
        if (!j && cross<0) sign=-1;
        if (cross*sign<0.0001f) return;  /* folded, clipped or degenerate */
        dx[j]=a*sign; dy[j]=b*sign;
    }
    const float pad=(ep_stats.policy & EP_SPANS) ? (s_probe.focus ? .1f : .05f) : .25f;
    const u32 l=(u32)(x0-pad), t=(u32)(y0-pad), h=(u32)(y1+pad), end=(u32)(x1+pad);
    const u32 area=(h+1-t)*(end+1-l);
    if (area>s_probe.left) { s_probe.left=0; return; }
    s_probe.left-=area;
    const u16 high=(u16)((u32)((far_z+16.f)/8.f)+1), low=(u16)((near_z-16.f)/8.f);
    int covered=1;
    ++ep_stats.probe_faces;
    for (u32 j=t; j<=h; ++j) for (u32 i=l; i<=end; ++i) {
        u16 *cell=&s_probe.depth[j*PROBE_W+i];
        if (*cell<low) continue;
        covered=0;
        if (*cell<=high) continue;
        int e=0;
        for (; e<4; ++e) {
            /* Apply the same guard to both sides of the comparison. */
            const float a=(float)i+(dy[e]>0 ? 1.f+pad : -pad)-x[e];
            const float b=(float)j+(dx[e]>0 ? -pad : 1.f+pad)-y[e];
            if (dx[e]*b-dy[e]*a<=0.0001f) break;
        }
        if (e==4) {
            *cell=high; ++ep_stats.probe_cells;
            if (pad<.25f) ++ep_stats.probe_thin;
        }
    }
    if (covered) {
        ++ep_stats.probe_hidden;
        ep_stats.probe_strip=strip; ep_stats.probe_run=run;
        ep_stats.probe_face=v/4; ep_stats.probe_tick=tick;
    }
}

static void probe_land(const FarMeshFrame *f, const FarLandStrip *s, u32 n, u32 tick)
{
    if (!(ep_mode & EP_POOL) || ep_stats.pressure>=EP_HIGH) {
        if (s_probe.depth) probe_reset();
        return;
    }
    const u32 size=PROBE_W*PROBE_H*sizeof(u16);
    if (!s_probe.tried && ep_stats.pressure==EP_NORMAL) {
        s_probe.tried=1;
        s_probe.depth=ep_open(&s_probe.owner,EP_WORK,size);
    }
    if (!s_probe.depth) return;
    const u32 start=fm_cycles();
    /* Alternate full view and centre crop at twice the resolution.
     * Same cell/face/time limits. Never carry coverage across pictures. */
    s_probe.focus=(ep_stats.policy & EP_SPANS) && (ep_stats.probe_views&1);
    ++ep_stats.probe_views;
    memset(s_probe.depth,0xff,size);
    s_probe.left=PROBE_VISITS;
    u32 count=0;
    for (u32 i=n; i--;) {
        if (s[i].cols || !s[i].runs) continue;
        for (u32 j=s[i].nruns; j--;) {
            const FarPatchRun *r=&s[i].runs[j];
            for (u32 v=r->n; v>=4; v-=4) {
                if (!s_probe.left || count++>=PROBE_FACES || fm_cycles()-start>=58982u) {
                    ++ep_stats.probe_stops;
                    goto done;
                }
                probe_quad(f,r,v-4,i,j,tick);
            }
        }
    }
done:
    {
        const u32 elapsed=fm_cycles()-start;
        if (elapsed>ep_stats.probe_peak) ep_stats.probe_peak=elapsed;
    }
}

/* AF. Only unmorphed, opaque grid faces. Cover a full two-pixel column
 * down to the lower edge, never bridge a gap. Depth is an upper bound
 * over the entire connected span. Diagnostic only, never skip a draw. */
enum { HZ_COLS = 160 };
typedef struct { float top, far, lo, hi, depth; } Horizon;
static Horizon s_horizon[HZ_COLS];
/* Merge only coplanar runs. Both rows need the same slope and
 * morphing must leave every intermediate vertex unchanged. */
static unsigned horizon_width(const FarLandStrip *s, unsigned col)
{
    if (!(ep_stats.policy & EP_SPANS)) return 1;
    const unsigned at=s->skip+col;
    const int step=(s16)s->h[0][at+1]-(s16)s->h[0][at];
    for (unsigned j=1; j<=8 && col+j<s->cols; ++j) {
        for (unsigned r=0; r<2; ++r) {
            const u32 h=s->h[r][at+j];
            if ((s16)h!=(s16)s->h[r][at]+step*(int)j ||
                (s->morph[3] && (s16)h!=(s16)(h>>16))) return j==1 ? 1 : j-1;
        }
    }
    const unsigned remaining=s->cols-1-col;
    return remaining<8 ? remaining : 8;
}

static void horizon_quad(const FarMeshFrame *f, const FarLandStrip *s, unsigned col, unsigned width)
{
    float x[4], y[4], dx[4], dy[4], low=524288, high=0, left=320, right=0, top=240, bottom=0;
    for (unsigned j=0; j<4; ++j) {
        const unsigned row=j>>1, i=col+((j==1 || j==2) ? width : 0);
        const u32 h=s->h[row][s->skip+i];
        if (s->morph[3] && (s16)h != (s16)(h>>16)) return;
        const float a=s->org[0]+i*(s->ab[0]+s->ba[0])+row*s->ab[0];
        const float b=s->org[1]+(s16)h;
        const float c=s->org[2]+i*(s->ab[2]+s->ba[2])+row*s->ab[2];
        const float z=a*f->r[2][0]+b*f->r[2][1]+c*f->r[2][2];
        if (!(z>128 && z+16<f->alpha0 && z<524240)) return;
        const float k=f->h/z;
        x[j]=f->ofx+(a*f->r[0][0]+b*f->r[0][1]+c*f->r[0][2])*k*f->squeeze;
        y[j]=f->ofy+(a*f->r[1][0]+b*f->r[1][1]+c*f->r[1][2])*k;
        if (!(x[j]>-512 && x[j]<832 && y[j]>-512 && y[j]<752)) return;
        left=AC3_MIN(left,x[j]); right=AC3_MAX(right,x[j]);
        top=AC3_MIN(top,y[j]); bottom=AC3_MAX(bottom,y[j]);
        low=AC3_MIN(low,z); high=AC3_MAX(high,z);
    }
    if (left>=320 || right<=0 || top>=240 || bottom<=0) return;
    float sign=1;
    for (int j=0; j<4; ++j) {
        const int n=(j+1)&3, m=(j+2)&3;
        const float a=x[n]-x[j], b=y[n]-y[j], cross=a*(y[m]-y[j])-b*(x[m]-x[j]);
        if (!j && cross<0) sign=-1;
        if (cross*sign<0.01f) return;
        dx[j]=a*sign; dy[j]=b*sign;
    }
    const int first=AC3_MAX(0,(int)((left-1.25f)*.5f));
    const int last=AC3_MIN(HZ_COLS-1,(int)((right+1.25f)*.5f));
    int hidden=1, detached=1;
    ++ep_stats.horizon_faces;
    for (int i=first; i<=last; ++i) {
        Horizon *p=&s_horizon[i];
        if (p->top<top-1.25f && p->far<low-16) continue;
        hidden=0;
        if (!(p->lo<top-1.25f && p->hi>bottom+1.25f && p->depth<low-16)) detached=0;
        float lo=0, hi=240;
        for (int e=0; e<4; ++e) {
            /* Solve the inward-facing half-plane at the worse x edge,
             * leaving 1.25 pixels on all sides for raster uncertainty. */
            const float a=2*i+(dy[e]>0 ? 3.25f : -1.25f)-x[e];
            const float b=dy[e]*a+.01f;
            if (dx[e]>.001f) {
                const float v=y[e]+b/dx[e]+1.25f;
                if (v>lo) lo=v;
            } else if (dx[e]<-.001f) {
                const float v=y[e]+b/dx[e]-1.25f;
                if (v<hi) hi=v;
            } else if (dx[e]!=0 || b>=0) { hi=-1; break; }
        }
        if (hi>lo && hi<p->top) {
            ++ep_stats.hz_gaps;
            /* Keep one separate interval. No union across a gap and
             * no change to bottom-connected coverage or draw decisions. */
            if ((ep_stats.policy & EP_SPANS) && hi-lo>p->hi-p->lo) {
                p->lo=lo; p->hi=hi; p->depth=high+16;
                ++ep_stats.detached;
            }
        }
        if (hi>=p->top && lo<p->top) {
            p->top=lo;
            p->far=AC3_MAX(p->far,high+16);
            ++ep_stats.horizon_writes;
        }
    }
    if (hidden) ++ep_stats.horizon_hidden;
    else if (detached) ++ep_stats.detached_hits;
}

static void horizon_land(const FarMeshFrame *f, const FarLandStrip *s, u32 n)
{
    const u32 start=fm_cycles();
    ++ep_stats.horizon_views;
    for (int i=0; i<HZ_COLS; ++i) s_horizon[i]=(Horizon){.top=240};
    unsigned budget=96;
    for (u32 i=n; i--;) {
        if (fm_cycles()-start>=58982u) goto stop;
        for (unsigned j=0; j+1<s[i].cols;) {
            if (!budget-- || fm_cycles()-start>=58982u) goto stop;
            const unsigned width=horizon_width(&s[i],j);
            ep_stats.hz_merged+=width-1;
            horizon_quad(f,&s[i],j,width);
            j+=width;
        }
    }
    goto done;
stop:
    ++ep_stats.horizon_stops;
done:
    {
        const u32 elapsed=fm_cycles()-start;
        if (elapsed>ep_stats.horizon_peak) ep_stats.horizon_peak=elapsed;
    }
}

/* W. Every 2, 4 or 8 tile cell is aligned within an eight-tile repeat.
 * Only tile classes repeat. The corners on either side of the border,
 * the patch budget and the order relative to the camera stay live.
 * EE only. No geometry or DMA packet ever points into this table. */
enum { EDGE_WORDS = (128*128 + 64*64 + 32*32) / 32 };
typedef struct { u32 valid, covered, mixed; } EdgeWord;
static struct { EdgeWord *words; EpHandle owner; int tried; } s_edge;

static void edge_reset(void)
{
    if (s_edge.owner) ep_release(&s_edge.owner);
    s_edge.words = NULL;
    s_edge.tried = 0;
}
static int edge_ready(void)
{
    if (!(ep_stats.stages & EP_EDGE) || !(ep_mode & EP_POOL) || s_fl_stage != FL_DONE) return 0;
    if (ep_stats.pressure >= EP_HIGH) {
        if (s_edge.words) edge_reset();
        return 0;
    }
    if (!s_edge.tried && ep_stats.pressure == EP_NORMAL) {
        s_edge.tried = 1;
        s_edge.words = ep_open(&s_edge.owner, EP_LAND, EDGE_WORDS * sizeof(EdgeWord));
        if (s_edge.words) memset(s_edge.words, 0, EDGE_WORDS * sizeof(EdgeWord));
    }
    if (!s_edge.words) ++ep_stats.edge_skips;
    return s_edge.words != NULL;
}
static inline u32 edge_class(s32 gx, s32 gz, u32 li)
{
    const u32 x = (u32)border(gx), z = (u32)border(gz);
    const u32 offset = li == 1 ? 0 : li == 2 ? 128*128 : 128*128 + 64*64;
    const u32 at = offset + ((z >> li) << (8-li)) + (x >> li);
    EdgeWord *const w = &s_edge.words[at >> 5];
    const u32 bit = 1u << (at & 31);
    if (w->valid & bit) {
        ++ep_stats.edge_hits;
        return !!(w->covered & bit) | ((u32)!!(w->mixed & bit) << 1);
    }
    u32 flags = 0, stable = 1;
    const u32 size = 1u << li;
    /* Four stable children exactly determine coverage and bank/gap
     * mixing. Missing children still go through the original tile scan. */
    if (li>1 && (ep_stats.policy & EP_SPANS)) {
        const u32 stride=512u>>li;
        const u32 base=(li==2 ? 0 : 128*128)+(z>>(li-1))*stride+(x>>(li-1));
        u32 complete=1, combined=0;
        for (u32 j=0; j<2; ++j) {
            const u32 pos=base+j*stride, mask=3u<<(pos&31);
            const EdgeWord *child=&s_edge.words[pos>>5];
            if ((child->valid&mask)!=mask) { complete=0; break; }
            if (child->mixed&mask) combined|=TILE_BANK;
            if (child->covered&mask) combined|=TILE_LAND;
            if ((child->covered&mask)!=mask) combined|=TILE_GAP;
        }
        if (complete) { flags=combined; ++ep_stats.edge_shared; }
    }
    if (!flags) for (u32 j = 0; j < size; ++j)
        for (u32 i = 0; i < size; ++i) {
            const u32 id = s_index[z+j][x+i];
            if (id && !s_fm[id].state) stable = 0;
            flags |= !id || s_fm[id].state == 2 ? TILE_GAP : s_fm[id].cliff ? TILE_BANK : TILE_LAND;
        }
    const u32 value = !(flags & TILE_GAP) | ((u32)class_mixed(flags) << 1);
    if (stable) {
        w->valid |= bit;
        if (value & 1) w->covered |= bit;
        if (value & 2) w->mixed |= bit;
        ++ep_stats.edge_fills;
    } else ++ep_stats.edge_skips;
    return value;
}
#endif

static FlRowResult fl_cells(const FlRows *w, const FlPatchWhere *pw, s32 ra, s32 b0, s32 b1, s32 cam_b, int dir, int patches, int inside, float patch_limit)
{
    static FlOp op[FM_SPAN + 1];
    u32 n = 0;
    const u32 li = w->li;
    const s32 closed = b0 - 1;
    s32 run = closed;
    #define RUN_END(at) do { if (run != closed) { op[n++] = (FlOp){ (s16)run, (s16)((at) - run) }; run = closed; } } while (0)
    if (inside) {   /* the row's bits, 56 cells at a time */
        const u64 *cells_row = (w->along_z ? s_fl_bx : s_fl_bz)[k_fl_row0[li] + (u32)ra];
        const u64 *mixed_row = (w->along_z ? s_mix_x : s_mix_z)[k_fl_row0[li] + (u32)ra];
        for (s32 c0 = b0; c0 <= b1; c0 += 56) {
            const u32 k = b1 - c0 + 1 < 56 ? (u32)(b1 - c0 + 1) : 56u;
            const u64 all = (1ull << k) - 1;
            u64 cells = fl_bits(cells_row, (u32)c0, k), special = patches ? fl_bits(mixed_row, (u32)c0, k) : 0;
            for (u64 m = special; m; m &= m - 1) {   /* (past the limit: coarse) */
                const u32 p = (u32)ac3_low_bit64(m);
                if (fl_depth(pw, c0 + (s32)p) > patch_limit) { special &= ~(1ull << p); ++g_land_limited; }
            }
            cells &= ~special;
            u32 pos = 0;
            while (pos < k) {
                const u64 m = (run == closed ? cells | special : (~cells & all)) >> pos;
                if (!m) break;
                pos += (u32)ac3_low_bit64(m);
                RUN_END(c0 + (s32)pos);
                if (special >> pos & 1) { op[n++] = (FlOp){ (s16)(c0 + (s32)pos), 0 }; ++pos; }
                else if (cells >> pos & 1) run = c0 + (s32)pos++;
            }
        }
    } else {   /* across the map's edge: flag by flag */
        ++g_land_wrapped;
#ifdef AC3_EMOTION_POOL_H
        const int use_edge = li && li <= 3 && w->step == (1 << li) && g_land_rules && edge_ready();
#endif
        const s32 step = w->step, gA = w->rA * step, gB = w->rB * step;
        int prev = fl_ok(w->along_z ? b0 * step : gA, w->along_z ? gA : b0 * step, li) & fl_ok(w->along_z ? b0 * step : gB, w->along_z ? gB : b0 * step, li);
        for (s32 b = b0; b <= b1; ++b) {
            const s32 gb = (b + 1) * step, gx = (w->along_z ? b : ra) * step, gz = (w->along_z ? ra : b) * step;
            const int next = fl_ok(w->along_z ? gb : gA, w->along_z ? gA : gb, li) & fl_ok(w->along_z ? gb : gB, w->along_z ? gB : gb, li);
            int cell, tiles;
#ifdef AC3_EMOTION_POOL_H
            if (use_edge) {
                const u32 flags = ((prev & next) || patches) ? edge_class(gx, gz, li) : 0;
                cell = (prev & next) && (flags & 1);
                tiles = patches && (flags & 2);
            } else
#endif
            {
                cell = (prev & next) && cell_covered(gx, gz, step);
                tiles = patches && fl_mixed(gx, gz, step);
            }
            prev = next;
            if (tiles && fl_depth(pw, b) > patch_limit) { tiles = 0; ++g_land_limited; }
            if (tiles) { RUN_END(b); op[n++] = (FlOp){ (s16)b, 0 }; }
            else if (!cell) RUN_END(b);
            else if (run == closed) run = b;
        }
    }
    RUN_END(b1 + 1);
    #undef RUN_END
    u32 left = 0;
    while (left < n && op[left].b < cam_b) ++left;
    for (u32 i = 0; i < n; ++i) {
        const FlOp o = i < left ? op[i] : op[n - 1 - (i - left)];
        if (o.n) { if (!fl_strip(w, o.b, (u32)o.n + 1)) return FL_ROW_STRIPS; }
        else {
            const u32 budget = g_land_budget;
            if (fl_patch(w, o.b, dir)) continue;
            if (g_land_budget != budget) return FL_ROW_BUDGET;
            ++g_land_fallback;   /* (no faces to be had: the bake's tables full) */
            const s32 step = w->step, gx = (w->along_z ? o.b : ra) * step, gz = (w->along_z ? ra : o.b) * step;
            if (fl_ok(gx, gz, li) && fl_ok(gx + step, gz, li) && fl_ok(gx, gz + step, li) && fl_ok(gx + step, gz + step, li) &&
                cell_covered(gx, gz, step) && !fl_strip(w, o.b, 2)) return FL_ROW_STRIPS;
        }
    }
    return FL_ROW_OK;
}

/* Keep edits until the renderer has retired both DMA lists. Read final
 * values from the grid so replay undo and repeated edits coalesce. */
enum { FL_EDITS = 32 };
static u16 s_edits[FL_EDITS];
static u32 s_edit_count;
u32 g_land_repairs, g_land_resets, g_land_edits, g_land_repair_peak;

void far_grid_changed(u32 x, u32 z)
{
    ++g_grid_revision;
    /* The outer eight rows/columns also supply repeated border corners. */
    if (x < 8 || z < 8 || x >= 248 || z >= 248 || s_edit_count >= FL_EDITS) {
        s_edit_count = FL_EDITS + 1;
        return;
    }
    s_edits[s_edit_count++] = (u16)(z * 256 + x);
}

static int s_split;   /* the map's columns from 128 on are its reflection (fm_sync) */
static void fl_repair(void)
{
    const u32 keep_new = s_new_left, keep_corner = s_corner_new;
    s_new_left = MAP_TILES;
    s_corner_new = g_land_banks ? 0x7FFFFFFF : 4 * FL_EDITS;   /* (the rest of the map may still be baking) */
    u32 count = 0;
    for (u32 i = 0; i < s_edit_count; ++i) {
        const u32 pos = s_edits[i], x = pos & 255, z = pos >> 8;
        const u32 id = mem_r16(s_grid + 2 * pos) & g_tile_mask;
        if (s_index[z][x] == id || (s_split && x >= 128)) continue;
        s_index[z][x] = id;
        s_map_used[id] = 1;
        /* Classify all changed cells before any level samples a neighbour. */
        int ready = 1;
        if (g_land_topology) (void)tile(x,z,&ready);
        s_edits[count++] = (u16)pos;
        for (u32 j = 0; j < 2; ++j)
            for (u32 k = 0; k < 2; ++k) {
                const u32 at = (z + j) * FM_CG + x + k;
                s_fl_h[at] = s_fl_c[at] = 0;
            }
    }
    /* Every corner must see all changed neighbours. A morph samples
     * the enclosing 2L grid. Include the next cell for coverage masks,
     * which are written at the bottom right and read in either direction.
     * (g_land_banks: edits come in clumps, a building or a bridge's tiles:
     * neighbours as one rectangle, not ten times the same rows) */
    struct { u32 x0, x1, z0, z1; } box[FL_EDITS];
    u32 boxes = 0;
    const int banks = g_land_banks && g_land_rules;
    for (u32 i = 0; i < count; ++i) {
        const u32 x = s_edits[i] & 255, z = s_edits[i] >> 8;
        u32 k = 0;
        while (k < boxes && !(banks && x + 4 >= box[k].x0 && x <= box[k].x1 + 4 && z + 4 >= box[k].z0 && z <= box[k].z1 + 4)) ++k;
        if (k == boxes) { box[k].x0 = box[k].x1 = x; box[k].z0 = box[k].z1 = z; ++boxes; continue; }
        box[k].x0 = AC3_MIN(box[k].x0, x); box[k].x1 = AC3_MAX(box[k].x1, x);
        box[k].z0 = AC3_MIN(box[k].z0, z); box[k].z1 = AC3_MAX(box[k].z1, z);
    }
    if (banks) class_models();
    for (u32 i = 0; i < boxes; ++i)
        for (u32 li = 0; li < 4; ++li) {
            const u32 left = box[i].x0 >> li, top = box[i].z0 >> li;
            const u32 right = ((box[i].x1 + 1) >> li) + 3, bottom = ((box[i].z1 + 1) >> li) + 3;
            for (u32 row = top > 2 ? top - 2 : 0; row <= bottom; ++row)
                fl_fill(li, row, left > 2 ? left - 2 : 0, right + 1, 1);
        }
    s_new_left = keep_new;
    s_corner_new = keep_corner;
    g_land_edits += count;
    if (count) display_far_written();
}

/* (g_land_rules) After the bake, a millisecond a tick: sum up the map's
 * other tile models too, the ones edits put down (a destroyed building,
 * a bridge), so a repair does not (Ghosts of the Past: 10 tiles, 7.4 ms
 * in one frame, mostly new models summed up there). */
static u32 s_warm;
static void fl_warm_step(void)
{
    const u32 t0 = fm_cycles();
    while (s_warm < MAP_TILES && fm_cycles() - t0 < 1000 * 295) {
        const u32 i = s_warm++;
        FmModel *m = &s_fm[i];
        if (!i || m->state) continue;
        const u32 addr = i <= g_tile_mask ? tile_model(s_models, i) : 0;
        if (!addr) continue;
        m->addr = addr;
        m->state = summarize(m, addr) ? 1 : 2;
        ++g_land_warmed;
    }
}

/* The map now: per-view limits and shared grid state. */
/* A crowded view may shorten its own bank range. Each view also gets
 * one chance per simulation tick to recover, regardless of draw order. */
typedef struct { float limit; u32 beat; int valid; } BankRange;
static BankRange s_bank_range[HALF_LOWER + 1];

static int bank_begin(BankRange *range, u32 beat)
{
    if (range->valid && range->beat == beat) return 0;
    if (!range->valid) range->limit = 1e30f;
    range->valid = 1;
    range->beat = beat;
    return 1;
}

#ifdef AC3_EMOTION_POOL_H
u32 g_land_grid_epoch;
#endif
/* Rebuild on map or variety changes. Return zero without a map. */
static int fm_sync(void)
{
    const u32 world = mem_r32(G_WORLD), map = world + 580;
    s_grid = mem_r32(map + 4); s_models = mem_r32(map + 8);
    if (!s_grid || !s_models) return 0;
    const u32 table = mem_r32(world + 600);
    static int s_tv_baked = -1, topology = -1;
    static u32 generation, revision;
    /* A split map (world flag 8, Ghosts of the Past): the columns from 128 on
     * are the other half world_pass draws 3072 lower, the river's painted
     * reflection of the walls. As land it is another canyon standing 128
     * tiles east of the real one. */
    const int split = g_land_banks && g_land_rules && (mem_r32(world) & 8u);
    const int policy = g_land_topology | (g_land_rules << 1) | (g_land_recovery << 2) | (g_land_banks << 8) | (split << 9);
    const int reset = topology != policy || generation != g_map_generation || s_fm_key[0] != s_grid ||
        s_fm_key[1] != s_models || s_fm_key[2] != table || s_tv_baked != tv_level();
    if (reset || revision != g_grid_revision) {
#ifdef AC3_EMOTION_POOL_H
        ++g_land_grid_epoch; /* includes split/reflection and topology changes */
        edge_reset();  /* includes local grid repairs and replay undo */
        probe_reset();
        if (generation != g_map_generation && s_cliff_owner[0]) fl_pool_retire();
        else
#endif
        if (s_fm_key[0]) display_retire_geometry();
        const int local = !reset && (s_fl_stage == FL_DONE || (g_land_banks && g_land_rules)) && s_edit_count <= FL_EDITS &&
            g_grid_revision - revision == s_edit_count;
        revision = g_grid_revision;
        if (local) {
            const u32 start = fm_cycles();
            fl_repair();
            const u32 elapsed = fm_cycles() - start;
            if (elapsed > g_land_repair_peak) g_land_repair_peak = elapsed;
            ++g_land_repairs;
        } else ++g_land_resets;
        s_edit_count = 0;
        if (local) return 1;
        s_height_bound = 0.0f;
        s_fm_key[0] = s_grid; s_fm_key[1] = s_models; s_fm_key[2] = table;
        generation = g_map_generation; s_split = split;
        s_tv_baked = tv_level(); topology = policy;
        for (u32 i = 0; i < MAP_TILES; ++i) s_fm[i].state = s_fm[i].cliff = 0, s_fm[i].addr = 0;
        fl_faces_reset();
        memset(s_bank_range, 0, sizeof s_bank_range);
        s_warm = 0;
        memset(s_fl_h, 0, FM_CG * FM_CG * 4); memset(s_fl_c, 0, FM_CG * FM_CG * 4);   /* (level 1: the corners) */
        fl_reset();
        memset(s_map_used, 0, sizeof s_map_used);
        for (u32 tz = 0; tz < 256; ++tz) {
            for (u32 tx = 0; tx < 256; tx += 2) {
                const u32 at = s_grid + 512 * tz + 2 * tx;
                const u32 pair = (s_grid & 3) ? mem_r16(at) | ((u32)mem_r16(at+2)<<16) : mem_r32(at);
                s_index[tz][tx] = pair & g_tile_mask;
                s_index[tz][tx+1] = (pair >> 16) & g_tile_mask;
                s_map_used[pair & g_tile_mask] = s_map_used[(pair >> 16) & g_tile_mask] = 1;
                if (split && tx >= 128) s_index[tz][tx] = s_index[tz][tx+1] = 0;
            }
        }
    }
    return 1;
}

/* the map grid's tile models (the number alone, [z][x], 256 x 256) as kept here,
 * for far_terrain.c's tile picking; NULL if no map */
const u8 *far_grid_models(void) { return s_map_used; }
const u16 *far_grid_index(void) { return fm_sync() ? &s_index[0][0] : NULL; }

/* A frustum plane along the row. A nearly parallel row has no crossing. */
typedef struct { float k, inv, span, vertical; } FmPlane;

static inline FmPlane fm_plane(float k, float across, float vertical)
{
    return (FmPlane){ k, fabsf(k) > 1e-6f ? 1.0f / k : 0.0f,
                      0.5f * (fabsf(k) + fabsf(across)), fabsf(vertical) };
}

static inline float fm_pad(FmPlane p, float cell, float height)
{
    /* The entire footprint and both baked height extremes, including
     * morphs between them. Keep extra room for fixed point rounding. */
    return cell * p.span + (height + 8.0f) * p.vertical + 16.0f;
}

static inline void fm_clip(FmPlane p, float limit, float *lo, float *hi)
{
    if (!p.inv) {
        if (limit < -1.0f) { *lo = 1; *hi = 0; }
        return;
    }
    const float crossing = limit * p.inv;
    if (p.k > 0) { if (crossing < *hi) *hi = crossing; }
    else if (crossing > *lo) *lo = crossing;
}

/* The lower view runs first. Its heading must never steer the upper
 * view through the diagonal dead band or affect a later single view. */
static int land_axis(float dx, float dz)
{
    static struct { u32 generation; int valid, along_z; } view[HALF_LOWER + 1];
    if (!g_land_topology || !view[g_half].valid || view[g_half].generation != g_map_generation ||
        fabsf(fabsf(dz)-fabsf(dx)) > 0.045f) view[g_half].along_z = fabsf(dz) >= fabsf(dx);
    view[g_half].generation = g_map_generation;
    view[g_half].valid = 1;
    return view[g_half].along_z;
}

/* Builds and hands over this frame's mesh. inner: where it starts (view
 * depth, under the detailed tiles' fade); outer: where it ends. */
void far_mesh(u32 ot_entry, u32 buf, const float r[3][3], s32 cam_x, s32 cam_y, s32 cam_z, s32 lift,
              float h, float ofx, float ofy, float squeeze, float dqa, float dqb, float fog_k, const s32 fc[3],
              float inner, float outer, float tan_x, float tan_y)
{
    const u32 t0 = fm_cycles();
    (void)t0;
    if (!fm_sync() || outer <= inner) { display_far_mesh(ot_entry, s_verts[buf], 0, s_strips[buf], 0); return; }
    /* A second view of a simulation tick shares its cold-work allowance.
     * fm_sync invalidates the stamp even when a map reuses the same address. */
    const u32 world = mem_r32(G_WORLD), tick = mem_r32(world + 12);
    g_land_tick = tick;
    g_land_view[0] = cam_x; g_land_view[1] = cam_y; g_land_view[2] = cam_z;
    for (int i = 0; i < 3; ++i) g_land_view[3+i] = (s32)(r[2][i] * 4096.0f);
    /* (the Mission Builder's editor looks at a world that stands still: its own beat) */
    const u32 beat = tick + g_editor_beat[0];
    BankRange *bank = &s_bank_range[g_half];
    const int advance_bank = bank_begin(bank, beat);
    const int advance = s_budget_world != world || s_budget_tick != beat;
    if (advance) {
        s_budget_world = world; s_budget_tick = beat;
        s_new_left = 64;
        s_corner_new = 12000;
        /* (g_land_rules) While the bake runs it does that work in its own
         * budget; the path drawing in the meantime summed up 64 more models
         * (15 ms on the first flight frame of Ghosts of the Past). */
        if (g_land_rules && g_far_land && s_fl_stage < FL_DONE) { s_new_left = 4; s_corner_new = 3000; }
    }
    s_cc_x = 0x7FFFFFFF;      /* (corners may have changed: a new map) */
    s_pal_ok = 0;

    FmFrame f;
    for (u32 i = 0; i < 3; ++i) for (u32 j = 0; j < 3; ++j) f.r[i][j] = r[i][j];
    f.h = h; f.ofx = ofx; f.ofy = ofy; f.squeeze = squeeze;
    f.ry = (float)(lift - cam_y); f.cam_x = cam_x; f.cam_z = cam_z;
    f.dqa = dqa; f.dqb = dqb; f.fog_k = fog_k;
    for (u32 c = 0; c < 3; ++c) f.fc[c] = fc[c];
    f.fog0 = outer * 0.7f; f.fog1 = outer; f.alpha0 = outer * 0.85f;
    f.fog_inv = 1.0f / (f.fog1 - f.fog0); f.alpha_inv = 1.0f / (f.fog1 - f.alpha0);
    {
        s32 bn, bf;
        fog_band_range(&bn, &bf);
        if ((float)bf > outer) bf = (s32)outer;   /* (all haze by the horizon) */
        if (bf <= bn) bf = bn + 1;
        f.band0 = (float)bn; f.band_inv = 1.0f / (float)(bf - bn);
    }
    for (u32 c = 0; c < 3; ++c) { f.fc8[c] = (float)fc[c] / 16.0f; f.fc8i[c] = clampu8(fc[c] / 16); }
    {   /* the haze it goes into: the sky's ground band colour (horizon_colours,
         * what the game's fog palettes are copied from), not geom.far */
        const u32 haze = mem_r32(mem_r32(mem_r32(G_WORLD) + 580) + 8);
        for (u32 c = 0; c < 3; ++c) f.fc8i[c] = (haze >> (8 * c)) & 255u;
    }
    sun_frame(&f);
    s_vu = g_far_mesh_vu && display_far_mesh_vu_ok();
    static FarMeshFrame s_mf[2];
    if (s_vu) {
        FarMeshFrame *m = &s_mf[buf];
        m->arena_bit = 1u << buf;
        for (u32 i = 0; i < 3; ++i) for (u32 j = 0; j < 3; ++j) m->r[i][j] = r[i][j];
        m->h = h; m->ofx = ofx; m->ofy = ofy; m->squeeze = squeeze;
        m->band0 = f.band0; m->band_inv = f.band_inv; m->alpha0 = f.alpha0; m->alpha_inv = f.alpha_inv;
        m->haze = f.fc8i[0] | f.fc8i[1] << 8 | f.fc8i[2] << 16;
        for (u32 c = 0; c < 3; ++c) m->sun[c] = f.sun[c], m->tint[c] = f.tint[c];
    } else lut_build(&f, inner, outer);
    /* the land from the baked grids, once they are (until then, as before) */
    const u32 pending = s_fl_stage < FL_DONE, ph0 = fm_cycles(), ps0 = s_ph_sum, pc0 = s_ph_corner;
    s_ph_sum = s_ph_corner = s_ph_nsum = s_ph_ncorner = 0; (void)ps0; (void)pc0;
    const s32 ctx = floor_div(cam_x, FM_TILE) + 128, ctz = floor_div(cam_z, FM_TILE) + 128;
    if (advance && s_vu && g_far_land && s_fl_stage < FL_DONE)   /* (the reach: the view's corner at the far end, two coarse cells) */
        fl_build_step(ctx, ctz, (s32)(outer / FM_TILE * sqrtf(1.0f + tan_x * tan_x)) + 4);
    s_ph_step = fm_cycles() - ph0;
    const int land = s_vu && g_far_land && fl_ready(ctx, ctz);
    if (advance && s_fl_stage == FL_DONE && land && g_land_rules && s_warm < MAP_TILES) fl_warm_step();
    int patches = g_land_topology && land, cuts = 0;
restart_land:
    s_patch_used = s_fl_runs = s_fl_made = 0;
    s_fl_ns = 0; s_fl_scr_used = 0; s_fl_copied = 0;
#ifdef _EE
    vu0_frame(&f);
#endif

    /* rows run along the grid axis nearest the view direction, far side first */
    const float dx = r[2][0], dz = r[2][2];
    /* Keep a stable dominant axis through small yaw changes. Only the
     * traversal direction depends on the sign, never the diagonal. */
    const int along_z = land_axis(dx, dz);
    const int dir = along_z ? (dz > 0 ? -1 : 1) : (dx > 0 ? -1 : 1);   /* row step: towards the camera */
    const s32 cgx = floor_div(cam_x, FM_TILE) + 128, cgz = floor_div(cam_z, FM_TILE) + 128;

    u32 nv = 0, ns = 0;
    FarMeshVert *vo = s_verts[buf];
    u16 *so = s_strips[buf];
    static FmPoint edge[2][FM_W];
    s32 edge_row[2], edge_lo[2] = {0, 0}, edge_hi[2] = {-1, -1};

    /* Reuse plane slopes and reciprocals for every row and ring. */
    const int baxis = along_z ? 0 : 2, aaxis = 2 - baxis;
    const float kd = r[2][baxis];
    const FmPlane front = fm_plane(kd, 0, 0), back = fm_plane(-kd, 0, 0);
    FmPlane side[4];
    for (int j = 0; j < 4; ++j) {
        const int axis = j >> 1;
        const float sign = (j & 1) ? -1.0f : 1.0f, slope = axis ? tan_y : tan_x;
        side[j] = fm_plane(sign * r[axis][baxis] - slope * kd,
                           sign * r[axis][aaxis] - slope * r[2][aaxis],
                           sign * r[axis][1] - slope * r[2][1]);
    }

    FlSides sides;
    for (int j = 0; j < 4; ++j) {
        const float sign = (j & 1) ? -1.0f : 1.0f, slope = (j >> 1) ? tan_y : tan_x;
        for (int k = 0; k < 3; ++k) sides.n[j][k] = sign * r[j >> 1][k] - slope * r[2][k];
        sides.reach[j] = (float)(FM_TILE / 2) * (fabsf(sides.n[j][0]) + fabsf(sides.n[j][2])) + 16.0f;
    }

    for (int k = 0; k < 3; ++k) sides.fwd[k] = r[2][k];

    /* rings, farthest first: (inner edge, step in tiles) */
    const float ring_in[4] = { inner, (float)FM_CUT * 2.0f, (float)FM_CUT * 6.0f, (float)FM_CUT * 12.0f };
    const s32 ring_step[4] = { 1, 2, 4, 8 };
    for (s32 ring = 3; ring >= 0; --ring) {
        const s32 step = ring_step[ring];
        /* each ring starts a cell and a half under the next one in (cells
         * are picked by their centre: no gap at the seams), the nearest
         * likewise under the detailed tiles, which cover it */
        float lo_d = ring_in[ring] - 1.5f * (float)(step * FM_TILE);
        float hi_d = ring == 3 ? outer : ring_in[ring + 1];
        if (ring == 0) lo_d = inner;
        if (hi_d > outer) hi_d = outer;
        if (hi_d <= lo_d) continue;
        /* the morph into the next ring: over the outer 30%, complete a cell
         * before the edge (none for the outermost ring, or if hi_d is the
         * horizon) */
        s_morph_step2 = 0;
        if (g_ring_morph && ring < 3 && hi_d == ring_in[ring + 1]) {
            const float end = hi_d - (float)(step * FM_TILE), len = 0.3f * (hi_d - ring_in[ring]);
            if (len > 0.0f && end > ring_in[ring]) {
                s_morph0 = end - len; s_morph_inv = 1.0f / len; s_morph_step2 = ring_step[ring + 1];
                s_morph_inv2 = 1.0f / (float)s_morph_step2;
            }
        }
        const float cell = (float)(step * FM_TILE);
        const float inv_cell = 1.0f / cell;
        float pad[4];
        for (int j = 0; j < 4; ++j)
            pad[j] = land ? fm_pad(side[j], cell, s_height_bound) : cell * 1.5f;
        const s32 reach = (s32)(hi_d / FM_TILE) + 2 * step;
        /* cells in units of step tiles, on a grid aligned to step */
        const s32 ca = (along_z ? cgz : cgx) / step, cb = (along_z ? cgx : cgz) / step;
        const s32 n = reach / step + 1;
        edge_row[0] = edge_row[1] = 0x7FFFFFFF;
        for (s32 i = 0; i <= 2 * n; ++i) {
            const s32 ra = ca + (dir < 0 ? n - i : i - n);          /* this row's cell index along the row axis */
            /* the columns whose cell centre is in [lo_d, hi_d) and in view: depth and the
             * view's sides are linear along the row (as far_terrain.c's runs) */
            const float a_mid = ((float)ra + 0.5f) * step * FM_TILE - 128.0f * FM_TILE - (float)(along_z ? cam_z : cam_x);
            const float rax = along_z ? 0.0f : a_mid, raz = along_z ? a_mid : 0.0f;
            const float c_d = r[2][0] * rax + r[2][2] * raz + r[2][1] * f.ry;
            const float c_x = r[0][0] * rax + r[0][2] * raz + r[0][1] * f.ry;
            float blo = -(float)(n * step * FM_TILE), bhi = -blo;
            fm_clip(front, hi_d - c_d, &blo, &bhi);
            fm_clip(back, c_d - lo_d, &blo, &bhi);
            if (blo > bhi) continue;
            /* Keep the original depth overlap. Only trim the extra end
             * column when a padded side plane actually limits the row. */
            const float depth_hi = bhi;
            fm_clip(side[0], pad[0] - (c_x - tan_x * c_d), &blo, &bhi);
            fm_clip(side[1], pad[1] - (-c_x - tan_x * c_d), &blo, &bhi);
            if (land) {
                const float c_y = r[1][0] * rax + r[1][2] * raz + r[1][1] * f.ry;
                fm_clip(side[2], pad[2] - (c_y - tan_y * c_d), &blo, &bhi);
                fm_clip(side[3], pad[3] - (-c_y - tan_y * c_d), &blo, &bhi);
            }
            if (blo > bhi) continue;
            const s32 cam_b = along_z ? cam_x : cam_z;
            /* (the patch rules) where this row's cells may be patched: a
             * ring's first cell and a half lies under the next ring in,
             * which draws the same tiles after it (nearer, later): a wall
             * patched there stood up out of the nearer ring's ground. */
            const FlPatchWhere pw = { g_land_rules && ring > 0 ? ring_in[ring] : -1e30f, c_d,
                                      along_z ? r[2][0] : r[2][2], (float)(step * FM_TILE), 128.0f * FM_TILE + (float)cam_b };
            s32 b0 = (s32)floorf((blo + (float)cam_b + 128.0f * FM_TILE) * inv_cell - 0.5f);
            s32 b1 = (s32)floorf((bhi + (float)cam_b + 128.0f * FM_TILE) * inv_cell - 0.5f)
                     + (!land || bhi == depth_hi);
            if (b0 < cb - n) b0 = cb - n;
            if (b1 > cb + n) b1 = cb + n;
            if (b1 - b0 + 1 > FM_SPAN) b1 = b0 + FM_SPAN - 1;
            if (b1 < b0) continue;
            if (land) {   /* (VU1 does the vertices: here only the runs of cells with land at all four corners) */
                FlRows w;
                w.buf = buf; w.li = (u32)ring; w.along_z = along_z; w.step = step;
                w.rA = !g_land_topology && dir < 0 ? ra + 1 : ra; w.rB = !g_land_topology && dir < 0 ? ra : ra + 1;   /* (as rows[] below) */
                const s32 gA = w.rA * step, gB = w.rB * step;
                w.in_place = (along_z || ring > 0) && (u32)gA < (u32)FM_CG && (u32)gB < (u32)FM_CG;
                w.ab = (float)((gB - gA) * FM_TILE); w.col = (float)(step * FM_TILE); w.ry = f.ry; w.cam_x = cam_x; w.cam_z = cam_z; w.sides = &sides;
                w.from = ring > 0 ? ring_in[ring] - 1.0f : -1e30f;   /* (the ring in takes centres nearer than its edge) */
                if (g_land_banks && g_land_rules && g_land_topology) {
                    const int inside = (u32)gA < (u32)FM_CG && (u32)gB < (u32)FM_CG && b0 >= 0 && (b1 + 1) * step < FM_CG;
                    const FlRowResult got = fl_cells(&w, &pw, ra, b0, b1, cb, dir, patches && ring <= 1, inside, bank->limit);
                    if (got == FL_ROW_OK) continue;
                    /* out of room at this row's depth: the land beyond it
                     * took it all. As much again nearer in would take the
                     * same, so the limit that leaves a seventh free: */
                    const float spent_to = AC3_MIN(bank->limit, outer), here = AC3_MAX(c_d, inner);
                    if (patches && ++cuts <= 4) {
                        ++g_land_limit_cuts;
                        bank->limit = AC3_MIN(inner + 0.85f * (spent_to - here), 0.9f * spent_to);
                        goto restart_land;
                    }
                    goto full;
                }
                /* Repeated border columns may be negative, including -1. */
                const s32 closed = b0 - 1;
                s32 run = closed;   /* (the open run's first cell) */
                if ((u32)gA < (u32)FM_CG && (u32)gB < (u32)FM_CG && b0 >= 0 && (b1 + 1) * step < FM_CG) {
                    /* inside the grid: the rows' bits, 56 cells at a time */
                    const u64 (*bits)[6] = along_z ? s_fl_bx : s_fl_bz;
                    const u64 *cells_row = bits[k_fl_row0[ring] + (u32)ra];
                    const u64 *mixed = (along_z ? s_mix_x : s_mix_z)[k_fl_row0[ring]+(u32)ra];
                    for (s32 c0 = b0; c0 <= b1; c0 += 56) {
                        const u32 n = b1 - c0 + 1 < 56 ? (u32)(b1 - c0 + 1) : 56u;
                        const u64 cells = fl_bits(cells_row, (u32)c0, n);
                        const u64 special = patches && (ring <= 1 || !g_land_rules) ? fl_bits(mixed,(u32)c0,n) : 0;
                        if (special) {
                            for (u32 p = 0; p < n; ++p) {
                                const s32 b = c0 + (s32)p;
                                const int patch = (special >> p) & 1 && fl_patch_here(&pw, b) && fl_attempt(w.li, run != closed);
                                const int covered = (cells >> p) & 1;
                                if ((patch || !covered) && run != closed) {
                                    if (!fl_strip(&w,run,(u32)(b-run+1))) goto full;
                                    run = closed;
                                }
                                if (patch) {
                                    if (fl_patch(&w,b,dir)) continue;
                                    ++g_land_fallback;
                                }
                                if (covered && run == closed) run = b;
                            }
                            continue;
                        }
                        u32 pos = 0;
                        while (pos < n) {
                            const u64 m = (run == closed ? cells : ~cells & ((1ull << n) - 1)) >> pos;
                            if (!m) break;
                            pos += (u32)ac3_low_bit64(m);
                            if (run == closed) run = c0 + (s32)pos;
                            else { if (!fl_strip(&w, run, (u32)(c0 + (s32)pos - run + 1))) goto full; run = closed; }
                        }
                    }
                } else {   /* across the map's edge: flag by flag */
                    int prev = fl_ok(along_z ? b0 * step : gA, along_z ? gA : b0 * step, (u32)ring) & fl_ok(along_z ? b0 * step : gB, along_z ? gB : b0 * step, (u32)ring);
                    for (s32 b = b0; b <= b1; ++b) {
                        const s32 gb = (b + 1) * step;
                        const int next = fl_ok(along_z ? gb : gA, along_z ? gA : gb, (u32)ring) & fl_ok(along_z ? gb : gB, along_z ? gB : gb, (u32)ring);
                        const s32 gx = (along_z ? b : ra)*step, gz = (along_z ? ra : b)*step;
                        if (patches && (ring <= 1 || !g_land_rules) && fl_mixed(gx,gz,step) && fl_patch_here(&pw, b) && fl_attempt(w.li, run != closed)) {
                            if (run != closed && !fl_strip(&w,run,(u32)(b-run+1))) goto full;
                            run = closed;
                            if (fl_patch(&w,b,dir)) { prev = next; continue; }
                            ++g_land_fallback;
                        }
                        const int cell = (prev & next) && cell_covered((along_z ? b : ra) * step,
                            (along_z ? ra : b) * step, step);
                        prev = next;
                        if (cell && run == closed) run = b;
                        else if (!cell && run != closed) { if (!fl_strip(&w, run, (u32)(b - run + 1))) goto full; run = closed; }
                    }
                }
                if (run != closed && !fl_strip(&w, run, (u32)(b1 - run + 2))) goto full;
                continue;
            }
            /* the row's two edges, far and near; an edge row's points are kept
             * (by column, mod FM_W) for the next row, which shares it */
            const s32 rows[2] = { !g_land_topology && dir < 0 ? ra + 1 : ra, !g_land_topology && dir < 0 ? ra : ra + 1 };
            FmPoint *e[2];
            for (u32 k = 0; k < 2; ++k) {
                int slot = edge_row[0] == rows[k] ? 0 : edge_row[1] == rows[k] ? 1 : -1;
                if (slot < 0) {
                    slot = edge_row[0] == rows[k ^ 1] ? 1 : 0;
                    edge_row[slot] = rows[k];
                    edge_lo[slot] = 0;
                    edge_hi[slot] = -1;
                }
                e[k] = edge[slot];
                for (s32 b = b0; b <= b1 + 1; ++b) {
                    const u32 j = (u32)(b - (cb - n)) & (FM_W - 1);
                    /* Reuse only the shared span of this frame and ring. */
                    if (b >= edge_lo[slot] && b <= edge_hi[slot]) continue;
                    const s32 ga = rows[k] * step, gb = b * step;
                    project(&f, along_z ? gb : ga, along_z ? ga : gb, step, &edge[slot][j]);
                }
                edge_lo[slot] = b0;
                edge_hi[slot] = b1 + 1;
            }
            #define PT(k, b) (&e[k][(u32)((b) - (cb - n)) & (FM_W - 1)])
            /* strips over runs of cells with all four corners in view */
#define CELL_OK(b) ((PT(0, b)->ok & PT(1, b)->ok & PT(0, (b) + 1)->ok & PT(1, (b) + 1)->ok) && \
                    cell_covered((along_z ? (b) : ra) * step, (along_z ? ra : (b)) * step, step))
            s32 b = b0;
            while (b <= b1) {
                while (b <= b1 && !CELL_OK(b)) ++b;
                if (b > b1) break;
                const s32 start = b;
                while (b <= b1 && CELL_OK(b)) ++b;
                const u32 len = 2u * (u32)(b - start + 1);
                if (nv + len > FM_MAX_VERTS || ns >= FM_MAX_STRIPS) goto full;
                for (s32 c = start; c <= b; ++c)
                    for (u32 k = 0; k < 2; ++k) {
                        const FmPoint *p = PT(k, c);
                        if (s_vu) {
                            FarMeshVertV *o = (FarMeshVertV *)&vo[nv++];
                            o->x = p->rx; o->y = p->ry; o->z = p->rz; o->rgb = p->rgba;
                        } else {
                            FarMeshVert *o = &vo[nv++];
                            o->x16 = p->x16; o->y16 = p->y16; o->rgba = p->rgba; o->pad = 0;
                        }
                    }
                so[ns++] = (u16)len;
            }
            #undef CELL_OK
            #undef PT
        }
    }
    goto finished;
full:
    /* Nothing has been submitted. Fragmented banks must never cause
     * unrelated rows at the end of the picture to disappear. */
    if (patches) { ++g_land_fallback; ++g_land_restarts; patches = 0; goto restart_land; }
    ++g_land_full;
finished:
    if (advance_bank && patches && bank->limit < outer && s_patch_used < fl_cap(0) * 7 / 10 && s_fl_ns < FL_PATCH_STRIPS * 7 / 10)
        bank->limit = bank->limit + 1024.0f < outer ? bank->limit + 1024.0f : 1e30f;
    g_land_cycles += fm_cycles() - t0; ++g_land_calls;
    s_morph_step2 = 0;
    if (land) {
        if (s_fl_copied)
            for (int plane = 0; plane < 3; ++plane)
                display_far_range(s_fl_scr[buf][plane], s_fl_scr_used * sizeof(uint32_t));
        if (s_fl_made) {
            display_far_range(fl_arena(buf)->quad, s_fl_made * sizeof(FlQuad));
            display_far_range(fl_arena(buf)->rgb, s_fl_made * sizeof(FlQuadRgb));
        }
#ifdef AC3_EMOTION_POOL_H
        if ((ep_stats.stages & EP_PROBE) && !s_split && g_half == HALF_NONE && s_fl_runs)
            probe_land(&s_mf[buf], s_fl_strip[buf], s_fl_ns, tick);
        if ((ep_stats.stages & EP_HORIZON) && !s_split && g_half == HALF_NONE)
            horizon_land(&s_mf[buf], s_fl_strip[buf], s_fl_ns);
        else if (ep_stats.stages & EP_HORIZON) ++ep_stats.hz_skipped;
#endif
        display_far_land(ot_entry, s_fl_strip[buf], s_fl_ns);
    }
    display_far_mesh(ot_entry, vo, nv, so, ns);
    display_far_mesh_frame(ot_entry, s_vu ? &s_mf[buf] : NULL);
#ifdef AC3_TEST_SCRIPT
    {
        extern void rt_log(const char *fmt, ...);
        static u32 calls;
#ifdef AC3_TEST_SCRIPT
        if (pending) rt_log("far land pending: stage %u, step %u us (models %u in %u us, corners %u in %u us), total %u us\n",
                            s_fl_stage, s_ph_step / 295, s_ph_nsum, s_ph_sum / 295, s_ph_ncorner, s_ph_corner / 295, (fm_cycles() - t0) / 295);
#endif
        if (!(calls++ % 120)) rt_log("far mesh: %u vertices, %u strips, %u land strips, %d..%d, %u projected, %u morphed, %u cells, %u us%s\n", nv, ns, s_fl_ns,
                                 (s32)inner, (s32)outer, s_st_proj, s_st_morph, s_st_cc, (fm_cycles() - t0) / 295, land ? " (VU1, grids)" : s_vu ? " (VU1)" : "");
        s_st_proj = 0; s_st_morph = 0; s_st_cc = 0;
    }
#endif
}

/* ---- the sun behind the land (Re-Sublimation) ----
 * Whether the land hides the sun from the eye: a march from the eye along
 * the sun's direction over the baked corner heights (the same ones the far
 * mesh is made of, baked as the march meets them), half a tile a step out
 * to 64 tiles. Corners not baked yet, and the sea, hide nothing. eye: the
 * world position >> 12; dir: the sun's direction in world axes (y down). sun_flare (effects_draw.c) leaves the flare out when it
 * is hidden: it no longer shines through mountains. */
int g_sun_occlusion = 1;   /* (setting-free; 0: the flare whenever the sun is on screen, as before) */

int far_land_hides_sun(s32 eye_x, s32 eye_y, s32 eye_z, s32 dir_x, s32 dir_y, s32 dir_z)
{
    if (!g_sun_occlusion || !fm_sync()) return 0;
    /* (corners the march meets baked as it goes, as the far mesh does; with
     * VIEW DISTANCE off nothing else bakes them) */
    if (s_new_left < 16) s_new_left = 16;
    if (s_corner_new < 256) s_corner_new = 256;
    float dx = (float)dir_x, dy = (float)dir_y, dz = (float)dir_z;
    const float len = sqrtf(dx * dx + dy * dy + dz * dz);
    if (len <= 0.0f) return 0;
    const float step = (float)(FM_TILE / 2) / len;
    dx *= step; dy *= step; dz *= step;
    const s32 lift = mem_r32s(mem_r32(G_WORLD) + 100);
    float px = (float)eye_x, py = (float)eye_y, pz = (float)eye_z;
    for (int i = 0; i < 128; ++i) {
        px += dx; py += dy; pz += dz;
        const float gxf = px / (float)FM_TILE + 128.0f, gzf = pz / (float)FM_TILE + 128.0f;
        const s32 gx = (s32)floorf(gxf), gz = (s32)floorf(gzf);
        const FmCorner c00 = corner(gx, gz), c10 = corner(gx + 1, gz), c01 = corner(gx, gz + 1), c11 = corner(gx + 1, gz + 1);
        if (c00.state != 1 || c10.state != 1 || c01.state != 1 || c11.state != 1) continue;
        const float fx = gxf - (float)gx, fz = gzf - (float)gz;
        const float top = (float)c00.y * (1.0f - fx) * (1.0f - fz) + (float)c10.y * fx * (1.0f - fz)
                        + (float)c01.y * (1.0f - fx) * fz + (float)c11.y * fx * fz;
        if (py > top + (float)lift) return 1;   /* (y down: under the ground) */
    }
    return 0;
}

/* The highest point of any tile within r of (x, z), in units (y down): what a
 * cloud keeps clear of. 0x7FFF: no land there; false: not all of them are
 * known yet. */
bool far_land_top(s32 x, s32 z, s32 r, s32 *top)
{
    *top = 0x7FFF;
    if (!fm_sync()) return false;
    if (s_new_left < 8) s_new_left = 8;
    int ready = 1;
    const s32 x0 = (x - r) >> 11, x1 = (x + r) >> 11, z0 = (z - r) >> 11, z1 = (z + r) >> 11;
    for (s32 tz = z0; tz <= z1; ++tz) for (s32 tx = x0; tx <= x1; ++tx) {
        const FmModel *const m = tile(tx + 128, tz + 128, &ready);
        if (m && m->top < *top) *top = m->top;
    }
    if (*top != 0x7FFF) *top += mem_r32s(mem_r32(G_WORLD) + 100);
    return ready;
}
