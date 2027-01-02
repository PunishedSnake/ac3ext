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
#include "logic/seat.h"
#include "logic/split.h"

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
    /* (of two halves, logic/split.c, the first shows the last picture, which has both) */
    if (g_half != HALF_UPPER) psx_put_disp_env(mem_r32(mem_r32(G_DISPLAY_BUFFERS) + DISPLAY_BUFFER_SIZE * picture_buffer() + DISPLAY_BUFFER_DISPENV));
    psx_put_draw_env(split_env());
#ifdef AC3_NATIVE_PS2
    const uint32_t boundary = prof_now();
#else
    const uint32_t boundary = 0;
#endif
    if (!(mem_r32(sc + SCENE_FLAGS) & SCENE_FLAG_NO_DRAW))
        psx_draw_table(buffer + DISPLAY_BUFFER_OT + 8);
    return boundary;
}

/* FRAME RATE 60 (logic/smooth.c): the picture built so far, which lies between
 * the last tick and the one whose picture comes next, a field before that.
 * The game's own accounting is the tick's. Its RAM must be itself again: a
 * field that passes moves the sound, the drive and the pads on.
 * With two views (logic/split.c) it is the lower half of the tick's picture. */
void picture_between(void)
{
    extern int g_smooth_shown;
    g_smooth_shown = 1;
    psx_vsync_reach(1);
#ifdef AC3_NATIVE_PS2
    extern void gsb_flight_window(int open), gsb_flight_send(int done);
    gsb_flight_window(1);
    display_list_close();
    submit_picture();
    gsb_flight_window(0);
    gsb_flight_send(g_half != HALF_UPPER);
#else
    display_list_close();
    submit_picture();
#endif
    g_smooth_shown = 0;
}

/* Game accounting belongs to the tick's own picture. Keep the guest frame
 * across both operations. */
void frame_present(void)
{
    GUEST_FRAME(frame, 0x18);
#ifdef AC3_NATIVE_PS2
    const u32 vuf = hw_stats.vuf_ticks, vif = hw_stats.vif_ticks, send = hw_stats.send_ticks;
    extern void gsb_flight_window(int open);
    const u32 idle_start = hw_stats.vsync_ticks;
    const u32 ring = hw_stats.vif_ring_ticks, gate = hw_stats.vif_gate_ticks;
    const u32 bytes = hw_stats.tex_bytes, reads = hw_stats.reads, pressure = hw_stats.mip_pressure;
    const u32 start = prof_now();
    const int flight = g_ac3.phase_fn == 0x80033EF0u;
    if (flight) gsb_flight_window(1);
    display_list_close();
    const u32 boundary = submit_picture();
    if (flight) { extern void gsb_flight_send(int done); gsb_flight_window(0); gsb_flight_send(g_half != HALF_UPPER); }
#else
    display_list_close();
    submit_picture();
#endif
    if (g_half) split_end();
#ifdef AC3_NATIVE_PS2
    if (flight) {
        const u32 elapsed = prof_now() - start;
        const u32 idle = hw_stats.vsync_ticks - idle_start;
        flight_trace(&hw_stats, (FlightTrace){
            .submit=elapsed, .idle=idle, .terrain=hw_stats.vuf_ticks-vuf, .vif=hw_stats.vif_ticks-vif,
            .ring=hw_stats.vif_ring_ticks-ring, .gate=hw_stats.vif_gate_ticks-gate,
            .send=hw_stats.send_ticks-send, .bytes=hw_stats.tex_bytes-bytes,
            .reads=hw_stats.reads-reads, .pressure=hw_stats.mip_pressure-pressure
        });
        flight_sample(&hw_stats.active, idle <= elapsed ? elapsed - idle : elapsed);
        flight_sample(&hw_stats.idle, idle);
        flight_sample(&hw_stats.setup, boundary - start);
        flight_sample(&hw_stats.ot, elapsed - (boundary - start));
        /* Inclusive subsets of submission. Terrain can itself wait or send. */
        flight_sample(&hw_stats.vuf, hw_stats.vuf_ticks - vuf);
        flight_sample(&hw_stats.send, hw_stats.send_ticks - send);
    }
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
        seat_pad();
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
    display_add_overlay_sprites(mem_r32(scene() + SCENE_OT_FRONT));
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
