/*
 * ports/o134/primitives.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/primitives.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

u32 o1_polyline_packet(u32 description, u32 packet, u32 orderingTable, u32 vertices)
{
    const u32 rgb = 4 * vertices, terminator = packet + 8 + 4 * vertices;
    mem_w8(packet + 3, vertices + 2); mem_w8(packet + 7, vertices == 3 ? 0x48 : 0x4C);
    mem_w32(terminator, 0x55555555u);
    const u32 command = mem_r8(packet + 7);
    mem_w8(packet + 7, mem_r8(description + rgb + 3) ? command | 2u : command & ~2u);
    const u32 red = mem_r8(description + rgb), header = mem_r32(packet);
    mem_w8(packet + 4, red);
    mem_w8(packet + 5, mem_r8(description + rgb + 1));
    mem_w8(packet + 6, mem_r8(description + rgb + 2));
    for (u32 i = 0; i < 2 * vertices; ++i) mem_w16(packet + 8 + 2 * i, mem_r16(description + 2 * i));
    mem_w32(packet, (header & 0xFF000000u) | (mem_r32(orderingTable) & 0x00FFFFFFu));
    mem_w32(orderingTable, (mem_r32(orderingTable) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    return terminator + 4;
}

/* 800D9140 */
u32 o1_polyline3(u32 description, u32 packet, u32 orderingTable)
{
    
    return o1_polyline_packet(description, packet, orderingTable, 3);
}

/* 800D9294 */
u32 o1_polyline4(u32 description, u32 packet, u32 orderingTable)
{
    
    return o1_polyline_packet(description, packet, orderingTable, 4);
}

/* 800D90E8 */
u32 o1_double_line(u32 description, u32 packet, u32 orderingTable)
{
    
    GUEST_FRAME(frame, 32);
    const u32 next = o1_line_packet(description, packet, orderingTable);
    const u32 y0 = mem_r16(description + 2), y1 = mem_r16(description + 6);
    mem_w16(description + 2, y0 + 1); mem_w16(description + 6, y1 + 1);
    return o1_line_packet(description, next, orderingTable);
}

/* 800D9230 */
u32 o1_double_polyline3(u32 description, u32 packet, u32 orderingTable)
{
    
    GUEST_FRAME(frame, 32);
    const u32 next = o1_polyline3(description, packet, orderingTable);
    const u32 y0 = mem_r16(description + 2), y2 = mem_r16(description + 10);
    mem_w16(description + 2, y0 + 1);
    const u32 y1 = mem_r16(description + 6);
    mem_w16(description + 10, y2 + 1); mem_w16(description + 6, y1 + 1);
    return o1_polyline3(description, next, orderingTable);
}

/* 800D939C */
u32 o1_double_polyline4(u32 description, u32 packet, u32 orderingTable)
{
    
    GUEST_FRAME(frame, 32);
    const u32 next = o1_polyline4(description, packet, orderingTable);
    const u32 y0 = mem_r16(description + 2), y2 = mem_r16(description + 10);
    mem_w16(description + 2, y0 + 1);
    const u32 y1 = mem_r16(description + 6);
    mem_w16(description + 10, y2 + 1); mem_w16(description + 6, y1 + 1);
    return o1_polyline4(description, next, orderingTable);
}

/* 800D9400 */
u32 o1_tile_packet(u32 description, u32 packet, u32 orderingTable)
{
    
    mem_w8(packet + 3, 3); mem_w8(packet + 7, 0x60);
    mem_w8(packet + 7, mem_r8(description + 11) ? 0x62 : 0x60);
    for (u32 i = 0; i < 3; ++i) mem_w8(packet + 4 + i, mem_r8(description + 8 + i));
    for (u32 i = 0; i < 3; ++i) mem_w16(packet + 8 + 2 * i, mem_r16(description + 2 * i));
    const u32 height = mem_r16(description + 6), header = mem_r32(packet);
    mem_w16(packet + 14, height);
    mem_w32(packet, (header & 0xFF000000u) | (mem_r32(orderingTable) & 0x00FFFFFFu));
    mem_w32(orderingTable, (mem_r32(orderingTable) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    return packet + 16;
}

/* 800D81F0 */
u32 o1_glyph_frame_begin(u32 orderingTable)
{
    
    GUEST_FRAME(frame, 32);
    const u32 scene = mem_r32(G_SCENE), prims = mem_r32(0x800DDA58u);
    mem_w32(prims + 8, mem_r32(prims + 4 * mem_r32(scene + 4)));
    const u32 tag = mem_r32(prims + 20 + 4 * mem_r32(scene + 4));
    mem_w32(prims + 28, tag);
    gpu_clear_otag_r(tag, 1);
    const u32 current = mem_r32(0x800DDA58u), selectedTag = mem_r32(current + 28);
    mem_w32(selectedTag, (mem_r32(selectedTag) & 0xFF000000u) | (mem_r32(orderingTable) & 0x00FFFFFFu));
    const u32 result = mem_r32(current + 28) & 0x00FFFFFFu;
    mem_w32(orderingTable, (mem_r32(orderingTable) & 0xFF000000u) | result);
    return result;
}

/* 800D5DB4 */
u32 o1_card_matching_slot(void)
{
    
    GUEST_FRAME(frame, 40);
    for (u32 slot = 0; slot < 3; ++slot) {
        const u32 cards = mem_r32(0x800DDA48u);
        if (!(mem_r8(mem_r32(cards + 744) + 8) & (1u << slot))) continue;
        const u32 save = mem_r32(cards + 748 + 4 * slot);
        if (libc_strcmp(save + 8, mem_r32(G_SCENE) + 2376) != 0) continue;
        const u32 current = mem_r32(mem_r32(0x800DDA48u) + 748 + 4 * slot);
        if (mem_r32(current + 4) == mem_r32(mem_r32(G_SCENE) + 2408)) return slot;
    }
    return 0xFFFFFFFFu;
}
