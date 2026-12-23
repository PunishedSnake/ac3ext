/*
 * ports/exe_d/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_exe_d(u32 fn, const u32* r, u32* out)
{
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    s32 s(u32 v) { return ((s32)(v)); }
    const u32 v0 = r[2];
    (void)a0; (void)a1; (void)a2; (void)a3; (void)arg; (void)(*out); (void)s;
    switch (fn) {
    case 0x800714E0u: player_gun(fn); (*out) = v0; return true;
    case 0x80071544u: player_gun(fn); (*out) = v0; return true;
    case 0x800715ACu: player_gun(fn); (*out) = v0; return true;
    case 0x80071614u: player_gun(fn); (*out) = v0; return true;
    case 0x8007167Cu: player_gun(fn); (*out) = v0; return true;
    case 0x80071708u: player_gun(fn); (*out) = v0; return true;
    case 0x80071950u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071A00u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071AB0u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071B54u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071BF8u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071C9Cu: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071D40u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071DE4u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071EBCu: player_special(fn, a0); (*out) = v0; return true;
    case 0x80071F60u: player_special(fn, a0); (*out) = v0; return true;
    case 0x80072004u: player_special(fn, a0); (*out) = v0; return true;
    case 0x8007A0F0u: (*out) = shot_ahead(a0, a1, s(a2)); return true;
    case 0x8007A260u: (*out) = shot_flyby(a0, a1, s(a2)); return true;
    case 0x8007A3B4u: (*out) = shot_crane(a0, a1, s(a2)); return true;
    case 0x8007A52Cu: (*out) = shot_pass(a0, a1, s(a2)); return true;
    case 0x8007A6CCu: (*out) = shot_orbit(a0, a1, s(a2)); return true;
    case 0x8007A8C4u: (*out) = shot_chase(a0, a1, s(a2)); return true;
    case 0x8007AAB4u: (*out) = shot_side(a0, a1, s(a2)); return true;
    case 0x8007AC50u: (*out) = shot_sweep(a0, a1, s(a2)); return true;
    case 0x8007E8C4u: (*out) = record_weapon(0, a0, a1, a2, a3); return true;
    case 0x8007E900u: (*out) = record_weapon(1, a0, 0, 0, 0); return true;
    case 0x8007E930u: (*out) = record_weapon(2, a0, a1, a2, 0); return true;
    case 0x8007E968u: (*out) = record_weapon(3, a0, 0, 0, 0); return true;
    case 0x80080A94u: blast_small(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80080C08u: blast_large(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x8008136Cu: smoke_fire(a0, a1); (*out) = v0; return true;
    case 0x8008158Cu: smoke_flash(a0, a1); (*out) = v0; return true;
    case 0x80081760u: smoke_black(a0, a1); (*out) = v0; return true;
    case 0x80081994u: smoke_trail_light(a0, a1); (*out) = v0; return true;
    case 0x80083554u: fx_80083554(a0, a1); (*out) = v0; return true;
    case 0x80083764u: fx_80083764(a0); (*out) = v0; return true;
    case 0x80083844u: fx_smoke(a0, a1, true); (*out) = v0; return true;
    case 0x80083A40u: fx_smoke(a0, a1, false); (*out) = v0; return true;
    case 0x80087520u: fx_80087520(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80087584u: fx_80087584(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x800877FCu: fx_800877FC(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80087C18u: fx_80087C18(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x8008812Cu: cb_8008812C(s(a0), a1); (*out) = v0; return true;
    case 0x800881BCu: fx_800881BC(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80088454u: cb_80088454(s(a0), a1); (*out) = v0; return true;
    case 0x800885DCu: fx_800885DC(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80088748u: cb_80088748(s(a0), a1); (*out) = v0; return true;
    case 0x80088968u: fx_80088968(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80088A84u: cb_80088A84(s(a0), a1); (*out) = v0; return true;
    case 0x80088EA8u: fx_80088EA8(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80088FBCu: fx_80088FBC(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x800890D8u: fx_800890D8(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x800892FCu: fx_800892FC(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80089488u: fx_80089488(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80089504u: fx_80089504(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x8008978Cu: fx_8008978C(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80089880u: fx_80089880(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80089974u: fx_80089974(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80089A04u: fx_80089A04(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x80089A94u: fx_80089A94(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x800891ECu: cb_burning(s(a0), a1, false); (*out) = v0; return true;
    case 0x80089378u: cb_burning(s(a0), a1, true); (*out) = v0; return true;
    case 0x80089C40u: cb_wreck_smoke(s(a0), a1, 3); (*out) = v0; return true;
    case 0x80089CD8u: cb_wreck_smoke(s(a0), a1, 2); (*out) = v0; return true;
    case 0x80089B24u: fx_80089B24(s(a0), s(a1), s(a2)); (*out) = v0; return true;
    case 0x8008BA8Cu: (*out) = sun_flare(a0, s(a1), s(a2)); return true;
    case 0x80089F44u: (*out) = light_glow(a0, a1); return true;
    case 0x8008A61Cu: (*out) = light_ring(a0, a1); return true;
    case 0x8008ABF0u: (*out) = light_flash(a0, a1); return true;
    default: return false;
    }
}

bool port_phase_exe_d(u32 fn, bool run)
{
    (void)run;
    switch (fn) {
    default: return false;
    }
}
