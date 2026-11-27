/*
 * ports/exe_b/hud_lock_layer.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/hud_lock_layer.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#include "logic/ports/exe_b/hud_packets.h"

/* uses the lock-on HUD packet helpers (hud_packets.h) */

/* 8003FD48 */
u32 lock_draw_hexagon(u32 index, u32 rgb)
{
    
    GUEST_FRAME(frame, 32);
    const u32 blip = mem_r32(K_BLIPS + 4 * index);
    if (!blip) return 1;
    const u32 relation = mem_r32(K_RELATIONS + 4 * index);
    if (!relation) return 1;
    const s32 radius = mem_r16s(blip + 6), x = mem_r16s(blip + 8), y = mem_r16s(blip + 10);
    const s32 left = x - radius, right = x + radius, top = y - radius, bottom = y + radius;
    const s32 upper = y - (radius >> 1), lower = y + (radius >> 1);
    {
        /* the bracket's coordinates, as stack locals at these offsets */
        const struct { u32 offset; s32 value; } locals[] = {
            {0u, left}, {4u, x}, {8u, right}, {16u, top}, {20u, upper}, {24u, lower}, {28u, bottom} };
        for (size_t k = 0; k < AC3_COUNT(locals); ++k) mem_w32(FRAME_AT(frame, locals[k].offset), (u32)locals[k].value);
    }
    if (mem_r32(relation) & 0x100u) {
        polyline(rgb, (Point){left, upper}, (Point){x, top}, (Point){right, upper});
        polyline(rgb, (Point){left, upper}, (Point){left, lower}, (Point){x, bottom});
        return polyline(rgb, (Point){right, upper}, (Point){right, lower}, (Point){x, bottom});
    }
    const s32 quarter = radius >> 2, eighth = radius >> 3, slope = (9 * eighth) >> 2;
    polyline(rgb, (Point){x - quarter, top + eighth}, (Point){x, top}, (Point){x + quarter, top + eighth});
    polyline(rgb, (Point){left, upper + slope}, (Point){left, upper}, (Point){left + quarter, upper - eighth});
    polyline(rgb, (Point){left, lower - slope}, (Point){left, lower}, (Point){left + quarter, lower + eighth});
    polyline(rgb, (Point){x - quarter, bottom - eighth}, (Point){x, bottom}, (Point){x + quarter, bottom - eighth});
    polyline(rgb, (Point){right, upper + slope}, (Point){right, upper}, (Point){right - quarter, upper - eighth});
    return polyline(rgb, (Point){right, lower - slope}, (Point){right, lower}, (Point){right - quarter, lower + eighth});
}

/* 800401AC */
u32 lock_draw_cross(u32 index, u32 rgb)
{
    
    GUEST_FRAME(frame, 16);
    const u32 blip = mem_r32(K_BLIPS + 4 * index);
    if (!blip) return 1;
    const u32 relation = mem_r32(K_RELATIONS + 4 * index);
    if (!relation) return 1;
    const s32 radius = mem_r16s(blip + 6), x = mem_r16s(blip + 8), y = mem_r16s(blip + 10);
    const s32 left = x - radius, right = x + radius, top = y - radius, bottom = y + radius;
    mem_w32(FRAME_AT(frame, 0), ((u32)(left))); mem_w32(FRAME_AT(frame, 4), ((u32)(right)));
    mem_w32(FRAME_AT(frame, 8), ((u32)(top))); mem_w32(FRAME_AT(frame, 12), ((u32)(bottom)));
    
    u32 draw(Point a, Point b) {
        const u32 state = mem_r32(K_LOCK_BLOCKS);
        const u32 packet = mem_r32(K_LOCK_PRIMS) + 8 + 16 * mem_r32(state + 8);
        mem_w32(packet + 4, rgb | 0x42000000u);
        point(packet, 8, a); point(packet, 12, b);
        const u32 count = mem_r32(state + 8) + 1;
        mem_w32(state + 8, count);
        return count;
    }
    const s32 length = radius >> 2;
    draw((Point){left, top}, (Point){left + length, top + length});
    draw((Point){right, top}, (Point){right - length, top + length});
    draw((Point){left, bottom}, (Point){left + length, bottom - length});
    draw((Point){right, bottom}, (Point){right - length, bottom - length});
    if (!(mem_r32(relation) & 0x20u)) return 0;
    const s32 cross = radius >> 3;
    draw((Point){left - cross, top + cross}, (Point){left + cross, top - cross});
    draw((Point){right - cross, top - cross}, (Point){right + cross, top + cross});
    draw((Point){left - cross, bottom - cross}, (Point){left + cross, bottom + cross});
    draw((Point){right - cross, bottom + cross}, (Point){right + cross, bottom - cross});
    const u32 center = mem_r32(blip + 8);
    return draw((Point){((s16)(center)), ((s16)(center >> 16))},
                (Point){((s16)(center)), ((s16)(center >> 16))});
}

/* 8003F520 */
u32 lock_draw_targets(u32 inheritedColor)
{
    
    GUEST_FRAME(frame, 0x78);
    u32 rgb = inheritedColor;
    for (u32 index = 0; index < 64; ++index) {
        const u32 flags = mem_r32(G_SLOT_FLAGS + 4 * index);
        if (!(flags & 0x1000u)) continue;
        const u32 blip = mem_r32(K_BLIPS + 4 * index);
        if (!blip || !mem_r8(blip)) continue;
        const u32 state = mem_r8(blip);
        if (state == 1) rgb = 0x00FF00;
        else if (state == 2) rgb = (mem_r32(0x800C6D60u) & 2u) ? 0x40FF40u : 0;
        else if (state == 3) rgb = 0x0000FF;
        const u32 radius = mem_r16(blip + 6), x = mem_r16(blip + 8), y = mem_r16(blip + 10);
        const bool flattened = (flags & 0x40000u) && mem_r8(blip + 5) != 1;
        mem_w16(FRAME_AT(frame, 0x20), x - radius); mem_w16(FRAME_AT(frame, 0x28), x + radius);
        mem_w16(FRAME_AT(frame, 0x30), flattened ? y - 4 : y - radius - 4);
        mem_w16(FRAME_AT(frame, 0x38), flattened ? y - 4 : y + radius);
        if (state != 1) {
            const u32 relation = mem_r32(K_RELATIONS + 4 * index);
            if (!relation) continue;
            if (flags & 0x400u) lock_draw_heading(index);
            const s32 distance = mem_r32s(relation + 4) >> 2;
            const s32 thousands = distance / 1000, hundreds = distance / 100, tens = distance / 10;
            const s32 digits[] = {thousands, hundreds - 10 * thousands, tens - 10 * hundreds, distance - 10 * tens};
            const u32 block = mem_r32(K_LOCK_BLOCKS);
            u32 packet = mem_r32(K_LOCK_PRIMS) + 0x1508 + 20 * mem_r32(block + 20);
            for (u32 i = 0; i < 4; ++i, packet += 20) {
                gauge_digit(FRAME_AT(frame, 0x10), digits[i], ((u32)(mem_r16s(FRAME_AT(frame, 0x28)) + 2 + 5 * i)), ((u32)(mem_r16s(FRAME_AT(frame, 0x38)))), 2, packet, 0);
                const u32 counts = mem_r32(K_LOCK_BLOCKS);
                mem_w32(counts + 20, mem_r32(counts + 20) + 1);
            }
            lock_draw_type(mem_r8(blip + 3), mem_r16s(FRAME_AT(frame, 0x20)), mem_r16s(FRAME_AT(frame, 0x30)));
        }
        if (mem_r8(blip + 4) != 255)
            lock_draw_character(mem_r8(blip + 4), mem_r16s(FRAME_AT(frame, 0x28)), mem_r16s(FRAME_AT(frame, 0x30)));
        const u32 status = mem_r8(blip + 5);
        if (status == 3) {
            rgb = 0xFF4000;
            lock_draw_type(mem_r8(blip + 3), mem_r16s(FRAME_AT(frame, 0x20)), mem_r16s(FRAME_AT(frame, 0x30)));
        }
        if (status >= 1 && status <= 3)
            lock_draw_status(status, mem_r16s(FRAME_AT(frame, 0x20)), mem_r16s(FRAME_AT(frame, 0x38)), 0);
        if ((flags & 0x40000u) && state == 1) {
            lock_draw_type(mem_r8(blip + 3), mem_r16s(FRAME_AT(frame, 0x20)), mem_r16s(FRAME_AT(frame, 0x30)));
            continue;
        }
        const u32 outline = mem_r8(blip + 2) & 15u;
        if (mem_r32(mem_r32(G_MISSION)) & 4u) lock_draw_cross(index, rgb);
        else if (outline == 1) lock_draw_rectangle(index, rgb);
        else if (outline == 2) lock_draw_hexagon(index, rgb);
        else if (outline == 3) lock_draw_cross(index, rgb);
    }
    return 0;
}

/* 8003EFE0 */
u32 lock_draw(u32 inheritedColor)
{
    
    GUEST_FRAME(frame, 24);
    lock_draw_begin(); lock_draw_targets(inheritedColor); lock_draw_acquisition();
    return lock_draw_link();
}

/* 8003A0B4 */
u32 hud_draw(u32 hud, u32 inheritedColor)
{
    
    GUEST_FRAME(frame, 24);
    hud_colors(hud); hud_name_tag(); hud_warnings(hud); radar_update(hud);
    lock_draw(inheritedColor); hud_markers(hud); gauges_args(hud);
    const u32 landing = mem_r32(mem_r32(G_WORLD) + 4) & 0x800u;
    if (landing) return landing_guidance(hud);
    return landing;
}
