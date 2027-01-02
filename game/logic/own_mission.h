/*
 * logic/own_mission.h - the units and the task of a mission of the player's
 * own (own_mission.c, docs/MISSION_BUILDER.md): any aircraft or ground unit of
 * the game over any map, from UNITS.BIN (tools/ac3lib/unitset.py).
 */
#ifndef AC3_LOGIC_OWN_MISSION_H
#define AC3_LOGIC_OWN_MISSION_H

#include "ac3/types.h"

/* A unit as the map file keeps it */
enum UnitSide { SIDE_ALLY, SIDE_ENEMY, SIDE_NEUTRAL, UNIT_SIDES };
enum UnitOrder { ORDER_PATROL, ORDER_ATTACK, ORDER_ESCORT, ORDER_HOLD, UNIT_ORDERS };
enum { UNIT_TARGET = 1 };
enum { OWN_UNITS = 62, OWN_AIR = 30, OWN_GROUND = 32, NOBODY = 255, WAVES = 6 };
typedef struct OwnUnit {
    u8  kind, type;                 /* UnitModel's; kind 255: no unit */
    u8  side, order;
    s16 x, z;                       /* sixteens of the world's units */
    s16 up;                         /* fours of them above the sea; a ground unit stands on the ground */
    u8  turn, armour;               /* 256 the full turn, 0 north, 64 east; hit points: 0 half, 1 the type's, 2 twice, 3 four times */
    u8  wave, flags;                /* there from the start (0), or once the wave before is down; UNIT_TARGET */
    u8  like, spare;                /* of a type from another game: its stand-in for who has not got it, a type of this game + 1; else 0 */
} OwnUnit;                          /* 16 bytes */

enum GoalKind { GOAL_FREE, GOAL_ALL, GOAL_TARGETS, GOAL_DEFEND, GOAL_SURVIVE, GOAL_REACH, GOALS };
typedef struct OwnGoal {
    u8  kind, minutes, lives, radius;   /* minutes: 0 no limit (survive, defend: how long); radius: thousands of units */
    s16 x, z;                       /* the place to reach */
    s16 start_x, start_z;           /* where the player begins; heading as a unit's; his height as a unit's (0: 1600 ft) */
    u8  start_turn, start;          /* start 0: he has no such place yet */
    s16 start_up;
} OwnGoal;                          /* 16 bytes */

typedef struct OwnMission { OwnGoal goal; u32 units; OwnUnit unit[OWN_UNITS]; } OwnMission;
extern OwnMission g_own_mission;

/* The library: one of each unit the game has */
enum { UNIT_FLIES, UNIT_STANDS, UNIT_HOVERS };
typedef struct UnitModel {
    u8  kind, type, squares, palettes;
    u32 model_at, model_size, texture_at, palettes_at;
    u16 radius; u8 details, spare;
    u32 detail_at[4];
    u8  def[44], hit[16], flight[48], arms[24], more[20], mind[32], has;
    u8  group; char name[30];       /* of one from another game of the player's (type 128 on, tools/ac3lib/ac2.py): its group + 1, its name; else 0 */
} UnitModel;                        /* 256 bytes */
static inline bool unit_texture_valid(const UnitModel *m)
{
    return (m->squares == 1 || m->squares == 4) && m->palettes && m->palettes <= 8;
}
static inline bool unit_record_valid(const UnitModel *m)
{
    if (!m || !unit_texture_valid(m) || !m->details || m->details > sizeof m->detail_at / sizeof m->detail_at[0] ||
        m->model_size < 28 || m->model_size > 0x200000u || m->detail_at[0] != 0 ||
        m->model_at > 0x7fffffffu - m->model_size || m->texture_at > 0x7fffffffu - 8192u * m->squares ||
        m->palettes_at > 0x7fffffffu - 32u * m->palettes) return false;
    for (u32 d = 0; d < m->details; ++d)
        if ((m->detail_at[d] & 3) || m->detail_at[d] > m->model_size - 28 ||
            (d && m->detail_at[d] <= m->detail_at[d - 1])) return false;
    return true;
}
bool unit_geometry_valid(const UnitModel *m, const u8 *model);
void unit_models_retry(void);
u32  unit_models(void);             /* 0: there is no UNITS.BIN */
const UnitModel *unit_model(u32 n);
s32  unit_model_of(u32 kind, u32 type);         /* -1 */
s32  unit_model_for(const OwnUnit *u);          /* of a unit on a map, or of its stand-in; -1 */
/* What it is and is called: its group, and its name in the player's language */
enum UnitGroup { UG_FIGHTERS, UG_ATTACKERS, UG_LARGE, UG_HELICOPTERS, UG_DEFENCES, UG_SHIPS, UG_BUILDINGS, UNIT_GROUPS };
const char *own_unit_sign(u32 slot);    /* what the HUD writes beside the mark of one with a name of its own; NULL: the type's sign */
u32  unit_group(u32 n);
const char *unit_name(u32 n);
bool unit_from_disc(void *to, u32 at, u32 size);        /* a part of UNITS.BIN */
void unit_polygons_to(const UnitModel *m, u8 *model, u32 page, u32 u, u32 v, const u16 *clut);
void unit_pointers_to(const UnitModel *m, u8 *model, u32 guest, u32 at[4]);
u8  *unit_picture(u32 n);           /* its model read from the disc, for the editor's lists: free() it. detail 0's words from its own start */

/* Units of the mission being flown */
s32  own_highest(void);              /* how far the map's hills and houses rise above its lowest ground, units */
bool own_mission_on(void);          /* a map of our own that has units or a task */
u32  own_mission_file(u32 file);    /* mission_init.c: the mission file at file, with our units in it */
void own_mission_wait(void);        /* it is there, its clock does not run yet */
void own_mission_begin(void);       /* the flight begins: who is there from the start wakes */
void own_mission_tick(void);
s32  own_start_up(void);            /* how high he begins */
void own_mission_place(void);       /* the player to where he begins */
bool own_unit_show(u32 i, bool alive);          /* the editor: unit i of g_own_mission is where it says; false: no room for its model */
void own_unit_hide(u32 i);
u32  own_unit_slot(u32 i);          /* 0: it has none */
void own_mission_forget(void);      /* the map is another one */
/* What there is to say about the task: a line for the HUD, and how it stands */
enum { TASK_ON, TASK_WON, TASK_LOST, TASK_ERROR };
void own_task_draw(void);            /* the task's line in the HUD */

#endif
