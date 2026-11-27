/*
 * ports/o2_c/aircraft_terrain.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_terrain.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 801048F0 */
u32 o2_aircraft_terrain(u32 packet)
{
    
    GUEST_FRAME(frame, 72);
    const u32 kMenu = 0x80112DC4u, kPanel = 0x80112DACu, kTile = 0x1F800000u;
    void link(u32 primitive) {
        const u32 ot = mem_r32(mem_r32(kMenu) + 20) + 0x3FC;
        mem_w32(primitive, (mem_r32(primitive) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
        mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (primitive & 0xFFFFFFu));
    }
    set_draw_area(packet, 0x800CD774u); link(packet); packet += 12;
    psx_vsync(1);
    const u32 panel = mem_r32(kPanel), menu = mem_r32(kMenu);
    if (mem_r8(panel + 0x9D4) || mem_r32s(menu + 80) >= 83) {
        for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(panel + 80 + 4 * word));
    u32 height(s32 x, s32 z) {
            const s32 pixel = wrap_add(wrap_add(x, wrap_mul(wrap_add(z, 128), 258)), 128);
            const u32 packed = mem_r8(mem_r32(0x80112DC8u) + ((u32)(pixel / 2)));
            return ((packed >> ((((u32)(x)) & 1u) * 4)) & 15u) * 128;
        }
    void vertex(u32 corner, s32 x, s32 z, u32 elevation) {
            const u32 destination = kTile + 32 + 8 * corner;
            mem_w16(destination, wrap_mul(x, 128)); mem_w16(destination + 2, 0u - elevation);
            mem_w16(destination + 4, wrap_mul(z, 128));
        }
    void interpolateHeight(u32 destination, u32 start, u32 end, s32 fraction) {
            const s32 delta = mem_r16s(kTile + 8 + 2 * end) - mem_r16s(kTile + 8 + 2 * start);
            const u32 value = mem_r16(kTile + 8 + 2 * destination) + ((u32)(delta * fraction / 128));
            mem_w16(kTile + 8 + 2 * destination, value);
            mem_w16(kTile + 34 + 8 * destination, 0u - mem_r16(kTile + 8 + 2 * destination));
        }
    void interpolateColour(u32 destination, u32 source, s32 fraction) {
            const u32 from = kTile + 16 + 4 * destination, toward = kTile + 16 + 4 * source;
            u32 colour = ((u32)(mem_r8(from + 3))) << 24;
            for (u32 channel = 0; channel < 3; ++channel) {
                const s32 start = mem_r8(from + channel), end = mem_r8(toward + channel);
                colour |= ((u32)(start + (end - start) * fraction / 128)) << (8 * channel);
            }
            mem_w32(from, colour);
        }
        for (s32 row = -8; row <= 8; ++row) {
            const s32 centreZ = mem_r32s(panel + 40);
            mem_w16(kTile + 2, row + centreZ / 128 - (centreZ < 0 ? 1 : 0));
            mem_w16(kTile + 6, centreZ % 128 + (centreZ < 0 ? 128 : 0));
            for (s32 column = -8; column <= 8; ++column) {
                const s32 centreX = mem_r32s(panel + 32); mem_w32(FRAME_AT(frame, 48), centreX);
                mem_w16(kTile, column + centreX / 128 - (centreX < 0 ? 1 : 0));
                mem_w16(kTile + 4, centreX % 128 + (centreX < 0 ? 128 : 0));
                const s32 x = mem_r16s(kTile), z = mem_r16s(kTile + 2);
                if (column == -8) {
                    mem_w16(kTile + 8, height(x, z)); vertex(0, x, z, mem_r16(kTile + 8));
                } else {
                    mem_w32(kTile + 32, mem_r32(kTile + 40)); mem_w32(kTile + 36, mem_r32(kTile + 44));
                    mem_w16(kTile + 8, mem_r16(kTile + 10));
                }
                mem_w16(kTile + 10, height(x + 1, z)); mem_w16(kTile + 12, height(x, z + 1));
                mem_w16(kTile + 14, height(x + 1, z + 1));
                vertex(1, x + 1, z, mem_r16(kTile + 10)); vertex(2, x, z + 1, mem_r16(kTile + 12));
                vertex(3, x + 1, z + 1, mem_r16(kTile + 14));
                const s32 fractionX = mem_r16s(kTile + 4), fractionZ = mem_r16s(kTile + 6);
                if (column == -8) {
                    for (size_t _i1 = 0; _i1 < 2; ++_i1) { const u32 corner = ((const u32[]){0u, 2u})[_i1]; mem_w16(kTile + 32 + 8 * corner, mem_r16(kTile + 32 + 8 * corner) + fractionX); }
                    interpolateHeight(0, 0, 1, fractionX); interpolateHeight(2, 2, 3, fractionX);
                }
                if (column == 8) {
                    for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 corner = ((const u32[]){1u, 3u})[_i2]; mem_w16(kTile + 32 + 8 * corner, mem_r16(kTile + 32 + 8 * corner) + fractionX - 128); }
                    interpolateHeight(1, 0, 1, fractionX - 128); interpolateHeight(3, 2, 3, fractionX - 128);
                }
                if (row == -8) {
                    for (size_t _i3 = 0; _i3 < 2; ++_i3) { const u32 corner = ((const u32[]){0u, 1u})[_i3]; mem_w16(kTile + 36 + 8 * corner, mem_r16(kTile + 36 + 8 * corner) + fractionZ); }
                    interpolateHeight(0, 0, 2, fractionZ); interpolateHeight(1, 1, 3, fractionZ);
                }
                if (row == 8) {
                    for (size_t _i4 = 0; _i4 < 2; ++_i4) { const u32 corner = ((const u32[]){2u, 3u})[_i4]; mem_w16(kTile + 36 + 8 * corner, mem_r16(kTile + 36 + 8 * corner) + fractionZ - 128); }
                    interpolateHeight(2, 0, 2, fractionZ - 128); interpolateHeight(3, 1, 3, fractionZ - 128);
                }
                if (column == -8) {
                    gte_mtc2(0, mem_r32(kTile + 32)); gte_mtc2(1, mem_r32(kTile + 36)); gte_op(0x180001u);
                    mem_w32(packet + 8, gte_mfc2(14));
                } else mem_w32(packet + 8, gte_mfc2(12));
                for (u32 corner = 0; corner < 3; ++corner) {
                    gte_mtc2(2 * corner, mem_r32(kTile + 40 + 8 * corner));
                    gte_mtc2(2 * corner + 1, mem_r32(kTile + 44 + 8 * corner));
                }
                gte_op(0x280030u);
                for (u32 corner = 0; corner < 4; ++corner)
                    mem_w32(kTile + 16 + 4 * corner, mem_r32(panel + 0x894 + 4 * ((u32)(mem_r16s(kTile + 8 + 2 * corner) / 128))));
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 16 + 8 * corner, gte_mfc2(12 + corner));
                const s32 depth = ((s32)(gte_mfc2(19))) >> 2; mem_w32(FRAME_AT(frame, 48), depth);
                if (column == -8) { interpolateColour(0, 1, fractionX); interpolateColour(2, 3, fractionX); }
                if (row == -8) { interpolateColour(0, 2, fractionZ); interpolateColour(1, 3, fractionZ); }
                if (column == 8) { interpolateColour(1, 0, fractionX - 128); interpolateColour(3, 2, fractionX - 128); }
                if (row == 8) { interpolateColour(2, 0, fractionZ - 128); interpolateColour(3, 1, fractionZ - 128); }
                mem_w32(packet + 4, mem_r32(kTile + 16) | 0x38000000u);
                for (u32 corner = 1; corner < 4; ++corner) mem_w32(packet + 4 + 8 * corner, mem_r32(kTile + 16 + 4 * corner));
                const u32 bucket = mem_r32(mem_r32(kMenu) + 20) + 4 * ((u32)(depth >> 6));
                mem_w32(packet, mem_r32(bucket) | 0x08000000u); mem_w32(bucket, packet & 0xFFFFFFu); packet += 36;
            }
        }
    }
    if (mem_r8(panel + 0x9D4) || mem_r32s(menu + 80) < 60) return packet;
    const s32 tick = mem_r32s(menu + 80), anchorY = mem_r16(mem_r32(menu + 0x16C) + 0x42);
    const s32 left = tick < 66 ? 154 - 8 * (tick - 60) : 96;
    const s32 right = tick < 66 ? 8 * tick - 326 : 224;
    const s32 top = tick < 66 ? anchorY + 153 : tick < 82 ? anchorY + 154 - 8 * (tick - 66) : anchorY + 26;
    const s32 bottom = tick < 66 ? anchorY + 155 : tick < 82 ? anchorY + 154 + 8 * (tick - 66) : anchorY + 282;
    for (u32 corner = 0; corner < 4; ++corner) {
        mem_w16(FRAME_AT(frame, 16 + 8 * corner), (corner & 1u) ? right : left);
        mem_w16(FRAME_AT(frame, 18 + 8 * corner), (corner & 2u) ? bottom : top);
    }
    if (tick == 60) sound_play(100); if (tick == 82) sound_play(102);
    if (((u32)(tick - 82)) < 32u) {
        mem_w8(packet + 3, 3); mem_w8(packet + 7, 0x62);
        mem_w16(packet + 8, mem_r32s(panel + 32) / 256 + 146);
        mem_w16(packet + 10, 154 - 2 * (mem_r32s(panel + 40) / 256 + 8));
        mem_w16(packet + 12, 16); mem_w16(packet + 14, 32);
        for (u32 channel = 4; channel < 7; ++channel) mem_w8(packet + channel, 128 - 2 * (tick - 82));
        link(packet); packet += 16;
    }
    mem_w8(packet + 3, 9); mem_w8(packet + 7, 0x2C);
    for (u32 corner = 0; corner < 4; ++corner) {
        mem_w16(packet + 8 + 8 * corner, mem_r16(FRAME_AT(frame, 16 + 8 * corner)));
        mem_w16(packet + 10 + 8 * corner, mem_r16(FRAME_AT(frame, 18 + 8 * corner)));
    }
    const s32 shade = tick < 82 ? 128 : tick < 114 ? 128 - 4 * (tick - 82) : 0;
    for (u32 channel = 4; channel < 7; ++channel) mem_w8(packet + channel, shade);
    mem_w16(packet + 22, 37); mem_w16(packet + 14, 0x5714);
    mem_w8(packet + 20, 127); mem_w8(packet + 29, 127); mem_w8(packet + 36, 127); mem_w8(packet + 37, 127);
    mem_w8(packet + 12, 0); mem_w8(packet + 13, 0); mem_w8(packet + 21, 0); mem_w8(packet + 28, 0);
    link(packet); return packet + 40;
}
