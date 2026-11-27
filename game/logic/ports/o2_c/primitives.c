/*
 * ports/o2_c/primitives.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/primitives.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PACKET_ADDRESS (0x00FFFFFFu)

#define K_PACKET_LENGTH (0xFF000000u)

#define K_LINE_BYTES (16)

#define K_LINE_COLOUR (8)

#define K_LINE_BLEND (11)

/* 800F6DA4 */
u32 o2_line_flat(u32 line, u32 packet, u32 ot)
{
    
    mem_w8(packet + 3, 3);
    mem_w8(packet + 7, 0x40);
    mem_w8(packet + 7, mem_r8(line + K_LINE_BLEND) ? 0x42 : 0x40);
    for (u32 component = 0; component < 3; ++component)
        mem_w8(packet + 4 + component, mem_r8(line + K_LINE_COLOUR + component));
    for (u32 coordinate = 0; coordinate < 4; ++coordinate)
        mem_w16(packet + 8 + 2 * coordinate, mem_r16(line + 2 * coordinate));
    mem_w32(packet, (mem_r32(packet) & K_PACKET_LENGTH) | (mem_r32(ot) & K_PACKET_ADDRESS));
    mem_w32(ot, (mem_r32(ot) & K_PACKET_LENGTH) | (packet & K_PACKET_ADDRESS));
    return packet + K_LINE_BYTES;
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
    
    GUEST_FRAME(frame, 40);
    const u32 dither = mem_r8(mode), display = mem_r8(mode + 1);
    const u32 depth = mem_r8(mode + 2), blend = mem_r8(mode + 3);
    const u32 y = mem_r16(mode + 6), x = mem_r16(mode + 4);
    const u32 page = ((depth & 3) << 7) | ((blend & 3) << 5)
        | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
    mem_w32(FRAME_AT(frame, 16), 0);
    set_draw_mode(packet, dither, display, page, 0);
    mem_w32(packet, (mem_r32(packet) & K_PACKET_LENGTH) | (mem_r32(ot) & K_PACKET_ADDRESS));
    mem_w32(ot, (mem_r32(ot) & K_PACKET_LENGTH) | (packet & K_PACKET_ADDRESS));
    return packet + 12;
}

/* 800F7180 */
u32 o2_rectangle_flat(u32 rectangle, u32 packet, u32 ot)
{
    
    mem_w8(packet + 3, 3);
    mem_w8(packet + 7, 0x60);
    mem_w8(packet + 7, mem_r8(rectangle + K_LINE_BLEND) ? 0x62 : 0x60);
    for (u32 component = 0; component < 3; ++component)
        mem_w8(packet + 4 + component, mem_r8(rectangle + K_LINE_COLOUR + component));
    for (u32 coordinate = 0; coordinate < 4; ++coordinate)
        mem_w16(packet + 8 + 2 * coordinate, mem_r16(rectangle + 2 * coordinate));
    mem_w32(packet, (mem_r32(packet) & K_PACKET_LENGTH) | (mem_r32(ot) & K_PACKET_ADDRESS));
    mem_w32(ot, (mem_r32(ot) & K_PACKET_LENGTH) | (packet & K_PACKET_ADDRESS));
    return packet + 16;
}

/* 800F73A4 */
u32 o2_triangle_gouraud(u32 triangle, u32 packet, u32 ot)
{
    
    mem_w8(packet + 3, 6);
    mem_w8(packet + 7, 0x30);
    mem_w8(packet + 7, mem_r8(triangle + 19) ? 0x32 : 0x30);
    for (u32 vertex = 0; vertex < 3; ++vertex)
        for (u32 colour = 0; colour < 3; ++colour)
            mem_w8(packet + 4 + 8 * vertex + colour, mem_r8(triangle + 16 + 4 * vertex + colour));
    for (u32 vertex = 0; vertex < 3; ++vertex) {
        mem_w16(packet + 8 + 8 * vertex, mem_r16(triangle + 4 * vertex));
        mem_w16(packet + 10 + 8 * vertex, mem_r16(triangle + 2 + 4 * vertex));
    }
    mem_w32(packet, (mem_r32(packet) & K_PACKET_LENGTH) | (mem_r32(ot) & K_PACKET_ADDRESS));
    mem_w32(ot, (mem_r32(ot) & K_PACKET_LENGTH) | (packet & K_PACKET_ADDRESS));
    return packet + 28;
}

/* 800F6774 */
u32 o2_menu_draw_area(u32 packet, u32 viewport)
{
    
    GUEST_FRAME(frame, 40);
    const u32 rectangle = FRAME_AT(frame, 16);
    if (viewport == 0 || viewport == 1) {
        const bool preview = viewport == 1;
        mem_w16(rectangle, preview ? 20 : 0);
        mem_w16(rectangle + 2, preview ? 70 : 0);
        mem_w16(rectangle + 4, preview ? 128 : 320);
        mem_w16(rectangle + 6, preview ? 240 : 480);
    }
    set_draw_area(packet, rectangle);
    const u32 menu = mem_r32(0x80112DC4u);
    const u32 table = mem_r32(menu + 8);
    mem_w32(packet, (mem_r32(packet) & K_PACKET_LENGTH) | (mem_r32(table) & K_PACKET_ADDRESS));
    const u32 currentTable = mem_r32(menu + 8);
    mem_w32(currentTable, (mem_r32(currentTable) & K_PACKET_LENGTH) | (packet & K_PACKET_ADDRESS));
    return packet + 12;
}
