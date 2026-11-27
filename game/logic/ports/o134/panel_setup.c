/*
 * ports/o134/panel_setup.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/panel_setup.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800DD9D0u)
#define K_SCREENS (0x800DD9DCu)

#define K_TIMER (78)
#define K_SUBSTATE (76)
#define K_PROGRESS (72)

/* 800CF750 */
u32 o1_title_panel15_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(15); o1_screen_text_select(0x8010);
    o1_animation_command(1, 20); o1_marker_set(64, 50, 0, 0);
    return o1_animation_history_push(19);
}

/* 800CFA34 */
u32 o1_title_panel16_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_screen_text_select(0x10016);
    o1_animation_command(1, 19); o1_marker_set(64, 50, 1, 0);
    return o1_animation_history_push(20);
}

/* 800CF004 */
u32 o1_title_panel14_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    const u32 timer = mem_r16(state + K_TIMER) + 1;
    mem_w32(state + K_PROGRESS, 0); mem_w16(state + K_TIMER, timer);
    o1_text_item_enable(14); o1_screen_text_select(0x4016);
    o1_animation_command(1, 18); o1_marker_set(64, 50, 1, 0);
    return o1_animation_history_push(18);
}

/* 800DA7A8 */
u32 o1_text_item_reverse(u32 index)
{
    
    GUEST_FRAME(frame, 32);
    const u32 item = mem_r32(mem_r32(K_SCREENS) + 32) + 12 * index;
    const u32 reversed = ((u32)(((s16)(0u - mem_r16(item + 8)))));
    const u32 x = ((u32)(mem_r16s(item + 4))), y = ((u32)(mem_r16s(item + 6)));
    mem_w32(FRAME_AT(frame, 16), reversed);
    return o1_text_item_set(index, 2, x, y, reversed);
}

/* 800CEB20 */
u32 o1_title_panel12_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(12); o1_screen_text_select(0x105E);
    o1_animation_command(1, 16); o1_animation_command(4, 22);
    o1_marker_set(111, 150, 1, 0);
    return o1_animation_history_push(14);
}

/* 800CEECC */
u32 o1_title_panel13_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w32(state + 80, 0); mem_w32(state + K_PROGRESS, 0); mem_w16(state + K_TIMER, timer);
    o1_text_item_enable(13); o1_screen_text_select(0x2056);
    o1_animation_command(1, 17); o1_animation_command(4, 23);
    o1_marker_set(64, 50, 1, 0);
    return o1_animation_history_push(17);
}

/* 800CFBD0 */
u32 o1_title_panel_choice_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (!(buttons & 48)) return 0;
    const bool confirm = (buttons & 16) != 0;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_SUBSTATE, confirm ? 9 : 8); mem_w16(state + K_TIMER, 0);
    return sound_play(confirm ? 89 : 59);
}

/* 800DA418 */
u32 o1_animation_setup(u32 directory)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(0x800DDA68u, mem_alloc(12));
    const u32 commands = ld_relocate_dir(directory);
    mem_w32(mem_r32(0x800DDA68u) + 8, commands);
    for (u32 i = 0; i < 8; ++i) mem_w8(mem_r32(0x800DDA68u) + i, 0);
    return o1_menu_delay();
}

/* 800CEC70 */
u32 o1_title_panel10_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w32(state + K_PROGRESS, 0); mem_w16(state + K_TIMER, timer);
    o1_text_item_enable(10); o1_screen_text_select(1086); o1_fade_set(15, 1, 0, 60);
    o1_animation_command(1, 11); o1_animation_command(4, 6);
    o1_marker_set(64, 50, 1, 0);
    return o1_animation_history_push(16);
}

/* 800D1080 */
u32 o1_account_panel21_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(21); o1_screen_text_select(0x200056);
    o1_animation_command(1, 38); o1_animation_command(4, 24);
    o1_fade_set(mem_r8(mem_r32(K_STATE) + 93) + 6, 1, 0, 10);
    o1_marker_mode(2);
    return o1_animation_history_push(33);
}

/* 800CE518 */
u32 o1_title_panel11_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w16(state + 16, 0); mem_w32(state + K_PROGRESS, 0); mem_w16(state + K_TIMER, timer);
    o1_text_item_enable(11); o1_text_item_enable(6); o1_screen_text_select(0x85E);
    o1_fade_set(15, 1, 0, 60); o1_animation_command(1, 15); o1_animation_command(4, 22);
    o1_marker_set(111, 150, 1, 1);
    return o1_animation_history_push(14);
}

/* 800D0DC8 */
u32 o1_account_panel20_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w32(state + K_PROGRESS, 0); mem_w16(state + K_TIMER, timer);
    o1_text_item_enable(20); o1_screen_text_select(0x100056);
    o1_animation_command(1, 36); o1_animation_command(4, 22); o1_marker_mode(1);
    mem_w8(mem_r32(K_STATE) + 210, 0); o1_marker_set(64, 50, 1, 0);
    return o1_animation_history_push(31);
}

/* 800D02DC */
u32 o1_account_missing_panel_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o1_animation_command(1, 26);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + 90)) != 1) {
        mem_w16(mem_r32(K_STATE) + K_SUBSTATE, 13); return 13;
    }
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(17); o1_screen_text_select(0x20056);
    o1_animation_command(1, 28); o1_animation_command(4, 21);
    return o1_animation_history_push(26);
}

/* 800CFB2C */
u32 o1_title_panel17_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(17); o1_screen_text_select(0x20056);
    o1_fade_set(2, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    o1_animation_command(2, 1); o1_animation_command(1, 22); o1_animation_command(4, 22);
    o1_marker_set(64, 50, 1, 0); o1_animation_history_push(21);
    mem_w8(mem_r32(K_STATE) + 209, 1);
    return 1;
}

/* 800D255C */
u32 o1_card_save_prompt_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 status = t1_card_status(mem_r8(mem_r32(K_STATE) + 90));
    mem_w8(mem_r32(K_STATE) + 208, 1);
    const bool unavailable = status == 2 || status == 6;
    if (!unavailable && !(mem_r32(mem_r32(G_SCENE) + 300) & 32)) return 0;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_SUBSTATE, unavailable ? 0 : 2); mem_w16(state + K_TIMER, 0);
    if (!unavailable) sound_play(89);
    const u32 current = unavailable ? state : mem_r32(K_STATE);
    mem_w8(current + 208, 0);
    return current;
}

/* 800D9024 */
u32 o1_line_packet(u32 description, u32 packet, u32 orderingTable)
{
    
    mem_w8(packet + 3, 3); mem_w8(packet + 7, 0x40);
    mem_w8(packet + 7, mem_r8(description + 11) ? 0x42 : 0x40);
    for (u32 i = 0; i < 3; ++i) mem_w8(packet + 4 + i, mem_r8(description + 8 + i));
    for (u32 i = 0; i < 3; ++i) mem_w16(packet + 8 + 2 * i, mem_r16(description + 2 * i));
    const u32 y1 = mem_r16(description + 6), header = mem_r32(packet);
    mem_w16(packet + 14, y1);
    mem_w32(packet, (header & 0xFF000000u) | (mem_r32(orderingTable) & 0x00FFFFFFu));
    mem_w32(orderingTable, (mem_r32(orderingTable) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    return packet + 16;
}
