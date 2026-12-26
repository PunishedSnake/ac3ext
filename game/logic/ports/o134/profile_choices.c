/*
 * ports/o134/profile_choices.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/profile_choices.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800DD9D0u)
#define K_CARDS (0x800DDA48u)

#define K_TIMER (78)
#define K_SUBSTATE (76)
#define K_SELECTED_CARD (90)
#define K_SELECTED_SAVE (93)

#define K_PROFILE_INDEX (80)
#define K_PENDING (822)
#define K_RETRY (856)
#define K_ACTIVE (858)

#define K_SAVED_PILOTS (748)
#define K_PROFILES (764)

static bool unavailable(s32 status)
{ return status == 2 || status == 6; }

static bool unusable(s32 status)
{ return status == 0 || unavailable(status); }

/* 800D6AB4 */
u32 o1_card_profiles_read(u32 slot, u32 saveSlot, u32 reset)
{
    
    GUEST_FRAME(frame, 40);
    if (!t1_cards_idle()) return 0;
    const u32 cards = mem_r32(K_CARDS), save = mem_r32(cards + K_SAVED_PILOTS + 4 * saveSlot);
    const u32 index = ((u32)(mem_r16s(cards + K_PROFILE_INDEX)));
    if ((((u32)(mem_r16s(save + 22))) >> (index & 31u)) & 1u) {
        if (!t1_cards_idle()) return 0;
        t1_io_begin();
    u32 retry(void) {
            const u32 current = mem_r32(K_CARDS);
            if (mem_r16s(current + K_RETRY) < 3) {
                mem_w16(current + K_RETRY, mem_r16(current + K_RETRY) + 1); return 0;
            }
            mem_w16(current + K_ACTIVE, 0); t1_card_flags_reset();
            mem_w16(mem_r32(K_CARDS) + K_PROFILE_INDEX, 0); return 0xFFFFFFFFu;
        }
        if (!mem_r8(mem_r32(K_CARDS) + K_PENDING)) {
            const u32 file = psx_file_open(mem_r32(K_CARDS) + 692 + 26 * slot, 0x8001);
            mem_w32(mem_r32(K_CARDS) + 60, file);
            if (file == 0xFFFFFFFFu) return retry();
            const u32 profile = ((u32)(mem_r16s(mem_r32(K_CARDS) + K_PROFILE_INDEX)));
            psx_file_lseek(file, 4224 + 2304 * saveSlot + 384 * profile, 0);
            const u32 current = mem_r32(K_CARDS);
            const u32 destination = mem_r32(current + K_PROFILES + 4 * ((u32)(mem_r16s(current + K_PROFILE_INDEX))));
            psx_file_read(mem_r32(current + 60), destination, 384);
            mem_w8(mem_r32(K_CARDS) + K_PENDING, 1);
        }
        const s32 event = t1_card_wait(4, slot, 0);
        if (event == -1) return 0;
        psx_file_close(mem_r32(mem_r32(K_CARDS) + 60)); mem_w8(mem_r32(K_CARDS) + K_PENDING, 0);
        if (event) return retry();
        const u32 current = mem_r32(K_CARDS);
        const u32 profile = mem_r32(current + K_PROFILES + 4 * ((u32)(mem_r16s(current + K_PROFILE_INDEX))));
        if (mem_r32(profile) != t1_save_sum(profile, 94)) {
            t1_card_flags_reset();
            const u32 after = mem_r32(K_CARDS);
            mem_w16(after + K_ACTIVE, 0); mem_w16(after + K_PROFILE_INDEX, 0); return 2;
        }
    }
    const u32 current = mem_r32(K_CARDS);
    if (mem_r16s(current + K_PROFILE_INDEX) < 6) {
        mem_w16(current + K_PROFILE_INDEX, mem_r16(current + K_PROFILE_INDEX) + 1); return 0;
    }
    if (reset == 1) t1_card_flags_reset();
    const u32 after = mem_r32(K_CARDS);
    mem_w16(after + K_ACTIVE, 0); mem_w16(after + K_PROFILE_INDEX, 0); return 1;
}

/* 800D29FC */
u32 o1_save_profiles_read_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 state = mem_r32(K_STATE);
    const s32 result = ((s32)(o1_card_profiles_read(mem_r8(state + K_SELECTED_CARD), mem_r8(state + K_SELECTED_SAVE), 1)));
    if (result == -1 || result == 2) {
        const u32 current = mem_r32(K_STATE);
        mem_w16(current + K_TIMER, mem_r16(current + K_TIMER) + 1);
        o1_animation_command(1, result == -1 ? 14 : 8);
        o1_animation_history_push(result == -1 ? 13 : 6);
        mem_w8(mem_r32(K_STATE) + 208, 1);
        if (result == -1) o1_marker_mode(0);
        return 9;
    }
    if (result == 1) {
        const u32 current = mem_r32(K_STATE);
        mem_w16(current + K_SUBSTATE, 9); mem_w16(current + K_TIMER, 0);
        o1_animation_history_push(10); return o1_marker_mode(0);
    }
    return 9;
}

/* 800D2E74 */
u32 o1_rank_menu_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    o1_screen_text_select(542); o1_text_item_enable(9);
    o1_fade_set(1, 1, 0, 20); o1_fade_set(15, 1, 0, 20); o1_animation_command(1, 10);
    const u32 state = mem_r32(K_STATE);
    mem_w8(state + 211, 1); mem_w16(state + K_TIMER, mem_r16(state + K_TIMER) + 1);
    for (u32 rank = 0; rank < 8; ++rank) o1_animation_command(6 + rank, mem_r8(mem_r32(K_STATE) + 95) == rank ? 1 : 0);
    const bool eligible = o1_mission_feature_complete() != 0;
    if (!eligible && mem_r8(mem_r32(K_STATE) + 95) >= 7 && mem_r8(mem_r32(K_STATE) + 95) <= JAILBREAK_KEY) mem_w8(mem_r32(K_STATE) + 95, 0);           /* (from a pilot who has more of them) */
    const u32 scene = mem_r32(G_SCENE), flags = mem_r32(scene + 2412);
    mem_w32(scene + 2412, eligible ? flags | 16u : flags & ~16u);
    return o1_animation_command(eligible && mem_r8(mem_r32(K_STATE) + 95) != 6 ? 12 : 13, 2);
}

/* 800D3840 */
u32 o1_mission_disc_choice(void)
{
    
    GUEST_FRAME(frame, 32);
    u8 required(void) { return mem_r8(0x800DD8D4u + ((u32)(mem_r16s(mem_r32(G_SCENE) + 908)))); }
    const u32 wanted = required();
    const s32 disc = disc_number_for(wanted);
    if (disc == 0) return o1_animation_command(1, 73);
    if (wanted == 3 || disc == 3 || (disc == 1 && wanted == 1) || (disc == 2 && wanted == 2)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + 12, 6); mem_w16(state + 14, 0); return 6;
    }
    if (disc != 1 && disc != 2 && disc != 4 && disc != -1) return 0x800C0000u;
    const u32 selection = mem_r32(mem_r32(K_STATE) + 212);
    if (disc == 4 || disc == -1) {
        if (wanted == 1) o1_animation_command(1, selection + 70);
        if (required() == 2) o1_animation_command(1, mem_r32(mem_r32(K_STATE) + 212) + 71);
    } else {
        o1_animation_command(1, selection + (disc == 1 ? 71 : 70));
    }
    kcd_open_drive(); o1_animation_history_push(37);
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + K_TIMER) + 1;
    mem_w16(state + K_TIMER, timer);
    return disc == 1 ? 0x800C0000u : timer;
}

/* 800D1DCC */
u32 o1_saved_card_choice(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (unavailable(first) && unavailable(second)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 1); mem_w16(state + K_TIMER, 0);
        o1_fade_set(2, 1, 0, 20); o1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
        const u32 current = mem_r32(K_STATE); mem_w8(current + 209, 1); return current;
    }
    const u32 state = mem_r32(K_STATE), old = mem_r8(state + K_SELECTED_CARD);
    if (mem_r32(mem_r32(G_SCENE) + 304) & 3u) mem_w8(state + K_SELECTED_CARD, old ^ 1u);
    if (unusable(first)) mem_w8(mem_r32(K_STATE) + K_SELECTED_CARD, 1);
    if (unusable(second)) mem_w8(mem_r32(K_STATE) + K_SELECTED_CARD, 0);
    if (mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD) != old) sound_play(61);
    if (mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD) == 0) { o1_animation_command(6, 0); o1_animation_command(7, 1); }
    if (mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD) == 1) { o1_animation_command(6, 1); o1_animation_command(7, 0); }
    if (unusable(first)) o1_animation_command(6, 2);
    if (unusable(second)) o1_animation_command(7, 2);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & 16u) {
        const u32 current = mem_r32(K_STATE);
        mem_w16(current + K_SUBSTATE, 3); mem_w16(current + K_TIMER, 0);
        sound_play(89); return o1_animation_command(4, 5);
    }
    if (buttons & 32u) {
        const u32 current = mem_r32(K_STATE);
        mem_w16(current + 12, 2); mem_w16(current + 14, 0);
        o1_screen_text_select(190); return sound_play(59);
    }
    return 0x800E0000u;
}

/* 800D26F0 */
u32 o1_saved_pilot_choice(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 status = t1_card_status(mem_r8(mem_r32(K_STATE) + K_SELECTED_CARD));
    const u32 present = o1_card_operation_status();
    if (unavailable(status)) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 0); mem_w16(state + K_TIMER, 0); return o1_marker_mode(0);
    }
    if (mem_r32(mem_r32(G_SCENE) + 304) & 2u) {
        const u32 state = mem_r32(K_STATE), selected = mem_r8(state + K_SELECTED_SAVE);
        mem_w8(state + K_SELECTED_SAVE, selected < 2 ? selected + 1 : 0); sound_play(61);
    }
    if (mem_r32(mem_r32(G_SCENE) + 304) & 1u) {
        const u32 state = mem_r32(K_STATE), selected = mem_r8(state + K_SELECTED_SAVE);
        mem_w8(state + K_SELECTED_SAVE, selected ? selected - 1 : 2); sound_play(61);
    }
    for (u32 slot = 0; slot < 3; ++slot) o1_animation_command(6 + slot, mem_r8(mem_r32(K_STATE) + K_SELECTED_SAVE) == slot ? 0 : 1);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & 16u) {
        const u32 state = mem_r32(K_STATE), selected = mem_r8(state + K_SELECTED_SAVE);
        if (!((present >> (selected & 31u)) & 1u)) return sound_play(48);
        mem_w16(state + K_SUBSTATE, 8); mem_w16(state + K_TIMER, 0);
        sound_play(89); return o1_animation_command(4, 5);
    }
    if (buttons & 32u) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, 2); mem_w16(state + K_TIMER, 0);
        o1_fade_set(2, 1, 0, 20); o1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
        o1_marker_mode(0); return sound_play(59);
    }
    return 0;
}
