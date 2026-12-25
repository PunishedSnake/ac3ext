/* game_consts.h - guest addresses of global variables (generated from upstream globals.hpp) */
#ifndef AC3_GAME_CONSTS_H
#define AC3_GAME_CONSTS_H

#define K_GP 0x800BCB74u  /* the program's $gp */
#ifndef G_GROUND_SLOTS
#define G_GROUND_SLOTS 0x800BCE4Cu
#endif
#ifndef G_EXIT
#define G_EXIT 0x800BCE50u
#endif
#ifndef G_WORLD
#define G_WORLD 0x800BCE54u
#endif
/* flag 44 of overlay 2's screens beyond the game's own values (o2_screens.c) */
#define O2_SIM_OPTIONS 12
#define O2_SIM_OPTIONS_OPEN 13
#define O2_SIM_FREE_FLIGHT 14
#define O2_SIM_FREE_FLIGHT_OPEN 15
#define O2_SIM_BUILDER 16
#define O2_SIM_BUILDER_OPEN 17
#define O2_CHOICE_BUILDER 5             /* the simulator's menu (its state + 126); 4 is what the game calls coming back from a dialog */

#ifndef G_SLOTS
#define G_SLOTS 0x800BCE5Cu
#endif
/* Scene fields named for Free Flight (logic/free_flight.h). */
#define SC_MISSION  0x38C   /* s16: mission number, 0..59 */
#define SC_AIRCRAFT 0x38E   /* s16: the player's aircraft, 1..36 */
#ifndef G_SCENE
#define G_SCENE 0x800BCE60u
#endif
#ifndef G_MISSION_DATA
#define G_MISSION_DATA 0x800BCEACu
#endif
#ifndef G_MISSION
#define G_MISSION 0x800BCEB4u
#endif
#ifndef G_AI_INFO
#define G_AI_INFO 0x800BCEC0u
#endif
#ifndef G_LINK_COUNT
#define G_LINK_COUNT 0x800BCEF1u
#endif
#ifndef G_SLOT_RECORDS
#define G_SLOT_RECORDS 0x800BCEF8u
#endif
#ifndef G_GROUND_RECORDS
#define G_GROUND_RECORDS 0x800BCEFCu
#endif
#ifndef G_LINKS
#define G_LINKS 0x800BCF0Cu
#endif
#ifndef G_LINK_FLAGS
#define G_LINK_FLAGS 0x800BCF18u
#endif
#ifndef G_WEAPONS
#define G_WEAPONS 0x800BD080u
#endif
#ifndef G_PLAYER
#define G_PLAYER 0x800BD094u
#endif
#ifndef G_TRAILS
#define G_TRAILS 0x800BD0B0u
#endif
#ifndef G_PLAYER_INV_ROT
#define G_PLAYER_INV_ROT 0x800C6EA0u
#endif
#ifndef G_NEAR_DIST
#define G_NEAR_DIST 0x800C6EC4u
#endif
#ifndef G_NEAR_ANGLE
#define G_NEAR_ANGLE 0x800C6EC0u
#endif
#ifndef G_FAR_DIST
#define G_FAR_DIST 0x800C6EC8u
#endif
#ifndef G_RELATION
#define G_RELATION 0x800C6ED0u
#endif
#ifndef G_SLOT_FLAGS
#define G_SLOT_FLAGS 0x800C6FD0u
#endif
#ifndef G_WRECK_TIMER
#define G_WRECK_TIMER 0x800C70D0u
#endif
#ifndef G_VOICES
#define G_VOICES 0x800C5830u
#endif
#ifndef G_PAIRS
#define G_PAIRS 0x800C6D80u
#endif
#ifndef G_CURRENT_TARGET
#define G_CURRENT_TARGET 0x800C6D6Eu
#endif
#ifndef G_SIN_COS
#define G_SIN_COS 0x800104ACu
#endif
#ifndef G_ATAN_TABLE
#define G_ATAN_TABLE 0x8001A4B0u
#endif
#ifndef G_ATAN_OCTANT
#define G_ATAN_OCTANT 0x800234B8u
#endif
#ifndef G_SQRT_TABLE
#define G_SQRT_TABLE 0x800B6DD4u
#endif
#ifndef G_SCRATCH
#define G_SCRATCH 0x1F800000u
#endif

#endif
