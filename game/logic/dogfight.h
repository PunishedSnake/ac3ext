/*
 * logic/dogfight.h - how aircraft fight: the enemy's (ENEMIES), and wingmen
 * with an order (dogfight.c).
 */
#ifndef AC3_LOGIC_DOGFIGHT_H
#define AC3_LOGIC_DOGFIGHT_H

#include "logic/port.h"

/* special weapons an aircraft that is not the player's can have */
enum { SPECIAL_NONE, SPECIAL_SALVO, SPECIAL_MIRV, SPECIAL_LASER, SPECIAL_SHORT, SPECIAL_GROUND, SPECIAL_OSL, SPECIAL_BOMB, SPECIALS };
void special_launch(u32 i, u32 target, u32 what);
u32  special_of(s32 type);                      /* what an aircraft of that number has */

/* the enemy's */
void enemies_reset(void);                       /* a mission begins */
bool cloud_cover(u32 pos);                      /* they are, and that place is in a cloud: what is there is harder to lock on to and to follow */
s32  cloud_reach(s32 reach, u32 pos);           /* a missile's reach for one who is there */
bool enemies_fight(void);                       /* they are aggressive in this mission, on this level */
void enemies_tick(void);                        /* before the weapons act: flares, and who is gone */
void enemies_launched(u32 n);                   /* a new weapon in the n-th place */
bool enemy_goal(u32 i);                         /* ai_goals: whom it goes for; false: as the mission has it */
bool enemy_joins(u32 i);                        /* ai_missile: one more missile at a target that has one coming */
s32  enemy_patience(u32 i, s32 briefed);        /* how long a target has to be in front before a missile leaves */
bool enemy_fired(u32 i, u32 target);            /* a missile leaves; true: a special weapon has, in its place */

/* both */
bool fight_low(u32 i);                          /* ai_goals: it may go below the height the mission keeps it at */
bool fight_flies(u32 i);                        /* a behaviour's flight; false: as the game has it */
u32  fight_doing(u32 i);
s32  fight_push(u32 i, s32 most);               /* ai_speed: how fast its speed may change */
s32  fight_gun(u32 i);                          /* ai_gun: 1 fire, 0 do not, -1 the game's own rule */
bool fight_fires_near(u32 i);                   /* ai_weapons: a missile in the gun's reach too */
#endif
