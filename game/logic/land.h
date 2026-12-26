/*
 * logic/land.h - ground that fits (land.c): kinds of ground at the corners of
 * the map's squares, and the tiles that go with them. The Mission Builder's
 * brushes, its borders and its random maps (docs/MISSION_BUILDER.md).
 */
#ifndef AC3_LOGIC_LAND_H
#define AC3_LOGIC_LAND_H

#include "logic/tile_sets.h"

/* A kind of ground of the map being made: its set * 16 + its number there
 * (TileGuide.kind). NO_KIND: none, a structure's corner. */
bool land_learn(void);                              /* the map's sets have changed; false: no memory */
void land_forget(void);
u32  land_kinds(u8 *kinds, u32 most);               /* all there are, the seas first, then by height */
const TileKind *land_kind(u8 kind);                 /* NULL: no such kind */
u8   land_sea(void);                                /* the map's own; NO_KIND */

typedef void (*LandPut)(u32 at, u16 tile);          /* square at (256 z + x) becomes tile: the caller's grid */
/* A brush: corners within radius squares (halves: 0 one corner) of a corner
 * become the kind; what lies about them is made to fit. */
void land_paint(const u16 *grid, s32 cx, s32 cz, float radius, u8 kind, u32 seed, LandPut put);
/* w x h squares from x, z have been put down: the squares about them are made to fit. */
void land_edges(const u16 *grid, s32 x, s32 z, s32 w, s32 h, u32 seed, LandPut put);

/* Another tile of the same city that goes with what lies about the square; 0: this one is of none. */
u16 land_city(u16 tile, const u16 *grid, s32 x, s32 z, u32 seed);

/* A whole map from a number */
enum LandForm { FORM_ISLANDS, FORM_ISLAND, FORM_COAST, FORM_BAY, FORM_LAKES, FORM_INLAND, LAND_FORMS };
typedef struct LandPlan {
    u32 seed;
    s16 set;                                        /* of g_map.set: whose kinds and structures */
    s16 sea;                                        /* the set whose sea lies about it where that has none; -1 */
    u8  form, land, height, city, buildings;        /* LandForm; the others 0 to 10 */
    bool as_flown;                                  /* the land's own map cut up and joined again, where it has no rule */
} LandPlan;
bool land_has_rule(u32 set);                        /* its kinds border on one another: hills, a coast */
bool land_random(const LandPlan *plan, u16 *grid);  /* false: no memory */

#endif
