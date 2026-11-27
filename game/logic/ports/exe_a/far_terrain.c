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
#include "logic/port.h"

#include <math.h>

#define FT_TILE        2048
#define FT_TILE_REACH  2200.0f   /* centre to farthest corner, with height */
#define FT_TILE_MIDDLE 1500      /* typical height of the tile's middle */
#define FT_CUT         28673     /* the game's terrain depth cut */
#define FT_MAX_POLYS   12288
#define FT_BUCKETS     1024
#define FT_BUDGET      (295000u * 5 / 2)   /* EE cycles: 2.5 ms */
#define FT_FIELD       4915200u            /* EE cycles in a 60 Hz field */

int g_view_distance;          /* 0 off, 1..3: 2x, 4x, 8x (AC3EXT.CFG) */

typedef struct { u32 w[13]; u16 depth; u8 n, fade; } FarPoly;

/* Tile models decoded once per map into native arrays (the guest layout
 * costs more to unpack than to project). */
typedef struct { float x, y, z; } FtVertex;
typedef struct { u8 idx[4]; u32 gouraud, uv0, uv1, uv23, rgbc, col[3]; } FtQuad;
typedef struct { u32 addr, v0, q0; u16 nv, nq; } FtModel;
#define FT_VPOOL 24576
#define FT_QPOOL 16384
static FtModel s_model[512];
static FtVertex s_vpool[FT_VPOOL];
static FtQuad s_qpool[FT_QPOOL];
static u32 s_vused, s_qused, s_key[3];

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
    if (s_vused + nverts > FT_VPOOL || s_qused + nq > FT_QPOOL) return NULL;
    m->addr = addr; m->v0 = s_vused; m->q0 = s_qused; m->nv = (u16)nverts; m->nq = 0;
    for (u32 g = 0; 3 * g < nverts; ++g) {
        const u32 at = stream + 4 + 20 * g;
        const u32 w0 = mem_r32(at), w1 = mem_r32(at + 4), w2 = mem_r32(at + 8);
        const u32 w3 = mem_r32(at + 12), w4 = mem_r32(at + 16);
        FtVertex *v = &s_vpool[s_vused + 3 * g];
        v[0].x = (s16)w0; v[0].y = (s16)(w0 >> 16); v[0].z = (s16)w3;
        v[1].x = (s16)w1; v[1].y = (s16)(w1 >> 16); v[1].z = (s16)(w3 >> 16);
        v[2].x = (s16)w2; v[2].y = (s16)(w2 >> 16); v[2].z = (s16)w4;
    }
    s_vused += nverts;
    for (u32 gouraud = 0; gouraud < 2; ++gouraud) {
        const u32 list = mem_r32(addr + (gouraud ? 16 : 12)), stride = gouraud ? 48u : 36u;
        s32 n = mem_r32s(list);
        if (n > 4096) n = 4096;
        for (s32 i = 0; i < n; ++i) {
            const u32 p = list + 4 + stride * (u32)i;
            const u32 indices = mem_r32(p + 16);
            FtQuad *q = &s_qpool[s_qused];
            int good = 1;
            for (u32 j = 0; j < 4; ++j) {
                q->idx[j] = (u8)(indices >> (8 * j));
                if (q->idx[j] >= nverts) good = 0;
            }
            if (!good) continue;
            q->gouraud = gouraud;
            q->uv0 = mem_r32(p + 20); q->uv1 = mem_r32(p + 24); q->uv23 = mem_r32(p + 28);
            q->rgbc = mem_r32(p + 32);
            if (gouraud) for (u32 k = 0; k < 3; ++k) q->col[k] = mem_r32(p + 36 + 4 * k);
            ++s_qused; ++m->nq;
        }
    }
    return m;
}

static void models_sync(u32 grid, u32 models, u32 table)
{
    if (s_key[0] == grid && s_key[1] == models && s_key[2] == table) return;
    s_key[0] = grid; s_key[1] = models; s_key[2] = table;
    for (u32 i = 0; i < 512; ++i) s_model[i].addr = 0;
    s_vused = s_qused = 0;
}

static FarPoly s_polys[FT_MAX_POLYS];
static u32 s_out[2][FT_MAX_POLYS * 13 + 4];
static u16 s_bucket_head[FT_BUCKETS], s_next[FT_MAX_POLYS];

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

void far_terrain(u32 position, u32 rings, s32 near_cut)
{
    const u32 t_start = ft_cycles();
    if (rings > 3) rings = 3;
    const u32 world = mem_r32(G_WORLD), map = world + 580;
    const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
    const u32 buf = mem_r32(mem_r32(G_SCENE) + 4) & 1u;
    const u32 ot_entry = (mem_r32(world + 16) + 4 + 4 * 4093) & 0x00FFFFFFu;
    if (!rings || !grid || !models) { display_far_list(ot_entry, s_out[buf], 0); return; }
    models_sync(grid, models, mem_r32(world + 600));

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
    float half_w = (float)(mem_r16s(view + 32) >> 1), half_h = (float)(mem_r16s(view + 34) >> 1);
    half_w /= squeeze;
    const float tan_x = 1.1f * half_w / h, tan_y = 1.1f * half_h / h;
    const float sec_x = sqrtf(1.0f + tan_x * tan_x), sec_y = sqrtf(1.0f + tan_y * tan_y);
    const float dqa = (float)(s16)gte_cfc2(27), dqb = (float)(s32)gte_cfc2(28);
    const s32 far_colour[3] = { (s32)gte_cfc2(21), (s32)gte_cfc2(22), (s32)gte_cfc2(23) };

    const float nearest = (float)near_cut - 64.0f;
    /* time budget: the reach shrinks while the last frames ran over it and
     * grows back while there is room (the fade always sits at the edge) */
    static float s_scale = 1.0f;
    const float full = (float)(FT_CUT << rings) - 128.0f;
    const float farthest = nearest + (full - nearest) * s_scale;
    const float fade_from = farthest - (farthest - nearest) * 0.25f;   /* last quarter fades out */
    const float reach = farthest + FT_TILE_REACH;
    const float fog_k = (float)(1 << gte_fog_shift);
    const float bucket_k = FT_BUCKETS / (reach - nearest + 4096.0f);

    u32 st_proj = 0;
    u32 count = 0, st_tiles = 0, st_verts = 0, st_quads = 0, st_bad = 0, st_back = 0;
    for (u32 i = 0; i < FT_BUCKETS; ++i) s_bucket_head[i] = 0xFFFF;

    const s32 cx = floor_div(camX, FT_TILE) + 128, cz = floor_div(camZ, FT_TILE) + 128;
    const s32 span = (s32)reach / FT_TILE + 2;
    /* rings of tiles outwards from the camera, so a full budget drops the farthest */
    for (s32 d = 0; d <= span && count < FT_MAX_POLYS; ++d) {
        for (s32 tz = cz - d; tz <= cz + d; ++tz) {
            const s32 step = (tz == cz - d || tz == cz + d) ? 1 : 2 * d;
            for (s32 tx = cx - d; tx <= cx + d; tx += step ? step : 1) {
                const float rx = (float)((tx - 128) * FT_TILE + FT_TILE / 2 - camX);
                const float rz = (float)((tz - 128) * FT_TILE + FT_TILE / 2 - camZ);
                if (rx * rx + rz * rz > reach * reach) continue;
                const float ry = (float)(lift - camY);
                const float depth = r[2][0] * rx + r[2][1] * ry + r[2][2] * rz;
                if (depth < nearest || depth >= farthest) continue;
                const float my = ry - FT_TILE_MIDDLE;
                const float vx = r[0][0] * rx + r[0][1] * my + r[0][2] * rz;
                const float vy = r[1][0] * rx + r[1][1] * my + r[1][2] * rz;
                const float vz = r[2][0] * rx + r[2][1] * my + r[2][2] * rz;
                if (fabsf(vx) > vz * tan_x + FT_TILE_REACH * sec_x || fabsf(vy) > vz * tan_y + FT_TILE_REACH * sec_y) continue;
                const u32 index = (u32)mem_r16s(grid + (u32)(512 * border(tz) + 2 * border(tx))) & 511u;
                if (!index) continue;
                const FtModel *m = model_of(index, mem_r32(models + 4 * index));
                if (!m) continue;
                ++st_tiles;
                const u32 t_tile = ft_cycles();
                const float ox = r[0][0] * rx + r[0][1] * ry + r[0][2] * rz;
                const float oy = r[1][0] * rx + r[1][1] * ry + r[1][2] * rz;
                const float oz = depth;

                /* project the tile's vertices */
                static u32 word[258];
                static float vzs[258];
                static u8 ok[258];
                const FtVertex *vs = &s_vpool[m->v0];
                for (u32 i = 0; i < m->nv; ++i) {
                    const float px = ox + r[0][0] * vs[i].x + r[0][1] * vs[i].y + r[0][2] * vs[i].z;
                    const float py = oy + r[1][0] * vs[i].x + r[1][1] * vs[i].y + r[1][2] * vs[i].z;
                    const float pz = oz + r[2][0] * vs[i].x + r[2][1] * vs[i].y + r[2][2] * vs[i].z;
                    vzs[i] = pz;
                    ok[i] = 0;
                    if (pz < 121.0f) continue;
                    const float inv = h / pz;
                    const float sx = ofx + px * inv * squeeze, sy = ofy + py * inv;
                    if (sx < -1024.0f || sx > 1023.0f || sy < -1024.0f || sy > 1023.0f) continue;
                    const s32 ix = (s32)(sx + 2048.0f) - 2048, iy = (s32)(sy + 2048.0f) - 2048;   /* floor */
                    word[i] = ((u32)ix & 0xFFFFu) | ((u32)iy << 16);
                    gte_note_vertex(word[i], sx, sy);
                    ok[i] = 1;
                }
                st_verts += m->nv;
                st_proj += ft_cycles() - t_tile;

                const FtQuad *qs = &s_qpool[m->q0];
                for (u32 i = 0; i < m->nq && count < FT_MAX_POLYS; ++i) {
                    const FtQuad *qd = &qs[i];
                    ++st_quads;
                    const u32 k0 = qd->idx[0], k1 = qd->idx[1], k2 = qd->idx[2], k3 = qd->idx[3];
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
                    /* fade: opaque until fade_from, gone at farthest */
                    u32 fade = 0;
                    if (zmax > fade_from) {
                        const float a = (farthest - zmax) / (farthest - fade_from);
                        if (a <= 0.02f) continue;
                        fade = (u32)(s32)(a * 128.0f);
                        if (fade < 1) fade = 1;
                        if (fade > 127) fade = 0;
                    }
                    /* depth cue from the quad's last-group vertex, as upstream */
                    const u32 last = AC3_MIN(3 * (k0 / 3) + 2, (u32)m->nv - 1);
                    float q = h * 65536.0f / (vzs[last] > 1.0f ? vzs[last] : 1.0f);
                    if (q > 131071.0f) q = 131071.0f;
                    q *= fog_k;                                   /* (view-distance haze) */
                    const float ir = (dqb + dqa * q) * (1.0f / 4096.0f);
                    const s32 ir0 = ir < 0.0f ? 0 : ir > 4096.0f ? 4096 : (s32)ir;
                    const u32 code = qd->rgbc & 0xFF000000u;
                    FarPoly *f = &s_polys[count];
                    if (qd->gouraud) {
                        f->w[0] = cue(qd->rgbc, ir0, far_colour);
                        f->w[1] = word[k0]; f->w[2] = qd->uv0;
                        f->w[3] = (cue(qd->col[0], ir0, far_colour) & 0xFFFFFFu) | code;
                        f->w[4] = word[k1]; f->w[5] = qd->uv1;
                        f->w[6] = (cue(qd->col[1], ir0, far_colour) & 0xFFFFFFu) | code;
                        f->w[7] = word[k2]; f->w[8] = qd->uv23;
                        f->w[9] = (cue(qd->col[2], ir0, far_colour) & 0xFFFFFFu) | code;
                        f->w[10] = word[k3]; f->w[11] = qd->uv23 >> 16;
                        f->n = 12;
                    } else {
                        f->w[0] = cue(qd->rgbc, ir0, far_colour);
                        f->w[1] = word[k0]; f->w[2] = qd->uv0;
                        f->w[3] = word[k1]; f->w[4] = qd->uv1;
                        f->w[5] = word[k2]; f->w[6] = qd->uv23;
                        f->w[7] = word[k3]; f->w[8] = qd->uv23 >> 16;
                        f->n = 9;
                    }
                    f->fade = (u8)fade;
                    u32 b = (u32)(s32)((zmax - nearest) * bucket_k);
                    if (b >= FT_BUCKETS) b = FT_BUCKETS - 1;
                    f->depth = (u16)b;
                    s_next[count] = s_bucket_head[b];
                    s_bucket_head[b] = (u16)count;
                    ++count;
                }
            }
        }
    }

    const u32 t_out = ft_cycles();
    /* far to near: [fade << 24 | length] then the GPU command words */
    u32 *o = s_out[buf], n_out = 0;
    for (s32 b = FT_BUCKETS - 1; b >= 0; --b)
        for (u32 i = s_bucket_head[b]; i != 0xFFFF; i = s_next[i]) {
            const FarPoly *f = &s_polys[i];
            o[n_out++] = ((u32)f->fade << 24) | f->n;
            for (u32 j = 0; j < f->n; ++j) o[n_out++] = f->w[j];
        }
    display_far_list(ot_entry, o, n_out);
#ifdef _EE
    {
        /* frames of the game's 60 per second: one missed (the previous call
         * more than 1.25 fields ago) pulls the reach in, as does running over
         * the budget; otherwise it creeps back out */
        static u32 s_last;
        const u32 now = ft_cycles(), spent = now - t_start, interval = t_start - s_last;
        s_last = t_start;
        const int missed = interval > FT_FIELD * 5 / 4 && interval < FT_FIELD * 4;
        if (missed || spent > FT_BUDGET) s_scale = s_scale * 0.9f < 0.25f ? 0.25f : s_scale * 0.9f;
        else if (spent < FT_BUDGET * 3 / 4) s_scale = s_scale * 1.01f > 1.0f ? 1.0f : s_scale * 1.01f;
    }
#endif
#ifdef AC3_TEST_SCRIPT
    {
        extern void rt_log(const char *fmt, ...);
        static u32 calls;
        if (!(calls++ % 120))
            rt_log("far: tiles %u verts %u quads %u bad %u back %u; proj %u us, out %u us\n", st_tiles, st_verts, st_quads,
                   st_bad, st_back, st_proj / 295, (ft_cycles() - t_out) / 295),
            rt_log("far: %u us, %u polys, %u words, near %d far %d (x%d%%), fc %d %d %d, dq %d %d, h %d ofs %d %d\n",
                   (ft_cycles() - t_start) / 295, count, n_out,
                   (s32)nearest, (s32)farthest, (s32)(s_scale * 100), far_colour[0], far_colour[1], far_colour[2], (s32)dqa, (s32)dqb,
                   (s32)h, (s32)ofx, (s32)ofy);
    }
#endif
}

/* Builds the PC renderer's shoreline mesh upstream: nothing to do here. */
void water_shore(void) {}
