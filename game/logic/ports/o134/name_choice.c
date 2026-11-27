/*
 * ports/o134/name_choice.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/name_choice.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800CEB90 */
u32 o1_name_choice(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 kState = 0x800DD9D0u;
    if ((mem_r32(mem_r32(G_SCENE) + 296) & 16u) && (mem_r32(mem_r32(G_SCENE) + 300) & 16u)) {
        mem_w16(mem_r32(kState) + 76, 2); mem_w16(mem_r32(kState) + 78, 0);
        const u32 name = o1_save_name_address(0);
        libc_strcpy(mem_r32(G_SCENE) + 2376, name); t1_pilot_reset();
        const u32 scene = mem_r32(G_SCENE);
        mem_w32(scene + 2404, mem_r32(scene + 2404) & ~1u); sound_play(89);
    }
    if (!(mem_r32(mem_r32(G_SCENE) + 296) & 32u)) return 0;
    if (!(mem_r32(mem_r32(G_SCENE) + 300) & 32u)) return 0x800E0000u;
    mem_w16(mem_r32(kState) + 76, 0); mem_w16(mem_r32(kState) + 78, 0);
    return sound_play(59);
}
