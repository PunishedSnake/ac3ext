/*
 * ports/o2_b/save_menu.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/save_menu.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DF8u)
#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_PHASE (0)
#define K_STEP (1)
#define K_EXIT (2)
#define K_CARD (4)
#define K_MODE (8)
#define K_READY (9)

#define K_PACKET (12)
#define K_BUFFERS (16)
#define K_COUNTDOWN (24)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 menu(void)
{ return mem_r32(K_MENU); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

static u32 required_disc(void)
{ return mem_r8(0x80112750u + ((u32)(mem_r16s(scene() + 908)))); }

static bool menu_packets(u32 mode)
{ return mode == 0 || mode == 2 || mode == 3; }

/* 800EB73C */
void o2_save_disc_prompt(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w8(scene() + 2398, 0);
    if (!o2_cards_poll_end()) return;
    const u32 required = required_disc();
    const s32 disc = disc_number_for(required);
    if (!disc) { mem_w8(flags() + 1, 73); return; }
    if (required == 3 || disc == 3) { mem_w8(dialog() + K_EXIT, 1); return; }
    if (disc == 4 || disc == -1) {
        if (required == 1) mem_w8(flags() + 1, mem_r8(dialog() + K_COUNTDOWN) + 70);
        if (required_disc() == 2) mem_w8(flags() + 1, mem_r8(dialog() + K_COUNTDOWN) + 71);
    } else if (disc == 1) {
        if (required == 1) { mem_w8(dialog() + K_EXIT, 1); return; }
        mem_w8(flags() + 1, mem_r8(dialog() + K_COUNTDOWN) + 71);
    } else if (disc == 2) {
        if (required_disc() == 2) { mem_w8(dialog() + K_EXIT, 1); return; }
        mem_w8(flags() + 1, mem_r8(dialog() + K_COUNTDOWN) + 70);
    } else return;
    kcd_lid_opened();
    const u32 state = dialog(), step = mem_r8(state + K_STEP);
    mem_w16(state + K_COUNTDOWN, 31);
    mem_w8(state + K_STEP, step + 1);
}

/* 800EB9EC */
void o2_save_menu_init(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w16(menu() + 134, mem_r16(menu() + 134) + 1);
    mem_w32(K_DIALOG, mem_alloc(28));
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 packets = mem_alloc(8192);
        mem_w32(dialog() + K_BUFFERS + 4 * buffer, packets);
    }
    const u32 state = dialog(), packets = mem_r32(state + K_BUFFERS + 4 * mem_r32(scene() + 4));
    mem_w8(state + K_PHASE, 0); mem_w32(state + K_PACKET, packets);
    for (u32 field = 1; field < 8; ++field) mem_w8(dialog() + field, 0);
    mem_w8(dialog() + K_MODE, 1); mem_w8(dialog() + K_READY, 0); mem_w8(dialog() + 10, 0);
    mem_w16(dialog() + K_COUNTDOWN, 0); mem_w16(dialog() + 26, 0);
    o2_hangar_effect3_begin();
    o2_set_scripts(mem_r32(menu() + 344), 1);
    o2_group_set(0, 0); o2_group_set(1, 0); o2_group_set(2, 0);
    o2_upload_pack(mem_r32(menu() + 172));
    o2_upload_pack(mem_r32(mem_r32(menu() + 24) + 24));
    o2_pilot_state_init(); o2_card_events_open(); o2_cards_poll_begin();
    o2_fade_set(15, 1, 0, 20);
    o2_hangar_effect1_set(mem_r32(mem_r32(0x80112DA8u) + 20) ? 3u : 0u);
}

/* 800EBD48 */
void o2_save_menu_tick(void)
{
    
    GUEST_FRAME(frame, 40);
    u32 mode = mem_r32(menu() + 224);
    if (mode < 5) {
        const u32 packets = menu_packets(mode) ? mem_r32(menu() + 628) : mem_r32(mem_r32(0x80112DDCu) + 8);
        mem_w32(dialog() + K_PACKET, packets);
    }
    o2_card_poll();
    o2_flag(40, (mem_r32(scene() + 292) & 16) ? 1u : 0u);
    if (!mem_r8(dialog() + K_MODE)) o2_flag(16, mem_r8(dialog() + K_CARD));
    else mem_w8(flags() + 16, 2);
    o2_flag(17, 0);
    o2_text_font(4); o2_text_semi(2); o2_text_fold(1, 10, 20);
    o2_text_frame_mode(((u32)(o2_fade_value(15))));
    o2_text_rgb(128, 128, 128); o2_text_at(50, 73);
    o2_text_printf(scene() + 2376, 0, 0, 0);
    const u32 state = dialog();
    const u32 callbacks = mem_r32(0x8010B30Cu + 4 * mem_r8(state + K_PHASE));
    call_guest(mem_r32(callbacks + 4 * mem_r8(state + K_STEP)), state, 0);
    if (mem_r8(dialog() + K_READY) != 1) {
        const u32 cursor = mem_r32(dialog() + K_PACKET);
        mem_w32(FRAME_AT(frame, 16), cursor);
        const u32 angle = ((u32)(mem_r32s(scene() + 32) % 64)) << 6;
        const u32 next = o2_save_spinner(227, 343, mem_r32(menu() + 8), angle, cursor);
        mem_w32(dialog() + K_PACKET, next);
    }
    mode = mem_r32(menu() + 224);
    if (mode < 5) {
        const u32 destination = menu_packets(mode) ? menu() + 628 : mem_r32(0x80112DDCu) + 8;
        mem_w32(destination, mem_r32(dialog() + K_PACKET));
    }
    const u32 exit = mem_r8(dialog() + K_EXIT);
    if (exit == 1) {
        o2_card_events_close();
        o2_set_scripts(mem_r32(menu() + 348), 0);
        const u32 released = dialog(), menus = menu();
        mem_w16(menus + 132, 7); mem_w16(menus + 134, 0);
        heap_set(released);
        if (!mem_r32(menu() + 224)) {
            const s32 mission = mem_r16s(scene() + 908);
            if (mission == 20 || mission == 35 || mission == 40 || mission == 45) {
                const u32 current = scene();
                mem_w16(current + 2388, 2);
                mem_w32(current + 2412, mem_r32(current + 2412) | 1);
                mem_w32(menu() + 148, 0x60000003);
            } else mem_w32(scene() + 2412, mem_r32(scene() + 2412) & ~1u);
        }
        mem_w32(scene() + 2412, mem_r32(scene() + 2412) & ~8u);
    } else if (exit == 2) {
        o2_card_events_close(); mem_w32(menu() + 148, 0x60000004);
    }
}
