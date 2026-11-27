/*
 * ports/exe_c/explosions.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/explosions.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80069C8C */
u32 weapon_explode(u32 weapon)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 position = weapon + 28;
    if (mem_r32(weapon) & 4u) {
        explosion_big(position, weapon + 140, weapon + 16, 0);
        return sound_at(29, position, 0);
    }
    explosion_air(position, weapon + 140, 0);
    if ((mem_r32(weapon + 112) & 63u) >= 2u) return 0;
    return sound_at(28, position, 0);
}

u32 weapon_blast(u32 weapon, u32 size, u32 groundSound)
{
    GUEST_FRAME(frame, 0x20);
    const u32 position = weapon + 28;
    blast_effect(position, size);
    if (mem_r32(weapon) & 4u) return sound_at(groundSound, position, 0);
    if ((mem_r32(weapon + 112) & 63u) >= 2u) return 0;
    return sound_at(28, position, 0);
}

/* 80069D88 */
u32 weapon_blast_small(u32 weapon)
{
    
    return weapon_blast(weapon, 0, 37);
}

/* 80069EC0 */
u32 weapon_blast_large(u32 weapon)
{
    
    return weapon_blast(weapon, 1, 29);
}

/* 80069E10 */
u32 weapon_explode_target(u32 weapon)
{
    
    GUEST_FRAME(frame, 0x18);
    if (mem_r32(weapon) & 1u) return 1;
    const u32 target = slot(mem_r32(weapon + 112) & 63u);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(weapon + 28 + 4 * axis, mem_r32(target + 8 + 4 * axis));
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(weapon + 44 + 2 * axis, mem_r16(target + 24 + 2 * axis));
    explosion_big(weapon + 28, weapon + 140, weapon + 16, 0);
    mem_w32(g_ac3.sp - 0x18u, weapon + 28);
    return sound_at(29, weapon + 28, 0);
}
