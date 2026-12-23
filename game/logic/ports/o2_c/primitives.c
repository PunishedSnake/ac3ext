/*
 * ports/o2_c/primitives.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/primitives.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_PACKET_ADDRESS (0x00FFFFFFu)

#define K_PACKET_LENGTH (0xFF000000u)

#define K_LINE_BYTES (16)

#define K_LINE_COLOUR (8)

#define K_LINE_BLEND (11)

/* 800F6DA4 */
u32 o2_line_flat(u32 line, u32 packet, u32 ot)
{
    shape_line(line, ot);
    return packet;
}

/* 800F6E68 */
u32 o2_line_double(u32 line, u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 32);
    packet = o2_line_flat(line, packet, ot);
    mem_w16(line + 2, mem_r16(line + 2) + 1);
    mem_w16(line + 6, mem_r16(line + 6) + 1);
    return o2_line_flat(line, packet, ot);
}

/* 800F6CBC */
u32 o2_draw_mode_packet(u32 mode, u32 packet, u32 ot)
{
    put_mode(ot, mem_r8(mode), mem_r8(mode + 1), dr_page(mem_r16(mode + 4), mem_r16(mode + 6), mem_r8(mode + 2), mem_r8(mode + 3)));
    return packet;
}

/* 800F7180 */
u32 o2_rectangle_flat(u32 rectangle, u32 packet, u32 ot)
{
    shape_box(rectangle, ot);
    return packet;
}

/* 800F73A4 */
u32 o2_triangle_gouraud(u32 triangle, u32 packet, u32 ot)
{
    shape_gradient(triangle, 3, ot);
    return packet;
}

/* 800F6774 */
u32 o2_menu_draw_area(u32 packet, u32 viewport)
{
    const u32 table = mem_r32(mem_r32(0x80112DC4u) + 8);
    if (viewport == 1) put_area(table, 20, 70, 128, 240);
    else put_area(table, 0, 0, 320, 480);
    return packet;
}
