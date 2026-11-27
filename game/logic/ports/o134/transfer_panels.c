/*
 * ports/o134/transfer_panels.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/transfer_panels.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800DD9D0u)

#define K_SELECTED_CARD (90)
#define K_SUBSTATE (76)
#define K_TIMER (78)

/* 800D06D4 */
u32 o1_account_free_blocks_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 free = t1_card_free(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD));
    if (free == -1) return 1;
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER);
    if (free >= 2) { mem_w16(state + K_TIMER, timer + 2); return timer + 2; }
    mem_w16(state + K_TIMER, timer + 1);
    o1_animation_command(1, 34); o1_animation_history_push(30);
    return o1_screen_text_select(0x20016);
}

/* 800D0848 */
u32 o1_account_file_create_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 result = ((s32)(o1_card_file_create(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD))));
    if (result == 1) {
        const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
        mem_w16(state + K_TIMER, timer); return timer;
    }
    if (result != -1) return 0xFFFFFFFFu;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 3);
    o1_animation_command(1, 35); o1_animation_history_push(32);
    return o1_screen_text_select(0x20016);
}

/* 800D08DC */
u32 o1_account_header_write_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 result = t1_save_header(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD), 1);
    if (result == -1) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 2);
        o1_animation_command(1, 35); o1_animation_history_push(32); o1_screen_text_select(0x20016);
    }
    if (result != 1) return 1;
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w16(state + K_TIMER, timer); return timer;
}

/* 800D0978 */
u32 o1_account_empty_directory_write_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 result = t1_save_dir(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD), -1, 1);
    if (result == -1) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
        o1_animation_command(1, 35); o1_animation_history_push(32); o1_screen_text_select(0x20016);
    }
    if (result == 1) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 16); mem_w16(state + K_TIMER, 0);
    }
    return 16;
}

/* 800D0B0C */
u32 o1_account_directory_read_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 result = t1_save_read_dir(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD), 1);
    if (result == -1 || result == 2) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 2);
        o1_animation_command(1, result == -1 ? 35 : 37); o1_screen_text_select(0x20056);
        o1_animation_history_push(32); o1_animation_command(4, 21);
    }
    if (result == 1) {
        const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
        mem_w16(state + K_TIMER, timer); return timer;
    }
    return 1;
}

/* 800D0BFC */
u32 o1_account_pilots_read_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 result = t1_save_read_pilots(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD), 1);
    if (result == -1 || result == 2) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
        o1_animation_command(1, result == -1 ? 35 : 37);
        if (result == 2) o1_text_item_enable(6);
        o1_screen_text_select(0x20056); o1_animation_history_push(32); o1_animation_command(4, 21);
    }
    if (result == 1) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 16); mem_w16(state + K_TIMER, 0);
    }
    return 16;
}

/* 800D23CC */
u32 o1_save_directory_read_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 result = t1_save_read_dir(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD), 1);
    if (result == -1 || result == 2) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 2);
        o1_animation_command(1, result == -1 ? 14 : 8); o1_animation_history_push(6);
    }
    if (result != 1) return 1;
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w16(state + K_TIMER, timer); return timer;
}

/* 800D248C */
u32 o1_save_pilots_read_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 result = t1_save_read_pilots(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD), 1);
    if (result == -1 || result == 2) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
        o1_animation_command(1, result == -1 ? 14 : 8); o1_animation_history_push(6);
        mem_w8(mem_r32(K_STATE) + 208, 1);
    }
    if (result == 1) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 7); mem_w16(state + K_TIMER, 0);
    }
    return 7;
}
