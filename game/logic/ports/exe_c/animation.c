/*
 * ports/exe_c/animation.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/animation.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MODEL_BYTES (36)

#define K_FRAME_COUNT (5)

#define K_CURSOR_OFFSET (4)

#define K_TERRAIN_ORIGIN_X (0x800BD068u)

#define K_TERRAIN_ORIGIN_Z (0x800BD06Cu)

#define K_COLOUR_AVERAGE_MASK (0xFEFEFEFFu)

/* 80061534 */
u32 terrain_outline_place(u32 outline)
{
    
    const s32 x = ((s32)(mem_r32(outline) + 0x8000u + mem_r32(K_TERRAIN_ORIGIN_X)));
    const s32 z = ((s32)(mem_r32(outline + 8) + 0x8000u + mem_r32(K_TERRAIN_ORIGIN_Z)));
    const u32 tileX = ((u32)(x)) & 0x7FFu, tileZ = ((u32)(z)) & 0x7FFu;
    mem_w32(outline + 60, ((u32)((z >> 11) + 128)));
    mem_w32(outline + 56, ((u32)((x >> 11) + 128)));
    mem_w32(outline + 64, tileX - 1024);
    mem_w32(outline + 68, tileZ - 1024);
    if (mem_r32s(outline + 24) <= 0) return tileZ - 1024;
    for (s32 i = 0; i < mem_r32s(outline + 24); ++i) {
        const u32 point = outline + 28 + 4u * ((u32)(i));
        const s32 px = mem_r16s(point) + ((s32)(tileX));
        const s32 pz = mem_r16s(point + 2) + ((s32)(tileZ));
        mem_w16(point, ((u32)(AC3_CLAMP(px, -32768, 30719))));
        mem_w16(point + 2, ((u32)(AC3_CLAMP(pz, -32768, 30719))));
    }
    return 0;
}

/* 80061E50 */
u32 vertex_midpoint(u32 out, u32 a, u32 b)
{
    
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(out + 2 * axis, ((u32)((mem_r16s(a + 2 * axis) + mem_r16s(b + 2 * axis)) >> 1)));
    u32 average(u32 left, u32 right) {
        return ((u32)(((s32)((left & K_COLOUR_AVERAGE_MASK) + (right & K_COLOUR_AVERAGE_MASK))) >> 1));
    }
    mem_w32(out + 8, average(mem_r32(a + 8), mem_r32(b + 8)));
    const u32 attribute = average(((u32)(((s32)(mem_r16s(a + 6))))),
                                  ((u32)(((s32)(mem_r16s(b + 6))))));
    mem_w16(out + 6, attribute);
    return attribute;
}

/* 80066C80 */
u32 animate_models(u32 entries, u32 work)
{
    
    GUEST_FRAME(f, 0x30);
    for (u32 entry = entries; mem_r32(entry + 16); entry += 20) {
        if (!(mem_r8(entry) & 4u)) continue;
        const s32 pose = mem_r16s(entry + 2);
        const u32 frame = ((u32)(AC3_CLAMP(pose >> 12, 0, 4)));
        const s32 blend = pose & 0xFFF;
        const u32 frames = mem_r32(entry + 4);
        if (!blend) {
            mem_w32(entry + 16, mem_r32(frames + 4 * frame));
            continue;
        }
        const u32 from = mem_r32(frames + 4 * frame);
        const u32 to = mem_r32(frames + 4 * AC3_MIN(frame + 1, K_FRAME_COUNT - 1));
        const u32 model = mem_r32(work + K_CURSOR_OFFSET);
        mem_w32(work + K_CURSOR_OFFSET, model + K_MODEL_BYTES);
        word_copy(model, from, 9);
        mem_w32(model + 4, mem_r32(work + K_CURSOR_OFFSET));
        const u32 end = morph_vertices(blend, mem_r32(from + 4), mem_r32(to + 4), mem_r32(work + K_CURSOR_OFFSET));
        mem_w32(work + K_CURSOR_OFFSET, end);
        mem_w32(entry + 16, model);
    }
    return 0;
}

/* 80066DCC */
u32 animate_submeshes(u32 entries, u32 work)
{
    
    GUEST_FRAME(f, 0x20);
    u32 entry = entries;
    for (; mem_r32s(entry + 8) >= 0; entry += 56) {
        if (!(mem_r8(entry) & 4u)) continue;
        const u32 pose = mem_r16(entry + 2);
        const u32 frame = AC3_MIN(pose >> 12, K_FRAME_COUNT - 1);
        const s32 blend = ((s32)(pose & 0xFFFu));
        const u32 frames = mem_r32(entry + 4);
        const u32 from = mem_r32(frames + 16 * frame);
        mem_w32(entry + 16, from);
        if (!blend) continue;
        const u32 to = mem_r32(frames + 16 * AC3_MIN(frame + 1, K_FRAME_COUNT - 1));
        const u32 part = mem_r32(entry + 8);
        const u32 verticesOffset = part == 0 ? 4u : part == 1 ? 8u : 12u;
        mem_w32(entry + 12, mem_r32(work + K_CURSOR_OFFSET));
        const u32 end = morph_vertices(blend, mem_r32(from + verticesOffset), mem_r32(to + verticesOffset), mem_r32(work + K_CURSOR_OFFSET));
        mem_w32(work + K_CURSOR_OFFSET, end);
    }
    return mem_r32(entry + 8);
}

/* 80066EF8 */
u32 morph_pose_controls(s32 x, s32 y, u32 poses, u32 out, u32 work)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 base = mem_r32(poses);
    const u32 poseX = mem_r32(poses + (x < 0 ? 8u : 4u));
    const u32 poseY = mem_r32(poses + (y < 0 ? 16u : 12u));
    if (x < 0) x = wrap_neg(x);
    if (y < 0) y = wrap_neg(y);
    s32 direction = 2048;
    if (x != y) {
        const bool xDominates = y < x;
        const s32 numerator = ((s32)(((u32)(xDominates ? y : x)) << 11));
        const s32 denominator = xDominates ? x : y;
        if (!denominator) unported(xDominates ? 0x80066F58u : 0x80066F90u, "pose division by zero");
        if (denominator == -1 && ((u32)(numerator)) == 0x80000000u)
            unported(xDominates ? 0x80066F70u : 0x80066FA8u, "pose division overflow");
        const s32 ratio = ((s32)(wrap_div(numerator, denominator).lo));
        direction = xDominates ? ratio : wrap_sub(4096, ratio);
    }
    const s32 scale = direction < 2048 ? wrap_sub(4096, direction) : direction;
    const s32 strength = AC3_MIN(wrap_mul(wrap_add(x, y), scale) >> 12, 4096);
    mem_w32(FRAME_AT(f, 0x10), poseY);
    mem_w32(FRAME_AT(f, 0x14), out);
    mem_w32(FRAME_AT(f, 0x18), work);
    return morph_vertices_twice(direction, strength, base, poseX, poseY, out, work);
}

/* 80067088 */
u32 animate_aircraft(u32 entries, u32 work)
{
    
    GUEST_FRAME(f, 0x30);
    u32 entry = entries;
    for (; mem_r32s(entry) >= 0; entry += 160) {
        const u32 controls = mem_r32(entry + 152);
        mem_w32(entry + 12, mem_r32(work + K_CURSOR_OFFSET));
        mem_w32(FRAME_AT(f, 0x10), work + 16);
        u32 end = morph_pose_controls(mem_r16s(controls), mem_r16s(controls + 2), entry + 44, mem_r32(work + K_CURSOR_OFFSET), work + 16);
        mem_w32(work + K_CURSOR_OFFSET, end);
        mem_w32(entry + 16, end);
        end = morph_pose_pair(mem_r16s(controls + 8), entry + 64, mem_r32(work + K_CURSOR_OFFSET));
        mem_w32(work + K_CURSOR_OFFSET, end);
        mem_w32(entry + 20, end);
        end = morph_pose_signed(mem_r16s(controls + 4), entry + 72, mem_r32(work + K_CURSOR_OFFSET));
        mem_w32(work + K_CURSOR_OFFSET, end);
    }
    return mem_r32(entry);
}
