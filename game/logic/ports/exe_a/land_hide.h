/*
 * ports/exe_a/land_hide.h - what the land itself hides (part of far_terrain.c)
 *
 * Low in a canyon the walls hide most of the map, and the far tiles behind
 * them still cost the EE, VU1 and the GS all of their work. A ray from the eye
 * that passes under the ground somewhere has gone through its surface on the
 * way there: the land is one surface without holes, and the eye is above it.
 * So a tile is hidden when every ray to its highest point passes, over the
 * middle of some nearer tile, under the lowest point there.
 *
 * In a plane that stands upright across the view, a ray keeps its place
 * sideways (sideways / forward) and its rise (height / forward), whatever the
 * camera's pitch and roll. The columns of that plane keep the highest rise
 * that the tiles around the eye close off. All roundings go the safe way: a
 * tile that hides counts with the circle inside its middle and its far edge, a tile
 * that is asked for with the circle around it and its near edge.
 *
 * Only middles that opaque faces fill (far_land_floor), higher than the eye,
 * hide anything. Above the map's
 * highest point nothing is asked at all.
 */
#ifndef AC3_LAND_HIDE_H
#define AC3_LAND_HIDE_H
enum { HIDE_COLS = 128, HIDE_TILES = 10 };   /* (tiles around the eye: nearer than the game's own terrain fade) */
static struct { float fx, fz, x, z, y, scale, side, stretch, rise[HIDE_COLS]; int on; } s_hide;
u32 g_hide_views, g_hide_walls, g_hide_asked, g_hide_tiles;      /* (cumulative: pictures with walls about, tiles that hide, tiles asked for, tiles hidden) */
int far_land_floor(u32 index);

static void hide_begin(const u16 *grid, const float r[3][3], s32 cam_x, s32 cam_y, s32 cam_z, s32 lift, float tan_x, float tan_y, s32 top)
{
    s_hide.on = 0;
    const float eye = (float)(cam_y - lift);                     /* (y down: the ground at 0, the eye below 0) */
    if (!grid || !(eye > (float)top + 16.0f)) return;            /* (over everything) */
    const float ahead = sqrtf(r[2][0] * r[2][0] + r[2][2] * r[2][2]);
    if (ahead < 0.5f) return;
    const float fx = r[2][0] / ahead, fz = r[2][2] / ahead;
    float side = 0.0f;
    for (int i = 0; i < 4; ++i) {                                /* the picture's corners */
        const float a = i & 1 ? tan_x : -tan_x, b = i & 2 ? tan_y : -tan_y;
        const float x = r[2][0] + a * r[0][0] + b * r[1][0], z = r[2][2] + a * r[0][2] + b * r[1][2];
        const float w = x * fx + z * fz, v = fabsf(z * fx - x * fz);
        if (w < 0.25f) return;
        if (v > side * w) side = v / w;
    }
    s_hide.fx = fx; s_hide.fz = fz; s_hide.x = (float)cam_x; s_hide.z = (float)cam_z; s_hide.y = eye;
    s_hide.side = side; s_hide.scale = (float)HIDE_COLS / (2.0f * side); s_hide.stretch = sqrtf(1.0f + side * side);
    for (int i = 0; i < HIDE_COLS; ++i) s_hide.rise[i] = -1e9f;
    const s32 cx = floor_div(cam_x, FT_TILE) + 128, cz = floor_div(cam_z, FT_TILE) + 128;
    const float in = 512.0f;                                     /* the circle inside a tile's middle (FM_MIDDLE) */
    u32 walls = 0;
    for (s32 tz = cz - HIDE_TILES; tz <= cz + HIDE_TILES; ++tz) {
        const float z = (float)((tz - 128) * FT_TILE + FT_TILE / 2 - cam_z);
        const u16 *const row = grid + 256 * (u32)border(tz);
        for (s32 tx = cx - HIDE_TILES; tx <= cx + HIDE_TILES; ++tx) {
            const float x = (float)((tx - 128) * FT_TILE + FT_TILE / 2 - cam_x);
            const float w = x * fx + z * fz, v = z * fx - x * fz;
            if (w < (float)FT_TILE || fabsf(v) > side * w + in) continue;
            const s32 floor_y = far_land_floor(row[border(tx)]);
            if (!((float)floor_y < eye - 16.0f)) continue;       /* (no wall, or no higher than the eye) */
            const float rise = (eye - (float)floor_y) / (w + in), inv = s_hide.scale / w;
            s32 a = (s32)ceilf((v - in) * inv + 0.5f * HIDE_COLS), b = (s32)floorf((v + in) * inv + 0.5f * HIDE_COLS);
            a = AC3_MAX(a, 0); b = AC3_MIN(b, HIDE_COLS);
            for (; a < b; ++a) if (rise > s_hide.rise[a]) s_hide.rise[a] = rise;
            ++walls;
        }
    }
    s_hide.on = walls != 0;
    g_hide_views += walls != 0; g_hide_walls += walls;
}

/* x, z: the tile's centre from the eye; top: its highest point; around: how
 * far its corners reach from the centre, flat */
static int hidden(float x, float z, s32 top, float around)
{
    const float w = x * s_hide.fx + z * s_hide.fz, v = z * s_hide.fx - x * s_hide.fz;
    if (w < 4.0f * around) return 0;
    ++g_hide_asked;
    const float up = s_hide.y - (float)top, rise = up > 0.0f ? up / (w - around) : up / (w + around);
    const float inv = s_hide.scale / w, half = around * s_hide.stretch;
    const s32 a = AC3_MAX((s32)floorf((v - half) * inv + 0.5f * HIDE_COLS), 0), b = AC3_MIN((s32)floorf((v + half) * inv + 0.5f * HIDE_COLS), HIDE_COLS - 1);
    if (a > b) return 0;                                         /* (beside the picture: others say so) */
    for (s32 i = a; i <= b; ++i) if (!(s_hide.rise[i] > rise)) return 0;
    ++g_hide_tiles;
    return 1;
}
#endif
