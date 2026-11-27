/*
 * ports/exe_e/ground_horizon.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/ground_horizon.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80095FA0 */
u32 ground_horizon_setup(u32 context, u32 work)
{
    
    const u32 world = mem_r32(G_WORLD);
    mem_w32(work + 248, mem_r32(mem_r32(world + 580) + 28));
    const u32 middle = mem_r32(mem_r32(world + 580) + 8);
    mem_w32(work + 256, middle); mem_w32(work + 252, middle);
    const u32 outer = mem_r32(mem_r32(world + 580) + 4);
    mem_w32(work + 264, outer); mem_w32(work + 260, outer);
    if (!(mem_r16(mem_r32(world + 580) + 2) & 0x400) && !(mem_r32(work + 360) & 1))
        mem_w32(work + 264, mem_r32(work + 264) | 0x01000000u);
    const u32 parameters = mem_r32(mem_r32(G_WORLD) + 40);
    const s32 inner_depth = AC3_MIN(((s32)(mem_r16s(parameters + 42))), ((s32)(26624))) >> 1;
    const s32 outer_depth = AC3_MAX(((s32)(mem_r16s(parameters + 40))), ((s32)(1000))) >> 1;
    const s32 focal = mem_r16s(context + 26);
    if (!focal) unported(0x80096094u, "ground horizon has zero focal length");
    const s32 inner_extent = ((s32)(wrap_div(200 * inner_depth, focal).lo));
    const s32 outer_extent = ((s32)(wrap_div(200 * outer_depth, focal).lo));
    s32 height = wrap_sub(wrap_neg(mem_r32s(context + 12)), 3584) >> 1;
    for (u32 boundary = 0; boundary < 4; ++boundary) {
        const bool inner = boundary == 1 || boundary == 2;
        const s32 extent = inner ? inner_extent : outer_extent;
        const u32 endpoints = work + 44 + 8 * boundary;
        if (!inner) mem_w32(work + 124 + 4 * boundary, outer_depth);
        mem_w16(endpoints, wrap_neg(extent)); mem_w16(endpoints + 4, extent);
        if (inner) mem_w32(work + 124 + 4 * boundary, inner_depth);
        mem_w16(endpoints + 6, height); mem_w16(endpoints + 2, height);
        if (boundary == 1) height = wrap_sub(512, mem_r32s(context + 12)) >> 1;
    }
    return 0;
}

/* 80096184 */
u32 ground_horizon_draw(u32 context, u32 work)
{
    
    GUEST_FRAME(frame, 40);
    const u32 bands = mem_r16(work + 40);
    const s32 hidden = ((s8)(mem_r8(work + 267)));
    if (bands) {
        if (!hidden) {
            if (bands & 1) horizon_flat_band(context, work, 0);
            if (bands & 8) horizon_flat_band(context, work, 4);
            if (bands & 1) horizon_shaded_band(context, work, 1);
            if (bands & 4) horizon_shaded_band(context, work, 3);
        }
        return bands & 6 ? horizon_flat_band(context, work, 2) : 0;
    }
    if (!hidden) return 0;
    const u32 packet = mem_r32(context + 4);
    mem_w32(packet, ((packet + 16) & 0x00FFFFFFu) | 0x03000000u);
    mem_w32(packet + 4, mem_r32(work + 252) | 0x60000000u);
    const u32 origin = mem_r32(work + 232);
    mem_w32(packet + 12, 0x00F00140u); mem_w32(packet + 8, origin);
    mem_w32(context + 4, packet + 16);
    return origin;
}

/* 800962B8 */
u32 draw_ground_horizon(u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 40);
    const u32 context = G_SCRATCH, work = context + 28;
    mem_w32(context, ot); mem_w32(context + 4, packet + 8);
    horizon_view_setup(context, work);
    ground_horizon_setup(context, work);
    horizon_project(work, 4);
    horizon_clip_codes(work);
    ground_horizon_draw(context, work);
    const u32 mask = (mem_r32(context + 388) & 4) ? 1 : 0;
    u32 tail = packet;
    if (mem_r32(context + 4) == packet + 8) {
        mem_w32(packet, 0x01000000u);
        mem_w32(packet + 4, 0xE6000000u | mask);
    } else {
        mem_w32(packet, ((packet + 8) & 0x00FFFFFFu) | 0x01000000u);
        mem_w32(packet + 4, 0xE6000001u);
        tail = mem_r32(context + 4);
        mem_w32(tail, 0x01000000u); mem_w32(tail + 4, 0xE6000000u | mask);
    }
    const u32 link = ((u32)(mem_r8(ot))) | (((u32)(mem_r8(ot + 1))) << 8) | (((u32)(mem_r8(ot + 2))) << 16);
    for (u32 byte = 0; byte < 3; ++byte) mem_w8(tail + byte, link >> (8 * byte));
    for (u32 byte = 0; byte < 3; ++byte) mem_w8(ot + byte, packet >> (8 * byte));
    mem_w32(context + 4, tail + 8);
    mem_w32(mem_r32(0x800BCF90u) + 1480, 0);
    return mem_r32(context + 4);
}

/* 8009754C */
u32 draw_terrain_and_horizon(u32 terrain, u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 24);
    const u32 next = draw_terrain_mesh(terrain, ot, packet);
    return draw_ground_horizon(ot, next);
}
