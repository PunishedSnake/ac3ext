/*
 * logic/versus.h - two players against each other (versus.c, docs/MODES.md,
 * "Versus").
 */
#ifndef AC3_LOGIC_VERSUS_H
#define AC3_LOGIC_VERSUS_H

#include "logic/port.h"

enum VersusMode { VERSUS_DUEL, VERSUS_HUNT, VERSUS_MODES };
typedef struct Versus {
    u8  mode, minutes, to, skill;       /* to: a duel is over at so many hits; skill: the enemies', 0 to 3 */
    bool points;                        /* a hunt is decided by points, not by how many */
    s16 set, plane[2];                  /* the place, as a tile set; Nemo's aircraft and Ahab's, by the lists' numbers */
} Versus;
extern Versus g_versus;

bool versus_place_ok(u32 set);          /* open sky: not in Geofront's tunnels, a cave, space or the net */
bool versus_start(void);                /* the page's START */
void versus_off(void);
bool versus_on(void);                   /* a match is being set up, or flown */
void versus_wait(void);                 /* the simulator's menu is to open the page by itself */
bool versus_waits(void);                /* (once) */

/* the match */
void versus_deal(void);                 /* the flight is there: who begins where, who the enemies are */
void versus_begin(void);                /* its clock runs */
void versus_tick(void);
u32  versus_ahab(void);                 /* the slot of the second player's aircraft; 0: there is no match */
bool versus_sides(void);                /* they are each other's enemies */
u32  versus_prey(u32 unit);             /* the slot an enemy goes for */
void versus_down(u32 slot, u32 by);     /* a unit has been shot down by the one in slot by */
bool versus_falls(void);                /* he whose turn it is has nothing left, or flew into something: he goes on from elsewhere */
bool versus_spared(void);               /* he has just come back: nothing hurts him */
void versus_draw(void);                 /* the HUD's line, and how it ended */
#endif
