/*
 * ports/exe_e/raycast_cell.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/raycast_cell.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8009A484 */
u32 raycast_tile(u32 start, u32 end, u32 hit, u32 vertices, u32 tile)
{
    
    GUEST_FRAME(frame, 80);
    if (!tile) {
        for (u32 axis = 0; axis < 3; ++axis) mem_w32(hit + 4 * axis, mem_r32(start + 4 * axis));
        return 0x7FFFFFFFu;
    }
    const u32 cell = FRAME_AT(frame, 24), delta = FRAME_AT(frame, 48);
    mem_w16(cell, 1024u - ((mem_r32(start) >> 12) & 2047u));
    mem_w16(cell + 4, 1024u - ((mem_r32(start + 8) >> 12) & 2047u));
    mem_w32(cell + 8, tile);
    mem_w16(cell + 2, ((s32)(0u - mem_r32(start + 4))) >> 12);
    mem_w32(cell + 20, 0x200000u);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(delta + 4 * axis, ((s32)(mem_r32(end + 4 * axis) - mem_r32(start + 4 * axis))) >> 12);
    mem_w32(FRAME_AT(frame, 16), cell);
    const u32 distance = ((u32)(ray_hit_tiles(delta, hit, vertices, mem_r32(mem_r32(G_WORLD) + 588), cell, hit)));
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(hit + 4 * axis, mem_r32(hit + 4 * axis) + mem_r32(start + 4 * axis));
    return distance;
}
