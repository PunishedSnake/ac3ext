/*
 * ports/o2_b/briefing.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/briefing.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEFING (0x80112DB0u)
#define K_MENU (0x80112DC4u)

#define K_SCREENS (0x80112DC0u)
#define K_DISPLAY (0x800BCE48u)

#define K_FADE_VALUES (80u)

static s32 fade_value(u32 index)
{
    return mem_r16s(mem_r32(mem_r32(K_SCREENS) + K_FADE_VALUES) + 2 * index);
}

/* 800E6288 */
void o2_launch_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w16(mem_r32(G_SCENE) + 2388, 1);
    o2_group_set(0, 0x01004001u);
    mem_w16(mem_r32(K_MENU) + 134, 1);
    o2_hangar_effect1_set(3);
    o2_hangar_effect2_exit();
    sound_play(104);
    const u32 flags = mem_r32(mem_r32(K_SCREENS) + 92);
    mem_w8(flags + 46, (mem_r32(mem_r32(G_SCENE) + 2412) & 16) ? 0u : 1u);
}

/* 800E6334 */
void o2_launch_wait(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 47))
        o2_hangar_effect1_set(0);
    if (mem_r32(mem_r32(0x80112DA8u) + 20)) return;
    o2_fade_set(1, 3, 30, 0);
    o2_fade_set(15, 3, -1, -1);
    o2_fade_set(11, 3, -1, -1);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + 134, mem_r16(menu + 134) + 1);
}

/* 800E63F4 */
void o2_launch_fade(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 value = fade_value(1);
    if (o2_fade_state(1)) {
        for (u32 channel = 0; channel < 3; ++channel) {
            const s32 colours[] = {143, 135, 83};
            mem_w8(mem_r32(K_DISPLAY) + 16 + channel, ((u32)((colours[channel] * value) / 30)));
        }
        const u32 display = mem_r32(K_DISPLAY);
        mem_w32(display, mem_r32(display) | 8);
        return;
    }
    const u32 scene = mem_r32(G_SCENE);
    const s32 mission = mem_r16s(scene + 908);
    u32 result = 0x60000002u;
    if (mission == 16 || mission == 37) {
        mem_w8(scene + 936, mission == 16 ? 8u : 26u);
        if (mission == 37) mem_w16(mem_r32(G_SCENE) + 908, 57);
        mem_w32(mem_r32(G_SCENE) + 928, 2);
        result = 0x60000005u;
    } else if (mission == 42) mem_w16(scene + 908, 56);
    mem_w32(mem_r32(K_MENU) + 148, result);
}

/* 800EDCC0 */
void o2_brief_image_open(u32 kind)
{
    
    GUEST_FRAME(frame, 72);
    const u32 definition = FRAME_AT(frame, 24);
    mem_w16(definition, 896); mem_w16(definition + 2, 256);
    mem_w16(definition + 12, 768); mem_w16(definition + 14, 1);
    switch (kind) {
    case 0: case 1: case 6: mem_w16(definition + 4, 80); mem_w16(definition + 6, 80); break;
    case 2: mem_w16(definition + 4, 160); mem_w16(definition + 6, 80); break;
    case 3: mem_w16(definition + 4, 144); mem_w16(definition + 6, 64); break;
    case 4: case 9: mem_w16(definition + 4, 128); mem_w16(definition + 6, 96); break;
    case 5: mem_w16(definition + 4, 160); mem_w16(definition + 6, 64); break;
    default: break;
    }
    const u32 imageRect = FRAME_AT(frame, 48), paletteRect = FRAME_AT(frame, 56);
    for (u32 half = 0; half < 4; ++half) mem_w16(imageRect + 2 * half, mem_r16(definition + 2 * half));
    mem_w16(paletteRect, mem_r16(definition + 12)); mem_w16(paletteRect + 2, mem_r16(definition + 14));
    mem_w16(paletteRect + 4, 256); mem_w16(paletteRect + 6, 1);
    const u32 briefing = mem_r32(K_BRIEFING), pack = mem_r32(briefing + 3892);
    const s32 count = mem_r32s(briefing + 5712);
    mem_w32(FRAME_AT(frame, 16), pack); mem_w32(FRAME_AT(frame, 20), ((u32)(count)));
    const u32 updates = o2_image_open(imageRect, briefing + 5748, paletteRect, briefing + 5716, pack, count);
    mem_w32(mem_r32(K_BRIEFING) + 3900, updates);
}

/* 800EDDF4 */
void o2_brief_choices_init(void)
{
    
    GUEST_FRAME(frame, 56);
    const u32 briefing = mem_r32(K_BRIEFING);
    mem_w16(briefing + 5810, 0xFFFF); mem_w8(briefing + 5809, 0);
    o2_flag(1, 0); o2_flag(2, 0);
    o2_fade_set(3, 0, 0, 0);
    o2_fade_set(4, 0, 0, 0);
    const u32 current = mem_r32(mem_r32(K_BRIEFING) + 6300);
    const s32 category = mem_r16s(0x8010B400u + 8 * ((u32)(mem_r16s(current))));
    mem_w8(mem_r32(K_BRIEFING) + 5808, o2_find_halfword(0x8010B37Cu, category, 6));
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 state = mem_r32(K_BRIEFING);
        mem_w32(FRAME_AT(frame, 16), 0);
        set_draw_mode(state + 6252 + 24 * buffer, 0, 0, 0, 0);
        const u32 sprites = state + 5812 + 220 * buffer;
        for (u32 i = 0; i < 11; ++i) {
            const u32 packet = sprites + 20 * i;
            mem_w8(packet + 3, 4); mem_w8(packet + 7, 0x64);
            for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, 0x80);
            mem_w16(packet + 8, 112); mem_w16(packet + 10, 88 + 24 * i);
            mem_w16(packet + 16, 135); mem_w16(packet + 18, 18);
            mem_w8(packet + 12, 0); mem_w8(packet + 13, 18 * i);
        }
    }
    sound_play(62);
}

/* 800EDF84 */
void o2_brief_progress_draw(void)
{
    
    GUEST_FRAME(frame, 56);
    const u32 quad = FRAME_AT(frame, 16), briefing = mem_r32(K_BRIEFING);
    mem_w8(quad + 19, 0);
    mem_w16(quad, 107); mem_w16(quad + 2, 151);
    mem_w16(quad + 4, 109); mem_w16(quad + 6, 151);
    mem_w16(quad + 8, 107);
    const s32 numerator = 106 * mem_r32s(briefing + 3904), denominator = mem_r32s(briefing + 3900);
    if (!denominator) unported(0x800EDFECu, "zero briefing progress total");
    if (numerator == ((s32)(0x80000000u)) && denominator == -1)
        unported(0x800EE004u, "overflowing briefing progress division");
    const u32 bottom = ((u32)(151 + numerator / denominator));
    mem_w16(quad + 10, bottom); mem_w16(quad + 12, 109); mem_w16(quad + 14, bottom);
    for (u32 point = 0; point < 4; ++point) {
        mem_w8(quad + 16 + 4 * point, 0xE5); mem_w8(quad + 17 + 4 * point, 0xE5);
        mem_w8(quad + 18 + 4 * point, 0xD5);
    }
    const u32 menu = mem_r32(K_MENU);
    const u32 next = o2_poly_g4(quad, mem_r32(menu + 628), mem_r32(menu + 8));
    mem_w32(mem_r32(K_MENU) + 628, next);
}
