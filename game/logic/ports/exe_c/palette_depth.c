/*
 * ports/exe_c/palette_depth.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/palette_depth.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"
#include "logic/view_proj.h"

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
    geom.dqa = slope;
    geom.dqb = offset;
}

/* 8005EDC8 */
/* a light that pulses between two colours, now and in the 16 shades of the fog */
void palette_light(u32 from, const u8 to[3], s32 speed, s32 at, u16 px[16])
{
    const u32 color = mem_r32(mem_r32(G_WORLD) + K_PALETTE_INFO) + 8;
    const u32 red = mem_r8(color) << 4, green = mem_r8(color + 1) << 4, blue = mem_r8(color + 2) << 4;
    /* the entry's colour of five bits a channel, on its way to the other */
    geom_far(to[0] << 4, to[1] << 4, to[2] << 4);
    const u32 phase = (wrap_shl(mem_r32(mem_r32(G_SCENE) + 40), (u32)speed) + (u32)at) & 0x3FFFu;
    const s32 way = (mem_r16s(K_SINE_SAMPLES + 2 * phase) >> 3) + 2048;
    const V3 colour = v3_between(v3((from & 31) << 7, (from >> 5 & 31) << 7, (from >> 10 & 31) << 7), v3_long(geom.far), way);
    const u32 source = rgb_of(colour, 0);
    geom_far((s32)red, (s32)green, (s32)blue);
    for (u32 shade = 0; shade < 16; ++shade) px[shade] = (u16)depth_colour15(source, (s32)red, (s32)green, (s32)blue, 256 * (s32)shade);
}

u32 palette_animate(u32 orderTable, u32 packet, u32 list, s32 count)
{
    
    GUEST_FRAME(frame, 0x28);
    for (s32 index = 0; index < count; ++index, list += 12) {
        /* (both pictures of a tick show a light alike: its 16 shades once) */
        static struct { u32 entry[3], phase, haze; u16 shades[16]; } kept[32] __attribute__((aligned(64)));
        __typeof__(kept[0]) mine, *const k = index < 32 ? &kept[index] : &mine;
        const u32 entry[3] = { mem_r32(list), mem_r32(list + 4), mem_r32(list + 8) };
        const u32 phase = mem_r32(mem_r32(G_SCENE) + 40), haze = mem_r32(mem_r32(mem_r32(G_WORLD) + K_PALETTE_INFO) + 8);
        if (index >= 32 || !k->entry[0] || memcmp(k->entry, entry, sizeof entry) || k->phase != phase || k->haze != haze) {
            const u8 to[3] = { (u8)mem_r8(list + 8), (u8)mem_r8(list + 9), (u8)mem_r8(list + 10) };
            palette_light(mem_r16(list + 6), to, mem_r16s(list + 2), mem_r16s(list + 4), k->shades);
            memcpy(k->entry, entry, sizeof entry); k->phase = phase; k->haze = haze;
        }
        const u16 *const shades = k->shades;
        u32 depths = mem_r32(mem_r32(G_WORLD) + K_PALETTE_DEPTHS);
        const u32 paletteIndex = mem_r16(list);
        const u32 destination = (((u32)((((s16)(paletteIndex)) >> 4) + 256)) << 16)
            | ((paletteIndex & 15u) + 320u);
        void display_fog_light(uint32_t base, uint32_t band, uint32_t place, uint32_t px);
        const u32 place = ((u32)((((s16)(paletteIndex)) >> 4)) & 63u) << 4 | (paletteIndex & 15u);
        for (u32 shade = 0; shade < 16; ++shade, depths += 2) {
            const u32 px = shades[shade];
            display_fog_light(orderTable, shade, place, px);
            const u32 run = gr_pos();
            uint32_t *texel = dr_upload(destination, 0x00010001u);
            if (texel) *texel = px;
            packet = dr_link(orderTable + 4u * ((u32)(mem_r16s(depths))), run, packet);
        }
    }
    if (count > 0) {   /* (as palette_light leaves it) */
        const u32 haze = mem_r32(mem_r32(mem_r32(G_WORLD) + K_PALETTE_INFO) + 8);
        geom_far((s32)((haze & 255) << 4), (s32)((haze >> 8 & 255) << 4), (s32)((haze >> 16 & 255) << 4));
    }
    return packet;
}
