/*
 * logic/hud_draw.h - what the parts of the HUD draw with (logic/draw.h).
 *
 * The HUD is the first entry of the picture's table: what is put there last
 * is drawn first. A part writes its primitives in the order they are drawn
 * and puts them there in one go:
 *
 *     const u32 run = gr_pos();
 *     hud_page(0x36);
 *     hud_sprite(rgb, x, y, u, v, w, h, HUD_CLUT);
 *     hud_put(run);
 *
 * Everything is half transparent, as all of the game's HUD. (The PS1 game
 * kept two sets of packet templates in RAM, patched them where something had
 * moved and linked them one by one; the values in the calls are theirs.)
 */
#ifndef AC3_LOGIC_HUD_DRAW_H
#define AC3_LOGIC_HUD_DRAW_H

#include "logic/draw.h"
#include "logic/split.h"

#define HUD_CLUT 0x7F98u        /* the palette of most of it */
#define HUD_COLOR 0x800C6D68u   /* the lines' colour (3 bytes), the signs' (3), ... */

AC3_INLINE u32 hud_rgb(u32 r, u32 g, u32 b) { return (r & 255u) | (g & 255u) << 8 | (b & 255u) << 16; }
AC3_INLINE u32 hud_rgb_at(u32 at) { return hud_rgb(mem_r8(at), mem_r8(at + 1), mem_r8(at + 2)); }
AC3_INLINE u32 hud_dim(u32 rgb, u32 shift) { return hud_rgb((rgb & 255u) >> shift, (rgb >> 8 & 255u) >> shift, (rgb >> 16 & 255u) >> shift); }
AC3_INLINE u32 hud_uv(u32 u, u32 v) { return (u & 255u) | (v & 255u) << 8; }

AC3_INLINE void hud_sprite(u32 rgb, u32 x, u32 y, u32 u, u32 v, u32 w, u32 h, u32 clut)
{
    GsRect *t = dr_rect(0x66000000u | rgb, dr_pt(x, y), (w & 0xFFFFu) | h << 16);
    t->uv = (u16)hud_uv(u, v);
    t->clut = (u16)clut;
}
AC3_INLINE void hud_box(u32 rgb, u32 x, u32 y, u32 w, u32 h) { dr_rect(0x62000000u | rgb, dr_pt(x, y), (w & 0xFFFFu) | h << 16); }
AC3_INLINE void hud_line(u32 rgb, u32 a, u32 b) { dr_line(0x42000000u | rgb, a, 0, b); }
AC3_INLINE void hud_line2(u32 rgb, u32 a, u32 b, u32 c) { hud_line(rgb, a, b); hud_line(rgb, b, c); }
AC3_INLINE void hud_quad(u32 rgb, u32 a, u32 b, u32 c, u32 d) { dr_xy4(dr_poly(0x2A000000u | rgb), a, b, c, d); }
/* textured, uv of a corner as hud_uv */
AC3_INLINE GsPoly *hud_image(u32 rgb, u32 clut, u32 page, u32 uv0, u32 uv1, u32 uv2, u32 uv3)
{
    GsPoly *q = dr_poly(0x2E000000u | rgb);
    dr_tex(q, uv0 | clut << 16, uv1 | page << 16, uv2, uv3);
    return q;
}
AC3_INLINE void hud_at(GsPoly *q, u32 x0, u32 y0, u32 x1, u32 y1) { dr_xy4(q, dr_pt(x0, y0), dr_pt(x1, y0), dr_pt(x0, y1), dr_pt(x1, y1)); }

AC3_INLINE void hud_page(u32 page) { dr_state(0xE1000000u | page); }
AC3_INLINE void hud_mask(u32 bits) { dr_state(0xE6000000u | bits); }   /* 2: only where the mask bit is not set */
/* the drawing area: a part of the picture (which of the two in video memory: split.h) */
AC3_INLINE void hud_area(s32 x, s32 y, s32 w, s32 h)
{
    y += 256 * (s32)picture_buffer();
    dr_state(0xE3000000u | (u32)y << 10 | (u32)x);
    dr_state(0xE4000000u | (u32)(y + h - 1) << 10 | (u32)(x + w - 1));
}

extern bool g_hud_hidden;       /* (hud.c) worked out, not shown */
AC3_INLINE void hud_put(u32 run)
{
    if (g_hud_hidden) gr_drop(run);
    else display_link_records(mem_r32(mem_r32(G_WORLD) + 16), run);
}

/* gauges.c: a digit at (x, y); kind: which of the three alphabets; mode 0
 * green, 1 red, 2 yellow, 3 white. n 10: a colon, 11 and -1 a minus */
void hud_digit(s32 n, u32 x, u32 y, u32 kind, u32 mode);

#endif
