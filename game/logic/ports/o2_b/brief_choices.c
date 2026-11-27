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

/* AC3_TODO: template<class DrawMode> void choice_tick(Game& game, Memory& m, u32 stackWord, bool finalPage, DrawMode&& drawMode) { const u32 buffer = m.r32(m.r32(g::kScene) + 4), state = brief(m); */

static const u32 ot = mem_r32(mem_r32(K_MENU) + 8), modes = state + 6252 + 24 * buffer;

/* AC3_TODO: declaration link(m, modes, ot); */

static const s32 page = mem_r16s(mem_r32(state + 6300));

/* AC3_TODO: unparsed block */

/* AC3_TODO: unparsed block */

/* AC3_TODO: unparsed block */

/* AC3_TODO: declaration game.o2_flag(3, m.r8(brief(m) + kSide)); */

/* AC3_TODO: unparsed block */

/* 800EE0D8 */
void o2_brief_choices_tick(void)
{
    
    GUEST_FRAME(frame, 40);
    choice_tick(* AC3_TODO(this) , g_m, FRAME_AT(frame, 16), false,
        [ AC3_TODO(this) ](u32 packet, u32 page) { set_draw_mode(packet, 0, 0, page, 0); });
}

/* 800EE570 */
void o2_brief_choices_final_tick(void)
{
    
    GUEST_FRAME(frame, 40);
    choice_tick(* AC3_TODO(this) , g_m, FRAME_AT(frame, 16), true,
        [ AC3_TODO(this) ](u32 packet, u32 page) { set_draw_mode(packet, 0, 0, page, 0); });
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
