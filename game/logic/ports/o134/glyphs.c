/*
 * ports/o134/glyphs.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/glyphs.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_PRIMS (0x800DDA58u)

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
    const u32 d = mem_r32(K_PRIMS), glyph = (character - mem_r8(d + K_FIRST_GLYPH)) & 255u;
    const s32 columns = mem_r16s(d + K_COLUMNS);
    if (!columns) unported(0x800D82CCu, "a break in glyph column division");
    const s32 row = psxDivide((s32)glyph, columns), column = columns ? (s32)glyph % columns : (s32)glyph;
    const u32 w = mem_r8(d + K_WIDTH), h = mem_r8(d + K_HEIGHT), page_x = mem_r16(d + K_PAGE_X), page_y = mem_r16(d + K_PAGE_Y);
    const u32 u = (u32)column * w + 4 * (u32)(mem_r16s(d + K_PAGE_X) % 64);
    const u32 v = (u32)row * h + (u32)(mem_r16s(d + K_PAGE_Y) % 256);
    const u32 x = mem_r16(d + K_PEN_X), y = mem_r16(d + K_PEN_Y);
    const s32 scale = mem_r16s(d + K_LINE_SCALE), below = ((s32)h - 1) * scale;
    u32 top = y, bottom = y + (u32)below;
    if (mem_r8(d + K_FOLD_ENABLED) == 1) {       /* the line unfolds from its middle */
        const s32 time = mem_r16s(d + K_FOLD_TIME), start = mem_r16s(d + K_FOLD_START), end = mem_r16s(d + K_FOLD_END);
        if (time < start) return 0;
        if (time < end) {
            const s32 height = (s32)h * scale, half = (height + (s32)((u32)height >> 31)) >> 1;
            top = y + (u32)psxDivide(half * (end - time), end - start);
            bottom = top + (u32)psxDivide(below * (time - start), end - start);
        }
    }
    const u32 run = gr_pos();
    GsPoly *q = dr_poly((mem_r8(d + 64) ? 0x2E000000u : 0x2C000000u) | dr_rgb_at(d + 12));
    dr_corners(q, x, top, x + w - 1u, bottom);
    dr_image(q, u, v, u + w - 1, v + h - 1, mem_r16(d + 42), dr_page(page_x, page_y, 0, mem_r8(d + 65)));
    dr_put(mem_r32(d + 28), run);
    mem_w16(d + K_PEN_X, x + (mem_r8(d + K_PROPORTIONAL) ? mem_r8(mem_r32(d + K_WIDTHS) + glyph) : w));
    return 0;
}

