/*
 * ports/exe_e/sky_copy.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/sky_copy.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 800943A8 */
u32 sky_copy_strips(u32 ot, u32 packet, u32 area, u32 offset)
{
    
    if (false /* PC setting */) return packet;
    GUEST_FRAME(frame, 16);
    const u32 world = mem_r32(G_WORLD);
    const u32 buckets = mem_r32(world + 648);
    {   /* (the renderer takes the near ground's palettes of all bands at once: gpu_hooks.c) */
        void display_fog_bands(uint32_t base, const int16_t *slots);
        int16_t slots[16];
        for (u32 i = 0; i < 16; ++i) slots[i] = (int16_t)mem_r16s(buckets + 2 * i);
        display_fog_bands(ot, slots);
    }
    const u32 restore_mask = 0xE6000000u | ((mem_r32(mem_r32(0x800BCF90u) + 1480) & 4u) ? 1u : 0u);
    for (u32 i = 0; i < 16; ++i) {
        const u32 bucket = ot + 4u * ((u32)(mem_r16s(buckets + 2 * i)));
        const u32 run = gr_pos();
        dr_state(0xE6000000u);
        if (i & 1u) {
            const u32 x = 32 * (i & 6u), y = (32 * (i & 8u) + 240) << 16;
            for (u32 part = 0; part < 4; ++part)
                dr_copy((x + 16 * part) | y, 0x01000140u + (part << 20), 0x00100010u);
        } else dr_copy((8 * (i & 6u) + 320) | ((8 * (i & 8u) + 384) << 16), 0x01000140u, 0x00400010u);
        dr_state(restore_mask);
        packet = dr_link(bucket, run, packet);
    }
    const u32 run = gr_pos();
    dr_state(0xE3040140u);
    dr_state(0xE404FD4Fu);
    dr_state(0xE5080140u);
    const u32 colour = mem_r32(mem_r32(mem_r32(G_WORLD) + 580) + 8);
    dr_state(0xE6000001u);
    dr_rect((colour & 0xFFFFFFu) | 0x60000000u, 0, 0x00400010u);
    dr_state(restore_mask);
    const s32 x = mem_r16s(area), y = mem_r16s(area + 2);
    dr_state(0xE3000000u | (((u32)(x)) & 1023u) | ((((u32)(y)) & 1023u) << 10));
    const u32 right = ((u32)(x + mem_r16s(area + 4) - 1)) & 1023u;
    const u32 bottom = ((u32)(y + mem_r16s(area + 6) - 1)) & 1023u;
    dr_state(0xE4000000u | right | (bottom << 10));
    const u32 draw_offset = mem_r32(offset);
    dr_state(0xE5000000u | (draw_offset & 0x7FFu) | ((draw_offset >> 5) & 0x3FF800u));
    return dr_link(ot + 4u * ((u32)(mem_r16s(buckets + 32))), run, packet);
}
