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

void skin_shown(s32 id, u32 to, u32 bytes); /* 0 clears the selector paint, otherwise paint before relocation */
void skin_preview_fade(u32 weight);
void skin_measures(s32 id, u8 *measures);       /* the hangar's 24 bytes */
void skin_models(u32 pack, u32 bytes);             /* the flight: the player's twelve models are there, not yet relocated */
struct UnitModel;
bool skin_ahab(s32 id, const struct UnitModel *m, u8 *model); /* Versus paints its existing unit in place */
u32  skin_record(u32 at);               /* ... and room for its performance; the end of it */
u32  skin_flying(u32 record, bool ahab);        /* its performance instead of its aircraft's: the player's, or the second player's (Versus) */
#endif
