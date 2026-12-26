/*
 * logic/seat.h - the second player's place (seat.c).
 */
#ifndef AC3_LOGIC_SEAT_H
#define AC3_LOGIC_SEAT_H

#include "logic/port.h"

extern int g_seat;                      /* whose turn it is: 0 the first player's (always, but where seat_turn says otherwise), 1 the second's */
void seat_turn(int whose);              /* what is the player's is this one's from here on, slot 0 his aircraft */
void seat_reset(void);                  /* a mission begins: nobody has joined */
bool seat_has(u32 slot);                /* that is his */
bool seat_taken(void);                  /* the second player flies */
u32  seat_slot(void);                   /* the wingman whose aircraft he has, or would get; 0: there is none */
void seat_pad(void);                    /* a frame's second pad (flow/frame.c) */
void seat_before_ai(void);              /* around the AI's step (ai.c): it thinks for his aircraft too, but does not move it */
void seat_after_ai(void);
void seat_relations(void);              /* before and after relations_update (step5.c) */
void seat_relations_done(void);
u32  seat_shooter(u32 e);               /* the first word of e's record, for the one who fires: with his slot's own number */
const char *seat_special(u32 *left, bool *bright);      /* in his turn: the name of what is on his button, if it is to be shown */
u32  seat_weapon(void);
u32  seat_ahab(void);                   /* the slot of his aircraft, whoever flies it; 0 */
u32  seat_who(void);                    /* his slot */
u32  seat_flares(u32 *left);            /* ticks for which their number is shown */
s32  seat_shown(void);
u32  ahab_own(void), ahab_plane(void), ahab_type(void);      /* his aircraft (wingmen.c) */
const char *seat_name(u32 slot);        /* what the HUD writes beside it: NEMO, AHAB, an ace; NULL: as the game has it */
const char *nemo_sign(void);            /* the first player's aircraft if it is of another game; NULL */
extern u8 g_pad_two[2];                  /* the slot the second player looks at, -1: ahead */
#endif
