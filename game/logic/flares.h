/*
 * logic/flares.h - the player's flares (flares.c, FLARES).
 */
#ifndef AC3_LOGIC_FLARES_H
#define AC3_LOGIC_FLARES_H

#include "logic/port.h"

enum { PUFF_FLARE = 11 };               /* its kind among the replay's moving puffs (the game has 0 to 10) */

u8   flares_carried(s32 type);          /* pairs an aircraft of that number has */
void flares_fit(void);                  /* a flight begins */
void flares_reset(void);                /* none in the air: a replay begins */
u32  flares_buttons(u32 buttons);       /* the pad's, once a read: L3 + R3 taken out of it */
bool flares_his(void);                  /* the second player asked for some */
void flares_tick(void);                 /* a tick, of a replay too */
void flares_throw(u32 i);               /* an enemy's, two pairs (dogfight.c) */
void flares_put(u32 pos, u32 vel);      /* one more (the replay's record) */
void flares_launched(u32 weapon);       /* a new weapon in its place */
void weapons_forget(u32 slot);          /* those after him lose him */
void flares_decoy(void);                /* before the weapons act */
s32  cloud_turn(u32 weapon, s32 most);  /* ... and how fast, in a cloud */
bool flares_lead(u32 weapon, u32 lead); /* where a fooled one steers */
void flares_draw(void);
void flares_count_draw(u32 lines);      /* the HUD's line, over so many of the weapon's name */
#endif
