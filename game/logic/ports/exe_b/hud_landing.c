/*
 * ports/exe_b/hud_landing.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/hud_landing.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#include "logic/ports/exe_b/hud_packets.h"

/* uses the lock-on HUD packet helpers (hud_packets.h) */

static u32 landing_line(Point a, Point b, u32 rgb)
{
    return line(K_LANDING_BLOCKS, K_LANDING_PRIMS, 12, 0xC00, a, b, rgb);
}

static u32 landing_polyline(u32 a, u32 b, u32 c, u32 green)
{
    const u32 counts = mem_r32(K_LANDING_BLOCKS);
    const u32 packet = mem_r32(K_LANDING_PRIMS) + 24 * mem_r32(counts + 8);
    color(packet, green << 8);
    mem_w32(packet + 8, a); mem_w32(packet + 12, b); mem_w32(packet + 16, c);
    const u32 count = mem_r32(counts + 8) + 1;
    mem_w32(counts + 8, count);
    return count;
}

/* 80042BF4 */
u32 landing_draw_begin(void)
{
    
    const u32 counts = mem_r32(K_LANDING_BLOCKS);
    for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 offset = ((const u32[]){16u, 12u, 8u})[_i1]; mem_w32(counts + offset, 0); }
    const u32 packet = mem_r32(counts + 4 * mem_r32(mem_r32(G_SCENE) + 4));
    mem_w32(K_LANDING_PRIMS, packet);
    return packet;
}

/* 80042C2C */
u32 landing_draw_link(void)
{
    
    const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
    typedef struct Pool {
    u32 count, start, stride;
} Pool;
    u32 result = 0;
    for (size_t _i2 = 0; _i2 < 3; ++_i2) { const Pool pool = ((const Pool[]){(Pool){8, 0, 24}, {12, 0xC00, 16}, {16, 0x1400, 20}})[_i2]; 
        const u32 counts = mem_r32(K_LANDING_BLOCKS);
        result = mem_r32(counts + pool.count);
        if (((s32)(result)) <= 0) continue;
        const u32 packets = mem_r32(K_LANDING_PRIMS);
        for (s32 i = 0; i < mem_r32s(counts + pool.count); ++i)
            ot_link(ot, packets + pool.start + pool.stride * ((u32)(i)));
        result = 0;
     }
    return result;
}

/* 80043E0C */
u32 landing_draw_chevron(u32 a, u32 b, u32 c, u32 shade)
{
    
    const u32 green = ((mem_r32(mem_r32(G_WORLD) + 12) + shade) & 15u) << 4;
    return landing_polyline(a, b, c, green);
}

/* 80043E74 */
u32 landing_draw_rectangle(u32 a, u32 b, u32 c, u32 d)
{
    
    landing_polyline(a, b, d, 255);
    return landing_polyline(a, c, d, 255);
}

/* 80043EFC */
u32 landing_draw_arrow(u32 kind, s32 x, s32 y)
{
    
    const u32 kArrows = 0x800B14F8u;
    const u32 shape = kArrows + 8 * kind, counts = mem_r32(K_LANDING_BLOCKS);
    const u32 packet = mem_r32(K_LANDING_PRIMS) + 0x1400 + 20 * mem_r32(counts + 16);
    point(packet, 8, (Point){x, y});
    point(packet, 12, (Point){x + mem_r8s(shape), y + mem_r8s(shape + 1)});
    point(packet, 16, (Point){x + mem_r8s(shape + 2), y + mem_r8s(shape + 3)});
    mem_w32(counts + 16, mem_r32(counts + 16) + 1);
    return landing_line((Point){x + mem_r8s(shape + 4), y + mem_r8s(shape + 5)}, (Point){x + mem_r8s(shape + 6), y + mem_r8s(shape + 7)}, 0x00FF00);
}

/* 80043BF0 */
u32 landing_draw_none(u32 previous)
{
    
    return previous;
}

/* 80043BF8 */
u32 landing_draw_attitude(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 player = slot(0);
    const s32 roll = mem_r16s(player + 28);
    if (roll >= 456) { landing_draw_arrow(2, 80, 120); landing_draw_arrow(3, 240, 120); }
    if (roll < -455) { landing_draw_arrow(3, 80, 120); landing_draw_arrow(2, 240, 120); }
    const u32 rawPitch = 1820u - mem_r16(player + 24);
    const s32 pitch = ((s16)(rawPitch));
    if (pitch >= 228) landing_draw_arrow(2, 160, 60);
    if (pitch < -227) landing_draw_arrow(3, 160, 180);
    const s32 offset = mem_r16s(0x800104ACu + 2 * ((-pitch) & 0x3FFF)) >> 8;
    const bool level = ((rawPitch + 227u) & 0xFFFFu) < 455;
    landing_line((Point){140, 120 + offset}, (Point){180, 120 + offset}, level ? 0x008000 : 0x000080);
    landing_line((Point){140, 120}, (Point){180, 120}, 0x004000);
    landing_line((Point){140, 115}, (Point){180, 115}, 0x002000);
    return landing_line((Point){140, 125}, (Point){180, 125}, 0x002000);
}

/* 8004357C */
u32 landing_prompts_carrier(u32 hud)
{
    
    GUEST_FRAME(frame, 32);
    const u32 guidance = mem_r32(hud + 56), player = slot(0);
    if (player_mode() & 0x80u) return 0;
    
    u32 tick(void) { return mem_r32(mem_r32(G_WORLD) + 12) & 127u; }
    if (mem_r32s(guidance + 24) >= 8193) {
        const u32 heading = (mem_r16(player + 26) + ((u32)(ratan2(mem_r32s(guidance + 28) >> 12, -mem_r32s(guidance + 36) >> 12)))) & 0x3FFFu;
        const s32 error = ((s16)(heading >= 0x2000 ? heading | 0xC000u : heading));
        if (error >= 257) {
            if (error >= 1025 && tick() == 0) hud_message(13);
            landing_draw_arrow(0, 80, 120);
        } else if (error < -256) {
            if (error < -1024 && tick() == 0) hud_message(12);
            landing_draw_arrow(1, 240, 120);
        }
        if (mem_r32s(guidance + 32) > 0 && mem_r16s(player + 24) < 0) {
            if (mem_r16s(player + 24) < -2048 && tick() == 64) hud_message(10);
            landing_draw_arrow(2, 160, 60);
        }
        if (mem_r32s(guidance + 32) < -1 && mem_r16s(player + 24) > 0) {
            if (mem_r16s(player + 24) >= 2049 && tick() == 64) hud_message(11);
            landing_draw_arrow(3, 160, 180);
        }
    }
    const s32 lateral = AC3_CLAMP(-(mem_r32s(guidance + 28) >> 12) / 50, -64, 64);
    const s32 vertical = AC3_CLAMP(-(mem_r32s(guidance + 32) >> 12) / 80, -64, 64);
    const s32 range = AC3_CLAMP(-(mem_r32s(guidance + 36) >> 12) / 150, -24, 24);
    landing_line((Point){160 + lateral, 156}, (Point){160 + lateral, 204}, lateral ? 0x00FF00 : 0xFF0000);
    landing_line((Point){136, 180 + vertical}, (Point){184, 180 + vertical}, vertical ? 0x00FF00 : 0xFF0000);
    const u32 rangeColor = range ? 0x00FF00 : 0xFF0000;
    const Point diamond[] = {{160, 156 - range}, {184 + range, 180}, {160, 204 + range}, {136 - range, 180}};
    for (u32 i = 0; i < 4; ++i) landing_line(diamond[i], diamond[(i + 1) & 3], rangeColor);
    const Point reference[] = {{160, 156}, {184, 180}, {160, 204}, {136, 180}};
    for (u32 i = 0; i < 4; ++i) landing_line(reference[i], reference[(i + 1) & 3], rangeColor);
    return 0;
}

/* 80042D98 */
u32 landing_prompts_runway(u32 hud)
{
    
    GUEST_FRAME(frame, 0xA8);
    mem_w32(FRAME_AT(frame, 0xA8), hud);
    const u32 guidance = mem_r32(hud + 56), player = slot(0);
    const u32 vector = FRAME_AT(frame, 0x48), local = FRAME_AT(frame, 0x58), matrix = FRAME_AT(frame, 0x10);
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(vector + 4 * axis, ((u32)((mem_r32s(guidance + 4 * axis) - mem_r32s(view + 4 + 4 * axis)) >> 12)));
    const u32 shift = mem_r16s(mem_r32(G_SCENE) + 908) == 25 ? 3u : 8u;
    mem_w32(vector, mem_r32(vector) + ((u32)(rsin(mem_r16s(guidance + 18)) >> shift)));
    mem_w32(vector + 8, mem_r32(vector + 8) + ((u32)(rcos(mem_r16s(guidance + 18)) >> shift)));
    apply_matrix_lv(mem_r32(G_WORLD) + 76, vector, local);
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(matrix + 20 + 4 * axis, mem_r32(local + 4 * axis));
    rot_matrix_yxz(guidance + 16, matrix);
    set_mul_matrix(mem_r32(G_WORLD) + 76, matrix);
    set_trans_matrix(matrix);
    const u32 vertex = FRAME_AT(frame, 0x30), projected = FRAME_AT(frame, 0x38), depth = FRAME_AT(frame, 0x70), flags = FRAME_AT(frame, 0x74);
    for (u32 side = 0; side < 3; ++side) {
        for (u32 row = 0; row < 16; ++row) {
            bool visible = true;
            const u32 vertices = side == 2 ? 4u : 3u;
            for (u32 corner = 0; corner < vertices; ++corner) {
                const u32 xTable = side == 0 ? 0x800B14C8u : side == 1 ? 0x800B14D0u : 0x800B14E8u;
                const u32 yTable = side == 2 ? 0x800B14F0u : 0x800B14D8u;
                mem_w16(vertex, mem_r16(xTable + 2 * corner));
                mem_w16(vertex + 2, mem_r16(yTable + 2 * corner) - 8 * row * row);
                mem_w16(vertex + 4, (side == 2 ? 0u : mem_r16(0x800B14E0u + 2 * corner)) - 1024 * row);
                rot_trans_pers(vertex, projected + 4 * corner, depth, flags);
                if (mem_r32s(flags) < 0) { visible = false; break; }
            }
            if (!visible) continue;
            if (side == 2) landing_draw_rectangle(mem_r32(projected), mem_r32(projected + 4), mem_r32(projected + 8), mem_r32(projected + 12));
            else landing_draw_chevron(mem_r32(projected), mem_r32(projected + 4), mem_r32(projected + 8), row);
        }
    }
    const u32 angles = FRAME_AT(frame, 0x68);
    mem_w32(angles, mem_r32(guidance + 16)); mem_w32(angles + 4, mem_r32(guidance + 20));
    mem_w16(angles + 2, 0x4000u - mem_r16(angles + 2));
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(vector + 4 * axis, ((u32)((mem_r32s(player + 8 + 4 * axis) - mem_r32s(guidance + 4 * axis)) >> 12)));
    rot_matrix_yxz(angles, matrix);
    apply_matrix_lv(matrix, vector, local);
    
    u32 tick(void) { return mem_r32(mem_r32(G_WORLD) + 12) & 127u; }
    const u32 heading = (2u * ((u32)(ratan2(mem_r32s(guidance + 28) >> 12, -mem_r32s(guidance + 36) >> 12)))
                        + mem_r16(guidance + 46)) & 0x3FFFu;
    if (heading - 513u < 0x1DFFu) {
        if (heading >= 2049 && tick() == 0) hud_message(13);
        landing_draw_arrow(0, 80, 120);
    } else if (heading - 0x2000u < 0x1E00u) {
        if (heading < 14336 && tick() == 0) hud_message(12);
        landing_draw_arrow(1, 240, 120);
    }
    if (mem_r32(guidance + 52) == 1) {
        if (tick() == 0) hud_message(3);
    } else {
        const s32 error = ((s16)(mem_r16(player + 24) - ((u32)(ratan2(mem_r32s(guidance + 32) >> 12, -mem_r32s(guidance + 36) >> 12)))));
        const s32 distance = mem_r32s(guidance + 24);
        if (error >= 513 && distance >= 2049 && distance < 16384) {
            if (mem_r32s(guidance + 36) < 0 && error >= 2049 && tick() == 64) hud_message(11);
            landing_draw_arrow(3, 160, 180);
        } else if (mem_r32s(hud + 48) <= 0xFFFFF || error < -512) {
            if (tick() == 64) hud_message(10);
            landing_draw_arrow(2, 160, 60);
        }
    }
    const s32 lateral = AC3_CLAMP(-mem_r32s(local) / 100, -64, 64);
    const s32 vertical = AC3_CLAMP((-mem_r32s(local + 4) - 70) / 100, -64, 64);
    landing_line((Point){160 + lateral, 100}, (Point){160 + lateral, 140}, 0x00FF00);
    landing_line((Point){140, 120 + vertical}, (Point){180, 120 + vertical}, 0x00FF00);
    landing_line((Point){160, 100}, (Point){160, 140}, 0x004000);
    return landing_line((Point){140, 120}, (Point){180, 120}, 0x004000);
}

/* 80042B20 */
u32 landing_guidance(u32 hud)
{
    
    GUEST_FRAME(frame, 32);
    const u32 entry = 0x800B1FC4u + 4 * mem_r32(0x800BCEA8u);
    landing_draw_begin();
    if (!(player_mode() & 0x240u)) {
        const u32 kind = mem_r8(entry);
        if (kind < 2) landing_prompts_runway(hud);
        else if (kind - 2u < 2) landing_prompts_carrier(hud);
        else if (kind == 5 || kind == 6) landing_draw_none(1);
        else if (kind == 4) landing_draw_attitude();
    }
    return landing_draw_link();
}
