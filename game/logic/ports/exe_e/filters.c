/*
 * ports/exe_e/filters.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/filters.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

static u32 filter_offset(u32 xy)
{
    return 0xE5000000u | (xy & 0x7FFu) | (((xy << 5) >> 21) << 11);
}

/* 8008F950 */
u32 framebuffer_filter(u32 ot, u32 packet, u32 offset)
{
    
    const u32 page_y = mem_r32(mem_r32(G_SCENE) + 4) == 0 ? 256u : 0u;
    const u32 run = gr_pos();
    dr_state(0xE6000001u);
    if (offset) dr_state(0xE5000000u | (((page_y + 256) & 256u) << 11));
    for (u32 x = 0; x < 320; x += 256) {
        dr_state(0xE1000300u | (page_y >> 4) | (x >> 6));
        dr_rect(0x66838383u, x, 0x00F00100u);
    }
    if (offset) dr_state(filter_offset(mem_r32(offset)));
    return dr_link(ot, run, packet);
}

/* 8008FAA8 */
u32 framebuffer_blend(u32 ot, u32 packet, u32 offset, s32 level)
{
    
    GUEST_FRAME(frame, 8);
    const s32 fade = ((s32)(4096u - ((u32)(level))));
    geom_far(0, 0, 0);
    const u32 page_y = mem_r32(mem_r32(G_SCENE) + 4) == 0 ? 256u : 0u;
    const u32 run = gr_pos();
    dr_state(0xE6000001u);
    if (offset) dr_state(0xE5000000u | (((page_y + 256) & 256u) << 11));
    const u32 colour = hazed(0x007F7F7Fu, fade < 0 ? 0 : (s16)fade);
    /* darker by as much, in one piece (the original's were as wide as the
     * pages they stood by: the renderer took them for the HUD's, and in 16:9
     * they covered its 4:3 middle alone), and the last picture added */
    dr_state(0xE1000340u | (page_y >> 4));
    dr_rect(colour | 0x62000000u, 0, 0x00F00140u);
    for (u32 x = 0; x < 320; x += 256) {
        dr_state(0xE1000320u | (page_y >> 4) | (x >> 6));
        dr_rect(colour | 0x66000000u, x, 0x00F00000u | (x ? 64u : 256u));
    }
    if (offset) dr_state(filter_offset(mem_r32(offset)));
    return dr_link(ot, run, packet);
}

/* 8008FFAC */
u32 draw_view_filters(u32 context)
{
    
    GUEST_FRAME(frame, 32);
    const u32 scene = mem_r32(G_SCENE), effects = mem_r32(0x800BCF90u);
    u32 mode = ((u32)(mem_r16s(scene + 942)));
    const u32 pad = mem_r16(scene + 96);
    if (mode & 4u) {
        mode &= ~4u;
        mem_w32(effects + 1480, mem_r32(effects + 1480) | 1u);
        mem_w16(scene + 942, mode);
    }
    if (pad & 0x300u) {
        if (pad & 0x200u) mode ^= 1u;
        if (pad & 0x100u) {
            if (mode & 2u) mode |= 4u;
            mode ^= 2u;
        }
        mem_w16(mem_r32(G_SCENE) + 942, mode);
    }
    if (mode & 1u)
        mem_w32(context + 4, framebuffer_filter(mem_r32(context) - 4, mem_r32(context + 4), 0));
    u32 result = mode & 6u;
    if (result) {
        mem_w32(effects + 1480, mem_r32(effects + 1480) | 1u);
        result = mode & 2u;
        if (result) {
            result = noise_overlay_green(mem_r32(context), mem_r32(context + 4), 1024);
            mem_w32(context + 4, result);
        }
    }
    return result;
}
