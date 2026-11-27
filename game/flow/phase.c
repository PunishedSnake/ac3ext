/*
 * flow/phase.c - dispatch of phase functions by guest address.
 *
 * Phase functions are named by their guest address in the game's phase
 * tables (flow/scene.h). This maps each address to its implementation.
 *
 * Ported from upstream AC3-decomp (sim/game/tick.cpp, loader.cpp). Upstream
 * also routes addresses it implements elsewhere (port_phase) or only through
 * its address table; those paths go away as the port completes.
 */
#include "flow/phase.h"

#include "core/mem.h"
#include "core/state.h"
#include "flow/boot.h"
#include "flow/scene.h"
#include "logic/port.h"   /* the translated game logic */

/* Resident phase functions (ACE3.BIN). */
#define PHASE_LOADER_BEGIN      0x8009B6B8u
#define PHASE_LOADER_POLL       0x8009B7CCu
#define PHASE_BOOT              0x80026044u
#define PHASE_MISSION_INIT      0x80032754u
#define PHASE_LOADING           0x800357C0u
#define PHASE_REQUEST_MISSION   0x800358F8u
#define PHASE_UNPACK_MISSION    0x80035A38u
#define PHASE_REQUEST_BRIEFING  0x80035F18u
#define PHASE_UNPACK_BRIEFING   0x80035F98u

/* Overlays whose phase functions are implemented. */
#define OVERLAY_TITLE  1
#define OVERLAY_MENU   2
#define OVERLAY_EVENT  4

static const u32 k_resident_phases[] = {
    PHASE_BOOT, PHASE_LOADER_BEGIN, PHASE_LOADER_POLL, PHASE_MISSION_INIT, PHASE_LOADING,
    PHASE_REQUEST_MISSION, PHASE_UNPACK_MISSION, PHASE_REQUEST_BRIEFING, PHASE_UNPACK_BRIEFING,
    0x80033EF0u, 0x80034040u, 0x800342ECu,                          /* flight */
    0x80057CD0u, 0x80057E34u, 0x80057EBCu, 0x800581C4u,             /* FMV */
};
static const u32 k_title_phases[] = { 0x800CCE98u, 0x800CD07Cu, 0x800CC5D8u, 0x800CC764u };
static const u32 k_menu_phases[] = {
    0x800F60F0u, 0x800F6848u, 0x800FBC48u, 0x800FBD74u, 0x800FBF70u,
    0x800FD634u, 0x800FD698u, 0x800CDCD4u, 0x800CDF40u,
};
static const u32 k_event_phases[] = { 0x800CED74u, 0x800CEEFCu };

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

static bool in_list(const u32 *list, size_t count, u32 fn)
{
    for (size_t i = 0; i < count; i++)
        if (list[i] == fn) return true;
    return false;
}

static u32 loaded_overlay(void) { return mem_r32(scene() + SCENE_OVERLAY_LOADED); }

static bool is_resident_phase(u32 fn) { return in_list(k_resident_phases, COUNT(k_resident_phases), fn); }

static bool is_overlay_phase(u32 overlay, u32 fn)
{
    switch (overlay) {
    case OVERLAY_TITLE: return in_list(k_title_phases, COUNT(k_title_phases), fn);
    case OVERLAY_MENU:  return in_list(k_menu_phases, COUNT(k_menu_phases), fn);
    case OVERLAY_EVENT: return in_list(k_event_phases, COUNT(k_event_phases), fn);
    default:            return false;
    }
}

bool phase_is_loader(u32 fn) { return fn == PHASE_LOADER_BEGIN || fn == PHASE_LOADER_POLL; }

static void run_loader(u32 fn)
{
    const u32 sc = scene();
    if (fn == PHASE_LOADER_BEGIN)
        g_ac3.phase_result = overlay_load_begin(mem_r32(sc + SCENE_OVERLAY_WANTED), mem_r32(sc + SCENE_OVERLAY_ARG));
    else
        g_ac3.phase_result = overlay_load_poll();
}

bool phase_run(u32 fn)
{
    if (port_phase(fn, false)) {
        g_ac3.phase_fn = fn;
        port_phase(fn, true);
        return true;
    }
    if (!is_resident_phase(fn) && !is_overlay_phase(loaded_overlay(), fn)) {
        u32 result = 0;
        if (!call_address(fn, 0, 0, 0, 0, &result)) return false;
        g_ac3.phase_fn = fn;
        g_ac3.phase_result = result;
        return true;
    }
    g_ac3.phase_fn = fn;
    if (!is_resident_phase(fn)) {
        const u32 overlay = loaded_overlay();
        if (overlay == OVERLAY_TITLE) g_ac3.phase_result = run_title_phase(fn);
        else if (overlay == OVERLAY_MENU) g_ac3.phase_result = run_o2_phase(fn);
        return true;
    }
    switch (fn) {
    case PHASE_LOADER_BEGIN:
    case PHASE_LOADER_POLL:      run_loader(fn); break;
    case PHASE_BOOT:             g_ac3.phase_result = boot_phase(); break;
    case PHASE_MISSION_INIT:     g_ac3.phase_result = mission_init(); break;
    case PHASE_LOADING:          g_ac3.phase_result = loading_frame(); break;
    case PHASE_REQUEST_MISSION:  g_ac3.phase_result = request_mission(); break;
    case PHASE_UNPACK_MISSION:   g_ac3.phase_result = unpack_mission(); break;
    case PHASE_REQUEST_BRIEFING: g_ac3.phase_result = request_briefing(); break;
    case PHASE_UNPACK_BRIEFING:  g_ac3.phase_result = unpack_briefing(); break;
    case 0x80057CD0u: case 0x80057E34u: case 0x80057EBCu: case 0x800581C4u:
                                 g_ac3.phase_result = run_gmv_phase(fn); break;
    default:                     g_ac3.phase_result = flight_phase_frame(fn); break;
    }
    return true;
}
