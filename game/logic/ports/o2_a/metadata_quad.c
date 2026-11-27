/*
 * ports/o2_a/metadata_quad.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/metadata_quad.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_DIALOG (0x80112DDCu)

#define K_TOP_LEFT (8)
#define K_TOP_RIGHT (16)
#define K_BOTTOM_LEFT (24)
#define K_BOTTOM_RIGHT (32)

#define K_RECT_WIDTH (4)
#define K_RECT_HEIGHT (6)

/* 800D1588 */
u32 o2_metadata_quad(u32 x, u32 y, u32 rectangle, u32 blend, u32 packet)
{
    
    mem_w8(packet + 3, 9); mem_w8(packet + 7, 0x2E);
    mem_w16(packet + K_TOP_LEFT, x); mem_w16(packet + K_TOP_LEFT + 2, y);
    const u32 width = mem_r16(rectangle + K_RECT_WIDTH);
    mem_w16(packet + K_BOTTOM_LEFT, x); mem_w16(packet + K_TOP_RIGHT + 2, y);
    mem_w16(packet + K_TOP_RIGHT, x - 1 + width);
    mem_w16(packet + K_BOTTOM_LEFT + 2, y - 1 + mem_r16(rectangle + K_RECT_HEIGHT));
    mem_w16(packet + K_BOTTOM_RIGHT, x - 1 + mem_r16(rectangle + K_RECT_WIDTH));
    mem_w16(packet + K_BOTTOM_RIGHT + 2, y - 1 + mem_r16(rectangle + K_RECT_HEIGHT));
    u32 texture_u(bool right) {
        const s32 base = (mem_r16s(rectangle) % 64) * 4;
        return ((u32)(base)) + (right ? mem_r8(rectangle + K_RECT_WIDTH) - 1u : 0u);
    }
    u32 texture_v(bool bottom) {
        const s32 base = mem_r16s(rectangle + 2) % 256;
        return ((u32)(base)) + (bottom ? mem_r8(rectangle + K_RECT_HEIGHT) - 1u : 0u);
    }
    for (u32 vertex = 0; vertex < 3; ++vertex) {
        mem_w8(packet + 12 + 8 * vertex, texture_u(vertex == 1));
        mem_w8(packet + 13 + 8 * vertex, texture_v(vertex == 2));
    }
    mem_w8(packet + 36, texture_u(true));
    const u32 lastV = texture_v(true);
    mem_w8(packet + 4, 128); mem_w8(packet + 5, 128); mem_w8(packet + 6, 128);
    mem_w8(packet + 37, lastV);
    const u32 textureY = mem_r16(rectangle + 2), textureX = mem_r16(rectangle);
    mem_w16(packet + 14, 0x55A);
    mem_w16(packet + 22, ((blend & 3) << 5) | ((textureY & 0x100) >> 4)
        | ((textureX & 0x3FF) >> 6) | ((textureY & 0x200) << 2));
    const u32 menu = mem_r32(K_MENU), table = mem_r32(menu + 8);
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(table + 4) & 0x00FFFFFFu));
    const u32 slot = mem_r32(menu + 8) + 4;
    mem_w32(slot, (mem_r32(slot) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    return packet + 40;
}

/* 800D47DC */
void o2_metadata_icon_pair(u32 inheritedOffset)
{
    
    GUEST_FRAME(frame, 48);
    const u32 dialog = mem_r32(K_DIALOG), preset = dialog + 136;
    const u32 choice = mem_r8(preset + 3);
    u32 offset = choice >= 1 && choice <= 5 ? inheritedOffset : 0;
    if (choice == 0 || choice == 6 || choice == 8) offset = mem_r8(dialog + 160);
    const u32 kIconRects = 0x8010A880u;
    const u32 current = mem_r32(K_DIALOG);
    const u32 blend = ((mem_r8(current + 30) & 31) == 4) ? 2 : 1;
    const u32 packet = mem_r32(current + 8);
    mem_w32(FRAME_AT(frame, 16), packet);
    const u32 next = o2_metadata_quad(40, 335, kIconRects + 8 * (mem_r8(preset + 3) + offset), blend, packet);
    mem_w32(mem_r32(K_DIALOG) + 8, next);
    mem_w32(FRAME_AT(frame, 16), next);
    const u32 last = o2_metadata_quad(122, 335, kIconRects + 8 * (mem_r8(preset + 3) + 1 - offset), blend, next);
    mem_w32(mem_r32(K_DIALOG) + 8, last);
}
