/*
 * logic/tile_sets.h - the ground of maps of our own (tile_sets.c,
 * docs/MAP_FORMAT.md): the library of tile sets the builder made from the
 * player's disc (TILES.BIN), and the map that is put together from them.
 */
#ifndef AC3_LOGIC_TILE_SETS_H
#define AC3_LOGIC_TILE_SETS_H

#include "ac3/types.h"
#include "tile_pages.h"

/* a set as TILES.BIN has it (tools/ac3lib/tileset.py) */
typedef struct TileSetRecord {
    u32 id;
    u8  missions[8];               /* who flies over it, 255: nobody */
    u16 tiles, pages;
    u8  haze[4];
    u32 tiles_at, tiles_size, grid_at, palettes_at, normals_at;
    u16 normals, lights;
    u32 quads, vertices;
    u16 page[16], levels[16];
    u16 sea[4];                    /* its open sea: even x, odd x of an even row, then of an odd one; 0: none */
    s16 level, spare2;             /* that sea's height, or its lowest ground's (y down) */
} TileSetRecord;

/* a tile's own record at the start of a set's tiles */
typedef struct TileRecord {
    u32 at;
    u16 quads;
    u8  vertices, water;           /* 0 to 255: how much of it is water */
    s16 top, foot;                 /* y down */
    u8  rgb[3], pages;
} TileRecord;

u32 tile_library(void);                                 /* the sets there are; 0: no TILES.BIN */
const TileSetRecord *tile_set_record(u32 k);
s32 tile_set_of_mission(u32 mission);                   /* -1: it has none */
s32 tile_set_by_id(u32 id);

/* The map being flown, or edited: up to TILE_SETS sets, 2,047 tiles. */
typedef struct MapSet { s16 record; u16 first, count; u8 page0, pages; TileRecord *tiles; } MapSet;   /* (tiles first .. first + count - 1) */
typedef struct OwnMap {
    bool on;                       /* the game flies over it */
    bool as_mission;               /* the mission's own tiles under their own numbers: its changes to the map hold */
    u8   nsets, npages;
    u16  ntiles, nnormals;         /* (tiles: the next free number, so 1 with none) */
    s16  level;                    /* the height all the sets' seas lie at (y down) */
    u32  used;                     /* bytes of the extra memory */
    MapSet set[TILE_SETS];
} OwnMap;
extern OwnMap g_map;

enum MapTrouble { MAP_FINE, MAP_NO_LIBRARY, MAP_NO_MEMORY, MAP_TOO_MANY_SETS, MAP_TOO_MANY_TILES, MAP_READ_ERROR };
enum { MAP_LEVEL_OF_SET = 32767 };                      /* (map_begin: as the first set has it) */
enum MapTrouble map_begin(s16 level);                   /* an empty map, no tiles, nothing on it */
enum MapTrouble map_add_set(u32 record);                /* all of its tiles, under the next free numbers */
void map_end(void);                                     /* back to the disc's maps */
const TileRecord *map_tile(u32 number);                 /* NULL: no such tile */
s32  map_tile_set(u32 number);                          /* which of g_map.set it is of; -1 */
u16 *map_grid(void);                                    /* 256 x 256 numbers, row by row along z */
u16 *map_second_grid(void);                             /* another one, to look at or to work in */
void map_show(bool second);                             /* which of the two the world has (in flight) */
bool map_sea(u32 set, u16 sea[4]);                      /* a set's open sea in this map's numbers (TileSetRecord.sea) */
bool map_read_grid(u32 record, u32 set, u16 *grid);     /* the game's own map of a set, in this map's numbers */
void map_lights(void);                                  /* a picture: the sets' pulsing lights as they are now */
void map_haze(const u8 rgb[3]);                         /* the colour the distance fades to: the palettes' shades */

/* Hooks. A mission's pack is unpacked (its descriptor at v): what was asked
 * for with map_ask takes its ground's place. */
void map_ask(bool (*make)(void));                       /* called then; NULL: nothing any more */
void map_unpacked(u32 v);
u32  map_normals(void);                                 /* the planes' normals of its polygons, 8 bytes each */

#endif
