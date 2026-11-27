/*
 * ports/o2_c/front_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/front_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SELECTION (0x80112E0Cu)

#define K_SELECTION_INDEX (4)
#define K_SELECTION_ENTRIES (0x1018)

#define K_PANEL (0x80112E18u)

#define K_PANEL_READY (4)

#define K_HANGAR (0x80112DA8u)

#define K_HANGAR_EFFECT2 (0x18)
#define K_HANGAR_EFFECT2_TIME (0x24)

#define K_AIRCRAFT_PANEL (0x80112DACu)

#define K_AIRCRAFT_PANEL_BYTES (0xA7C)
#define K_PANEL_MODEL (0x9C4)

/* 800F787C */
s32 o2_selected_id(void)
{
    
    const u32 selection = mem_r32(K_SELECTION);
    return mem_r16s(mem_r32(selection + K_SELECTION_ENTRIES) + 12 * mem_r32(selection + K_SELECTION_INDEX));
}

/* 800FBC0C */
u32 o2_loader_fade_ready(void)
{
    
    GUEST_FRAME(frame, 24);
    return o2_fade_state(1) == 2 ? 3 : 0;
}

/* 800FC750 */
u32 o2_panel_ready(void)
{
    
    mem_w8(mem_r32(K_PANEL) + K_PANEL_READY, 1);
    return 1;
}

/* 8010097C */
u32 o2_hangar_effect2_begin(void)
{
    
    const u32 hangar = mem_r32(K_HANGAR);
    mem_w32(hangar + K_HANGAR_EFFECT2, 1);
    mem_w32(hangar + K_HANGAR_EFFECT2_TIME, 0);
    return 1;
}

/* 80100994 */
u32 o2_hangar_effect2_exit(void)
{
    
    const u32 hangar = mem_r32(K_HANGAR);
    mem_w32(hangar + K_HANGAR_EFFECT2, 3);
    mem_w32(hangar + K_HANGAR_EFFECT2_TIME, 0);
    return 3;
}

/* 801020C0 */
u32 o2_aircraft_panel_alloc(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 panel = mem_alloc(K_AIRCRAFT_PANEL_BYTES);
    mem_w32(panel + K_PANEL_MODEL, 0xFFFFFFFFu);
    mem_w32(K_AIRCRAFT_PANEL, panel);
    return panel;
}

/* 801020F4 */
u32 o2_aircraft_panel_reset(void)
{
    
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL);
    mem_w16(panel + 0x90, 128);
    mem_w16(panel + 0x92, 128);
    mem_w32(panel + 0x74, 0);
    mem_w32(panel + 0x78, 0);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(panel + 0x7C + 2 * axis, 0);
    return panel;
}

/* 80105FD8 */
u32 o2_aircraft_panel_release(void)
{
    
    GUEST_FRAME(frame, 24);
    return heap_set(mem_r32(K_AIRCRAFT_PANEL));
}

/* 80105F04 */
u32 o2_aircraft_panel_records(void)
{
    
    GUEST_FRAME(frame, 32);
    for (u32 index = 0; index < 32; ++index) {
        const u32 record = mem_alloc(32);
        mem_w32(mem_r32(K_AIRCRAFT_PANEL) + 0x9DC + 4 * index, record);
        mem_w16(record + 4, 0);
        mem_w16(record + 6, 0);
        for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 field = ((const u32[]){2u, 28u, 30u})[_i1]; mem_w16(record + field, 0xFFFF); }
    }
    return 0;
}

/* 80105F78 */
u32 o2_aircraft_panel_slots(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w16(mem_r32(K_AIRCRAFT_PANEL) + 0x9CC, 0);
    for (u32 index = 0; index < 8; ++index) {
        const u32 slot = mem_alloc(4);
        mem_w32(mem_r32(K_AIRCRAFT_PANEL) + 0xA5C + 4 * index, slot);
    }
    return 0;
}

/* 800FF19C */
u32 o2_hangar_effect1_set(u32 state)
{
    
    GUEST_FRAME(frame, 24);
    const u32 effects = mem_r32(0x80112DA8u);
    mem_w32(effects + 0x14, state);
    mem_w32(effects + 0x20, 0);
    if (state != 1 && state != 3) return 3;
    sound_play(state == 1 ? 98 : 99);
    u32 result = 0;
    for (u32 voice = 0; voice < 5; ++voice)
        result = voice_level(mem_r32(mem_r32(0x80112DC4u) + 0x130 + 4 * voice), state == 1 ? 100 : 0, 120);
    return result;
}
