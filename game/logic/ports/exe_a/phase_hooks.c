/*
 * ports/exe_a/phase_hooks.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/phase_hooks.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCRIPTS8 (24)
#define K_SCRIPTS64 (504)
#define K_SCRIPTS2000 (584)
#define K_SCRIPTS_END (552)

/* 80031EDC */
void phase_leave_64(void)
{
    
    GUEST_FRAME(f, 24);
    view_reset();
}

/* 80031EFC */
void phase_enter_128(void)
{
    
    GUEST_FRAME(f, 24);
    cd_cancel_streams();
}

/* 80031FA8 */
void phase_script_8(u32 k)
{
    
    GUEST_FRAME(f, 24);
    msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 4 * k + K_SCRIPTS8));
}

/* 80031FD8 */
void phase_script_64(u32 k)
{
    
    GUEST_FRAME(f, 24);
    msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 4 * k + K_SCRIPTS64));
}

/* 80032010 */
void phase_script_2000(u32 k)
{
    
    GUEST_FRAME(f, 24);
    msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 4 * k + K_SCRIPTS2000));
}

/* 80032040 */
void phase_script_end(u32 k)
{
    
    GUEST_FRAME(f, 24);
    msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 4 * k + K_SCRIPTS_END));
}
