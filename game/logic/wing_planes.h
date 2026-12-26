/*
 * logic/wing_planes.h - aircraft for the wingmen that the mission has not got
 * (wing_planes.c).
 */
#ifndef AC3_LOGIC_WING_PLANES_H
#define AC3_LOGIC_WING_PLANES_H

#include "logic/paint.h"
#include "logic/port.h"

/* The lists' numbers: the game's 1 to 36, of which the last six are other fits
 * of earlier ones, and the other game's after them (planes.h). */
u32  wing_kind(u32 id);                 /* the game's type it flies as, without those six */
const char *wing_plane_name(u32 id);
s32  wing_plane_lib(u32 id);            /* the unit library's number of it; -1: it has none */
void wing_planes_want(const u8 *id, u32 n);         /* those the hangar has chosen (6 at most, 0: none), and */
bool wing_planes_ahead(void);           /* a little more of them (pantry.c); false: all are there */

typedef struct { u8 number; s16 type; u32 flight; } WingPlane;      /* its number among the mission's models, its type, its performance record */
/* for the aircraft in a slot, whose own performance record is `flight`; false: there is no such model, or no room */
bool wing_plane_put(u32 slot, u32 id, u32 flight, WingPlane *out);
bool wing_plane_painted(u32 slot, u32 id, u32 flight, const Paint *paint, WingPlane *out);        /* in other colours */
void wing_plane_off(u32 slot);          /* it has one of the mission's again */
void wing_planes_end(void);             /* the mission's memory begins anew */
#endif
