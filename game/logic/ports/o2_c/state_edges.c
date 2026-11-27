/*
 * ports/o2_c/state_edges.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/state_edges.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_BRIEFING (0x80112DB0u)

#define K_SCREENS (0x80112DC0u)
#define K_AIRCRAFT_PANEL (0x80112DACu)

#define K_BRIEF_SUBSTATE (0x86)
#define K_SCREEN_ENTRIES (0x16C)

/* 800F132C */
u32 o2_brief_screen_wait(void)
{
    
    const u32 menu = mem_r32(K_MENU);
    if (mem_r16s(mem_r32(menu + K_SCREEN_ENTRIES) + 0xBE) != 1) return 0x80110000u;
    const u32 briefing = mem_r32(K_BRIEFING);
    const u32 next = mem_r32(briefing + 12) ? 4u : 15u;
    mem_w16(menu + K_BRIEF_SUBSTATE, next);
    if (next == 4) mem_w32(briefing + 16, 0);
    return next;
}

/* 800F1384 */
u32 o2_brief_screen_settled(void)
{
    
    const u32 menu = mem_r32(K_MENU);
    if (mem_r16s(mem_r32(menu + K_SCREEN_ENTRIES) + 0xBE) != 1) return 0x80110000u;
    const u32 briefing = mem_r32(K_BRIEFING);
    const u32 next = mem_r32(briefing + 12) ? 4u : 15u;
    mem_w16(menu + K_BRIEF_SUBSTATE, next);
    if (next == 4) mem_w32(briefing + 16, 0);
    return next;
}

/* 800F2990 */
u32 o2_brief_release(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 fade = o2_fade_state(1);
    if (fade) return ((u32)(fade));
    mem_w8(mem_r32(K_MENU) + 0x7C, 3);
    mem_w8(mem_r32(K_MENU) + 0x7D, 3);
    const u32 briefing = mem_r32(K_BRIEFING);
    mem_w16(mem_r32(K_MENU) + 0x1C6, 6);
    return heap_set(briefing);
}

/* 800F60A4 */
u32 o2_pilot_progress_clear(void)
{
    
    const u32 pilot = mem_r32(G_SCENE) + 0x95C;
    const u32 kLongProgress = 0x43C, kShortProgress = 0x3EC;
    for (u32 count = 180; count; --count) mem_w8(pilot + kLongProgress + count - 1, 0);
    for (u32 count = 80; count; --count) mem_w8(pilot + kShortProgress + count - 1, 0);
    return pilot - 1;
}

/* 800FDF38 */
u32 o2_cinematic_ready(void)
{
    
    mem_w8(mem_r32(0x80112E1Cu), 4);
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 0x2F, 1);
    return 1;
}

/* 80102F9C */
u32 o2_aircraft_bounds_apply(void)
{
    
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL), bounds = mem_r32(panel + 0x9C8);
    mem_w16(panel + 0x9BC, (((u32)(mem_r16s(bounds + 6))) - 128u) << 7);
    mem_w16(panel + 0x9BE, mem_r16(bounds + 8));
    mem_w16(panel + 0x9C0, (((u32)(mem_r16s(bounds + 10))) - 128u) << 7);
    const u32 width = ((u32)(mem_r16s(bounds + 4)));
    mem_w32(panel + 0x9C4, width);
    return width;
}

/* 80107358 */
u32 o2_aircraft_panel_end(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(mem_r32(K_MENU) + 0x7F, 1);
    o2_fade_set(2, 0, 0, 0);
    const u32 scene = mem_r32(G_SCENE), flags = mem_r32(scene + 0x96C) | 2u;
    mem_w32(scene + 0x96C, flags);
    return flags;
}

/* 80108478 */
u32 o2_selector_texture_upload(u32 bank)
{
    
    GUEST_FRAME(frame, 24);
    if (bank > 1) return 1;
    const u32 menu = mem_r32(K_MENU);
    psx_load_image(menu + 0xD8, mem_r32(menu + 0xD0 + 4 * bank));
    return 0;
}

/* 800F3020 */
u32 o2_brief_drive_open(void)
{
    
    GUEST_FRAME(frame, 24);
    if (kcd_drive_state() != 3) return 0x80110000u;
    const u32 menu = mem_r32(K_MENU), next = mem_r16(menu + K_BRIEF_SUBSTATE) + 1;
    mem_w16(menu + K_BRIEF_SUBSTATE, next);
    return next;
}

/* 800F3064 */
u32 o2_brief_drive_close(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 drive = kcd_drive_state();
    if (drive == 0 || drive == 2) {
        const u32 menu = mem_r32(K_MENU), next = mem_r16(menu + K_BRIEF_SUBSTATE) + 1;
        mem_w16(menu + K_BRIEF_SUBSTATE, next);
        return next;
    }
    if (drive != 1) return 0x80110000u;
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 0x3D, 4);
    return 4;
}

/* 800FF098 */
u32 o2_hangar_drive_open(void)
{
    
    GUEST_FRAME(frame, 24);
    return kcd_drive_state() == 3 ? 1u : 0u;
}

/* 800FF0BC */
u32 o2_hangar_drive_close(void)
{
    
    GUEST_FRAME(frame, 24);
    if (kcd_drive_state() != 1) return 0;
    const u32 transition = mem_r32(0x8011278Cu);
    mem_w32(transition, 1); mem_w32(transition + 4, 1);
    return 4;
}

/* 801071B8 */
u32 o2_hangar_stage_exit(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 hangar = mem_r32(0x80112DDCu);
    mem_w8(hangar + 1, mem_r8(hangar + 1) + 1);
    o2_fade_set(15, 1, 0, 20);
    return o2_hangar_effect1_set(3);
}
