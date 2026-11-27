/*
 * ports/exe_b/ai_small.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/ai_small.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8004BD68 */
u32 formation_depth(u32 n, u32 j, u32 out)
{
    
    const u32 place = mem_r8(0x800B18D4u + 8 * (n - 2) + j);
    mem_w16(out, 0);
    mem_w16(out + 2, 0);
    const u32 d = mem_r16(0x800B18C0u + 2 * place);
    mem_w16(out + 4, d);
    return d;
}

/* 800506F8 */
void ai_behaviour_reset(u32 i)
{
    
    const u32 a = mem_r32(G_AI_INFO) + 184 * i;
    mem_w8(a + 61, 0);
    mem_w8(a + 99, 0);
}
