/*
 * logic/seat.h - the second player's place (seat.c).
 */
#ifndef AC3_LOGIC_SEAT_H
#define AC3_LOGIC_SEAT_H

#include "logic/port.h"

extern int g_seat;                      /* whose turn it is: 0 the first player's (always, but where seat_turn says otherwise), 1 the second's */
void seat_turn(int whose);              /* what is the player's is this one's from here on, slot 0 his aircraft */
void seat_reset(void);                  /* a mission begins: nobody has joined */
bool seat_taken(void);                  /* the second player flies */
u32  seat_slot(void);                   /* the wingman whose aircraft he has, or would get; 0: there is none */
void seat_pad(void);                    /* a frame's second pad (flow/frame.c) */
void seat_before_ai(void);              /* around the AI's step (ai.c): it thinks for his aircraft too, but does not move it */
void seat_after_ai(void);
void seat_relations(void);              /* before and after relations_update (step5.c) */
void seat_relations_done(void);
u32  seat_shooter(u32 e);               /* the first word of e's record, for the one who fires: with his slot's own number */
s32  seat_shown(void);                  /* the slot the second player looks at, -1: ahead */
#endif
