/*
 * logic/mission_names.c - the Japanese version's missions by the number the
 * game has for them (scene + SC_MISSION): where they are flown and the path
 * they belong to. Their titles are the game's own (its loading screen's).
 *
 * 49, 54, 56, 57 and 58 are the second halves of 48, 34, 42, 37 and 39: the
 * game goes on to them by itself (its table at 8010E638h leads back). 59 is
 * the simulator's "none". 0 and 19 are the two no path leads to
 * (https://tcrf.net/Ace_Combat_3:_Electrosphere).
 *
 * Places: the list at
 * https://acecombat.fandom.com/wiki/Ace_Combat_3:_Electrosphere/Missions_(Japan)
 */
#include "logic/mission_names.h"
#include "logic/port.h"

#define K_MISSION_TITLES 0x800B0CA0u

const char *mission_title(u32 mission)
{
    static char text[28];
    const u32 at = mem_r32(K_MISSION_TITLES + 4u * (mission < MISSION_NAMES ? mission : 59u));
    u32 n = 0;
    for (; n < sizeof text - 1 && mem_r8(at + n); ++n) text[n] = (char)mem_r8(at + n);
    text[n] = 0;
    return text;
}

const MissionName k_missions[MISSION_NAMES] = {
    [0]  = { "UNKNOWN", PATH_UNUSED },
    [1]  = { "EXPO CITY", PATH_UPEO },
    [2]  = { "WAIAPOLO MOUNTAINS", PATH_UPEO },
    [3]  = { "CHOPINBURG", PATH_UPEO },
    [4]  = { "ROCKY ISLAND", PATH_UPEO },
    [5]  = { "WAIAPOLO MOUNTAINS", PATH_UPEO },
    [6]  = { "HATTIES RAVINE", PATH_UPEO },
    [7]  = { "EXPO CITY", PATH_UPEO },
    [8]  = { "AXEL BAY", PATH_UPEO },
    [9]  = { "LAMBERT MOUNTAINS", PATH_UPEO },
    [10] = { "WHITE VALLEY", PATH_UPEO },
    [11] = { "COMONA ISLANDS", PATH_UPEO },
    [12] = { "SANDBURY DESERT", PATH_UPEO },
    [13] = { "CHOPINBURG", PATH_UPEO },
    [14] = { "EXPO CITY", PATH_UPEO },
    [15] = { "PORT EDWARDS", PATH_UPEO },
    [16] = { "NORTH POINT", PATH_UPEO },
    [17] = { "EXPO CITY", PATH_UPEO },
    [18] = { "EXPO CITY", PATH_UPEO },
    [19] = { "EXPO CITY", PATH_UNUSED },
    [20] = { "WAIAPOLO MOUNTAINS", PATH_GENERAL },
    [21] = { "ROCKY ISLAND", PATH_GENERAL },
    [22] = { "EXPO CITY", PATH_GENERAL },
    [23] = { "SCOFIELD PLATEAU", PATH_GENERAL },
    [24] = { "LAMBERT MOUNTAINS", PATH_GENERAL },
    [25] = { "WHITE VALLEY", PATH_GENERAL },
    [26] = { "COMONA ISLANDS", PATH_GENERAL },
    [27] = { "COMONA ISLANDS", PATH_GENERAL },
    [28] = { "AMBER MOUNTAINS", PATH_GENERAL },
    [29] = { "PETROL COAST", PATH_GENERAL },
    [30] = { "EUSIAN OCEAN", PATH_GENERAL },
    [31] = { "EUSIAN OCEAN", PATH_GENERAL },
    [32] = { "GEOFRONT", PATH_GENERAL },
    [33] = { "PORT EDWARDS", PATH_GENERAL },
    [34] = { "PORT EDWARDS", PATH_GENERAL },
    [35] = { "PORT EDWARDS", PATH_OUROBOROS_GR },
    [36] = { "ROCKY ISLAND", PATH_OUROBOROS_GR },
    [37] = { "EXPO CITY", PATH_OUROBOROS_GR },
    [38] = { "ROCKY ISLAND", PATH_OUROBOROS_GR },
    [39] = { "ROCKY ISLAND", PATH_OUROBOROS_GR },
    [40] = { "WHITE VALLEY", PATH_NEUCOM },
    [41] = { "COMONA ISLANDS", PATH_NEUCOM },
    [42] = { "OUTER SPACE", PATH_NEUCOM },
    [43] = { "EUSIAN OCEAN", PATH_NEUCOM },
    [44] = { "WHITE VALLEY", PATH_NEUCOM },
    [45] = { "EXPO CITY", PATH_OUROBOROS_NEU },
    [46] = { "EUSIAN OCEAN", PATH_OUROBOROS_NEU },
    [47] = { "GEOFRONT", PATH_OUROBOROS_NEU },
    [48] = { "PORT EDWARDS", PATH_OUROBOROS_NEU },
    [49] = { 0, PATH_NONE },
    [50] = { "PORT EDWARDS", PATH_NEUCOM },
    [51] = { "GULF OF ST. ARK", PATH_NEUCOM },
    [52] = { "GULF OF ST. ARK", PATH_NEUCOM },
    [53] = { "GEOFRONT", PATH_NEUCOM },
    [54] = { 0, PATH_NONE },
    [55] = { "GEOFRONT", PATH_NEUCOM },
    [56] = { 0, PATH_NONE },
    [57] = { 0, PATH_NONE },
    [58] = { 0, PATH_NONE },
    [59] = { 0, PATH_NONE },
};
