/*
 * ports/exe_e/filters.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/filters.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

static void filter_link(u32 at, u32 next)
{
    for (u32 i = 0; i < 3; ++i) mem_w8(at + i, next >> (8 * i));
}

static u32 filter_offset(u32 xy)
{
    return 0xE5000000u | (xy & 0x7FFu) | (((xy << 5) >> 21) << 11);
}

/* 8008F950 */
u32 framebuffer_filter(u32 ot, u32 packet, u32 offset)
{
    
    const u32 page_y = mem_r32(mem_r32(G_SCENE) + 4) == 0 ? 256u : 0u;
    mem_w32(packet, ((packet + 8) & 0xFFFFFFu) | 0x01000000u);
    mem_w32(packet + 4, 0xE6000001u);
    u32 cursor = packet + 8;
    if (offset) {
        mem_w32(cursor, ((packet + 20) & 0xFFFFFFu) | 0x02000000u);
        mem_w32(cursor + 4, 0xE5000000u | (((page_y + 256) & 256u) << 11));
        mem_w32(cursor + 8, 0);
        cursor += 12;
    }
    for (u32 x = 0; x < 320; x += 256, cursor += 24) {
        mem_w32(cursor, ((cursor + 24) & 0xFFFFFFu) | 0x05000000u);
        mem_w32(cursor + 4, 0xE1000300u | (page_y >> 4) | (x >> 6));
        mem_w32(cursor + 8, 0x66838383u);
        mem_w32(cursor + 12, x);
        mem_w16(cursor + 16, 0);
        mem_w32(cursor + 20, 0x00F00100u);
    }
    u32 tail = cursor - 24;
    if (offset) {
        tail = cursor;
        mem_w32(cursor, 0x02000000u);
        mem_w32(cursor + 8, 0);
        mem_w32(cursor + 4, filter_offset(mem_r32(offset)));
        cursor += 12;
    }
    filter_link(tail, mem_r32(ot));
    filter_link(ot, packet);
    return cursor;
}

/* 8008FAA8 */
u32 framebuffer_blend(u32 ot, u32 packet, u32 offset, s32 level)
{
    
    GUEST_FRAME(frame, 8);
    const s32 fade = ((s32)(4096u - ((u32)(level))));
    for (u32 i = 21; i < 24; ++i) gte_ctc2(i, 0);
    gte_mtc2(6, 0x007F7F7Fu);
    gte_mtc2(8, fade < 0 ? 0u : ((u32)(fade)));
    const u32 page_y = mem_r32(mem_r32(G_SCENE) + 4) == 0 ? 256u : 0u;
    gte_op(0x780010u);
    mem_w32(packet, ((packet + 8) & 0xFFFFFFu) | 0x01000000u);
    mem_w32(packet + 4, 0xE6000001u);
    u32 cursor = packet + 8;
    if (offset) {
        mem_w32(cursor, ((packet + 20) & 0xFFFFFFu) | 0x02000000u);
        mem_w32(cursor + 4, 0xE5000000u | (((page_y + 256) & 256u) << 11));
        mem_w32(cursor + 8, 0);
        cursor += 12;
    }
    const u32 colour = gte_mfc2(22);
    for (u32 x = 0; x < 320; x += 256, cursor += 40) {
        mem_w32(cursor, ((cursor + 40) & 0xFFFFFFu) | 0x09000000u);
        const u32 page = (page_y >> 4) | (x >> 6);
        mem_w32(cursor + 4, 0xE1000340u | page);
        mem_w32(cursor + 20, 0xE1000320u | page);
        mem_w32(cursor + 8, colour | 0x62000000u);
        mem_w32(cursor + 24, colour | 0x66000000u);
        mem_w32(cursor + 28, x);
        mem_w32(cursor + 12, x);
        mem_w16(cursor + 32, 0);
        const u32 size = 0x00F00000u | (x ? 64u : 256u);
        mem_w32(cursor + 36, size);
        mem_w32(cursor + 16, size);
    }
    u32 tail = cursor - 40;
    if (offset) {
        tail = cursor;
        mem_w32(cursor, 0x02000000u);
        mem_w32(cursor + 8, 0);
        mem_w32(cursor + 4, filter_offset(mem_r32(offset)));
        cursor += 12;
    }
    filter_link(tail, mem_r32(ot));
    filter_link(ot, packet);
    return cursor;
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
