/*
 * ports/exe_c/hud_attitude.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/hud_attitude.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_HUD_COUNTS (0x800BD074u)

#define K_HUD_PACKETS (0x800BD078u)

#define K_HUD_SECONDARY_COLOR (0x800C6D68u)

#define K_ATTITUDE_VERTICES (0x800B2C18u)

#define K_ENTITY_SLOTS (0x800BCE5Cu)

/* 80064400 */
u32 hud_attitude_if_tilted(u32 hud)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 angles = mem_r32(hud + 16);
    for (u32 axis = 0; axis < 3; ++axis)
        if (((mem_r16(angles + 2 * axis) + 2u) & 0xFFFFu) >= 5u) return hud_attitude_matrix();
    return 1;
}

/* 8006466C */
u32 hud_attitude_matrix(void)
{
    
    GUEST_FRAME(frame, 0x88);
    const u32 angles = FRAME_AT(frame, 0x70), viewMatrix = FRAME_AT(frame, 0x50);
    const u32 aircraftMatrix = FRAME_AT(frame, 0x30), withoutYaw = FRAME_AT(frame, 0x10);
    const u32 world = mem_r32(G_WORLD);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(angles + 2 * axis, mem_r16(mem_r32(world + 40) + 20 + 2 * axis));
    rot_matrix_yxz_t(angles, viewMatrix);
    const u32 slots = mem_r32(K_ENTITY_SLOTS);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(angles + 2 * axis, mem_r16(mem_r32(slots) + 24 + 2 * axis));
    rot_matrix_yxz(angles, aircraftMatrix);
    mem_w16(angles + 2, 0);
    rot_matrix_yxz(angles, withoutYaw);
    for (u32 axis = 0; axis < 3; ++axis) {
        const u32 value = axis == 2 ? 1024u : 0u;
        mem_w32(viewMatrix + 20 + 4 * axis, value);
        mem_w32(withoutYaw + 20 + 4 * axis, value);
        mem_w32(aircraftMatrix + 20 + 4 * axis, value);
    }
    set_mul_matrix(viewMatrix, aircraftMatrix);
    set_trans_matrix(aircraftMatrix);
    return hud_attitude_shape(160, 200);
}

/* 8006477C */
u32 hud_attitude_shape(s32 x, s32 y)
{
    
    GUEST_FRAME(frame, 0x50);
    const u32 screens = FRAME_AT(frame, 0x10), areas = FRAME_AT(frame, 0x28);
    set_geom_offset(x, y);
    for (u32 vertex = 0; vertex < 4; ++vertex)
        rot_trans_pers(K_ATTITUDE_VERTICES + 8 * vertex, screens + 4 * vertex, FRAME_AT(frame, 0x38), FRAME_AT(frame, 0x3C));
    set_geom_offset(160, 120);
    const  AC3_TODO(std::array) < AC3_TODO(std::array) <u32, 3>, 4> faces = {{{0, 2, 1}, {0, 1, 3}, {0, 3, 2}, {1, 2, 3}}};
    for (u32 face = 0; face < 4; ++face) {
        const __auto_type& v = faces[face];
        gte_mtc2(12, mem_r32(screens + 4 * v[0]));
        gte_mtc2(14, mem_r32(screens + 4 * v[2]));
        gte_mtc2(13, mem_r32(screens + 4 * v[1]));
        gte_op(0x1400006);
        mem_w32(areas + 4 * face, gte_mfc2(24));
    }
    u32 packet = mem_r32(K_HUD_PACKETS) + 392 + 28 * mem_r32(mem_r32(K_HUD_COUNTS) + 12);
    for (u32 face = 0; face < 4; ++face) {
        if (mem_r32s(areas + 4 * face) <= 0) continue;
        const __auto_type& v = faces[face];
        for (u32 corner = 0; corner < 3; ++corner) {
            mem_w8(packet + 4 + 8 * corner, 0);
            mem_w8(packet + 5 + 8 * corner, v[corner] == 1 ? 64 : 16);
            mem_w8(packet + 6 + 8 * corner, 0);
        }
        for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 8 + 8 * corner, mem_r32(screens + 4 * v[corner]));
        packet += 28;
        const u32 counts = mem_r32(K_HUD_COUNTS);
        mem_w32(counts + 12, mem_r32(counts + 12) + 1);
    }
    packet = mem_r32(K_HUD_PACKETS) + 2008 + 20 * mem_r32(mem_r32(K_HUD_COUNTS) + 24);
    const  AC3_TODO(std::array) < AC3_TODO(std::array) <u32, 4>, 6> edges = {{{0, 1, 0, 1}, {0, 2, 0, 2},
        {0, 3, 1, 2}, {1, 2, 0, 3}, {1, 3, 1, 3}, {2, 3, 2, 3}}};
    u32 result = 0;
    for (u32 edge = 0; edge < edges.size(); ++edge) {
        const __auto_type& e = edges[edge];
        const bool visible = mem_r32s(areas + 4 * e[2]) >= 0 || mem_r32s(areas + 4 * e[3]) >= 0;
        if (edge == 5 && !visible) result = mem_r32(areas + 12);
        if (!visible) continue;
        for (u32 endpoint = 0; endpoint < 2; ++endpoint) {
            mem_w8(packet + 4 + 8 * endpoint, 0);
            mem_w8(packet + 5 + 8 * endpoint, e[endpoint] == 1 ? 64 : 24);
            mem_w8(packet + 6 + 8 * endpoint, 0);
        }
        for (u32 endpoint = 0; endpoint < 2; ++endpoint) mem_w32(packet + 8 + 8 * endpoint, mem_r32(screens + 4 * e[endpoint]));
        const u32 counts = mem_r32(K_HUD_COUNTS);
        result = mem_r32(counts + 24) + 1;
        mem_w32(counts + 24, result);
        packet += 20;
    }
    return result;
}

/* 80064CB4 */
u32 hud_horizontal_marks(void)
{
    
    u32 packet = mem_r32(K_HUD_PACKETS) + 984 + 16 * mem_r32(mem_r32(K_HUD_COUNTS) + 20);
    const u32 colour[3] = {((u32)(mem_r8(K_HUD_SECONDARY_COLOR) >> 1)),
        ((u32)(mem_r8(K_HUD_SECONDARY_COLOR + 1) >> 1)), ((u32)(mem_r8(K_HUD_SECONDARY_COLOR + 2) >> 1))};
    const  AC3_TODO(std::array) < AC3_TODO(std::array) <u32, 2>, 3> positions = {{{0, 60}, {260, 290}, {314, 320}}};
    u32 count = 0;
    for (size_t _i1 = 0; _i1 < AC3_COUNT(positions); ++_i1) { __auto_type ends = (positions)[_i1]; 
        for (u32 component = 0; component < 3; ++component) mem_w8(packet + 4 + component, colour[component]);
        const u32 counts = mem_r32(K_HUD_COUNTS);
        mem_w16(packet + 8, ends[0]); mem_w16(packet + 12, ends[1]);
        mem_w16(packet + 14, 120); mem_w16(packet + 10, 120);
        count = mem_r32(counts + 20) + 1;
        mem_w32(counts + 20, count);
        packet += 16;
     }
    return count;
}
