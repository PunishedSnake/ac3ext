/*
 * ports/o2_c/mission_results.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/mission_results.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PILOT_IN_SCENE (0x95C)
#define K_RANKS (0x2C0)
#define K_RANK_STRIDE (60)

#define K_LATEST_RANK (0x3B0)
#define K_LATEST_TIME (0x248)
#define K_BEST_TIME (0x68)
#define K_TIME_STRIDE (0x78)

/* 800F5B04 */
u32 o2_campaign_milestones(u32 mission)
{
    
    const u32 scene = mem_r32(G_SCENE), pilot = scene + K_PILOT_IN_SCENE;
    if (mem_r16s(scene + 0x954) != 1) return 0;
    const u32 milestones[] = {34, 39, 18, 53, 48};
    for (size_t _i1 = 0; _i1 < AC3_COUNT(milestones); ++_i1) { u32 required = (milestones)[_i1]; 
        bool recorded = false;
        for (u32 difficulty = 0; difficulty < 4; ++difficulty)
            if (mem_r8(pilot + K_RANKS + K_RANK_STRIDE * difficulty + required)) { recorded = true; break; }
        if (!recorded && mission != required) return 0;
     }
    return 1;
}

/* 800F5CA4 */
u32 o2_mission_result_store(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 scene = mem_r32(G_SCENE), pilot = scene + K_PILOT_IN_SCENE;
    const u32 mission = mem_r8(scene + 0x3BC), difficulty = mem_r32(scene + 0x394);
    if (mission >= K_RANK_STRIDE) return 0;
    const u32 rank = mem_r8(scene + 0x3C3), rawTime = mem_r16(scene + 0x3BA);
    const s32 time = mem_r16s(scene + 0x3BA);
    if (time) {
        mem_w16(pilot + K_LATEST_TIME + 2 * mission, rawTime);
        if (difficulty < 4) {
            const u32 best = pilot + K_BEST_TIME + K_TIME_STRIDE * difficulty + 2 * mission;
            if (time < ((s32)(mem_r16(best)))) mem_w16(best, rawTime);
        }
        mem_w32(pilot + 0x6D0, mem_r32(pilot + 0x6D0) + ((u32)(time)));
    }
    o2_aircraft_unlock_mission(((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))));
    o2_aircraft_unlock_variants(((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))));
    mem_w8(pilot + K_LATEST_RANK + mission, rank);
    if (difficulty < 4) {
        const u32 best = pilot + K_RANKS + K_RANK_STRIDE * difficulty + mission;
        const u32 oldRank = mem_r8(best);
        if (!oldRank || rank < oldRank) mem_w8(best, rank);
    }
    mem_w8(mem_r32(mem_r32(0x80112DC0u) + 0x5C) + 1, rank);
    const u32 currentScene = mem_r32(G_SCENE), perMission = currentScene + 4 * mission;
    const u32 score = mem_r8(scene + 0x3C2);
    mem_w32(perMission + 0xE4C, score);
    mem_w32(currentScene + 0x1030, mem_r32(currentScene + 0x1030) + score);
    mem_w32(perMission + 0xF3C, mem_r32(perMission + 0xF3C) + ((u32)(mem_r16s(currentScene + 0x958))));
    const u32 total = mem_r32(currentScene + 0x1034) + ((u32)(mem_r16s(currentScene + 0x958)));
    mem_w32(currentScene + 0x1034, total);
    return total;
}
