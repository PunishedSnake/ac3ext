/*
 * ports/o134/display_packets.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/display_packets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_STATE (0x800DD9D0u)
#define K_SCREENS (0x800DD9DCu)

/* 800DBB30 */
u32 o1_colour_bars(void)
{
    
    GUEST_FRAME(frame, 88);
    const u32 description = FRAME_AT(frame, 16);
    const u32 left[] = {90, 102, 113, 129};
    const u32 colour[][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 255}};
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
        shape_gradient(description, 4, mem_r32(mem_r32(K_SCREENS) + 16));
    }
    return 0;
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

