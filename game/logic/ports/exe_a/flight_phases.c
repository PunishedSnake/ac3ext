/*
 * ports/exe_a/flight_phases.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/flight_phases.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CAM_STATE (0x800BD098u)

#define K_RETRY_TEXT (0x800235F4u)

/* 80026350 */
u32 flow_scene_machine(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 sc = mem_r32(G_SCENE);
    const bool loading = mem_r32(sc + 52) != mem_r32(sc + 56);
    const u32 fn = scene_next_phase();
    if (!phase_run(fn)) unported(fn, "a phase function");
    const u32 r = g_ac3.phase_result;
    if (loading && (r & 0x2000000u)) {
        const u32 s = mem_r32(G_SCENE);
        mem_w32(s + 48, 0);
        mem_w32(s + 56, mem_r32(s + 52));
    }
    scene_apply_phase_result(r);
    return 0;
}

/* 8003307C */
void sim_tick_p8(void)
{
    
    GUEST_FRAME(f, 24);
    scene_tick();
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    bullets_replay();
    sim_step7();
}

/* 80033104 */
void sim_tick_p10(void)
{
    
    GUEST_FRAME(f, 0x30);
    mem_w32(g_ac3.sp + 0x2C, g_ac3.saved_ra);
    mem_w32(g_ac3.sp + 0x28, g_ac3.saved_s0);
    mission_end_dispatch(0, 0);
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    if (mem_r32(mem_r32(G_WORLD) + 4) & 0x1000u) return;
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    sim_step1();
    sim_step2();
    sim_step3();
    sim_step4();
    sim_step5();
    sim_step6();
    sim_step7();
    sim_step8();
    mem_w32(g_ac3.sp + 0x10, mem_r32(mem_r32(K_CAM_STATE) + 0x1C));
    targeting_update(g_ac3.sp + 0x10);
    mem_w32(view + 0xBC, mem_r32(g_ac3.sp + 0x20));
    mem_w32(mem_r32(K_CAM_STATE) + 0x18, mem_r32(g_ac3.sp + 0x24));
}

/* 800332A4 */
void phase11_frame(void)
{
    
    GUEST_FRAME(f, 24);
    mission_movie_tick();
}

/* 800332C4 */
void phase12_frame(void)
{
    
    GUEST_FRAME(f, 24);
    movie_mission_draw();
}

/* 8003423C */
u32 phase11(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w, mem_r32(w) & ~2u);
    phase11_frame();
    return world_frame();
}

/* 80034274 */
u32 phase12(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w, mem_r32(w) & ~2u);
    phase12_frame();
    return world_frame();
}

/* 8003514C */
void retry_prompt_input(void)
{
    
    const u32 w = mem_r32(G_WORLD);
    const u32 fl = mem_r32(w);
    mem_w32(w, fl | 0x40u);
    if (mem_r32(mem_r32(G_SCENE) + 300) & 0x40u) mem_w32(w, fl | 0x60u);
}

/* 800353E8 */
u32 retry_prompt_draw(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x20);
    s32 level = mem_r16s(G_SIN_COS + ((mem_r32(mem_r32(G_WORLD) + 12) << 9) & 0x7E00u)) >> 2;
    if (level < 0) level = -level;
    const u32 color = ((u32)(level >> 6)) << 8;
    mem_w32(FRAME_AT(f, 0x10), color);
    mem_w32(FRAME_AT(f, 0x14), K_RETRY_TEXT);
    return text_line(ot, p, 40, 212, color, K_RETRY_TEXT);
}

void phase10_tail(void)
{
    if (mem_r32(mem_r32(G_WORLD) + 4) & 0x1000u) {
        retry_prompt_input();
        const u32 w = mem_r32(G_WORLD);
        const u32 p = retry_prompt_draw(mem_r32(mem_r32(G_SCENE) + 12), mem_r32(w + 20));
        const u32 w2 = mem_r32(G_WORLD), sc = mem_r32(G_SCENE);
        mem_w32(w2 + 20, p);
        mem_w32(sc, mem_r32(sc) | 0x2000000u);
        if (mem_r32(w2) & 0x20u) {
            mem_w32(w2, mem_r32(w2) & ~0x20u);
            voices_off();
            rumble_clear();
            request_exit(1024, mem_r32(mem_r32(G_WORLD) + 8));
            player_activate_parameter();
        }
    }
    g_ac3.phase_result = world_frame();
}
