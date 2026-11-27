/*
 * frame.c - translated from upstream AC3-decomp engine/sim/game/frame.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_LIBGPU_TAIL (0x800BBA24u)

#define K_LIBGPU_TAIL_NEXT (0x800BBA10u)

#define K_OT_TERM (0x00FFFFFFu)

typedef struct FlightPhase {
    u32 fn, tick, ret;
} FlightPhase;

static const FlightPhase K_FLIGHT_PHASES[] = {
    {0x80033EF0u, 0x80032F3Cu, 0x80033F14u},
    {0x80034000u, 0x8003307Cu, 0x80034028u},
    {0x80034040u, 0x800330CCu, 0x80034068u},
    {0x80034160u, 0x80033104u, 0x80034188u},
    {0x800342ACu, 0x800331E0u, 0x800342D4u},
    {0x800342ECu, 0x8003329Cu, 0x8003432Cu},
};

static const FlightPhase* flight_phase(u32 fn)
{
    for (size_t _i1 = 0; _i1 < AC3_COUNT(K_FLIGHT_PHASES); ++_i1) { const FlightPhase *p = &(K_FLIGHT_PHASES)[_i1]; if (p->fn == fn) return &p; }
    return NULL;
}

bool is_flight_phase(u32 fn)
{ return flight_phase(fn) != NULL; }

bool is_flight_tick(u32 fn)
{
    for (size_t _i2 = 0; _i2 < AC3_COUNT(K_FLIGHT_PHASES); ++_i2) { const FlightPhase *p = &(K_FLIGHT_PHASES)[_i2]; if (p->tick == fn) return true; }
    return false;
}

void clear_otag_r(u32 ot, u32 n)
{
    for (u32 i = 0; i < n; ++i) mem_w32(ot + 4 * i, i ? ((ot + 4 * (i - 1)) & 0x00FFFFFFu) : K_OT_TERM);
    if (!n) return;
    mem_w32(K_LIBGPU_TAIL, (4u << 24) | (K_LIBGPU_TAIL_NEXT & 0x00FFFFFFu));
    mem_w32(K_LIBGPU_TAIL_NEXT, (4u << 24) | K_OT_TERM);
    mem_w32(ot, K_LIBGPU_TAIL & 0x00FFFFFFu);
}

void flight_frame_head(u32 ret)
{
    const u32 world = mem_r32(G_WORLD), scene = mem_r32(G_SCENE);
    g_ac3.sp -= 32;
    mem_w32(g_ac3.sp + 16, 0);
    mem_w32(g_ac3.sp + 28, ret);
    mem_w32(g_ac3.sp + 24, 0);
    mem_w32(g_ac3.sp + 20, 0);
    const u32 sel = world + 4 * mem_r32(scene + 4);
    const u32 ot = mem_r32(sel + 24);
    mem_w32(world + 16, ot);
    mem_w32(world + 20, mem_r32(sel + 32));
    clear_otag_r(ot, 4096);
    const u32 w = mem_r32(G_WORLD), link = mem_r32(scene + 8);
    const u32 first = mem_r32(w + 16);
    mem_w32(first, (mem_r32(first) & 0xFF000000u) | (mem_r32(link) & 0x00FFFFFFu));
    mem_w32(link, (mem_r32(link) & 0xFF000000u) | ((mem_r32(w + 16) + 16380) & 0x00FFFFFFu));
    mem_w16(w + 652, 0);
    mem_w16(w + 654, 0);
    mem_w16(w + 656, 0);
    mem_w16(w + 658, 0);
}

void phase_enter(u32 fn)
{
    const FlightPhase* p = flight_phase(fn);
    const u32 world = mem_r32(G_WORLD);
    g_ac3.sp -= 24;
    mem_w32(g_ac3.sp + 16, 0x800263A4u);
    if (fn == 0x80033EF0u) {
        mem_w32(world, mem_r32(world) | 2u);
    } else if (fn == 0x800342ECu) {
        const u32 sc = mem_r32(G_SCENE);
        mem_w32(sc, mem_r32(sc) | 0x2000000u);
        mem_w32(world, mem_r32(world) & ~2u);
        continue_menu_input();
    } else {
        mem_w32(world, mem_r32(world) & ~2u);
    }
    flight_frame_head(p->ret);
    g_ac3.saved_s0 = p->tick;
    g_ac3.saved_ra = 0x80033A8Cu;
    g_ac3.saved_s4 = 0;
}

void run_tick(u32 fn)
{
    switch (fn) {
    case 0x80032F3Cu: sim_tick_p7(); break;
    case 0x800330CCu: sim_tick_p9(); break;
    case 0x800331E0u: sim_tick_p13(); break;
    case 0x8003307Cu: sim_tick_p8(); break;
    case 0x80033104u: sim_tick_p10(); break;
    case 0x8003329Cu: break;
    default: call_by_address(fn, "a flight phase's tick", 0, 0, 0, 0); break;
    }
}

void flight_frame_view(void)
{
    view_update(mem_r32(mem_r32(G_WORLD) + 40));
    const u32 w = mem_r32(G_WORLD);
    view_matrices(mem_r32(w + 40), w + 44, w + 76);
}

void phase_leave(u32 fn)
{
    g_ac3.sp += 32;
    switch (fn) {
    case 0x80033EF0u: normal_flight_tail(); break;
    case 0x80034040u: replay_viewer_tail(); break;
    case 0x800342ECu: {
        const u32 w = mem_r32(G_WORLD);
        mem_w32(w + 20, continue_menu_draw(mem_r32(mem_r32(G_SCENE) + 12), mem_r32(w + 20)));
        g_ac3.phase_result = world_frame();
        break;
    }
    case 0x80034000u:
    case 0x800342ACu: g_ac3.phase_result = world_frame(); break;
    case 0x80034160u: phase10_tail(); break;
    default:
        unported(fn, "a flight phase's tail");
        g_ac3.phase_result = world_frame();
        break;
    }
}

void normal_flight_tail(void)
{
    const u32 sc = mem_r32(G_SCENE);
    const u32 flags = mem_r32(sc);
    if (flags & 0x20000000u) {
        pause_menu();
        const u32 w = mem_r32(G_WORLD);
        const u32 p = pause_draw(mem_r32(mem_r32(G_SCENE) + 12), mem_r32(w + 20));
        mem_w32(w + 20, p);
        if (mem_r32(mem_r32(G_SCENE)) & 0x8000000u) cd_pause(0);
    } else if (!(flags & 0x10000000u)) {
        bool pause = false;
        const u32 b = mem_r16(sc + 342);
        if (b & 1u) {
            mem_w16(sc + 342, b & 0xFFFEu);
            pause = true;
        }
        const u32 sc2 = mem_r32(G_SCENE);
        if (mem_r32(sc2 + 300) & 0x40u) pause = true;
        if (pause) {
            mem_w32(sc2, mem_r32(sc2) | 0x4000000u);
            cd_pause(1);
        }
    }
    g_ac3.phase_result = world_frame();
}

u32 flight_phase_frame(u32 fn)
{
    phase_enter(fn);
    run_tick(flight_phase(fn)->tick);
    flight_frame_view();
    smooth_capture(fn);
    draw_passes();
    phase_leave(fn);
    g_ac3.sp += 24;
    return g_ac3.phase_result;
}
