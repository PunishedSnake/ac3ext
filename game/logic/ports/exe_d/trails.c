/*
 * ports/exe_d/trails.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/trails.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8007BF30 */
u32 trails_age_weapons(void)
{
    
    const u32 kTrails = 0x800BD0B0u;
    trails_age(mem_r32(kTrails), 2312);
    return mem_r32(kTrails);
}

/* 8007CEB0 */
u32 trails_age_aircraft(void)
{
    
    const u32 kTrails = 0x800BD0B0u, kPoolB = 74020;
    trails_age(mem_r32(kTrails) + kPoolB, 1288);
    return mem_r32(kTrails) + 0x10000u;
}
