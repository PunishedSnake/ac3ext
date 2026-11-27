/*
 * ports/o2_b/save_spinner.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/save_spinner.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800E6DFC */
u32 o2_save_spinner(u32 x, u32 y, u32 ot, u32 angle, u32 packet)
{
    
    GUEST_FRAME(frame, 56);
    for (u32 layer = 0; layer < 2; ++layer) {
        const u32 quad = packet + 40 * layer;
        mem_w8(quad + 3, 9); mem_w8(quad + 7, 0x2C);
        mem_w16(quad + 22, 31); mem_w16(quad + 14, 0x298);
        for (u32 channel = 4; channel <= 6; ++channel) mem_w8(quad + channel, 128);
        const u32 u = layer ? 0u : 16u, width = layer ? 13u : 7u, v = layer ? 228u : 240u;
        mem_w8(quad + 13, v); mem_w8(quad + 21, v);
        mem_w8(quad + 12, u); mem_w8(quad + 20, u + width);
        mem_w8(quad + 28, u); mem_w8(quad + 29, 255);
        mem_w8(quad + 36, u + width); mem_w8(quad + 37, 255);
        const s32 rotation = ((s32)(layer ? 0u - angle : angle)), radius = layer ? 15 : 8;
        const s32 cosine = rcos(rotation), sine = rsin(rotation);
        const s32 cx = cosine * radius / 4096, sy = sine * radius / 4096;
        const s32 coordinates[4][2] = {
            {(-cx - sy) / 2, sy - cx}, {(cx - sy) / 2, -sy - cx},
            {(-cx + sy) / 2, sy + cx}, {(cx + sy) / 2, -sy + cx}
        };
        for (u32 vertex = 0; vertex < 4; ++vertex) {
            mem_w16(quad + 8 + 8 * vertex, x + ((u32)(coordinates[vertex][0])));
            mem_w16(quad + 10 + 8 * vertex, y + ((u32)(coordinates[vertex][1])));
        }
        mem_w32(quad, (mem_r32(quad) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
        mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (quad & 0xFFFFFFu));
    }
    return packet + 80;
}
