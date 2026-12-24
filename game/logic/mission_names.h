/*
 * logic/mission_names.h - places and paths of the missions
 * (mission_names.c).
 */
#ifndef AC3_LOGIC_MISSION_NAMES_H
#define AC3_LOGIC_MISSION_NAMES_H

#include "ac3/types.h"

enum { MISSION_NAMES = 60 };
enum MissionPath { PATH_UPEO, PATH_GENERAL, PATH_NEUCOM, PATH_OUROBOROS_GR, PATH_OUROBOROS_NEU, PATH_UNUSED, PATHS, PATH_NONE = PATHS };
typedef struct MissionName { const char *place; u8 path; } MissionName;
extern const MissionName k_missions[MISSION_NAMES];
const char *mission_title(u32 mission);         /* the game's own (mission_names.c) */

#endif
