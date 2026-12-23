/*
 * ports/o2_c/text_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/text_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_TEXT (0x80112E00u)

#define K_QUAD_CURSOR (0x5DC0)
#define K_COLOUR (0xA8CC)
#define K_LENGTH (0xA8D0)

#define K_ORDERING_TABLE (0xA8DC)
#define K_POSITION (0xA8E4)
#define K_PEN (0xA8E8)

#define K_PAGE (0xA8EC)
#define K_CLUT (0xA8EE)
#define K_COLUMNS (0xA8F0)
#define K_SCALE_Y (0xA8F2)

#define K_TEXTURE_U (0xA8F8)
#define K_TEXTURE_V (0xA8FA)

#define K_WIDTH (0xA900)
#define K_HEIGHT (0xA901)
#define K_FIRST_GLYPH (0xA902)

#define K_VARIABLE_WIDTH (0xA903)
#define K_WIDTHS (0xA904)
#define K_BLEND (0xA908)

#define K_SPACE (0xA90A)
#define K_FOLD (0xA90B)
#define K_FOLD_START (0xA90C)

#define K_FOLD_END (0xA90E)
#define K_FRAME (0xA910)

static u32 xy(s32 x, s32 y)
{ return (((u32)(x)) & 0xFFFFu) | (((u32)(y)) << 16); }

/* 800F4124 */
u32 o2_text_glyph(u32 character)
{
    const u32 text = mem_r32(K_TEXT);
    const u32 glyph = (character - mem_r8(text + K_FIRST_GLYPH)) & 255;
    const s32 columns = mem_r16s(text + K_COLUMNS);
    if (columns == 0) unported(0x800F4150u, "zero font columns");
    const __auto_type cell = wrap_div(((s32)(glyph)), columns);
    const u32 width = mem_r8(text + K_WIDTH), height = mem_r8(text + K_HEIGHT);
    const s32 u = ((s16)(mem_r16(text + K_TEXTURE_U) + wrap_mul(((s32)(cell.hi)), (s32)width)));
    const s32 v = ((s16)(mem_r16(text + K_TEXTURE_V) + wrap_mul(((s32)(cell.lo)), (s32)height)));
    const s32 scale = mem_r16s(text + K_SCALE_Y);
    s32 top = 0, bottom = wrap_mul((s32)height - 1, scale);
    if (mem_r8(text + K_FOLD) == 1) {            /* the line unfolds from its middle */
        const s32 time = mem_r16s(text + K_FRAME), start = mem_r16s(text + K_FOLD_START);
        if (time < start) return 0;
        const s32 end = mem_r16s(text + K_FOLD_END);
        if (time < end) {
            top = wrap_mul(wrap_mul((s32)height, scale) / 2, end - time) / (end - start);
            bottom = wrap_add(top, wrap_mul(bottom, time - start) / (end - start));
        }
    }
    const u32 x = mem_r16(text + K_POSITION), y = (u32)mem_r16s(text + K_POSITION + 2);
    const u32 run = gr_pos();
    GsPoly *q = dr_poly((mem_r8(text + K_BLEND) ? 0x2E000000u : 0x2C000000u) | dr_rgb_at(text + K_COLOUR));
    dr_corners(q, x, y + (u32)top, x - 1 + width, y + (u32)bottom);
    dr_tex(q, (u32)u | (u32)v << 8 | (u32)mem_r16s(text + K_CLUT) << 16, ((u32)u - 1 + width) | (u32)v << 8 | (u32)mem_r16s(text + K_PAGE) << 16,
           (u32)u | ((u32)v - 1 + height) << 8, ((u32)u - 1 + width) | ((u32)v - 1 + height) << 8);
    dr_put(mem_r32(text + K_ORDERING_TABLE), run);
    mem_w16(text + K_POSITION, x + (mem_r8(text + K_VARIABLE_WIDTH) ? mem_r8(mem_r32(text + K_WIDTHS) + glyph) : width + 1));
    return 0;
}

/* 800F4928 */
u32 o2_text_string(u32 x, u32 y, u32 string)
{
    
    GUEST_FRAME(frame, 40);
    (void)x; (void)y;
    if (mem_r32s(mem_r32(K_TEXT) + K_LENGTH) <= 0) return mem_r32(mem_r32(K_TEXT) + K_LENGTH);
    for (s32 index = 0; index < mem_r32s(mem_r32(K_TEXT) + K_LENGTH); ++index) {
        const u32 character = mem_r8(string + ((u32)(index)));
        const u32 text = mem_r32(K_TEXT);
        if (character == '\n') {
            const s32 step = wrap_mul(mem_r8(text + K_HEIGHT), mem_r16s(text + K_SCALE_Y));
            mem_w16(text + K_POSITION, mem_r16(text + K_PEN));
            mem_w16(text + K_POSITION + 2, mem_r16(text + K_POSITION + 2) + ((u32)(step)));
        } else if (character == '\t') {
            mem_w16(text + K_POSITION, mem_r16(text + K_PEN));
        } else if (character == ' ') {
            const u32 step = mem_r8(text + K_VARIABLE_WIDTH) ? mem_r8(text + K_SPACE) : mem_r8(text + K_WIDTH) + 1;
            mem_w16(text + K_POSITION, mem_r16(text + K_POSITION) + step);
        } else {
            o2_text_glyph(character);
        }
    }
    return 0;
}

u32 o2_text_format(u32 format, u32 first, u32 second, u32 third, bool zeroSpaces)
{
    mem_w32(g_ac3.sp, format);
    mem_w32(g_ac3.sp + 4, first);
    mem_w32(g_ac3.sp + 8, second);
    mem_w32(g_ac3.sp + 12, third);
    GUEST_FRAME(frame, 0x218);
    const u32 buffer = FRAME_AT(frame, 16);
    const u32 count = lib_vsprintf(buffer, format, FRAME_AT(frame, 0x21C));
    mem_w32(mem_r32(K_TEXT) + K_LENGTH, count);
    if (zeroSpaces)
        for (s32 i = 0; i < mem_r32s(mem_r32(K_TEXT) + K_LENGTH); ++i)
            if (mem_r8(buffer + ((u32)(i))) == ' ') mem_w8(buffer + ((u32)(i)), '0');
    const u32 text = mem_r32(K_TEXT);
    return o2_text_string(((u32)(mem_r16s(text + K_POSITION))), ((u32)(mem_r16s(text + K_POSITION + 2))), buffer);
}

/* 800F4AE0 */
u32 o2_text_printf(u32 format, u32 first, u32 second, u32 third)
{
    
    return o2_text_format(format, first, second, third, false);
}

/* 800F4B40 */
u32 o2_text_printf_zero(u32 format, u32 first, u32 second, u32 third)
{
    
    return o2_text_format(format, first, second, third, true);
}

/* 800F3F2C */
u32 o2_text_sprite_glyph(u32 character)
{
    const u32 text = mem_r32(K_TEXT), glyph = (character - mem_r8(text + K_FIRST_GLYPH)) & 255u;
    const s32 columns = mem_r16s(text + K_COLUMNS);
    if (!columns) unported(0x800F3F5Cu, "zero font columns");
    const __auto_type cell = wrap_div(((s32)(glyph)), columns);
    const u32 width = mem_r8(text + K_WIDTH), height = mem_r8(text + K_HEIGHT);
    put_sprite(mem_r32(text + K_ORDERING_TABLE), (mem_r8(text + K_BLEND) ? 0x66000000u : 0x64000000u) | dr_rgb_at(text + K_COLOUR),
               dr_pt_at(text + K_POSITION),
               dr_uv(mem_r16(text + K_TEXTURE_U) + ((u32)(wrap_mul(cell.hi, (s32)width))),
                     mem_r16(text + K_TEXTURE_V) + ((u32)(wrap_mul(cell.lo, (s32)height)))) | mem_r16(text + K_CLUT) << 16,
               dr_pt(width, height));
    mem_w16(text + K_POSITION, mem_r16(text + K_POSITION)
            + (mem_r8(text + K_VARIABLE_WIDTH) ? mem_r8(mem_r32(text + K_WIDTHS) + glyph) : width + 1u));
    return 0;
}

/* 800F46E4 */
u32 o2_text_sprite_string(u32 source)
{
    put_mode(mem_r32(mem_r32(K_TEXT) + K_ORDERING_TABLE), 0, 0, 0);
    for (s32 index = 0; index < mem_r32s(mem_r32(K_TEXT) + K_LENGTH); ++index) {
        const u32 character = mem_r8(source + ((u32)(index))), text = mem_r32(K_TEXT);
        if (character == '\n') {
            const s32 step = wrap_mul(mem_r8(text + K_HEIGHT), mem_r16s(text + K_SCALE_Y));
            mem_w16(text + K_POSITION, mem_r16(text + K_PEN));
            mem_w16(text + K_POSITION + 2, mem_r16(text + K_POSITION + 2) + ((u32)(step)));
        } else if (character == '\t') mem_w16(text + K_POSITION, mem_r16(text + K_PEN));
        else if (character == ' ') {
            const u32 step = mem_r8(text + K_VARIABLE_WIDTH) ? mem_r8(text + K_SPACE) : mem_r8(text + K_WIDTH) + 1u;
            mem_w16(text + K_POSITION, mem_r16(text + K_POSITION) + step);
        } else o2_text_sprite_glyph(character);
    }
    const u32 text = mem_r32(K_TEXT);
    put_mode(mem_r32(text + K_ORDERING_TABLE), 0, 0, mem_r16(text + K_PAGE));
    return 0;
}

/* 800F4A78 */
u32 o2_text_sprite_label(u32 source)
{
    
    GUEST_FRAME(frame, 40);
    const u32 text = mem_r32(K_TEXT);
    const u32 length = libc_strlen(source);
    mem_w32(text + K_LENGTH, length);
    return o2_text_sprite_string(source);
}
