/*
 * ports/o2_c/selector_cards.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_cards.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

static void card_put(u32 ot, u32 card, u32 palette, s32 x, s32 y, s32 texture_slide)
{
    put_sprite(ot + 4, 0x66808080u, dr_pt((u32)x, (u32)y),
               dr_uv(48 * (card & 3u) + (u32)texture_slide, 10 + 88 * ((card >> 2) & 1u)) | (((palette >> 3) + 24) * 64 | 27) << 16, dr_pt(48, 88));
}
/* the bars damage, rate and range, the kind of its shells, and its name: a gun 0 to 5, a weapon 7 to 15 */
void o2x_selector_ratings(u32 card, s32 slide)
{
    if (card >= 16) return;
    const u32 ot = mem_r32(mem_r32(0x80112DC4u) + 8), ratings = 0x8010EAC0u + 4 * card;
    for (u32 rating = 0; rating < 3; ++rating)
        put_box(ot + 4, 0x60D5E5E5u, dr_pt((u32)(slide + 266), 314 + 19 * rating), dr_pt(38 * mem_r8(ratings + rating) / 15, 8));
    o2_flag(12, mem_r8(ratings + 3)); o2_flag(13, card);
}
/* One card in its frame, which is 48 dots wide from 234 on, and `slide` further
 * when the page goes: `beside` it while it changes places with another.
 * dimmed: as if the cursor were elsewhere. */
void o2x_selector_card(u32 card, s32 beside, s32 slide, s32 y, bool dimmed)
{
    const u32 ot = mem_r32(mem_r32(0x80112DC4u) + 8);
    const s32 x = 234 + slide, w = AC3_MIN(48, 320 - x);
    if (w <= 0) return;
    put_area_at(ot + 4, 0x800CD398u);
    card_put(ot, card, card, x + beside, y, 0);
    put_area(ot + 4, x, y, w, 88);
    put_mode(ot + 4, 0, 0, 76);
    if (dimmed) put_box(ot + 4, 0x60989898u, dr_pt((u32)x, (u32)y), dr_pt((u32)w, 88));
}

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
    void sprite(u32 card, u32 palette, s32 x, s32 y, s32 textureSlide) { card_put(ot, card, palette, x, y, textureSlide); }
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
    o2x_selector_ratings(mem_r8(mem_r32(kSelector) + 0x119), slide);
    if (o2_fade_state(8) == 2) o2x_hangar_weapon_text();
    return packet;
}
