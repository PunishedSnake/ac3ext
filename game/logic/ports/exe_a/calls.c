/*
 * ports/exe_a/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_exe_a(u32 fn, const u32* r, u32* out)
{
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    s32 s(u32 v) { return ((s32)(v)); }
    switch (fn) {
    case 0x8002BEE4u: (*out) = kcd_cmd_voice(a0); return true;
    case 0x8002C2E4u: (*out) = kcd_cmd_fade_stop(a0); return true;
    case 0x80037E50u: mission_end(); return true;
    case 0x80027E80u: (*out) = ((u32)(text_field(a0, a1, a2, a3, s(arg(4)), s(arg(5)), s(arg(6))))); return true;
    case 0x800361BCu: (*out) = demo_request_replay(); return true;
    case 0x8003623Cu: (*out) = demo_start_replay(); return true;
    case 0x80031E9Cu: case 0x80031F1Cu: case 0x80031F5Cu: case 0x80031FA0u:
    case 0x80032008u: case 0x80032070u: case 0x80032078u:
        phase_hook_nothing(fn);
        return true;
    case 0x8003423Cu: (*out) = phase11(); return true;
    case 0x80034274u: (*out) = phase12(); return true;
    case 0x80034000u:
    case 0x80034160u:
    case 0x800342ACu:
    case 0x800342ECu:        g_ac3.phase_fn = fn;
        (*out) = flight_phase_frame(fn);
        return true;
    case 0x8002BDC4u: (*out) = kcd_cmd_none(a0); return true;
    case 0x8002BDCCu: (*out) = kcd_cmd_stop(a0); return true;
    case 0x8002BE14u: (*out) = kcd_cmd_stream(a0); return true;
    case 0x8002C1D4u: (*out) = kcd_cmd_video(a0); return true;
    case 0x8002C41Cu: (*out) = kcd_cmd_pause(a0); return true;
    case 0x80029A44u:
    case 0x80029D70u:
    case 0x80029E74u:
    case 0x80029FE4u:
    case 0x8002A200u:
    case 0x8002A498u:
    case 0x8002BDB0u:
    case 0x800357B4u:        (*out) = call_guest(fn, a0, a1);
        return true;
    case 0x80026044u: (*out) = boot_phase(); return true;
    case 0x80032754u: (*out) = mission_init(); return true;
    case 0x800357C0u: (*out) = loading_frame(); return true;
    case 0x800358F8u: (*out) = request_mission(); return true;
    case 0x80035A38u: (*out) = unpack_mission(); return true;
    case 0x80035F18u: (*out) = request_briefing(); return true;
    case 0x80035F98u: (*out) = unpack_briefing(); return true;
    case 0x80033EF0u:
    case 0x80034040u:        g_ac3.phase_fn = fn;
        (*out) = flight_phase_frame(fn);
        return true;
    case 0x80032F3Cu:
    case 0x800330CCu:
    case 0x8003307Cu:
    case 0x80033104u:
    case 0x800331E0u:
    case 0x8003329Cu:        g_ac3.saved_s0 = r[16];
        g_ac3.saved_s4 = r[20];
        g_ac3.saved_ra = r[31];
        run_tick(fn);
        return true;
    case 0x8002572Cu:
    case 0x800261A8u:        for (u32 next = fn == 0x8002572Cu ? boot_game() : boot_main_start(r[31]);;) {
            if (!phase_run(next)) unported(next, "a phase function");
            next = main_loop_step(g_ac3.phase_result);
        }
    default: return false;
    }
}

bool port_phase_exe_a(u32 fn, bool run)
{
    switch (fn) {
    case 0x800361BCu:        if (run) g_ac3.phase_result = demo_request_replay();
        return true;
    case 0x8003623Cu:        if (run) g_ac3.phase_result = demo_start_replay();
        return true;
    case 0x80034000u:
    case 0x80034160u:
    case 0x800342ACu:        if (run) g_ac3.phase_result = flight_phase_frame(fn);
        return true;
    case 0x8003423Cu:        if (run) g_ac3.phase_result = phase11();
        return true;
    case 0x80034274u:        if (run) g_ac3.phase_result = phase12();
        return true;
    default: return false;
    }
}
