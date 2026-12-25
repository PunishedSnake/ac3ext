/*
 * ports/o2_c/selector_cards.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_cards.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

/* 800F8FA8 */
u32 o2_selector_cards(u32 packet, u32 ot)
{
    if (!o2_fade_state(8)) return packet;
    const u32 kSelector = 0x80112E10u;
    u32 label(u32 category, u32 offset) {
        const u32 scene = mem_r32(G_SCENE);
        return o2_aircraft_label(mem_r16s(scene + SC_MISSION), mem_r16s(scene + SC_AIRCRAFT), category, mem_r8(mem_r32(kSelector) + offset)) & 255u;
    }
    const u32 upperOld = label(0, 20), lowerOld = label(2, 21), upperNew = label(0, 22), lowerNew = label(2, 23);
    const s32 upperFade = o2_fade_value(9), lowerFade = o2_fade_value(10);
    const u32 upperState = o2_fade_state(9), lowerState = o2_fade_state(10);
    const s32 panelFade = o2_fade_value(8), remaining = wrap_sub(25, panelFade);
    const s32 slide = o2_fade_state(8) == 2 ? 0 : wrap_mul(wrap_mul(remaining, 325), remaining) / 625;
    void sprite(u32 card, u32 palette, s32 x, s32 y, s32 textureSlide) {
        put_sprite(ot + 4, 0x66808080u, dr_pt((u32)x, (u32)y),
                   dr_uv(48 * (card & 3u) + (u32)textureSlide, 10 + 88 * ((card >> 2) & 1u)) | (((palette >> 3) + 24) * 64 | 27) << 16, dr_pt(48, 88));
    }
    void cardArea(s32 y) {
        const s32 x = wrap_add(slide, 234), narrowed = ((s16)(x));
        if (narrowed < 320) put_area(ot + 4, narrowed, y, narrowed + 48 < 320 ? 48 : (s16)wrap_sub(320, x), 88);
    }
    put_area_at(ot + 4, 0x800CD398u);
    const s32 upperOffset = wrap_mul(upperFade, 48) / 10;
    sprite(upperState == 3 ? upperNew : upperOld, upperNew, wrap_add(slide + 234, upperOffset), 68, 0);
    sprite(upperState == 3 ? upperOld : upperNew, upperNew, wrap_add(slide + 186, upperOffset), 68, 0);
    cardArea(68);
    const s32 lowerOffset = wrap_mul(lowerFade, 48) / 10;
    const u32 first = lowerState == 3 ? lowerNew : lowerOld, second = lowerState == 3 ? lowerOld : lowerNew;
    sprite(first, first, wrap_add(slide + 234, lowerOffset), 184, lowerState == 3 ? slide : 0);
    sprite(second, second, wrap_add(slide + 186, lowerOffset), 184, lowerState == 3 ? slide : 0);
    cardArea(184);
    put_mode(ot + 4, 0, 0, 76);
    const u32 ratings = 0x8010EAC0u + 4 * mem_r8(mem_r32(kSelector) + 0x119);
    for (u32 rating = 0; rating < 3; ++rating)
        put_box(ot + 4, 0x60D5E5E5u, dr_pt((u32)(slide + 266), 314 + 19 * rating), dr_pt(38 * mem_r8(ratings + rating) / 15, 8));
    o2_flag(12, mem_r8(ratings + 3)); o2_flag(13, mem_r8(mem_r32(kSelector) + 0x119));
    if (o2_fade_state(8) == 2) o2x_hangar_weapon_text();
    return packet;
}
