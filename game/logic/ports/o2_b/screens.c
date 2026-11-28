/*
 * ports/o2_b/screens.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/screens.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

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
    
    GUEST_FRAME(frame, 0x30);
    if (!o2_op_on(command, 12)) return command + 20;
    const u32 screens = mem_r32(K_SCREENS);
    const u32 packet = mem_r32(screens + 4);
    mem_w32(screens + 4, packet + 16);
    const u32 scratch = mem_r32(K_CLIP_SCRATCH);
    mem_w32(scratch, mem_r32(command));
    mem_w32(scratch + 4, mem_r32(command + 4));
    if (!o2_clip()) return command + 20;
    const u32 clipped = mem_r32(K_CLIP_SCRATCH);
    for (u32 point = 0; point < 2; ++point) {
        mem_w16(packet + 8 + 4 * point, mem_r16(clipped + 4 * point) + mem_r16(screenEntry + K_X));
        mem_w16(packet + 10 + 4 * point, mem_r16(clipped + 2 + 4 * point) + mem_r16(screenEntry + K_Y));
    }
    mem_w8(packet + 3, 3);
    mem_w32(packet + 4, mem_r8(command + 8) | (mem_r8(command + 9) << 8) | (mem_r8(command + 10) << 16));
    mem_w8(packet + 7, mem_r8(command + 11) ? 0x42u : 0x40u);
    ot_link(o2_op_slot(ot), packet);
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
    
    const u32 menu = mem_r32(K_MENU), packet = mem_r32(menu + 0x274);
    mem_w32(menu + 0x274, packet + 16);
    mem_w8(packet + 3, 3);
    mem_w8(packet + 7, 0x40);
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, 0x60);
    mem_w16(packet + 8, x0); mem_w16(packet + 10, y0);
    mem_w16(packet + 12, x1); mem_w16(packet + 14, y1);
    const u32 slot = o2_op_slot(mem_r32(menu + 8) + 0x24);
    ot_link(slot, packet);
    return mem_r32(slot);
}

/* 800E1040 */
u32 o2_menu_tile(u32 x, u32 y, u32 w, u32 h, u32 semi)
{
    
    const u32 menu = mem_r32(K_MENU), packet = mem_r32(menu + 0x274);
    mem_w32(menu + 0x274, packet + 16);
    mem_w8(packet + 3, 3);
    mem_w8(packet + 7, (semi & 0xFFu) ? 0x62u : 0x60u);
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, 0x60);
    mem_w16(packet + 8, x); mem_w16(packet + 10, y);
    mem_w16(packet + 12, w); mem_w16(packet + 14, h);
    const u32 slot = o2_op_slot(mem_r32(menu + 8) + 0x24);
    ot_link(slot, packet);
    return mem_r32(slot);
}

/* 800E11F4 */
u32 o2_marker_select(u32 state, u32 timer)
{
    
    const u32 screens = mem_r32(K_SCREENS);
    mem_w16(screens + 0x172, state);
    mem_w16(screens + 0x170, timer);
    const u32 mission = ((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION)));
    const u32 mapping = 0x8010ADACu + 4 * mission;
    const u32 row = ((u32)(mem_r16s(mapping)));
    const u32 bit = wrap_shl(1u, ((u32)(mem_r16s(mapping + 2))));
    const u32 visible = screens + 0xF0 + 4 * row;
    const u32 mask = mem_r32(visible) | bit;
    mem_w32(visible, mask);
    mem_w16(screens + 0x174, mem_r16(mapping));
    mem_w16(screens + 0x176, mem_r16(mapping + 2));
    return mask;
}
