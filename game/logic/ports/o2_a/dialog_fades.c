/*
 * ports/o2_a/dialog_fades.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/dialog_fades.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_DIALOG (0x80112DDCu)
#define K_HANGAR (0x80112DA8u)

#define K_SCENE_MODE (2388)
#define K_SCENE_FLAGS (2412)
#define K_DIALOG_TICK (420)

#define K_HELD_BUTTONS (296)
#define K_PRESSED_BUTTONS (300)

/* 800CDBF0 */
u32 o2_hangar_mode_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 mode = mem_r16s(mem_r32(G_SCENE) + K_SCENE_MODE);
    if (mode == 0 || mode == 3) o2_hangar_fly();
    const u32 scene = mem_r32(G_SCENE);
    if (mem_r16s(scene + K_SCENE_MODE) == 2 || (mem_r32(scene + K_SCENE_FLAGS) & 32))
        o2_hangar_fly();
    return 1;
}

/* 800CDC68 */
u32 o2_hangar_mode_active(void)
{
    
    const u32 scene = mem_r32(G_SCENE);
    const s32 mode = mem_r16s(scene + K_SCENE_MODE);
    if (mode == 0 || mode == 2 || mode == 3 || (mem_r32(scene + K_SCENE_FLAGS) & 32))
        return mem_r32(mem_r32(K_HANGAR) + 20) == 1 ? 2 : 0;
    return 0;
}

/* 800D24E8 */
void o2_dialog_first_fade_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_entry_state(0, 1) == 0) {
        const u32 menu = mem_r32(K_MENU);
        mem_w32(menu + K_DIALOG_TICK, mem_r32(menu + K_DIALOG_TICK) + 1);
    }
    if (o2_fade_state(1) == 2) mem_w8(mem_r32(K_DIALOG) + 1, 2);
    o2_flag(5, mem_r8(mem_r32(K_DIALOG) + 4));
}

/* 800D2D74 */
void o2_dialog_second_fade_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_entry_state(0, 1) == 0) {
        const u32 menu = mem_r32(K_MENU);
        mem_w32(menu + K_DIALOG_TICK, mem_r32(menu + K_DIALOG_TICK) + 1);
    }
    if (o2_fade_state(1) == 2) mem_w8(mem_r32(K_DIALOG) + 1, 5);
    o2_flag(5, mem_r8(mem_r32(K_DIALOG) + 5));
}

/* 800DA5EC */
void o2_dialog_confirm_fade(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + K_PRESSED_BUTTONS) & 16) && !(mem_r32(scene + K_HELD_BUTTONS) & 0x2F))
        o2_fade_set(1, 2, 30, 30);
    if (o2_fade_state(1) == 2) mem_w8(mem_r32(K_DIALOG) + 1, 2);
}

/* 800DCDC4 */
void o2_dialog_fade_reset(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_fade_state(1) == 2) {
        mem_w8(mem_r32(K_DIALOG), 0);
        mem_w8(mem_r32(K_DIALOG) + 1, 0);
    }
}
