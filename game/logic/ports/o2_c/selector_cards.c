/*
 * ports/o2_c/selector_cards.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_cards.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800F8FA8 */
u32 o2_selector_cards(u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 120);
    if (!o2_fade_state(8)) return packet;
    const u32 kSelector = 0x80112E10u;
    u32 label(u32 category, u32 offset) {
        const u32 scene = mem_r32(G_SCENE);
        return o2_aircraft_label(mem_r16s(scene + SC_MISSION), mem_r16s(scene + SC_AIRCRAFT), category, mem_r8(mem_r32(kSelector) + offset));
    }
    mem_w8(FRAME_AT(frame, 64), label(0, 20)); mem_w8(FRAME_AT(frame, 65), label(2, 21));
    const u32 upperIncoming = label(0, 22);
    mem_w8(FRAME_AT(frame, 66), label(2, 23));
    s32 fadeValue(u32 fade) { return o2_fade_value(fade); }
    const s32 upperFade = fadeValue(9), lowerFade = fadeValue(10);
    mem_w32(FRAME_AT(frame, 56), lowerFade);
    const u32 upperState = o2_fade_state(9); mem_w32(FRAME_AT(frame, 72), upperState);
    const u32 lowerState = o2_fade_state(10); mem_w32(FRAME_AT(frame, 60), lowerState);
    const s32 panelFade = fadeValue(8);
    const u32 panelState = o2_fade_state(8);
    mem_w32(FRAME_AT(frame, 24), mem_r32(0x800CD398u)); mem_w32(FRAME_AT(frame, 28), mem_r32(0x800CD39Cu));
    void link(u32 primitive) {
        mem_w32(primitive, (mem_r32(primitive) & 0xFF000000u) | (mem_r32(ot + 4) & 0xFFFFFFu));
        mem_w32(ot + 4, (mem_r32(ot + 4) & 0xFF000000u) | (primitive & 0xFFFFFFu));
    }
    set_draw_area(packet, FRAME_AT(frame, 24)); link(packet); packet += 12;
    const s32 remaining = wrap_sub(25, panelFade);
    const s32 slide = panelState == 2 ? 0 : wrap_mul(wrap_mul(remaining, 325), remaining) / 625;
    void sprite(u32 card, u32 palette, s32 x, s32 y, s32 textureSlide) {
        mem_w8(packet + 3, 4); mem_w8(packet + 7, 0x66);
        for (u32 channel = 4; channel < 7; ++channel) mem_w8(packet + channel, 128);
        mem_w16(packet + 16, 48); mem_w16(packet + 18, 88);
        mem_w16(packet + 14, ((palette >> 3) + 24) * 64 | 27);
        mem_w16(packet + 8, x); mem_w16(packet + 10, y);
        mem_w8(packet + 12, 48 * (card & 3u) + textureSlide);
        mem_w8(packet + 13, 10 + 88 * ((card >> 2) & 1u));
        link(packet); packet += 20;
    }
    const s32 upperOffset = wrap_mul(upperFade, 48) / 10;
    const u32 upperOld = mem_r8(FRAME_AT(frame, 64)), upperNew = upperIncoming & 255u;
    sprite(upperState == 3 ? upperNew : upperOld, upperNew, wrap_add(slide + 234, upperOffset), 68, 0);
    sprite(upperState == 3 ? upperOld : upperNew, upperNew, wrap_add(slide + 186, upperOffset), 68, 0);
    void cardArea(s32 y) {
        const s32 x = wrap_add(slide, 234), narrowed = ((s16)(x));
        mem_w16(FRAME_AT(frame, 32), x); mem_w16(FRAME_AT(frame, 34), y);
        mem_w16(FRAME_AT(frame, 36), narrowed + 48 < 320 ? 48 : wrap_sub(320, x));
        mem_w16(FRAME_AT(frame, 38), 88);
        if (narrowed < 320) { set_draw_area(packet, FRAME_AT(frame, 32)); link(packet); }
        packet += 12;
    }
    cardArea(68);
    const u32 lowerOld = mem_r8(FRAME_AT(frame, 65)), lowerNew = mem_r8(FRAME_AT(frame, 66));
    const s32 lowerOffset = wrap_mul(lowerFade, 48) / 10;
    const u32 first = lowerState == 3 ? lowerNew : lowerOld, second = lowerState == 3 ? lowerOld : lowerNew;
    sprite(first, first, wrap_add(slide + 234, lowerOffset), 184, lowerState == 3 ? slide : 0);
    sprite(second, second, wrap_add(slide + 186, lowerOffset), 184, lowerState == 3 ? slide : 0);
    cardArea(184);
    mem_w32(FRAME_AT(frame, 16), 0); set_draw_mode(packet, 0, 0, 76, 0); link(packet); packet += 12;
    const u32 ratings = 0x8010EAC0u + 4 * mem_r8(mem_r32(kSelector) + 0x119);
    const u32 bar = FRAME_AT(frame, 40);
    mem_w8(FRAME_AT(frame, 48), 229); mem_w8(FRAME_AT(frame, 49), 229); mem_w8(FRAME_AT(frame, 50), 213); mem_w8(FRAME_AT(frame, 51), 0);
    for (u32 rating = 0; rating < 3; ++rating) {
        mem_w16(bar, slide + 266); mem_w16(bar + 2, 314 + 19 * rating);
        mem_w16(bar + 4, 38 * mem_r8(ratings + rating) / 15); mem_w16(bar + 6, 8);
        const u32 world = mem_r32(G_WORLD);
        mem_w32(world + 20, o2_rectangle_flat(bar, mem_r32(world + 20), ot + 4));
    }
    o2_flag(12, mem_r8(ratings + 3)); o2_flag(13, mem_r8(mem_r32(kSelector) + 0x119));
    return packet;
}
