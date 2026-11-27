/*
 * ports/exe_c/bomb_spawn.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/bomb_spawn.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_LIFE (24)
#define K_DAMAGE_KIND (26)
#define K_VELOCITY (56)
#define K_BLAST (156)
#define K_BLAST_DIVISOR (160)

static void configureBomb(u32 bomb, bool large)
{
    mem_w16(bomb + K_DAMAGE_KIND, large ? 1024 : 512);
    mem_w8(bomb + 52, 4);
    mem_w8(bomb + 5, 2);
    mem_w8(bomb + 7, large ? 1 : 3);
    mem_w16(bomb + K_LIFE, 240);
    mem_w32(bomb + K_BLAST, large ? 1260 : 1024);
    mem_w32(bomb + K_BLAST_DIVISOR, 192);
    mem_w8(bomb + 6, 0);
    for (u32 axis = 0; axis < 3; ++axis) {
        const u32 at = bomb + K_VELOCITY + 4 * axis;
        const u32 velocity = mem_r32(at);
        mem_w32(at, velocity + ((u32)(((s32)(velocity)) >> 1)));
    }
    mem_w32(bomb, mem_r32(bomb) | (large ? 0x50u : 0x10u));
}

/* 80068A58 */
u32 spawn_fast_bomb(u32 owner, u32 position, u32 velocity, s32 target)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 bomb = weapon_alloc(owner, position, velocity, target);
    if (bomb) configureBomb(bomb, false);
    return bomb;
}

/* 80068AFC */
u32 spawn_large_bomb(u32 owner, u32 position, u32 velocity, s32 target)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 bomb = weapon_alloc(owner, position, velocity, target);
    if (bomb) configureBomb(bomb, true);
    return bomb;
}
