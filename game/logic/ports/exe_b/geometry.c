/*
 * ports/exe_b/geometry.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/geometry.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8003A624 */
s32 special_weapon_none(void)
{
    
    return -1;
}

/* 80045148 */
s32 off_axis_angle_max(u32 v)
{
    
    const s32 x = mem_r32s(v), y = mem_r32s(v + 4);
    const s32 ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    const s32 a = ratan2(ay < ax ? ax : ay, mem_r32s(v + 8));
    return a < 0 ? -a : a;
}
