/*
 * ports/exe_c/geometry.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/geometry.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_OUTLINE_STRIDE (16)

#define K_HUD_BUFFERS (0x800BD074u)

#define K_HUD_CURSOR (0x800BD078u)

/* 8005F124 */
s32 outline_max_x(u32 points, s32 count)
{
    
    s32 best = 0;
    for (s32 i = 1; i < count; ++i)
        if (mem_r32s(points + K_OUTLINE_STRIDE * best) < mem_r32s(points + K_OUTLINE_STRIDE * i)) best = i;
    return best;
}

/* 8005F174 */
s32 outline_min_x(u32 points, s32 count)
{
    
    s32 best = 0;
    for (s32 i = 1; i < count; ++i)
        if (mem_r32s(points + K_OUTLINE_STRIDE * i) < mem_r32s(points + K_OUTLINE_STRIDE * best)) best = i;
    return best;
}

/* 8005F1C4 */
u32 outline_same_facing(u32 points, s32 count)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 triangle = FRAME_AT(f, 0x10);
    mem_w32(triangle, 0);
    void point(u32 at) {
        mem_w16(triangle + 8, ((u32)(mem_r32s(at) >> 1)));
        mem_w16(triangle + 10, ((u32)(mem_r32s(at + 8) >> 1)));
    }
    point(points + K_OUTLINE_STRIDE * ((u32)(count)) - K_OUTLINE_STRIDE);
    s32 positive = 0;
    for (s32 i = 0; i < count; ++i) {
        mem_w32(triangle + 4, mem_r32(triangle + 8));
        point(points + K_OUTLINE_STRIDE * i);
        gte_mtc2(12, mem_r32(triangle));
        gte_mtc2(14, mem_r32(triangle + 8));
        gte_mtc2(13, mem_r32(triangle + 4));
        gte_op(0x1400006);
        if (((s32)(gte_mfc2(24))) > 0) ++positive;
    }
    return positive == 0 || positive == count;
}

/* 8005F734 */
u32 unproject_rotated(u32 point, u32 out, s32 projection)
{
    
    GUEST_FRAME(f, 0x28);
    const s32 depth = mem_r16s(point + 4);
    for (u32 axis = 0; axis < 2; ++axis) {
        const s32 product = mem_r16s(point + 2 * axis) * depth;
        if (!projection) unported(axis ? 0x8005F7B4u : 0x8005F764u, "unprojection division by zero");
        mem_w32(FRAME_AT(f, 0x10 + 4 * axis), wrap_div(product, projection).lo);
    }
    mem_w32(FRAME_AT(f, 0x18), ((u32)(depth)));
    return apply_rot_matrix_lv(FRAME_AT(f, 0x10), out);
}

/* 8005F7FC */
u32 project_rotated(u32 point, u32 out)
{
    
    GUEST_FRAME(f, 0x38);
    const s32 projection = ((s32)(gte_cfc2(26)));
    mem_w32(FRAME_AT(f, 0x20), ((u32)(((s32)(gte_cfc2(24))) >> 16)));
    mem_w32(FRAME_AT(f, 0x24), ((u32)(((s32)(gte_cfc2(25))) >> 16)));
    apply_rot_matrix_lv(point, FRAME_AT(f, 0x10));
    if (!mem_r32(FRAME_AT(f, 0x18))) mem_w32(FRAME_AT(f, 0x18), 1);
    u32 screen = 0;
    for (u32 axis = 0; axis < 2; ++axis) {
        const s32 product = wrap_mul(mem_r32s(FRAME_AT(f, 0x10 + 4 * axis)), projection);
        const s32 depth = mem_r32s(FRAME_AT(f, 0x18));
        if (depth == -1 && ((u32)(product)) == 0x80000000u)
            unported(axis ? 0x8005F8DCu : 0x8005F888u, "projection division overflow");
        screen = mem_r16(FRAME_AT(f, 0x20 + 4 * axis)) + wrap_div(product, depth).lo;
        mem_w16(out + 2 * axis, screen);
    }
    return screen;
}

/* 80063F80 */
u32 hud_buffers_begin(void)
{
    
    const u32 buffers = mem_r32(K_HUD_BUFFERS);
    const u32 scene = mem_r32(G_SCENE);
    for (u32 offset = 36; offset >= 8; offset -= 4) mem_w32(buffers + offset, 0);
    const u32 cursor = mem_r32(buffers + 4 * mem_r32(scene + 4));
    mem_w32(K_HUD_CURSOR, cursor);
    return cursor;
}

/* 80066C18 */
u32 morph_vertices_twice(s32 first, s32 second, u32 base, u32 from, u32 to, u32 out, u32 work)
{
    
    GUEST_FRAME(f, 0x28);
    morph_vertices(first, from, to, work);
    return morph_vertices(second, base, work, out);
}

/* 8006701C */
u32 morph_pose_pair(s32 blend, u32 poses, u32 out)
{
    
    GUEST_FRAME(f, 0x18);
    return morph_vertices(blend, mem_r32(poses), mem_r32(poses + 4), out);
}

/* 8006704C */
u32 morph_pose_signed(s32 blend, u32 poses, u32 out)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 target = mem_r32(poses + (blend < 0 ? 8u : 4u));
    return morph_vertices(blend < 0 ? wrap_neg(blend) : blend, mem_r32(poses), target, out);
}
