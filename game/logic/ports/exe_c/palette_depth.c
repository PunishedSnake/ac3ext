/*
 * ports/exe_c/palette_depth.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/palette_depth.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SINE_SAMPLES (0x800104ACu)

#define K_PALETTE_INFO (580)

#define K_PALETTE_DEPTHS (648)

static s64 product64(s64 a, s64 b)
{ return ((s64)(((u64)(a)) * ((u64)(b)))); }

/* 8005E7EC */
void depth_cue(s32 near, s32 far, s32 projection)
{
    
    GUEST_FRAME(frame, 0x60);
    mem_w32(FRAME_AT(frame, 0x64), ((u32)(far)));
    const s64 scaledInterval = ((s64)(wrap_sub(near, far))) * 0x1000000;
    mem_w32(FRAME_AT(frame, 0x30), ((u32)(scaledInterval)));
    mem_w32(FRAME_AT(frame, 0x34), ((u32)(((u64)(scaledInterval)) >> 32)));
    const s64 normalized = divdi3(scaledInterval, near);
    const s64 projected = divdi3(product64(normalized, projection), far);
    s32 slope = ((s32)(divdi3(0x100000000ll, projected)));
    s64 intercept;
    if (((u32)(slope)) + 0x8000u > 0xFFFFu) {
        slope = slope > 0 ? 32767 : -32768;
        divdi3(product64(((s64)(wrap_neg(slope))) * 65536, projection), near);
        const s64 quotient = divdi3(product64(((s64)(slope)) * 65536, projection), far);
        intercept = ((s64)(0x1000000ull - ((u64)(quotient))));
    } else {
        intercept = divdi3(product64(((s64)(wrap_neg(slope))) * 65536, projection), near);
    }
    const s32 offset = intercept > 2147483647ll ? 2147483647
        : intercept < -2147483647ll ? -2147483647 : ((s32)(intercept));
    gte_ctc2(27, ((u32)(slope)));
    gte_ctc2(28, ((u32)(offset)));
}

/* 8005EDC8 */
u32 palette_animate(u32 orderTable, u32 packet, u32 list, s32 count)
{
    
    GUEST_FRAME(frame, 0x28);
    const u32 color = mem_r32(mem_r32(G_WORLD) + K_PALETTE_INFO) + 8;
    const u32 red = mem_r8(color) << 4, green = mem_r8(color + 1) << 4, blue = mem_r8(color + 2) << 4;
    const u32 clock = mem_r32(mem_r32(G_SCENE) + 40);
    for (s32 index = 0; index < count; ++index, list += 12) {
        gte_mtc2(28, ((u32)(mem_r16s(list + 6))));
        gte_ctc2(21, mem_r8(list + 8) << 4);
        gte_ctc2(22, mem_r8(list + 9) << 4);
        gte_ctc2(23, mem_r8(list + 10) << 4);
        const u32 phase = (wrap_shl(clock, ((u32)(mem_r16s(list + 2))))
            + ((u32)(mem_r16s(list + 4)))) & 0x3FFFu;
        gte_mtc2(8, ((u32)((mem_r16s(K_SINE_SAMPLES + 2 * phase) >> 3) + 2048)));
        gte_op(0x980011u);
        u32 depths = mem_r32(mem_r32(G_WORLD) + K_PALETTE_DEPTHS);
        const u32 paletteIndex = mem_r16(list);
        const u32 destination = (((u32)((((s16)(paletteIndex)) >> 4) + 256)) << 16)
            | ((paletteIndex & 15u) + 320u);
        const u32 source = gte_mfc2(22);
        gte_ctc2(21, red); gte_ctc2(22, green); gte_ctc2(23, blue);
        gte_mtc2(6, source);
        for (u32 shade = 0; shade < 16; ++shade, depths += 2, packet += 24) {
            gte_mtc2(8, false /* PC setting */ ? 0u : 256 * shade);
            gte_op(0x780010u);
            const u32 bucket = orderTable + 4u * ((u32)(mem_r16s(depths)));
            mem_w32(packet, 0x05000000u);
            mem_w32(packet + 16, gte_mfc2(29));
            mem_w32(packet + 4, 0xA0000000u);
            mem_w32(packet + 8, destination);
            mem_w32(packet + 12, 0x00010001u);
            mem_w32(packet + 20, 0x01000000u);
            ot_link(bucket, packet);
        }
    }
    return packet;
}
