/*
 * ports/exe_c/movie_effects.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/movie_effects.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MOVIE_PLAYER (0x800BD054u)

#define K_BANK (159)
#define K_EFFECT (10)
#define K_EFFECT_AGE (12)
#define K_CUE (16)

static u32 cue(u32 player, u32 indices)
{
    return player + 70 * mem_r8(indices + K_BANK) + 14 * mem_r8(indices + K_CUE);
}

static s32 shortClamp(s32 value, s32 maximum)
{
    value = ((s16)(value));
    if (value > maximum) value = maximum;
    if (value < 0) value = 0;
    return value;
}

static u32 gray(s32 value)
{
    const u32 channel = ((u32)(value));
    return (channel << 16) | (channel << 8) | channel;
}

static void link(u32 packet, u32 head)
{
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(head) & 0xFFFFFFu));
    mem_w32(head, (mem_r32(head) & 0xFF000000u) | (packet & 0xFFFFFFu));
}

typedef struct Strip {
    u32 width, screenY, textureV;
} Strip;

static Strip strip(u32 index)
{
    const u32 band = index / 4;
    if (band == 3) return (Strip){46, 310, 210};
    if (band == 4) return (Strip){24, 356, 0};
    return (Strip){70, 100 + 70 * band, 70 * band};
}

static void texture(u32 player, u32 bank, u32 index, bool blend, u32* page, u32* clut)
{
    if (bank > 1) return;
    (*page) = (bank ? 142u : 140u) + (index >= 16 ? 16u : 0u) + (blend ? 32u : 0u);
    (*clut) = (bank ? 18096u : 17968u) + (mem_r8(player + 162 + 20 * bank + index) ? 64u : 0u);
}

/* 80059488 */
u32 movie_draw_bank(u32 player, u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 0x10);
    s32 divide(s32 n, s32 d, u32 zero, u32 overflow) {
        if (!d) unported(zero, "movie brightness division by zero");
        if (d == -1 && ((u32)(n)) == 0x80000000u) unported(overflow, "movie brightness overflow");
        return ((s32)(wrap_div(n, d).lo));
    }
    s32 brightness = 128;
    if (mem_r8(player + K_EFFECT) == 1) {
        const u32 record = cue(player, mem_r32(K_MOVIE_PLAYER));
        const s32 duration = mem_r16s(record + 22) - mem_r16s(record + 20) - 1;
        brightness = shortClamp(wrap_add(128, divide(wrap_mul(-128, mem_r32s(player + K_EFFECT_AGE)), duration,
            0x80059528u, 0x80059540u)), 128);
    }
    if (mem_r8(player + K_EFFECT) == 8) {
        const u32 record = cue(player, player);
        s32 duration = mem_r16s(record + 24), amplitude = mem_r16s(record + 26);
        if (!duration) { duration = 16; amplitude = 8; }
        const s32 age = mem_r32s(player + K_EFFECT_AGE) < 2 * duration ? mem_r16s(player + K_EFFECT_AGE) : 0;
        const s32 quadratic = divide(wrap_mul(wrap_mul(age, age), -amplitude), duration * duration,
            0x80059640u, 0x80059658u);
        const s32 linear = divide(wrap_mul(age, 2 * amplitude), duration, 0x80059684u, 0x8005969Cu);
        brightness = shortClamp(wrap_add(wrap_add(quadratic, linear), 128), 255);
    }
    const u32 color = gray(brightness);
    u32 page = 0, clut = 0;
    for (u32 index = 0; index < 20; ++index, packet += 24) {
        const Strip band = strip(index);
        texture(player, mem_r8(player + K_BANK), index, false, &(page), &(clut));
        const u32 textureU = (index % 4) * 64;
        mem_w32(packet + 12, (band.screenY << 16) | (textureU | 32u));
        mem_w32(packet + 20, (band.width << 16) | 64u);
        mem_w32(packet + 8, color);
        mem_w8(packet + 11, 0x64);
        mem_w32(packet + 4, page);
        mem_w32(packet + 16, (clut << 16) | (band.textureV << 8) | textureU);
        mem_w8(packet + 7, 0xE1);
        mem_w8(packet + 6, 0);
        mem_w32(packet, mem_r32(ot + 12) | 0x05000000u);
        mem_w32(ot + 12, packet & 0xFFFFFFu);
    }
    return packet;
}

/* 800598BC */
u32 movie_draw_crossfade(u32 player, u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 record = cue(player, mem_r32(K_MOVIE_PLAYER));
    const s32 duration = mem_r16s(record + 22) - mem_r16s(record + 20) - 1;
    const s32 numerator = ((s32)(mem_r32(player + K_EFFECT_AGE) << 7));
    if (!duration) unported(0x80059940u, "movie crossfade division by zero");
    if (duration == -1 && ((u32)(numerator)) == 0x80000000u)
        unported(0x80059958u, "movie crossfade overflow");
    const s32 brightness = shortClamp(((s32)(wrap_div(numerator, duration).lo)), 128);
    const u32 bank = mem_r8(player + K_BANK) ^ 1u;
    u32 page = 0, clut = 0;
    for (u32 index = 0; index < 20; ++index, packet += 28) {
        const Strip band = strip(index);
        texture(player, bank, index, true, &(page), &(clut));
        const u32 textureU = (index % 4) * 64;
        mem_w32(packet + 8, (band.screenY << 16) | (textureU | 32u));
        mem_w32(packet + 4, gray(brightness) | 0x66000000u);
        mem_w32(packet + 12, (clut << 16) | (band.textureV << 8) | textureU);
        mem_w32(packet + 16, (band.width << 16) | 64u);
        mem_w8(packet + 7, mem_r8(packet + 7) | 2u);
        mem_w32(packet, mem_r32(ot + 8) | 0x04000000u);
        mem_w32(ot + 8, packet & 0xFFFFFFu);
        mem_w8(packet + 23, 1);
        mem_w32(packet + 24, page | 0xE1000200u);
        link(packet + 20, ot + 8);
    }
    return packet;
}

/* 80059BD8 */
u32 movie_draw_fade(u32 player, u32 packet, u32 ot)
{
    
    const u32 record = cue(player, player);
    const s32 start = ((s16)(mem_r16(record + 20) + mem_r16(record + 24)));
    const s32 end = mem_r16s(record + 26) ? mem_r16s(record + 26) : mem_r16s(record + 22);
    const s32 duration = end - start;
    const u32 effect = mem_r8(player + K_EFFECT);
    s32 slope = 0, brightness = 0;
    if (effect == 2 || effect == 4) slope = 255;
    if (effect == 3 || effect == 5) { slope = -255; brightness = 255; }
    if (mem_r32s(player + 4) >= start) {
        const s32 numerator = wrap_mul(mem_r32s(player + K_EFFECT_AGE), slope);
        if (!duration) unported(0x80059CE8u, "movie fade division by zero");
        if (duration == -1 && ((u32)(numerator)) == 0x80000000u)
            unported(0x80059D00u, "movie fade overflow");
        brightness = wrap_add(brightness, ((s32)(wrap_div(numerator, duration).lo)));
    }
    brightness = shortClamp(brightness, 255);
    mem_w32(packet + 4, gray(brightness) | 0x62000000u);
    mem_w32(packet + 8, 0x00640020u);
    mem_w32(packet + 12, 0x01180100u);
    mem_w32(packet, mem_r32(ot + 4) | 0x03000000u);
    mem_w32(ot + 4, packet & 0xFFFFFFu);
    const u32 blend = effect >= 2 && effect < 4 ? 32u : effect >= 4 && effect < 6 ? 64u : 0u;
    mem_w8(packet + 19, 1);
    mem_w32(packet + 20, blend | 0xE1000200u);
    link(packet + 16, ot + 4);
    return packet + 24;
}

/* 80059E1C */
u32 movie_draw_zoom(u32 player, u32 packet, u32 ot)
{
    
    const u32 bank = mem_r8(player + K_BANK), record = cue(player, player);
    const s32 scale = mem_r16s(record + 28);
    if (!scale) { unported(0x80059E60u, "movie zoom division by zero"); unported(0x80059E94u, "movie zoom division by zero"); }
    const s16 width = ((s16)(wrap_div(256, scale).lo)), height = ((s16)(wrap_div(280, scale).lo));
    const u32 u = ((u8)(mem_r8(record + 24) - width / 2)), v = ((u8)(mem_r8(record + 26) - height / 2));
    const u32 page = bank == 0 ? 140u : bank == 1 ? 142u : 0u;
    const u32 clut = bank == 0 ? 17968u : bank == 1 ? 18096u : 0u;
    const u32 right = u + ((u32)(width)) - 1u, bottom = (v + ((u32)(height)) - 1u) << 8;
    mem_w32(packet + 4, 0x00808080u);
    mem_w32(packet + 8, 0x00640020u);
    mem_w32(packet + 12, (clut << 16) | (v << 8) | u);
    mem_w32(packet + 16, 0x00640120u);
    mem_w32(packet + 20, (page << 16) | (v << 8) | right);
    mem_w32(packet + 24, 0x017C0020u);
    mem_w32(packet + 28, bottom | u);
    mem_w32(packet + 32, 0x017C0120u);
    mem_w32(packet + 36, bottom | right);
    mem_w8(packet + 3, 9);
    mem_w8(packet + 7, 0x2C);
    link(packet, ot + 12);
    return packet + 40;
}

/* 8005A034 */
u32 movie_draw_shrink(u32 player, u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 0x38);
    const u32 age = mem_r32(player + K_EFFECT_AGE);
    s16 screenY = 100, extent;
    u8 textureV = ((u8)(4 * age)), textureHeight;
    const bool split = textureV + ((s16)(280 - 8 * age)) >= 256;
    if (split) { extent = ((s16)(4 * age + 256)); textureHeight = ((u8)(~(4 * age))); }
    else { extent = 280; textureHeight = ((u8)(24 - 8 * age)); }
    const u32 textureU = ((u8)(3 * age)), right = textureU + ((u8)(~(6 * age)));
    u32 page = 0, clut = 0;
    for (u32 part = 0; part < (split ? 2u : 1u); ++part, packet += 40) {
        if (part == 1) {
            textureV = 0;
            const u32 offset = 4 * mem_r32(player + K_EFFECT_AGE);
            screenY = ((s16)(offset + 356));
            extent = ((s16)(24 - offset));
            textureHeight = ((u8)(24 - offset));
        }
        const u32 bank = mem_r8(player + K_BANK);
        if (bank <= 1) { page = (bank ? 142u : 140u) + (part ? 16u : 0u); clut = bank ? 18096u : 17968u; }
        const u32 top = ((u32)(screenY)) << 16;
        const u32 bottom = ((u32)(((s32)(screenY)) + extent)) << 16;
        mem_w32(packet + 8, top | 32u);
        mem_w32(packet + 12, (clut << 16) | (((u32)(textureV)) << 8) | textureU);
        mem_w32(packet + 16, top | 288u);
        mem_w32(packet + 20, (page << 16) | (((u32)(textureV)) << 8) | right);
        mem_w32(packet + 24, bottom | 32u);
        mem_w32(packet + 28, (((u32)(textureV + textureHeight)) << 8) | textureU);
        mem_w32(packet + 32, bottom | 288u);
        mem_w32(packet + 36, (((u32)(textureV + textureHeight)) << 8) | right);
        mem_w8(packet + 3, 9);
        mem_w32(packet + 4, 0x00808080u);
        mem_w8(packet + 7, 0x2C);
        link(packet, ot + 12);
    }
    return packet;
}
