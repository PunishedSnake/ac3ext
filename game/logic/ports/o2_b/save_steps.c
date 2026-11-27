/*
 * ports/o2_b/save_steps.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/save_steps.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DF8u)
#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_PHASE (0)
#define K_STEP (1)
#define K_CARD (4)
#define K_SLOT (5)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static void advance(u32 steps)
{
    const u32 record = dialog();
    mem_w8(record + K_STEP, mem_r8(record + K_STEP) + steps);
}

static void restart(u32 phase)
{
    mem_w8(dialog() + K_PHASE, phase);
    mem_w8(dialog() + K_STEP, 0);
}

static void screen_flag(u32 flag)
{ mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 1, flag); }

static void pilot_highlights(void)
{
    for (u32 row = 0; row < 3; ++row) {
        const bool selected = mem_r8(dialog() + K_SLOT) == row;
        const u32 flag = selected ? ((mem_r32(mem_r32(G_SCENE) + 292) & 16) ? 3u : 0u) : 1u;
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 2 + row, flag);
    }
}

/* 800E83AC */
void o2_save_missing_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    advance(1);
    o2_fade_set(2, 1, 0, 20);
    screen_flag(47);
}

/* 800E8404 */
void o2_save_missing_wait(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_card_status(mem_r8(dialog() + K_CARD))) restart(6);
}

/* 800E8454 */
void o2_save_card_error_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_card_status(mem_r8(dialog() + K_CARD)) == 1) {
        o2_group_set(1, 0xC01);
        o2_entry_reset(1, 0);
        screen_flag(49);
        advance(1);
    } else {
        mem_w8(dialog() + K_PHASE, 7);
    }
}

/* 800E84E8 */
void o2_save_card_error_input(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    if (status == 2 || status == 6) { restart(1); return; }
    if (!status) return;
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 0x10) && !(mem_r32(scene + 296) & 0x2F)) {
        restart(o2_save_exit(mem_r32s(mem_r32(K_MENU) + 224)));
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 0x20) && !(mem_r32(scene + 296) & 0x5F)) restart(3);
}

/* 800E8600 */
void o2_save_unformatted_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_card_status(mem_r8(dialog() + K_CARD)) == 3) {
        advance(1);
        o2_group_set(1, 0xC02);
        o2_entry_reset(1, 1);
        screen_flag(51);
    } else {
        mem_w8(dialog() + K_PHASE, 8);
    }
}

/* 800E868C */
void o2_save_error_fade(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 state = o2_fade_state(1);
    if (state == 0) {
        o2_fade_set(2, 1, 0, 20);
        advance(1);
    } else if (state != 3) {
        o2_fade_set(1, 3, -1, -1);
    }
}

/* 800E8B2C */
void o2_save_header_choose(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_card_status(mem_r8(dialog() + K_CARD)) == 4) restart(9);
    else advance(1);
}

/* 800E8D08 */
void o2_save_slot_choose(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 slot = o2_pilot_slot_find();
    if (slot == 0xFFFFFFFFu) restart(9);
    else {
        mem_w8(dialog() + K_SLOT, slot);
        advance(1);
    }
}

/* 800E94E0 */
void o2_save_create_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 result = o2_card_file_create(mem_r8(dialog() + K_CARD));
    if (result == 1) advance(1);
    if (result == 0xFFFFFFFFu) advance(3);
}

/* 800E97A4 */
void o2_save_create_error_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_group_set(1, 0xC10);
    o2_entry_reset(1, 4);
    o2_fade_set(1, 1, 0, 60);
    screen_flag(57);
    mem_w8(dialog() + 9, 1);
    advance(1);
}

/* 800E7498 */
void o2_save_prompt_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_group_set(1, 0xC01);
    o2_entry_reset(1, 11);
    o2_entry_reset(1, 0);
    o2_entry_reset(1, 10);
    o2_fade_set(1, 1, 0, 20);
    mem_w8(dialog() + 3, 0);
    mem_w8(dialog() + 8, 1);
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 8, 0);
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 30, 0);
    advance(1);
}

/* 800E7554 */
void o2_save_prompt_input(void)
{
    
    GUEST_FRAME(frame, 32);
    screen_flag(43);
    const s32 state = o2_fade_state(1);
    u32 scene = mem_r32(G_SCENE);
    if (((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 0x2F)) || state == 0) {
        if (state != 0 && state != 3) {
            o2_fade_set(1, 3, -1, -1);
            mem_w8(dialog() + 3, 1);
            sound_play(60);
        } else if (mem_r8(dialog() + 3) == 1) {
            screen_flag(47);
            o2_fade_set(1, 0, 0, 0);
            restart(1);
        }
    }
    scene = mem_r32(G_SCENE);
    if (((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) || state == 0) {
        if (state != 0 && state != 3) {
            o2_fade_set(1, 3, -1, -1);
            mem_w8(dialog() + 3, 2);
            sound_play(59);
        } else if (mem_r8(dialog() + 3) == 2) {
            screen_flag(0);
            o2_fade_set(1, 0, 0, 0);
            restart(o2_save_exit(mem_r32s(mem_r32(K_MENU) + 224)));
        }
    }
}

/* 800E7758 */
void o2_save_presence_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(dialog() + 8, 1);
    o2_group_set(1, 0xC01);
    if (!o2_card_status(0) || !o2_card_status(1)) {
        o2_fade_set(5, 1, 0, 20);
        advance(1);
    } else {
        mem_w8(dialog() + K_PHASE, 2);
    }
}

/* 800E77EC */
void o2_save_presence_wait(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 state = o2_fade_state(5);
    if (!o2_card_status(0) || !o2_card_status(1)) { screen_flag(47); return; }
    if (state == 0) {
        o2_fade_set(5, 0, 0, 0);
        restart(2);
    } else if (state != 3) {
        o2_fade_set(5, 3, -1, -1);
    }
}

/* 800E78A0 */
void o2_save_pair_error_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 first = o2_card_status(0), second = o2_card_status(1);
    if ((first == 2 || first == 6) && (second == 2 || second == 6)) {
        advance(1);
        o2_fade_set(4, 1, 0, 20);
        screen_flag(44);
    } else {
        mem_w8(dialog() + K_PHASE, 3);
    }
}

void o2_save_pair_input(bool missingCard)
{
    const s32 state = o2_fade_state(4);
    const u32 first = o2_card_status(0), second = o2_card_status(1);
    const bool bothError = (first == 2 || first == 6) && (second == 2 || second == 6);
    const bool problem = missingCard ? (!first || !second) : !bothError;
    if (problem) {
        if (state != 0 && state != 3) {
            o2_fade_set(4, 3, -1, -1);
            mem_w8(dialog() + 3, 3);
        } else if (mem_r8(dialog() + 3) == 3) {
            restart(missingCard ? 5u : 1u);
            return;
        }
    }
    u32 scene = mem_r32(G_SCENE);
    if (((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 0x2F)) || state == 0) {
        if (state != 0 && state != 3) {
            o2_fade_set(4, 3, -1, -1);
            mem_w8(dialog() + 3, 1);
        } else if (mem_r8(dialog() + 3) == 1) {
            o2_fade_set(4, 0, 0, 0);
            restart(o2_save_exit(mem_r32s(mem_r32(K_MENU) + 224)));
        }
    }
    scene = mem_r32(G_SCENE);
    if (((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) || state == 0) {
        if (state != 0 && state != 3) {
            o2_fade_set(4, 3, -1, -1);
            mem_w8(dialog() + 3, 2);
        } else if (mem_r8(dialog() + 3) == 2) {
            o2_fade_set(4, 0, 0, 0);
            restart(missingCard ? 3u : 0u);
        }
    }
}

/* 800E7948 */
void o2_save_pair_error_input(void)
{
    
    GUEST_FRAME(frame, 32);
    o2_save_pair_input(false);
}

/* 800E8174 */
void o2_save_missing_input(void)
{
    
    GUEST_FRAME(frame, 32);
    o2_save_pair_input(true);
}

/* 800E89F8 */
void o2_save_io_error_input(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    screen_flag(80);
    if (status == 2 || status == 6) { restart(1); return; }
    if (!status) return;
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 0x2F))
        restart(o2_save_exit(mem_r32s(mem_r32(K_MENU) + 224)));
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) restart(0);
}

/* 800E8FC4 */
void o2_save_confirm_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_group_set(1, 0xC02);
    o2_entry_reset(1, 1);
    o2_fade_set(2, 0, 0, 0);
    o2_fade_set(3, 1, 0, 20);
    screen_flag(55);
    mem_w8(dialog() + 9, 1);
    mem_w8(dialog() + 3, 0);
    advance(1);
}

/* 800E9068 */
u32 o2_save_confirm_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    const s32 state = o2_fade_state(3);
    if (status == 2 || status == 6) { restart(1); return 0; }
    if (!status) return 0;
    if ((mem_r32(mem_r32(G_SCENE) + 300) & 64) || state == 0) {
        if (state != 0 && state != 3) {
            o2_fade_set(3, 3, -1, -1);
            mem_w8(dialog() + 3, 1);
            sound_play(60);
        } else if (mem_r8(dialog() + 3) == 1) {
            o2_fade_set(3, 0, 0, 0);
            restart(10);
            screen_flag(47);
        }
    }
    const u32 scene = mem_r32(G_SCENE);
    if (((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) || state == 0) {
        if (state != 0 && state != 3) {
            o2_fade_set(3, 3, -1, -1);
            mem_w8(dialog() + 3, 2);
            sound_play(59);
        } else if (mem_r8(dialog() + 3) == 2) {
            o2_fade_set(3, 0, 0, 0);
            restart(3);
        }
    }
    return 0;
}

/* 800E8B98 */
void o2_save_header_read_step(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 result = o2_card_header_read(mem_r8(dialog() + K_CARD), 0);
    if (result == 0xFFFFFFFFu || result == 2) {
        screen_flag(result == 2 ? 81u : 80u);
        mem_w8(dialog() + K_STEP, 6);
    }
    if (result == 1) advance(1);
}

/* 800E955C */
void o2_save_icons_write_step(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 result = o2_card_icons_write(mem_r8(dialog() + K_CARD), 0);
    if (result == 0xFFFFFFFFu) advance(2);
    if (result == 1) {
        advance(1);
        o2_pilot_header_init();
    }
}

/* 800E95DC */
void o2_save_empty_header_step(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 result = o2_card_header_write(mem_r8(dialog() + K_CARD), -1, 1);
    if (result == 0xFFFFFFFFu) advance(1);
    if (result == 1) restart(11);
}

/* 800E8C50 */
void o2_save_slots_read_step(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 result = o2_card_slots_read(mem_r8(dialog() + K_CARD), 1);
    if (result == 0xFFFFFFFFu || result == 2) {
        screen_flag(result == 2 ? 81u : 80u);
        mem_w8(dialog() + K_STEP, 6);
    }
    if (result == 1) advance(1);
}

/* 800E8E28 */
void o2_save_records_read_step(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 selected = dialog();
    const u32 result = o2_card_records_read(mem_r8(selected + K_CARD), mem_r8(selected + K_SLOT), 1);
    if (result == 0xFFFFFFFFu || result == 2) {
        mem_w8(dialog() + K_STEP, 6);
        screen_flag(result == 2 ? 81u : 80u);
    }
    if (result == 1) {
        restart(13);
        o2_fade_set(2, 0, 0, 0);
    }
}

/* 800E80B8 */
void o2_save_selected_error_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    if (status == 2 || status == 6) {
        advance(1);
        o2_fade_set(4, 1, 0, 20);
        o2_group_set(1, 0xC01);
        o2_entry_reset(1, 0);
        screen_flag(44);
    } else {
        mem_w8(dialog() + K_PHASE, 6);
    }
    o2_pilot_header_init();
    o2_pilot_records_init();
}

/* 800E8708 */
void o2_save_unformatted_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 fade = o2_fade_state(2), status = o2_card_status(mem_r8(dialog() + K_CARD));
    if (status == 2 || status == 6) { restart(1); return; }
    if (!status) return;
    if ((mem_r32(mem_r32(G_SCENE) + 300) & 64) || !fade) {
        if (fade && fade != 3) {
            o2_fade_set(2, 3, -1, -1);
            mem_w8(dialog() + 3, 1);
            sound_play(60);
            return;
        }
        if (mem_r8(dialog() + 3) == 1) {
            o2_fade_set(2, 0, 0, 0);
            o2_fade_set(3, 1, 0, 20);
            advance(1);
            screen_flag(53);
            return;
        }
    }
    const u32 scene = mem_r32(G_SCENE);
    if (((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) || !fade) {
        if (fade && fade != 3) {
            o2_fade_set(2, 3, -1, -1);
            mem_w8(dialog() + 3, 2);
            sound_play(59);
        } else if (mem_r8(dialog() + 3) == 2) {
            o2_fade_set(2, 0, 0, 0);
            restart(3);
        }
    }
}

/* 800E8910 */
void o2_save_format_step(void)
{
    
    GUEST_FRAME(frame, 32);
    if (o2_fade_state(3) != 2) return;
    const u32 result = o2_card_format(mem_r8(dialog() + K_CARD));
    if (result == 1) {
        o2_fade_set(3, 3, -1, -1);
        advance(1);
        mem_w8(dialog() + 9, 1);
    } else if (result == 0xFFFFFFFFu) {
        o2_fade_set(3, 3, -1, -1);
        advance(2);
        o2_group_set(1, 0xC01);
        screen_flag(80);
    }
}

/* 800E8D78 */
void o2_save_slot_select_step(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_pilot_slot_load(mem_r8(dialog() + K_SLOT));
    mem_w8(dialog() + 10, 0);
    if (mem_r32(mem_r32(K_MENU) + 224) - 2 < 3) {
        o2_pilot_snapshot_store();
        restart(12);
        mem_w8(dialog() + K_STEP, 6);
        screen_flag(59);
    } else {
        advance(1);
    }
}

/* 800E8EF0 */
void o2_save_read_error_input(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_group_set(1, 0xC01);
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 0x2F)) {
        restart(o2_save_exit(mem_r32(mem_r32(K_MENU) + 224)));
        sound_play(60);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) {
        mem_w8(dialog() + K_PHASE, 0);
        sound_play(59);
    }
}

/* 800E927C */
void o2_save_card_route_step(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    if (status == 5) restart(11);
    else if (status == 2 || status == 6) restart(1);
    else if (status) advance(1);
}

/* 800E9310 */
void o2_save_space_step(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 blocks = ((s32)(o2_card_directory(mem_r8(dialog() + K_CARD))));
    if (blocks == -1) return;
    if (blocks < 2) {
        advance(1);
        screen_flag(56);
        o2_group_set(1, 0xC01);
        o2_cards_poll_begin();
    } else advance(2);
}

/* 800E93B8 */
u32 o2_save_space_input(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    if (status == 2 || status == 6) restart(1);
    if (status) {
        u32 scene = mem_r32(G_SCENE);
        if ((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 0x2F))
            restart(o2_save_exit(mem_r32(mem_r32(K_MENU) + 224)));
        scene = mem_r32(G_SCENE);
        if ((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) restart(1);
    }
    return 0;
}

/* 800E965C */
u32 o2_save_write_error_input(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    mem_w8(dialog() + 9, 0);
    screen_flag(80);
    if (status == 2 || status == 6) restart(1);
    if (status) {
        u32 scene = mem_r32(G_SCENE);
        if ((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 0x2F)) {
            restart(o2_save_exit(mem_r32(mem_r32(K_MENU) + 224)));
            sound_play(60);
        }
        scene = mem_r32(G_SCENE);
        if ((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) {
            mem_w8(dialog() + K_PHASE, 0);
            sound_play(59);
        }
    }
    return 1;
}

/* 800EA1C4 */
u32 o2_save_complete_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    mem_w8(dialog() + 9, 1);
    o2_fade_set(1, 2, 20, 20);
    o2_group_set(1, 0xC80);
    o2_entry_reset(1, 7);
    screen_flag(61);
    if (status == 2 || status == 6) restart(1);
    if (status && mem_r32(mem_r32(G_SCENE) + 300)) {
        mem_w8(dialog() + 9, 0);
        o2_fade_set(1, 0, 0, 0);
        restart(0);
        sound_play(59);
    }
    return 1;
}

/* 800EA2E8 */
void o2_save_records_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_group_set(1, 0xD00);
    o2_entry_reset(1, 8);
    o2_entry_reset(1, 11);
    o2_fade_set(1, 1, 0, 20);
    o2_fade_set(15, 1, 0, 20);
    screen_flag(62);
    mem_w8(dialog() + 9, 1);
    for (u32 row = 0; row < 6; ++row)
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 2 + row, mem_r8(dialog() + 6) == row ? 0u : 1u);
    advance(1);
}

/* 800E9824 */
u32 o2_save_slot_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    screen_flag(status ? 57u : 47u);
    mem_w8(dialog() + 10, 0);
    pilot_highlights();
    if (status == 2 || status == 6) restart(1);
    o2_pilot_slots_text(mem_r8(dialog() + 10), 0);
    if (!status) return 0;
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 16) && !(mem_r32(scene + 296) & 0x2F)) {
        restart(12); sound_play(60);
    } else if ((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) {
        restart(0); sound_play(59);
    } else {
        const u32 repeat = mem_r32(scene + 304), selected = dialog();
        if (repeat & 2) {
            const u32 slot = mem_r8(selected + K_SLOT);
            mem_w8(selected + K_SLOT, slot < 2 ? slot + 1 : 0);
            sound_play(61);
        } else if (repeat & 1) {
            const u32 slot = mem_r8(selected + K_SLOT);
            mem_w8(selected + K_SLOT, slot ? slot - 1 : 2);
            sound_play(61);
        }
    }
    return 0;
}

/* 800E9AB4 */
void o2_save_overwrite_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_pilot_slot_used(mem_r8(dialog() + K_SLOT))) {
        advance(1);
        mem_w16(dialog() + 26, 1);
        pilot_highlights();
        o2_group_set(1, 0xC20);
        o2_entry_reset(1, 5);
        o2_fade_set(1, 1, 0, 60);
        screen_flag(58);
    } else {
        advance(2);
        mem_w16(dialog() + 26, 0);
        o2_pilot_slot_reset(mem_r8(dialog() + K_SLOT));
    }
    o2_pilot_slots_text(mem_r8(dialog() + 10), ((u32)(mem_r16s(dialog() + 26))));
}

/* 800E9C40 */
u32 o2_save_overwrite_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    o2_pilot_slots_text(mem_r8(dialog() + 10), 1);
    pilot_highlights();
    if (status == 2 || status == 6) { restart(3); mem_w16(dialog() + 26, 0); }
    if (!status) return 0;
    if (mem_r32(mem_r32(G_SCENE) + 300) & 64) {
        advance(1); sound_play(60);
        o2_pilot_slot_reset(mem_r8(dialog() + K_SLOT));
    }
    const u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) {
        restart(11); mem_w16(dialog() + 26, 0); sound_play(59);
    }
    return 0;
}

/* 800E9E20 */
void o2_save_file_route_step(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 status = o2_card_status(mem_r8(dialog() + K_CARD));
    o2_pilot_slots_text(mem_r8(dialog() + 10), ((u32)(mem_r16s(dialog() + 26))));
    if (status == 4) { advance(1); screen_flag(59); }
    else advance(3);
}

/* 800E9EC4 */
u32 o2_save_file_create_step(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_pilot_slots_text(mem_r8(dialog() + 10), ((u32)(mem_r16s(dialog() + 26))));
    const u32 result = o2_card_file_create(mem_r8(dialog() + K_CARD));
    if (result == 0xFFFFFFFFu) advance(4);
    if (result == 1) {
        const u32 next = mem_r8(dialog() + K_STEP) + 1;
        advance(1);
        return next;
    }
    return 1;
}

/* 800E9F64 */
void o2_save_file_icons_step(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_pilot_slots_text(mem_r8(dialog() + 10), ((u32)(mem_r16s(dialog() + 26))));
    const u32 result = o2_card_icons_write(mem_r8(dialog() + K_CARD), 0);
    if (result == 0xFFFFFFFFu) advance(3);
    if (result == 1) { advance(1); o2_pilot_header_init(); }
}

/* 800EA004 */
void o2_save_file_header_step(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_pilot_slots_text(mem_r8(dialog() + 10), ((u32)(mem_r16s(dialog() + 26))));
    const u32 result = o2_card_header_write(mem_r8(dialog() + K_CARD), mem_r8(dialog() + K_SLOT), 0);
    if (result == 0xFFFFFFFFu) advance(2);
    if (result == 1) {
        o2_pilot_snapshot_store(); o2_pilot_name_store();
        o2_pilot_slot_reset(mem_r8(dialog() + K_SLOT));
        o2_pilot_slot_reset(-1);
        advance(1);
    }
}

/* 800EA0C8 */
void o2_save_file_pilot_step(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r32(mem_r32(K_MENU) + 224) < 2)
        o2_pilot_slots_text(mem_r8(dialog() + 10), ((u32)(mem_r16s(dialog() + 26))));
    const u32 result = o2_card_slot_write(mem_r8(dialog() + K_CARD), mem_r8(dialog() + K_SLOT), 0xFFFFFFFFu, 1);
    if (result == 0xFFFFFFFFu) advance(1);
    if (result == 1) restart(mem_r32(mem_r32(K_MENU) + 224) - 2 < 3 ? 16u : 13u);
}
