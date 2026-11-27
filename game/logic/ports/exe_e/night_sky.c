/*
 * ports/exe_e/night_sky.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/night_sky.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80097EB4 */
u32 draw_night_sky(u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 40);
    const u32 first = packet + 8, context = G_SCRATCH;
    mem_w32(context, ot); mem_w32(context + 4, first);
    mem_w32(first, 0x03000000u | ((packet + 24) & 0xFFFFFFu));
    mem_w32(first + 8, 0xFF88FF60u); mem_w32(first + 12, 0x00F00140u);
    const u32 world = mem_r32(G_WORLD);
    mem_w32(first + 4, 0x60000000u); mem_w32(context + 4, packet + 24);
    for (u32 angle = 0; angle < 3; ++angle)
        mem_w16(context + 20 + 2 * angle, mem_r16(mem_r32(world + 40) + 20 + 2 * angle));
    mem_w16(context + 26, mem_r16(mem_r32(world + 40) + 36));
    sky_points(context, context + 28, 256);
    draw_sky_rings();
    const u32 restore = (mem_r32(mem_r32(0x800BCF90u) + 1480) & 4) ? 1u : 0u;
    u32 last = packet;
    if (mem_r32(context + 4) == first) {
        mem_w32(packet, 0x01000000u); mem_w32(packet + 4, 0xE6000000u | restore);
    } else {
        mem_w32(packet, 0x01000000u | (first & 0xFFFFFFu)); mem_w32(packet + 4, 0xE6000001u);
        last = mem_r32(context + 4);
        mem_w32(last, 0x01000000u); mem_w32(last + 4, 0xE6000000u | restore);
    }
    for (u32 byte = 0; byte < 3; ++byte) {
        mem_w8(last + byte, mem_r8(ot + byte)); mem_w8(ot + byte, packet >> (8 * byte));
    }
    mem_w32(mem_r32(0x800BCF90u) + 1480, 0);
    return last + 8;
}

/* 80098044 */
u32 draw_warp_sky(u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 48);
    const u32 phase = mem_r32(mem_r32(G_SCENE) + 40), context = G_SCRATCH;
    s32 progress = wrap_mul(((s32)(phase)), 7680) / 450 % 7680;
    if (progress >= 2049) progress = 2048;
    s32 cosine = mem_r16s(0x800B7106u + 4 * (((u32)(progress)) & 4095));
    if (cosine < 0) cosine = -cosine;
    const u32 base = framebuffer_blend(ot - 16380, packet, 0, AC3_MAX(1838, 4778 - cosine));
    mem_w32(context, ot); mem_w32(context + 4, base + 8);
    const u32 world = mem_r32(G_WORLD), params = mem_r32(world + 40);
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(context + 8 + 4 * axis, mem_r32(params + 4 + 4 * axis));
    mem_w16(context + 26, mem_r16(params + 36));
    mem_w32(base + 8, 0x01000000u | ((base + 16) & 0xFFFFFFu)); mem_w32(base + 12, 0xE1000200u);
    mem_w32(base + 16, 0x04000000u | ((base + 32) & 0xFFFFFFu)); mem_w32(base + 20, 0x60000000u);
    mem_w32(base + 24, 0xFF88FF60u); mem_w32(base + 28, 0x00F00140u);
    mem_w32(context + 4, base + 32);
    for (u32 reg = 0; reg < 8; ++reg) gte_ctc2(reg, mem_r32(world + 76 + 4 * reg));
    draw_ring_mesh(context, phase); draw_slice_mesh(context);
    const u32 restore = (mem_r32(mem_r32(0x800BCF90u) + 1480) & 4) ? 1u : 0u;
    u32 last = base;
    if (mem_r32(context + 4) == base + 8) {
        mem_w32(base, 0x01000000u); mem_w32(base + 4, 0xE6000000u | restore);
    } else {
        mem_w32(base, 0x01000000u | ((base + 8) & 0xFFFFFFu)); mem_w32(base + 4, 0xE6000001u);
        const u32 mode = mem_r32(context + 4);
        mem_w32(mode, 0x01000000u | ((mode + 8) & 0xFFFFFFu)); mem_w32(mode + 4, 0xE1000220u);
        last = mode + 8; mem_w32(last, 0x01000000u); mem_w32(last + 4, 0xE6000000u | restore);
    }
    for (u32 byte = 0; byte < 3; ++byte) {
        mem_w8(last + byte, mem_r8(ot + byte)); mem_w8(ot + byte, base >> (8 * byte));
    }
    mem_w32(mem_r32(0x800BCF90u) + 1480, 0);
    ot_skip_empty(ot - 16376, 4095);
    return last + 8;
}
