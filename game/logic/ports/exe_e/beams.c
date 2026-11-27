/*
 * ports/exe_e/beams.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/beams.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BEAM_WORK (0x1F800000u)

#define K_BEAM_COLOUR (0x2E838383u)

u32 draw_beam_segments(u32 segments, u32 ot, u32 packet, s32 width_scale, s32 lifetime, u32 fade_shift, u32 uv0, u32 uv2, u32 uv3, u32 uv1, u32 divide_break0, u32 divide_break1)
{
    if (mem_r32s(segments + 12) < 0) return packet;
    gte_mtc2(6, K_BEAM_COLOUR);
    for (u32 i = 21; i <= 23; ++i) gte_ctc2(i, 0);
    const s32 h = mem_r16s(mem_r32(mem_r32(G_WORLD) + 40) + 36);
    const s32 width = h * width_scale, near_depth = h >> 2;
    s32 divide(s32 depth, u32 break_at) {
        if (depth) return width / depth;
        unported(break_at, "beam projection divides by zero (original BREAK)");
        return width < 0 ? 1 : -1;
    }
    for (u32 segment = segments; mem_r32s(segment + 12) >= 0; segment += 16) {
        const s32 age = mem_r32s(segment + 12);
        if (!age) continue;
        const s32 depth0 = mem_r16s(segment + 8), depth1 = mem_r16s(segment + 10);
        if (depth0 <= near_depth || depth1 <= near_depth) continue;
        gte_mtc2(8, age < lifetime ? ((u32)(lifetime - age)) << fade_shift : 0);
        const u32 point0 = mem_r32(segment), point1 = mem_r32(segment + 4);
        gte_op(0x780010);
        mem_w32(K_BEAM_WORK + 12, point0);
        const s32 size0 = AC3_MAX(1, divide(depth0, divide_break0));
        mem_w32(K_BEAM_WORK + 8, point1);
        const s32 size1 = AC3_MAX(1, divide(depth1, divide_break1));
        mem_w32(K_BEAM_WORK + 16, ((u32)(size1)));
        mem_w32(K_BEAM_WORK + 20, ((u32)(size0)));
        mem_w32(packet + 4, gte_mfc2(22));
        const s32 ax = mem_r16s(K_BEAM_WORK + 8), ay = mem_r16s(K_BEAM_WORK + 10);
        const s32 bx = mem_r16s(K_BEAM_WORK + 12), by = mem_r16s(K_BEAM_WORK + 14);
        if ((ax + size0 > 160 && bx + size1 > 160) ||
            (ax - size0 < -160 && bx - size1 < -160) ||
            (ay + size0 > 120 && by + size1 > 120) ||
            (ay - size0 < -120 && by - size1 < -120)) continue;
        const u32 bucket = ot + 4u * ((u32)((depth0 + depth1) >> 4));
        mem_w32(packet, mem_r32(bucket) | 0x09000000u);
        mem_w32(bucket, packet & 0xFFFFFFu);
        mem_w16(packet + 28, uv2);
        mem_w32(packet + 20, uv1);
        mem_w32(packet + 12, uv0);
        mem_w16(packet + 36, uv3);
        beam_quad_corners(packet, K_BEAM_WORK);
        packet += 40;
    }
    return packet;
}

/* 80090BF8 */
u32 draw_narrow_beams(u32 segments, u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 56);
    return draw_beam_segments(segments, ot, packet, 2, 28, 7, 0x449660B0u, 0x9FB0, 0x9FBF, 0x003860BFu, 0x80090CDCu, 0x80090D10u);
}

/* 80090ED0 */
u32 draw_medium_beams(u32 segments, u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 56);
    return draw_beam_segments(segments, ot, packet, 3, 28, 7, 0x44D660C0u, 0x9FC0, 0x9FCF, 0x003860CFu, 0x80090FBCu, 0x80090FF0u);
}

/* 80091370 */
u32 draw_broad_beams(u32 segments, u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 56);
    return draw_beam_segments(segments, ot, packet, 6, 14, 8, 0x455660D0u, 0x9FD0, 0x9FDF, 0x003860DFu, 0x80091460u, 0x80091494u);
}

/* 800911B0 */
u32 draw_beam_squares(u32 segments, u32 ot, u32 packet)
{
    
    if (mem_r32s(segments + 12) < 0) return packet;
    const s32 h = mem_r16s(mem_r32(mem_r32(G_WORLD) + 40) + 36);
    gte_mtc2(6, K_BEAM_COLOUR);
    for (u32 i = 21; i <= 23; ++i) gte_ctc2(i, 0);
    for (u32 segment = segments; mem_r32s(segment + 12) >= 0; segment += 16) {
        const s32 age = mem_r32s(segment + 12);
        if (!age) continue;
        const s32 depth = mem_r16s(segment + 10);
        const u32 point = mem_r32(segment + 4);
        const s32 x = ((s16)(point)), y = ((s32)(point)) >> 16;
        if (depth <= (h >> 1) || AC3_ABS(x) >= 171 || AC3_ABS(y) >= 131) continue;
        gte_mtc2(8, age < 28 ? ((u32)(28 - age)) << 7 : 0);
        const u32 bucket = ot + 4u * ((u32)(depth >> 3));
        mem_w32(packet, mem_r32(bucket) | 0x09000000u);
        mem_w32(bucket, packet & 0xFFFFFFu);
        gte_op(0x780010);
        s32 size;
        if (depth) size = 20 * h / depth;
        else {
            unported(0x800912B8u, "beam square divides by zero (original BREAK)");
            size = h < 0 ? 1 : -1;
        }
        size = AC3_MAX(2, size);
        const s32 left = x - (size >> 1), top = y - (size >> 1);
        mem_w16(packet + 32, ((u32)(left + size)));
        mem_w16(packet + 16, ((u32)(left + size)));
        mem_w16(packet + 34, ((u32)(top + size)));
        mem_w16(packet + 26, ((u32)(top + size)));
        mem_w16(packet + 28, 0x7FE0);
        mem_w16(packet + 24, ((u32)(left)));
        mem_w16(packet + 8, ((u32)(left)));
        mem_w16(packet + 18, ((u32)(top)));
        mem_w16(packet + 10, ((u32)(top)));
        mem_w32(packet + 12, 0x451660E0u);
        mem_w32(packet + 20, 0x003860FFu);
        mem_w16(packet + 36, 0x7FFF);
        mem_w32(packet + 4, gte_mfc2(22));
        packet += 40;
    }
    return packet;
}
