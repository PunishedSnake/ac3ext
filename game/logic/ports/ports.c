/*
 * ports/ports.c - translated from upstream AC3-decomp engine/sim/game/ports/ports.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* Run the native implementation of guest function `fn` with guest registers
 * `r`; *out receives v0. The heading register the restart code inherits
 * (s3 = r[19]) is visible to the callee for the duration of the call only. */
static bool port_call_any(u32 fn, const u32 *r, u32 *out)
{
    return port_call_exe_a(fn, r, out) || port_call_exe_b(fn, r, out) || port_call_exe_c(fn, r, out) ||
           port_call_exe_d(fn, r, out) || port_call_exe_e(fn, r, out) || port_call_lib(fn, r, out) ||
           port_call_o2_a(fn, r, out) || port_call_o2_b(fn, r, out) || port_call_o2_c(fn, r, out) ||
           port_call_o134(fn, r, out) || port_call_o4(fn, r, out);
}

bool port_call(u32 fn, const u32 *r, u32 *out)
{
    const u32 saved = g_inherited_restart_heading;
    g_inherited_restart_heading = r[19];
    const bool found = port_call_any(fn, r, out);
    g_inherited_restart_heading = saved;
    return found;
}

bool port_phase(u32 fn, bool run)
{
    if (port_phase_exe_a(fn, run)) return true;
    if (port_phase_exe_b(fn, run)) return true;
    if (port_phase_exe_c(fn, run)) return true;
    if (port_phase_exe_d(fn, run)) return true;
    if (port_phase_exe_e(fn, run)) return true;
    if (port_phase_lib(fn, run)) return true;
    if (port_phase_o2_a(fn, run)) return true;
    if (port_phase_o2_b(fn, run)) return true;
    if (port_phase_o2_c(fn, run)) return true;
    if (port_phase_o134(fn, run)) return true;
    if (port_phase_o4(fn, run)) return true;
    return false;
}
