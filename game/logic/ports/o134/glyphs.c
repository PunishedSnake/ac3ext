/*
 * ports/o134/glyphs.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/glyphs.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PRIMS (0x800DDA58u)

#define K_PACKET (8)
#define K_PEN_X (32)
#define K_PEN_Y (34)
#define K_COLUMNS (44)
#define K_LINE_SCALE (46)

#define K_PAGE_X (48)
#define K_PAGE_Y (50)
#define K_WIDTH (56)
#define K_HEIGHT (57)
#define K_FIRST_GLYPH (58)

#define K_PROPORTIONAL (59)
#define K_WIDTHS (60)
#define K_FOLD_ENABLED (67)

#define K_FOLD_START (68)
#define K_FOLD_END (70)
#define K_FOLD_TIME (72)

static s32 psxDivide(s32 numerator, s32 denominator)
{
    if (!denominator) return numerator < 0 ? 1 : -1;
    if (numerator == INT32_MIN && denominator == -1) return numerator;
    return numerator / denominator;
}

/* 800D82A4 */
u32 o1_glyph(u32 character)
{
    u32 state(void) { return mem_r32(K_PRIMS); }
    u32 packet(void) { return mem_r32(state() + K_PACKET); }
    const u32 initial = state(), glyph = (character - mem_r8(initial + K_FIRST_GLYPH)) & 255u;
    const s32 columns = mem_r16s(initial + K_COLUMNS);
    const s32 row = psxDivide(((s32)(glyph)), columns);
    const s32 column = columns ? ((s32)(glyph)) % columns : ((s32)(glyph));
    if (!columns) unported(0x800D82CCu, "a break in glyph column division");
    const u32 u = ((u32)(column)) * mem_r8(initial + K_WIDTH)
                + 4 * ((u32)(mem_r16s(initial + K_PAGE_X) % 64));
    const u32 v = ((u32)(row)) * mem_r8(initial + K_HEIGHT)
                + ((u32)(mem_r16s(initial + K_PAGE_Y) % 256));
    mem_w8(packet() + 12, u); mem_w8(packet() + 13, v);
    mem_w8(packet() + 20, mem_r8(state() + K_WIDTH) + u - 1); mem_w8(packet() + 21, v);
    mem_w8(packet() + 28, u); mem_w8(packet() + 29, mem_r8(state() + K_HEIGHT) + v - 1);
    mem_w8(packet() + 36, mem_r8(state() + K_WIDTH) + u - 1);
    mem_w8(packet() + 37, mem_r8(state() + K_HEIGHT) + v - 1);
    const u32 blendPacket = packet();
    mem_w8(blendPacket + 7, mem_r8(state() + 64) ? mem_r8(blendPacket + 7) | 2u : mem_r8(blendPacket + 7) & 0xFDu);
    mem_w8(packet() + 4, mem_r8(state() + 12));
    mem_w8(packet() + 5, mem_r8(state() + 13));
    mem_w8(packet() + 6, mem_r8(state() + 14));
    const u32 current = state(), pageY = mem_r16(current + K_PAGE_Y), pageX = mem_r16(current + K_PAGE_X);
    const u32 page = ((mem_r8(current + 65) & 3u) << 5) | ((pageY & 256u) >> 4)
                   | ((pageX & 1023u) >> 6) | ((pageY & 512u) << 2);
    mem_w16(mem_r32(current + K_PACKET) + 22, page);
    mem_w16(mem_r32(current + K_PACKET) + 14, mem_r16(current + 42));
    bool folding = false;
    if (mem_r8(current + K_FOLD_ENABLED) == 1) {
        const s32 time = mem_r16s(current + K_FOLD_TIME);
        if (time < mem_r16s(current + K_FOLD_START)) return 0;
        folding = time < mem_r16s(current + K_FOLD_END);
    }
    u32 top(void) {
        if (!folding) return mem_r16(current + K_PEN_Y);
        const s32 height = ((s32)(mem_r8(current + K_HEIGHT))) * mem_r16s(current + K_LINE_SCALE);
        const s32 half = (height + ((s32)(((u32)(height)) >> 31))) >> 1;
        const s32 end = mem_r16s(current + K_FOLD_END), time = mem_r16s(current + K_FOLD_TIME);
        const s32 start = mem_r16s(current + K_FOLD_START);
        const s32 offset = psxDivide(half * (end - time), end - start);
        return mem_r16(current + K_PEN_Y) + ((u32)(offset));
    }
    u32 bottom(void) {
        if (!folding) return mem_r16(current + K_PEN_Y)
            + (mem_r8(current + K_HEIGHT) - 1u) * ((u32)(mem_r16s(current + K_LINE_SCALE)));
        const s32 offsetTop = ((s32)(top() - mem_r16(current + K_PEN_Y)));
        const s32 height = (((s32)(mem_r8(current + K_HEIGHT))) - 1) * mem_r16s(current + K_LINE_SCALE);
        const s32 time = mem_r16s(current + K_FOLD_TIME), start = mem_r16s(current + K_FOLD_START);
        const s32 end = mem_r16s(current + K_FOLD_END);
        const s32 offsetBottom = psxDivide(height * (time - start), end - start);
        return mem_r16(current + K_PEN_Y) + ((u32)(offsetTop)) + ((u32)(offsetBottom));
    }
    void position(u32 offset, bool right, bool lower) {
        const u32 x = mem_r16(current + K_PEN_X) + (right ? mem_r8(current + K_WIDTH) - 1u : 0u);
        mem_w16(mem_r32(current + K_PACKET) + offset, x);
        mem_w16(mem_r32(current + K_PACKET) + offset + 2, lower ? bottom() : top());
    }
    position(8, false, false); position(16, true, false);
    position(24, false, true); position(32, true, true);
    const u32 linkedState = state(), quad = mem_r32(linkedState + K_PACKET);
    ot_link(mem_r32(linkedState + 28), quad);
    const u32 width = mem_r8(linkedState + K_PROPORTIONAL)
        ? mem_r8(mem_r32(linkedState + K_WIDTHS) + glyph) : mem_r8(linkedState + K_WIDTH);
    mem_w16(linkedState + K_PEN_X, mem_r16(linkedState + K_PEN_X) + width);
    const u32 after = state(), next = mem_r32(after + K_PACKET) + 40;
    mem_w32(after + K_PACKET, next);
    return next;
}

