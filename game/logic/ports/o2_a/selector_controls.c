/*
 * ports/o2_a/selector_controls.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/selector_controls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SELECTOR (0x80112DD0u)
#define K_SCREENS (0x80112DC0u)

/* 800CFF5C */
void o2_selector_page_transition(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 selector = mem_r32(K_SELECTOR), choice = mem_r8(selector + 1);
    if (choice == 0) {
        mem_w8(selector, 3);
        o2_entry_reset(0, 4);
        o2_fade_set(11, 1, 0, 25);
        o2_group_set(0, 0x4011);
        const u32 selected = mem_r32(K_SELECTOR);
        o2_selector_image(mem_r8(selected + 2), mem_r8(selected + 3));
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 3, 0);
    } else if (choice == 1) {
        o2_group_set(0, 3);
        mem_w8(mem_r32(K_MENU) + 124, 0);
        mem_w8(mem_r32(K_MENU) + 125, 0);
        const u32 menu = mem_r32(K_MENU), buffer = mem_r32(menu + 264);
        mem_w16(menu + 454, 0);
        heap_set(buffer);
    }
}

/* 800D07C0 */
u32 o2_selector_dispatch(u32 second)
{
    
    GUEST_FRAME(frame, 24);
    const u32 selector = mem_r32(K_SELECTOR), buffer = mem_r32(mem_r32(G_SCENE) + 4);
    mem_w32(selector + 512, selector + 8 + 252 * buffer);
    const u32 fn = mem_r32(0x80109D78u + 4 * mem_r8(selector));
    return call_guest(fn, selector, second);
}

/* 800DBFC4 */
u32 o2_scene_settings_apply(u32 settings)
{
    
    mem_w8(mem_r32(G_SCENE) + 924, mem_r8(settings) == 0 ? 1 : 0);
    const u32 setting = mem_r8(settings + 1);
    if (setting <= 2) {
        const u32 scene = mem_r32(G_SCENE), flags = mem_r32(scene + 288);
        if (setting == 2) mem_w32(scene + 288, flags & ~3u);
        else if (setting == 1) mem_w32(scene + 288, (flags | 1) & ~2u);
        else mem_w32(scene + 288, flags | 3);
    }
    const u32 last = mem_r8(settings + 2);
    if (last <= 1) mem_w8(mem_r32(G_SCENE) + 2394, last);
    return 2;
}

/* 800D0034 */
void o2_selector_image_ready(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 selector = mem_r32(K_SELECTOR);
    const u32 id = mem_r8(selector + 516 + 4 * mem_r8(selector + 2) + mem_r8(selector + 3));
    mem_w8(mem_r32(G_SCENE) + 3400 + id, 2);
    o2_flag(49, 0);
    mem_w32(mem_r32(K_SELECTOR) + 604, 0);
    if (mem_r32(mem_r32(G_SCENE) + 68) != 0) return;
    const u32 entries = ld_relocate_dir(mem_r32(mem_r32(0x800BCE50u) + 96));
    o2_upload_pack(mem_r32(entries));
    heap_set(mem_r32(entries));
    mem_w32(mem_r32(K_SELECTOR) + 600, 0);
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 1, 0);
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 2, 0);
    o2_fade_set(3, 0, 0, 0); o2_fade_set(4, 0, 0, 0);
    mem_w8(mem_r32(K_SELECTOR), 4);
}

/* 800D12E0 */
void o2_panel_loader_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    if (mem_r16s(mem_r32(K_MENU) + 454) == 3) {
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 50, 1);
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 51, 0);
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 52, mem_r8(mem_r32(0x80112DB8u) + 3));
        o2_panel_image_column(mem_r8(mem_r32(0x80112DB8u) + 2));
        o2_panel_palette(mem_r8(mem_r32(0x80112DB8u) + 3));
        mem_w8(mem_r32(K_MENU) + 125, 1);
        o2_group_set(0, 11); o2_fade_set(1, 1, 0, 120); o2_flag(50, 1);
        mem_w8(mem_r32(G_SCENE) + 2398, 0);
        o2_flag(1, mem_r8(mem_r32(K_MENU) + 126) + 1);
    }
    const u32 phase = ((u32)(mem_r16s(mem_r32(K_MENU) + 454)));
    call_guest(mem_r32(0x8010984Cu + 4 * phase), 0, 0);
}

/* 800CF854 */
void o2_selector_screen_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 unlocks = mem_r32(G_SCENE) + 3400;
    mem_w8(mem_r32(K_SELECTOR), 1);
    o2_selector_image_column(mem_r8(mem_r32(K_SELECTOR) + 2));
    for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 flag = ((const u32[]){2u, 50u, 51u, 52u})[_i1]; mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + flag, 0); }
    o2_flag(49, 0); mem_w32(0x80112DD4u, 0);
    for (u32 i = 0; i < 4; ++i) {
        const u32 selector = mem_r32(K_SELECTOR);
        const bool present = ((s32)(i)) < mem_r32s(selector + 596);
        const u32 value = present ? mem_r8(unlocks + mem_r8(selector + 516 + i)) : 0;
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 53 + i, value);
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 57 + i, present ? 1 : 0);
    }
}
