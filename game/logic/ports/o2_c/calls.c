/*
 * ports/o2_c/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_o2_c(u32 fn, const u32* r, u32* out)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 2) return false;
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out);
    switch (fn) {
    case 0x800F9EC8u: (*out) = o2_selector_choose(); return true;
    case 0x80106A34u: (*out) = o2_aircraft_preview_driver(); return true;
    case 0x800FA4E4u: (*out) = o2_selector_commit_tick(); return true;
    case 0x800FABE8u: (*out) = o2_selector_alloc(); return true;
    case 0x800FD9CCu: (*out) = o2_cinematic_navigation(); return true;
    case 0x800FEF24u: (*out) = o2_transition_disc(); return true;
    case 0x800FE1E8u: (*out) = o2_cinematic_play_tick(); return true;
    case 0x800FE584u: (*out) = o2_cinematic_tick(); return true;
    case 0x80108E88u: (*out) = o2_catalogue_browse(); return true;
    case 0x800FB58Cu: (*out) = o2_ld_common_unpack(); return true;
    case 0x80108B7Cu: (*out) = o2_catalogue_begin(); return true;
    case 0x80108D90u: (*out) = o2_catalogue_load_tick(); return true;
    case 0x801092BCu: (*out) = o2_catalogue_choice_tick(); return true;
    case 0x801093E8u: (*out) = o2_catalogue_details_begin(); return true;
    case 0x80109588u: (*out) = o2_catalogue_details_tick(); return true;
    case 0x80109660u: (*out) = o2_catalogue_details_end(); return true;
    case 0x800F0A7Cu: (*out) = o2_campaign_brief_begin(); return true;
    case 0x800F0DC4u: (*out) = o2_single_brief_begin(); return true;
    case 0x80102658u: (*out) = o2_aircraft_marker_add(a0); return true;
    case 0x8010606Cu: (*out) = o2_aircraft_preview_tick(); return true;
    case 0x801062B8u: (*out) = o2_aircraft_playback_setup(); return true;
    case 0x801067B0u: (*out) = o2_aircraft_script_begin(); return true;
    case 0x801065C8u: (*out) = o2_aircraft_playback_tick(); return true;
    case 0x800FBC48u: (*out) = o2_phase2(); return true;
    case 0x800FBD74u: (*out) = o2_result_screen(); return true;
    case 0x800FBF70u: (*out) = o2_phase4(); return true;
    case 0x800F60F0u: (*out) = o2_phase0(); return true;
    case 0x800F6848u: (*out) = o2_phase1(); return true;
    case 0x800FD698u: (*out) = o2_phase6(); return true;
    case 0x800F108Cu: (*out) = o2_brief_background_resume(); return true;
    case 0x800F11BCu: (*out) = o2_brief_flight_arrived(); return true;
    case 0x800F26ECu: (*out) = o2_brief_route_exit(); return true;
    case 0x800F2EB0u: (*out) = o2_brief_disc_check(); return true;
    case 0x800F30D4u: (*out) = o2_brief_disc_retry(); return true;
    case 0x80102AA8u: (*out) = o2_aircraft_marker_move(); return true;
    case 0x80102BFCu: (*out) = o2_aircraft_caption_add(); return true;
    case 0x80102D1Cu: (*out) = o2_aircraft_wipe_begin(); return true;
    case 0x80102E78u: (*out) = o2_aircraft_move_to(); return true;
    case 0x80105E20u: (*out) = o2_aircraft_script_tick(); return true;
    case 0x800FB10Cu: (*out) = o2_selector_tick(); return true;
    case 0x800FDF64u: (*out) = o2_cinematic_difficulty(); return true;
    case 0x80107200u: (*out) = o2_front_fade_wait(); return true;
    case 0x80107270u: (*out) = o2_front_fade_tick(); return true;
    case 0x800FE0D4u: (*out) = o2_cinematic_transition(); return true;
    case 0x800FE180u: (*out) = o2_cinematic_play_begin(); return true;
    case 0x800FE444u: (*out) = o2_cinematic_catalogue(); return true;
    case 0x800F1D04u: (*out) = o2_brief_page_tick(); return true;
    case 0x800FD958u: (*out) = o2_cinematic_begin(); return true;
    case 0x800FDE78u: (*out) = o2_cinematic_leave(); return true;
    case 0x800FB4F0u: (*out) = o2_ld_common(); return true;
    case 0x800FB574u: (*out) = o2_ld_wait(); return true;
    case 0x800FBB74u: (*out) = o2_ld_done(); return true;
    case 0x800FD634u: (*out) = o2_phase5(); return true;
    case 0x800F29E8u: (*out) = o2_disc_page_check(); return true;
    case 0x800F2D1Cu: (*out) = o2_disc_page_retry(); return true;
    case 0x800F2A8Cu: (*out) = o2_disc_prompt_begin(); return true;
    case 0x800F2DC0u: (*out) = o2_disc_prompt_retry(); return true;
    case 0x800F2B6Cu: (*out) = o2_disc_prompt_open(); return true;
    case 0x800F2C34u: (*out) = o2_disc_prompt_close(); return true;
    case 0x800F1384u: (*out) = o2_brief_screen_settled(); return true;
    case 0x800F0898u: (*out) = o2_brief_begin(); return true;
    case 0x8010655Cu: (*out) = o2_aircraft_intro(); return true;
    case 0x8010673Cu: (*out) = o2_aircraft_outro(); return true;
    case 0x80106780u: (*out) = o2_aircraft_idle_draw(); return true;
    case 0x800FAA48u: (*out) = o2_selector_exit(); return true;
    case 0x800F132Cu: (*out) = o2_brief_screen_wait(); return true;
    case 0x800F2990u: (*out) = o2_brief_release(); return true;
    case 0x800FDF38u: (*out) = o2_cinematic_ready(); return true;
    case 0x80102F9Cu: (*out) = o2_aircraft_bounds_apply(); return true;
    case 0x80107358u: (*out) = o2_aircraft_panel_end(); return true;
    case 0x800F3020u: (*out) = o2_brief_drive_open(); return true;
    case 0x800F3064u: (*out) = o2_brief_drive_close(); return true;
    case 0x800FF098u: (*out) = o2_hangar_drive_open(); return true;
    case 0x800FF0BCu: (*out) = o2_hangar_drive_close(); return true;
    case 0x801071B8u: (*out) = o2_hangar_stage_exit(); return true;
    case 0x800F9E68u: (*out) = o2_selector_begin(); return true;
    case 0x800FA860u: (*out) = o2_selector_fade_in(); return true;
    case 0x800FA8E0u: (*out) = o2_selector_confirm(); return true;
    case 0x800F1B8Cu: (*out) = o2_brief_page_start(); return true;
    case 0x800F23CCu: (*out) = o2_brief_outro_wait(); return true;
    case 0x800F2820u: (*out) = o2_brief_exit(); return true;
    case 0x800F6CB4u: o2_primitive_idle(); (*out) = r[2]; return true;
    case 0x80102650u: o2_aircraft_material_idle(); (*out) = r[2]; return true;
    case 0x80105E18u: o2_aircraft_script_idle(); (*out) = r[2]; return true;
    case 0x800FEF08u: (*out) = o2_transition_reset(); return true;
    case 0x800FE564u: (*out) = o2_brief_advance(); return true;
    case 0x800F0F5Cu: (*out) = o2_brief_background_in(); return true;
    case 0x800F13DCu: (*out) = o2_brief_arrival_wait(); return true;
    case 0x800F1430u: (*out) = o2_brief_page_unpack(); return true;
    case 0x800F16C4u: (*out) = o2_brief_voice_begin(); return true;
    case 0x800F1848u: (*out) = o2_brief_picture_begin(); return true;
    case 0x800F1A7Cu: (*out) = o2_brief_fade_wait(); return true;
    case 0x800F1C8Cu: (*out) = o2_brief_voice_wait(); return true;
    case 0x800F2240u: (*out) = o2_brief_outro_begin(); return true;
    case 0x800F2618u: (*out) = o2_brief_page_delay(); return true;
    case 0x800FB6E8u: (*out) = o2_ld_brief(); return true;
    case 0x800FB7A4u: (*out) = o2_ld_progress(); return true;
    case 0x800FB7F4u: (*out) = o2_ld_brief_unpack(); return true;
    case 0x800FB948u: (*out) = o2_ld_hangar(); return true;
    case 0x800FB9C4u: (*out) = o2_ld_hangar_wait(); return true;
    case 0x800FBA30u: (*out) = o2_ld_hangar_unpack(); return true;
    case 0x800FBBE0u: (*out) = o2_ld_fade(); return true;
    case 0x800FBC0Cu: (*out) = o2_loader_fade_ready(); return true;
    case 0x800FC750u: (*out) = o2_panel_ready(); return true;
    case 0x800FCB44u: (*out) = o2_panel_strip_done(); return true;
    case 0x80102F5Cu: (*out) = o2_aircraft_panel_centre(); return true;
    case 0x80106000u: (*out) = o2_aircraft_preview_begin(); return true;
    default: return false;
    }
}

bool port_phase_o2_c(u32 fn, bool run)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 2) return false;
    (void)run;
    switch (fn) {
    case 0x800FBC48u: if (run) g_ac3.phase_result = o2_phase2(); return true;
    case 0x800FBD74u: if (run) g_ac3.phase_result = o2_result_screen(); return true;
    case 0x800FBF70u: if (run) g_ac3.phase_result = o2_phase4(); return true;
    case 0x800F60F0u: if (run) g_ac3.phase_result = o2_phase0(); return true;
    case 0x800F6848u: if (run) g_ac3.phase_result = o2_phase1(); return true;
    case 0x800FD698u: if (run) g_ac3.phase_result = o2_phase6(); return true;
    case 0x800FD634u: if (run) g_ac3.phase_result = o2_phase5(); return true;
    default: return false;
    }
}
