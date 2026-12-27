/*
 * logic/skins.h - the aircraft of an ace who has been shot down, for the player
 * (skins.c).
 */
#ifndef AC3_LOGIC_SKINS_H
#define AC3_LOGIC_SKINS_H

#include "logic/aces.h"

enum { SKIN_FIRST = 160 };              /* its number in the lists of aircraft: this and the ace's; one the player has got only */

const Ace *skin(s32 id);                /* NULL: another aircraft, or its ace has not been shot down */
s32  skin_base(s32 id);                 /* the game's aircraft it is; any other number as it is */
u32  skins_on(s32 base, u8 *id, u32 most);      /* those the player has of an aircraft; how many */
s32  skins_last(void);                  /* the highest number there can be */

void skin_wear(s32 id);                 /* the player takes it; 0: none */
s32  skin_worn(void);
/* the hangar of the story, where a skin is no aircraft of the list's */
void skin_hangar_opens(s32 base);
bool skin_hangar_step(s32 base, u32 repeat);    /* up, down; true if it is another one now */
s32  skin_hangar(void);                 /* the one that is shown, 0: the aircraft as it is */

bool skin_shown(s32 id, u32 to);        /* its model in the place of its aircraft's, which is there (hangar) */
void skin_measures(s32 id, u8 *measures);       /* the hangar's 24 bytes */
void skin_models(u32 pack);             /* the flight: the player's twelve models are there, not yet relocated */
bool skin_ahab(s32 id, u8 *model);      /* the second player's in Versus: the library's model as own_mission.c wants it, painted; its texture is there */
u32  skin_record(u32 at);               /* ... and room for its performance; the end of it */
u32  skin_flying(u32 record, bool ahab);        /* its performance instead of its aircraft's: the player's, or the second player's (Versus) */
#endif
