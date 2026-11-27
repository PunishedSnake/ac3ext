/*
 * ports/exe_e/segment_clip.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/segment_clip.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80092014 */
s32 effect_plane_distance(u32 normal, u32 point)
{
    
    const s32 x = mem_r32s(normal), y = mem_r32s(normal + 4), z = mem_r32s(normal + 8);
    gte_mtc2(9, ((u32)(x)));
    gte_mtc2(10, ((u32)(y)));
    gte_mtc2(11, ((u32)(z)));
    const s32 px = mem_r32s(point), py = mem_r32s(point + 4);
    gte_op(0xA00428u);
    const s32 dot = wrap_add(wrap_add(wrap_mul(x, px), wrap_mul(y, py)), wrap_mul(z, mem_r32s(point + 8)));
    const s32 squared = wrap_add(wrap_add(((s32)(gte_mfc2(25))), ((s32)(gte_mfc2(26)))), ((s32)(gte_mfc2(27))));
    gte_mtc2(30, ((u32)(squared)));
    if (squared <= 0) return 0x7FFFFFFF;
    const u32 leading = gte_mfc2(31) & 0xFEu;
    const u32 index = leading < 24 ? ((u32)(squared >> (24 - leading))) :
                                    wrap_shl(((u32)(squared)), leading - 24);
    const u32 root = wrap_shl(((u32)(mem_r16s(G_SQRT_TABLE + 2 * (index - 64)))), (31 - leading) >> 1);
    const s32 length = ((s32)(root)) >> 12;
    if (!length) unported(0x800920F4u, "zero plane normal length");
    if (length == -1 && ((u32)(dot)) == 0x80000000u)
        unported(0x8009210Cu, "plane distance divide overflow");
    return ((s32)(wrap_div(dot, length).lo));
}

/* 80092168 */
u32 clip_effect_segment(u32 a, u32 b, s32 near_depth, u32 work)
{
    
    GUEST_FRAME(frame, 48);
    const s32 az = mem_r32s(a + 8), bz = mem_r32s(b + 8);
    if (az < near_depth && bz < near_depth) return 0;
    void interpolate_crossing(s32 numerator, s32 denominator, u32 target, u32 zero_break, u32 overflow_break) {
        if (!denominator) unported(zero_break, "segment clipping divide by zero");
        if (denominator == -1 && ((u32)(numerator)) == 0x80000000u)
            unported(overflow_break, "segment clipping divide overflow");
        effect_interpolate(a, b, target, wrap_div(numerator, denominator).lo);
    }
    if (az < near_depth || bz < near_depth) {
        interpolate_crossing(((s32)((((u32)(near_depth)) - ((u32)(az))) << 12)),
                             wrap_sub(bz, az), az < bz ? a : b, 0x800921E0u, 0x800921F8u);
    }
    const u32 h = gte_cfc2(26);
    const s32 kCorners[4][2] = {{184, 144}, {-184, 144}, {-184, -144}, {184, -144}};
    mem_w32(work + 16, ((u32)(-184)));
    mem_w32(work + 32, ((u32)(-184)));
    for (u32 i = 0; i < 4; ++i) {
        mem_w32(work + 16 * i, ((u32)(kCorners[i][0])));
        mem_w32(work + 16 * i + 4, ((u32)(kCorners[i][1])));
        mem_w32(work + 16 * i + 8, h);
    }
    for (u32 edge = 0; edge < 4; ++edge) {
        outer_product0(work + 16 * edge, work + 16 * ((edge + 1) & 3u), work + 64);
        const s32 da = effect_plane_distance(work + 64, a);
        const s32 db = effect_plane_distance(work + 64, b);
        if (da < 0 && db < 0) return 0;
        if ((da < 0) != (db < 0))
            interpolate_crossing(((s32)(((u32)(da)) << 12)), wrap_sub(da, db),
                                 da < db ? a : b, 0x800922E8u, 0x80092300u);
    }
    return 1;
}
