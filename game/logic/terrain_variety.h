/* logic/terrain_variety.h - TERRAIN VARIETY: the tiled ground broken up
 * (terrain_variety.c). */
#ifndef AC3_TERRAIN_VARIETY_H
#define AC3_TERRAIN_VARIETY_H
#include "ac3/types.h"

/* the setting: 0 off, 1 colour, 2 colour and texture turns */
int tv_level(void);
/* the next tile: its grid cell (0..255) and model (index, address); 1 if
 * anything changes on it (tv_quad then) */
int tv_tile(s32 tile_x, s32 tile_z, u32 index, u32 model);
/* the current tile's position (tv_tile's tile_x, tile_z) */
int tv_tile_pos(s32 *tx, s32 *tz);
/* one of the current tile's quads: its corners' positions in the tile
 * (x, z: -1024..1024), its UV words (uv0, uv1 with the page, uv2 | uv3 << 16)
 * and colours (corner 0..3, the code byte in col[0] kept) */
void tv_quad(const s32 cx[4], const s32 cz[4], u32 *uv0, u32 *uv1, u32 *uv23, u32 col[4]);
/* the same for a quad given as a Gouraud polygon's 12 words (w: indices at
 * 4, UVs at 5-7, colours at 8-11), its tile model's vertex stream in host
 * memory (the first group of three, 5 words a group) */
void tv_quad_stream(const u32 *stream, u32 *w);
/* the macro colour at a world position (x, z in world units): a factor per
 * channel, 256 = 1 (far_mesh.c bakes the same into the far land) */
void tv_factor(s32 x, s32 z, s32 f[3]);
/* ground objects: where each static entry stands (world units), and the
 * next one to draw (by entry): 1 if its colours change (tv_quad then) */
void tv_note_static(u32 entry, s32 world_x, s32 world_z);
int tv_object(u32 entry);
/* tile_x, tile_z of the entries terrain_tile_list writes (by entry) */
void tv_note_entry(u32 entry, s32 tile_x, s32 tile_z);
void tv_entry(u32 entry, s32 *tile_x, s32 *tile_z);

#endif
