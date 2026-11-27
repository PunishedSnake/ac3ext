/*
 * ports/o2_c/sequence_trace.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/sequence_trace.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SEQUENCE (0x80112E04u)
#define K_SOURCE (0x80112E08u)
#define K_MENU (0x80112DC4u)

#define K_SECONDS (2)
#define K_POINTS (12)

static void link(u32 packet, u32 ot)
{
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0xFFFFFFu));
}

/* 800F4C04 */
u32 o2_sequence_map(u32 packet)
{
    
    GUEST_FRAME(frame, 8);
    const s32 sample = mem_r16s(mem_r32(K_SEQUENCE) + K_SECONDS) / 4;
    const u32 point = mem_r32(K_SOURCE) + 2 * ((u32)(sample)) + K_POINTS;
    const u32 left = 84u - mem_r8(point), top = 190u - 2 * (255u - mem_r8(point + 1));
    const u32 kQuadBytes = 40, kTexturePage = 31, kClut = 0x603C;
    for (u32 half = 0; half < 2; ++half) {
        const u32 quad = packet + kQuadBytes * half;
        mem_w8(quad + 3, 9); mem_w8(quad + 7, 0x2C);
        for (u32 channel = 0; channel < 3; ++channel) mem_w8(quad + 4 + channel, 128);
        for (u32 corner = 0; corner < 4; ++corner) {
            const u32 vertex = quad + 8 + 8 * corner;
            mem_w16(vertex, left + (corner & 1u) * 256);
            mem_w16(vertex + 2, top + 256 * (half + corner / 2));
            mem_w8(vertex + 4, (corner & 1u) * 128);
            mem_w8(vertex + 5, 64 * (half + corner / 2));
        }
        mem_w16(quad + 14, kClut); mem_w16(quad + 22, kTexturePage);
        link(quad, mem_r32(mem_r32(K_MENU) + 8));
    }
    return packet + 2 * kQuadBytes;
}

/* 800F4DF0 */
u32 o2_sequence_trace(u32 packet)
{
    
    GUEST_FRAME(frame, 48);
    const s32 sample = mem_r16s(mem_r32(K_SEQUENCE) + K_SECONDS) / 4;
    const u32 current = mem_r32(K_SOURCE) + 2 * ((u32)(sample)) + K_POINTS;
    const s32 scrollX = mem_r8(current), scrollY = mem_r8(current + 1);
    for (s32 age = 0; age < 40; ++age) {
        const s32 index = mem_r16s(mem_r32(K_SEQUENCE) + K_SECONDS) / 4 - age;
        if (index <= 0) continue;
        const u32 source = mem_r32(K_SOURCE);
        if (index >= mem_r16s(source + 8)) continue;
        const u32 point = source + 2 * ((u32)(index)) + K_POINTS;
        mem_w8(packet + 3, 4); mem_w8(packet + 7, 0x52);
        for (u32 channel = 0; channel < 3; ++channel) {
            mem_w8(packet + 4 + channel, 128 - 2 * age);
            mem_w8(packet + 12 + channel, 126 - 2 * age);
        }
        mem_w16(packet + 8, mem_r8(point) - scrollX + 83);
        mem_w16(packet + 10, 2 * (scrollY - mem_r8(point + 1)) + 192);
        mem_w16(packet + 16, mem_r8(point - 2) - scrollX + 83);
        mem_w16(packet + 18, 2 * (scrollY - mem_r8(point - 1)) + 192);
        link(packet, mem_r32(mem_r32(K_MENU) + 8));
        packet += 20;
    }
    mem_w32(FRAME_AT(frame, 16), 0);
    set_draw_mode(packet, 0, 0, 32, 0);
    link(packet, mem_r32(mem_r32(K_MENU) + 8));
    return packet + 12;
}
