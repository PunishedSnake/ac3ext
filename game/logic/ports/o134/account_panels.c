/*
 * ports/o134/account_panels.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/account_panels.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800DD9D0u)

#define K_SUBSTATE (76)
#define K_TIMER (78)
#define K_SELECTED_CARD (90)

#define K_CONFIRM (16)
#define K_CANCEL (32)

static bool unavailable(s32 status)
{ return status == 2 || status == 6; }

/* 800D076C */
u32 o1_account_empty_panel_choice(void)
{
    
    return o1_account_new_choice();
}

/* 800D0A10 */
u32 o1_account_saved_panel_choice(void)
{
    
    return o1_account_new_choice();
}

/* 800D0CEC */
u32 o1_account_alternate_panel_choice(void)
{
    
    return o1_account_new_choice();
}

/* 800CFEA4 */
u32 o1_title_missing_account_choice(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (!unavailable(first) || !unavailable(second)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 9); mem_w16(state + K_TIMER, 0); return 9;
    }
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (!(buttons & (K_CONFIRM | K_CANCEL))) return 0;
    const bool confirmed = (buttons & K_CONFIRM) != 0;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_SUBSTATE, confirmed ? 19 : 7); mem_w16(state + K_TIMER, 0);
    if (confirmed) {
        t1_stats_reset(); mem_w16(mem_r32(G_SCENE) + 2388, 2);
        const u32 clock = t1_clock();
        mem_w32(mem_r32(G_SCENE) + 2408, clock); o1_save_name_to_scene();
    }
    return sound_play(confirmed ? 89 : 59);
}

/* 800D1B2C */
u32 o1_unavailable_card_menu_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (!unavailable(first) || !unavailable(second)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 2); mem_w16(state + K_TIMER, 0); return 2;
    }
    o1_text_item_enable(8); o1_screen_text_select(318); o1_fade_set(4, 1, 0, 60);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_animation_command(1, 2); o1_animation_command(6, 2); o1_animation_command(7, 2);
    o1_animation_history_push(3); mem_w8(mem_r32(K_STATE) + 208, 1);
    return o1_animation_command(4, 5);
}

/* 800CFF90 */
u32 o1_title_saved_card_panel_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_text_item_enable(18); o1_screen_text_select(0x40036); o1_fade_set(4, 1, 0, 60);
    o1_animation_command(1, 25); o1_animation_command(4, 2);
    o1_marker_set(64, 50, 1, 0); o1_animation_history_push(24);
    if (first != 5 && second == 5) mem_w8(mem_r32(K_STATE) + K_SELECTED_CARD, 1);
    const u32 current = mem_r32(K_STATE);
    mem_w8(current + 209, 0); return current;
}

/* 800D2600 */
u32 o1_save_progress_panel_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER);
    mem_w32(state + 72, 0); mem_w8(state + 211, 0); mem_w16(state + K_TIMER, timer + 1);
    o1_screen_text_select(190); o1_fade_set(1, 1, 0, 20);
    o1_fade_set(2, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    o1_fade_set(4, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    o1_fade_set(9, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    o1_fade_set(1, 1, 0, 60); o1_fade_set(5, 1, 0, 60); o1_fade_set(10, 1, 0, 60);
    o1_marker_mode(1); o1_animation_command(1, 9); o1_animation_command(4, 3);
    return o1_animation_history_push(9);
}

/* 800D2BA0 */
u32 o1_mission_feature_complete(void)
{
    
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    if (g_setting[SET_RESEARCH_SIMULATOR]) return 1;
#endif
    const u32 pilot = mem_r32(G_SCENE) + 0x95C;
    const u32 groups[] = {0x2E2, 0x2E7, 0x2D2, 0x2F5, 0x2F0};
    for (size_t _i1 = 0; _i1 < AC3_COUNT(groups); ++_i1) { u32 group = (groups)[_i1]; 
        u32 flags = 0;
        for (u32 route = 0; route < 4; ++route) flags |= mem_r8(pilot + group + 60 * route);
        if (!flags) return 0;
     }
    return 1;
}

/* 800D1618 */
u32 o1_disc_choice_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 disc = disc_number();
    if (disc == 0) o1_animation_command(1, 73);
    if (disc == 1 || disc == 3) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + 12, 6); mem_w16(state + 14, 0); return 6;
    }
    if (disc == 4 || disc == -1 || disc == 2) {
        o1_animation_command(1, mem_r32(mem_r32(K_STATE) + 212) + 70);
        kcd_open_drive();
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
        return o1_animation_history_push(37);
    }
    return 2;
}
