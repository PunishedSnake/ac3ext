/*
 * ports/o2_a/parent_tick.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/parent_tick.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800DE3CC */
u32 o2_parent_dialog_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kDialog = 0x80112DDCu, kMenu = 0x80112DC4u;
    const u32 original = mem_r32(kDialog);
    mem_w32(original + 8, mem_r32(mem_r32(kMenu) + 628));
    if (!mem_r8(original) && !mem_r8(original + 1) && o2x_free_flight_asked()) mem_w8(original, K_ENGINE_PAGE + ENGINE_FREE_FLIGHT);     /* (the simulator's third circle: aircraft_menu.c) */
    if (!mem_r8(original) && !mem_r8(original + 1) && o2x_builder_asked()) mem_w8(original, K_ENGINE_PAGE + ENGINE_BUILDER);
    if (mem_r8(original) >= K_ENGINE_PAGE) {
        o2x_page_tick();
    } else {
        const u32 states = mem_r32(0x8010AD00u + 4 * mem_r8(original));
        const u32 state = mem_r8(original + 1);
        if (!mem_r8(original) && (state == 1 || state == 2)) o2x_extra_buttons();            /* (route_page.c) */
        call_guest(mem_r32(states + 4 * state), 0, 0);
    }
    if (mem_r8(mem_r32(kDialog) + 2) == 1) {
        mem_w8(mem_r32(kMenu) + 124, 0); mem_w8(mem_r32(kMenu) + 125, 0);
        const u32 menu = mem_r32(kMenu);
        mem_w16(menu + 452, 0); mem_w16(menu + 454, 0); heap_set(mem_r32(kDialog));
    }
    call_guest(mem_r32(0x8010AC6Cu + 4 * ((u32)(mem_r16s(mem_r32(kMenu) + 454)))), 0, 0);
    const u32 packet = mem_r32(mem_r32(kDialog) + 8);
    mem_w32(mem_r32(kMenu) + 628, packet);
    return packet;
}
