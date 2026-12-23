/*
 * flow/frame.c - the main loop: one game frame per phase function call.
 *
 * Each frame: the phase function runs (flow/phase.c), then
 * main_loop_step() applies its result, waits for the vertical blank, shows the
 * finished buffer and prepares the next frame (frame_begin), returning the
 * next phase function to run.
 *
 * The main function's own stack frame (0x18 bytes) stays open while a phase
 * runs: frame_begin reserves it and main_loop_step releases it.
 *
 * Ported from upstream AC3-decomp (sim/game/main_loop.cpp, loader.cpp).
 */
#include "flow/frame.h"
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif

#include "core/hw.h"
#include "core/mem.h"
#include "core/stack.h"
#include "core/state.h"
#include "flow/display.h"
#include "flow/phase.h"
#include "flow/scene.h"
#include "logic/port.h"   /* the translated game logic */

#define MAIN_FRAME_SIZE  0x18u
#define RCNT_SYSTEM      0xF2000001u   /* root counter 1 */

/* 800273FC: reset the scene heap to `base`. */
void scene_heap_reset(u32 base)
{
    const u32 sc = scene();
    mem_w32(sc + SCENE_HEAP_CURSOR, base);
    mem_w32(sc + SCENE_HEAP_BASE, base);
}

/* Move to the phase or group named by a phase function's result. */
void scene_apply_phase_result(u32 result)
{
    const u32 sc = scene();
    if (!result) return;
    if (result & PHASE_RESULT_GOTO_GROUP) {
        mem_w32(sc + SCENE_GROUP, result & PHASE_RESULT_INDEX_MASK);
        mem_w32(sc + SCENE_PHASE, 0);
    } else if (result & PHASE_RESULT_NEXT_GROUP) {
        mem_w32(sc + SCENE_PHASE, 0);
        mem_w32(sc + SCENE_GROUP, mem_r32(sc + SCENE_GROUP) + 1);
    } else if (result & PHASE_RESULT_GOTO_PHASE) {
        mem_w32(sc + SCENE_PHASE, result & PHASE_RESULT_INDEX_MASK);
    } else if (result & PHASE_RESULT_NEXT_PHASE) {
        mem_w32(sc + SCENE_PHASE, mem_r32(sc + SCENE_PHASE) + 1);
    }
    if (result & (PHASE_RESULT_GOTO_GROUP | PHASE_RESULT_NEXT_GROUP)) {
        /* entering a group: take its overlay and heap */
        const u32 group = G_PHASE_GROUPS + PHASE_GROUP_SIZE * mem_r32(sc + SCENE_GROUP);
        mem_w32(sc + SCENE_OVERLAY_WANTED, mem_r32(group + PHASE_GROUP_OVERLAY));
        mem_w32(sc + SCENE_OVERLAY_ARG, mem_r32(group + PHASE_GROUP_OVERLAY_ARG));
        mem_w32(sc + SCENE_GROUP_HEAP, mem_r32(group + PHASE_GROUP_HEAP));
        if (mem_r32s(sc + SCENE_OVERLAY_WANTED) < 0) mem_w32(sc + SCENE_OVERLAY_LOADED, 0xFFFFFFFFu);
    }
    if (result & PHASE_RESULT_RESET_HEAP) {
        scene_heap_reset(mem_r32(sc + SCENE_GROUP_HEAP));
        mem_w32(sc, mem_r32(sc) | SCENE_FLAG_HEAP_RESET);
    }
}

/* The overlay loader's phase for the current scene, or 0 when the group's
 * overlay is already loaded. */
u32 scene_loader_phase(void)
{
    const u32 sc = scene();
    if (mem_r32(sc + SCENE_OVERLAY_WANTED) == mem_r32(sc + SCENE_OVERLAY_LOADED)) return 0;
    return mem_r32(G_LOADER_PHASES + 4u * mem_r32(sc + SCENE_PHASE));
}

/* The phase function to run next: the loader's while the group's overlay is
 * missing, else the group's current phase. */
u32 scene_next_phase(void)
{
    const u32 sc = scene();
    if (mem_r32(sc + SCENE_OVERLAY_WANTED) != mem_r32(sc + SCENE_OVERLAY_LOADED)) return scene_loader_phase();
    const u32 phases = mem_r32(G_PHASE_GROUPS + PHASE_GROUP_SIZE * mem_r32(sc + SCENE_GROUP) + PHASE_GROUP_PHASES);
    return mem_r32(phases + 4u * mem_r32(sc + SCENE_PHASE));
}

/* 800260C0: show the buffer just built: its display and drawing
 * environments, then its primitive list. */
static inline uint32_t submit_picture(void)
{
    const u32 sc = scene();
    const u32 buffer = mem_r32(G_DISPLAY_BUFFERS) + DISPLAY_BUFFER_SIZE * mem_r32(sc + SCENE_BUFFER_INDEX);
    psx_put_disp_env(mem_r32(buffer + DISPLAY_BUFFER_DISPENV));
    {
        const u32 drawenv = mem_r32(buffer + DISPLAY_BUFFER_DRAWENV);
        display_build_draw_env_packet(drawenv);
        mem_w32(drawenv + 28, mem_r32(drawenv + 28) | 0x00FFFFFFu);  /* DR_ENV tag: end of list */
        psx_put_draw_env(drawenv);
    }
#ifdef AC3_NATIVE_PS2
    const uint32_t boundary = prof_now();
#else
    const uint32_t boundary = 0;
#endif
    if (!(mem_r32(sc + SCENE_FLAGS) & SCENE_FLAG_NO_DRAW))
        psx_draw_otag(buffer + DISPLAY_BUFFER_OT + 8);
    return boundary;
}

/* Game accounting belongs to the endpoint even if a future renderer
 * submits a second picture. Keep the guest frame across both operations. */
void frame_present(void)
{
    GUEST_FRAME(frame, 0x18);
#ifdef AC3_NATIVE_PS2
    const u32 vuf = hw_stats.vuf_ticks, vif = hw_stats.vif_ticks, send = hw_stats.send_ticks;
    extern void gsb_flight_window(int open);
    const u32 idle_start = hw_stats.vsync_ticks;
    const u32 start = prof_now();
    if (flight_budget.pending) gsb_flight_window(1);
    display_list_close();
    const u32 boundary = submit_picture();
    if (flight_budget.pending) gsb_flight_window(0);
    { extern void gsb_flight_send(void); if (g_ac3.phase_fn == 0x80033EF0u) gsb_flight_send(); }
#else
    display_list_close();
    submit_picture();
#endif
#ifdef AC3_NATIVE_PS2
    if (g_ac3.phase_fn == 0x80033EF0u) {
        const u32 elapsed = prof_now() - start;
        const u32 idle = hw_stats.vsync_ticks - idle_start;
        flight_budget.submit = picture_active_ticks(elapsed, idle);
        flight_sample(&hw_stats.submit, elapsed);
        flight_sample(&hw_stats.active, flight_budget.submit);
        flight_sample(&hw_stats.idle, idle);
        if (flight_budget.pending) {
            flight_budget.pending = 0;
            picture_budget_sample(&flight_budget, flight_budget.continuous,
                                  flight_budget.tick, flight_budget.draw, flight_budget.late);
            if (flight_budget.eligible) ++hw_stats.budget_ok;
            else if (flight_budget.blocked) ++hw_stats.budget_hold;
            else ++hw_stats.budget_skip;
        }
        flight_sample(&hw_stats.setup, boundary - start);
        flight_sample(&hw_stats.ot, elapsed - (boundary - start));
        /* Inclusive subsets of submission. Terrain can itself wait or send. */
        flight_sample(&hw_stats.vuf, hw_stats.vuf_ticks - vuf);
        flight_sample(&hw_stats.vif, hw_stats.vif_ticks - vif);
        flight_sample(&hw_stats.send, hw_stats.send_ticks - send);
    } else flight_budget = (PictureBudget){0};
#endif
    const u32 sc = scene();
    {
        const u32 flags = mem_r32(sc + SCENE_FLAGS);
        if (!(flags & SCENE_FLAG_PAUSED)) {
            if (!(flags & SCENE_FLAG_HOLD_COUNT)) mem_w32(sc + SCENE_GAME_FRAMES, mem_r32(sc + SCENE_GAME_FRAMES) + 1);
            else mem_w32(sc + SCENE_FLAGS, flags & ~SCENE_FLAG_HOLD_COUNT);
        }
    }
    mem_w32(sc + SCENE_FRAME_COUNT, mem_r32(sc + SCENE_FRAME_COUNT) + 1);
}

/* Start a frame: display changes, buffer flip, input, sound. Returns the
 * phase function to run. */
u32 frame_begin(void)
{
    display_apply_requests();
    display_flip_buffers();
    pad_poll();
    {
        const u32 sc = scene();
        input_map(sc + SCENE_PAD_RAW, sc + SCENE_PAD_INPUT, sc + SCENE_PAD_CONFIG);
    }
    sound_driver();
    g_ac3.sp -= MAIN_FRAME_SIZE;     /* main()'s frame, open while the phase runs */
    return scene_next_phase();
}

/* Finish a frame after the phase function returned `result`; returns the
 * next phase function. */
u32 main_loop_step(u32 result)
{
    if (phase_is_loader(g_ac3.phase_fn) && (result & PHASE_RESULT_LOADED)) {
        const u32 sc = scene();
        mem_w32(sc + SCENE_PHASE, 0);
        mem_w32(sc + SCENE_OVERLAY_LOADED, mem_r32(sc + SCENE_OVERLAY_WANTED));
    }
    scene_apply_phase_result(result);
    g_ac3.sp += MAIN_FRAME_SIZE;
    kcd_pump();
    {
        const u32 sc = scene();
        mem_w32(sc + SCENE_PACKET_CURSOR,
                display_add_overlay_sprites(mem_r32(sc + SCENE_OT_FRONT), mem_r32(sc + SCENE_PACKET_CURSOR)));
    }
    mem_w32(scene() + SCENE_RCNT_START, psx_get_rcnt(RCNT_SYSTEM));
    mem_w32(scene() + SCENE_RCNT_START2, psx_get_rcnt(RCNT_SYSTEM));
    psx_vsync(display_vsync_interval());
    mem_w32(scene() + SCENE_VSYNC_COUNT, psx_vsync(-1));
    frame_present();

    {
        const u32 sc = scene();
        u32 flags = mem_r32(sc + SCENE_FLAGS);
        if (flags & SCENE_FLAG_HEAP_RESET) mem_w32(sc + SCENE_FLAGS, flags & ~SCENE_FLAG_HEAP_RESET);
        flags = mem_r32(sc + SCENE_FLAGS);
        if (flags & SCENE_FLAG_NO_PAUSE) {
            /* pausing disabled: drop the pause state and any request */
            mem_w32(sc + SCENE_FLAGS, flags & ~(SCENE_FLAG_PAUSED | SCENE_FLAG_RESUME_REQUEST | SCENE_FLAG_PAUSE_REQUEST));
        } else {
            if (flags & SCENE_FLAG_PAUSE_REQUEST)
                mem_w32(sc + SCENE_FLAGS, (flags & ~SCENE_FLAG_PAUSE_REQUEST) | SCENE_FLAG_PAUSED);
            flags = mem_r32(sc + SCENE_FLAGS);
            if (flags & SCENE_FLAG_RESUME_REQUEST)
                mem_w32(sc + SCENE_FLAGS, flags & ~(SCENE_FLAG_RESUME_REQUEST | SCENE_FLAG_PAUSED));
        }
    }
    return frame_begin();
}
