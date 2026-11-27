/*
 * ports/exe_c/direct_quads.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/direct_quads.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DEPTHS (0x294)

#define K_INDEX_WORD (4)

#define K_COLOURS (8)

u32 direct_model_quads(u32 list, u32 vertices, u32 packet, u32 orderTable, u32 depthShift, bool gouraud)
{
    const s32 count = mem_r32s(list);
    const u32 recordBytes = gouraud ? 36u : 24u;
    for (s32 index = 0; index < count; ++index) {
        const u32 face = list + 4 + recordBytes * ((u32)(index));
        const u32 packed = mem_r32(face + K_INDEX_WORD);
        const u32 corner[4] = {packed & 255u, (packed >> 8) & 255u,
            (packed >> 16) & 255u, packed >> 24};
        const u32 firstScreen = mem_r32(vertices + 4 * corner[0]);
        gte_mtc2(13, mem_r32(vertices + 4 * corner[1]));
        gte_mtc2(14, mem_r32(vertices + 4 * corner[2]));
        gte_mtc2(12, firstScreen);
        const u32 fourthScreen = mem_r32(vertices + 4 * corner[3]);
        gte_op(0x1400006u);
        const s32 area = ((s32)(gte_mfc2(24)));
        gte_mtc2(12, fourthScreen);
        if (area <= 0) {
            gte_op(0x1400006u);
            if (((s32)(gte_mfc2(24))) >= 0) continue;
        }
        s32 sum = 0;
        for (size_t _i1 = 0; _i1 < AC3_COUNT(corner); ++_i1) { u32 vertex = (corner)[_i1]; sum += mem_r16s(vertices + K_DEPTHS + 2 * vertex); }
        const s32 depth = (sum >> 2) >> (depthShift & 31u);
        const u32 minimum = gouraud ? 31u : 16u;
        if (((u32)(depth)) - minimum >= 30712u - minimum) continue;
        const u32 bucket = orderTable + 4u * ((u32)(depth >> 3));
        mem_w32(packet, mem_r32(bucket) | (gouraud ? 0x0C000000u : 0x09000000u));
        mem_w32(bucket, packet & 0xFFFFFFu);
        mem_w32(packet + 8, firstScreen);
        mem_w32(packet + 4, mem_r32(face + K_COLOURS));
        if (gouraud) {
            mem_w32(packet + 12, mem_r32(face + 24));
            mem_w32(packet + 16, mem_r32(face + 12));
            mem_w32(packet + 20, gte_mfc2(13));
            mem_w32(packet + 24, mem_r32(face + 28));
            mem_w32(packet + 28, mem_r32(face + 16));
            mem_w32(packet + 32, gte_mfc2(14));
            const u32 lastTextures = mem_r32(face + 32);
            mem_w32(packet + 36, lastTextures);
            mem_w32(packet + 40, mem_r32(face + 20));
            mem_w32(packet + 44, gte_mfc2(12));
            mem_w32(packet + 48, lastTextures >> 16);
            packet += 52;
        } else {
            mem_w32(packet + 12, mem_r32(face + 12));
            mem_w32(packet + 16, gte_mfc2(13));
            mem_w32(packet + 20, mem_r32(face + 16));
            mem_w32(packet + 24, gte_mfc2(14));
            const u32 lastTextures = mem_r32(face + 20);
            mem_w32(packet + 28, lastTextures);
            mem_w32(packet + 32, gte_mfc2(12));
            mem_w32(packet + 36, lastTextures >> 16);
            packet += 40;
        }
    }
    return packet;
}

/* 800628BC */
u32 direct_flat_quads(u32 list, u32 vertices, u32 packets, u32 orderTable, u32 depthShift)
{
    
    return direct_model_quads(list, vertices, packets, orderTable, depthShift, false);
}

/* 80062A38 */
u32 direct_gouraud_quads(u32 list, u32 vertices, u32 packets, u32 orderTable, u32 depthShift)
{
    
    return direct_model_quads(list, vertices, packets, orderTable, depthShift, true);
}
