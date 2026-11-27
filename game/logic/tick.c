/*
 * tick.c - translated from upstream AC3-decomp engine/sim/game/tick.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCENE (0x800BCE60u)

#define K_WORLD (0x800BCE54u)

#define K_PLAYER_WEAPONS (0x800BD098u)

void tick_targeting(void)
{
    const u32 st = mem_r32(K_PLAYER_WEAPONS);
    mem_w32(g_ac3.sp + 0x10, mem_r32(st + 0x1C));
    mem_w32(g_ac3.sp + 0x14, mem_r32(st + 0x08));
    mem_w32(g_ac3.sp + 0x18, mem_r32(st + 0x0C));
    mem_w32(g_ac3.sp + 0x1C, mem_r32(st + 0x10));
    targeting_update(g_ac3.sp + 0x10);
}

void tick_record(void)
{
    const u32 subject = mem_r32(g_ac3.sp + 0x24);
    if (mem_r32(mem_r32(K_PLAYER_WEAPONS) + 0x18) != subject && (mem_r32(mem_r32(K_WORLD)) & 2u))
        record_view_subject(((s32)(subject)));
    mem_w32(mem_r32(mem_r32(K_WORLD) + 0x28) + 0xBC, mem_r32(g_ac3.sp + 0x20));
    mem_w32(mem_r32(K_PLAYER_WEAPONS) + 0x18, mem_r32(g_ac3.sp + 0x24));
    if (mem_r32(mem_r32(K_WORLD)) & 2u) record_tick();
}

bool part_ported_0(s32 part)
{
    switch (part) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 14: case 15: case 17: case 18: case 19: return true;
    default: return false;
    }
}
bool run_part(s32 part)
{
    if (!part_ported_0(part)) return false;
    switch (part) {
    case 1:
        mem_w32(g_ac3.sp + 0x28, g_ac3.saved_s0);
        mem_w32(g_ac3.sp + 0x2C, g_ac3.saved_ra);
        sim_step1();
        break;
    case 2: sim_step2(); break;
    case 3: sim_step3(); break;
    case 4: sim_step4(); break;
    case 5: sim_step5(); break;
    case 6: sim_step6(); break;
    case 7: sim_step7(); break;
    case 8: sim_step8(); break;
    case 9: tick_targeting(); break;
    case 10: tick_record(); break;
    case 11: flight_frame_view(); break;
    case 12: draw_passes(); break;
    case 13: phase_leave(g_ac3.phase_fn); break;
    case 14:
        main_loop_step(g_ac3.phase_result);
        break;
    case 15: phase_enter(g_ac3.phase_fn); break;
    case 17: run_tick(g_ac3.phase_fn); break;
    case 18: g_ac3.sp += 24; break;
    case 19: break;
    default: return false;
    }
    return true;
}
bool tick_ported(u32 fn)
{
    switch (fn) {
    case 0x80032F3Cu:
    case 0x800330CCu:
    case 0x8003329Cu: return true;
    default: return false;
    }
}
void sim_tick_p7(void)
{
    GUEST_FRAME(frame, 0x30);
    if (mem_r32(mem_r32(K_SCENE)) & 0x20000000u) {
        mem_w32(g_ac3.sp + 0x28, g_ac3.saved_s0);
        mem_w32(g_ac3.sp + 0x2C, g_ac3.saved_ra);
        return;
    }
    for (int k = 1; k <= 10; ++k) run_part(k);
}
