/*
 * ports/o2_a/dialog_presets.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/dialog_presets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)

#define K_FIRST_LABELS (52)
#define K_SECOND_LABELS (68)
#define K_THIRD_LABELS (84)

#define K_FIRST_PALETTE (136)
#define K_THIRD_PALETTE (144)

#define K_FIRST_OPTIONS (160)
#define K_THIRD_OPTIONS (168)

#define K_UNLOCK_FIRST (180)
#define K_UNLOCK_SECOND (181)

#define K_COLOUR_GREY (236)
#define K_COLOUR_NEUTRAL (240)
#define K_COLOUR_DARK (244)
#define K_COLOUR_LIGHT (248)

/* 800D180C */
void o2_dialog_preset_full(void)
{
    
    const u8 labels[] = {4, 7, 8, 11, 10, 9, 20, 5, 6, 14, 16, 12, 13, 18, 19};
    const u32 table = mem_r32(K_DIALOG) + 36;
    for (u32 i = 0; i < sizeof(labels); ++i) mem_w8(table + i, labels[i]);
    const u32 palette = mem_r32(K_DIALOG) + 132;
    mem_w8(palette, 0); mem_w8(palette + 1, 2); mem_w8(palette + 2, 8); mem_w8(palette + 3, 10);
    const u32 options = mem_r32(K_DIALOG) + 156;
    mem_w8(options, 1); mem_w8(options + 1, 0); mem_w8(options + 2, 0); mem_w8(options + 3, 0);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_SECOND, 1);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_FIRST, 1);
}

/* 800D18E4 */
void o2_dialog_preset_first(void)
{
    
    const u8 labels[] = {20, 14, 1, 5, 4, 0, 20, 20, 13, 16, 7, 12, 6, 20, 20};
    const u32 table = mem_r32(K_DIALOG) + K_FIRST_LABELS;
    for (u32 i = 0; i < sizeof(labels); ++i) mem_w8(table + i, labels[i]);
    const u32 palette = mem_r32(K_DIALOG) + K_FIRST_PALETTE;
    mem_w8(palette, 12); mem_w8(palette + 1, 12); mem_w8(palette + 2, 12); mem_w8(palette + 3, 2);
    const u32 options = mem_r32(K_DIALOG) + K_FIRST_OPTIONS;
    for (u32 i = 0; i < 4; ++i) mem_w8(options + i, 0);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_SECOND, 1);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_FIRST, 1);
}

/* 800D19A8 */
void o2_dialog_preset_second(void)
{
    
    const u8 labels[] = {4, 7, 1, 3, 2, 0, 20, 5, 6, 14, 16, 12, 13, 20, 19};
    const u32 table = mem_r32(K_DIALOG) + K_SECOND_LABELS;
    for (u32 i = 0; i < sizeof(labels); ++i) mem_w8(table + i, labels[i]);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_SECOND, 1);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_FIRST, 1);
}

/* 800D1A3C */
void o2_dialog_preset_third(void)
{
    
    const u8 labels[] = {20, 20, 8, 11, 10, 9, 20, 20, 20, 16, 13, 14, 12, 20, 19};
    const u32 table = mem_r32(K_DIALOG) + K_THIRD_LABELS;
    for (u32 i = 0; i < sizeof(labels); ++i) mem_w8(table + i, labels[i]);
    const u32 palette = mem_r32(K_DIALOG) + K_THIRD_PALETTE;
    mem_w8(palette, 6); mem_w8(palette + 1, 4); mem_w8(palette + 2, 0); mem_w8(palette + 3, 2);
    const u32 options = mem_r32(K_DIALOG) + K_THIRD_OPTIONS;
    mem_w8(options, 0); mem_w8(options + 1, 0); mem_w8(options + 2, 1); mem_w8(options + 3, 0);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_SECOND, 1);
    mem_w8(mem_r32(K_DIALOG) + K_UNLOCK_FIRST, 1);
}

/* 800D911C */
void o2_dialog_colours_reset(void)
{
    
    for (u32 i = 0; i < 4; ++i) {
        mem_w8(mem_r32(K_DIALOG) + K_COLOUR_GREY + i, 136);
        mem_w8(mem_r32(K_DIALOG) + K_COLOUR_NEUTRAL + i, 128);
        mem_w8(mem_r32(K_DIALOG) + K_COLOUR_DARK + i, 16);
        mem_w8(mem_r32(K_DIALOG) + K_COLOUR_LIGHT + i, 240);
    }
    mem_w8(mem_r32(K_DIALOG) + 282, 240);
    mem_w8(mem_r32(K_DIALOG) + 283, 110);
    mem_w8(mem_r32(K_DIALOG) + 284, 0);
    mem_w8(mem_r32(K_DIALOG) + 286, 240);
    mem_w8(mem_r32(K_DIALOG) + 287, 110);
    mem_w8(mem_r32(K_DIALOG) + 288, 0);
    const u32 selection = mem_r32(K_DIALOG);
    mem_w8(selection + 289, 0); mem_w8(selection + 285, 0);
    const u32 dialog = mem_r32(K_DIALOG);
    const u32 stage = mem_r8(dialog + 1);
    mem_w32(dialog + 252, 0);
    mem_w8(dialog + 1, stage + 1);
}

/* 800D2FA8 */
void o2_dialog_page_after_fade(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_fade_state(1) != 0 || mem_r16s(mem_r32(K_MENU) + 454) != 0) return;
    const u32 dialog = mem_r32(K_DIALOG);
    const u32 choice = mem_r8(dialog + 5);
    if (choice == 0) {
        mem_w8(dialog + 1, 1);
        o2_fade_set(1, 1, 0, 40);
        o2_group_set(2, 1);
        return;
    }
    if (choice == 1) mem_w8(dialog, 7);
    u32 current = mem_r32(K_DIALOG);
    u32 selected = mem_r8(current + 5);
    if (selected == 2) {
        mem_w8(current, 8);
        current = mem_r32(K_DIALOG);
        selected = mem_r8(current + 5);
    }
    if (selected == 3) mem_w8(current, 9);
    mem_w8(mem_r32(K_DIALOG) + 1, 0);
}
