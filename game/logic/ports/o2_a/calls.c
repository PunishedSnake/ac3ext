/*
 * ports/o2_a/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_o2_a(u32 fn, const u32* r, u32* out)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 2) return false;
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out);
    switch (fn) {
    case 0x800CF9A8u: (*out) = o2_selector_grid_input(); return true;
    case 0x800D0C34u: (*out) = o2_panel_grid_input(); return true;
    case 0x800CDF40u: (*out) = o2_phase8(); return true;
    case 0x800DA444u: (*out) = o2_controller_calibration_tick(); return true;
    case 0x800D8CA8u: (*out) = o2_metadata_page_tick(r[19]); return true;
    case 0x800D013Cu: (*out) = o2_selector_variant_input(); return true;
    case 0x800DE3CCu: (*out) = o2_parent_dialog_tick(); return true;
    case 0x800D3088u: o2_campaign_dialog_begin(); (*out) = 0; return true;
    case 0x800DB3F8u: o2_alignment_test(); (*out) = 0; return true;
    case 0x800DB714u: o2_screen_adjust_input(); (*out) = 0; return true;
    case 0x800DCE0Cu: o2_save_grid_setup(); (*out) = 0; return true;
    case 0x800DC144u: o2_campaign_summary_setup(); (*out) = 0; return true;
    case 0x800D0588u: o2_selector_allocate(); (*out) = 0; return true;
    case 0x800D09E8u: o2_panel_setup(); (*out) = 0; return true;
    case 0x800DE188u: o2_parent_dialog_setup(); (*out) = 0; return true;
    case 0x800DE540u: o2_parent_dialog_resume(); (*out) = 0; return true;
    case 0x800D2BCCu: o2_dialog_first_choice_apply(); (*out) = 0; return true;
    case 0x800D2DF0u: o2_dialog_second_choice_input(); (*out) = 0; return true;
    case 0x800D2568u: (*out) = o2_dialog_first_choice_input(); return true;
    case 0x800DAA6Cu: (*out) = o2_sound_settings(); return true;
    case 0x800DC43Cu: (*out) = o2_pilot_records(); return true;
    case 0x800DD1D0u: (*out) = o2_sound_test(); return true;
    case 0x800DA66Cu: o2_options_choice_input(); (*out) = 0; return true;
    case 0x800DA870u: o2_options_choice_apply(); (*out) = 0; return true;
    case 0x800CF854u: o2_selector_screen_begin(); (*out) = 0; return true;
    case 0x800DBAECu: (*out) = o2_settings_menu_begin(a0); return true;
    case 0x800DBC94u: (*out) = o2_settings_menu_input(a0); return true;
    case 0x800DC0A0u: o2_settings_dialog_tick(); (*out) = 0; return true;
    case 0x800D0034u: o2_selector_image_ready(); (*out) = 0; return true;
    case 0x800D12E0u: o2_panel_loader_tick(); (*out) = 0; return true;
    case 0x800DCC80u: o2_dialog_hangar_fade(); (*out) = 0; return true;
    case 0x800DF2E8u: (*out) = o2_clip_reveal_width(); return true;
    case 0x800CFF5Cu: o2_selector_page_transition(); (*out) = 0; return true;
    case 0x800D07C0u: (*out) = o2_selector_dispatch(a1); return true;
    case 0x800DBFC4u: (*out) = o2_scene_settings_apply(a0); return true;
    case 0x800CEB94u: o2_dialog_archive_install(); (*out) = 0; return true;
    case 0x800CEA6Cu: o2_frontend_images_relocate(); (*out) = 0; return true;
    case 0x800CE7ECu: o2_frontend_images_upload(); (*out) = 0; return true;
    case 0x800CE924u: o2_frontend_three_images_upload(); (*out) = 0; return true;
    case 0x800DDFA4u: o2_dialog_archive_ready(); (*out) = 0; return true;
    case 0x800D240Cu: o2_dialog_page_begin(); (*out) = 0; return true;
    case 0x800DA4F4u: o2_options_dialog_begin(); (*out) = 0; return true;
    case 0x800DE078u: o2_dialog_launch_input(); (*out) = 0; return true;
    case 0x800CD7F0u: (*out) = o2_p7_setup(); return true;
    case 0x800CDCD4u: (*out) = o2_phase7(); return true;
    case 0x800CDAF4u: (*out) = o2_hangar_backdrop_fade(); return true;
    case 0x800D1214u: (*out) = o2_brief_setup_dispatch(a0, a1); return true;
    case 0x800D1258u: (*out) = o2_brief_disc_dispatch(a0, a1); return true;
    case 0x800D129Cu: (*out) = o2_brief_resume_dispatch(a0, a1); return true;
    case 0x800DCBE0u: o2_dialog_save_dispatch(a0, a1); (*out) = 0; return true;
    case 0x800CEAFCu: o2_dialog_load_base(); (*out) = 0; return true;
    case 0x800CEC70u: o2_dialog_load_extra(); (*out) = 0; return true;
    case 0x800D911Cu: o2_dialog_colours_reset(); (*out) = 0; return true;
    case 0x800D2FA8u: o2_dialog_page_after_fade(); (*out) = 0; return true;
    case 0x800CE75Cu: o2_frontend_archive_first(); (*out) = 0; return true;
    case 0x800CE894u: o2_frontend_archive_second(); (*out) = 0; return true;
    case 0x800CE9E4u: o2_frontend_archive_third(); (*out) = 0; return true;
    case 0x800D1418u: o2_frontend_archive_fourth(); (*out) = 0; return true;
    case 0x800D14D0u: o2_frontend_archive_fifth(); (*out) = 0; return true;
    case 0x800DCB5Cu: o2_dialog_phase_six(); (*out) = 0; return true;
    case 0x800D04F4u: o2_selector_screen_reset(); (*out) = 0; return true;
    case 0x800DE4BCu: o2_hangar_backdrop_restore(); (*out) = 0; return true;
    case 0x800CD7C0u: (*out) = o2_p7_buffer(); return true;
    case 0x800CDBF0u: (*out) = o2_hangar_mode_begin(); return true;
    case 0x800CDC68u: (*out) = o2_hangar_mode_active(); return true;
    case 0x800D24E8u: o2_dialog_first_fade_tick(); (*out) = 0; return true;
    case 0x800D2D74u: o2_dialog_second_fade_tick(); (*out) = 0; return true;
    case 0x800DA5ECu: o2_dialog_confirm_fade(); (*out) = 0; return true;
    case 0x800DCDC4u: o2_dialog_fade_reset(); (*out) = 0; return true;
    case 0x800CED08u: o2_aircraft_request_ready(); (*out) = 0; return true;
    case 0x800D1410u: (*out) = o2_frontend_idle(r[2]); return true;
    case 0x800D14A0u: o2_frontend_request_ready(); (*out) = 0; return true;
    case 0x800D1558u: o2_frontend_secondary_ready(); (*out) = 0; return true;
    case 0x800DE718u: o2_frontend_reset(); (*out) = 0; return true;
    case 0x800DE73Cu: o2_frontend_cancel(); (*out) = 0; return true;
    case 0x800DEFF4u: (*out) = o2_clip_wipe(); return true;
    case 0x800DF45Cu: (*out) = o2_clip_ease(false); return true;
    case 0x800DF5D8u: (*out) = o2_clip_ease(true); return true;
    case 0x800DF760u: (*out) = o2_op(0, a0, a1, a2, 0); return true;
    case 0x800DF940u: (*out) = o2_op(1, a0, a1, a2, 0); return true;
    case 0x800DFBA8u: (*out) = o2_op(2, a0, a1, a2, 0); return true;
    case 0x800DFCC8u: (*out) = o2_op(3, a0, a1, a2, r[18]); return true;
    case 0x800CE554u: o2_aircraft_load_begin(a0, r[18]); (*out) = 0; return true;
    case 0x800CE6B0u: o2_aircraft_load_wait(); (*out) = 0; return true;
    case 0x800CE6ECu: o2_aircraft_load_relocate(); (*out) = 0; return true;
    case 0x800CE754u: (*out) = o2_aircraft_load_idle(r[2]); return true;
    case 0x800CED38u: o2_aircraft_screen_wait(); (*out) = 0; return true;
    case 0x800CEDA8u: o2_aircraft_choice_input(); (*out) = 0; return true;
    case 0x800CF1DCu: o2_aircraft_choice_apply(); (*out) = 0; return true;
    case 0x800CF364u: o2_aircraft_screen_begin(); (*out) = 0; return true;
    case 0x800CF494u: o2_aircraft_menu_tick(); (*out) = 0; return true;
    case 0x800DEFECu: (*out) = o2_clip_accept(); return true;
    case 0x800DF2B0u: (*out) = o2_clip_fade_complete(); return true;
    default: return false;
    }
}

bool port_phase_o2_a(u32 fn, bool run)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 2) return false;
    switch (fn) {
    case 0x800CDF40u: if (run) g_ac3.phase_result = o2_phase8(); return true;
    default: return false;
    }
}
