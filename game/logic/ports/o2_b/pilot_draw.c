/*
 * ports/o2_b/pilot_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/pilot_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PILOTS (0x80112DF0u)
#define K_SCREENS (0x80112DC0u)
#define K_MENU (0x80112DC4u)

#define K_TIME_TEXT (0x80112DE0u)

/* 800E43B4 */
u32 o2_pilot_time_text(u32 index)
{
    
    GUEST_FRAME(frame, 32);
    const u32 record = mem_r32(mem_r32(K_PILOTS) + 764 + 4 * (index & 255));
    s32 ticks = mem_r32s(record + 276);
    if (ticks > 107999999) ticks = 107999999;
    if (ticks < 0) ticks = 0;
    const u32 hours = ((u32)(ticks / 108000));
    const u32 minutes = ((u32)((ticks / 1800) % 60));
    const u32 seconds = ((u32)((ticks / 30) % 60));
    mem_w32(FRAME_AT(frame, 16), seconds);
    libc_sprintf(K_TIME_TEXT, 0x800CCDDCu, (const u32[]){hours, minutes, seconds}, 3);
    for (u32 character = 0; character < 12; ++character)
        if (mem_r8(K_TIME_TEXT + character) == ' ') mem_w8(K_TIME_TEXT + character, '0');
    return K_TIME_TEXT;
}

/* 800E1118 */
u32 o2_screen_draw_mode(u32 mode)
{
    
    GUEST_FRAME(frame, 40);
    const u32 screens = mem_r32(K_SCREENS), packet = mem_r32(screens + 4);
    const u32 ot = mem_r32(mem_r32(K_MENU) + 8);
    mem_w32(screens + 4, packet + 12); mem_w32(FRAME_AT(frame, 16), 0);
    set_draw_mode(packet, 0, 0, (mode & 3) << 5, 0);
    const u32 clip = mem_r32(mem_r32(K_SCREENS) + 60);
    const u32 slot = ot + 4 * ((u32)(mem_r16s(clip + 14)));
    ot_link(slot, packet);
    return mem_r32(slot);
}

/* 800E2124 */
u32 o2_marker_scan_draw(void)
{
    
    GUEST_FRAME(frame, 40);
    o2_screen_draw_mode(0);
    const u32 screens = mem_r32(K_SCREENS), definition = mem_r32(mem_r32(K_MENU) + 364);
    const s32 scan = mem_r32s(screens + 96) % 156;
    mem_w32(FRAME_AT(frame, 16), 1);
    o2_menu_tile(((u32)(((s16)(mem_r16(definition + 16) + 14)))), ((u32)(((s16)(mem_r16(definition + 18) + 252 + scan)))), 128, 4, 1);
    o2_screen_draw_mode(3);
    const u32 current = mem_r32(K_SCREENS);
    mem_w32(current + 96, mem_r32(current + 96) + 1);
    for (u32 point = 0; point < 20; ++point) {
        const s32 randomX = lib_rand();
        const u32 entryX = mem_r32(mem_r32(K_MENU) + 364);
        const u32 x = ((u32)(((s16)(mem_r16(entryX + 16) + 14 + randomX % 128))));
        const s32 randomY = lib_rand();
        const u32 entryY = mem_r32(mem_r32(K_MENU) + 364);
        const u32 y = ((u32)(((s16)(mem_r16(entryY + 18) + 252 + randomY % 156))));
        mem_w32(FRAME_AT(frame, 16), 1);
        o2_menu_tile(x, y, 1, 2, 1);
    }
    o2_screen_draw_mode(2);
    o2_marker_spread(); o2_marker_map_draw();
    return o2_marker_tick();
}

