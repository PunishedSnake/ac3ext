/*
 * ports/o134/profile_data.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/profile_data.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARDS (0x800DDA48u)

/* 800D4DF4 */
u32 o1_profile_unpack(u32 rank)
{
    
    const u32 profile = mem_r32(mem_r32(K_CARDS) + 764 + 4 * (rank & 255u));
    const u32 pilot = mem_r32(G_SCENE) + 2396;
    mem_w8(pilot + 1, rank);
    const u32 ticks = mem_r32(profile + 276), scene = mem_r32(G_SCENE);
    mem_w32(pilot + 1744, ticks); mem_w16(scene + 908, mem_r8(profile + 275));
    mem_w32(scene + 916, mem_r8(profile + 274));
    for (u32 mission = 0; mission < 60; ++mission) {
        mem_w16(pilot + 584 + 2 * mission, mem_r16(profile + 4 + 2 * mission));
        mem_w8(pilot + 944 + mission, mem_r8(profile + 124 + mission));
        mem_w32(pilot + 1264 + 4 * mission, mem_r8(profile + 154 + mission));
        const u32 extra = mem_r8(profile + 214 + mission), currentScene = mem_r32(G_SCENE);
        mem_w32(pilot + 1504 + 4 * mission, extra);
        mem_w16(currentScene + 910, mem_r8(profile + 280));
        mem_w8(currentScene + 937, mem_r8(profile + 281));
        mem_w8(mem_r32(G_SCENE) + 938, mem_r8(profile + 282));
        mem_w8(mem_r32(G_SCENE) + 939, mem_r8(profile + 283));
    }
    for (u32 pair = 0; pair < 30; ++pair) {
        mem_w8(pilot + 944 + 2 * pair, mem_r8(profile + 124 + pair) & 15u);
        mem_w8(pilot + 945 + 2 * pair, mem_r8(profile + 124 + pair) >> 4);
    }
    return 0;
}

