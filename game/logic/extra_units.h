/*
 * logic/extra_units.h - aircraft of ours in the story's missions (extra_units.c).
 */
#ifndef AC3_LOGIC_EXTRA_UNITS_H
#define AC3_LOGIC_EXTRA_UNITS_H

#include "logic/port.h"

enum { EXTRA_AHAB, EXTRA_ACE, EXTRAS };
u32  extra_units(u32 count);            /* units_parse: how many aircraft there are with ours */
bool extra_record(u32 i);               /* a slot's record, if it is one of ours */
u32  extra_slot(u32 who);               /* 0: there is no place for him in this mission */
typedef struct {
    u8  plane;                          /* by the lists' numbers (wing_planes.h) */
    u8  side;                           /* own_mission.h: SIDE_ALLY, SIDE_ENEMY */
    u8  skill;                          /* 0 to 3: the game's four kinds of pilot */
    u8  pilot;                          /* the number the crew has him by, 255: none */
    s16 points;                         /* hit points; 0: the type's */
    s32 at[3];
    u16 turn;
    u8  seeks;                          /* the slot he goes for from the start, 255: whoever is near */
} ExtraUnit;
bool extra_comes(u32 who, const ExtraUnit *how);        /* false: his aircraft cannot be had */
void extra_goes(u32 who);
void extra_begins(void);                /* the mission's aircraft are set up (mission_init.c) */
#endif
