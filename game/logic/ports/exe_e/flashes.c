/*
 * ports/exe_e/flashes.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/flashes.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800939D4 */
u32 effect_letterbox(u32 ot, u32 packet, s32 level)
{
    
    if (level <= 0) return packet;
    const s32 easing = level < 4096 ? mem_r16s(0x800B7104u + 4 * ((u32)(level >> 2))) : 4096;
    const s32 top = 32 * easing >> 12, bottom = 48 * easing >> 12;
    const u32 page_y = mem_r32(mem_r32(G_SCENE) + 4) ? 256 : 0;
    mem_w32(packet, 0x02000000u);
    mem_w32(packet + 4, 0xE3000000u | (((page_y + top) & 1023) << 10));
    mem_w32(packet + 8, 0xE400013Fu | (((page_y + 239 - bottom) & 1023) << 10));
    mem_w32(packet, mem_r32(ot + 16380) | 0x02000000u);
    mem_w32(ot + 16380, packet & 0x00FFFFFFu);
    mem_w32(packet + 12, ((packet + 24) & 0x00FFFFFFu) | 0x02000000u);
    mem_w32(packet + 16, 0xE3000000u | (page_y << 10));
    mem_w32(packet + 20, 0xE400013Fu | ((page_y + 239) << 10));
    mem_w32(packet + 24, 0x06000000u);
    mem_w32(packet + 28, 0x60000000u); mem_w32(packet + 40, 0x60000000u);
    mem_w16(packet + 44, 0); mem_w16(packet + 32, 0); mem_w16(packet + 34, 0);
    mem_w16(packet + 46, 240 - bottom);
    mem_w32(packet + 36, (((u32)(top)) << 16) | 320);
    mem_w32(packet + 48, (((u32)(bottom)) << 16) | 320);
    const u32 link = ((u32)(mem_r8(ot + 4))) | (((u32)(mem_r8(ot + 5))) << 8) | (((u32)(mem_r8(ot + 6))) << 16);
    for (u32 byte = 0; byte < 3; ++byte) mem_w8(packet + 24 + byte, link >> (8 * byte));
    for (u32 byte = 0; byte < 3; ++byte) mem_w8(ot + 4 + byte, (packet + 12) >> (8 * byte));
    return packet + 52;
}

/* 80093B2C */
u32 effect_flash_tile(u32 ot, u32 packet, u32 rect, s32 level)
{
    
    if (!level) return packet;
    const u32 mode = level < 0 ? 2 : 1;
    if (level < 0) level = wrap_neg(level);
    for (u32 channel = 21; channel < 24; ++channel) gte_ctc2(channel, 0);
    gte_mtc2(6, 0x62FFFFFFu);
    gte_mtc2(8, 4096u - ((u32)(level)));
    mem_w32(packet, mem_r32(ot) | 0x04000000u);
    mem_w32(ot, packet & 0x00FFFFFFu);
    gte_op(0x780010u);
    mem_w32(packet + 4, 0xE1000200u | (mode << 5));
    const u32 xy = mem_r32(rect), wh = mem_r32(rect + 4);
    mem_w32(packet + 12, xy); mem_w32(packet + 16, wh);
    mem_w32(packet + 8, gte_mfc2(22));
    return packet + 20;
}

/* 80093BC4 */
u32 effect_masked_flash(u32 ot, u32 packet, u32 additive, s32 fade)
{
    
    GUEST_FRAME(frame, 24);
    if (fade >= 4096) return packet;
    s32 level = wrap_sub(4096, fade);
    mem_w32(G_SCRATCH, 0);
    mem_w32(G_SCRATCH + 4, 0x00F00140u);
    if (!additive) level = wrap_neg(level);
    mem_w32(mem_r32(0x800BCF90u) + 1480, 1);
    const u32 tail = effect_flash_tile(ot, packet, G_SCRATCH, level);
    mem_w32(tail, 0x01000000u); mem_w32(tail + 4, 0xE6000001u);
    mem_w32(tail, (mem_r32(ot) & 0x00FFFFFFu) | 0x01000000u);
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (tail & 0x00FFFFFFu));
    return tail + 8;
}

/* 80093C90 */
u32 effect_red_flash(u32 ot, u32 packet, s32 level)
{
    
    if (!level) return packet;
    gte_ctc2(21, 48); gte_ctc2(22, 0); gte_ctc2(23, 0);
    gte_mtc2(6, 0x6203135Fu);
    gte_mtc2(8, 4096u - ((u32)(level)));
    gte_op(0x780010u);
    mem_w32(packet, mem_r32(ot) | 0x03000000u);
    mem_w32(ot, packet & 0x00FFFFFFu);
    mem_w32(packet + 8, 0xFF88FF60u); mem_w32(packet + 12, 0x00F00140u);
    mem_w32(packet + 4, gte_mfc2(22));
    return packet + 16;
}
