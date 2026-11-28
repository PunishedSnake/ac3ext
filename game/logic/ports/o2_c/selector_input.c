/*
 * ports/o2_c/selector_input.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_input.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800F9EC8 */
u32 o2_selector_choose(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kMenu = 0x80112DC4u, kSelector = 0x80112E10u;
    u32 scene(void) { return mem_r32(G_SCENE); }
    bool freeSelection(void) { return (mem_r32(scene() + 0x96C) & 16u) != 0; }
    if (freeSelection() && mem_r16s(mem_r32(kMenu) + 0x1C6) != 3) {
        mem_w32(scene() + 0x130, mem_r32(scene() + 0x130) & 0xFFFFFFC3u);
        mem_w32(scene() + 0x12C, mem_r32(scene() + 0x12C) & 0xFFFFFFC3u);
    }
    o2_flag(1, 0);
    const u32 menu = mem_r32(kMenu);
    if (freeSelection()) {
        if (mem_r16s(scene() + SC_MISSION) == 42) { o2_flag(3, 2); o2_flag(2, 2); }
        else {
            o2_flag(2, (mem_r32(scene() + 0x128) & 4u) ? 1 : 0);
            o2_flag(3, (mem_r32(scene() + 0x128) & 8u) ? 1 : 0);
        }
    } else {
        o2_flag(2, mem_r32(menu + 0xC0) == 0 ? 2 : (mem_r32(scene() + 0x128) & 4u) ? 1 : 0);
        o2_flag(3, mem_r32(menu + 0xC0) == mem_r32(menu + 0xE4) - 1 ? 2 :
                          (mem_r32(scene() + 0x128) & 8u) ? 1 : 0);
    }
    o2_flag(4, mem_r16s(mem_r32(menu + 0x16C) + 0x6A) == 2 ? 1 : 0);
    if (mem_r16s(scene() + SC_MISSION) != 42) {
        const u32 repeat = mem_r32(scene() + 0x130);
        const bool right = (repeat & 8u) != 0, left = !right && (repeat & 4u) != 0;
        if (right || left) {
            bool changed = false;
            if (freeSelection()) {
                o2_aircraft_group(0, mem_r16s(menu + 0x1E0 + 2 * mem_r32(menu + 0xC0)));
                const s32 selected = mem_r32s(menu + 0xC0), last = mem_r16s(menu + 0x262) - 1;
                const s32 next = right ? (selected < last ? wrap_add(selected, 1) : 0) :
                                        (selected > 0 ? wrap_sub(selected, 1) : last);
                mem_w32(menu + 0xC0, next); mem_w32(menu + 0xC4, 0); changed = true;
            } else {
                const s32 selected = mem_r32s(menu + 0xC0), last = wrap_sub(mem_r32s(menu + 0xE4), 1);
                if ((right && selected < last) || (left && selected > 0)) {
                    mem_w32(menu + 0xC0, wrap_add(selected, right ? 1 : -1)); changed = true;
                }
            }
            if (changed) { sound_play(61); o2_fade_set(2, 3, -1, -1); o2_fade_set(8, 3, -1, -1); }
        }
    }
    if (freeSelection()) o2_selector_description(); else o2_selector_model_stage(1);
    if ((mem_r32(scene() + 0x12C) & 16u) && !(mem_r32(scene() + 0x128) & 0x2Fu)) {
        bool confirm = freeSelection();
        if (!confirm) {
            const bool ready = mem_r16s(mem_r32(kMenu) + 0x1C6) == 3;
            confirm = o2_fade_state(2) == 2 && ready;
            if (confirm) for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 fade = ((const u32[]){5u, 6u, 3u, 8u})[_i1]; o2_fade_set(fade, 3, -1, -1); }
        }
        if (confirm) {
            sound_play(91); sound_play(60);
            mem_w16(mem_r32(kSelector) + 2, 1); mem_w16(mem_r32(kSelector), 2);
        }
    }
    if (!(mem_r32(scene() + 0x12C) & 32u)) return 0;
    { const u32 held = mem_r32(scene() + 0x128) & 0x5Fu; if (held) return held; }
    for (size_t _i2 = 0; _i2 < 8; ++_i2) { const u32 fade = ((const u32[]){2u, 1u, 3u, 11u, 5u, 6u, 7u, 8u})[_i2]; o2_fade_set(fade, 3, -1, -1); }
    sound_play(91); sound_play(59); o2_hangar_effect2_exit();
    mem_w16(mem_r32(kSelector) + 2, 2); mem_w16(mem_r32(kSelector), 2);
    return 2;
}
