/*
 * ports/o2_a/selector_images.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/selector_images.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SELECTOR (0x80112DD0u)
#define K_PANEL (0x80112DB8u)

#define K_IMAGE_IDS (516)
#define K_IMAGE_COUNT (596)
#define K_IMAGE_TABLE (468)
#define K_PALETTE_TABLE (476)

#define K_IMAGE_X (960)
#define K_IMAGE_Y (340)
#define K_PALETTE_X (384)

/* 800CF504 */
void o2_selector_image(u32 group, u32 index)
{
    
    GUEST_FRAME(frame, 32);
    const u32 id = mem_r8(mem_r32(K_SELECTOR) + K_IMAGE_IDS + 4 * group + index);
    const u32 tim = mem_r32(mem_r32(mem_r32(K_MENU) + K_IMAGE_TABLE) + 4 * id);
    mem_w32(FRAME_AT(frame, 16), 6);
    o2_upload_tim_positioned(tim, K_IMAGE_X, K_IMAGE_Y, K_PALETTE_X, 6);
}

/* 800CF564 */
void o2_selector_image_column(s32 column)
{
    
    GUEST_FRAME(frame, 48);
    const s32 count = mem_r32s(mem_r32(K_SELECTOR) + K_IMAGE_COUNT), wholeColumns = count / 4;
    const s32 rows = column < wholeColumns ? 4 : count - wholeColumns * 4;
    for (s32 row = 0; row < rows; ++row) {
        const u32 index = ((u32)(column)) * 4 + ((u32)(row));
        const u32 selector = mem_r32(K_SELECTOR);
        if (((s32)(index)) < mem_r32s(selector + K_IMAGE_COUNT)) {
            const u32 id = mem_r8(selector + K_IMAGE_IDS + index);
            const u32 tim = mem_r32(mem_r32(mem_r32(K_MENU) + K_IMAGE_TABLE) + 4 * id);
            mem_w32(FRAME_AT(frame, 16), 6);
            o2_upload_tim_positioned(tim, K_IMAGE_X, K_IMAGE_Y + 18 * ((u32)(row)), K_PALETTE_X, 6);
        }
    }
}

/* 800CF640 */
void o2_selector_palette(u32 index)
{
    
    GUEST_FRAME(frame, 32);
    const u32 selector = mem_r32(K_SELECTOR), relative = index + 4 * mem_r8(selector + 2);
    if (((s32)(relative)) < mem_r32s(selector + K_IMAGE_COUNT)) {
        const u32 id = mem_r8(selector + K_IMAGE_IDS + relative);
        const u32 tim = mem_r32(mem_r32(mem_r32(K_MENU) + K_PALETTE_TABLE) + 4 * id);
        mem_w32(FRAME_AT(frame, 16), 1);
        o2_upload_tim_positioned(tim, K_IMAGE_X, 256, 768, 1);
    }
}

/* 800D0970 */
void o2_panel_palette(u32 index)
{
    
    GUEST_FRAME(frame, 32);
    const u32 panel = mem_r32(K_PANEL), relative = index + 4 * mem_r8(panel + 2);
    const u32 aircraft = mem_r8(panel + 4 + relative);
    const u32 palette = mem_r8(0x80109E28u + 8 * aircraft + 5);
    const u32 tim = mem_r32(mem_r32(mem_r32(K_MENU) + K_PALETTE_TABLE) + 4 * palette);
    mem_w32(FRAME_AT(frame, 16), 1);
    o2_upload_tim_positioned(tim, K_IMAGE_X, 256, 768, 1);
}

/* 800D0830 */
void o2_panel_image_column(s32 column)
{
    
    GUEST_FRAME(frame, 64);
    const s32 count = mem_r32s(mem_r32(K_PANEL) + 184), fullColumns = count / 4;
    const s32 rows = column < fullColumns ? 4 : count - fullColumns * 4;
    for (s32 row = 0; row < rows; ++row) {
        const u32 index = ((u32)(column)) * 4 + ((u32)(row));
        u32 aircraft = mem_r8(mem_r32(K_PANEL) + 4 + index);
        u32 tim = mem_r32(mem_r32(mem_r32(K_MENU) + K_IMAGE_TABLE) + 4 * aircraft - 104);
        mem_w32(FRAME_AT(frame, 16), 6);
        o2_upload_tim_positioned(tim, 960, 340 + 18 * ((u32)(row)), 384, 6);
        aircraft = mem_r8(mem_r32(K_PANEL) + 4 + index);
        const u32 secondTable = mem_r32(mem_r32(K_MENU) + 472);
        const u32 palette = mem_r8(0x80109E28u + 8 * aircraft + 5);
        tim = mem_r32(secondTable + 4 * palette);
        mem_w32(FRAME_AT(frame, 16), 6);
        o2_upload_tim_positioned(tim, 992, 340 + 18 * ((u32)(row)), 384, 6);
    }
}
