/*
 * ports/o2_a/metadata_navigation.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/metadata_navigation.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_SCREENS (0x80112DC0u)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

/* 800D7750 */
u32 o2_metadata_icon_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 category = mem_r16s(dialog() + 12);
    void position(u32 selection, s32 x) {
        if (mem_r8(dialog() + 30) == selection)
            o2_entry_position(2, category == 0 ? 9 : 11, ((u32)(x)), 0);
    }
    __auto_type begin = [&] {
        mem_w8(dialog() + 34, 1);
        const u32 current = dialog(), group = ((u32)(mem_r16s(current + 12)));
        mem_w8(current + 32, mem_r8(current + 132 + 4 * group + mem_r8(current + 30) - 1) >> 1);
    };
    __auto_type confirm = [&] {
        const u32 state = scene();
        return (mem_r32(state + 300) & 16) && !(mem_r32(state + 296) & 0x2F);
    };
    if (category == 0 || category == 3) {
        if (mem_r32(scene() + 304) & 2) {
            sound_play(61);
            const u32 current = dialog(), choice = mem_r8(current + 30);
            if (choice < 4) mem_w8(current + 30, choice + 1);
            else { mem_w8(current + 30, 0); mem_w16(current + 14, 0); }
        }
        position(0, 0); position(1, 40); position(3, -40);
        if (mem_r32(scene() + 304) & 1) {
            sound_play(61);
            const u32 current = dialog(), choice = mem_r8(current + 30);
            if (choice >= 2) mem_w8(current + 30, choice - 1);
            else { mem_w8(current + 30, 0); mem_w16(current + 14, 2); }
        }
        position(0, 0); position(2, 40); position(4, -40);
        if (confirm()) {
            sound_play(60);
            const u32 choice = mem_r8(dialog() + 30);
            if (choice - 1u < 2) o2_fade_set(1, 1, 0, 10);
            if (mem_r8(dialog() + 30) - 3u < 2) o2_fade_set(2, 1, 0, 10);
            begin();
        }
    } else if (category == 1) {
        if (mem_r32(scene() + 304) & 2) {
            sound_play(61); mem_w8(dialog() + 30, 0); mem_w16(dialog() + 14, 0);
        }
        if (mem_r32(scene() + 304) & 1) {
            sound_play(61); mem_w8(dialog() + 30, 0); mem_w16(dialog() + 14, 2);
        }
        if (confirm()) { sound_play(60); o2_fade_set(1, 1, 0, 10); begin(); }
    }
    const u32 current = dialog(), group = ((u32)(mem_r16s(current + 12)));
    const u32 palette = mem_r8(current + 132 + 4 * group + mem_r8(current + 30) - 1);
    mem_w8(flags() + 7, palette == 12 ? 68 : 5 * (palette >> 1) + 17);
    const u32 target = dialog(), selection = mem_r8(target + 30);
    const bool lastSlot = mem_r16s(target + 12) == 1 && selection == 4;
    mem_w8(flags() + 8, lastSlot ? 1 : selection);
    return lastSlot ? flags() : selection;
}
