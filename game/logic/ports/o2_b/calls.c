/*
 * ports/o2_b/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800E03CC */
bool port_call_o2_b(u32 fn, const u32* r, u32* out)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 2) return false;
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out);
    switch (fn) {
    case 0x800E019Cu: (*out) = o2_op(4, a0, a1, a2, 0); return true;
    case 0x800E01ACu: (*out) = o2_op(5, a0, a1, a2, 0); return true;
    case 0x800E01C4u: (*out) = o2_line_command(a0, a1, a2); return true;
    case 0x800E11E4u:  (*out) = r[2]; return true;
    case 0x800E1B48u: o2_markers(); (*out) = 0; return true;
    case 0x800E1F54u:  (*out) = r[2]; return true;
    case 0x800E1F6Cu:  (*out) = r[2]; return true;
    case 0x800E1F84u:  (*out) = r[2]; return true;
    case 0x800E1F8Cu:  (*out) = r[2]; return true;
    case 0x800E6288u: o2_launch_begin(); (*out) = 0; return true;
    case 0x800E6334u: o2_launch_wait(); (*out) = 0; return true;
    case 0x800E63F4u: o2_launch_fade(); (*out) = 0; return true;
    case 0x800E65A4u: (*out) = o2_launch_direct(); return true;
    case 0x800E65F8u: (*out) = o2_launch_prompt_begin(); return true;
    case 0x800E660Cu: (*out) = o2_launch_prompt_input(); return true;
    case 0x800E6658u: o2_menus_init(); (*out) = 0; return true;
    case 0x800E7498u: o2_save_prompt_begin(); (*out) = 0; return true;
    case 0x800E7554u: o2_save_prompt_input(); (*out) = 0; return true;
    case 0x800E7758u: o2_save_presence_begin(); (*out) = 0; return true;
    case 0x800E77ECu: o2_save_presence_wait(); (*out) = 0; return true;
    case 0x800E78A0u: o2_save_pair_error_begin(); (*out) = 0; return true;
    case 0x800E7948u: o2_save_pair_error_input(); (*out) = 0; return true;
    case 0x800E80B8u: o2_save_selected_error_begin(); (*out) = 0; return true;
    case 0x800E8174u: o2_save_missing_input(); (*out) = 0; return true;
    case 0x800E83ACu: o2_save_missing_begin(); (*out) = 0; return true;
    case 0x800E8404u: o2_save_missing_wait(); (*out) = 0; return true;
    case 0x800E8454u: o2_save_card_error_begin(); (*out) = 0; return true;
    case 0x800E84E8u: o2_save_card_error_input(); (*out) = 0; return true;
    case 0x800E8600u: o2_save_unformatted_begin(); (*out) = 0; return true;
    case 0x800E868Cu: o2_save_error_fade(); (*out) = 0; return true;
    case 0x800E89F8u: o2_save_io_error_input(); (*out) = 0; return true;
    case 0x800E8B2Cu: o2_save_header_choose(); (*out) = 0; return true;
    case 0x800E8B98u: o2_save_header_read_step(); (*out) = 0; return true;
    case 0x800E8C50u: o2_save_slots_read_step(); (*out) = 0; return true;
    case 0x800E8D08u: o2_save_slot_choose(); (*out) = 0; return true;
    case 0x800E8E28u: o2_save_records_read_step(); (*out) = 0; return true;
    case 0x800E8FC4u: o2_save_confirm_begin(); (*out) = 0; return true;
    case 0x800E9068u: (*out) = o2_save_confirm_input(); return true;
    case 0x800E94E0u: o2_save_create_poll(); (*out) = 0; return true;
    case 0x800E955Cu: o2_save_icons_write_step(); (*out) = 0; return true;
    case 0x800E95DCu: o2_save_empty_header_step(); (*out) = 0; return true;
    case 0x800E97A4u: o2_save_create_error_begin(); (*out) = 0; return true;
    case 0x800EB944u: (*out) = o2_disc_wait_open(); return true;
    case 0x800EB98Cu: (*out) = o2_disc_wait_ready(); return true;
    case 0x800ED15Cu: (*out) = o2_brief_animation_reset(); return true;
    case 0x800ED16Cu: (*out) = o2_brief_image_command(); return true;
    case 0x800ED190u: (*out) = o2_brief_image_style_command(); return true;
    case 0x800ED2B4u: (*out) = o2_brief_image_expand_command(); return true;
    case 0x800ED398u: (*out) = o2_brief_image_collapse_command(); return true;
    case 0x800ED468u: (*out) = o2_brief_image_close(); return true;
    case 0x800ED498u: (*out) = o2_brief_panel_texture_command(a1); return true;
    case 0x800ED6E8u: (*out) = o2_brief_panel_expand_command(); return true;
    case 0x800ED7D4u: (*out) = o2_brief_panel_move_command(); return true;
    case 0x800ED880u: (*out) = o2_brief_panel_collapse_command(); return true;
    case 0x800ED958u: (*out) = o2_brief_panel_cel_command(); return true;
    case 0x800EDA60u: (*out) = o2_brief_panel_flipbook_command(); return true;
    case 0x800EDAD4u: (*out) = o2_brief_image_layout_command(r[31]); return true;
    case 0x800EF4F4u: (*out) = o2_brief_panels(r[17]); return true;
    case 0x800E8708u: o2_save_unformatted_input(); (*out) = 0; return true;
    case 0x800E8910u: o2_save_format_step(); (*out) = 0; return true;
    case 0x800E8D78u: o2_save_slot_select_step(); (*out) = 0; return true;
    case 0x800E8EF0u: o2_save_read_error_input(); (*out) = 0; return true;
    case 0x800E927Cu: o2_save_card_route_step(); (*out) = 0; return true;
    case 0x800E9310u: o2_save_space_step(); (*out) = 0; return true;
    case 0x800E93B8u: (*out) = o2_save_space_input(); return true;
    case 0x800E965Cu: (*out) = o2_save_write_error_input(); return true;
    case 0x800EA1C4u: (*out) = o2_save_complete_input(); return true;
    case 0x800EA2E8u: o2_save_records_begin(); (*out) = 0; return true;
    case 0x800E9824u: (*out) = o2_save_slot_input(); return true;
    case 0x800E9AB4u: o2_save_overwrite_begin(); (*out) = 0; return true;
    case 0x800E9C40u: (*out) = o2_save_overwrite_input(); return true;
    case 0x800E9E20u: o2_save_file_route_step(); (*out) = 0; return true;
    case 0x800E9EC4u: (*out) = o2_save_file_create_step(); return true;
    case 0x800E9F64u: o2_save_file_icons_step(); (*out) = 0; return true;
    case 0x800EA004u: o2_save_file_header_step(); (*out) = 0; return true;
    case 0x800EA0C8u: o2_save_file_pilot_step(); (*out) = 0; return true;
    case 0x800EA3F4u: (*out) = o2_save_record_input(); return true;
    case 0x800EA744u: o2_save_record_confirm_begin(); (*out) = 0; return true;
    case 0x800EA8ACu: (*out) = o2_save_empty_record_input(); return true;
    case 0x800EAC04u: o2_save_existing_record_input(); (*out) = 0; return true;
    case 0x800EAF44u: o2_save_record_write_begin(); (*out) = 0; return true;
    case 0x800EB064u: o2_save_record_pilot_step(); (*out) = 0; return true;
    case 0x800EB174u: o2_save_record_summary_step(); (*out) = 0; return true;
    case 0x800EB280u: (*out) = o2_save_record_error_input(); return true;
    case 0x800EB388u: o2_save_pilot_display_begin(); (*out) = 0; return true;
    case 0x800EB42Cu: o2_save_pilot_display_wait(); (*out) = 0; return true;
    case 0x800EB4F4u: o2_save_exit_confirm_begin(); (*out) = 0; return true;
    case 0x800EB57Cu: o2_save_exit_confirm_input(); (*out) = 0; return true;
    case 0x800EBBD0u: o2_save_audio_fade_begin(); (*out) = 0; return true;
    case 0x800EBC3Cu: (*out) = o2_save_audio_fade_step(); return true;
    case 0x800E7B8Cu: o2_save_card_select_begin(); (*out) = 0; return true;
    case 0x800E7CDCu: o2_save_card_select_input(); (*out) = 0; return true;
    case 0x800E6954u: o2_menus_run(); (*out) = 0; return true;
    case 0x800EB73Cu: o2_save_disc_prompt(); (*out) = 0; return true;
    case 0x800EB9ECu: o2_save_menu_init(); (*out) = 0; return true;
    case 0x800EBD48u: o2_save_menu_tick(); (*out) = 0; return true;
    default: return false;
    }
}

bool port_phase_o2_b(u32 fn, bool run)
{
    (void)run;
    switch (fn) {
    default: return false;
    }
}
