/*
 * ports/o2_b/foreground.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/foreground.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

static void link(u32 packet, u32 ot)
{
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0xFFFFFFu));
}

static void offset_packet(u32 packet, s32 x, s32 y)
{
    mem_w32(packet + 8, 0);
    mem_w32(packet + 4, 0xE5000000u | ((u32)(x)) | (((u32)(y)) << 11));
}

/* 800E67AC */
void o2_foreground_draw(void)
{
    
    GUEST_FRAME(frame, 40);
    view_update(mem_r32(mem_r32(G_WORLD) + 40));
    u32 camera = mem_r32(G_WORLD);
    transpose_matrix(camera + 44, camera + 76);
    const u32 buffer = mem_r32(mem_r32(G_SCENE) + 4);
    const u32 display = mem_r32(mem_r32(0x800BCE58u) + 4116 * buffer);
    camera = mem_r32(G_WORLD);
    const u32 packet = mem_r32(camera + 20);
    const s32 x = mem_r16s(display + 8), y = mem_r16s(display + 10);
    const s32 centreX = x + (mem_r16s(display + 4) >> 1), centreY = y + (mem_r16s(display + 6) >> 1);
    mem_w32(camera + 20, packet + 12);
    mem_w16(camera + 660, x); mem_w16(camera + 662, y);
    mem_w16(camera + 664, centreX); mem_w16(camera + 666, centreY);
    offset_packet(packet, mem_r16s(camera + 660), mem_r16s(camera + 662));
    link(packet, mem_r32(camera + 16) + 4);
    const u32 next = draw_model_pass(camera + 580, mem_r32(camera + 16) + 4, mem_r32(camera + 20), ((u32)(centreX)));
    camera = mem_r32(G_WORLD);
    mem_w32(camera + 20, next + 12);
    offset_packet(next, mem_r16s(camera + 664), mem_r16s(camera + 666));
    link(next, mem_r32(camera + 16) + 0x3FFC);
}
