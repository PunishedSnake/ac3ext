/*
 * ports/exe_c/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_exe_c(u32 fn, const u32* r, u32* out)
{
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out);
    switch (fn) {
    case 0x80085A94u: (*out) = particle_puff(a0, a1, a2); return true;
    case 0x80085C8Cu: (*out) = particle_growing_puff(a0, a1, a2); return true;
    case 0x80085EACu: (*out) = particle_splash(a0, a1, a2); return true;
    case 0x800860A4u: (*out) = particle_pulse(a0, a1, a2); return true;
    case 0x8005B308u: (*out) = movie_standalone_init(); return true;
    case 0x8005B4E4u: (*out) = movie_standalone_draw(); return true;
    case 0x800581C4u: (*out) = gmv_phase3(); return true;
    case 0x80058854u: (*out) = stream_video_complete(); return true;
    case 0x80067144u: (*out) = display_aircraft_list(a0); return true;
    case 0x80068A58u: (*out) = spawn_fast_bomb(a0, a1, a2, ((s32)(a3))); return true;
    case 0x80068AFCu: (*out) = spawn_large_bomb(a0, a1, a2, ((s32)(a3))); return true;
    case 0x8006903Cu: {
        const bool levelRoll = (mem_r32(a0) & 8u) != 0;
        wpn_dropped_then_thrust(a0); (*out) = levelRoll ? mem_r32(a0) : 0; return true;
    }
    case 0x80069158u: {
        const bool levelRoll = (mem_r32(a0) & 8u) != 0;
        wpn_dropped_falling(a0); (*out) = levelRoll ? mem_r32(a0) : 0; return true;
    }
    case 0x800692C4u: (*out) = missile_home(a0); return true;
    case 0x800694CCu: (*out) = missile_home_second(a0); return true;
    case 0x800696D4u: (*out) = weapon_cruise(a0); return true;
    case 0x80069900u: (*out) = weapon_split(a0); return true;
    case 0x80069A9Cu: (*out) = missile_home_always(a0); return true;
    case 0x80069C8Cu: (*out) = weapon_explode(a0); return true;
    case 0x80069D88u: (*out) = weapon_blast_small(a0); return true;
    case 0x80069E10u: (*out) = weapon_explode_target(a0); return true;
    case 0x80069EC0u: (*out) = weapon_blast_large(a0); return true;
    case 0x80069D18u: {
        const u32 phase = mem_r16(a0 + 8);
        (*out) = phase <= 1 ? mem_r16(a0 + 44) - 32u : 1u;
        wpn_bomb(a0); return true;
    }
    case 0x80069D6Cu: (*out) = mem_r16(a0 + 8) + 1u; wpn_inert(a0); return true;
    case 0x80069F48u: {
        const bool active = mem_r16(a0 + 8) <= 1;
        wpn_rocket(a0); (*out) = active ? mem_r32(a0 + 80) : 1; return true;
    }
    case 0x80069FC0u: weapon_unused_callback(); (*out) = r[2]; return true;
    case 0x8006E7E0u: (*out) = distance_scale_vector(((s32)(a0)), a1); return true;
    case 0x8006E874u: (*out) = distance_scale_angles(((s32)(a0)), a1); return true;
    default: return false;
    }
}

bool port_phase_exe_c(u32 fn, bool run)
{
    (void)run;
    switch (fn) {
    case 0x800581C4u: if (run) g_ac3.phase_result = gmv_phase3(); return true;
    default: return false;
    }
}
