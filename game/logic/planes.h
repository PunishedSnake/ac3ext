/*
 * logic/planes.h - aircraft of another game of the player's that he can fly
 * (planes.c; tools/ac3lib/planes.py makes PLANES.BIN).
 */
#ifndef AC3_LOGIC_PLANES_H
#define AC3_LOGIC_PLANES_H

#include "logic/port.h"

enum { PLANE_FIRST = 37 };              /* their numbers in the lists begin after the game's 1 to 36 */

typedef struct Plane {
    char model[16], name[24], whole[32];
    u8  like, family, version, tls, spare;      /* like: the game's aircraft whose place it takes (sounds, runways, records); tls: its charges */
    u8  choice[12], pad[7];             /* guns and weapons as the hangar's table has them (80111A54h) */
    u8  measures[24], flying[140], def[168], tips[16];
    u32 hangar_at, hangar_size, model_at, model_size, pictures_at, pictures_size, flight_at, flight_size;
    u8  rest[164];
} Plane;                                /* 640 bytes */

void planes_retry(void);
u32  planes(void);                      /* 0: there is no PLANES.BIN */
const Plane *plane(s32 id);             /* of a list's number; NULL: one of the game's own */
s32  plane_next(s32 now, s32 by, bool (*ok)(s32));      /* the one after (by 1) or before (-1) it in a list of all of them, the aces' (skins.c) at its end; ok may be NULL */
u32  plane_board(s32 id);               /* the player takes this one; its number for the game comes back */
void plane_arm(void);                   /* its usual gun and weapon, for a flight that no hangar comes before */
s32  plane_boarded(void);               /* the number in the lists of what he has */
const Plane *plane_flown(void);         /* NULL: one of the game's own */
const char *plane_model(s32 id), *plane_name(s32 id), *plane_maker(s32 id);

/* the hangar */
bool plane_shown(s32 id);               /* pictures and model for the hangar's window: false, take the game's */
bool plane_read(u32 guest, u32 at, u32 size);     /* a part of the file */
u32  plane_choice(u32 aircraft, u32 k); /* byte k of its row of guns and weapons */
/* the flight */
void plane_pictures(u32 room);          /* after the pack's own; room: memory that is free then */
u32  plane_models(u32 at);              /* there instead of the pack's; their end, 0: none */
u32  plane_definition(u32 at);
u32  plane_flying(void);                /* its performance record, 0: the game's */
u32  plane_tips(u32 e);                 /* its wingtips if e is the player, 0: by the type */
#endif
