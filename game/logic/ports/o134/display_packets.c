/*
 * ports/o134/display_packets.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/display_packets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800DD9D0u)
#define K_SCREENS (0x800DD9DCu)

u32 o1_gouraud_packet(u32 description, u32 packet, u32 table, u32 vertices)
{
    const u32 command = vertices == 4 ? 0x38 : 0x30, words = 2 * vertices;
    mem_w8(packet + 3, words); mem_w8(packet + 7, command);
    mem_w8(packet + 7, mem_r8(description + 19) ? command | 2u : command);
    for (u32 vertex = 0; vertex < vertices; ++vertex)
        for (u32 channel = 0; channel < 3; ++channel)
            mem_w8(packet + 4 + 8 * vertex + channel, mem_r8(description + 16 + 4 * vertex + channel));
    for (u32 vertex = 0; vertex < vertices; ++vertex) {
        mem_w16(packet + 8 + 8 * vertex, mem_r16(description + 4 * vertex));
        mem_w16(packet + 10 + 8 * vertex, mem_r16(description + 4 * vertex + 2));
    }
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(table) & 0xFFFFFFu));
    mem_w32(table, (mem_r32(table) & 0xFF000000u) | (packet & 0xFFFFFFu));
    return packet + 4 + 8 * vertices;
}

/* 800D94C4 */
u32 o1_gouraud_quad(u32 description, u32 packet, u32 table)
{
    
    return o1_gouraud_packet(description, packet, table, 4);
}

/* 800D9624 */
u32 o1_gouraud_triangle(u32 description, u32 packet, u32 table)
{
    
    return o1_gouraud_packet(description, packet, table, 3);
}

/* 800D9748 */
u32 o1_textured_quad(u32 description, u32 packet, u32 table)
{
    
    mem_w8(packet + 3, 9); mem_w8(packet + 7, 0x2C);
    mem_w8(packet + 7, mem_r8(description + 19) ? 0x2E : 0x2C);
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, mem_r8(description + 16 + channel));
    for (u32 vertex = 0; vertex < 4; ++vertex) {
        mem_w16(packet + 8 + 8 * vertex, mem_r16(description + 4 * vertex));
        mem_w16(packet + 10 + 8 * vertex, mem_r16(description + 4 * vertex + 2));
    }
    u32 u(void) { return ((u32)(mem_r16s(description + 32) % 64)) * 4; }
    u32 v(void) { return ((u32)(mem_r16s(description + 34) % 256)); }
    mem_w8(packet + 12, u()); mem_w8(packet + 13, v());
    mem_w8(packet + 20, u() + mem_r8(description + 36)); mem_w8(packet + 21, v());
    mem_w8(packet + 28, u()); mem_w8(packet + 29, v() + mem_r8(description + 38));
    mem_w8(packet + 36, u() + mem_r8(description + 36)); mem_w8(packet + 37, v() + mem_r8(description + 38));
    const u32 y = mem_r16(description + 34), x = mem_r16(description + 32);
    const u32 page = ((mem_r8(description + 23) & 3u) << 5) | ((y & 256u) >> 4)
                   | ((x & 1023u) >> 6) | ((y & 512u) << 2);
    mem_w16(packet + 22, page);
    const u32 paletteY = mem_r16(description + 42), paletteX = mem_r16(description + 40);
    mem_w16(packet + 14, (paletteY << 6) | ((paletteX >> 4) & 63u));
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(table) & 0xFFFFFFu));
    mem_w32(table, (mem_r32(table) & 0xFF000000u) | (packet & 0xFFFFFFu));
    return packet + 40;
}

/* 800DBB30 */
u32 o1_colour_bars(void)
{
    
    GUEST_FRAME(frame, 88);
    const u32 description = FRAME_AT(frame, 16);
    const u32 left[] = {90, 102, 113, 129};
    const u32 colour[][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 255}};
    u32 next = 0;
    for (u32 bar = 0; bar < 4; ++bar) {
        for (u32 vertex = 0; vertex < 4; ++vertex) {
            mem_w16(description + 4 * vertex, left[bar] + (vertex & 1u ? 5 : 0));
            mem_w16(description + 4 * vertex + 2, vertex < 2 ? 213 : 381);
        }
        if (!bar) {
            mem_w8(description + 19, 0);
            for (u32 channel = 0; channel < 3; ++channel) {
                mem_w8(description + 16 + channel, 0); mem_w8(description + 20 + channel, 0);
            }
        }
        for (u32 channel = 0; channel < 3; ++channel) {
            mem_w8(description + 24 + channel, colour[bar][channel]);
            mem_w8(description + 28 + channel, colour[bar][channel]);
        }
        next = o1_gouraud_quad(description, mem_r32(mem_r32(K_STATE) + 8), mem_r32(mem_r32(K_SCREENS) + 16));
        mem_w32(mem_r32(K_STATE) + 8, next);
    }
    return next;
}

/* 800CFA94 */
u32 o1_display_position_choice(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & 16u) {
        const u32 state = mem_r32(K_STATE), display = mem_r32(0x800BCE48u);
        mem_w16(state + 76, 5); mem_w16(state + 78, 0);
        mem_w16(state + 220, mem_r16(display + 8)); mem_w16(state + 222, mem_r16(display + 12)); sound_play(89);
    } else if (buttons & 32u) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + 76, 4); mem_w16(state + 78, 0); sound_play(59);
    }
    return o1_colour_bars();
}

/* 800DBD20 */
u32 o1_pilot_name(u32 x, u32 y, u32 slot)
{
    
    GUEST_FRAME(frame, 56);
    t1_prim_mode(4); o1_text_style(2); o1_text_fold_set(1, 30, 40);
    o1_text_fold_position(t1_fade_value(15)); o1_text_rgb_set(128, 128, 128);
    o1_text_origin_set(((u32)(((s16)(x)))), ((u32)(((s16)(y)))));
    t1_printf(o1_save_name_address(slot), 0, 0, 0);
    if (!(mem_r32(mem_r32(K_SCREENS) + 84) & 4u)) return 0;
    const u32 description = FRAME_AT(frame, 16), pen = FRAME_AT(frame, 32);
    mem_w8(description + 11, 0);
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(description + 8 + channel, 40);
    o1_text_origin_get(pen, pen + 2);
    const u32 px = mem_r16(pen), py = mem_r16(pen + 2);
    const u32 segments[][4] = {{px, py, px + 8, py}, {px, py + 9, px + 8, py + 9},
        {px, py + 18, px + 8, py + 18}, {px, py, px, py + 18},
        {px + 4, py, px + 4, py + 18}, {px + 8, py, px + 8, py + 18}};
    u32 next = 0;
    for (size_t _i1 = 0; _i1 < AC3_COUNT(segments); ++_i1) { __auto_type segment = (segments)[_i1]; 
        for (u32 coordinate = 0; coordinate < 4; ++coordinate) mem_w16(description + 2 * coordinate, segment[coordinate]);
        next = o1_double_line(description, mem_r32(mem_r32(K_STATE) + 8), mem_r32(mem_r32(K_SCREENS) + 16));
        mem_w32(mem_r32(K_STATE) + 8, next);
     }
    return next;
}

/* 800DBFE4 */
u32 o1_new_pilot_draw(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 screens = mem_r32(K_SCREENS);
    if (!(mem_r32(screens + 84) & 1u)) return 0;
    return o1_pilot_name(((u32)(mem_r16s(screens + 80))), ((u32)(mem_r16s(screens + 82))), 0);
}
