/*
 * ports/o134/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_o134(u32 fn, const u32* r, u32* out)
{
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out);
    if (mem_r32(mem_r32(G_SCENE) + 56) == 3) {
        switch (fn) {
        case 0x8011BB7Cu: (*out) = o3_phase0(); return true;
        case 0x8011C2A0u: (*out) = o3_player_done(); return true;
        case 0x8011E744u: (*out) = o3_phase1(); return true;
        default: return false;
        }
    }
    if (mem_r32(mem_r32(G_SCENE) + 56) != 1) return false;
    switch (fn) {
    case 0x800D0074u: (*out) = o1_account_card_select(); return true;
    case 0x800CD9A8u: t1_menu_init(); (*out) = 0; return true;
    case 0x800CDB64u: t1_menu_run(); (*out) = 0; return true;
    case 0x800CE290u: (*out) = o1_transition_step(); return true;
    case 0x800CE5ACu: t1_name_run(); (*out) = 0; return true;
    case 0x800CF06Cu: t1_sound_settings(); (*out) = 0; return true;
    case 0x800CF7B4u: t1_screen_position(); (*out) = 0; return true;
    case 0x800D181Cu: t1_new_run(); (*out) = 0; return true;
    case 0x800D3B3Cu: (*out) = o1_saved_account_run(); return true;
    case 0x800DA9DCu: (*out) = t1_clip_wipe() ? 1u : 0u; return true;
    case 0x800DACD0u: (*out) = t1_clip_open() ? 1u : 0u; return true;
    case 0x800DAE44u: (*out) = t1_op(0, a0, a1, a2); return true;
    case 0x800DB024u: (*out) = t1_op(1, a0, a1, a2); return true;
    case 0x800DB254u: (*out) = t1_op(2, a0, a1, a2); return true;
    case 0x800DB374u: (*out) = t1_op(3, a0, a1, a2); return true;
    case 0x800DB834u: (*out) = t1_op(4, a0, a1, a2); return true;
    case 0x800DB928u: (*out) = t1_op(6, a0, a1, a2); return true;
    case 0x800DC6C4u: t1_screen(a0); (*out) = 0; return true;
    case 0x800D0E54u: (*out) = o1_account_pilot_select(); return true;
    case 0x800D1108u: (*out) = o1_account_overwrite_choice(); return true;
    case 0x800D2FB8u: (*out) = o1_saved_rank_choice(); return true;

    case 0x800D2994u: (*out) = o1_saved_pilot_load(); return true;
    case 0x800D1300u: (*out) = o1_account_directory_write_poll(); return true;
    case 0x800D13B8u: (*out) = o1_account_pilot_write_poll(); return true;

    case 0x800CCC90u: t1_title_init(); (*out) = 0; return true;
    case 0x800CCD48u:        t1_title_run(); (*out) = (mem_r32(mem_r32(G_SCENE) + 300) & 64u)
            ? mem_r32(0x800DD9D0u) : mem_r32(mem_r32(0x800DD9D0u) + 120); return true;
    case 0x800CEB90u: (*out) = o1_name_choice(); return true;
    case 0x800CECF8u: t1_difficulty(); (*out) = mem_r32(mem_r32(0x800DD9D0u) + 72); return true;
    case 0x800D3584u: (*out) = o1_new_pilot_difficulty(); return true;
    case 0x800DC434u: t1_menu_text(); (*out) = mem_r32(0x800DDA58u); return true;
    case 0x800DC5ECu: t1_text_list(); (*out) = 0; return true;

    case 0x800CFA94u: (*out) = o1_display_position_choice(); return true;
    case 0x800D29FCu: (*out) = o1_save_profiles_read_poll(); return true;
    case 0x800D2E74u: (*out) = o1_rank_menu_begin(); return true;
    case 0x800D3840u: (*out) = o1_mission_disc_choice(); return true;
    case 0x800D1DCCu: (*out) = o1_saved_card_choice(); return true;
    case 0x800D26F0u: (*out) = o1_saved_pilot_choice(); return true;

    case 0x800D06D4u: (*out) = o1_account_free_blocks_poll(); return true;
    case 0x800D0848u: (*out) = o1_account_file_create_poll(); return true;
    case 0x800D08DCu: (*out) = o1_account_header_write_poll(); return true;
    case 0x800D0978u: (*out) = o1_account_empty_directory_write_poll(); return true;
    case 0x800D0B0Cu: (*out) = o1_account_directory_read_poll(); return true;
    case 0x800D0BFCu: (*out) = o1_account_pilots_read_poll(); return true;
    case 0x800D23CCu: (*out) = o1_save_directory_read_poll(); return true;
    case 0x800D248Cu: (*out) = o1_save_pilots_read_poll(); return true;
    case 0x800DA520u: (*out) = o1_flow_disc_check(); return true;

    case 0x800D076Cu: (*out) = o1_account_empty_panel_choice(); return true;
    case 0x800D0A10u: (*out) = o1_account_saved_panel_choice(); return true;
    case 0x800D0CECu: (*out) = o1_account_alternate_panel_choice(); return true;
    case 0x800CFEA4u: (*out) = o1_title_missing_account_choice(); return true;
    case 0x800D1B2Cu: (*out) = o1_unavailable_card_menu_begin(); return true;
    case 0x800CFF90u: (*out) = o1_title_saved_card_panel_begin(); return true;
    case 0x800D2600u: (*out) = o1_save_progress_panel_begin(); return true;
    case 0x800D1618u: (*out) = o1_disc_choice_poll(); return true;

    case 0x800CFC94u: (*out) = o1_title_new_account_choice(); return true;
    case 0x800CEF44u: (*out) = o1_title_button_choice(); return true;
    case 0x800D1488u: (*out) = o1_account_create_choice(); return true;
    case 0x800D1CF0u: (*out) = o1_saved_account_chooser_begin(); return true;
    case 0x800D1C18u: (*out) = o1_cards_unavailable_poll(); return true;
    case 0x800D0548u: (*out) = o1_account_format_choice(); return true;
    case 0x800D2AE8u: (*out) = o1_save_dialog_choice(); return true;
    case 0x800CFDCCu: (*out) = o1_title_unavailable_cards_begin(); return true;
    case 0x800D0384u: (*out) = o1_account_missing_panel_choice(); return true;
    case 0x800D0460u: (*out) = o1_account_unformatted_panel_begin(); return true;
    case 0x800D061Cu: (*out) = o1_account_card_format_poll(); return true;
    case 0x800CF750u: (*out) = o1_title_panel15_begin(); return true;
    case 0x800CFA34u: (*out) = o1_title_panel16_begin(); return true;
    case 0x800CF004u: (*out) = o1_title_panel14_begin(); return true;
    case 0x800CEB20u: (*out) = o1_title_panel12_begin(); return true;
    case 0x800CEECCu: (*out) = o1_title_panel13_begin(); return true;
    case 0x800CFBD0u: (*out) = o1_title_panel_choice_poll(); return true;
    case 0x800CEC70u: (*out) = o1_title_panel10_begin(); return true;
    case 0x800D1080u: (*out) = o1_account_panel21_begin(); return true;
    case 0x800CE518u: (*out) = o1_title_panel11_begin(); return true;
    case 0x800D0DC8u: (*out) = o1_account_panel20_begin(); return true;
    case 0x800D02DCu: (*out) = o1_account_missing_panel_begin(); return true;
    case 0x800CFB2Cu: (*out) = o1_title_panel17_begin(); return true;
    case 0x800D255Cu: (*out) = o1_card_save_prompt_poll(); return true;
    case 0x800D16D4u: (*out) = o1_drive_prompt_begin(); return true;
    case 0x800D15C4u: (*out) = o1_account_marker_begin(); return true;
    case 0x800CFD60u: (*out) = o1_title_cards_poll_finish(); return true;
    case 0x800D1738u: (*out) = o1_drive_prompt_poll(); return true;
    case 0x800D1798u: (*out) = o1_account_cards_begin(); return true;
    case 0x800D3A24u: (*out) = o1_account_drive_prompt_begin(); return true;
    case 0x800D1A5Cu: (*out) = o1_card_selection_fade_begin(); return true;
    case 0x800D34FCu: (*out) = o1_account_confirmation_begin(); return true;
    case 0x800D37FCu: (*out) = o1_account_marker_reset(); return true;
    case 0x800D3AE8u: (*out) = o1_account_exit_panel_begin(); return true;
    case 0x800D2154u: (*out) = o1_card_format_prompt_begin(); return true;
    case 0x800D2268u: (*out) = o1_card_empty_prompt_begin(); return true;
    case 0x800D202Cu: (*out) = o1_card_missing_prompt_begin(); return true;
    case 0x800D20BCu: (*out) = o1_card_missing_prompt_poll(); return true;
    case 0x800D21D0u: (*out) = o1_card_format_prompt_poll(); return true;
    case 0x800D22E4u: (*out) = o1_card_empty_prompt_poll(); return true;
    case 0x800D1554u: (*out) = o1_account_timeout_poll(); return true;
    case 0x800D0668u: (*out) = o1_card_formatted_poll(); return true;
    case 0x800D1ADCu: (*out) = o1_card_initial_poll_finish(); return true;
    case 0x800D237Cu: (*out) = o1_card_creation_begin(); return true;
    case 0x800D7600u: (*out) = o1_account_exit_poll(); return true;
    case 0x800DAC98u: (*out) = o1_clip_fade_done(); return true;
    case 0x800CFD28u: (*out) = o1_title_animation_begin(); return true;
    case 0x800D2954u: (*out) = o1_account_command_begin(); return true;
    case 0x800CE24Cu: (*out) = o1_title_selection_begin(); return true;
    case 0x800DA6B8u: (*out) = o1_drive_transition(); return true;
    case 0x800CFC38u: (*out) = o1_title_attract_begin(); return true;
    case 0x800D12A4u: (*out) = o1_account_selection_begin(); return true;
    case 0x800D3A8Cu: (*out) = o1_account_drive_transition(); return true;
    case 0x800DA9D4u: (*out) = o1_draw_complete(); return true;
    case 0x800DA4F4u: (*out) = o1_flow_auxiliary(a0); return true;
    case 0x800DB910u: (*out) = o1_clip_select(a0); return true;
    case 0x800D0AECu: (*out) = o1_menu_timer_advance(); return true;
    case 0x800D75E4u: (*out) = o1_account_exit_begin(); return true;
    case 0x800DA504u: (*out) = o1_flow_clear(); return true;
    case 0x800DA694u: (*out) = o1_drive_ready(); return true;
    case 0x800D8F34u: o1_empty_8f34(); (*out) = r[2]; return true;
    case 0x800DC42Cu: o1_empty_c42c(); (*out) = r[2]; return true;
    case 0x800DC5E4u: o1_empty_c5e4(); (*out) = r[2]; return true;
    case 0x800DC694u: o1_empty_c694(); (*out) = r[2]; return true;
    case 0x800DC69Cu: o1_empty_c69c(); (*out) = r[2]; return true;
    case 0x800DC6A4u: o1_empty_c6a4(); (*out) = r[2]; return true;
    case 0x800DC6ACu: o1_empty_c6ac(); (*out) = r[2]; return true;
    case 0x800DC6B4u: o1_empty_c6b4(); (*out) = r[2]; return true;
    case 0x800DC6BCu: o1_empty_c6bc(); (*out) = r[2]; return true;
    default: return false;
    }
}

bool port_phase_o134(u32 fn, bool run)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 3) return false;
    switch (fn) {
    case 0x8011BB7Cu: if (run) g_ac3.phase_result = o3_phase0(); return true;
    case 0x8011E744u: if (run) g_ac3.phase_result = o3_phase1(); return true;
    default: return false;
    }
}
