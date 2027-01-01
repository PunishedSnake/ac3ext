/*
 * ports/exe_c/terrain_tiles.c - the ground near the camera: the tiles of the
 * grid the view's outline covers (terrain_outline.c), each to VU1 whole
 * (ports/exe_a/far_terrain.c). 8005E4CC, 80061768 and 8005E6DC of the
 * original, which cut every tile's polygons up on the CPU.
 */
#include "logic/draw.h"
#include "ac3/bit_scan.h"
#include "ac3/zone.h"
#include "logic/terrain_variety.h"
#include "ac3/tile_model.h"

#define K_TILE_ORIGIN_X (0x800BD068u)
#define K_TILE_ORIGIN_Z (0x800BD06Cu)
#define K_NEAR_VU_DEPTH (7288 + 2400 + 512)     /* from here on a tile is never too near for the plain program */
#define K_TILE_REACH 2400                      /* a tile's centre to its farthest corner, with height */
#define K_GUARD 600                            /* pixels from the centre a tile may reach there */
int near_vu_begin(void);
int near_vu_tile_two(u32 index, u32 addr, V3 at, const V3 *other, int clip);
void near_vu_again(void);
void near_vu_end(int main);
s32 terrain_bound(u32 index, u32 addr);

int g_tv_tile;                 /* what is drawn now has TERRAIN VARIETY changes (terrain_polygons.c) */
u32 g_tiles_lost;              /* (cumulative) no room for them, or no model */

/* the outline's fields (guest memory, terrain_outline.c) */
enum { O_HEIGHT = 4, O_GRID_X = 56, O_GRID_Z = 60, O_PART_X = 64, O_PART_Z = 68, O_X = 72, O_Z = 76, O_COLUMNS = 88, O_ROWS = 92, O_MASKS = 96 };

/* past the map's edge its outer eight rows and columns go on */
static inline s32 on_map(u32 at)
{
    s32 v = (s16)at;
    if (v < 0) v &= 7;
    return v >= 256 ? (v & 7) | 248 : v;
}

/* A tile (its model's number, its centre in the view's space). One wholly in
 * front of the camera whose corners stay well inside the GS's coordinate
 * range (2x and 3x targets keep inside +-2047) goes to the plain program,
 * one about the camera to the program that cuts (vu1_clip.vsm). */
static inline bool is_whole(V3 at, s32 radius, s32 h)
{
    const s32 nearest = at.z - radius;
    return nearest >= K_NEAR_VU_DEPTH - K_TILE_REACH ||
           (nearest > 256 && (AC3_ABS(at.x) + radius) * h < K_GUARD * nearest && (AC3_ABS(at.y) + radius) * h < K_GUARD * nearest);
}
/* other: where it lies for the tick's own picture, if the lists are for both */
static void draw_tile(u32 index, u32 model, V3 at, const V3 *other, s32 h, s32 grid_x, s32 grid_z)
{
    const s32 radius = AC3_MAX(K_TILE_REACH, terrain_bound(index, model));
    if (at.z + radius <= 0 && (!other || other->z + radius <= 0)) return;       /* behind the camera, all of it */
    const bool whole = is_whole(at, radius, h) && (!other || is_whole(*other, radius, h));
    g_tv_tile = tv_tile(grid_x, grid_z, index, model);
    if (!near_vu_tile_two(index, model, at, other, !whole)) ++g_tiles_lost;
}

/* an outline's tiles: the bits of its rows, and a tile's place from the middle of its grid */
typedef struct { u32 grid_x, grid_z, part_x, part_z, x, z, rows, wide, at; s32 y; V3 from; } Tiles;
static Tiles tiles_of(u32 outline, s32 origin_x, s32 origin_z)
{
    const u32 columns = AC3_MIN(mem_r32(outline + O_COLUMNS), 32u), origin = G_SCRATCH + 20;
    v3_long_put(origin, v3(origin_x + 31744, mem_r32s(mem_r32(G_WORLD) + 100), origin_z + 31744));
    apply_rot_matrix_lv(origin, origin);
    return (Tiles){ .grid_x = mem_r32(outline + O_GRID_X), .grid_z = mem_r32(outline + O_GRID_Z),
                    .part_x = mem_r32(outline + O_PART_X) - 1024u, .part_z = mem_r32(outline + O_PART_Z) - 1024u,
                    .x = mem_r32(outline + O_X), .z = mem_r32(outline + O_Z), .rows = mem_r32(outline + O_ROWS),
                    .wide = columns < 32 ? (1u << columns) - 1 : ~0u, .at = outline + O_MASKS,
                    .y = (s16)(0u - mem_r32(outline + O_HEIGHT)), .from = v3_long_at(origin) };
}
/* the tile at x, z of the map's grid, which goes on past its edges; in the view that is set */
static inline V3 tile_at(const Tiles *t, u32 x, u32 z)
{
    const V3 to = in_view(v3((s16)(((x - t->grid_x) << 11) - t->part_x), t->y, (s16)(((z - t->grid_z) << 11) - t->part_z)));
    return v3(t->from.x + to.x, t->from.y + to.y, t->from.z + to.z);
}
static inline u32 tiles_row(const Tiles *t, u32 row) { return mem_r32(t->at + 4 * row) & t->wide; }

/* One ground for two pictures: the tiles either camera sees, each where both
 * have it. (Few lie in one outline alone: 1 to 4 of 180.) */
OtherEye g_other_eye;
static void draw_for_two(const Tiles *t, u32 grid, u32 models, s32 h)
{
    static struct { u32 x, z; V3 at; } pick[1024];
    u32 n = 0;
    for (u32 row = 0; row < t->rows; ++row)
        for (u32 bits = tiles_row(t, row); bits && n < AC3_COUNT(pick); bits &= bits - 1) {
            const u32 x = t->grid_x + t->x + ac3_low_bit(bits), z = t->grid_z + t->z + row;
            pick[n].x = x; pick[n].z = z; pick[n++].at = tile_at(t, x, z);
        }
    s16 rot[9];
    memcpy(rot, geom.rot, sizeof rot);
    memcpy(geom.rot, g_tick_view.rot, sizeof rot);
    const Tiles o = tiles_of(g_other_eye.outline, g_other_eye.origin_x, g_other_eye.origin_z);
    memcpy(geom.rot, rot, sizeof rot);
    for (u32 row = 0; row < o.rows; ++row)
        for (u32 bits = tiles_row(&o, row); bits && n < AC3_COUNT(pick); bits &= bits - 1) {
            const u32 x = o.grid_x + o.x + ac3_low_bit(bits), z = o.grid_z + o.z + row;
            const u32 column = x - t->grid_x - t->x, line = z - t->grid_z - t->z;
            if (line < t->rows && column < 32 && tiles_row(t, line) >> column & 1u) continue;
            pick[n].x = x; pick[n].z = z; pick[n++].at = tile_at(t, x, z);
        }
    for (u32 i = 0; i < n; ++i) {
        const s32 column = on_map(pick[i].x), line = on_map(pick[i].z);
        const u32 index = mem_r16(grid + 512u * (u32)line + 2u * (u32)column) & g_tile_mask;
        if (!index) continue;
        const V3 to = turned(g_tick_view.rot, v3((s16)(((pick[i].x - o.grid_x) << 11) - o.part_x), o.y, (s16)(((pick[i].z - o.grid_z) << 11) - o.part_z)));
        const V3 other = v3(o.from.x + to.x, o.from.y + to.y, o.from.z + to.z);
        if (pick[i].at.z >= g_terrain_near_cut && other.z >= g_terrain_near_cut) continue;
        draw_tile(index, mem_r32(models + 4 * index), pick[i].at, &other, h, column, line);
    }
}

u32 terrain_draw(u32 map, u32 outline, u32 orderTable, u32 packets)
{
    geom_far(2096, 2096, 2096);
    extern int g_second_view;
    if (g_ground == GROUND_AGAIN) { if (!g_second_view) near_vu_again(); goto state; }       /* (the list has both views' tiles) */
    if (near_vu_begin()) {
        const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
        const s32 h = (s32)read_geom_screen();
        const Tiles t = tiles_of(outline, mem_r32s(K_TILE_ORIGIN_X), mem_r32s(K_TILE_ORIGIN_Z));
        if (g_ground == GROUND_TWO) draw_for_two(&t, grid, models, h);
        else for (u32 row = 0; row < t.rows; ++row) {
            const u32 z = t.grid_z + t.z + row, line = grid + 512u * (u32)on_map(z);
            for (u32 bits = tiles_row(&t, row); bits; bits &= bits - 1) {
                const u32 x = t.grid_x + t.x + ac3_low_bit(bits);
                const s32 column = on_map(x);
                const u32 index = mem_r16(line + 2u * (u32)column) & g_tile_mask;
                if (!index) continue;
                const V3 at = tile_at(&t, x, z);
                if (at.z >= g_terrain_near_cut) continue;
                draw_tile(index, mem_r32(models + 4 * index), at, NULL, h, column, on_map(z));
            }
        }
        g_tv_tile = 0;
    }
    near_vu_end(!g_second_view);
state:;
    const u32 run = gr_pos();
    dr_state(0xE1000228u);
    return dr_link(orderTable + 16376, run, packets);
}
