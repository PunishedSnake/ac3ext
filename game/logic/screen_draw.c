/*
 * screen_draw.c - the menus' screens: their commands and shapes as draw
 * records (screen_draw.h).
 */
#include "logic/screen_draw.h"

/* a colour of three bytes and a flag for half transparent */
static u32 tint(u32 at, u32 code) { return (mem_r8(at + 3) ? code | 2u : code) << 24 | dr_rgb_at(at); }

void screen_box(u32 entry, u32 a, u32 xy, u32 wh) { put_box(entry, tint(a + 8, 0x60u), xy, wh); }

void screen_sprite(u32 entry, u32 a, u32 xy)
{
    const u32 uv = ((u32)(mem_r16s(a + 0xC) % 64) << 2) | ((u32)(mem_r16s(a + 0xE) % 256) << 8);
    const u32 clut = ((u32)mem_r16s(a + 0xA) << 6) | (mem_r16(a + 8) >> 4 & 0x3Fu);
    put_sprite(entry, tint(a + 4, 0x64u), xy, uv | clut << 16,
               ((u32)mem_r16s(a + 0x10) << 2 & 0xFFFFu) | (u32)mem_r16s(a + 0x12) << 16);
}

void screen_blend(u32 entry, u32 a) { put_mode(entry, 0, 0, dr_page(mem_r16(a), mem_r16(a + 2), 0, mem_r8(a + 7))); }

void screen_line(u32 entry, u32 a, u32 from, u32 to)
{
    const u32 run = gr_pos();
    dr_line(tint(a + 8, 0x40u), from, 0, to);
    dr_put(entry, run);
}

void screen_image(u32 entry, u32 a, s32 k, const u32 xy[4])
{
    const bool semi = mem_r8(a + 7) != 0xFF;
    s32 u0 = (s16)(mem_r16s(a + 0xC) % 64) * k, v0 = mem_r16s(a + 0xE) % 256;
    if (mem_r16s(a + 0x14) < 0) u0 -= 1;
    if (mem_r16s(a + 0x16) < 0) v0 -= 1;
    /* drawn at its own size: the texel after the last, for the PS1's corner
     * rule; at the page's edge there is none */
    const s32 wide = mem_r16s(a + 0x10) * k;
    s32 w = mem_r16s(a + 0x14) == wide ? wide : wide - 1;
    s32 h = mem_r16(a + 0x12) - (mem_r16s(a + 0x16) == mem_r16s(a + 0x12) ? 0 : 1);
    if ((s16)u0 + (s16)w == 0x100) w -= 1;
    if ((s16)v0 + (s16)h == 0x100) h -= 1;
    const u32 left = (u32)(s32)(s16)u0, top = (u32)(s32)(s16)v0 << 8;
    const u32 right = left + (u32)(s32)(s16)w, bottom = (u32)((s16)v0 + (s16)h) << 8;
    const u32 run = gr_pos();
    GsPoly *q = dr_poly((semi ? 0x2E000000u : 0x2C000000u) | dr_rgb_at(a + 4));
    dr_xy4(q, xy[0], xy[1], xy[2], xy[3]);
    dr_tex(q, left | top | (((u32)mem_r16s(a + 0xA) << 6) | (mem_r16(a + 8) >> 4 & 0x3Fu)) << 16,
           right | top | dr_page(mem_r16(a + 0xC), mem_r16(a + 0xE), mem_r8(a + 0x1E), semi ? mem_r8(a + 7) : 0u) << 16,
           left | bottom, right | bottom);
    dr_put(entry, run);
}

void shape_box(u32 d, u32 entry) { put_box(entry, tint(d + 8, 0x60u), dr_pt_at(d), dr_pt_at(d + 4)); }

void shape_line(u32 d, u32 entry) { screen_line(entry, d, dr_pt_at(d), dr_pt_at(d + 4)); }

void shape_lines(u32 d, u32 corners, u32 entry)
{
    const u32 run = gr_pos();
    for (u32 i = 0; i + 1 < corners; ++i) dr_line(tint(d + 4 * corners, 0x40u), dr_pt_at(d + 4 * i), 0, dr_pt_at(d + 4 * i + 4));
    dr_put(entry, run);
}

void shape_gradient(u32 d, u32 corners, u32 entry)
{
    const u32 run = gr_pos();
    GsPoly *q = dr_poly((corners == 4 ? 0x38000000u : 0x30000000u) | (mem_r8(d + 0x13) ? 0x02000000u : 0u));
    for (u32 i = 0; i < corners; ++i) {
        q->rgb[i] = dr_rgb_at(d + 0x10 + 4 * i);
        q->xy[i] = dr_pt_at(d + 4 * i);
    }
    dr_put(entry, run);
}
