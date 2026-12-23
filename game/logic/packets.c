/*
 * packets.c - PS1 packets, as the menus' screens still write them, and their
 * links (libgpu's SetDrawArea, AddPrim and so on). A flight has none.
 */
#include "logic/port.h"
#include "ac3/gs_rec.h"

/* libgpu AddPrim, and the same for a chain the caller linked through its
 * packets' tags (first ... last): after the node, in the picture's draw list
 * when the node is in it (gpu/draw_list.c), else in guest RAM (last takes the
 * node's link, the node points at first). */
void ot_link_chain(u32 ot, u32 first, u32 last)
{
    if (display_link_chain(ot, first, last)) return;
    mem_w32(last, (mem_r32(last) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (first & 0x00FFFFFFu));
}
void ot_link(u32 ot, u32 p) { ot_link_chain(ot, p, p); }

void pkt(u32 p, u32 len, u32 code)
{
    mem_w8(p + 3, len);
    mem_w8(p + 7, code);
}

void pkt_rgb(u32 p, u32 r, u32 g, u32 b)
{
    mem_w8(p + 4, r);
    mem_w8(p + 5, g);
    mem_w8(p + 6, b);
}

u32 set_draw_area(u32 p, u32 rect)
{
    u32 word(u32 cmd, s32 x, s32 y) {
        x = x < 0 ? 0 : (x > 1023 ? 1023 : x);
        y = y < 0 ? 0 : (y > 511 ? 511 : y);
        return (cmd << 24) | ((((u32)(y)) & 0x3FFu) << 10) | (((u32)(x)) & 0x3FFu);
    }
    const s32 x = mem_r16s(rect), y = mem_r16s(rect + 2), w = mem_r16s(rect + 4), h = mem_r16s(rect + 6);
    mem_w32(p, (2u << 24) | (mem_r32(p) & 0x00FFFFFFu));
    mem_w32(p + 4, word(0xE3u, x, y));
    mem_w32(p + 8, word(0xE4u, x + w - 1, y + h - 1));
    return p;
}

u32 set_draw_tpage(u32 p, u32 dfe, u32 dtd, u32 tpage)
{
    mem_w32(p, (1u << 24) | (mem_r32(p) & 0x00FFFFFFu));
    mem_w32(p + 4, (0xE1u << 24) | (tpage & 0x9FFu) | ((dtd ? 1u : 0u) << 9) | ((dfe ? 1u : 0u) << 10));
    return p;
}

u32 set_draw_mode(u32 p, u32 dfe, u32 dtd, u32 tpage, u32 tw)
{
    mem_w32(p, (2u << 24) | (mem_r32(p) & 0x00FFFFFFu));
    mem_w32(p + 4, (0xE1u << 24) | (tpage & 0x9FFu) | ((dtd ? 1u : 0u) << 9) | ((dfe ? 1u : 0u) << 10));
    u32 w = 0;
    if (tw) {
        const u32 x = mem_r8(tw), y = mem_r8(tw + 2);
        const s32 tww = mem_r16s(tw + 4), twh = mem_r16s(tw + 6);
        w = (0xE2u << 24) | ((y >> 3) << 15) | ((x >> 3) << 10) | (((u32)(-twh << 2)) & 0x3E0u) |
            ((((u32)(-tww)) & 0xFFu) >> 3);
    }
    mem_w32(p + 8, w);
    return p;
}

u32 set_draw_load(u32 p, u32 rect)
{
    const s32 words = (((s32)(mem_r16s(rect + 4))) * mem_r16s(rect + 6) + 1) / 2;
    const u32 len = words < 13 ? ((u32)(words + 4)) : 0u;
    mem_w32(p, (len << 24) | (mem_r32(p) & 0x00FFFFFFu));
    mem_w32(p + 4, 0xA0000000u);
    mem_w32(p + 8, mem_r32(rect));
    mem_w32(p + 12, mem_r32(rect + 4));
    mem_w32(p + 4 * len, 0x01000000u);
    return p;
}

u32 cat_prim(u32 a, u32 b)
{
    mem_w32(a, (mem_r32(a) & 0xFF000000u) | (b & 0x00FFFFFFu));
    return a;
}

void sprt(u32 p, u32 x, u32 y, u32 u, u32 v, u32 w, u32 h, u32 clut)
{
    pkt(p, 4, 0x66);
    mem_w16(p + 8, x);
    mem_w16(p + 10, y);
    mem_w8(p + 12, u);
    mem_w8(p + 13, v);
    mem_w16(p + 14, clut);
    mem_w16(p + 16, w);
    mem_w16(p + 18, h);
}

void line_f2(u32 p, u32 x0, u32 y0, u32 x1, u32 y1)
{
    pkt(p, 3, 0x42);
    mem_w16(p + 8, x0);
    mem_w16(p + 10, y0);
    mem_w16(p + 12, x1);
    mem_w16(p + 14, y1);
}
