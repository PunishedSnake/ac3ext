/*
 * ports/exe_b/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_exe_b(u32 fn, const u32* r, u32* out)
{
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    s32 s(u32 v) { return ((s32)(v)); }
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out);
    switch (fn) {
    case 0x80044884u: (*out) = ((u32)(turn_pitch(a0, s(a1)))); return true;
    case 0x80055D2Cu: (*out) = msn_if_counter(a0, 34, 0x80055D2Cu, true); return true;
    case 0x80055D94u: (*out) = msn_if_counter(a0, 33, 0x80055D94u, false); return true;
    case 0x80055DFCu: (*out) = msn_if_counter(a0, 32, 0x80055DFCu, true); return true;
    case 0x80056080u: (*out) = msn_if_equal(a0, mem_r8(mem_r32(G_WORLD) + 8), 0x80056080u); return true;
    case 0x800560E4u: (*out) = msn_if_equal(a0, mem_r8(mem_r32(G_SCENE) + 916), 0x800560E4u); return true;
    case 0x80056A44u: (*out) = radio_stream_ended(); return true;
    case 0x80056C9Cu: (*out) = gmv_stream_ended(); return true;
    case 0x80057CC4u: (*out) = gmv_subtitles_loaded(); return true;
    case 0x80057170u: gmv_strip_done(); (*out) = 0; return true;
    case 0x80057CD0u: (*out) = gmv_phase0(); return true;
    case 0x80057E34u: (*out) = gmv_phase1(); return true;
    case 0x80057EBCu: (*out) = gmv_phase2(); return true;
    case 0x80038E98u: (*out) = scene_rec_view(a0); return true;
    case 0x80038F00u: (*out) = scene_rec_camera(a0); return true;
    case 0x80039028u: (*out) = scene_rec_entity(a0, true); return true;
    case 0x800390E4u: (*out) = scene_rec_entity(a0, false); return true;
    case 0x8003916Cu: (*out) = scene_rec_missile(a0); return true;
    case 0x80039230u: (*out) = scene_rec_effect(a0); return true;
    case 0x80039380u: (*out) = scene_rec_skip(a0, 0x80039380u); return true;
    case 0x80039388u: (*out) = scene_rec_segment(a0); return true;
    case 0x800393B0u: (*out) = scene_rec_skip(a0, 0x800393B0u); return true;
    case 0x80039420u: (*out) = scene_stream_loaded(); return true;
    default: return false;
    }
}

bool port_phase_exe_b(u32 fn, bool run)
{
    (void)run;
    switch (fn) {
    default: return false;
    }
}
