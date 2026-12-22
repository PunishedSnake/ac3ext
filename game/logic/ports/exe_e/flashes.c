/*
 * ports/exe_e/flashes.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/flashes.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 800939D4 */
u32 effect_letterbox(u32 ot, u32 packet, s32 level)
{
    
    if (level <= 0) return packet;
    const s32 easing = level < 4096 ? mem_r16s(0x800B7104u + 4 * ((u32)(level >> 2))) : 4096;
    const s32 top = 32 * easing >> 12, bottom = 48 * easing >> 12;
    const u32 page_y = mem_r32(mem_r32(G_SCENE) + 4) ? 256 : 0;
    u32 run = gr_pos();
    dr_state(0xE3000000u | (((page_y + top) & 1023) << 10));
    dr_state(0xE400013Fu | (((page_y + 239 - bottom) & 1023) << 10));
    packet = dr_link(ot + 16380, run, packet);
    run = gr_pos();
    dr_state(0xE3000000u | (page_y << 10));
    dr_state(0xE400013Fu | ((page_y + 239) << 10));
    dr_rect(0x60000000u, 0, ((u32)top << 16) | 320);
    dr_rect(0x60000000u, dr_pt(0, 240 - bottom), ((u32)bottom << 16) | 320);
    return dr_link(ot + 4, run, packet);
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
    gte_op(0x780010u);
    const u32 run = gr_pos();
    dr_state(0xE1000200u | (mode << 5));
    dr_rect(gte_mfc2(22), mem_r32(rect), mem_r32(rect + 4));
    return dr_link(ot, run, packet);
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
    const u32 run = gr_pos();
    dr_state(0xE6000001u);
    return dr_link(ot, run, tail);
}

/* 80093C90 */
u32 effect_red_flash(u32 ot, u32 packet, s32 level)
{
    
    if (!level) return packet;
    gte_ctc2(21, 48); gte_ctc2(22, 0); gte_ctc2(23, 0);
    gte_mtc2(6, 0x6203135Fu);
    gte_mtc2(8, 4096u - ((u32)(level)));
    gte_op(0x780010u);
    const u32 run = gr_pos();
    dr_rect(gte_mfc2(22), 0xFF88FF60u, 0x00F00140u);
    return dr_link(ot, run, packet);
}
