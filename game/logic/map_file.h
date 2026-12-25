/*
 * logic/map_file.h - a map of the Mission Builder as a file (MAPnnn.AC3M,
 * docs/MAP_FORMAT.md): which tile sets, by their ids, and the grid. No tile and
 * no picture of the game is in it, so a map can be given to anybody.
 */
#ifndef AC3_LOGIC_MAP_FILE_H
#define AC3_LOGIC_MAP_FILE_H

#include "ac3/types.h"
#include "logic/own_mission.h"
#include "logic/tile_sets.h"

#define MAP_FILE_NAME "MAP%03d.AC3M"
enum { MAP_FILES = 40, MAP_FILE_VERSION = 2, MAP_FILE_SETS = 8, MAP_CELLS = 256 * 256 };

typedef struct MapFile {
    char magic[4];                 /* "AC3M" */
    u32  version, size, crc;       /* (of the whole file; of all after this) */
    char name[24];
    u8   mission, sets;            /* whose sky, light and distance it has */
    s16  level;                    /* the height all the sets' seas are put at */
    u32  set_id[MAP_FILE_SETS];
    u16  set_tiles[MAP_FILE_SETS]; /* (their numbers follow one another from 1 on) */
    s32  x, z;                     /* where its maker was last, in units; his heading, 4096 the full turn */
    s16  turn, aircraft;
    u32  cells;                    /* words of the grid as packed, behind this */
    u8   time, weather;            /* OwnSky (own_sky.h); of version 1 all from here on is 0 */
    u16  made;                     /* tiles made for it: MadeTile each, behind the grid; after them u32 how many units, and those */
    OwnGoal goal;
} MapFile;                         /* 128 bytes */

/* The most a file can be, and one written into to; its size. */
#define MAP_FILE_MOST (sizeof(MapFile) + 2 * MAP_CELLS + 2 * MAP_CELLS / 0x4000 + 16 + sizeof(MadeTile) * MADE_MOST + 4 + sizeof(OwnUnit) * OWN_UNITS)
u32  map_file_write(u8 *to, MapFile head, const u16 *grid, const MadeTile *made, const OwnUnit *units);       /* (units: OWN_UNITS of them, those without a kind left out) */
/* Whether it is one, and whole; its head. */
bool map_file_ok(const u8 *file, u32 size, MapFile *head);
bool map_file_grid(const u8 *file, u32 size, u16 *grid);
/* the rest of it: head.made tiles, and the units (OWN_UNITS places, in the order saved: those that fly from 0, the others from OWN_AIR) */
bool map_file_more(const u8 *file, u32 size, MadeTile *made, OwnUnit *units);

#endif
