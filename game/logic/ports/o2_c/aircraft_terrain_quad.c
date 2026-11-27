/*
 * ports/o2_c/aircraft_terrain_quad.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_terrain_quad.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80104218 */
u32 o2_aircraft_terrain_quad(u32 tile, u32 packet, u32 column, u32 row)
{
    
    GUEST_FRAME(frame, 16);
    const s32 edgeX = ((s16)(column)), edgeZ = ((s16)(row));
    if (edgeX == -8) {
        gte_mtc2(0, mem_r32(tile + 32)); gte_mtc2(1, mem_r32(tile + 36)); gte_op(0x180001u);
        mem_w32(packet + 8, gte_mfc2(14));
        mem_w32(FRAME_AT(frame, 0), gte_mfc2(8)); mem_w32(FRAME_AT(frame, 4), gte_cfc2(31));
        mem_w32(FRAME_AT(frame, 8), ((s32)(gte_mfc2(19))) >> 2);
    } else mem_w32(packet + 8, gte_mfc2(12));
    for (u32 vertex = 0; vertex < 3; ++vertex) {
        gte_mtc2(2 * vertex, mem_r32(tile + 40 + 8 * vertex));
        gte_mtc2(2 * vertex + 1, mem_r32(tile + 44 + 8 * vertex));
    }
    gte_op(0x280030u);
    for (u32 vertex = 0; vertex < 3; ++vertex) mem_w32(packet + 16 + 8 * vertex, gte_mfc2(12 + vertex));
    mem_w32(FRAME_AT(frame, 8), ((s32)(gte_mfc2(19))) >> 2);
    const u32 panel = mem_r32(0x80112DACu);
    for (u32 vertex = 0; vertex < 4; ++vertex) {
        const s32 material = mem_r16s(tile + 8 + 2 * vertex) / 128;
        mem_w32(tile + 16 + 4 * vertex, mem_r32(panel + 0x894 + 4 * ((u32)(material))));
    }
    void interpolate(u32 destination, u32 source, s32 fraction) {
        const u32 from = tile + 16 + 4 * destination, toward = tile + 16 + 4 * source;
        u32 colour = ((u32)(mem_r8(from + 3))) << 24;
        for (u32 channel = 0; channel < 3; ++channel) {
            const s32 start = mem_r8(from + channel), end = mem_r8(toward + channel);
            colour |= ((u32)(start + (end - start) * fraction / 128)) << (8 * channel);
        }
        mem_w32(from, colour);
    }
    if (edgeX == -8) {
        interpolate(0, 1, mem_r16s(tile + 4)); interpolate(2, 3, mem_r16s(tile + 4));
    }
    if (edgeZ == -8) {
        interpolate(0, 2, mem_r16s(tile + 6)); interpolate(1, 3, mem_r16s(tile + 6));
    }
    if (edgeX == 8) {
        interpolate(1, 0, mem_r16s(tile + 4) - 128); interpolate(3, 2, mem_r16s(tile + 4) - 128);
    }
    if (edgeZ == 8) {
        interpolate(2, 0, mem_r16s(tile + 6) - 128); interpolate(3, 1, mem_r16s(tile + 6) - 128);
    }
    mem_w32(packet + 4, mem_r32(tile + 16) | (((u32)(mem_r8(packet + 7))) << 24));
    mem_w32(packet + 12, mem_r32(tile + 20)); mem_w32(packet + 20, mem_r32(tile + 24));
    const u32 last = mem_r32(tile + 28); mem_w32(packet + 28, last);
    return last;
}
