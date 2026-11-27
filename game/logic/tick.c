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

bool part_ported_1(s32 part, u32 target)
{
    if (!part_ported_0(part)) return false;
    switch (part) {
    case 13: case 15: return phase_ported(target);
    case 17: return tick_ported(target);
    default: return true;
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
        main_loop(g_ac3.phase_result);
        break;
    case 15: phase_enter(g_ac3.phase_fn); break;
    case 17: run_tick(g_ac3.phase_fn); break;
    case 18: g_ac3.sp += 24; break;
    case 19: break;
    default: return false;
    }
    return true;
}

bool phase_ported(u32 fn)
{
    switch (fn) {
    case 0x80026044u:
    case 0x8009B6B8u:
    case 0x8009B7CCu:
    case 0x80032754u:
    case 0x800357C0u:
    case 0x800358F8u:
    case 0x80035A38u:
    case 0x80035F18u:
    case 0x80035F98u:
    case 0x80033EF0u:
    case 0x80034040u:
    case 0x800342ECu:
    case 0x80057CD0u:
    case 0x80057E34u:
    case 0x80057EBCu:
    case 0x800581C4u: return true;
    default: return false;
    }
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

bool overlay_phase_ported(u32 overlay, u32 fn)
{
    switch (overlay) {
    case 1:
        switch (fn) {
        case 0x800CCE98u: case 0x800CD07Cu: case 0x800CC5D8u: case 0x800CC764u: return true;
        default: return false;
        }
    case 2:
        switch (fn) {
        case 0x800F60F0u: case 0x800F6848u: case 0x800FBC48u: case 0x800FBD74u: case 0x800FBF70u:
        case 0x800FD634u: case 0x800FD698u: case 0x800CDCD4u: case 0x800CDF40u: return true;
        default: return false;
        }
    case 4:
        return fn == 0x800CED74u || fn == 0x800CEEFCu;
    default: return false;
    }
}

bool runs_phase(u32 fn)
{
    return phase_ported(fn) || overlay_phase_ported(mem_r32(mem_r32(K_SCENE) + 56), fn) || port_phase(fn, false);
}

bool up_run_phase(u32 fn)
{
    if (port_phase(fn, false)) {
        g_ac3.phase_fn = fn;
        port_phase(fn, true);
        return true;
    }
    if (!runs_phase(fn)) {
        u32 out = 0;
        if (!call_address(fn, 0, 0, 0, 0, &(out))) return false;
        g_ac3.phase_fn = fn;
        g_ac3.phase_result = out;
        return true;
    }
    g_ac3.phase_fn = fn;
    if (!phase_ported(fn)) {
        const u32 ovl = mem_r32(mem_r32(K_SCENE) + 56);
        if (ovl == 1) g_ac3.phase_result = run_title_phase(fn);
        else if (ovl == 2) g_ac3.phase_result = run_o2_phase(fn);
        return true;
    }
    if (is_loader(fn)) run_loader(fn);
    else if (fn == 0x80026044u) g_ac3.phase_result = boot_phase();
    else if (fn == 0x80032754u) g_ac3.phase_result = mission_init();
    else if (fn == 0x800357C0u) g_ac3.phase_result = loading_frame();
    else if (fn == 0x800358F8u) g_ac3.phase_result = request_mission();
    else if (fn == 0x80035A38u) g_ac3.phase_result = unpack_mission();
    else if (fn == 0x80035F18u) g_ac3.phase_result = request_briefing();
    else if (fn == 0x80035F98u) g_ac3.phase_result = unpack_briefing();
    else if (fn == 0x80057CD0u || fn == 0x80057E34u || fn == 0x80057EBCu || fn == 0x800581C4u)
        g_ac3.phase_result = run_gmv_phase(fn);
    else g_ac3.phase_result = flight_phase_frame(fn);
    return true;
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
