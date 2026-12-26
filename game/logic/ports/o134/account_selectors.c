/*
 * ports/o134/account_selectors.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/account_selectors.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/files_best.h"
#include "logic/port.h"
#include "logic/duo.h"

#define K_STATE (0x800DD9D0u)

#define K_SUBSTATE (76)
#define K_TIMER (78)
#define K_CARD (90)
#define K_PILOT (93)
#define K_RANK (95)
#define K_PENDING (96)

static bool unavailable(s32 status)
{ return status == 2 || status == 6; }

/* 800D0074 */
u32 o1_account_card_select(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 old = mem_r8(mem_r32(K_STATE) + K_CARD);
    if (mem_r32(mem_r32(G_SCENE) + 304) & 3u) mem_w8(mem_r32(K_STATE) + K_CARD, old ^ 1u);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (unavailable(first) && unavailable(second)) {
        mem_w8(mem_r32(K_STATE) + 209, 1);
        const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 10); mem_w16(state + K_TIMER, 0);
        o1_text_item_enable(17); o1_screen_text_select(0x20056); o1_fade_set(2, 1, 0, 20);
        return o1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    if (!first || unavailable(first)) mem_w8(mem_r32(K_STATE) + K_CARD, 1);
    if (!second || unavailable(second)) mem_w8(mem_r32(K_STATE) + K_CARD, 0);
    if (mem_r8(mem_r32(K_STATE) + K_CARD) != old) sound_play(61);
    if (!mem_r8(mem_r32(K_STATE) + K_CARD)) { o1_animation_command(6, 0); o1_animation_command(7, 1); }
    if (mem_r8(mem_r32(K_STATE) + K_CARD) == 1) { o1_animation_command(6, 1); o1_animation_command(7, 0); }
    if (!first || first == 2) o1_animation_command(6, 2);
    if (!second || second == 2) o1_animation_command(7, 2);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & 16u) {
        const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 12); mem_w16(state + K_TIMER, 0);
        sound_play(89); return o1_animation_history_push(25);
    }
    if (buttons & 32u) {
        const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 7); mem_w16(state + K_TIMER, 0);
        return sound_play(59);
    }
    return 0;
}

/* 800D0E54 */
u32 o1_account_pilot_select(void)
{
    
    GUEST_FRAME(frame, 24);
    if (unavailable(t1_card_status(mem_r8(mem_r32(K_STATE) + K_CARD)))) {
        const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 9); mem_w16(state + K_TIMER, 0);
        return o1_marker_mode(0);
    }
    if (mem_r32(mem_r32(G_SCENE) + 304) & 2u) {
        const u32 state = mem_r32(K_STATE), selected = mem_r8(state + K_PILOT);
        mem_w8(state + K_PILOT, selected < 2 ? selected + 1 : 0); sound_play(61);
    }
    if (mem_r32(mem_r32(G_SCENE) + 304) & 1u) {
        const u32 state = mem_r32(K_STATE), selected = mem_r8(state + K_PILOT);
        mem_w8(state + K_PILOT, selected ? selected - 1 : 2); sound_play(61);
    }
    for (u32 i = 0; i < 3; ++i) o1_animation_command(6 + i, mem_r8(mem_r32(K_STATE) + K_PILOT) == i ? 0 : 1);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & 64u) {
        const u32 exists = o1_card_operation_bit(mem_r8(mem_r32(K_STATE) + K_PILOT)), state = mem_r32(K_STATE);
        mem_w16(state + K_SUBSTATE, exists ? 17 : 18);
        if (!exists) mem_w8(state + 210, 1);
        mem_w16(mem_r32(K_STATE) + K_TIMER, 0); return sound_play(89);
    }
    if (buttons & 32u) {
        const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 11); mem_w16(state + K_TIMER, 0);
        o1_marker_mode(0); return sound_play(59);
    }
    return 0;
}

/* 800D1108 */
u32 o1_account_overwrite_choice(void)
{
    
    GUEST_FRAME(frame, 24);
    if (unavailable(t1_card_status(mem_r8(mem_r32(K_STATE) + K_CARD)))) {
        const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 9); mem_w16(state + K_TIMER, 0);
        return o1_marker_mode(0);
    }
    for (u32 i = 0; i < 3; ++i) o1_animation_command(6 + i, mem_r8(mem_r32(K_STATE) + K_PILOT) == i ? 0 : 1);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & 96u) {
        const u32 state = mem_r32(K_STATE), selected = mem_r8(state + K_PILOT);
        mem_w16(state + K_SUBSTATE, buttons & 64u ? 18 : 16); mem_w16(state + K_TIMER, 0);
        o1_fade_set(selected + 6, 0, 0, 0); sound_play(buttons & 64u ? 89 : 59);
    }
    const u32 state = mem_r32(K_STATE), progress = mem_r32(state + 72) + 1u;
    mem_w32(state + 72, progress); return progress;
}

/* 800D2FB8 */
u32 o1_saved_rank_choice(void)
{
    
    GUEST_FRAME(frame, 40);
    const s32 fade = t1_fade_state(1); const u32 available = o1_save_flags();
    if (jailbreak_runs() || duo_runs()) return 0;
    if (unavailable(t1_card_status(mem_r8(mem_r32(K_STATE) + K_CARD)))) {
        const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 0); mem_w16(state + K_TIMER, 0); mem_w8(state + 211, 0);
        return o1_screen_text_select(318);
    }
    if ((mem_r32(mem_r32(G_SCENE) + 304) & 8u) && fade == 2) {
        const u32 state = mem_r32(K_STATE), rank = mem_r8(state + K_RANK);
        u32 next;
        if (mem_r32(mem_r32(G_SCENE) + 2412) & 16u)
            next = rank == DUO_KEY ? 0 : rank == JAILBREAK_KEY ? DUO_KEY : rank == 6 ? JAILBREAK_KEY : rank == 5 ? 7 : rank == 7 ? 6 : rank + 1;
        else next = rank < 6 ? rank + 1 : rank == 6 ? DUO_KEY : 0;
        if (duo_loads()) next = rank < 5 ? rank + 1 : 0;        /* (a file, and nothing else) */
        mem_w8(state + K_RANK, next); sound_play(61);
    }
    if ((mem_r32(mem_r32(G_SCENE) + 304) & 4u) && fade == 2) {
        const u32 state = mem_r32(K_STATE), rank = mem_r8(state + K_RANK);
        u32 next;
        if (mem_r32(mem_r32(G_SCENE) + 2412) & 16u)
            next = rank == DUO_KEY ? JAILBREAK_KEY : rank == JAILBREAK_KEY ? 6 : rank == 0 ? DUO_KEY : rank == 6 ? 7 : rank == 7 ? 5 : rank - 1;
        else next = rank == DUO_KEY ? 6 : rank ? rank - 1 : DUO_KEY;
        if (duo_loads()) next = rank ? rank - 1 : 5;
        mem_w8(state + K_RANK, next); sound_play(61);
    }
    for (u32 i = 0; i < 8; ++i) o1_animation_command(6 + i, mem_r8(mem_r32(K_STATE) + K_RANK) == i ? 1 : 0);
    const bool extra = mem_r32(mem_r32(G_SCENE) + 2412) & 16u;
    o1_animation_command(extra && mem_r8(mem_r32(K_STATE) + K_RANK) != 6 ? 12 : 13, 2);
    if (mem_r8(mem_r32(K_STATE) + K_RANK) >= JAILBREAK_KEY) o1_animation_command(13, 2);      /* (J or 2P is in their place) */
    o1_profile_details(mem_r8(mem_r32(K_STATE) + K_PILOT), mem_r8(mem_r32(K_STATE) + K_RANK));
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if ((buttons & 48u) == 16u && fade == 2) files_best_take();         /* (for RECORDS in the simulator) */
    if ((buttons & 48u) == 16u && fade == 2 && mem_r8(mem_r32(K_STATE) + K_RANK) == JAILBREAK_KEY) { jailbreak_choose(); return 0; }
    if ((buttons & 48u) == 16u && fade == 2 && mem_r8(mem_r32(K_STATE) + K_RANK) == DUO_KEY) { duo_choose(); return 0; }
    if ((buttons & 48u) == 16u || !fade) {
        const u32 rank = mem_r8(mem_r32(K_STATE) + K_RANK);
        if (rank == 6 || rank == 7 || ((((s32)(available)) >> (rank & 31u)) & 1)) {
            if (fade && fade != 3) {
                o1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu); mem_w8(mem_r32(K_STATE) + K_PENDING, 1); sound_play(89);
            } else if (mem_r8(mem_r32(K_STATE) + K_PENDING) == 1) {
                if (rank < 6) {
                    o1_fade_set(1, 0, 0, 0); o1_profile_unpack(rank); duo_file();
                    const u32 state = mem_r32(K_STATE), scene = mem_r32(G_SCENE);
                    mem_w16(state + K_SUBSTATE, 11); mem_w16(state + K_TIMER, 0); mem_w16(scene + 2388, 2);
                    mem_w32(scene + 2412, mem_r32(scene + 2412) & ~16u);
                }
                if (mem_r8(mem_r32(K_STATE) + K_RANK) == 6) {
                    const u32 state = mem_r32(K_STATE), scene = mem_r32(G_SCENE);
                    mem_w16(state + K_SUBSTATE, 10); mem_w16(state + K_TIMER, 0); mem_w32(scene + 2412, mem_r32(scene + 2412) & ~16u);
                }
                if (mem_r8(mem_r32(K_STATE) + K_RANK) == 7) {
                    const u32 state = mem_r32(K_STATE); mem_w16(state + 12, 6); mem_w16(state + 14, 0);
                }
                mem_w8(mem_r32(G_SCENE) + 2397, mem_r8(mem_r32(K_STATE) + K_RANK));
            }
        } else if (buttons & 16u) sound_play(48);
    }
    if (!(mem_r32(mem_r32(G_SCENE) + 300) & 32u) && fade) return 0;
    if (fade && fade != 3) {
        o1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu); mem_w8(mem_r32(K_STATE) + K_PENDING, 2);
        return sound_play(59);
    }
    if (mem_r8(mem_r32(K_STATE) + K_PENDING) != 2) return 2;
    o1_fade_set(1, 0, 0, 0);
    const u32 state = mem_r32(K_STATE); mem_w16(state + K_SUBSTATE, 7); mem_w16(state + K_TIMER, 0);
    return o1_marker_set(64, 30, 0, 0);
}
