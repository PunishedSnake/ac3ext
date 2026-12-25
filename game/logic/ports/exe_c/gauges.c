/*
 * ports/exe_c/gauges.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/gauges.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/tile_sets.h"

#define K_GAUGE_CLOCK (0x800C6D60u)

#define K_GAUGE_CLOCK_MODE (0x800C6D64u)

#define K_GAUGE_COLORS (0x800C6D68u)

#define K_ALTITUDE_ORIGIN (0x800BCEB0u)

/* 8005E31C */
void gauges_args(u32 hud)
{
    
    GUEST_FRAME(frame, 0x48);
    const u32 instruments = FRAME_AT(frame, 0x10);
    mem_w32(instruments, 0x7F);
    /* (over a map of the player's own: above its sea) */
    mem_w32(instruments + 4, mem_r32(mem_r32(hud + 4) + 4)
        + (g_map.on && !g_map.as_mission ? (u32)(-(s32)g_map.level * 4096) : mem_r32(mem_r32(K_ALTITUDE_ORIGIN) + 4) + 270336u));
    mem_w32(instruments + 8, mem_r32(hud + 20));
    mem_w32(instruments + 12, mem_r32(hud + 24));
    mem_w32(instruments + 16, mem_r32(hud + 28));
    mem_w32(instruments + 20, mem_r32(hud + 36));
    const u32 dimmedBars = mem_r32(hud + 40);
    const u32 clockMode = mem_r16(K_GAUGE_CLOCK_MODE), clock = mem_r32(K_GAUGE_CLOCK);
    const u32 digitMode = mem_r8(K_GAUGE_COLORS + 9);
    const u32 secondaryRed = mem_r8(K_GAUGE_COLORS), secondaryGreen = mem_r8(K_GAUGE_COLORS + 1);
    const u32 secondaryBlue = mem_r8(K_GAUGE_COLORS + 2);
    const u32 red = mem_r8(K_GAUGE_COLORS + 3), green = mem_r8(K_GAUGE_COLORS + 4);
    const u32 blue = mem_r8(K_GAUGE_COLORS + 5);
    mem_w16(instruments + 38, clockMode);
    mem_w32(instruments + 40, clock);
    mem_w16(instruments + 36, digitMode);
    mem_w8(instruments + 28, secondaryRed);
    mem_w8(instruments + 29, secondaryGreen);
    mem_w8(instruments + 30, secondaryBlue);
    mem_w8(instruments + 32, red);
    mem_w8(instruments + 33, green);
    mem_w32(instruments + 24, dimmedBars);
    mem_w8(instruments + 34, blue);
    gauges_draw(instruments, mem_r32(mem_r32(G_WORLD) + 16), 0);
}
