/*
 * logic/terrain_variety.c - TERRAIN VARIETY (DISPLAY page): the tiled ground
 * broken up.
 *
 * A mission map is a 256 x 256 grid of tile models, and most of it is a few
 * of them over and over (Mission 1: one forest tile on 35,499 cells, one sea
 * tile on 26,236), each mapping the same 64 x 64 texels of a page: from the
 * air the land is a visible grid. Two things change that, neither touching
 * the ground's shape (the game's collision uses its heights as they are):
 *
 * - Macro variation (COLOUR and up): the tile quads' corner colours, which
 *   the GS multiplies into the texture, are scaled by a slow two-octave
 *   value noise over the world (patches 4 to 16 tiles across): lighter,
 *   darker, a little warmer or cooler. Corners shared by neighbouring tiles
 *   get the same factor (it depends on the world position only), so no seam
 *   shows; flat quads become Gouraud ones for it.
 * - Mirrors (TEXTURE TOO): a tile whose quads all map one 64 x 64 cell of a
 *   texture made to repeat with itself (forest, sea, grass: its right edge
 *   runs on into its left and its bottom into its top as smoothly as the
 *   texels inside, and it has no large-scale shape: 16 x 16 block means
 *   within 12 of 255) is mirrored left-right when a hash of its column says
 *   so and up-down when one of its row does. Every edge between two such
 *   tiles then either runs on as the game made it or meets its own mirror
 *   image: no break in the texture, but no longer the same square over and
 *   over. (Quarter turns would break it at every edge, so there are none.)
 *   Roads, coasts, towns, and maps that piece one large picture together
 *   from many cells keep their mapping. Decided once per map, from the
 *   texels in VRAM.
 *
 * The far land (far_mesh.c) bakes the same colour factor in, so the
 * distance matches the tiles.
 */
#include "logic/port.h"
#include "ac3/tile_model.h"
#include "logic/settings.h"
#include "logic/terrain_variety.h"
#include "tile_pages.h"

/* PS1 VRAM as the renderer keeps it (runtime: gpu_internal.h); weak so
 * builds without it simply do no turns */
extern void vram_read(int x, int y, int w, int h, uint16_t *dst, int stride) __attribute__((weak));

int tv_level(void) { return g_setting[SET_TERRAIN_VARIETY]; }

/* ---- the noise ---- */
static u8 s_noise[64 * 64];
static int s_noise_ready;
static void noise_init(void)
{
    u32 h = 0x9E3779B9u;
    for (u32 i = 0; i < 64 * 64; ++i) {
        h ^= h << 13; h ^= h >> 17; h ^= h << 5;
        s_noise[i] = (u8)(h >> 24);
    }
    s_noise_ready = 1;
}

/* value noise at (x, z) (>= 0), cells of 2^shift units: 0..255, smooth */
static inline s32 noise_at(s32 x, s32 z, int shift)
{
    const s32 cx = x >> shift, cz = z >> shift;
    s32 fx = (x >> (shift - 8)) & 255, fz = (z >> (shift - 8)) & 255;
    fx = (fx * fx * (768 - 2 * fx)) >> 16;       /* (smoothstep: no creases along the cells) */
    fz = (fz * fz * (768 - 2 * fz)) >> 16;
    const s32 a = s_noise[(cz & 63) * 64 + (cx & 63)], b = s_noise[(cz & 63) * 64 + ((cx + 1) & 63)];
    const s32 c = s_noise[((cz + 1) & 63) * 64 + (cx & 63)], d = s_noise[((cz + 1) & 63) * 64 + ((cx + 1) & 63)];
    const s32 top = a * 256 + (b - a) * fx, bot = c * 256 + (d - c) * fx;
    return (top * 256 + (bot - top) * fz) >> 16;
}

#define TV_BRIGHT 56   /* brightness: +-22% (of 256) */
#define TV_TINT   24   /* warm / cool: +-9% on red and blue */

/* The field, sampled every 4 tiles (8192 units) over the map and its
 * surroundings and interpolated between: a vertex costs four lookups. */
#define TV_LAT 72                                   /* (64 over the map, 4 around it) */
#if defined(_EE) && !defined(AC3_TV_SCALAR)
/* One aligned VU0 load per point. Factors are small exact integers.
 * The fourth lane is padding and the two rows have independent bases. */
#define TV_DIRECT_LAT
static float s_lat[TV_LAT + 1][TV_LAT + 1][4] __attribute__((aligned(16)));
#else
static s16 s_lat[TV_LAT + 1][TV_LAT + 1][3];
#endif
static int s_lat_ready;
static void lat_init(void)
{
    noise_init();
    for (int j = 0; j <= TV_LAT; ++j)
        for (int i = 0; i <= TV_LAT; ++i) {
            const s32 x = (i << 13) + (1 << 20), z = (j << 13) + (1 << 20);
            const s32 m = (3 * noise_at(x, z, 15) + noise_at(x, z, 13)) / 4 - 128;
            const s32 t = noise_at(x + 0x50000, z + 0x30000, 14) - 128;
            const s32 b = 256 + m * TV_BRIGHT / 128, w = t * TV_TINT / 128;
            s_lat[j][i][0] = (s16)(b + w); s_lat[j][i][1] = (s16)b; s_lat[j][i][2] = (s16)(b - w);
        }
    s_lat_ready = 1;
}

/* x, z: world units, from the map's corner (tile x * 2048 + -1024..1024 + 1024) */
void tv_factor(s32 x, s32 z, s32 f[3])
{
    if (!s_lat_ready) lat_init();
    x += 4 * 8192; z += 4 * 8192;                   /* (the margin) */
    if (x < 0) x = 0; if (z < 0) z = 0;
    s32 i = x >> 13, j = z >> 13;
    if (i >= TV_LAT) { i = TV_LAT - 1; x = (TV_LAT << 13) - 1; }
    if (j >= TV_LAT) { j = TV_LAT - 1; z = (TV_LAT << 13) - 1; }
    const s32 fx = (x >> 5) & 255, fz = (z >> 5) & 255;
#ifdef TV_DIRECT_LAT
    static float w[4] __attribute__((aligned(16)));
    static s32 out[4] __attribute__((aligned(16)));
    const float ax = (float)fx * (1.0f / 256.0f), az = (float)fz * (1.0f / 256.0f);
    w[0] = (1.0f - ax) * (1.0f - az); w[1] = ax * (1.0f - az); w[2] = (1.0f - ax) * az; w[3] = ax * az;
    __asm__ volatile(
        "lqc2         $vf11, 0x00(%0)\n" "lqc2 $vf12, 0x10(%0)\n" "lqc2 $vf13, 0x00(%3)\n" "lqc2 $vf14, 0x10(%3)\n"
        "lqc2         $vf15, 0x00(%1)\n"
        "vmulax.xyz   $ACC, $vf11, $vf15x\n"
        "vmadday.xyz  $ACC, $vf12, $vf15y\n"
        "vmaddaz.xyz  $ACC, $vf13, $vf15z\n"
        "vmaddw.xyz   $vf16, $vf14, $vf15w\n"
        "vftoi0.xyz   $vf16, $vf16\n"
        "sqc2         $vf16, 0(%2)\n"
        : : "r"(s_lat[j][i]), "r"(w), "r"(out), "r"(s_lat[j + 1][i]) : "memory");
    f[0] = out[0]; f[1] = out[1]; f[2] = out[2];
#else
    for (int c = 0; c < 3; ++c) {
        const s32 top = s_lat[j][i][c] * 256 + (s_lat[j][i + 1][c] - s_lat[j][i][c]) * fx;
        const s32 bot = s_lat[j + 1][i][c] * 256 + (s_lat[j + 1][i + 1][c] - s_lat[j + 1][i][c]) * fx;
        f[c] = (top * 256 + (bot - top) * fz) >> 16;
    }
#endif
}

static inline u32 scale_rgb(u32 c, const s32 f[3])
{
    u32 out = c & 0xFF000000u;
    for (u32 k = 0; k < 3; ++k) {
        s32 v = (s32)((c >> (8 * k)) & 255u) * f[k] >> 8;
        out |= (u32)(v > 255 ? 255 : v) << (8 * k);
    }
    return out;
}

/* ---- natural cells ---- */
typedef struct { u16 page, clut; u8 cu, cv, natural, valid; } TvCell;
#define TV_CELLS 64
static TvCell s_cell[TV_CELLS];
static u32 s_cell_next;

int g_tv_scan = 1;
u32 g_tv_scans, g_tv_bad;
static int cell_rgb(const u16 *raw, const u16 *pal, u32 depth)
{
    const int w = depth ? 32 : 16;
    static u8 rgb[64][64][3];
    for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x) {
            const u32 i = depth == 0 ? (raw[y * w + x / 4] >> (4 * (x & 3))) & 15u : (raw[y * w + x / 2] >> (8 * (x & 1))) & 255u;
            const u32 c = pal[i];
            rgb[y][x][0] = (u8)((c & 31) << 3); rgb[y][x][1] = (u8)(((c >> 5) & 31) << 3); rgb[y][x][2] = (u8)(((c >> 10) & 31) << 3);
        }
    /* repeating: the right edge runs on into the left one (and the
     * bottom into the top) about as smoothly as neighbouring texels
     * inside do: the texture was made to repeat with itself */
    s32 in_h = 0, in_v = 0, wr_h = 0, wr_v = 0;
    for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x) {
            const s32 l = rgb[y][x][0] + rgb[y][x][1] + rgb[y][x][2];
            const s32 r = rgb[y][(x + 1) & 63][0] + rgb[y][(x + 1) & 63][1] + rgb[y][(x + 1) & 63][2];
            const s32 d = rgb[(y + 1) & 63][x][0] + rgb[(y + 1) & 63][x][1] + rgb[(y + 1) & 63][x][2];
            const s32 dh = l > r ? l - r : r - l, dv = l > d ? l - d : d - l;
            if (x == 63) wr_h += dh; else in_h += dh;
            if (y == 63) wr_v += dv; else in_v += dv;
        }
    /* (per texel pair: wr / 64 against in / (64 x 63), within 15%) */
    const int repeats = wr_h * 63 * 100 <= in_h * 115 && wr_v * 63 * 100 <= in_v * 115;
    /* large-scale shape: the 16 x 16 blocks' means */
    s32 lo = 1 << 30, hi = 0;
    for (int by = 0; by < 4; ++by)
        for (int bx = 0; bx < 4; ++bx) {
            s32 s = 0;
            for (int y = by * 16; y < by * 16 + 16; ++y)
                for (int x = bx * 16; x < bx * 16 + 16; ++x) s += rgb[y][x][0] + rgb[y][x][1] + rgb[y][x][2];
            if (s < lo) lo = s;
            if (s > hi) hi = s;
        }
    /* S: (hi - lo) / 768, within 12 of 255 */
    return repeats && hi - lo < 12 * 768;
}

/* The classifier only uses sums of the three channels. Precompute them
 * once per CLUT and compare adjacent rows as we unpack, retaining the
 * first row for the wrap test. Preserve the integer thresholds exactly. */
static int cell_scan(const u16 *raw, const u16 *pal, u32 depth)
{
    u16 light[256], first[64], prev[64];
    s32 blocks[16] = {0}, in_h = 0, in_v = 0, wr_h = 0, wr_v = 0;
    for (int i = 0; i < (depth ? 256 : 16); ++i) {
        const u32 c = pal[i];
        light[i] = ((c & 31) + ((c >> 5) & 31) + ((c >> 10) & 31)) * 8;
    }
    const u32 bits = depth ? 8 : 4, mask = (1u << bits) - 1;
    for (int y = 0; y < 64; ++y) {
        int left = 0;
        for (int x = 0; x < 64; ) {
            u32 word = *raw++;
            for (u32 shift = 0; shift < 16; shift += bits, ++x) {
                const int v = light[(word >> shift) & mask];
                blocks[(y >> 4) * 4 + (x >> 4)] += v;
                if (x) in_h += AC3_ABS(v - left);
                if (y) in_v += AC3_ABS(v - prev[x]);
                else first[x] = v;
                prev[x] = left = v;
            }
        }
        wr_h += AC3_ABS(left - prev[0]);
    }
    for (int x = 0; x < 64; ++x) wr_v += AC3_ABS(prev[x] - first[x]);
    s32 lo = blocks[0], hi = lo;
    for (int i = 1; i < 16; ++i) {
        if (blocks[i] < lo) lo = blocks[i];
        if (blocks[i] > hi) hi = blocks[i];
    }
    return wr_h * 6300 <= in_h * 115 && wr_v * 6300 <= in_v * 115 && hi - lo < 12 * 768;
}

static int cell_natural(u32 page, u32 clut, u32 cu, u32 cv)
{
    for (u32 i = 0; i < TV_CELLS; ++i)
        if (s_cell[i].valid && s_cell[i].page == page && s_cell[i].clut == clut && s_cell[i].cu == cu && s_cell[i].cv == cv)
            return s_cell[i].natural;
    const u32 depth = (page >> 7) & 3;
    int natural = 0;
    if (tile_page_named(page)) {                     /* (a map of our own: tile_sets.c) */
        const uint8_t *texels = g_tile_pages.page[page & (TILE_PAGES - 1)];
        const uint16_t *pal = tile_palette(clut, 0);
        static uint16_t raw[16 * 64];
        if (texels && pal) {
            for (u32 y = 0; y < 64; ++y) memcpy(raw + 16 * y, texels + 128 * (64 * cv + y) + 32 * cu, 32);
            natural = g_tv_scan ? cell_scan(raw, pal, 0) : cell_rgb(raw, pal, 0);
        }
    } else if (vram_read && depth < 2) {
        const int tx = (int)(page & 15) * 64, ty = (int)((page >> 4) & 1) * 256;
        const int w = depth == 0 ? 16 : 32;
        static uint16_t raw[64 * 32], pal[256];
        vram_read(tx + (int)cu * w, ty + (int)cv * 64, w, 64, raw, w);
        vram_read((int)(clut & 63) * 16, (int)(clut >> 6), depth == 0 ? 16 : 256, 1, pal, 256);
        ++g_tv_scans;
        natural = g_tv_scan ? cell_scan(raw, pal, depth) : cell_rgb(raw, pal, depth);
#ifdef AC3_TEST_SCRIPT
        if (g_tv_scan && natural != cell_rgb(raw, pal, depth)) ++g_tv_bad;
#endif
    }
    TvCell *c = &s_cell[s_cell_next++ % TV_CELLS];
    c->page = (u16)page; c->clut = (u16)clut; c->cu = (u8)cu; c->cv = (u8)cv; c->natural = (u8)natural; c->valid = 1;
    return natural;
}

/* ---- models ---- */
typedef struct { u32 addr; u16 page, clut; u8 turnable, cu, cv; } TvModel;
static TvModel s_model[MAP_TILES];

static const TvModel *model_info(u32 index, u32 addr)
{
    /* Maps can reload different textures at identical guest addresses. */
    static u32 generation;
    if (generation != g_map_generation) {
        generation = g_map_generation;
        memset(s_model, 0, sizeof s_model);
        memset(s_cell, 0, sizeof s_cell);
        s_cell_next = 0;
    }
    TvModel *m = &s_model[index & (MAP_TILES - 1)];
    if (m->addr == addr) return m;
    m->addr = addr; m->turnable = 0;
    int page = -1, clut = -1, cu = -1, cv = -1, ok = 1, n = 0;
    for (u32 g = 0; g < 2 && ok; ++g) {
        const u32 list = mem_r32(addr + (g ? 16 : 12)), stride = g ? 48u : 36u;
        if (!list) continue;
        s32 cnt = mem_r32s(list);
        if (cnt > 256) cnt = 256;
        for (s32 i = 0; i < cnt && ok; ++i) {
            const u32 p = list + 4 + stride * (u32)i;
            const u32 uv0 = mem_r32(p + 20), uv1 = mem_r32(p + 24), uv23 = mem_r32(p + 28);
            const u32 u[4] = { uv0 & 255, uv1 & 255, uv23 & 255, (uv23 >> 16) & 255 };
            const u32 v[4] = { (uv0 >> 8) & 255, (uv1 >> 8) & 255, (uv23 >> 8) & 255, uv23 >> 24 };
            if (page < 0) { page = (int)(uv1 >> 16); clut = (int)(uv0 >> 16); cu = (int)(u[0] >> 6); cv = (int)(v[0] >> 6); }
            if ((int)(uv1 >> 16) != page || (int)(uv0 >> 16) != clut) ok = 0;
            for (u32 k = 0; k < 4; ++k) if ((int)(u[k] >> 6) != cu || (int)(v[k] >> 6) != cv) ok = 0;
            ++n;
        }
    }
    if (ok && n && cell_natural((u32)page, (u32)clut, (u32)cu, (u32)cv)) {
        m->turnable = 1; m->cu = (u8)cu; m->cv = (u8)cv; m->page = (u16)page; m->clut = (u16)clut;
    }
    return m;
}

/* ---- the current tile ---- */
static s32 s_ox, s_oz;            /* its world corner (x, z of its centre - 1024) */
static s32 s_cf[4][3];            /* the colour factor at its corners (x-, z-; x+, z-; x-, z+; x+, z+) */
static float s_cff[4][4] __attribute__((aligned(16)));   /* the same / 256, for VU0 */
static s32 s_tx, s_tz;            /* the current tile (tv_tile) */
static int s_cf_ok, s_cff_ok;     /* s_cf, s_cff worked out for it (lazily: most tiles never need them) */

/* The corner factors of tile (tx, tz): the same every frame, so kept in a
 * small cache by position (tiles stay in view for many frames). */
typedef struct { s32 tx, tz; s32 cf[4][3]; } TvCorners;
#define TV_CCACHE 256
static TvCorners s_cc[TV_CCACHE];
static int s_cc_ready;
static void need_cf(void)
{
    if (!s_cf_ok) {
        if (!s_cc_ready) { for (u32 i = 0; i < TV_CCACHE; ++i) s_cc[i].tx = 0x7FFFFFFF; s_cc_ready = 1; }
        TvCorners *e = &s_cc[((u32)s_tx * 0x9E3779B1u ^ (u32)s_tz * 0x85EBCA77u) >> 24];
        if (e->tx != s_tx || e->tz != s_tz) {
            for (int k = 0; k < 4; ++k) tv_factor(s_ox + (k & 1) * 2048, s_oz + (k >> 1) * 2048, e->cf[k]);
            e->tx = s_tx; e->tz = s_tz;
        }
        memcpy(s_cf, e->cf, sizeof s_cf);
        s_cf_ok = 1; s_cff_ok = 0;
    }
    if (!s_cff_ok) {
        for (int k = 0; k < 4; ++k) {
            for (int c = 0; c < 3; ++c) s_cff[k][c] = (float)s_cf[k][c] * (1.0f / 256.0f);
            s_cff[k][3] = 0.0f;
        }
        s_cff_ok = 1;
    }
}
int tv_tile_pos(s32 *tx, s32 *tz) { *tx = s_tx; *tz = s_tz; return 1; }
static u32 s_gen = 1;             /* bumped per tile / object: the vertex factors below are its */
static u32 s_vgen[256];
static s16 s_vf[256][3];
static u32 s_turn;                /* mirrored left-right (bit 0), up-down (bit 1); 0 none */
static u8 s_cu, s_cv;

int tv_tile(s32 tile_x, s32 tile_z, u32 index, u32 model)
{
    const int level = tv_level();
    if (!level) return 0;
    s_ox = tile_x * 2048; s_oz = tile_z * 2048;
    s_tx = tile_x; s_tz = tile_z;
    ++s_gen;
    s_cf_ok = 0;   /* (worked out when a polygon needs them: need_cf) */
    s_turn = 0;
    if (level >= 2) {
        const TvModel *m = model_info(index, model);
        if (m->turnable) {
            /* mirrored left-right by its column, up-down by its row: every
             * edge between two such tiles either runs on as the game made it
             * or meets its own mirror image (no break in the texture) */
            u32 hx = (u32)tile_x * 0x9E3779B1u, hz = (u32)tile_z * 0x85EBCA77u + 0x5bd1e995u;
            hx ^= hx >> 15; hx *= 0x2C1B3C6Du; hx ^= hx >> 12;
            hz ^= hz >> 15; hz *= 0x2C1B3C6Du; hz ^= hz >> 12;
            s_turn = ((hx >> 7) & 1u) | ((hz >> 9) & 1u) << 1;
            s_cu = m->cu; s_cv = m->cv;
        }
    }
    return 1;
}

static inline u32 turn_uv(u32 u, u32 v)   /* -> u | v << 8 */
{
    const u32 bu = (u32)s_cu << 6, bv = (u32)s_cv << 6;
    u32 x = u - bu, y = v - bv;
    if (x > 63) x = 63;
    if (y > 63) y = 63;
    if (s_turn & 1) x = 63 - x;
    if (s_turn & 2) y = 63 - y;
    return (bu + x) | (bv + y) << 8;
}

/* the factor at (cx, cz) in the current tile: its corners' interpolated
 * (the same as tv_factor there) */
static inline void tile_factor(s32 cx, s32 cz, s32 f[3])
{
    s32 fx = (cx + 1024) >> 3, fz = (cz + 1024) >> 3;
    fx = fx < 0 ? 0 : fx > 256 ? 256 : fx; fz = fz < 0 ? 0 : fz > 256 ? 256 : fz;
    for (int c = 0; c < 3; ++c) {
        const s32 top = s_cf[0][c] * 256 + (s_cf[1][c] - s_cf[0][c]) * fx;
        const s32 bot = s_cf[2][c] * 256 + (s_cf[3][c] - s_cf[2][c]) * fx;
        f[c] = (top * 256 + (bot - top) * fz) >> 16;
    }
}

static inline void turn_words(u32 *uv0, u32 *uv1, u32 *uv23)
{
    if (!s_turn) return;
    *uv0 = (*uv0 & 0xFFFF0000u) | turn_uv(*uv0 & 255, (*uv0 >> 8) & 255);
    *uv1 = (*uv1 & 0xFFFF0000u) | turn_uv(*uv1 & 255, (*uv1 >> 8) & 255);
    *uv23 = turn_uv(*uv23 & 255, (*uv23 >> 8) & 255) | turn_uv((*uv23 >> 16) & 255, *uv23 >> 24) << 16;
}

void tv_quad(const s32 cx[4], const s32 cz[4], u32 *uv0, u32 *uv1, u32 *uv23, u32 col[4])
{
    need_cf();
#ifdef _EE
    /* VU0: per vertex, the tile's corner factors (columns) by its bilinear
     * weights, then its colour by that, at most 255 */
    static float w[4][4] __attribute__((aligned(16)));
    static s32 c[4][4] __attribute__((aligned(16)));
    static const float k255[4] __attribute__((aligned(16))) = { 255.0f, 255.0f, 255.0f, 255.0f };
    for (u32 k = 0; k < 4; ++k) {
        s32 fx = (cx[k] + 1024) >> 3, fz = (cz[k] + 1024) >> 3;
        fx = fx < 0 ? 0 : fx > 256 ? 256 : fx; fz = fz < 0 ? 0 : fz > 256 ? 256 : fz;
        const float ax = (float)fx * (1.0f / 256.0f), az = (float)fz * (1.0f / 256.0f);
        w[k][0] = (1.0f - ax) * (1.0f - az); w[k][1] = ax * (1.0f - az); w[k][2] = (1.0f - ax) * az; w[k][3] = ax * az;
        c[k][0] = (s32)(col[k] & 255u); c[k][1] = (s32)((col[k] >> 8) & 255u); c[k][2] = (s32)((col[k] >> 16) & 255u); c[k][3] = 0;
    }
    __asm__ volatile(
        "lqc2         $vf11, 0x00(%0)\n" "lqc2 $vf12, 0x10(%0)\n" "lqc2 $vf13, 0x20(%0)\n" "lqc2 $vf14, 0x30(%0)\n"
        "lqc2         $vf19, 0(%3)\n"
        "lqc2         $vf15, 0x00(%1)\n" "lqc2 $vf16, 0x10(%1)\n" "lqc2 $vf17, 0x20(%1)\n" "lqc2 $vf18, 0x30(%1)\n"
        "lqc2         $vf20, 0x00(%2)\n" "lqc2 $vf21, 0x10(%2)\n" "lqc2 $vf22, 0x20(%2)\n" "lqc2 $vf23, 0x30(%2)\n"
        "vitof0.xyz   $vf20, $vf20\n" "vitof0.xyz $vf21, $vf21\n" "vitof0.xyz $vf22, $vf22\n" "vitof0.xyz $vf23, $vf23\n"
        "vmulax.xyz   $ACC, $vf11, $vf15x\n" "vmadday.xyz $ACC, $vf12, $vf15y\n" "vmaddaz.xyz $ACC, $vf13, $vf15z\n" "vmaddw.xyz $vf15, $vf14, $vf15w\n"
        "vmulax.xyz   $ACC, $vf11, $vf16x\n" "vmadday.xyz $ACC, $vf12, $vf16y\n" "vmaddaz.xyz $ACC, $vf13, $vf16z\n" "vmaddw.xyz $vf16, $vf14, $vf16w\n"
        "vmulax.xyz   $ACC, $vf11, $vf17x\n" "vmadday.xyz $ACC, $vf12, $vf17y\n" "vmaddaz.xyz $ACC, $vf13, $vf17z\n" "vmaddw.xyz $vf17, $vf14, $vf17w\n"
        "vmulax.xyz   $ACC, $vf11, $vf18x\n" "vmadday.xyz $ACC, $vf12, $vf18y\n" "vmaddaz.xyz $ACC, $vf13, $vf18z\n" "vmaddw.xyz $vf18, $vf14, $vf18w\n"
        "vmul.xyz     $vf20, $vf20, $vf15\n" "vmul.xyz $vf21, $vf21, $vf16\n" "vmul.xyz $vf22, $vf22, $vf17\n" "vmul.xyz $vf23, $vf23, $vf18\n"
        "vmini.xyz    $vf20, $vf20, $vf19\n" "vmini.xyz $vf21, $vf21, $vf19\n" "vmini.xyz $vf22, $vf22, $vf19\n" "vmini.xyz $vf23, $vf23, $vf19\n"
        "vftoi0.xyz   $vf20, $vf20\n" "vftoi0.xyz $vf21, $vf21\n" "vftoi0.xyz $vf22, $vf22\n" "vftoi0.xyz $vf23, $vf23\n"
        "sqc2         $vf20, 0x00(%2)\n" "sqc2 $vf21, 0x10(%2)\n" "sqc2 $vf22, 0x20(%2)\n" "sqc2 $vf23, 0x30(%2)\n"
        : : "r"(s_cff), "r"(w), "r"(c), "r"(k255) : "memory");
    for (u32 k = 0; k < 4; ++k) col[k] = (col[k] & 0xFF000000u) | (u32)c[k][0] | (u32)c[k][1] << 8 | (u32)c[k][2] << 16;
#else
    for (u32 k = 0; k < 4; ++k) {
        s32 f[3];
        tile_factor(cx[k], cz[k], f);
        col[k] = scale_rgb(col[k], f);
    }
#endif
    turn_words(uv0, uv1, uv23);
}

/* The same for a quad of the tile model's vertex stream (stream: its first
 * group of three, 5 words each, host memory), each vertex's factor worked
 * out once per tile. w: the quad as a Gouraud polygon's words (indices at
 * 4, UVs at 5-7, colours at 8-11). */
void tv_quad_stream(const u32 *stream, u32 *w)
{
    need_cf();
    const u32 idx = w[4];
    for (u32 k = 0; k < 4; ++k) {
        const u32 vi = (idx >> (8 * k)) & 255u;
        if (s_vgen[vi] != s_gen) {
            const u32 *g = stream + 5 * (vi / 3), j = vi % 3;
            const s32 x = (s16)g[j];
            const s32 z = (s16)(j == 1 ? g[3] >> 16 : j == 2 ? g[4] : g[3]);
            s32 f[3];
            tile_factor(x, z, f);
            s_vf[vi][0] = (s16)f[0]; s_vf[vi][1] = (s16)f[1]; s_vf[vi][2] = (s16)f[2];
            s_vgen[vi] = s_gen;
        }
        const u32 c = w[8 + k];
        u32 out = c & 0xFF000000u;
        for (u32 ch = 0; ch < 3; ++ch) {
            const s32 v = (s32)((c >> (8 * ch)) & 255u) * s_vf[vi][ch] >> 8;
            out |= (u32)(v > 255 ? 255 : v) << (8 * ch);
        }
        w[8 + k] = out;
    }
    turn_words(&w[5], &w[6], &w[7]);
}

/* ---- ground objects ----
 * A ground object (the game's statics, drawn through the terrain's polygon
 * lists) takes the ground's colour factor at its position and a small tint
 * of its own (+-6%, a little warmer or cooler; hashed from where it
 * stands): a row of the same hangar
 * is no longer six exact copies, and it sits in the ground's patches. */
#define TV_STATICS 512
static s32 s_static_xz[TV_STATICS][2];
void tv_note_static(u32 entry, s32 world_x, s32 world_z)
{
    if (entry < TV_STATICS) { s_static_xz[entry][0] = world_x; s_static_xz[entry][1] = world_z; }
}

int tv_object(u32 entry)
{
    if (!tv_level() || entry >= TV_STATICS) return 0;
    const s32 x = s_static_xz[entry][0] + 128 * 2048, z = s_static_xz[entry][1] + 128 * 2048;   /* (the grid's corner) */
    s32 f[3];
    tv_factor(x, z, f);
    u32 h = (u32)(x >> 6) * 0x9E3779B1u ^ (u32)(z >> 6) * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 13;
    const s32 own = 256 + (s32)(h & 31) - 16;          /* (+-6%) */
    const s32 warm = (s32)((h >> 5) & 15) - 8;         /* (a little warmer or cooler: +-3%) */
    ++s_gen;
    for (int k = 0; k < 4; ++k) {
        s_cf[k][0] = (f[0] * (own + warm)) >> 8; s_cf[k][1] = (f[1] * own) >> 8; s_cf[k][2] = (f[2] * (own - warm)) >> 8;
    }
    s_cf_ok = 1; s_cff_ok = 0;
    s_turn = 0;
    return 1;
}
