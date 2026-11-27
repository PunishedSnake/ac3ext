/*
 * ports/o2_a/dialog_setup.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/dialog_setup.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_DIALOG (0x80112DDCu)
#define K_SELECTOR (0x80112DD0u)

#define K_VIEW (0x800BCE48u)
#define K_ENTRY_TABLES (364)
#define K_SCENE_FLAGS (2412)

/* 800D32FC */
u32 o2_metadata_label(u32 label)
{
    
    if (label == 19 && mem_r8(mem_r32(K_DIALOG) + 180) == 1) return 21;
    if (label == 14 && mem_r8(mem_r32(K_DIALOG) + 181) == 1) return 22;
    if (label == 15 && mem_r8(mem_r32(K_DIALOG) + 181) == 1) return 23;
    return label;
}

/* 800DCB5C */
void o2_dialog_phase_six(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 dialog = mem_r32(K_DIALOG);
    mem_w8(dialog + 1, mem_r8(dialog + 1) + 1);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(mem_r32(menu + K_ENTRY_TABLES) + 190, 1);
    mem_w16(menu + 132, 6); mem_w16(menu + 134, 0);
    mem_w32(menu + 224, (mem_r32(mem_r32(G_SCENE) + K_SCENE_FLAGS) & 16) ? 3 : 1);
    o2_group_set(0, 0x8000);
}

/* 800D04F4 */
void o2_selector_screen_reset(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(mem_r32(K_SELECTOR), 0);
    o2_entry_reset(0, 3);
    o2_group_set(0, 11);
    o2_fade_set(5, 0, 0, 0);
    o2_fade_set(3, 0, 0, 0);
    o2_fade_set(4, 0, 0, 0);
    o2_flag(1, mem_r8(mem_r32(K_MENU) + 126) + 1);
}

/* 800D3240 */
void o2_metadata_font_dispatch(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 1) o2_metadata_font_first();
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 2) o2_metadata_font_second();
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 3) o2_metadata_font_third();
}

/* 800DE4BC */
void o2_hangar_backdrop_restore(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 menu = mem_r32(K_MENU);
    mem_w8(menu + 125, mem_r8(menu + 125) + 1);
    mem_w8(mem_r32(K_VIEW) + 16, 143);
    mem_w8(mem_r32(K_VIEW) + 17, 135);
    mem_w8(mem_r32(K_VIEW) + 18, 83);
    const u32 view = mem_r32(K_VIEW);
    mem_w32(view, mem_r32(view) | 8);
    o2_hangar_effect1_set(2);
    mem_w16(mem_r32(K_MENU) + 454, 10);
}
