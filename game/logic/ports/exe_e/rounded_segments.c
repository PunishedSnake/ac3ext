/*
 * ports/exe_e/rounded_segments.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/rounded_segments.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80091CE8 */
u32 effect_rounded_segment(u32 ot, u32 a, u32 b, u32 work)
{
    
    GUEST_FRAME(frame, 56);
    const s32 dx = mem_r16s(a + 12) - mem_r16s(b + 12);
    const s32 dy = mem_r16s(a + 14) - mem_r16s(b + 14);
    mem_w32(work + 32, ((u32)(ratan2_lib(-dx, dy))));
    const s32 length = length3(dx, dy, 0);
    for (u32 i = 0; i < 8; ++i) mem_w32(work + 4 * i, gte_cfc2(i));
    const u32 h = mem_r16(G_SCRATCH + 26);
    gte_mtc2(1, h);
    gte_mtc2(3, h);
    gte_mtc2(5, h);
    gte_ctc2(7, 0);
    const u32 start = mem_r32(G_SCRATCH + 4);
    u32 packet = start;
    const s32 width_difference = wrap_sub(mem_r32s(a), mem_r32s(b));
    const s32 magnitude = width_difference < 0 ? wrap_neg(width_difference) : width_difference;
    if (magnitude >= length) {
        packet = effect_round_disc(packet, work, width_difference < 0 ? b : a);
    } else {
        const s32 numerator = ((s32)(((u32)(width_difference)) << 14));
        if (!length) unported(0x80091E18u, "rounded segment divide by zero");
        if (length == -1 && ((u32)(numerator)) == 0x80000000u)
            unported(0x80091E30u, "rounded segment divide overflow");
        const s32 tangent_angle = asin_table(((s32)(wrap_div(numerator, length).lo))) >> 2;
        mem_w32(work + 36, ((u32)(1024 + tangent_angle)));
        packet = effect_round_end(packet, work, a);
        mem_w32(work + 36, ((u32)(1024 - tangent_angle)));
        mem_w32(work + 32, mem_r32(work + 32) + 2048);
        packet = effect_round_end(packet, work, b);
        const u32 shared = mem_r32(a + 8) & mem_r32(b + 8);
        for (u32 side = 0; side < 2; ++side) {
            const u32 a_code = side ? 24 : 16, b_code = side ? 16 : 24;
            if (shared & mem_r32(a + a_code) & mem_r32(b + b_code)) continue;
            mem_w32(packet, ((packet + 36) & 0xFFFFFFu) | 0x08000000u);
            mem_w32(packet + 8, mem_r32(a + 12));
            mem_w32(packet + 16, mem_r32(b + 12));
            mem_w32(packet + 24, mem_r32(a + a_code + 4));
            mem_w32(packet + 32, mem_r32(b + b_code + 4));
            mem_w32(packet + 28, 0x00020202u);
            mem_w32(packet + 20, 0x00020202u);
            mem_w32(packet + 4, (mem_r32(a + 4) & 0xFFFFFFu) | 0x3A000000u);
            mem_w32(packet + 12, mem_r32(b + 4));
            packet += 36;
        }
    }
    u32 result = mem_r32(G_SCRATCH + 4);
    if (result != packet) {
        const u32 first = result;
        result <<= 8;
        for (u32 byte = 0; byte < 3; ++byte) {
            mem_w8(packet - 36 + byte, mem_r8(ot + byte));
            mem_w8(ot + byte, first >> (8 * byte));
        }
        mem_w32(G_SCRATCH + 4, packet);
    }
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(work + 4 * i));
    gte_ctc2(5, 0);
    gte_ctc2(6, 0);
    return result;
}

/* 8009236C */
u32 draw_effect_segment(u32 context, u32 work, u32 record)
{
    
    GUEST_FRAME(frame, 56);
    const s32 kind = mem_r16s(record + 2), angle = mem_r16s(record);
    const u32 shift = kind == 2 ? 15 : 12;
    s32 camera[3], first[3], second[3];
    for (u32 i = 0; i < 3; ++i) {
        camera[i] = mem_r32s(context + 8 + 4 * i);
        first[i] = wrap_sub(mem_r32s(record + 4 + 4 * i), camera[i]) >> shift;
        if (((u32)(first[i])) + 0x8000u > 0xFFFFu) return 1;
    }
    for (u32 i = 0; i < 3; ++i) gte_mtc2(9 + i, ((u32)(first[i])));
    second[0] = wrap_sub(mem_r32s(record + 16), camera[0]) >> shift;
    gte_op(0x49E012u);
    if (((u32)(second[0])) + 0x8000u > 0xFFFFu) return 1;
    for (u32 i = 1; i < 3; ++i) {
        second[i] = wrap_sub(mem_r32s(record + 16 + 4 * i), camera[i]) >> shift;
        if (((u32)(second[i])) + 0x8000u > 0xFFFFu) return 1;
    }
    for (u32 i = 0; i < 3; ++i) mem_w32(work + 4 + 4 * i, gte_mfc2(25 + i));
    for (u32 i = 0; i < 3; ++i) gte_mtc2(9 + i, ((u32)(second[i])));
    const s32 near_depth = AC3_MAX(1, mem_r16s(context + 26) >> 2);
    gte_op(0x49E012u);
    for (u32 i = 0; i < 3; ++i) mem_w32(work + 20 + 4 * i, gte_mfc2(25 + i));
    if (!clip_effect_segment(work + 4, work + 20, near_depth, work + 36)) return 4096;
    const u32 kIdentity = 284, kSavedRotation = 252, kOuterA = 116, kOuterB = 148, kRoundWork = 180;
    mem_w32(work + kIdentity, 4096);
    mem_w32(work + kIdentity + 8, 4096);
    mem_w32(work + kIdentity + 16, 4096);
    mem_w32(work + kIdentity + 4, 0);
    mem_w32(work + kIdentity + 12, 0);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(work + kIdentity + 4 * i));
    s32 az = mem_r32s(work + 12), bz = mem_r32s(work + 28);
    gte_mtc2(0, mem_r16(work + 4) | (mem_r32(work + 8) << 16));
    gte_mtc2(1, ((u32)(az)));
    gte_mtc2(2, mem_r16(work + 20) | (mem_r32(work + 24) << 16));
    gte_mtc2(3, ((u32)(bz)));
    gte_op(0x280030u);
    const s32 depth = AC3_CLAMP(AC3_MIN(az, bz) >> (15 - shift), 0, 4094);
    mem_w32(work, mem_r32(context) + 4u * ((u32)(depth)));
    s32 fade = angle;
    if (kind != 3) {
        fade = mem_r16s(0x800B7104u + 4 * (((u32)(angle)) & 0xFFFu));
        if (!fade) fade = -4096;
    }
    mem_w32(work + kOuterA + 12, gte_mfc2(12));
    mem_w32(work + kOuterB + 12, gte_mfc2(13));
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(work + kSavedRotation + 4 * i));
    for (u32 i = 21; i < 24; ++i) gte_ctc2(i, 48);
    gte_mtc2(8, ((u32)(fade)));
    gte_mtc2(6, 0);
    gte_mtc2(20, 0x00279327u);
    gte_mtc2(21, 0x00838383u);
    if (!az) az = 1;
    if (!bz) bz = 1;
    gte_op(0xF8002Au);
    const s32 h = mem_r16s(context + 26);
    const s32 scale_a = kind == 3 ? mem_r8(record + 4) : kind == 2 ? 12 : 8;
    const s32 scale_b = kind == 3 ? mem_r8(record + 8) : kind == 2 ? 12 : 8;
    const s32 width_a = AC3_MAX(2, ((s32)(wrap_div(scale_a * h, az).lo)));
    const s32 width_b = AC3_MAX(2, ((s32)(wrap_div(scale_b * h, bz).lo)));
    mem_w32(work + kOuterA, ((u32)(width_a)));
    mem_w32(work + kOuterB, ((u32)(width_b)));
    const u32 glow = gte_mfc2(20), core = gte_mfc2(21);
    mem_w32(work + kOuterB + 4, glow);
    mem_w32(work + kOuterA + 4, glow);
    effect_rounded_segment(mem_r32(work), work + kOuterA, work + kOuterB, work + kRoundWork);
    mem_w32(work + kOuterA, ((u32)(width_a >> 1)));
    mem_w32(work + kOuterB + 4, core);
    mem_w32(work + kOuterA + 4, core);
    mem_w32(work + kOuterB, ((u32)(width_b >> 1)));
    return effect_rounded_segment(mem_r32(work), work + kOuterA, work + kOuterB, work + kRoundWork);
}

/* 80092850 */
void draw_effect_segments_1(u32 records)
{
    
    GUEST_FRAME(frame, 40);
    u32 mask = mem_r16(records);
    if (!mask) return;
    for (u32 i = 0; i < 5; ++i) mem_w32(G_SCRATCH + 280 + 4 * i, gte_cfc2(i));
    for (u32 record = records + 4; mask; mask >>= 1, record += 28)
        if (mask & 1u) draw_effect_segment(G_SCRATCH, G_SCRATCH + 28, record);
}
