/*
 * ports/o2_b/brief_commands.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/brief_commands.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEFING (0x80112DB0u)
#define K_CURSOR (20)

#define K_IMAGE_RECTS (5200)
#define K_PANEL_RECORDS (1324)

static u32 take_command(u32 bytes)
{
    const u32 briefing = mem_r32(K_BRIEFING), command = mem_r32(briefing + K_CURSOR);
    mem_w32(briefing + K_CURSOR, command + bytes);
    return command;
}

static u32 command_record(u32 command, u32 base, u32 stride)
{
    return mem_r32(K_BRIEFING) + base + stride * ((u32)(mem_r16s(command)));
}

static u32 expand_rect(u32 record, u32 command)
{
    mem_w16(record, 1);
    for (u32 time = 2; time <= 6; time += 2) mem_w16(record + time, mem_r16(command + time));
    mem_w16(record + 8, mem_r16(command + 8) + mem_r16s(command + 12) / 2);
    const s32 height = mem_r16s(command + 14);
    const u32 y = mem_r16(command + 10);
    mem_w16(record + 12, 1); mem_w16(record + 14, 2);
    mem_w16(record + 10, y + height / 2 - 1);
    for (u32 half = 0; half < 4; ++half) mem_w16(record + 16 + 2 * half, mem_r16(command + 8 + 2 * half));
    return mem_r16(command + 14);
}

static u32 collapse_rect(u32 record, u32 command)
{
    mem_w16(record, 4); mem_w16(record + 2, mem_r16(command + 2));
    const u32 x = mem_r16(record + 16), width = mem_r16(record + 20), height = mem_r16(record + 22);
    mem_w16(record + 4, mem_r16(command + 4));
    const u32 endTime = mem_r16(command + 6), y = mem_r16(record + 18);
    mem_w16(record + 8, x); mem_w16(record + 10, y);
    mem_w16(record + 12, width); mem_w16(record + 14, height);
    mem_w16(record + 20, 1); mem_w16(record + 22, 2);
    mem_w16(record + 16, x + ((s16)(width)) / 2);
    const u32 bottom = y + ((s16)(height)) / 2 - 1;
    mem_w16(record + 6, endTime); mem_w16(record + 18, bottom);
    return bottom;
}

/* 800ED190 */
u32 o2_brief_image_style_command(void)
{
    
    const u32 command = take_command(16), record = command_record(command, K_IMAGE_RECTS, 32);
    for (u32 half = 0; half < 4; ++half) mem_w16(record + 24 + 2 * half, mem_r16(command + 8 + 2 * half));
    const s32 mode = mem_r16s(command + 2);
    const u32 abr = mem_r16(command + 2) < 4 ? ((u32)(mode)) : 0;
    const u32 page = 0x11Du | ((abr & 3) << 5);
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 packet = command_record(command, 3916 + 640 * buffer, 40);
        mem_w8(packet + 3, 9); mem_w8(packet + 7, mode == -1 ? 0x2Cu : 0x2Eu);
        mem_w8(packet + 4, mem_r8(command + 4)); mem_w8(packet + 5, mem_r8(command + 5));
        mem_w16(packet + 22, page); mem_w16(packet + 14, 0);
        mem_w8(packet + 6, mem_r8(command + 6));
    }
    return 0;
}

/* 800ED2B4 */
u32 o2_brief_image_expand_command(void)
{
    
    const u32 command = take_command(16);
    return expand_rect(command_record(command, K_IMAGE_RECTS, 32), command);
}

/* 800ED398 */
u32 o2_brief_image_collapse_command(void)
{
    
    const u32 command = take_command(16);
    return collapse_rect(command_record(command, K_IMAGE_RECTS, 32), command);
}

/* 800ED498 */
u32 o2_brief_panel_texture_command(u32 inheritedScale)
{
    
    const u32 command = take_command(24), record = command_record(command, K_PANEL_RECORDS, 160);
    mem_w16(record + 24, mem_r16(command + 16));
    const u32 mode = mem_r8(command + 23), scale = mode == 0 ? 4u : mode == 1 ? 2u : mode == 2 ? 1u : inheritedScale;
    const u32 cel = record + 32;
    const u32 startU = (mem_r16(command + 4) & 63) * scale;
    const s32 transparency = mem_r16s(command + 2);
    mem_w16(cel, startU);
    mem_w16(cel + 2, mem_r8(command + 6));
    mem_w16(cel + 4, ((u32)(mem_r16s(command + 8))) * scale);
    mem_w16(cel + 6, mem_r16(command + 10));
    const u32 flags = mem_r16(command + 6);
    const u32 page = ((mem_r8(command + 23) & 3) << 7) | ((mem_r16(command + 2) & 3) << 5) |
                     ((flags & 0x100) >> 4) | ((mem_r16(command + 4) & 0x3FF) >> 6) | ((flags & 0x200) << 2);
    mem_w16(cel + 8, page);
    mem_w16(cel + 10, (mem_r16(command + 14) << 6) | ((mem_r16(command + 12) >> 4) & 63));
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(cel + 12 + channel, mem_r8(command + 20 + channel));
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 packet = command_record(command, 44 + 640 * buffer, 40);
        mem_w8(packet + 3, 9); mem_w8(packet + 7, transparency == -1 ? 0x2Cu : 0x2Eu);
        for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, mem_r8(command + 20 + channel));
        mem_w16(packet + 22, mem_r16(cel + 8)); mem_w16(packet + 14, mem_r16(cel + 10));
        for (u32 point = 0; point < 4; ++point) {
            mem_w8(packet + 12 + 8 * point, mem_r8(cel) + ((point & 1) ? mem_r8(cel + 4) - 1u : 0u));
            mem_w8(packet + 13 + 8 * point, mem_r8(cel + 2) + ((point & 2) ? mem_r8(cel + 6) - 1u : 0u));
        }
    }
    return 0;
}

/* 800ED6E8 */
u32 o2_brief_panel_expand_command(void)
{
    
    const u32 command = take_command(16);
    return expand_rect(command_record(command, K_PANEL_RECORDS, 160), command);
}

/* 800ED7D4 */
u32 o2_brief_panel_move_command(void)
{
    
    const u32 command = take_command(16), record = command_record(command, K_PANEL_RECORDS, 160);
    mem_w16(record, 3); mem_w16(record + 2, mem_r16(command + 2));
    const u32 x = mem_r16(record + 16), width = mem_r16(record + 20), height = mem_r16(record + 22);
    mem_w16(record + 4, mem_r16(command + 4));
    const u32 endTime = mem_r16(command + 6), y = mem_r16(record + 18);
    mem_w16(record + 8, x); mem_w16(record + 12, width); mem_w16(record + 14, height);
    mem_w16(record + 10, y); mem_w16(record + 6, endTime);
    for (u32 half = 0; half < 4; ++half) mem_w16(record + 16 + 2 * half, mem_r16(command + 8 + 2 * half));
    return mem_r16(command + 14);
}

/* 800ED880 */
u32 o2_brief_panel_collapse_command(void)
{
    
    const u32 command = take_command(16);
    return collapse_rect(command_record(command, K_PANEL_RECORDS, 160), command);
}

/* 800ED958 */
u32 o2_brief_panel_cel_command(void)
{
    
    const u32 command = take_command(24);
    const u32 cel = command_record(command, K_PANEL_RECORDS, 160) + 32 +
                    16 * ((u32)(mem_r16s(command + 16)));
    const u32 startU = (mem_r16(command + 4) & 63) * 4;
    const bool semi = mem_r16s(command + 2) != -1;
    mem_w16(cel, startU);
    mem_w16(cel + 2, mem_r8(command + 6));
    mem_w16(cel + 4, ((u32)(mem_r16s(command + 8))) * 4);
    mem_w16(cel + 6, mem_r16(command + 10));
    const u32 flags = mem_r16(command + 6);
    const u32 page = ((mem_r8(command + 23) & 3) << 7) | (semi ? 32u : 0u) |
                     ((flags & 0x100) >> 4) | ((flags & 0x200) << 2) | ((mem_r16(command + 4) & 0x3FF) >> 6);
    mem_w16(cel + 8, page);
    mem_w16(cel + 10, (mem_r16(command + 14) << 6) | ((mem_r16(command + 12) >> 4) & 63));
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(cel + 12 + channel, mem_r8(command + 20 + channel));
    return mem_r8(command + 22);
}

/* 800EDA60 */
u32 o2_brief_panel_flipbook_command(void)
{
    
    const u32 command = take_command(4), record = command_record(command, K_PANEL_RECORDS, 160);
    mem_w16(record, 5);
    const u32 interval = mem_r16(command + 2);
    const u32 rect[] = {mem_r16(record + 16), mem_r16(record + 18), mem_r16(record + 20), mem_r16(record + 22)};
    mem_w16(record + 28, 0); mem_w16(record + 30, 0); mem_w16(record + 26, interval);
    for (u32 half = 0; half < 4; ++half) mem_w16(record + 8 + 2 * half, rect[half]);
    return interval;
}

/* 800EDAD4 */
u32 o2_brief_image_layout_command(u32 returnAddress)
{
    
    GUEST_FRAME(frame, 64);
    mem_w32(FRAME_AT(frame, 56), returnAddress);
    const u32 briefing = mem_r32(K_BRIEFING), command = take_command(20);
    const u32 image = FRAME_AT(frame, 24), uv = FRAME_AT(frame, 32), palette = FRAME_AT(frame, 40), screen = FRAME_AT(frame, 48);
    for (u32 half = 0; half < 4; ++half) mem_w16(image + 2 * half, mem_r16(command + 2 * half));
    for (u32 half = 0; half < 4; ++half) mem_w16(uv + 2 * half, mem_r16(command + 2 * half));
    mem_w16(palette, mem_r16(command + 12)); mem_w16(palette + 2, mem_r16(command + 14));
    mem_w16(palette + 4, 256); mem_w16(palette + 6, 1);
    mem_w16(screen, mem_r16(command + 16)); mem_w16(screen + 2, mem_r16(command + 18));
    mem_w16(screen + 4, mem_r16(command + 4)); mem_w16(screen + 6, ((u32)(mem_r16s(command + 6))) * 2);
    const u32 pack = mem_r32(briefing + 3892);
    mem_w32(FRAME_AT(frame, 16), pack);
    return o2_image_open(image, uv, palette, screen, pack, mem_r32s(FRAME_AT(frame, 20)));
}
