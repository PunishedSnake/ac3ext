/*
 * ports/o2_a/dialog_choices.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/dialog_choices.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)

#define K_HELD (296)
#define K_PRESSED (300)
#define K_REPEAT (304)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

/* In the Mission Simulator there is no mission to save with the options: SAVE
 * keeps them alone, on a page of its own (engine_pages.c). */
static bool saves_options_only(void)
{ return g_settings_menu && (mem_r32(scene() + 0x96C) & 0x10u); }

/* two more below the original's six: the page's second row, which the game has
 * and leads nowhere to, and the chart of the missions (route_page.c) */
enum { CHOICE_EXTRA = 6, CHOICE_ROUTES };

/* 800D2BCC */
void o2_dialog_first_choice_apply(void)
{
    
    GUEST_FRAME(frame, 32);
    if (o2_fade_state(1) != 0 || mem_r16s(mem_r32(K_MENU) + 454) != 0) return;
    u32 current = dialog();
    if (mem_r8(current + 5) == 1) { mem_w8(current + 1, 4); return; }
    if (mem_r8(current + 4) == CHOICE_EXTRA && mem_r8(current + 3) == 0) {        /* the page once more, with its second row (dialog_entry.c) */
        mem_w8(current + 5, 1); mem_w8(current + 1, 0);
        o2_entry_enter(0, 1);
        sound_play(90);
        return;
    }
    const u32 action = mem_r8(current + 3);
    if (action == 1) { mem_w8(current + 2, action); return; }
    if (action != 0) return;
    if (mem_r8(current + 4) == 0) mem_w8(current, 1);
    current = dialog();
    if (mem_r8(current + 4) == 1) mem_w8(current, 3);
    current = dialog();
    if (mem_r8(current + 4) == 2) mem_w8(current, 5);
    current = dialog();
    if (mem_r8(current + 4) == 3 && saves_options_only()) mem_w8(current, K_ENGINE_PAGE + ENGINE_SAVED);
    else if (mem_r8(current + 4) == 3) {
        mem_w16(mem_r32(K_MENU) + 134, 0); mem_w8(current, 6);
        o2_group_set(2, 0); o2_group_set(0, 0x8000); o2_entry_enter(0, 15);
    }
    current = dialog();
    if (mem_r8(current + 4) == CHOICE_ROUTES) mem_w8(current, K_ENGINE_PAGE + ENGINE_ROUTES);
    current = dialog();
    const u32 choice = mem_r8(current + 4);
    if (choice == 4 || choice == 5) {
        mem_w16(mem_r32(K_MENU) + 134, 0); mem_w8(current, 10);
        o2_group_set(2, 0); o2_group_set(0, 0);
    }
    o2_fade_set(1, 1, 0, 40);
    mem_w8(dialog() + 1, 0);
    o2_fade_set(2, 1, 0, 40); sound_play(90);
}

/* 800D2568 */
u32 o2_dialog_first_choice_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const bool locked = !g_settings_menu && (mem_r32(scene() + 0x96C) & 0x10u) != 0;      /* (RECORDS in the simulator: the original has it dark there) */
    o2_flag(0x3E, 1);
    
    u32 repeat(void) { return mem_r32(scene() + K_REPEAT); }
    bool moved = false;
    
    void move(u32 choice) { moved = true; mem_w8(dialog() + 4, choice); }
    switch (mem_r8(dialog() + 4)) {
    case 0:
        if ((repeat() & 3) && !locked) move(2);
        if (repeat() & 8) move(1);
        if (repeat() & 4) move(4);
        break;
    case 1:
        if (repeat() & 3) move(3);
        if (repeat() & 8) move(4);
        if (repeat() & 4) move(0);
        break;
    case 2:
        if (repeat() & 3) move(0);
        if (repeat() & 8) move(3);
        if (repeat() & 4) move(5);
        break;
    case 3:
        if (repeat() & 3) move(1);
        if (repeat() & 8) move(5);
        if (repeat() & 4) move(locked ? 5 : 2);
        break;
    case 4:
        o2_flag(0x3E, 0);
        if (repeat() & 8) move(0);
        if (repeat() & 4) move(1);
        if ((repeat() & 3) && g_settings_menu) move(CHOICE_EXTRA);
        break;
    case 5:
        o2_flag(0x3E, 0);
        if (repeat() & 8) move(locked ? 3 : 2);
        if (repeat() & 4) move(3);
        if ((repeat() & 3) && g_settings_menu) move(CHOICE_EXTRA);
        break;
    case CHOICE_EXTRA:
        if (repeat() & 3) move(5);
        if (repeat() & 8) move(CHOICE_ROUTES);
        if (repeat() & 4) move(3);
        break;
    case CHOICE_ROUTES:
        if (repeat() & 3) move(5);
        if (repeat() & 8) move(locked ? 3 : 2);
        if (repeat() & 4) move(CHOICE_EXTRA);
        break;
    default: break;
    }
    if (mem_r8(dialog() + 4) - 4u >= 2u && (repeat() & 3) && moved) sound_play(0x3D);
    if ((repeat() & 0xC) && moved) sound_play(0x3D);
    o2_flag(5, mem_r8(dialog() + 4));
    const u32 state = scene();
    const bool lower = mem_r8(dialog() + 4) - 4u < 2u;
    if ((mem_r32(state + K_PRESSED) & (lower ? 0x40u : 0x10u)) && !(mem_r32(state + K_HELD) & 0x2F)
        && mem_r32(mem_r32(K_MENU) + 0x90) != 5) {
        mem_w8(dialog() + 1, 3);
        mem_w8(dialog() + 3, 0);
        o2_fade_set(1, 3, -1, -1);
        if (lower) {
            o2_entry_leave(0, 1);
            o2_fade_set(2, 3, -1, -1);
            o2_fade_set(15, 3, -1, -1);
        } else {
            if (mem_r8(dialog() + 4) == 2) mem_w16(mem_r32(K_MENU) + 0x1C6, 1);
            if (mem_r8(dialog() + 4) == 3 && !saves_options_only()) o2_fade_set(15, 3, -1, -1);
            o2_entry_leave(0, 1);
            o2_fade_set(2, 3, -1, -1);
        }
        sound_play(0x3C);
        sound_play(0x5B);
    }
    const u32 now = scene();
    if (!(mem_r32(now + K_PRESSED) & 0x20)) return 0;
    { const u32 held = mem_r32(now + K_HELD) & 0x5F; if (held) return held; }
    mem_w8(dialog() + 1, 3);
    mem_w8(dialog() + 3, 1);
    o2_fade_set(1, 3, -1, -1);
    o2_fade_set(2, 3, -1, -1);
    sound_play(0x3B);
    sound_play(0x5B);
    mem_w32(scene() + K_PRESSED, 0);
    return scene();
}

/* 800D2DF0 */
void o2_dialog_second_choice_input(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r32(scene() + K_REPEAT) & 8) {
        const u32 current = dialog(), choice = mem_r8(current + 5);
        mem_w8(current + 5, choice < 3 ? choice + 1 : 1);
    }
    if (mem_r32(scene() + K_REPEAT) & 4) {
        const u32 current = dialog(), choice = mem_r8(current + 5);
        mem_w8(current + 5, choice < 2 ? 3 : choice - 1);
    }
    o2_flag(5, mem_r8(dialog() + 5));
    u32 state = scene();
    if ((mem_r32(state + K_PRESSED) & 16) && !(mem_r32(state + K_HELD) & 0x2F)) {
        if (mem_r8(dialog() + 5) == 3) mem_w16(mem_r32(K_MENU) + 454, 3);
        mem_w8(dialog() + 1, 6);
        o2_fade_set(1, 3, -1, -1); o2_fade_set(2, 3, -1, -1); o2_entry_leave(0, 1);
    }
    state = scene();
    if ((mem_r32(state + K_PRESSED) & 32) && !(mem_r32(state + K_HELD) & 0x5F)) {
        mem_w8(dialog() + 5, 0); mem_w8(dialog() + 1, 6);
        o2_fade_set(1, 3, -1, -1); mem_w32(scene() + K_PRESSED, 0);
    }
}

/* 800DA66C */
void o2_options_choice_input(void)
{
    
    GUEST_FRAME(frame, 32);
    /* the list goes on past either end, with entries of our own (engine_pages.c) */
    if (g_settings_menu && !(mem_r32(scene() + K_PRESSED) & 0x30) && ((mem_r32(scene() + K_REPEAT) & 3) == (mem_r8(dialog() + 6) == 3 ? 2u : mem_r8(dialog() + 6) == 0 ? 1u : 4u))) {
        o2x_list_open(mem_r8(dialog() + 6) == 0);
        sound_play(61);
        return;
    }
    if (mem_r32(scene() + K_REPEAT) & 2) {
        const u32 current = dialog(), choice = mem_r8(current + 6);
        mem_w8(current + 6, choice < 3 ? choice + 1 : 0); sound_play(61);
    }
    if (mem_r32(scene() + K_REPEAT) & 1) {
        const u32 current = dialog(), choice = mem_r8(current + 6);
        mem_w8(current + 6, choice ? choice - 1 : 3); sound_play(61);
    }
    u32 state = scene();
    if ((mem_r32(state + K_PRESSED) & 16) && !(mem_r32(state + K_HELD) & 0x2F)) {
        o2_fade_set(1, 3, -1, -1);
        mem_w8(dialog() + 1, 3); mem_w8(dialog() + 3, 1);
        sound_play(60); sound_play(91);
    }
    o2_flag(5, mem_r8(dialog() + 6)); o2_flag(6, 0);
    if (mem_r32(scene() + K_HELD) & 1) o2_flag(6, 1);
    if (mem_r32(scene() + K_HELD) & 2) o2_flag(6, 2);
    state = scene();
    if ((mem_r32(state + K_PRESSED) & 32) && !(mem_r32(state + K_HELD) & 0x5F)) {
        o2_fade_set(1, 3, -1, -1);
        mem_w8(dialog() + 1, 3); mem_w8(dialog() + 3, 2);
        sound_play(59); mem_w32(scene() + K_PRESSED, 0);
    }
}

/* 800DA870 */
void o2_options_choice_apply(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = scene();
    if ((mem_r32(state + K_PRESSED) & 16) && !(mem_r32(state + K_HELD) & 0x2F)) o2_fade_set(1, 0, 0, 0);
    if (o2_fade_state(1) != 0) return;
    const u32 current = dialog(), action = mem_r8(current + 3);
    if (action == 1) {
        switch (mem_r8(current + 6)) {
        case 0:
            mem_w8(current + 1, 4); o2_entry_reset(2, 13); o2_group_set(2, 0x2000);
            for (u32 i = 0; i < 5; ++i) voice_release(mem_r32(mem_r32(K_MENU) + 304 + 4 * i));
            break;
        case 1: mem_w8(current + 1, 5); o2_entry_reset(2, 14); o2_group_set(2, 0x4000); break;
        case 2: {
            mem_w8(current + 1, 6); o2_entry_reset(2, 15);
            o2_group_set(0, 0); o2_group_set(2, 0x8000);
            const u32 view = mem_r32(0x800BCE48u), target = dialog();
            mem_w16(target + 262, mem_r16(view + 8)); mem_w16(target + 264, mem_r16(view + 12));
            break;
        }
        case 3: mem_w8(current + 1, 7); break;
        default: break;
        }
    } else if (action == 2) {
        o2_entry_enter(0, 1); mem_w8(dialog(), 0); mem_w8(dialog() + 1, 0);
    }
}
