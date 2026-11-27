/*
 * ports/o2_c/aircraft_captions.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_captions.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80103854 */
u32 o2_aircraft_captions_draw(void)
{
    
    GUEST_FRAME(frame, 80);
    const u32 kPanel = 0x80112DACu, kMenu = 0x80112DC4u;
    const s32 newestState = o2_fade_state(2), firstState = o2_fade_state(3), secondState = o2_fade_state(4);
    const u32 secondStateWord = ((u32)(secondState));
    mem_w32(FRAME_AT(frame, 32), secondStateWord);
    const s32 firstTick = o2_fade_value(3);
    const s32 secondTick = o2_fade_value(4);
    const u32 buffer = mem_r32(mem_r32(G_SCENE) + 4), panel = mem_r32(kPanel);
    u32 photo = panel + 0x8D4 + buffer * 40, modes = panel + 0x924 + buffer * 36;
    u32 label = panel + 0x96C + buffer * 40;
    const u32 ot = mem_r32(mem_r32(kMenu) + 8) + 4;
    u32 prepend(u32 packet) {
        mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
        const u32 tag = (mem_r32(ot) & 0xFF000000u) | (packet & 0x00FFFFFFu);
        mem_w32(ot, tag);
        return tag;
    }
    prepend(modes); modes += 12;
    mem_w8(FRAME_AT(frame, 24), 128); mem_w8(FRAME_AT(frame, 25), 128); mem_w8(FRAME_AT(frame, 26), 128); mem_w8(FRAME_AT(frame, 27), 0);
    void cards(u32 portrait, u32 caption, s32 index, s32 photoY, s32 labelY) {
        const s32 column = index % 4, row = index / 4;
        mem_w8(portrait + 12, column * 60); mem_w8(portrait + 13, 187);
        mem_w16(portrait + 14, (((u32)(row + 16)) << 6) | 27);
        mem_w16(portrait + 8, 17); mem_w16(portrait + 10, photoY);
        mem_w8(caption + 12, column * 56 + 32); mem_w8(caption + 13, 180);
        mem_w16(caption + 14, (((u32)(row + 51)) << 6) | 25);
        mem_w16(caption + 8, 17); mem_w16(caption + 10, labelY);
    }
    u32 count = mem_r8(panel + 0x9CE);
    const bool firstVisible = count >= 2 || (count == 1 && newestState != 1);
    if (firstVisible) {
        if (firstState == 0 || firstState == 2) {
            cards(photo, label, ((s32)(count)) - 1, 73, 147);
            const u32 current = mem_r32(kPanel);
            const u32 caption = mem_r32(current + 0xA5C + (mem_r8(current + 0x9CE) - 1) * 4);
            const u32 marker = mem_r32(current + 0x9DC + 4 * mem_r8(caption));
            mem_w16(FRAME_AT(frame, 16), 77); mem_w16(FRAME_AT(frame, 18), 109);
            mem_w16(FRAME_AT(frame, 20), mem_r16(marker + 28)); mem_w16(FRAME_AT(frame, 22), mem_r16(marker + 30));
        } else {
            const s32 offset = wrap_mul(firstTick, 107) / 30;
            cards(photo, label, ((s32)(count)) - 2, wrap_add(offset, 73), wrap_add(offset, 147));
        }
    }
    photo += 20; label += 20;
    count = mem_r8(mem_r32(kPanel) + 0x9CE);
    const bool secondVisible = count >= 3 || (count == 2 && firstState != 1);
    if (secondVisible) {
        if (secondState == 0 || secondState == 2)
            cards(photo, label, ((s32)(count)) - 2, 180, 254);
        else {
            const s32 offset = wrap_mul(secondTick, 311) / 30;
            cards(photo, label, ((s32)(count)) - 3, wrap_add(offset, 180), wrap_add(offset, 254));
        }
    }
    const u32 current = mem_r32(kPanel), currentBuffer = mem_r32(mem_r32(G_SCENE) + 4);
    photo = current + 0x8D4 + 40 * currentBuffer;
    if (firstVisible && !mem_r8(current + 0x9D6)) { prepend(photo); photo += 20; }
    if (secondVisible && !mem_r8(mem_r32(kPanel) + 0x9D6)) prepend(photo);
    if (!mem_r8(mem_r32(kPanel) + 0x9D6)) { prepend(modes); modes += 12; }
    label = mem_r32(kPanel) + 0x96C + 40 * mem_r32(mem_r32(G_SCENE) + 4);
    if (firstVisible && !mem_r8(mem_r32(kPanel) + 0x9D6)) { prepend(label); label += 20; }
    if (secondVisible && !mem_r8(mem_r32(kPanel) + 0x9D6)) prepend(label);
    return prepend(modes);
}
