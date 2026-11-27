/*
 * ports/exe_e/sun_cross.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/sun_cross.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8008D678 */
u32 draw_sun_cross(u32 context)
{
    
    const u32 kSunColour = 0x00C04343u, kRayColour = 0x3A010101u;
    for (u32 channel = 21; channel < 24; ++channel) gte_ctc2(channel, 0);
    gte_mtc2(6, kSunColour); gte_mtc2(8, 1118);
    const u32 packet = mem_r32(context + 4);
    gte_op(0x780010u);
    for (u32 ray = 0; ray < 3; ++ray) {
        const u32 p = packet + 68 * ray;
        mem_w32(p, 0x10000000u | ((p + 68) & 0xFFFFFFu));
        mem_w32(p + 4, kRayColour);
    }
    mem_w32(context + 44, kSunColour);
    mem_w32(context + 48, gte_mfc2(22));
    gte_mtc2(0, 0); gte_mtc2(1, ((u32)(-32))); gte_op(0x180001u);
    for (u32 ray = 0; ray < 3; ++ray)
        for (size_t _i1 = 0; _i1 < 5; ++_i1) { const u32 offset = ((const u32[]){20u, 28u, 36u, 52u, 60u})[_i1]; mem_w32(packet + 68 * ray + offset, kRayColour); }
    mem_w32(context + 24, gte_mfc2(14));
    const s32 depth = ((s32)(gte_mfc2(19))) >> (mem_r32(context + 12) & 31u);
    const u32 focal = gte_cfc2(26);
    if (((u32)(depth)) - 31u >= 0x77D9u) return focal << 4;
    mem_w32(context + 40, wrap_div(((s32)(focal * 30u)), depth).lo);
    const u32 ot = mem_r32(context) + 4u * ((u32)(depth >> 3));
    for (u32 byte = 0; byte < 3; ++byte) {
        mem_w8(packet + 136 + byte, mem_r8(ot + byte));
        mem_w8(ot + byte, packet >> (8 * byte));
    }
    mem_w32(context + 4, packet + 204);
    if (mem_r32s(context + 40) < 8) mem_w32(context + 40, 8);
    u32 colour = mem_r32(context + 48);
    for (u32 ray = 0; ray < 3; ++ray) {
        const u32 p = packet + 68 * ray;
        mem_w32(p + 48, mem_r32(context + 24)); mem_w32(p + 16, mem_r32(context + 24));
        mem_w32(p + 44, colour); mem_w32(p + 12, colour);
        if (ray == 1) colour = mem_r32(context + 44);
    }
    const s32 radius = mem_r32s(context + 40);
    const s32 thin = (radius >> 4) ? radius >> 4 : 1;
    void point(u32 p, u32 offset, s32 dx, s32 dy) {
        mem_w16(p + offset, mem_r16(context + 24) + dx);
        mem_w16(p + offset + 2, mem_r16(context + 26) + dy);
    }
    for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 offset = ((const u32[]){8u, 40u})[_i2]; point(packet, offset, -radius, -radius); }
    for (size_t _i3 = 0; _i3 < 2; ++_i3) { const u32 offset = ((const u32[]){32u, 64u})[_i3]; point(packet, offset, radius, radius); }
    point(packet, 24, thin, -thin); point(packet, 56, -thin, thin);
    const u32 diagonal = packet + 68;
    for (size_t _i4 = 0; _i4 < 2; ++_i4) { const u32 offset = ((const u32[]){8u, 40u})[_i4]; point(diagonal, offset, radius >> 1, -(radius >> 1)); }
    for (size_t _i5 = 0; _i5 < 2; ++_i5) { const u32 offset = ((const u32[]){32u, 64u})[_i5]; point(diagonal, offset, -(radius >> 1), radius >> 1); }
    point(diagonal, 24, -thin, -thin); point(diagonal, 56, thin, thin);
    const u32 cross = packet + 136;
    for (size_t _i6 = 0; _i6 < 2; ++_i6) { const u32 offset = ((const u32[]){24u, 56u})[_i6]; mem_w16(cross + offset, mem_r16(context + 24)); }
    for (size_t _i7 = 0; _i7 < 2; ++_i7) { const u32 offset = ((const u32[]){8u, 40u})[_i7]; mem_w16(cross + offset, mem_r16(context + 24) - (radius >> 2)); }
    for (size_t _i8 = 0; _i8 < 2; ++_i8) { const u32 offset = ((const u32[]){32u, 64u})[_i8]; mem_w16(cross + offset, mem_r16(context + 24) + (radius >> 2)); }
    for (size_t _i9 = 0; _i9 < 4; ++_i9) { const u32 offset = ((const u32[]){10u, 34u, 42u, 66u})[_i9]; mem_w16(cross + offset, mem_r16(context + 26)); }
    mem_w16(cross + 26, mem_r16(context + 26) - (radius >> 2));
    const u32 result = mem_r16(context + 26) + (radius >> 2);
    mem_w16(cross + 58, result);
    return result;
}
