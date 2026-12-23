/*
 * ports/o2_a/metadata_quad.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/metadata_quad.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_MENU (0x80112DC4u)
#define K_DIALOG (0x80112DDCu)

#define K_TOP_LEFT (8)
#define K_TOP_RIGHT (16)
#define K_BOTTOM_LEFT (24)
#define K_BOTTOM_RIGHT (32)

#define K_RECT_WIDTH (4)
#define K_RECT_HEIGHT (6)

/* 800D1588 */
u32 o2_metadata_quad(u32 x, u32 y, u32 rectangle, u32 blend, u32 packet)
{
    const u32 u = (u32)((mem_r16s(rectangle) % 64) * 4), v = (u32)(mem_r16s(rectangle + 2) % 256);
    const u32 w = mem_r16(rectangle + K_RECT_WIDTH), h = mem_r16(rectangle + K_RECT_HEIGHT);
    const u32 run = gr_pos();
    GsPoly *q = dr_poly(0x2E808080u);
    dr_corners(q, x, y, x - 1 + w, y - 1 + h);
    dr_image(q, u, v, u + w - 1, v + h - 1, 0x55A, dr_page(mem_r16(rectangle), mem_r16(rectangle + 2), 0, blend));
    dr_put(mem_r32(mem_r32(K_MENU) + 8) + 4, run);
    return packet;
}

/* 800D47DC */
void o2_metadata_icon_pair(u32 inheritedOffset)
{
    
    GUEST_FRAME(frame, 48);
    const u32 dialog = mem_r32(K_DIALOG), preset = dialog + 136;
    const u32 choice = mem_r8(preset + 3);
    u32 offset = choice >= 1 && choice <= 5 ? inheritedOffset : 0;
    if (choice == 0 || choice == 6 || choice == 8) offset = mem_r8(dialog + 160);
    const u32 kIconRects = 0x8010A880u;
    const u32 current = mem_r32(K_DIALOG);
    const u32 blend = ((mem_r8(current + 30) & 31) == 4) ? 2 : 1;
    const u32 packet = mem_r32(current + 8);
    mem_w32(FRAME_AT(frame, 16), packet);
    const u32 next = o2_metadata_quad(40, 335, kIconRects + 8 * (mem_r8(preset + 3) + offset), blend, packet);
    mem_w32(mem_r32(K_DIALOG) + 8, next);
    mem_w32(FRAME_AT(frame, 16), next);
    const u32 last = o2_metadata_quad(122, 335, kIconRects + 8 * (mem_r8(preset + 3) + 1 - offset), blend, next);
    mem_w32(mem_r32(K_DIALOG) + 8, last);
}
