/*
 * ports/exe_e/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_exe_e(u32 fn, const u32* r, u32* out)
{
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out);
    switch (fn) {
    case 0x8008E4F8u: draw_high_cloud_streaks(); (*out) = 0; return true;
    case 0x8008EB58u: draw_rain_streaks(); (*out) = 0; return true;
    case 0x8008F1B8u: draw_snow_flakes(); (*out) = 0; return true;
    case 0x8008F580u: draw_large_flecks(); (*out) = 0; return true;
    case 0x8008C9D4u: (*out) = draw_horizon_fan(a0); return true;
    case 0x8008D678u: (*out) = draw_sun_cross(a0); return true;
    case 0x8009B6B8u: (*out) = overlay_load_begin(a0, a1); return true;
    case 0x8009B7CCu: (*out) = overlay_load_poll(); return true;
    case 0x8009B6ACu: (*out) = overlay_record_done(); return true;
    case 0x8009B904u: (*out) = scene_record_done(); return true;
    case 0x8008D140u: (*out) = draw_central_annular_glow(a0); return true;
    case 0x8008D244u: (*out) = draw_small_annular_glow(a0); return true;
    case 0x8008D348u: (*out) = draw_paired_annular_glows(a0); return true;
    case 0x8008C0A0u: (*out) = draw_engine_flames(a0); return true;
    case 0x8008D4E8u: (*out) = projected_glow(a0); return true;
    case 0x8008E038u: (*out) = draw_speed_streaks(); return true;
    default: return false;
    }
}

bool port_phase_exe_e(u32 fn, bool run)
{
    (void)run;
    switch (fn) {
    default: return false;
    }
}
