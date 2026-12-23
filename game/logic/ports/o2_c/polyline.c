/*
 * ports/o2_c/polyline.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/polyline.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_ADDRESS_MASK (0xFFFFFFu)
#define K_LENGTH_MASK (0xFF000000u)

/* 800F6EC0 */
u32 o2_polyline3(u32 points, u32 packet, u32 ot)
{
    shape_lines(points, 3, ot);
    return packet;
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
    shape_lines(points, 4, ot);
    return packet;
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
    put_mode(ot, 0, 0, (blend & 3u) << 5);
    return packet;
}
