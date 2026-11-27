/*
 * ports/o134/card_choices.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/card_choices.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800DD9D0u)

#define K_SUBSTATE (76)
#define K_TIMER (78)
#define K_SELECTED_SLOT (90)

#define K_CONFIRM (16)
#define K_CANCEL (32)
#define K_FORMAT (64)

static bool cardUnavailable(s32 status)
{ return status == 2 || status == 6; }

/* 800CFC94 */
u32 o1_title_new_account_choice(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (!(buttons & (K_CONFIRM | K_CANCEL))) return 0x800E0000u;
    const bool confirmed = (buttons & K_CONFIRM) != 0;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_SUBSTATE, confirmed ? 19 : 0); mem_w16(state + K_TIMER, 0);
    if (confirmed) {
        t1_stats_reset(); mem_w16(mem_r32(G_SCENE) + 2388, 2);
        const u32 clock = t1_clock();
        mem_w32(mem_r32(G_SCENE) + 2408, clock); o1_save_name_to_scene();
    }
    return sound_play(confirmed ? 89 : 59);
}

/* 800CEF44 */
u32 o1_title_button_choice(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 scene = mem_r32(G_SCENE), enabled = mem_r32(scene + 296), pressed = mem_r32(scene + 300);
    if ((enabled & pressed & K_CONFIRM) || (enabled & pressed & K_CANCEL)) {
        const bool confirmed = (enabled & pressed & K_CONFIRM) != 0;
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, confirmed ? 4 : 7); mem_w16(state + K_TIMER, 0);
        sound_play(confirmed ? 89 : 59);
    }
    const u32 state = mem_r32(K_STATE), progress = mem_r32(state + 72) + 1;
    mem_w32(state + 72, progress);
    return progress;
}

/* 800D1488 */
u32 o1_account_create_choice(void)
{
    
    GUEST_FRAME(frame, 32);
    if (cardUnavailable(t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_SLOT)))) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 9); mem_w16(state + K_TIMER, 0); return 9;
    }
    o1_animation_command(1, 40);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & K_CONFIRM) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 19); mem_w16(state + K_TIMER, 0);
        t1_stats_reset();
        const u32 scene = mem_r32(G_SCENE);
        mem_w16(scene + 2388, 2); mem_w16(mem_r32(K_STATE) + 16, 0);
        return scene;
    }
    if (buttons & K_CANCEL) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 11); mem_w16(state + K_TIMER, 0);
    }
    return 11;
}

/* 800D1CF0 */
u32 o1_saved_account_chooser_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(8); o1_screen_text_select(318); o1_fade_set(4, 1, 0, 60);
    o1_animation_command(1, 3); o1_animation_command(4, 2); o1_animation_history_push(4);
    mem_w8(mem_r32(K_STATE) + 209, 0);
    if (first == 5) {
        if (second == 5) return 5;
        const u32 current = mem_r32(K_STATE);
        mem_w8(current + K_SELECTED_SLOT, 0); return current;
    }
    if (second == 5) mem_w8(mem_r32(K_STATE) + K_SELECTED_SLOT, 1);
    return 1;
}

/* 800D1C18 */
u32 o1_cards_unavailable_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (!cardUnavailable(first) || !cardUnavailable(second)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 0); mem_w16(state + K_TIMER, 0); mem_w8(state + 208, 0);
        o1_animation_command(1, 7);
        return o1_animation_command(4, 5);
    }
    if (!(mem_r32(mem_r32(G_SCENE) + 300) & K_CANCEL)) return 0;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 12, 2); mem_w16(state + 14, 0);
    o1_screen_text_select(158); sound_play(89);
    const u32 current = mem_r32(K_STATE);
    mem_w8(current + 208, 0);
    return current;
}

/* 800D0548 */
u32 o1_account_format_choice(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 status = t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_SLOT));
    if (cardUnavailable(status)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 9); mem_w16(state + K_TIMER, 0); return 9;
    }
    if (status == 0) return 0x800C0000u;
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & K_FORMAT) {
        o1_animation_command(1, 32);
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
        sound_play(89);
        return o1_animation_history_push(28);
    }
    if (buttons & K_CANCEL) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 7); mem_w16(state + K_TIMER, 0);
        return sound_play(59);
    }
    return 0;
}

/* 800D2AE8 */
u32 o1_save_dialog_choice(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 status = t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_SLOT));
    mem_w8(mem_r32(K_STATE) + 208, 1);
    if (mem_r32(mem_r32(G_SCENE) + 300) & K_CANCEL) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 2); mem_w16(state + K_TIMER, 0);
        sound_play(89); mem_w8(mem_r32(K_STATE) + 208, 0); o1_marker_mode(0);
    }
    if (!cardUnavailable(status)) return 6;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 12, 2); mem_w16(state + 14, 0); mem_w8(state + 208, 0);
    return o1_marker_mode(0);
}

/* 800CFDCC */
u32 o1_title_unavailable_cards_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (!cardUnavailable(first) || !cardUnavailable(second)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 11); mem_w16(state + K_TIMER, 0); return 11;
    }
    o1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu); o1_fade_set(2, 1, 0, 20);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_animation_command(1, 24); o1_animation_history_push(23);
    mem_w8(mem_r32(K_STATE) + 209, 1);
    return o1_screen_text_select(0x20056);
}

/* 800D0384 */
u32 o1_account_missing_panel_choice(void)
{
    
    return o1_account_new_choice();
}

u32 o1_account_new_choice(void)
{
    GUEST_FRAME(frame, 32);
    if (cardUnavailable(t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_SLOT)))) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 9); mem_w16(state + K_TIMER, 0); return 9;
    }
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & K_CONFIRM) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 19); mem_w16(state + K_TIMER, 0);
        t1_stats_reset(); mem_w16(mem_r32(G_SCENE) + 2388, 2);
        const u32 clock = t1_clock();
        mem_w32(mem_r32(G_SCENE) + 2408, clock); o1_save_name_to_scene();
        return sound_play(89);
    }
    if (buttons & K_CANCEL) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 7); mem_w16(state + K_TIMER, 0);
        return sound_play(59);
    }
    return 0;
}

/* 800D0460 */
u32 o1_account_unformatted_panel_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_SLOT)) != 3) {
        mem_w16(mem_r32(K_STATE) + K_SUBSTATE, 14); return 14;
    }
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(19); o1_screen_text_select(0x80056);
    for (u32 fade = 1; fade <= 3; ++fade) o1_fade_set(fade, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    o1_fade_set(4, 1, 0, 20);
    o1_animation_command(1, 30); o1_animation_command(4, 21);
    return o1_animation_history_push(27);
}
