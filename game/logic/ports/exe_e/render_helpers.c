/*
 * ports/exe_e/render_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/render_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SKY_STATE (0x800BCF90u)

#define K_PACKET_CURSOR (4)
#define K_DEPTH_SHIFT (12)
#define K_PROJECTED_POINT (16)

#define K_HORIZON_SEGMENTS (44)
#define K_CLIP_CODES (124)
#define K_CLIP_AREAS (152)

#define K_SCREEN_CORNERS (232)

/* 80095018 */
u32 packet_fade(u32 at, u32 colour, s32 level)
{
    
    if (level <= 0) return 1;
    if (level >= 4096) {
        mem_w32(at, colour);
        return colour & 255u;
    }
    gte_ctc2(21, (colour & 255u) << 4);
    gte_ctc2(22, ((colour >> 8) & 255u) << 4);
    const u32 blue = (colour >> 12) & 0xFF0u;
    gte_ctc2(23, blue);
    gte_mtc2(6, mem_r32(at));
    gte_mtc2(8, ((u32)(level)));
    gte_op(0x780010);
    mem_w32(at, gte_mfc2(22));
    return blue;
}

/* 8008D4E8 */
u32 projected_glow(u32 context)
{
    
    gte_mtc2(0, 0);
    gte_mtc2(1, ((u32)(-30)));
    const u32 packet = mem_r32(context + K_PACKET_CURSOR);
    gte_op(0x180001);
    mem_w32(packet + 20, 0x0037203Fu);
    mem_w16(packet + 28, 0x3F20);
    mem_w32(packet + 12, 0x46562020u);
    mem_w16(packet + 36, 0x3F3F);
    mem_w32(packet + 4, 0x2E838383u);
    mem_w32(context + K_PROJECTED_POINT, gte_mfc2(14));
    const s32 depth = wrap_sar(((s32)(gte_mfc2(19))), mem_r32(context + K_DEPTH_SHIFT));
    const u32 scale = gte_cfc2(26) << 3;
    if (((u32)(depth)) - 31u >= 0x77D9u) return scale;
    const s32 size = AC3_MAX(3, ((s32)(scale)) / depth);
    const Gte::Exact centre = g_gte_exact_fifo[2];
    const u32 word = gte_mfc2(14);
    const u32 bucket = mem_r32(context) + 4u * ((u32)(depth >> 3));
    mem_w32(packet, mem_r32(bucket) | 0x09000000u);
    mem_w32(mem_r32(context) + 4u * ((u32)(depth >> 3)), packet & 0xFFFFFFu);
    mem_w32(context + K_PACKET_CURSOR, packet + 40);
    mem_w16(context + K_PROJECTED_POINT, mem_r16(context + K_PROJECTED_POINT) - ((u32)(size >> 1)));
    mem_w16(context + K_PROJECTED_POINT + 2, mem_r16(context + K_PROJECTED_POINT + 2) - ((u32)(size >> 1)));
    for (u32 corner = 0; corner < 4; ++corner) {
        mem_w16(packet + 8 + 8 * corner, mem_r16(context + K_PROJECTED_POINT) + ((corner & 1u) ? size : 0));
        mem_w16(packet + 10 + 8 * corner, mem_r16(context + K_PROJECTED_POINT + 2) + ((corner & 2u) ? size : 0));
    }
    if (centre.ok && centre.vz > 0) {
        const double exact = AC3_MAX(3.0, ((double)(scale)) /
                                               (((double)(centre.vz)) / ((double)(1u << (mem_r32(context + K_DEPTH_SHIFT) & 31u)))));
        fx_begin(word, &(centre), exact / size);
        fx_record(packet, packet + 40);
        fx_end();
    }
    return mem_r16(context + K_PROJECTED_POINT + 2) + ((u32)(size));
}

/* 8008DE18 */
u32 beam_quad_corners(u32 packet, u32 work)
{
    
    GUEST_FRAME(frame, 32);
    mem_w16(work, mem_r16(work + 12) - mem_r16(work + 8));
    mem_w16(work + 2, mem_r16(work + 14) - mem_r16(work + 10));
    const bool coincident = mem_r32(work) == 0;
    mem_w16(work + 4, 0);
    if (coincident) mem_w16(work, 4096);
    else vector_normal_ss(work, work);
    u32 result = 0;
    for (u32 end = 0; end < 2; ++end) {
        const u32 point = work + 8 + 4 * end;
        const u32 width = mem_r32(work + 16 + 4 * end);
        const u32 first = packet + 8 + 16 * end;
        if (!width) {
            result = mem_r32(point);
            mem_w32(first + 8, result);
            mem_w32(first, result);
            continue;
        }
        gte_mtc2(8, width);
        for (u32 side = 0; side < 2; ++side) {
            gte_mtc2(25, mem_r16(point));
            gte_mtc2(26, mem_r16(point + 2));
            const s32 dx = mem_r16s(work), dy = mem_r16s(work + 2);
            const s32 x = end ? (side ? dx + dy : dx - dy) : (side ? dy - dx : -dx - dy);
            const s32 y = end ? (side ? dy - dx : dx + dy) : (side ? -dx - dy : dx - dy);
            gte_mtc2(9, ((u32)(x)));
            gte_mtc2(10, ((u32)(y)));
            gte_op(0x1A8003E);
            mem_w16(first + 8 * side, gte_mfc2(25));
            result = gte_mfc2(26);
            mem_w16(first + 8 * side + 2, result);
        }
    }
    return result;
}

/* 80090A74 */
u32 draw_fading_lines(u32 segments, u32 ot, u32 packet)
{
    
    if (mem_r32s(segments + 12) < 0) return packet;
    for (u32 i = 21; i <= 23; ++i) gte_ctc2(i, 0);
    gte_mtc2(6, 0x52000000u);
    const s32 near_depth = mem_r16s(mem_r32(mem_r32(G_WORLD) + 40) + 36) >> 2;
    for (u32 segment = segments; mem_r32s(segment + 12) >= 0; segment += 16) {
        const s32 age = mem_r32s(segment + 12), depth = mem_r16s(segment + 8);
        if (!age || depth <= near_depth) continue;
        gte_mtc2(8, age < 28 ? ((u32)(28 - age)) << 7 : 0);
        gte_mtc2(20, 0x0006433Du);
        gte_mtc2(21, 0x0014CFBFu);
        const u32 a = mem_r32(segment), b = mem_r32(segment + 4);
        gte_op(0xF8002A);
        const s32 ax = ((s16)(a)), bx = ((s16)(b));
        const s32 ay = ((s32)(a)) >> 16, by = ((s32)(b)) >> 16;
        if ((ay > 120 && by > 120) || (ay < -120 && by < -120) ||
            (ax > 160 && bx > 160) || (ax < -160 && bx < -160)) continue;
        mem_w32(packet + 8, a);
        mem_w32(packet + 16, b);
        const u32 bucket = ot + 4u * ((u32)((depth + mem_r16s(segment + 10)) >> 4));
        mem_w32(packet, mem_r32(bucket) | 0x04000000u);
        mem_w32(bucket, packet & 0xFFFFFFu);
        mem_w32(packet + 4, gte_mfc2(20));
        mem_w32(packet + 12, gte_mfc2(21));
        packet += 20;
    }
    return packet;
}

/* 80094718 */
u32 horizon_view_setup(u32 context, u32 work)
{
    
    GUEST_FRAME(frame, 32);
    const u32 world = mem_r32(G_WORLD);
    for (u32 i = 0; i < 3; ++i)
        mem_w32(context + 8 + 4 * i, ((u32)(mem_r32s(mem_r32(world + 40) + 4 + 4 * i) >> 12)));
    for (u32 i = 0; i < 3; ++i)
        mem_w16(context + 20 + 2 * i, mem_r16(mem_r32(world + 40) + 20 + 2 * i));
    const u32 pitch = mem_r16(context + 20);
    mem_w16(context + 26, mem_r16(mem_r32(world + 40) + 36));
    mem_w32(work, pitch);
    mem_w16(work + 4, mem_r16(context + 24));
    rot_matrix_yxz_t(work, work + 8);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(work + 8 + 4 * i));
    for (u32 i = 5; i < 8; ++i) gte_ctc2(i, 0);
    mem_w32(work + 40, 0);
    for (size_t _i1 = 0; _i1 < 2; ++_i1) { const u32 off = ((const u32[]){244u, 232u})[_i1]; mem_w16(work + off, ((u32)(-160))); }
    for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 off = ((const u32[]){240u, 236u})[_i2]; mem_w16(work + off, 160); }
    for (size_t _i3 = 0; _i3 < 2; ++_i3) { const u32 off = ((const u32[]){238u, 234u})[_i3]; mem_w16(work + off, ((u32)(-120))); }
    for (size_t _i4 = 0; _i4 < 2; ++_i4) { const u32 off = ((const u32[]){246u, 242u})[_i4]; mem_w16(work + off, 120); }
    const u32 flags = mem_r32(mem_r32(K_SKY_STATE) + 1480);
    mem_w32(work + 360, flags);
    mem_w32(work + 364, (flags & 1u) || (mem_r16(mem_r32(mem_r32(G_WORLD) + 580) + 2) & 0x400u) ? 1 : 0);
    return 1;
}

/* 800949AC */
u32 horizon_clip_codes(u32 work)
{
    
    s32 mask = mem_r16s(work + 40);
    mem_w32(work + K_CLIP_CODES, 0xAAA);
    u32 count = 0;
    for (; mask && count < 5; ++count, mask >>= 1) {
        const u32 code = work + K_CLIP_CODES + 4 + 4 * count;
        mem_w32(code, 0);
        if (!(mask & 1)) continue;
        gte_mtc2(12, mem_r32(work + K_HORIZON_SEGMENTS + 8 * count));
        gte_mtc2(13, mem_r32(work + K_HORIZON_SEGMENTS + 8 * count + 4));
        for (u32 corner = 0; corner < 4; ++corner) {
            gte_mtc2(14, mem_r32(work + K_SCREEN_CORNERS + 4 * corner));
            gte_op(0x1400006);
            const u32 area = work + K_CLIP_AREAS + 16 * count + 4 * corner;
            mem_w32(area, gte_mfc2(24));
            const s32 sign = mem_r32s(area);
            const u32 bits = sign == 0 ? 3u : sign > 0 ? 2u : 1u;
            mem_w32(code, mem_r32(code) | (bits << (2 * corner)));
        }
        mem_w32(code, mem_r32(code) | (mem_r32(code) << 8));
    }
    for (u32 i = count + 1; i < 7; ++i) mem_w32(work + K_CLIP_CODES + 4 * i, 0x555);
    return 0;
}
