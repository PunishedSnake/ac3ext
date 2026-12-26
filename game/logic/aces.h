/*
 * logic/aces.h - named enemies who come when a condition is met (aces.c,
 * docs/ACES.md).
 */
#ifndef AC3_LOGIC_ACES_H
#define AC3_LOGIC_ACES_H

#include "logic/port.h"

typedef struct Ace Ace;
const Ace *ace_of_mission(s32 mission);         /* NULL: nobody comes there */
#endif
