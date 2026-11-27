/* ports/exe_b/hud_packets.h - translated from upstream sim/game/ports/exe_b/hud_packets.hpp (tools/port/cxx2c.py) */
#ifndef AC3_LOGIC_PORTS_EXE_B_HUD_PACKETS_H
#define AC3_LOGIC_PORTS_EXE_B_HUD_PACKETS_H

#include "logic/port.h"

#define K_LOCK_BLOCKS (0x800BCFB8u)

#define K_LOCK_PRIMS (0x800BCFBCu)

#define K_BLIPS (0x800C67A0u)

#define K_RELATIONS (0x800C6ED0u)

#define K_LANDING_BLOCKS (0x800BCFE0u)

#define K_LANDING_PRIMS (0x800BCFE4u)

typedef struct Point {
    s32 x, y;
} Point;

static inline void point(u32 packet, u32 offset, Point p)
{
    mem_w16(packet + offset, ((u32)(p.x)));
    mem_w16(packet + offset + 2, ((u32)(p.y)));
}

static inline void color(u32 packet, u32 rgb)
{
    mem_w8(packet + 4, rgb); mem_w8(packet + 5, rgb >> 8); mem_w8(packet + 6, rgb >> 16);
}

static inline u32 line(u32 blocks, u32 prims, u32 countOffset, u32 start, Point a, Point b, u32 rgb)
{
    const u32 state = mem_r32(blocks);
    const u32 packet = mem_r32(prims) + start + 16 * mem_r32(state + countOffset);
    color(packet, rgb); point(packet, 8, a); point(packet, 12, b);
    const u32 count = mem_r32(state + countOffset) + 1;
    mem_w32(state + countOffset, count);
    return count;
}

static inline u32 polyline(u32 rgb, Point a, Point b, Point c)
{
    const u32 state = mem_r32(K_LOCK_BLOCKS);
    const u32 packet = mem_r32(K_LOCK_PRIMS) + 0x408 + 24 * mem_r32(state + 12);
    mem_w32(packet + 4, rgb | 0x4A000000u);
    point(packet, 8, a); point(packet, 12, b); point(packet, 16, c);
    const u32 count = mem_r32(state + 12) + 1;
    mem_w32(state + 12, count);
    return count;
}

static inline u32 sprite(u32 entry, s32 x, s32 y, u32 rgb)
{
    const u32 state = mem_r32(K_LOCK_BLOCKS);
    const u32 packet = mem_r32(K_LOCK_PRIMS) + 0x1008 + 20 * mem_r32(state + 16);
    if (rgb != 0xFFFFFFFFu) color(packet, rgb);
    point(packet, 8, (Point){x, y});
    mem_w8(packet + 12, mem_r8(entry)); mem_w8(packet + 13, mem_r8(entry + 1));
    mem_w16(packet + 16, mem_r8(entry + 2)); mem_w16(packet + 18, mem_r8(entry + 3));
    const u32 count = mem_r32(state + 16) + 1;
    mem_w32(state + 16, count);
    return count;
}

#endif
