/*
 * ports/o134/kanji.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/kanji.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_KANJI (0x800DDA50u)

/* 800D7644 */
u32 o1_kanji_setup(u32 paletteX, u32 paletteY)
{
    
    GUEST_FRAME(frame, 88);
    mem_w32(K_KANJI, mem_alloc(12));
    const u32 palette = (paletteY << 6) | ((((u32)(((s32)(paletteX)) >> 4))) & 63u);
    for (u32 field = 0; field < 2; ++field) {
        const u32 packets = mem_alloc(4000), state = mem_r32(K_KANJI);
        mem_w32(state + 4 * field, packets); mem_w32(state + 8, packets);
        for (u32 glyph = 0; glyph < 100; ++glyph) {
            mem_w8(mem_r32(mem_r32(K_KANJI) + 8) + 3, 9);
            mem_w8(mem_r32(mem_r32(K_KANJI) + 8) + 7, 0x2C);
            const u32 packet = mem_r32(mem_r32(K_KANJI) + 8);
            mem_w8(packet + 7, mem_r8(packet + 7) & 0xFDu);
            for (u32 channel = 0; channel < 3; ++channel) mem_w8(mem_r32(mem_r32(K_KANJI) + 8) + 4 + channel, 128);
            const u32 current = mem_r32(K_KANJI);
            mem_w16(mem_r32(current + 8) + 22, 29); mem_w16(mem_r32(current + 8) + 14, palette);
            mem_w32(current + 8, mem_r32(current + 8) + 40);
        }
    }
    const u32 colours = FRAME_AT(frame, 16), rect = FRAME_AT(frame, 48);
    mem_w16(rect, paletteX); mem_w16(rect + 2, paletteY); mem_w16(rect + 4, 16); mem_w16(rect + 6, 1);
    mem_w16(colours, 0); mem_w16(colours + 2, 0x7FFF);
    for (u32 i = 2; i < 16; ++i) mem_w16(colours + 2 * i, 0x8000);
    psx_load_image(rect, colours);
    return 0;
}

/* 800D7868 */
u32 o1_kanji_upload(u32 text)
{
    
    GUEST_FRAME(frame, 168);
    const u32 pixels = FRAME_AT(frame, 16), rect = FRAME_AT(frame, 144);
    mem_w32(rect, mem_r32(0x800CC568u)); mem_w32(rect + 4, mem_r32(0x800CC56Cu));
    while (mem_r8(text)) {
        const u32 source = o1_glyph_rom_address(text);
        if (source == 0xFFFFFFFFu) {
            for (u32 i = 0; i < 128; ++i) mem_w8(pixels + i, 0);
        } else {
            for (u32 row = 0; row < 15; ++row) {
                u32 destination = pixels + row * 8;
                for (u32 half = 0; half < 2; ++half)
                    for (s32 bit = 7 + 8 * half; bit >= ((s32)(8 * half)); --bit) {
                        const u32 value = (mem_r16(source + 2 * row) >> bit) & 1u;
                        if (bit & 1) mem_w8(destination, value);
                        else { if (value) mem_w8(destination, mem_r8(destination) | 16u); ++destination; }
                    }
            }
            for (u32 i = 120; i < 128; ++i) mem_w8(pixels + i, 0);
        }
        psx_load_image(rect, pixels);
        const u32 nextX = (mem_r16(rect) + 4) & 65535u;
        mem_w16(rect, nextX);
        if (!(nextX & 63u)) { mem_w16(rect, nextX - 64); mem_w16(rect + 2, mem_r16(rect + 2) + 16); }
        text += 2;
    }
    return 0;
}

/* 800D7A58 */
u32 o1_kanji_strip(u32 x, u32 y, u32 first, u32 count, u32 table)
{
    
    const s32 start = ((s16)(first)), length = ((s16)(count));
    for (s32 i = 0; i < length; ++i) {
        const s32 cell = start + i, row = cell / 16 * 16;
        const u32 u = ((u32)(cell - row)) * 16, v = ((u32)(row));
    void writeUV(u32 offset, u32 value) { mem_w8(mem_r32(mem_r32(K_KANJI) + 8) + offset, value); }
        writeUV(12, u); writeUV(13, v); writeUV(20, u + 15); writeUV(21, v);
        writeUV(28, u); writeUV(29, v + 15); writeUV(36, u + 15); writeUV(37, v + 15);
        const u32 state = mem_r32(K_KANJI), left = x + 16 * ((u32)(i));
        for (u32 vertex = 0; vertex < 4; ++vertex) {
            mem_w16(mem_r32(state + 8) + 8 + 8 * vertex, left + (vertex & 1u ? 16u : 0u));
            mem_w16(mem_r32(state + 8) + 10 + 8 * vertex, y + (vertex < 2 ? 0u : 32u));
        }
        const u32 packet = mem_r32(state + 8), prior = mem_r32(table), tag = mem_r32(packet);
        mem_w32(packet, (tag & 0xFF000000u) | (prior & 0xFFFFFFu));
        mem_w32(table, (mem_r32(table) & 0xFF000000u) | (mem_r32(state + 8) & 0xFFFFFFu));
        mem_w32(state + 8, mem_r32(state + 8) + 40);
    }
    return 0;
}
