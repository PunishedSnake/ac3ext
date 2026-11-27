/*
 * ports/o2_a/metadata_layout.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/metadata_layout.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_SCREENS (0x80112DC0u)

/* 800D4D20 */
void o2_metadata_layout_reset(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 original = mem_r32(K_DIALOG);
    mem_w8(original + 30, 0);
    const u32 current = mem_r32(K_DIALOG);
    mem_w32(original + 16, 1); mem_w8(current + 31, 0);
    for (u32 i = 0; i < 15; ++i) mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 8 + i, 0);
    void open_category(u32 compactEntry, u32 fullEntry, u32 compactMask, u32 fullMask) {
        o2_entry_reset(2, 4);
        const bool compact = mem_r8(mem_r32(K_DIALOG) + 28) != 0;
        o2_entry_reset(2, compact ? compactEntry : fullEntry);
        o2_group_set(2, compact ? compactMask : fullMask);
    }
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 0) open_category(5, 9, 0x30, 0x210);
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 1) open_category(6, 10, 0x50, 0x410);
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 2) {
        o2_entry_reset(2, 4); o2_entry_reset(2, 7); o2_group_set(2, 0x90);
        mem_w8(mem_r32(K_DIALOG) + 28, 1);
    }
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 3) {
        open_category(8, 11, 0x110, 0x810);
        o2_fade_set(4, 2, 10, 10); o2_fade_set(5, 2, 10, 10);
        o2_fade_set(6, 0, 0, 0); o2_fade_set(7, 0, 0, 0); o2_fade_set(2, 0, 0, 0);
    }
    o2_fade_set(1, 0, 0, 0);
}
