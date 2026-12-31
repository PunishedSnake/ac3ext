/*
 * ports/o2_b/screens.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/screens.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_CLIP_SCRATCH (0x80112DB4u)

#define K_ENTRIES (0x16Cu)
#define K_MOTION_TIMER (0x1A4u)

#define K_ENTRY_BYTES (12u)

#define K_X (4u)
#define K_Y (6u)
#define K_SPEED (8u)
#define K_STATE (10u)

#define K_ENTERING (0u)
#define K_STILL (1u)
#define K_LEAVING (2u)
#define K_GONE (3u)

static u32 entry(u32 screen)
{
    return mem_r32(mem_r32(K_MENU) + K_ENTRIES) + K_ENTRY_BYTES * screen;
}

/* 800E01C4 */
u32 o2_line_command(u32 command, u32 ot, u32 screenEntry)
{
    if (!o2_op_on(command, 12)) return command + 20;
    const u32 scratch = mem_r32(K_CLIP_SCRATCH);
    mem_w32(scratch, mem_r32(command));
    mem_w32(scratch + 4, mem_r32(command + 4));
    if (!o2_clip()) return command + 20;
    const u32 clipped = mem_r32(K_CLIP_SCRATCH), x = mem_r16(screenEntry + K_X), y = mem_r16(screenEntry + K_Y);
    screen_line(o2_op_slot(ot), command, dr_pt(mem_r16(clipped) + x, mem_r16(clipped + 2) + y),
                dr_pt(mem_r16(clipped + 4) + x, mem_r16(clipped + 6) + y));
    return command + 20;
}

/* 800E03D4 */
void o2_slide_screen_side(u32 screen)
{
    
    GUEST_FRAME(frame, 0x20);
    u32 e = entry(screen);
    switch (mem_r16s(e + K_STATE)) {
    case K_ENTERING: {
        const s32 timer = mem_r32s(mem_r32(K_MENU) + K_MOTION_TIMER);
        if (timer <= 0) return;
        if (timer < 27) {
            mem_w16(e + K_X, mem_r16(e + K_X) + mem_r16(e + K_SPEED));
            e = entry(screen);
            if (mem_r16s(e + K_SPEED) > 0) mem_w16(e + K_SPEED, mem_r16(e + K_SPEED) - 1);
        } else if (timer < 29) {
            mem_w16(e + K_X, mem_r16(e + K_X) + 3);
        } else if (timer < 31) {
            if (timer == 29) sound_play(92);
            e = entry(screen);
            mem_w16(e + K_X, mem_r16(e + K_X) - 1);
        } else {
            mem_w16(e + K_SPEED, 0);
            mem_w16(entry(screen) + K_STATE, K_STILL);
        }
        return;
    }
    case K_LEAVING:
        mem_w16(e + K_X, mem_r16(e + K_X) - mem_r16(e + K_SPEED));
        e = entry(screen);
        if (mem_r16s(e + K_X) < -319) mem_w16(e + K_STATE, K_GONE);
        else mem_w16(e + K_SPEED, mem_r16(e + K_SPEED) + 2);
        return;
    default: return;
    }
}

/* 800E056C */
void o2_slide_screen_top(u32 screen)
{
    
    GUEST_FRAME(frame, 0x20);
    u32 e = entry(screen);
    switch (mem_r16s(e + K_STATE)) {
    case K_ENTERING: {
        if (mem_r32(mem_r32(K_MENU) + K_MOTION_TIMER) == 43) sound_play(92);
        const s32 timer = mem_r32s(mem_r32(K_MENU) + K_MOTION_TIMER);
        e = entry(screen);
        if (timer < 31) {
            mem_w16(e + K_Y, mem_r16(e + K_Y) + mem_r16(e + K_SPEED));
            e = entry(screen);
            if (mem_r16s(e + K_SPEED) > 0) mem_w16(e + K_SPEED, mem_r16(e + K_SPEED) - 1);
        } else if (timer < 33) mem_w16(e + K_Y, mem_r16(e + K_Y) + 8);
        else if (timer < 35) mem_w16(e + K_Y, mem_r16(e + K_Y) - 4);
        else {
            mem_w16(e + K_STATE, K_STILL);
            mem_w16(mem_r32(mem_r32(K_MENU) + K_ENTRIES) + 0x5C, ((u32)(-44)));
        }
        if (mem_r32(mem_r32(K_MENU) + K_MOTION_TIMER) == 33) sound_play(92);
        const u32 menu = mem_r32(K_MENU);
        mem_w32(menu + K_MOTION_TIMER, mem_r32(menu + K_MOTION_TIMER) + 1);
        return;
    }
    case K_STILL: {
        const u32 menu = mem_r32(K_MENU);
        if (mem_r32s(menu + K_MOTION_TIMER) < 400)
            mem_w32(menu + K_MOTION_TIMER, mem_r32(menu + K_MOTION_TIMER) + 1);
        return;
    }
    case K_LEAVING: {
        mem_w16(e + K_Y, mem_r16(e + K_Y) + mem_r16(e + K_SPEED));
        e = entry(screen);
        if (mem_r16s(e + K_Y) < -479) mem_w16(e + K_STATE, K_GONE);
        else mem_w16(e + K_SPEED, mem_r16(e + K_SPEED) - 2);
        const u32 menu = mem_r32(K_MENU);
        if (mem_r32s(menu + K_MOTION_TIMER) > 0)
            mem_w32(menu + K_MOTION_TIMER, mem_r32(menu + K_MOTION_TIMER) - 1);
        return;
    }
    default: return;
    }
}

/* 800E0798 */
void o2_slide_screen_bottom(u32 screen)
{
    
    u32 e = entry(screen);
    switch (mem_r16s(e + K_STATE)) {
    case K_ENTERING:
        if (mem_r16s(mem_r32(mem_r32(K_MENU) + K_ENTRIES) + 0x46) != K_STILL) return;
        mem_w16(e + K_Y, mem_r16(e + K_Y) + mem_r16(e + K_SPEED));
        e = entry(screen);
        if (mem_r16s(e + K_Y) < 0) mem_w16(e + K_Y, 0);
        e = entry(screen);
        if (mem_r16s(e + K_SPEED) < 0) mem_w16(e + K_SPEED, mem_r16(e + K_SPEED) + 2);
        else mem_w16(e + K_STATE, K_STILL);
        return;
    case K_STILL:
        if (mem_r16s(e + K_Y) < 0) mem_w16(e + K_Y, 0);
        return;
    case K_LEAVING:
        mem_w16(e + K_Y, mem_r16(e + K_Y) + mem_r16(e + K_SPEED));
        e = entry(screen);
        if (mem_r16s(e + K_Y) >= 480) mem_w16(e + K_STATE, K_GONE);
        else mem_w16(e + K_SPEED, mem_r16(e + K_SPEED) + 4);
        return;
    default: return;
    }
}

/* 800E0F88 */
u32 o2_menu_line(u32 x0, u32 y0, u32 x1, u32 y1)
{
    const u32 run = gr_pos();
    dr_line(0x40606060u, dr_pt(x0, y0), 0, dr_pt(x1, y1));
    dr_put(o2_op_slot(mem_r32(mem_r32(K_MENU) + 8) + 0x24), run);
    return 0;
}

/* 800E1040 */
u32 o2_menu_tile(u32 x, u32 y, u32 w, u32 h, u32 semi)
{
    put_box(o2_op_slot(mem_r32(mem_r32(K_MENU) + 8) + 0x24), (semi & 0xFFu) ? 0x62606060u : 0x60606060u, dr_pt(x, y), dr_pt(w, h));
    return 0;
}

/* 800E11F4 */
u32 o2_marker_select(u32 state, u32 timer)
{
    
    const u32 screens = mem_r32(K_SCREENS);
    mem_w16(screens + 0x172, state);
    mem_w16(screens + 0x170, timer);
    const u32 mission = ((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION)));
    if (mission >= 60) return 0;
    const u32 mapping = 0x8010ADACu + 4 * mission;
    const u32 row = ((u32)(mem_r16s(mapping)));
    if (row >= 32 || mem_r16(mapping + 2) >= 32) return 0;
    const u32 bit = 1u << mem_r16(mapping + 2);
    const u32 visible = screens + 0xF0 + 4 * row;
    const u32 mask = mem_r32(visible) | bit;
    mem_w32(visible, mask);
    mem_w16(screens + 0x174, mem_r16(mapping));
    mem_w16(screens + 0x176, mem_r16(mapping + 2));
    return mask;
}
