/*
 * ports/exe_a/land_hide.h - what the land itself hides (part of far_terrain.c)
 *
 * Low in a canyon the walls hide most of the map, and the far tiles behind
 * them still cost the EE, VU1 and the GS all of their work. A ray from the eye
 * that passes under the ground somewhere has gone through its surface on the
 * way there: the land is one surface without holes, and the eye is above it.
 * So a tile is hidden when every ray to its highest point passes, over some
 * nearer tile or the middle of one, under the lowest point there.
 *
 * In a plane that stands upright across the view, a ray keeps its place
 * sideways (sideways / forward) and its rise (height / forward), whatever the
 * camera's pitch and roll. The columns of that plane keep the highest rise
 * that the tiles around the eye close off. All roundings go the safe way: a
 * tile that hides counts with the circle inside it and its far edge, a tile
 * that is asked for with the circle around it and its near edge.
 *
 * Only what opaque faces fill (far_land_floor), higher than the eye, hides
 * anything. Above the map's
 * highest point nothing is asked at all.
 */
#ifndef AC3_LAND_HIDE_H
#define AC3_LAND_HIDE_H
enum { HIDE_COLS = 128, HIDE_TILES = 10 };   /* (tiles around the eye) */
#define HIDE_DEPTH ((float)(11 * FT_TILE))   /* what hides lies nearer than this, what is asked for farther */
typedef struct { float fx, fz, x, z, y, scale, side, stretch, rise[HIDE_COLS]; int on; } Hide;
static Hide s_hides[2];                  /* (two: the ground for both pictures of a tick) */
u32 g_hide_views, g_hide_walls, g_hide_asked, g_hide_tiles;      /* (cumulative: pictures with walls about, tiles that hide, tiles asked for, tiles hidden) */
int far_land_floor(u32 index, int whole);

static void hide_begin(Hide *h, const u16 *grid, const float r[3][3], s32 cam_x, s32 cam_y, s32 cam_z, s32 lift, float tan_x, float tan_y, s32 top)
{
    h->on = 0;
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
    h->fx = fx; h->fz = fz; h->x = (float)cam_x; h->z = (float)cam_z; h->y = eye;
    h->side = side; h->scale = (float)HIDE_COLS / (2.0f * side); h->stretch = sqrtf(1.0f + side * side);
    for (int i = 0; i < HIDE_COLS; ++i) h->rise[i] = -1e9f;
    const s32 cx = floor_div(cam_x, FT_TILE) + 128, cz = floor_div(cam_z, FT_TILE) + 128;
    u32 walls = 0;
    for (s32 tz = cz - HIDE_TILES; tz <= cz + HIDE_TILES; ++tz) {
        const float z = (float)((tz - 128) * FT_TILE + FT_TILE / 2 - cam_z);
        const u16 *const row = grid + 256 * (u32)border(tz);
        for (s32 tx = cx - HIDE_TILES; tx <= cx + HIDE_TILES; ++tx) {
            const float x = (float)((tx - 128) * FT_TILE + FT_TILE / 2 - cam_x);
            const float w = x * fx + z * fz, v = z * fx - x * fz;
            if (w < (float)FT_TILE || w > HIDE_DEPTH - (float)(FT_TILE / 2) || fabsf(v) > side * w + (float)(FT_TILE / 2)) continue;
            const float inv = h->scale / w;
            for (int whole = 0; whole < 2; ++whole) {            /* its middle, and all of it: the circle inside either */
                const s32 floor_y = far_land_floor(row[border(tx)], whole);
                if (!((float)floor_y < eye - 16.0f)) continue;   /* (open, or no higher than the eye) */
                const float in = whole ? (float)(FT_TILE / 2) : 512.0f, rise = (eye - (float)floor_y) / (w + in);
                s32 a = (s32)ceilf((v - in) * inv + 0.5f * HIDE_COLS), b = (s32)floorf((v + in) * inv + 0.5f * HIDE_COLS);
                a = AC3_MAX(a, 0); b = AC3_MIN(b, HIDE_COLS);
                for (; a < b; ++a) if (rise > h->rise[a]) h->rise[a] = rise;
                ++walls;
            }
        }
    }
    h->on = walls != 0;
    g_hide_views += walls != 0; g_hide_walls += walls;
}

/* x, z: the tile's centre from the eye; top: its highest point; around: how
 * far its corners reach from the centre, flat */
static int hidden(const Hide *h, float x, float z, s32 top, float around)
{
    const float w = x * h->fx + z * h->fz, v = z * h->fx - x * h->fz;
    const float near_edge = w - around;
    if (near_edge < HIDE_DEPTH) return 0;
    ++g_hide_asked;
    const float up = h->y - (float)top, rise = up > 0.0f ? up / near_edge : up / (w + around);
    /* (its corners: (v + dv) / (w + dw) is off v / w by no more than around * stretch / near_edge) */
    const float at = v * h->scale / w + 0.5f * HIDE_COLS, half = around * h->stretch * h->scale / near_edge;
    const s32 a = AC3_MAX((s32)floorf(at - half), 0), b = AC3_MIN((s32)floorf(at + half), HIDE_COLS - 1);
    if (a > b) return 0;                                         /* (beside the picture: others say so) */
    for (s32 i = a; i <= b; ++i) if (!(h->rise[i] > rise)) return 0;
    ++g_hide_tiles;
    return 1;
}
#endif
