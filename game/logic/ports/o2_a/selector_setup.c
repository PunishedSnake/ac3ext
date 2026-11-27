/*
 * ports/o2_a/selector_setup.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/selector_setup.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SELECTOR (0x80112DD0u)
#define K_PANEL (0x80112DB8u)

#define K_SCREENS (0x80112DC0u)
#define K_SETUP_DELAY (624)
#define K_IDS (516)
#define K_COUNT (596)

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

/* 800CF6C0 */
void o2_selector_strips(void)
{
    
    GUEST_FRAME(frame, 40);
    void link(u32 packet) {
        const u32 menu = mem_r32(K_MENU), table = mem_r32(menu + 8);
        mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(table) & 0x00FFFFFFu));
        const u32 currentTable = mem_r32(menu + 8);
        mem_w32(currentTable, (mem_r32(currentTable) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    }
    for (u32 row = 0; row < 11; ++row) {
        const u32 packet = mem_r32(mem_r32(K_SELECTOR) + 512) + 20 * row;
        mem_w8(packet + 3, 4); mem_w8(packet + 7, 0x64);
        mem_w16(packet + 8, 101); mem_w16(packet + 16, 144);
        mem_w16(packet + 10, 120 + 24 * row);
        mem_w8(packet + 4, 128); mem_w8(packet + 5, 128); mem_w8(packet + 6, 128);
        mem_w8(packet + 12, 0); mem_w8(packet + 13, 18 * row);
        const u32 selector = mem_r32(K_SELECTOR);
        mem_w16(packet + 18, 18);
        const u32 palette = ((mem_r8(selector + 4) + 210) << 6) | 63;
        mem_w16(packet + 14, palette); link(packet);
    }
    const u32 selector = mem_r32(K_SELECTOR), arena = mem_r32(selector + 512);
    const u32 pageX = (((mem_r8(selector + 4) >> 1) * 64 + 640) & 1023) >> 6;
    mem_w32(FRAME_AT(frame, 16), 0);
    set_draw_mode(arena + 240, 0, 0, pageX | 16, 0);
    link(arena + 240);
}

/* 800D0588 */
void o2_selector_allocate(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 menu = mem_r32(K_MENU), unlocks = mem_r32(G_SCENE) + 3400;
    const u32 delay = mem_r32(menu + K_SETUP_DELAY) + 1;
    mem_w32(menu + K_SETUP_DELAY, delay);
    if (((s32)(delay)) < 2) return;
    mem_w32(menu + K_SETUP_DELAY, 0);
    mem_w32(K_SELECTOR, mem_alloc(608));
    for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 field = ((const u32[]){0u, 1u, 3u, 2u})[_i1]; mem_w8(mem_r32(K_SELECTOR) + field, 0); }
    mem_w8(mem_r32(K_MENU) + 125, 1); mem_w8(flags() + 5, 0);
    o2_entry_reset(0, 3); o2_group_set(0, 11);
    mem_w32(mem_r32(K_SELECTOR) + K_COUNT, 0);
    for (u32 id = 0; id < 79; ++id) {
        mem_w8(mem_r32(K_SELECTOR) + K_IDS + id, 0);
        if (mem_r8(unlocks + id) != 0) {
            u32 selector = mem_r32(K_SELECTOR);
            mem_w8(selector + K_IDS + mem_r32(selector + K_COUNT), id);
            selector = mem_r32(K_SELECTOR);
            mem_w32(selector + K_COUNT, mem_r32(selector + K_COUNT) + 1);
        }
    }
    o2_selector_image_column(mem_r8(mem_r32(K_SELECTOR) + 2));
    o2_selector_palette(mem_r8(mem_r32(K_SELECTOR) + 3));
    for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 flag = ((const u32[]){50u, 51u, 52u})[_i2]; mem_w8(flags() + flag, 0); }
    for (u32 i = 0; i < 4; ++i) {
        const u32 selector = mem_r32(K_SELECTOR);
        const bool present = ((s32)(i)) < mem_r32s(selector + K_COUNT);
        mem_w8(flags() + 53 + i, present ? mem_r8(unlocks + mem_r8(selector + K_IDS + i)) : 0);
        mem_w8(flags() + 57 + i, present ? 1 : 0);
    }
}

/* 800D09E8 */
void o2_panel_setup(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 menu = mem_r32(K_MENU), unlocks = mem_r32(G_SCENE) + 3480;
    const u32 delay = mem_r32(menu + K_SETUP_DELAY) + 1;
    mem_w32(menu + K_SETUP_DELAY, delay);
    if (((s32)(delay)) < 2) return;
    mem_w32(menu + K_SETUP_DELAY, 0); mem_w16(menu + 454, 0);
    for (size_t _i3 = 0; _i3 < 4; ++_i3) { const u32 field = ((const u32[]){0u, 1u, 3u, 2u})[_i3]; mem_w8(mem_r32(K_PANEL) + field, 0); }
    mem_w8(mem_r32(K_MENU) + 125, 1); mem_w8(flags() + 5, 1);
    o2_entry_reset(0, 3); o2_group_set(0, 11);
    mem_w32(mem_r32(K_PANEL) + 184, 0);
    for (u32 id = 26; id < 175; ++id) {
        if (mem_r8(mem_r32(G_SCENE) + 3480 + id) != 0) {
            u32 panel = mem_r32(K_PANEL);
            mem_w8(panel + 4 + mem_r32(panel + 184), id);
            panel = mem_r32(K_PANEL);
            mem_w32(panel + 184, mem_r32(panel + 184) + 1);
        }
    }
    o2_panel_image_column(mem_r8(mem_r32(K_PANEL) + 2));
    o2_panel_palette(mem_r8(mem_r32(K_PANEL) + 3));
    mem_w8(flags() + 50, 1); mem_w8(flags() + 51, 0); mem_w8(flags() + 52, 0);
    for (u32 i = 0; i < 4; ++i) {
        const u32 panel = mem_r32(K_PANEL);
        const bool present = ((s32)(i)) < mem_r32s(panel + 184);
        mem_w8(flags() + 53 + i, present ? mem_r8(unlocks + mem_r8(panel + 4 + i)) : 0);
        mem_w8(flags() + 57 + i, present ? 2 : 0);
    }
    o2_flag(49, 0); mem_w32(0x80112DD4u, 0);
}
