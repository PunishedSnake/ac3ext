/*
 * ports/exe_c/movie_border.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/movie_border.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_NOISE (0x800C78F0u)
#define K_SHAPES (0x800C7990u)

#define K_BRIGHT (0x3AFFFFFFu)
#define K_DARK (0x00030303u)
#define K_CAP_COLOR (0x3A030303u)

static u32 xy(s32 x, s32 y)
{ return (((u32)(y)) << 16) | ((u32)(x)); }

/* 8005A2C4 */
u32 movie_draw_border(u32 packet, u32 head)
{
    
    GUEST_FRAME(frame, 0x178);
    const u32 patterns = FRAME_AT(frame, 0x10), widths = FRAME_AT(frame, 0xA8);
    for (u32 offset = 0; offset < 152; offset += 4)
        mem_w32(patterns + offset, mem_r32(0x80024420u + offset));
    if (mem_r32s(mem_r32(G_SCENE) + 36) % 80 == 79) {
        for (u32 edge = 0; edge < 4; ++edge) {
            mem_w32(FRAME_AT(frame, 0x14C), 4 * edge);
            for (u32 point = 0; point < 38; ++point) {
                mem_w8(K_NOISE + 38 * edge + point, ((u32)(8 * lib_rand() / 32767)));
                mem_w32(K_SHAPES + 4 * edge, ((u32)(4 * lib_rand() / 32767)));
            }
        }
    }
    const s32 phase = (mem_r32s(mem_r32(G_SCENE) + 36) % 80) / 8;
    for (u32 edge = 0; edge < 4; ++edge) {
        for (u32 point = 0; point < 38; ++point) {
            const u32 index = 38 * edge + point;
            const u32 shape = mem_r32(K_SHAPES + 4 * edge);
            const s32 amplitude = mem_r8(patterns + 38 * shape + point) + mem_r8(K_NOISE + index);
            const s32 width = phase < 5 ? phase * amplitude / 5 + 16 :
                amplitude + 16 - (phase - 5) * amplitude / 5;
            mem_w8(widths + index, ((u32)(width)));
        }
    }
    void quad(u32 edgeTop, u32 edgeBottom, u32 innerTop, u32 innerBottom, bool cap) {
        mem_w32(packet + 8, edgeTop);
        mem_w32(packet + 24, edgeBottom);
        mem_w32(packet + 4, K_BRIGHT);
        mem_w32(packet + 12, cap ? K_CAP_COLOR : K_DARK);
        mem_w32(packet + 20, cap ? K_BRIGHT : 0xFFFFFFu);
        mem_w32(packet + 28, cap ? K_CAP_COLOR : K_DARK);
        mem_w32(packet + 16, innerTop);
        mem_w32(packet + 32, innerBottom);
        mem_w32(packet, mem_r32(head) | 0x08000000u);
        mem_w32(head, packet & 0xFFFFFFu);
        packet += 36;
    }
    for (u32 edge = 0; edge < 4; ++edge) {
        const u32 base = widths + 38 * edge;
        if (edge < 2) {
            const s32 boundary = edge ? 288 : 32;
    s32 inside(s32 width) { return edge ? boundary - width : boundary + width; }
            for (u32 point = 0; point < 36; ++point) {
                const s32 y = 100 + 8 * ((s32)(point));
                quad(xy(boundary, y), xy(boundary, y + 8),
                    xy(inside(mem_r8(base + point)), y), xy(inside(mem_r8(base + point + 1)), y + 8), false);
            }
            for (s32 point = 0; point < 8; ++point) {
    s32 curve(s32 t) { return t * t / 2 - 8 * t + 32; }
                const s32 y = 100 + 4 * point;
                quad(xy(boundary, y), xy(boundary, y + 4), xy(inside(curve(point)), y),
                    xy(inside(curve(point + 1)), y + 4), true);
            }
            for (s32 point = 0; point < 8; ++point) {
                const s32 y = 348 + 4 * point;
                quad(xy(boundary, y), xy(boundary, y + 4), xy(inside(point * point / 2), y),
                    xy(inside((point + 1) * (point + 1) / 2), y + 4), true);
            }
        } else {
            const s32 boundary = edge == 2 ? 100 : 380;
    s32 inside(s32 width) { return edge == 2 ? boundary + width : boundary - width; }
            for (u32 point = 0; point < 33; ++point) {
                const s32 x = 32 + 8 * ((s32)(point));
                quad(xy(x, boundary), xy(x + 8, boundary), xy(x, inside(mem_r8(base + point))),
                    xy(x + 8, inside(mem_r8(base + point + 1))), false);
            }
        }
    }
    mem_w8(packet + 3, 1);
    mem_w32(packet + 4, 0xE1000240u);
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(head) & 0xFFFFFFu));
    mem_w32(head, (mem_r32(head) & 0xFF000000u) | (packet & 0xFFFFFFu));
    return packet + 8;
}
