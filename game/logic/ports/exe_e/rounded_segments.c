/*
 * ports/exe_e/rounded_segments.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/rounded_segments.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 80091CE8 */
u32 effect_rounded_segment(u32 ot, u32 a, u32 b, u32 work)
{
    
    GUEST_FRAME(frame, 56);
    const s32 dx = mem_r16s(a + 12) - mem_r16s(b + 12);
    const s32 dy = mem_r16s(a + 14) - mem_r16s(b + 14);
    mem_w32(work + 32, ((u32)(ratan2_lib(-dx, dy))));
    const s32 length = length3(dx, dy, 0);
    geom_view_put(work);
    geom.move[2] = 0;
    const u32 run = gr_pos();
    const s32 width_difference = wrap_sub(mem_r32s(a), mem_r32s(b));
    const s32 magnitude = width_difference < 0 ? wrap_neg(width_difference) : width_difference;
    if (magnitude >= length) {
        effect_round_disc(work, width_difference < 0 ? b : a);
    } else {
        const s32 numerator = ((s32)(((u32)(width_difference)) << 14));
        if (!length) unported(0x80091E18u, "rounded segment divide by zero");
        if (length == -1 && ((u32)(numerator)) == 0x80000000u)
            unported(0x80091E30u, "rounded segment divide overflow");
        const s32 tangent_angle = asin_table(((s32)(wrap_div(numerator, length).lo))) >> 2;
        mem_w32(work + 36, ((u32)(1024 + tangent_angle)));
        effect_round_end(work, a);
        mem_w32(work + 36, ((u32)(1024 - tangent_angle)));
        mem_w32(work + 32, mem_r32(work + 32) + 2048);
        effect_round_end(work, b);
        const u32 shared = mem_r32(a + 8) & mem_r32(b + 8);
        for (u32 side = 0; side < 2; ++side) {
            const u32 a_code = side ? 24 : 16, b_code = side ? 16 : 24;
            if (shared & mem_r32(a + a_code) & mem_r32(b + b_code)) continue;
            GsPoly *q = dr_poly((mem_r32(a + 4) & 0xFFFFFFu) | 0x3A000000u);
            dr_rgb4(q, mem_r32(b + 4), 0x00020202u, 0x00020202u);
            dr_at4(q, NOTE_FRACTIONS, *corner_beside(a + 12), *corner_beside(b + 12), *corner_beside(a + a_code + 4), *corner_beside(b + b_code + 4));
        }
    }
    const u32 packet = dr_link(ot, run, mem_r32(G_SCRATCH + 4));
    mem_w32(G_SCRATCH + 4, packet);
    geom_rot_at(work);
    geom.move[0] = geom.move[1] = 0;
    return packet;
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
    second[0] = wrap_sub(mem_r32s(record + 16), camera[0]) >> shift;
    if (((u32)(second[0])) + 0x8000u > 0xFFFFu) return 1;
    for (u32 i = 1; i < 3; ++i) {
        second[i] = wrap_sub(mem_r32s(record + 16 + 4 * i), camera[i]) >> shift;
        if (((u32)(second[i])) + 0x8000u > 0xFFFFu) return 1;
    }
    v3_long_put(work + 4, in_view(v3_long(first)));
    const s32 near_depth = AC3_MAX(1, mem_r16s(context + 26) >> 2);
    v3_long_put(work + 20, in_view(v3_long(second)));
    if (!clip_effect_segment(work + 4, work + 20, near_depth, work + 36)) return 4096;
    const u32 kIdentity = 284, kSavedRotation = 252, kOuterA = 116, kOuterB = 148, kRoundWork = 180;
    mem_w32(work + kIdentity, 4096);
    mem_w32(work + kIdentity + 8, 4096);
    mem_w32(work + kIdentity + 16, 4096);
    mem_w32(work + kIdentity + 4, 0);
    mem_w32(work + kIdentity + 12, 0);
    geom_rot_at(work + kIdentity);
    s32 az = mem_r32s(work + 12), bz = mem_r32s(work + 28);
    Spot from, to;
    geom_project(&from, v3(mem_r16s(work + 4), mem_r16s(work + 8), (s16)az));
    geom_project(&to, v3(mem_r16s(work + 20), mem_r16s(work + 24), (s16)bz));
    const s32 depth = AC3_CLAMP(AC3_MIN(az, bz) >> (15 - shift), 0, 4094);
    mem_w32(work, mem_r32(context) + 4u * ((u32)(depth)));
    s32 fade = angle;
    if (kind != 3) {
        fade = mem_r16s(0x800B7104u + 4 * (((u32)(angle)) & 0xFFFu));
        if (!fade) fade = -4096;
    }
    mem_w32(work + kOuterA + 12, from.xy);
    mem_w32(work + kOuterB + 12, to.xy);
    *corner_beside(work + kOuterA + 12) = corner_at(&from, 0);
    *corner_beside(work + kOuterB + 12) = corner_at(&to, 0);
    geom_rot_at(work + kSavedRotation);
    geom_far(48, 48, 48);
    if (!az) az = 1;
    if (!bz) bz = 1;
    const s32 h = mem_r16s(context + 26);
    const s32 scale_a = kind == 3 ? mem_r8(record + 4) : kind == 2 ? 12 : 8;
    const s32 scale_b = kind == 3 ? mem_r8(record + 8) : kind == 2 ? 12 : 8;
    const s32 width_a = AC3_MAX(2, ((s32)(wrap_div(scale_a * h, az).lo)));
    const s32 width_b = AC3_MAX(2, ((s32)(wrap_div(scale_b * h, bz).lo)));
    mem_w32(work + kOuterA, ((u32)(width_a)));
    mem_w32(work + kOuterB, ((u32)(width_b)));
    const u32 glow = hazed(0x00279327u, (s16)fade), core = hazed(0x00838383u, (s16)fade);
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
    matrix_put(G_SCRATCH + 280, geom.rot);
    for (u32 record = records + 4; mask; mask >>= 1, record += 28)
        if (mask & 1u) draw_effect_segment(G_SCRATCH, G_SCRATCH + 28, record);
}
