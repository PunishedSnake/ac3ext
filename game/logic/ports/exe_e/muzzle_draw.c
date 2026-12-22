/*
 * ports/exe_e/muzzle_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/muzzle_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 8009044C */
void draw_muzzle(u32 record)
{
    
    GUEST_FRAME(frame, 48);
    const u32 kWork = G_SCRATCH + 28;
    const u32 kBeam = kWork + 16;
    const s32 kind = mem_r16s(record + 4);
    const s32 age = ((s32)(mem_r32(record) - 2u));
    mem_w32(kWork, ((u32)(kind)));
    mem_w32(kWork + 4, ((u32)(age)));
    const u32 world = mem_r32(G_WORLD);
    if (mem_r32(mem_r32(world + 40) + 80) != 1)
        muzzle_light(age, ((u32)(kind)), kWork);
    if (kind >= 5 || age < 0) return;
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    if (mem_r32(view + 80) != 1 || (mem_r32(view) & 0x200u)) return;
    u32 packet = mem_r32(G_SCRATCH + 4);
    const u32 tick = mem_r32(mem_r32(G_SCENE) + 40);
    const u32 noise = mem_r32(mem_r32(0x800BCF90u) + 4 * (tick & 255u));
    mem_w32(kWork + 8, tick);
    mem_w32(kWork + 12, noise);
    const u32 bucket = mem_r32(G_SCRATCH) + 8;
    if (!age && kind != 3 && kind >= 0) {
        static const u32 kTexture[5] = {0x445660A0u, 0x449660B0u, 0x44D660C0u, 0, 0x455660D0u};
        static const u32 kWidth[5][2] = {{1, 3}, {2, 4}, {3, 4}, {0, 0}, {6, 7}};
        for (u32 i = 0; i < 4; ++i) mem_w16(kWork + 24 + 2 * i, mem_r16(record + 8 + 2 * i));
        const u32 u = 0xA0u + 16u * ((u32)(kind == 4 ? 3 : kind));
        mem_w32(kWork + 32, kWidth[kind][0]);
        mem_w32(kWork + 36, kWidth[kind][1]);
        if (kind <= 1) {
            mem_w16(kWork + 24, mem_r16(kWork + 24) + (noise & 1u));
            mem_w16(kWork + 26, mem_r16(kWork + 26) + ((noise >> 1) & 1u));
        }
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(0x2E838383u);
        beam_corners(q->xy, kBeam);
        dr_tex(q, kTexture[kind], 0x00386000u | (u + 15), 0x9F00u | u, 0x9F00u | (u + 15));
        packet = dr_link(bucket, run, packet);
    }
    for (u32 i = 21; i < 24; ++i) gte_ctc2(i, 0);
    if (kind < 3) {
        gte_mtc2(8, noise & 0x7FFu);
        const u32 colour = kind == 0 ? 0x2E838383u : kind == 1 ? 0x2E738393u : 0x2E737383u;
        gte_mtc2(6, colour);
        mem_w32(kWork + 32, kind == 0 ? 14 : kind == 1 ? 19 : 15);
        mem_w32(kWork + 36, kind == 0 ? 16 : kind == 1 ? 21 : 18);
        gte_op(0x780010u);
        const u32 u = ((u32)(((s32)(tick)) % 5)) << 5;
        mem_w32(kWork + 24, mem_r32(record + 16));
        mem_w32(kWork + 28, mem_r32(record + 20));
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(gte_mfc2(22));
        uint32_t xy[4];
        beam_corners(xy, kBeam);
        if (tick & 1u) dr_xy4(q, xy[1], xy[0], xy[3], xy[2]);   /* (its texture mirrored every other tick) */
        else dr_xy4(q, xy[0], xy[1], xy[2], xy[3]);
        dr_tex(q, 0x40566000u | u, 0x00386000u | (u + 31), 0x9F00u | u, 0x9F00u | (u + 31));
        packet = dr_link(bucket, run, packet);
    } else {
        gte_mtc2(8, (((u32)(age)) << 10) + (noise & 0x3FFu));
        gte_mtc2(6, kind == 3 ? 0x2E231333u : 0x2E332313u);
        const u32 centre = mem_r32(record + 24);
        gte_op(0x780010u);
        const u32 jitter = (noise >> 7) & 7u;
        const u32 width = 100 - jitter, height = 90 - jitter;
        const u32 colour = gte_mfc2(22), cx = centre & 0xFFFFu, cy = centre >> 16, run = gr_pos();
        for (u32 quadrant = 0; quadrant < 4; ++quadrant) {
            const u32 x = (quadrant & 1u) ? cx + width : cx - width;
            const u32 y = (quadrant & 2u) ? cy + height : cy - height;
            GsPoly *q = dr_poly(colour);
            dr_xy4(q, centre, dr_pt(x, cy), dr_pt(cx, y), dr_pt(x, y));
            dr_tex(q, 0x459680E0u, 0x003880FFu, 0x9FE0, 0x9FFF);
        }
        packet = dr_link(bucket, run, packet);
    }
    mem_w32(G_SCRATCH + 4, packet);
}
