/*
 * ports/exe_e/night_sky.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/night_sky.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

u32 sky_mask_open(void);
void sky_mask_close(u32 run, u32 set);   /* (sky.c) */

/* 80097EB4 */
u32 draw_night_sky(u32 ot, u32 packet)
{
    
    GUEST_FRAME(frame, 40);
    const u32 context = G_SCRATCH, run = sky_mask_open();
    mem_w32(context, ot);
    const u32 world = mem_r32(G_WORLD);
    dr_rect(0x60000000u, 0xFF88FF60u, 0x00F00140u);   /* black behind it */
    for (u32 angle = 0; angle < 3; ++angle)
        mem_w16(context + 20 + 2 * angle, mem_r16(mem_r32(world + 40) + 20 + 2 * angle));
    mem_w16(context + 26, mem_r16(mem_r32(world + 40) + 36));
    sky_points(context, context + 28, 256);
    draw_sky_rings();
    sky_mask_close(run, mem_r32(mem_r32(0x800BCF90u) + 1480) & 4);
    mem_w32(mem_r32(0x800BCF90u) + 1480, 0);
    return dr_link(ot, run, packet);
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
    packet = framebuffer_blend(ot - 16380, packet, 0, AC3_MAX(1838, 4778 - cosine));
    mem_w32(context, ot);
    const u32 world = mem_r32(G_WORLD), params = mem_r32(world + 40);
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(context + 8 + 4 * axis, mem_r32(params + 4 + 4 * axis));
    mem_w16(context + 26, mem_r16(params + 36));
    const u32 run = sky_mask_open();
    dr_state(0xE1000200u);
    dr_rect(0x60000000u, 0xFF88FF60u, 0x00F00140u);
    for (u32 reg = 0; reg < 8; ++reg) gte_ctc2(reg, mem_r32(world + 76 + 4 * reg));
    draw_ring_mesh(context, phase); draw_slice_mesh(context);
    dr_state(0xE1000220u);
    sky_mask_close(run, mem_r32(mem_r32(0x800BCF90u) + 1480) & 4);
    packet = dr_link(ot, run, packet);
    mem_w32(mem_r32(0x800BCF90u) + 1480, 0);
    if (!g_draw_list) ot_skip_empty(ot - 16376, 4095);   /* (the draw list has no empty entries to step through) */
    return packet;
}
