/*
 * frame.c - translated from upstream AC3-decomp engine/sim/game/frame.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/split.h"
#include "logic/port.h"
#include "logic/map_editor.h"
#include "logic/settings.h"
#include "logic/replay_player.h"
extern int g_tail_drew;                 /* (mission_flow.c) */
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif
#include "ac3/zone.h"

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
    for (size_t _i1 = 0; _i1 < AC3_COUNT(K_FLIGHT_PHASES); ++_i1) { const FlightPhase *p = &(K_FLIGHT_PHASES)[_i1]; if (p->fn == fn) return p; }
    return NULL;
}

bool is_flight_phase(u32 fn)
{ return flight_phase(fn) != NULL; }

bool is_flight_tick(u32 fn)
{
    for (size_t _i2 = 0; _i2 < AC3_COUNT(K_FLIGHT_PHASES); ++_i2) { const FlightPhase *p = &(K_FLIGHT_PHASES)[_i2]; if (p->tick == fn) return true; }
    return false;
}
/* the world's table and packets of the buffer being drawn, empty */
void flight_picture_open(void)
{
    const u32 world = mem_r32(G_WORLD), scene = mem_r32(G_SCENE);
    const u32 sel = world + 4 * mem_r32(scene + 4);
    const u32 ot = mem_r32(sel + 24);
    mem_w32(world + 16, ot);
    mem_w32(world + 20, mem_r32(sel + 32));
    terrain_begin_picture(ot & 0xFFFFFFu, mem_r32(scene + 4) & 1u);
    draw_world_open(ot);
    display_link_table(mem_r32(scene + 8), ot);
}
void flight_frame_head(u32 ret)
{
    g_ac3.sp -= 32;
    mem_w32(g_ac3.sp + 16, 0);
    mem_w32(g_ac3.sp + 28, ret);
    mem_w32(g_ac3.sp + 24, 0);
    mem_w32(g_ac3.sp + 20, 0);
    flight_picture_open();
    const u32 w = mem_r32(G_WORLD);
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

/* `ticked`: the game's camera moves on (not in the replay's pictures without a tick) */
static void frame_view(bool ticked)
{
    if (ticked) view_update(mem_r32(mem_r32(G_WORLD) + 40));
    missile_cam_look(mem_r32(mem_r32(G_WORLD) + 40));
    photo_look(mem_r32(mem_r32(G_WORLD) + 40));
    builder_look(mem_r32(mem_r32(G_WORLD) + 40));
    replay_player_look(mem_r32(mem_r32(G_WORLD) + 40), 1);
    const u32 w = mem_r32(G_WORLD);
    view_matrices(mem_r32(w + 40), w + 44, w + 76);
}

void flight_frame_view(void) { frame_view(true); }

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

#ifdef AC3_DEBUG
/* ---- the 60 fps audit (debug builds; DEBUG.CFG audit=<field>) ----
 * Over one flight frame from the field: what in guest RAM the tick (the
 * game's logic), the view (camera), the draw passes and the phase's tail
 * change, as address ranges into the log (gaps under 64 bytes joined). An
 * in-between frame re-runs the view, the draw passes and the tail: what
 * they write that is not packets or the ordering table is state it must
 * put back. */
extern u32 psx_field_count(void);
extern void rt_log(const char *fmt, ...);
int g_dbg_audit_field;                 /* (gs_debug.c reads DEBUG.CFG) */
int g_dbg_audit_frames = 300;          /* frames the union below runs over (audit_frames=) */
static u8 s_audit_ram[MEM_RAM_SIZE];
static int s_audit_done, s_union_left = -1;
/* the union over many frames: 256-byte blocks that the view, the draw
 * passes or the tail wrote (an in-between frame must put them back) */
static u8 s_union[MEM_RAM_SIZE / 256];
static void union_mark(void)
{
    for (u32 a = 0; a < MEM_RAM_SIZE; a += 256)
        if (!s_union[a >> 8] && memcmp(g_mem_ram + a, s_audit_ram + a, 256)) s_union[a >> 8] = 1;
}
static void union_report(void)
{
    u32 total = 0;
    for (u32 b = 0; b < MEM_RAM_SIZE / 256; ++b) {
        if (!s_union[b]) continue;
        u32 e = b;
        while (e < MEM_RAM_SIZE / 256 && (s_union[e] || (e + 1 < MEM_RAM_SIZE / 256 && s_union[e + 1]))) ++e;
        rt_log("audit union: %08X..%08X (%u bytes)\n", 0x80000000u + b * 256, 0x80000000u + e * 256 - 1, (e - b) * 256);
        total += (e - b) * 256;
        b = e;
    }
    rt_log("audit union: %u bytes over the frames\n", total);
}
extern u32 psx_field_count(void);
extern void rt_log(const char *fmt, ...);
static void audit_snap(void) { memcpy(s_audit_ram, g_mem_ram, MEM_RAM_SIZE); }
static void audit_diff(const char *what)
{
    u32 runs = 0, bytes = 0;
    for (u32 a = 0; a < MEM_RAM_SIZE; a += 4) {
        if (*(const u32 *)(g_mem_ram + a) == *(const u32 *)(s_audit_ram + a)) continue;
        u32 e = a;
        while (e < MEM_RAM_SIZE && (*(const u32 *)(g_mem_ram + e) != *(const u32 *)(s_audit_ram + e) ||
               (e + 64 <= MEM_RAM_SIZE && memcmp(g_mem_ram + e, s_audit_ram + e, 64)))) e += 4;
        if (runs++ < 600) rt_log("audit %s: %08X..%08X (%u bytes)\n", what, 0x80000000u + a, 0x80000000u + e - 1, e - a);
        bytes += e - a;
        a = e;
    }
    rt_log("audit %s: %u runs, %u bytes\n", what, runs, bytes);
}
#define AUDIT(step) do { if (audit) { audit_diff(step); audit_snap(); } } while (0)
#else
#define AUDIT(step) do { } while (0)
#endif

/* FRAME RATE 60: the picture half-way between the last tick and this one, then
 * this one's opened again, in the other buffer (smooth.c). Not under the
 * menus over a flight: the phase's own part draws those. */
static bool s_mixable;                  /* the last two ticks (the replay's slow motion) */
static void flight_between(u32 fn, const ReplayPace *pace)
{
    if (fn == 0x80034160u || fn == 0x800342ECu) { smooth_reset(); return; }
    if (pace->held) return;
    const bool slow = pace->pictures > 1;
    if (pace->ticks) s_mixable = smooth_capture(pace->since, slow);
    if (!s_mixable) return;
    if (slow && (!g_setting[SET_FRAME_RATE] || g_tail_drew || !display_room_between())) return;
    if (!display_tick_noted()) return;
    smooth_part(2 * pace->picture + 1, 2 * pace->pictures);
    const uint32_t from[2] = { mem_r32(mem_r32(G_WORLD) + 16), mem_r32(mem_r32(G_SCENE) + 12) };
    smooth_enter();
    { ZONE(Z_DRAW); draw_passes(); }
    if (fn == 0x80034040u) replay_viewer_over();
    display_add_overlay_sprites(mem_r32(mem_r32(G_SCENE) + 12));
    smooth_leave();
    picture_between();
    display_flip_buffers();
    flight_picture_open();
    display_tick_again(from, (const uint32_t[2]){ mem_r32(mem_r32(G_WORLD) + 16), mem_r32(mem_r32(G_SCENE) + 12) },
                       mem_r32(mem_r32(G_SCENE) + 4) ? 256 : -256);
}

/* A tick's own picture; in slow motion only a part of the way to it. */
static void flight_picture(const ReplayPace *pace)
{
    if (pace->pictures == 1 || !s_mixable || pace->picture + 1 == pace->pictures) { draw_passes(); return; }
    const u32 cursor = mem_r32(G_WORLD) + 20;
    smooth_part(pace->picture + 1, pace->pictures);
    smooth_enter();
    draw_passes();
    const u32 end = mem_r32(cursor);
    smooth_leave();
    mem_w32(cursor, end);               /* (what the passes linked stays) */
}

u32 flight_phase_frame(u32 fn)
{
    photo_put_back();
    missile_cam_put_back();
    if (fn != 0x80033EF0u) { missile_cam_reset(); rumble_reset(); }
    phase_enter(fn);
    if (fn != 0x80033EF0u || !mem_r32(mem_r32(G_WORLD) + 12)) highg_reset();
#ifdef AC3_DEBUG
    const int audit = g_dbg_audit_field && !s_audit_done && psx_field_count() >= (u32)g_dbg_audit_field;
    if (audit) {
        s_audit_done = 1;
        const u32 w = mem_r32(G_WORLD);
        rt_log("audit: field %u, phase %08X, world %08X, view %08X, packets %08X, ordering table %08X, scene %08X\n", psx_field_count(), fn,
               w, mem_r32(w + 40), mem_r32(w + 20), mem_r32(w + 16), mem_r32(G_SCENE));
        audit_snap();
    }
#endif
#ifdef AC3_NATIVE_PS2
    const u32 sim_start = prof_now();
#endif
    const ReplayPace *const pace = replay_player_pace(fn == 0x80034040u);
    {
        ZONE(Z_TICK);
        for (u32 k = 0; k < pace->ticks && (!k || !(mem_r32(mem_r32(G_WORLD)) & 0x20000000u)); ++k) {
            run_tick(flight_phase(fn)->tick);
            replay_player_ticked();
        }
    }
#ifdef AC3_NATIVE_PS2
    const u32 sim_ticks = prof_now() - sim_start;
    if (fn == 0x80033EF0u) flight_sample(&hw_stats.sim, sim_ticks);
#endif
    AUDIT("tick");
#ifdef AC3_DEBUG
    if (audit) s_union_left = g_dbg_audit_frames;
    if (s_union_left > 0 && !audit) audit_snap();   /* (the union: from here to the tail's end) */
#endif
#ifdef AC3_NATIVE_PS2
    u32 draw_start = prof_now();
#endif
    { ZONE(Z_VIEW); frame_view(pace->ticks != 0); }
    AUDIT("view");
#ifdef AC3_NATIVE_PS2
    /* Observe logical picture spacing without waiting or paying CD debt. */
    extern u32 psx_field_count(void);
    static u32 last_field, last_tick, last_map, last_world;
    const u32 world = mem_r32(G_WORLD);
    if (fn == 0x80033EF0u && world && !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {
        const u32 field = psx_field_count(), tick = mem_r32(world + 12);
        if (world == last_world && last_map == g_map_generation && tick == last_tick + 1) {
            const u32 gap = field - last_field;
            if (gap == 2) ++hw_stats.regular_pairs;
            else if (gap < 2) ++hw_stats.short_pairs;
            else ++hw_stats.late_pairs;
        }
        last_world = world;
        last_map = g_map_generation;
        last_field = field;
        last_tick = tick;
    } else last_world = 0;
#endif
    const bool two = split_begin(fn);
    if (two) smooth_reset(); else flight_between(fn, pace);
#ifdef AC3_NATIVE_PS2
    draw_start = prof_now();               /* (the tick's own picture) */
#endif
    { ZONE(Z_DRAW); flight_picture(pace); }
    if (two) split_upper_done();
#ifdef AC3_DEBUG
    if (audit) rt_log("audit: packets end %08X\n", mem_r32(mem_r32(G_WORLD) + 20));
#endif
#ifdef AC3_NATIVE_PS2
    if (fn == 0x80033EF0u) {
        const u32 draw_ticks = prof_now() - draw_start;
        if (draw_ticks > hw_stats.build.peak) {
            u32 prev = draw_start;
            for (unsigned i = 0; i < 5; ++i) {
                hw_stats.build_peak_parts[i] = hw_stats.mark[i] - prev;
                prev = hw_stats.mark[i];
            }
            u32 before = hw_stats.mark[2];
            for (unsigned i = 0; i < 4; ++i) {
                const u32 after = i < 3 ? hw_stats.world_mark[i] : hw_stats.mark[3];
                hw_stats.world_peak[i] = after - before;
                before = after;
            }
            hw_stats.build_peak_parts[5] = draw_start + draw_ticks - prev;
        }
        flight_sample(&hw_stats.build, draw_ticks);
    }
#endif
    AUDIT("draw");
    phase_leave(fn);
    AUDIT("tail");
#ifdef AC3_DEBUG
    if (s_union_left > 0) { union_mark(); if (!--s_union_left) union_report(); }
#endif
    g_ac3.sp += 24;
    return g_ac3.phase_result;
}
