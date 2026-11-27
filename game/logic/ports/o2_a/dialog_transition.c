/*
 * ports/o2_a/dialog_transition.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/dialog_transition.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_VIEW (0x800BCE48u)

/* 800DCC80 */
void o2_dialog_hangar_fade(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 value = o2_fade_value(1);
    if (o2_fade_state(1) == 2) {
        o2_entry_enter(0, 1); o2_entry_leave(0, 15); o2_hangar_fly();
        const u32 dialog = mem_r32(K_DIALOG);
        mem_w8(dialog + 1, mem_r8(dialog + 1) + 1);
        o2_fade_set(1, 1, 0, 25);
    } else {
        mem_w8(mem_r32(K_VIEW) + 16, value * 143 / 29);
        mem_w8(mem_r32(K_VIEW) + 17, value * 135 / 29);
        mem_w8(mem_r32(K_VIEW) + 18, value * 83 / 29);
        const u32 view = mem_r32(K_VIEW);
        mem_w32(view, mem_r32(view) | 8);
    }
}

/* 800D5BD4 */
void o2_metadata_layout_toggle(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 dialog = mem_r32(K_DIALOG);
    const s32 state = mem_r16s(dialog + 12);
    if (state == 2) mem_w8(dialog + 28, 0);
    else if (state == 0 || state == 1 || state == 3) {
        const u32 normalEntry = state == 0 ? 5 : state == 1 ? 6 : 8;
        const u32 alternateEntry = state == 0 ? 9 : state == 1 ? 10 : 11;
        if (mem_r8(dialog + 28) == 0) {
            o2_entry_reset(2, normalEntry); o2_group_set(2, 16 | (1u << normalEntry));
        }
        if (mem_r8(mem_r32(K_DIALOG) + 28) == 1) {
            o2_entry_reset(2, alternateEntry); o2_group_set(2, 16 | (1u << alternateEntry));
        }
    }
    const u32 current = mem_r32(K_DIALOG);
    mem_w8(current + 28, 1u - mem_r8(current + 28));
}
