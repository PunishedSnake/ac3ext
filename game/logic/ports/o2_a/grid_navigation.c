/*
 * ports/o2_a/grid_navigation.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/grid_navigation.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SELECTOR (0x80112DD0u)
#define K_PANEL (0x80112DB8u)
#define K_COOLDOWN (0x80112DD4u)

#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)
#define K_RECORD_LOADED (0x8009B904u)

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static bool repeat(u32 button)
{ return (mem_r32(scene() + 304) & button) != 0; }

static bool pressed(u32 button, u32 blocked)
{
    const u32 state = scene(); return (mem_r32(state + 300) & button) && !(mem_r32(state + 296) & blocked);
}

void o2_grid_navigate(bool panel)
{
    const u32 global = panel ? K_PANEL : K_SELECTOR, countField = panel ? 184 : 596;
    __auto_type grid = [&] { return mem_r32(global); };
    __auto_type lastPage = [&] { return ((s32)(mem_r32(grid() + countField) - 1)) / 4; };
    __auto_type image = [&] {
        const s32 page = mem_r8(grid() + 2);
        if (panel) o2_panel_image_column(page); else o2_selector_image_column(page);
    };
    __auto_type palette = [&] {
        const u32 column = mem_r8(grid() + 3);
        if (panel) o2_panel_palette(column); else o2_selector_palette(column);
    };
    void pageTransition(u32 direction) { mem_w8(flags() + 51, direction); mem_w32(K_COOLDOWN, 12); }
    if (mem_r32(K_COOLDOWN) == 0) {
        const u32 page = mem_r8(grid() + 2);
        o2_flag(49, (((s32)(page)) < lastPage() ? 2u : 0u) | (page ? 1u : 0u));
        mem_w8(flags() + 51, 0);
    } else mem_w32(K_COOLDOWN, mem_r32(K_COOLDOWN) - 1);
    if (repeat(2)) {
        const u32 current = grid(), column = mem_r8(current + 3), index = column + 4 * mem_r8(current + 2);
        if (((s32)(index)) < ((s32)(mem_r32(current + countField) - 1))) {
            if (column < 3) mem_w8(current + 3, column + 1);
            else {
                mem_w8(current + 3, 0); const u32 target = grid(); mem_w8(target + 2, mem_r8(target + 2) + 1);
                image(); pageTransition(2);
            }
            sound_play(61); palette();
        }
    }
    if (repeat(1)) {
        const u32 current = grid(), column = mem_r8(current + 3);
        if (column != 0) { mem_w8(current + 3, column - 1); sound_play(61); palette(); }
        else if (mem_r8(current + 2) != 0) {
            mem_w8(current + 3, 3); const u32 target = grid(); mem_w8(target + 2, mem_r8(target + 2) - 1);
            image(); pageTransition(1); sound_play(61); palette();
        }
    }
    if (repeat(512) && ((s32)(mem_r8(grid() + 2))) < lastPage()) {
        const u32 target = grid(); mem_w8(target + 2, mem_r8(target + 2) + 1);
        const u32 current = grid(), count = mem_r32(current + countField), index = 4 * mem_r8(current + 2) + mem_r8(current + 3);
        if (((s32)(index)) >= ((s32)(count))) {
            const s32 last = ((s32)(count - 1)); mem_w8(current + 3, ((u32)(last % 4)));
        }
        if (!panel) sound_play(61);
        image(); palette();
        if (panel) sound_play(61);
        pageTransition(2);
    }
    if (repeat(256) && mem_r8(grid() + 2) != 0) {
        const u32 target = grid(); mem_w8(target + 2, mem_r8(target + 2) - 1);
        if (!panel) sound_play(61);
        image(); palette();
        if (panel) sound_play(61);
        pageTransition(1);
    }
}

/* 800CF9A8 */
u32 o2_selector_grid_input(void)
{
    
    GUEST_FRAME(frame, 32);
    o2_grid_navigate(false);
    if (pressed(16, 0x2F)) {
        sound_play(60); o2_selector_completion_clear(); mem_w8(mem_r32(K_SELECTOR), 2); mem_w8(mem_r32(K_SELECTOR) + 1, 0);
        const u32 current = mem_r32(K_SELECTOR), index = 4 * mem_r8(current + 2) + mem_r8(current + 3);
        const u32 record = mem_r32(0x80109998u + 4 * mem_r8(current + 516 + index));
        const u32 list = mem_r32(0x800BCE50u) + 96; mem_w32(list, record);
        const u32 buffer = mem_alloc(records_size(list, 1));
        mem_w32(scene() + 68, 1); request_records(mem_r32(0x800BCE50u) + 96, 1, buffer, K_RECORD_LOADED);
    }
    if (pressed(32, 0x5F)) { sound_play(59); mem_w8(mem_r32(K_SELECTOR), 2); mem_w8(mem_r32(K_SELECTOR) + 1, 1); }
    const u32 unlocks = scene() + 3400;
    mem_w8(flags() + 52, mem_r8(mem_r32(K_SELECTOR) + 3));
    for (u32 i = 0; i < 4; ++i) {
        const u32 current = mem_r32(K_SELECTOR), index = 4 * mem_r8(current + 2) + i;
        const bool present = ((s32)(index)) < mem_r32s(current + 596);
        if (present) {
            mem_w8(flags() + 53 + i, mem_r8(unlocks + mem_r8(current + 516 + index))); mem_w8(flags() + 57 + i, 1);
        } else { mem_w8(flags() + 53 + i, 0); mem_w8(flags() + 57 + i, 0); }
    }
    return 0;
}

/* 800D0C34 */
u32 o2_panel_grid_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 drive = kcd_drive_state();
    o2_group_set(0, 11); o2_grid_navigate(true);
    if (pressed(16, 0x2F) && drive != 1) {
        for (u32 fade = 1; fade <= 5; ++fade) o2_fade_set(fade, 0, 0, 0);
        o2_flag(48, 1);
        const u32 menu = mem_r32(K_MENU), current = mem_r32(K_PANEL), index = 4 * mem_r8(current + 2) + mem_r8(current + 3);
        mem_w16(menu + 134, 0); mem_w8(menu + 125, 4); mem_w16(menu + 292, mem_r8(current + 4 + index));
    }
    if (pressed(32, 0x5F) && drive != 1) { mem_w8(mem_r32(K_MENU) + 125, 5); mem_w16(mem_r32(K_MENU) + 134, 0); }
    const u32 unlocks = scene() + 3480;
    mem_w8(flags() + 52, mem_r8(mem_r32(K_PANEL) + 3));
    for (u32 i = 0; i < 4; ++i) {
        const u32 current = mem_r32(K_PANEL), index = 4 * mem_r8(current + 2) + i;
        const bool present = ((s32)(index)) < mem_r32s(current + 184);
        if (present) {
            mem_w8(flags() + 53 + i, mem_r8(unlocks + mem_r8(current + 4 + index))); mem_w8(flags() + 57 + i, 2);
        } else { mem_w8(flags() + 53 + i, 0); mem_w8(flags() + 57 + i, 0); }
    }
    return 0;
}
