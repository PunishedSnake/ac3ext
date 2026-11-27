/*
 * ports/o2_b/debug_export.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/debug_export.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800E5ED0 */
void o2_debug_frame_export(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 rect = FRAME_AT(frame, 16), image = 0x80200000u;
    mem_w32(rect, mem_r32(0x800CCE1Cu));
    mem_w32(rect + 4, mem_r32(0x800CCE20u));
    mem_w32(image, 16); mem_w32(image + 4, 2);
    mem_w32(image + 8, 0x2580C); mem_w32(image + 12, 0);
    mem_w32(image + 16, 0x01E00140);
    mem_w16(rect + 2, 0);
    psx_store_image(rect, image + 20);
    const u32 handle = psx_file_open(0x800CCE24u, 0x202);
    psx_file_write(handle, image, 0x4B014);
    psx_file_close(handle);
}

/* 800EC11C */
void o2_debug_palette_export(u32 index)
{
    
    GUEST_FRAME(frame, 152);
    const u32 header = FRAME_AT(frame, 16), pixels = FRAME_AT(frame, 24), palette = FRAME_AT(frame, 40);
    mem_w32(header, 16); mem_w32(header + 4, 9);
    mem_w32(palette, 0x20C); mem_w16(palette + 4, 0x300);
    mem_w16(palette + 6, 5); mem_w16(palette + 8, 0x100); mem_w16(palette + 10, 1);
    mem_w32(pixels, 0x4C); mem_w16(pixels + 4, 0x380);
    mem_w16(pixels + 6, 0x100); mem_w16(pixels + 8, 4); mem_w16(pixels + 10, 8);
    const u32 name = FRAME_AT(frame, 56);
    for (u32 offset = 0; offset < 24; offset += 4) mem_w32(name + offset, mem_r32(0x800CCE9Cu + offset));
    mem_w16(name + 24, mem_r16(0x800CCEB4u)); mem_w8(name + 26, mem_r8(0x800CCEB6u));
    const u32 digits = name + libc_strlen(name);
    const s32 number = ((s32)(index));
    const s32 thousands = number / 1000, hundreds = number / 100, tens = number / 10;
    mem_w8(digits, ((u32)(thousands)) + 48);
    mem_w8(digits + 1, ((u32)(hundreds - 10 * thousands)) + 48);
    mem_w8(digits + 2, ((u32)(tens - 10 * hundreds)) + 48);
    mem_w8(digits + 3, index - 10u * ((u32)(tens)) + 48);
    mem_w8(digits + 4, 0);
    libc_strcat(name, 0x800CCEB8u);
    const u32 handle = psx_file_open(name, 0x202);
    psx_file_write(handle, header, 8);
    psx_file_write(handle, palette, 12);
    const u32 kPaletteManager = 0x80112DFCu, kAtlas = 428, kTiles = 516;
    psx_file_write(handle, mem_r32(mem_r32(kPaletteManager) + kAtlas) + 4, 512);
    psx_file_write(handle, pixels, 12);
    const u32 atlas = mem_r32(mem_r32(kPaletteManager) + kAtlas);
    psx_file_write(handle, mem_r32(atlas + kTiles + 4 * index), 64);
    psx_file_close(handle);
}
