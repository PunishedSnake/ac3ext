/*
 * ports/o134/account_transitions.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/account_transitions.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCREENS (0x800DD9DCu)
#define K_STATE (0x800DD9D0u)

#define K_SUBSTATE (76)
#define K_TIMER (78)
#define K_SELECTED_CARD (90)

#define K_PROMPT_ACTIVE (208)
#define K_DIALOG_SELECTION (212)

/* 800DBF6C */
u32 o1_marker_set(u32 x, u32 y, u32 visible, u32 highlighted)
{
    
    const u32 screens = mem_r32(K_SCREENS);
    mem_w16(screens + 80, x); mem_w16(screens + 82, y);
    const u32 flags = mem_r32(screens + 84);
    mem_w32(screens + 84, visible == 1 ? flags | 1u : flags & ~1u);
    const u32 current = mem_r32(K_SCREENS), updated = mem_r32(current + 84);
    const u32 result = highlighted == 1 ? updated | 4u : updated & ~4u;
    mem_w32(current + 84, result);
    return result;
}

/* 800DC028 */
u32 o1_marker_mode(u32 mode)
{
    
    const u32 screens = mem_r32(K_SCREENS), flags = mem_r32(screens + 84);
    const u32 result = mode == 2 ? flags | 10u : mode == 1 ? (flags | 2u) & ~8u : flags & ~10u;
    mem_w32(screens + 84, result);
    return result;
}

/* 800D16D4 */
u32 o1_drive_prompt_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o1_screen_text_select(0x00400036u);
    o1_animation_command(4, 4); o1_marker_mode(0);
    if (kcd_drive_state() != 3) return 0x800E0000u;
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w16(state + K_TIMER, timer);
    return timer;
}

/* 800D15C4 */
u32 o1_account_marker_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w32(state + K_DIALOG_SELECTION, 0);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    mem_w16(mem_r32(G_SCENE) + 908, 1);
    return o1_marker_set(111, 150, 0, 1);
}

/* 800CFD60 */
u32 o1_title_cards_poll_finish(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (first == 0 || first == 6 || second == 0 || second == 6) return ((u32)(second));
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_SUBSTATE, 10); mem_w16(state + K_TIMER, 0);
    return o1_animation_command(4, 21);
}

/* 800D1738 */
u32 o1_drive_prompt_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 drive = kcd_drive_state();
    if (drive != 1) return drive;
    o1_animation_command(1, 73);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) - 2);
    o1_animation_history_push(38);
    mem_w32(mem_r32(K_STATE) + K_DIALOG_SELECTION, 31);
    return 31;
}

/* 800D1798 */
u32 o1_account_cards_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w32(state + 72, 0); mem_w16(state + 16, 0); mem_w16(state + 14, 1);
    const u32 work = mem_alloc(4);
    mem_w32(0x800DDA30u, work); mem_w8(work, 0);
    mem_w8(mem_r32(0x800DDA30u) + 1, 0);
    mem_w8(mem_r32(K_STATE) + 210, 0);
    const u32 current = mem_r32(K_STATE);
    mem_w16(current + K_SUBSTATE, 0); mem_w16(current + K_TIMER, 0);
    o1_card_directory_reset(); t1_card_states_reset(); o1_empty_5548();
    return 0;
}

/* 800D3A24 */
u32 o1_account_drive_prompt_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o1_screen_text_select(0x00400036u); o1_animation_command(4, 4);
    mem_w8(mem_r32(K_STATE) + 211, 0);
    const u32 drive = kcd_drive_state();
    if (drive != 3) return drive;
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w16(state + K_TIMER, timer);
    return timer;
}

/* 800D1A5C */
u32 o1_card_selection_fade_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o1_fade_set(2, 1, 0, 60); o1_fade_set(4, 1, 0, 60); o1_fade_set(9, 1, 0, 60);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_animation_command(1, 7);
    return o1_animation_command(4, 5);
}

/* 800D34FC */
u32 o1_account_confirmation_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_screen_text_select(1086); o1_fade_set(15, 1, 0, 60);
    o1_animation_command(1, 11); o1_animation_command(4, 6);
    o1_marker_set(64, 50, 1, 0); o1_animation_history_push(11);
    return o1_animation_command(4, 6);
}

/* 800D37FC */
u32 o1_account_marker_reset(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w32(state + K_DIALOG_SELECTION, 0);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    return o1_marker_set(111, 150, 0, 0);
}

/* 800D3AE8 */
u32 o1_account_exit_panel_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w32(state + 72, 0); mem_w16(state + 14, 1);
    mem_w16(state + K_SUBSTATE, 0); mem_w16(state + K_TIMER, 0); mem_w8(state + 211, 0);
    o1_marker_set(111, 148, 0, 0);
    return o1_animation_history_push(3);
}

/* 800D2154 */
u32 o1_card_format_prompt_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD)) != 3) {
        mem_w16(mem_r32(K_STATE) + K_SUBSTATE, 5); return 5;
    }
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_animation_command(1, 5); o1_animation_history_push(7);
    mem_w8(mem_r32(K_STATE) + K_PROMPT_ACTIVE, 1);
    return 1;
}

/* 800D2268 */
u32 o1_card_empty_prompt_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD)) != 4) {
        mem_w16(mem_r32(K_STATE) + K_SUBSTATE, 6); return 6;
    }
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_animation_command(1, 6); o1_animation_history_push(8);
    mem_w8(mem_r32(K_STATE) + K_PROMPT_ACTIVE, 1);
    return 1;
}

/* 800D202C */
u32 o1_card_missing_prompt_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 status = t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD));
    o1_animation_command(1, 7);
    if (status != 1) { mem_w16(mem_r32(K_STATE) + K_SUBSTATE, 4); return 4; }
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    o1_animation_command(1, 4); o1_animation_history_push(6);
    const u32 current = mem_r32(K_STATE);
    mem_w8(current + K_PROMPT_ACTIVE, 1);
    return current;
}

u32 o1_card_prompt_poll(u32 cancelledSubstate)
{
    GUEST_FRAME(frame, 24);
    const s32 status = t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD));
    const bool unavailable = status == 2 || status == 6;
    if (!unavailable && !(mem_r32(mem_r32(G_SCENE) + 300) & 32)) return 0;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + K_SUBSTATE, unavailable ? 0 : cancelledSubstate); mem_w16(state + K_TIMER, 0);
    if (!unavailable) sound_play(89);
    const u32 current = unavailable ? state : mem_r32(K_STATE);
    mem_w8(current + K_PROMPT_ACTIVE, 0);
    return current;
}

/* 800D20BC */
u32 o1_card_missing_prompt_poll(void)
{  return o1_card_prompt_poll(0); }

/* 800D21D0 */
u32 o1_card_format_prompt_poll(void)
{  return o1_card_prompt_poll(0); }

/* 800D22E4 */
u32 o1_card_empty_prompt_poll(void)
{  return o1_card_prompt_poll(2); }

/* 800D1554 */
u32 o1_account_timeout_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    o1_animation_command(1, 42);
    const u32 state = mem_r32(K_STATE), remaining = mem_r32(state + 136);
    if (((s32)(remaining)) < 0 || (mem_r32(mem_r32(G_SCENE) + 300) & 48)) {
        mem_w16(state + K_SUBSTATE, 19); mem_w16(state + K_TIMER, 0); return 19;
    }
    mem_w32(state + 136, remaining - 1);
    return remaining - 1;
}

/* 800D0668 */
u32 o1_card_formatted_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD)) != 4) {
        mem_w16(mem_r32(K_STATE) + K_SUBSTATE, 15);
        return o1_animation_command(1, 26);
    }
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w16(state + K_TIMER, timer);
    return timer;
}
