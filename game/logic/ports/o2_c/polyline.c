/*
 * ports/o2_c/polyline.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/polyline.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_ADDRESS_MASK (0xFFFFFFu)
#define K_LENGTH_MASK (0xFF000000u)

static u32 polyline(u32 points, u32 packet, u32 ot, u32 vertices)
{
    const u32 colour = 4 * vertices;
    mem_w8(packet + 3, vertices + 2);
    mem_w8(packet + 7, vertices == 3 ? 0x48 : 0x4C);
    mem_w32(packet + 8 + 4 * vertices, 0x55555555u);
    const u32 command = mem_r8(packet + 7);
    mem_w8(packet + 7, mem_r8(points + colour + 3) ? command | 2u : command & ~2u);
    const u32 tag = mem_r32(packet);
    for (u32 channel = 0; channel < 3; ++channel)
        mem_w8(packet + 4 + channel, mem_r8(points + colour + channel));
    for (u32 coordinate = 0; coordinate < 2 * vertices; ++coordinate)
        mem_w16(packet + 8 + 2 * coordinate, mem_r16(points + 2 * coordinate));
    mem_w32(packet, (tag & K_LENGTH_MASK) | (mem_r32(ot) & K_ADDRESS_MASK));
    mem_w32(ot, (mem_r32(ot) & K_LENGTH_MASK) | (packet & K_ADDRESS_MASK));
    return packet + 4 * (vertices + 3);
}

/* 800F6EC0 */
u32 o2_polyline3(u32 points, u32 packet, u32 ot)
{
    
    return polyline(points, packet, ot, 3);
}

/* 800F6FB0 */
u32 o2_polyline3_double(u32 points, u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 32);
    packet = o2_polyline3(points, packet, ot);
    for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 offset = ((const u32[]){2u, 10u, 6u})[_i1]; mem_w16(points + offset, mem_r16(points + offset) + 1u); }
    return o2_polyline3(points, packet, ot);
}

/* 800F7014 */
u32 o2_polyline4(u32 points, u32 packet, u32 ot)
{
    
    return polyline(points, packet, ot, 4);
}

/* 800F711C */
u32 o2_polyline4_double(u32 points, u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 32);
    packet = o2_polyline4(points, packet, ot);
    for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 offset = ((const u32[]){2u, 10u, 6u})[_i2]; mem_w16(points + offset, mem_r16(points + offset) + 1u); }
    return o2_polyline4(points, packet, ot);
}

/* 80101514 */
u32 o2_hangar_draw_mode(u32 blend, u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 40);
    mem_w32(FRAME_AT(frame, 16), 0);
    set_draw_mode(packet, 0, 0, (blend & 3u) << 5, 0);
    mem_w32(packet, (mem_r32(packet) & K_LENGTH_MASK) | (mem_r32(ot) & K_ADDRESS_MASK));
    mem_w32(ot, (mem_r32(ot) & K_LENGTH_MASK) | (packet & K_ADDRESS_MASK));
    return packet + 12;
}
