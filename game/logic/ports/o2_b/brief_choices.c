/*
 * ports/o2_b/brief_choices.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/brief_choices.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEFING (0x80112DB0u)
#define K_MENU (0x80112DC4u)

#define K_CHOICE (5808)
#define K_SIDE (5809)
#define K_POSITION (5810)

#define K_CHOICE_TABLE (0x8010B388u)
#define K_PAGE_TABLE (0x8010B400u)

static u32 brief(void)
{ return mem_r32(K_BRIEFING); }

static void link(u32 packet, u32 ot)
{
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0xFFFFFFu));
}

static u32 choice_field(u32 side)
{
    return K_CHOICE_TABLE + 20 * mem_r8(brief() + K_CHOICE)
        + 2 * ((u32)(mem_r16s(brief() + K_POSITION))) + 4 + side;
}

/* One frame of the briefing's two-choice page: draw the choice sprites and
 * the page texture, advance the page when its fade ends, track which side
 * is picked. `final_page` is the last page of the briefing. */
static void choice_tick(u32 stack_word, bool final_page)
{
    const u32 buffer = mem_r32(mem_r32(G_SCENE) + 4), state = brief();
    const u32 ot = mem_r32(mem_r32(K_MENU) + 8), modes = state + 6252 + 24 * buffer;
    link(modes, ot);
    const s32 page = mem_r16s(mem_r32(state + 6300));
    if (final_page || mem_r8(K_PAGE_TABLE + 8 * (u32)page + 6) != 8) {
        for (u32 sprite = 0; sprite < 11; ++sprite) {
            const u32 packet = state + 5812 + 220 * buffer + 20 * sprite;
            const s32 index = mem_r16s(state + K_POSITION);
            mem_w16(packet + 14, ((u32)(index % 4 + 296) << 6) | 22);
            link(packet, ot);
        }
        mem_w32(stack_word, 0);
        const s32 half = mem_r16s(brief() + K_POSITION) / 2;
        const u32 page_word = (((u32)((half % 2) * 64 + 576) & 1023) >> 6) | 16;
        set_draw_mode(modes + 12, 0, 0, page_word, 0);
        link(modes + 12, ot);
    }
    if (!o2_fade_state(5)) {
        const u32 current = brief(), choice = mem_r8(current + K_CHOICE);
        const s32 end = (s32)(mem_r32(K_CHOICE_TABLE + 20 * choice) - (final_page ? 1u : 2u));
        if (mem_r16s(current + K_POSITION) < end) {
            mem_w8(current + K_SIDE, 0);
            const u32 next = brief();
            mem_w16(next + K_POSITION, mem_r16(next + K_POSITION) + 1);
            o2_fade_set(5, 1, 0, 10);
        } else {
            mem_w32(mem_r32(K_MENU) + 296, 1);
        }
    }
    for (u32 side = 0; side < 2; ++side) {
        o2_flag(side + 1, mem_r8(choice_field(side)));
        if (mem_r8(choice_field(side)) && !o2_fade_state(side + 3)) {
            if (!mem_r32(mem_r32(K_MENU) + 296)) o2_fade_set(side + 3, 1, 0, 10);
            mem_w8(brief() + K_SIDE, side + 1);
        }
    }
    o2_flag(3, mem_r8(brief() + K_SIDE));
    if (mem_r32(mem_r32(G_SCENE) + 300) & 16) {
        if (o2_fade_state(3) == 2) o2_fade_set(3, 3, -1, -1);
        if (o2_fade_state(4) == 2) o2_fade_set(4, 3, -1, -1);
        o2_fade_set(5, 3, -1, -1);
    }
}

/* 800EE0D8 */
void o2_brief_choices_tick(void)
{
    
    GUEST_FRAME(frame, 40);
    choice_tick(FRAME_AT(frame, 16), false);
}

/* 800EE570 */
void o2_brief_choices_final_tick(void)
{
    
    GUEST_FRAME(frame, 40);
    choice_tick(FRAME_AT(frame, 16), true);
}

/* 800EDBCC */
void o2_brief_script_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    for (;;) {
        const u32 state = brief(), command = mem_r32(state + 20);
        const s32 due = mem_r16s(command + 2);
        const u32 opcode = ((u32)(mem_r16s(command)));
        if (mem_r32s(state + 16) < due) return;
        mem_w32(state + 20, command + 4);
        switch (opcode) {
        case 0: o2_brief_animation_reset(); return;
        case 1: o2_brief_image_command(); break;
        case 2: o2_brief_image_style_command(); break;
        case 3: o2_brief_image_expand_command(); break;
        case 4: o2_brief_image_collapse_command(); break;
        case 5: o2_brief_image_close(); break;
        case 6: o2_brief_panel_texture_command(0x80110000u); break;
        case 7: o2_brief_panel_expand_command(); break;
        case 8: o2_brief_panel_move_command(); break;
        case 9: o2_brief_panel_collapse_command(); break;
        case 10: o2_brief_panel_cel_command(); break;
        case 11: o2_brief_panel_flipbook_command(); break;
        case 12: o2_brief_image_layout_command(0x800EDC3Cu); break;
        default: call_guest(mem_r32(0x8010B980u + 4 * opcode), ((u32)(due)), 0x80110000u); break;
        }
    }
}
