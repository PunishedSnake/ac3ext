/*
 * logic/tile_sets.h - the ground of maps of our own (tile_sets.c,
 * docs/MAP_FORMAT.md): the library of tile sets the builder made from the
 * player's disc (TILES.BIN), and the map that is put together from them.
 */
#ifndef AC3_LOGIC_TILE_SETS_H
#define AC3_LOGIC_TILE_SETS_H

#include "ac3/tile_model.h"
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

/* What a set's tiles are and how they go together (tools/ac3lib/tile_guide.py) */
enum TileGroup { TG_SEA, TG_SHALLOWS, TG_COAST, TG_PLAINS, TG_FOREST, TG_HILLS, TG_MOUNTAINS, TG_RIVERS, TG_DESERT, TG_SNOW, TG_CITY,
                 TG_TOWERS, TG_INDUSTRY, TG_HARBOUR, TG_AIRFIELD, TG_ROADS, TG_FACILITIES, TG_UNDERGROUND, TILE_GROUPS };
enum { GUIDE_KINDS = 14, KIND_TILES = 13, SWATCH = 16, SWATCH_UNEVEN = 0x100, GUIDE_STAMPS = 40, NO_KIND = 255, SKY_BYTES = 312 };
typedef struct TileKind { u8 group, count; s16 high; u16 tile[KIND_TILES], swatch; } TileKind;            /* a kind of ground: tiles that are all of it (y down) */
typedef struct TileStamp { u8 x, z, w, h, kind, group, spare[2]; } TileStamp;                       /* a structure on the set's map, on ground of a kind */
typedef struct TileNote { u8 group, corner[4], often; } TileNote;                                  /* corner: the kinds at x + 2 z; often: on the game's map */
typedef struct TileGuide {
    u8  kinds, stamps;
    u16 spare;
    u8  sky[SKY_BYTES];                                                                              /* its mission's descriptor: haze, sky, sun */
    TileKind kind[GUIDE_KINDS];
    TileStamp stamp[GUIDE_STAMPS];
    u16 swatch[GUIDE_KINDS][SWATCH * SWATCH];                                                       /* the kind as the map lays it: TileKind.swatch & 255 squares a side */
    TileNote note[];                                                                                 /* a tile each */
} TileGuide;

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
typedef struct MapSet { s16 record; u16 first, count; u8 page0, pages; TileRecord *tiles; TileGuide *guide; } MapSet;   /* (tiles first .. first + count - 1) */
/* A tile made here from others: turned, or the border of two (their numbers
 * a, b). They take numbers from 2,047 down. */
enum { MADE_NOTHING, MADE_TURNED, MADE_BORDER };
enum { MADE_MOST = 1200, TURN_MIRROR = 4 };
typedef struct MadeTile { u8 what, how; u16 a, b; } MadeTile;                 /* how: quarter turns clockwise, after TURN_MIRROR; or which corners are b's */
typedef struct OwnMap {
    bool on;                       /* the game flies over it */
    bool as_mission;               /* the mission's own tiles under their own numbers: its changes to the map hold */
    u8   nsets, npages;
    u32  born;                                          /* another one with each map */
    u16  nmade;
    u16  ntiles, nnormals;         /* (tiles: the next free number, so 1 with none) */
    s16  level;                    /* the height all the sets' seas lie at (y down) */
    u32  used;                     /* bytes of the extra memory */
    MapSet set[TILE_SETS];
    MadeTile made[MADE_MOST];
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
u32  map_made(MadeTile m);                              /* its number, made now if it is not there; 0: no room */
MadeTile map_recipe(u32 number);                        /* MADE_NOTHING: one of the game's */
u32  map_turned(u32 number, u32 turns, bool mirror);    /* the tile turned on from how it is; the number itself if that is nothing */
enum { NO_CORNER = 32767 };
/* its polygons, for a picture of it; how many */
typedef struct TilePolygon { s16 at[4][3]; u8 uv[4][2], rgb[4][3]; u16 page, clut; u8 corners, raw; } TilePolygon;
u32  map_polygons(u32 number, TilePolygon *to, u32 most);
void map_corners(u32 number, s16 high[4]);               /* how high (y down) it is at its corners, x + 2 z; NO_CORNER: nothing is there */
/* its group, and the kinds at its corners: set * 16 + kind; NO_KIND: none */
u32  map_note(u32 number, u8 corner[4]);
/* The map's memory has room for more than tiles: a mission's records (one
 * place, MAP_RECORDS bytes), and what a unit needs. They go with the map. */
enum { MAP_RECORDS = 0x4000 };
u8  *map_records(u32 *guest);
u8  *map_room(u32 size, u32 *guest);                    /* NULL: it is full */
void map_room_back(u32 guest);                  /* the newest piece again */
bool map_memory_left(void);                     /* for the rest of the game, and a random map's work */
bool map_sky(u32 record, u8 sky[SKY_BYTES]);            /* any set of the library */
bool map_sea(u32 set, u16 sea[4]);                      /* a set's open sea in this map's numbers (TileSetRecord.sea) */
bool map_read_grid(u32 record, u32 set, u16 *grid);     /* the game's own map of a set, in this map's numbers */
void map_lights(void);                                  /* a picture: the sets' pulsing lights as they are now */
void map_tint(u32 set, const float rgb[3]);              /* before map_haze: a set's palettes in another light, 1: as they are */
void map_haze(const u8 rgb[3]);                         /* the colour the distance fades to: the palettes' shades */

/* Hooks. A mission's pack is unpacked (its descriptor at v): what was asked
 * for with map_ask takes its ground's place. */
void map_ask(bool (*make)(void));                       /* called then; NULL: nothing any more */
extern u32 g_editor_beat[];                          /* pictures of the paused world the editor has shown (map_editor.c) */
void map_again(void);                               /* a map made anew in the middle of its flight is there to be drawn */
void map_unpacked(u32 v);
u32  map_normals(void);                                 /* the planes' normals of its polygons, 8 bytes each */

#endif
