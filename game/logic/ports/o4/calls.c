/*
 * ports/o4/calls.c - translated from upstream AC3-decomp engine/sim/game/ports/o4/calls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool port_call_o4(u32 fn, const u32* r, u32* out)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 4) return false;
    const u32 a0 = r[4], a1 = r[5], a2 = r[6], a3 = r[7];
    u32 arg(u32 k) { return mem_r32(r[29] + 0x10 + 4 * (k - 4)); }
    s32 s(u32 v) { return ((s32)(v)); }
    switch (fn) {
    case 0x800CDFECu: (*out) = o4_cursor_back(); return true;
    case 0x800CE554u: (*out) = o4_draw_text(a0, a1, s(a2), s(a3), arg(4)); return true;
    case 0x800CED74u: (*out) = o4_phase0(); return true;
    case 0x800CEEFCu: (*out) = o4_phase1(); return true;
    default: return false;
    }
}

bool port_phase_o4(u32 fn, bool run)
{
    if (mem_r32(mem_r32(G_SCENE) + 56) != 4) return false;
    switch (fn) {
    case 0x800CED74u:        if (run) g_ac3.phase_result = o4_phase0();
        return true;
    case 0x800CEEFCu:        if (run) g_ac3.phase_result = o4_phase1();
        return true;
    default: return false;
    }
}
