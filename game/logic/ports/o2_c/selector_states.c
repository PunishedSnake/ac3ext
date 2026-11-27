/*
 * ports/o2_c/selector_states.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_states.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SELECTOR (0x80112E10u)
#define K_FREE_SELECTION (16)

/* 800F9CF0 */
u32 o2_selector_description(void)
{
    
    GUEST_FRAME(frame, 32);
    u32 menu = mem_r32(K_MENU);
    const u32 packet = mem_r32(menu + 0x274);
    mem_w16(packet + 12, 132); mem_w16(packet + 14, 318); mem_w16(packet + 10, 29);
    mem_w8(packet + 3, 3);
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, 0);
    mem_w8(packet + 7, 0x60); mem_w16(packet + 8, 0);
    menu = mem_r32(K_MENU);
    const u32 ot = mem_r32(menu + 8);
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0xFFFFFFu));
    mem_w32(menu + 0x274, packet + 16);
    s32 aircraft = mem_r16s(menu + 0x1E0 + 2 * mem_r32(menu + 0xC0));
    if (aircraft <= 0) aircraft = 1;
    if (aircraft >= 37) aircraft = 36;
    o2_text_font(7);
    o2_text_rgb(0, 128, 0);
    o2_text_at(12, 64);
    o2_text_sprite_label(0x800CD66Cu);
    const u32 description = 0x8010EB3Cu + 12 * ((u32)(aircraft));
    u32 result = 0;
    const u32 lineY[] = {96, 112, 144};
    for (u32 line = 0; line < 3; ++line) {
        o2_text_at(12, lineY[line]);
        result = o2_text_sprite_label(mem_r32(description + 4 * line));
    }
    return result;
}

/* 800F9E68 */
u32 o2_selector_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 selector = mem_r32(K_SELECTOR);
    mem_w16(selector + 2, 0); mem_w16(selector, 1);
    o2_flag(4, 0);
    return mem_r32(mem_r32(G_SCENE) + 0x96C) & K_FREE_SELECTION ? o2_selector_description() : 0;
}

/* 800FA860 */
u32 o2_selector_fade_in(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_flag(1, 1); o2_flag(4, 0);
    if (o2_fade_state(8) == 2) {
        const u32 selector = mem_r32(K_SELECTOR);
        mem_w16(selector, 4); mem_w16(selector + 2, 0);
    }
    return mem_r32(mem_r32(G_SCENE) + 0x96C) & K_FREE_SELECTION ? o2_selector_description() : 0;
}

/* 800FA8E0 */
u32 o2_selector_confirm(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r32(mem_r32(G_SCENE) + 0x96C) & K_FREE_SELECTION) o2_selector_description();
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x12C) & 16u) && !(mem_r32(scene + 0x128) & 47u)) {
        for (size_t _i1 = 0; _i1 < 5; ++_i1) { const u32 fade = ((const u32[]){8u, 2u, 8u, 1u, 7u})[_i1]; o2_fade_set(fade, 3, -1, -1); }
        sound_play(91); sound_play(60);
        const u32 selector = mem_r32(K_SELECTOR);
        mem_w16(selector, 5); mem_w16(selector + 2, 1);
    }
    scene = mem_r32(G_SCENE);
    u32 result = mem_r32(scene + 0x12C) & 32u;
    if (result) {
        result = mem_r32(scene + 0x128) & 95u;
        if (!result) {
            o2_fade_set(8, 3, -1, -1);
            sound_play(91); sound_play(59);
            const u32 selector = mem_r32(K_SELECTOR);
            mem_w16(selector, 5); mem_w16(selector + 2, 2);
            return 2;
        }
    }
    return result;
}

/* 800FAA48 */
u32 o2_selector_exit(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_flag(4, mem_r16s(mem_r32(K_SELECTOR) + 2) == 2 ? 0 : 1);
    if (o2_fade_state(8)) {
        o2_selector_palette_draw(((u32)(o2_fade_value(8))));
    } else {
        u32 selector = mem_r32(K_SELECTOR);
        if (mem_r16s(selector + 2) == 1) {
            mem_w32(selector + 16, 0);
            const u32 menu = mem_r32(K_MENU);
            mem_w16(menu + 0x84, 3); mem_w16(menu + 0x86, 0);
            o2_selector_commit_variants();
            heap_set(mem_r32(K_SELECTOR));
            o2_voice_control(3, 0);
            sound_play(90);
        }
        selector = mem_r32(K_SELECTOR);
        if (mem_r16s(selector + 2) == 2) {
            if (!(mem_r32(mem_r32(G_SCENE) + 0x96C) & K_FREE_SELECTION)) {
                for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 fade = ((const u32[]){3u, 5u, 6u})[_i2]; o2_fade_set(fade, 1, 0, 25); }
                o2_fade_set(8, 1, 0, 25);
            } else o2_fade_set(3, 1, 0, 25);
            o2_group_set(0, 0x7701);
            sound_play(90);
            selector = mem_r32(K_SELECTOR);
            mem_w16(selector, 0);
            mem_w32(selector + 16, mem_r32(selector + 16) | 2u);
        }
    }
    const u32 freeSelection = mem_r32(mem_r32(G_SCENE) + 0x96C) & K_FREE_SELECTION;
    return freeSelection ? o2_selector_description() : 0;
}
