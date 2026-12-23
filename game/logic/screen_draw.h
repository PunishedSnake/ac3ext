/*
 * logic/screen_draw.h - the menus' screens: what their lists of commands and
 * shapes draw. Overlays 1 (accounts) and 2 (the rest) had each its own copy
 * of this code, over the same data.
 */
#ifndef AC3_LOGIC_SCREEN_DRAW_H
#define AC3_LOGIC_SCREEN_DRAW_H

#include "logic/draw.h"

/* the commands' own drawing (screen_draw.c), at an entry of the picture's
 * table; a: the command's data, xy its place on the screen */
void screen_box(u32 entry, u32 a, u32 xy, u32 wh);
void screen_sprite(u32 entry, u32 a, u32 xy);
void screen_blend(u32 entry, u32 a);
void screen_line(u32 entry, u32 a, u32 from, u32 to);
/* an image stretched over a rectangle: k texels to a halfword of VRAM */
void screen_image(u32 entry, u32 a, s32 k, const u32 xy[4]);

/* shapes the game keeps as corners (halfword pairs), then a colour a corner
 * (or one), whose fourth byte says half transparent */
void shape_box(u32 d, u32 entry);
void shape_line(u32 d, u32 entry);
void shape_lines(u32 d, u32 corners, u32 entry);     /* joined */
void shape_gradient(u32 d, u32 corners, u32 entry);  /* 3 or 4 of them */

/* one record at an entry */
AC3_INLINE void put_mode(u32 entry, u32 dither, u32 display, u32 page)
{
    const u32 run = gr_pos();
    dr_mode(dither, display, page);
    dr_put(entry, run);
}
AC3_INLINE void put_area(u32 entry, s32 x, s32 y, s32 w, s32 h)
{
    const u32 run = gr_pos();
    dr_area(x, y, w, h);
    dr_put(entry, run);
}
AC3_INLINE void put_area_at(u32 entry, u32 rect) { put_area(entry, mem_r16s(rect), mem_r16s(rect + 2), mem_r16s(rect + 4), mem_r16s(rect + 6)); }
AC3_INLINE void put_box(u32 entry, u32 word, u32 xy, u32 wh)
{
    const u32 run = gr_pos();
    dr_rect(word, xy, wh);
    dr_put(entry, run);
}
AC3_INLINE void put_sprite(u32 entry, u32 word, u32 xy, u32 uv_clut, u32 wh)
{
    const u32 run = gr_pos();
    dr_sprite(word, xy, uv_clut, wh);
    dr_put(entry, run);
}
/* a record a screen keeps (its place or colour changes, not the rest) */
AC3_INLINE void put_kept(u32 entry, const GsRec *r)
{
    const u32 run = gr_pos();
    *gr_add() = *r;
    dr_put(entry, run);
}

#endif
