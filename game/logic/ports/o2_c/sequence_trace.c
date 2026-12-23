/*
 * ports/o2_c/sequence_trace.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/sequence_trace.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_SEQUENCE (0x80112E04u)
#define K_SOURCE (0x80112E08u)
#define K_MENU (0x80112DC4u)

#define K_SECONDS (2)
#define K_POINTS (12)

/* 800F4C04 */
u32 o2_sequence_map(u32 packet)
{
    const s32 sample = mem_r16s(mem_r32(K_SEQUENCE) + K_SECONDS) / 4;
    const u32 point = mem_r32(K_SOURCE) + 2 * ((u32)(sample)) + K_POINTS;
    const u32 left = 84u - mem_r8(point), top = 190u - 2 * (255u - mem_r8(point + 1));
    for (u32 half = 0; half < 2; ++half) {
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(0x2C808080u);
        dr_corners(q, left, top + 256 * half, left + 256, top + 256 * (half + 1));
        dr_image(q, 0, 64 * half, 128, 64 * (half + 1), 0x603C, 31);
        dr_put(mem_r32(mem_r32(K_MENU) + 8), run);
    }
    return packet;
}

/* 800F4DF0 */
u32 o2_sequence_trace(u32 packet)
{
    const u32 ot = mem_r32(mem_r32(K_MENU) + 8), source = mem_r32(K_SOURCE);
    const s32 sample = mem_r16s(mem_r32(K_SEQUENCE) + K_SECONDS) / 4;
    const u32 current = source + 2 * ((u32)(sample)) + K_POINTS;
    const s32 scrollX = mem_r8(current), scrollY = mem_r8(current + 1);
    for (s32 age = 0; age < 40; ++age) {
        const s32 index = sample - age;
        if (index <= 0 || index >= mem_r16s(source + 8)) continue;
        const u32 point = source + 2 * ((u32)(index)) + K_POINTS;
        const u32 run = gr_pos();
        dr_line(0x52000000u | dr_grey((u32)(128 - 2 * age)),
                dr_pt((u32)(mem_r8(point) - scrollX + 83), (u32)(2 * (scrollY - mem_r8(point + 1)) + 192)), dr_grey((u32)(126 - 2 * age)),
                dr_pt((u32)(mem_r8(point - 2) - scrollX + 83), (u32)(2 * (scrollY - mem_r8(point - 1)) + 192)));
        dr_put(ot, run);
    }
    put_mode(ot, 0, 0, 32);
    return packet;
}
