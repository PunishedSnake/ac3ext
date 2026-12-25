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
int near_vu_tile(u32 index, u32 addr, s32 ox, s32 oy, s32 oz, int clip);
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
static void draw_tile(u32 index, u32 model, V3 at, s32 h, s32 grid_x, s32 grid_z)
{
    const s32 radius = AC3_MAX(K_TILE_REACH, terrain_bound(index, model));
    if (at.z + radius <= 0) return;            /* behind the camera, all of it */
    const s32 nearest = at.z - radius;
    bool whole = nearest >= K_NEAR_VU_DEPTH - K_TILE_REACH;
    if (!whole && nearest > 256)
        whole = (AC3_ABS(at.x) + radius) * h < K_GUARD * nearest && (AC3_ABS(at.y) + radius) * h < K_GUARD * nearest;
    g_tv_tile = tv_tile(grid_x, grid_z, index, model);
    if (!near_vu_tile(index, model, at.x, at.y, at.z, !whole)) ++g_tiles_lost;
}

u32 terrain_draw(u32 map, u32 outline, u32 orderTable, u32 packets)
{
    geom_far(2096, 2096, 2096);
    if (near_vu_begin()) {
        const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
        const u32 grid_x = mem_r32(outline + O_GRID_X), grid_z = mem_r32(outline + O_GRID_Z);
        const u32 part_x = mem_r32(outline + O_PART_X) - 1024u, part_z = mem_r32(outline + O_PART_Z) - 1024u;
        const s32 y = (s16)(0u - mem_r32(outline + O_HEIGHT)), h = (s32)read_geom_screen();
        const u32 origin = G_SCRATCH + 20;
        v3_long_put(origin, v3(mem_r32s(K_TILE_ORIGIN_X) + 31744, mem_r32s(mem_r32(G_WORLD) + 100), mem_r32s(K_TILE_ORIGIN_Z) + 31744));
        apply_rot_matrix_lv(origin, origin);
        const V3 from = v3_long_at(origin);
        const u32 rows = mem_r32(outline + O_ROWS), columns = AC3_MIN(mem_r32(outline + O_COLUMNS), 32u);
        const u32 wide = columns < 32 ? (1u << columns) - 1 : ~0u;
        for (u32 row = 0; row < rows; ++row) {
            const u32 z = mem_r32(outline + O_Z) + row, line = grid + 512u * (u32)on_map(grid_z + z);
            for (u32 bits = mem_r32(outline + O_MASKS + 4 * row) & wide; bits; bits &= bits - 1) {
                const u32 x = mem_r32(outline + O_X) + ac3_low_bit(bits);
                const s32 column = on_map(grid_x + x);
                const u32 index = mem_r16(line + 2u * (u32)column) & g_tile_mask;
                if (!index) continue;
                const V3 to = in_view(v3((s16)((x << 11) - part_x), y, (s16)((z << 11) - part_z)));
                if (from.z + to.z >= g_terrain_near_cut) continue;
                draw_tile(index, mem_r32(models + 4 * index), v3(from.x + to.x, from.y + to.y, from.z + to.z), h, column, on_map(grid_z + z));
            }
        }
        g_tv_tile = 0;
    }
    extern int g_second_view;
    near_vu_end(!g_second_view);
    const u32 run = gr_pos();
    dr_state(0xE1000228u);
    return dr_link(orderTable + 16376, run, packets);
}
