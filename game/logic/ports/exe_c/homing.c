/*
 * ports/exe_c/homing.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/homing.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800692C4 */
u32 missile_home(u32 weapon)
{
    
    if (mem_r32s(weapon + 80) == -1 && (mem_r32(weapon + 104) << 12) == 0x80000000u)
        unported(0x80069314u, "missile lead division overflow");
    const bool levelRoll = (mem_r32(weapon) & 8u) != 0;
    wpn_homing(weapon, true);
    return mem_r32(weapon + (levelRoll ? 0u : 80u));
}

/* 800694CC */
u32 missile_home_second(u32 weapon)
{
    
    const bool levelRoll = (mem_r32(weapon) & 8u) != 0;
    wpn_homing(weapon, true);
    return mem_r32(weapon + (levelRoll ? 0u : 80u));
}

/* 80069A9C */
u32 missile_home_always(u32 weapon)
{
    
    const bool levelRoll = (mem_r32(weapon) & 8u) != 0;
    wpn_homing(weapon, false);
    return mem_r32(weapon + (levelRoll ? 0u : 80u));
}
