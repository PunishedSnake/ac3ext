/*
 * ports/o2_a/aircraft_menu.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/aircraft_menu.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/versus.h"

#define K_MENU (0x80112DC4u)
#define K_LOAD (0x800BCE50u)

#define K_CHOICE (126)
#define K_MAIN_PHASE (452)
#define K_LOAD_PHASE (454)

static u32 menu(void)
{ return mem_r32(K_MENU); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static bool replay_choice(void)
{ return (mem_r32(scene() + 2412) & 16) != 0; }

static void advance_load(void)
{
    const u32 state = menu(); mem_w16(state + K_LOAD_PHASE, mem_r16(state + K_LOAD_PHASE) + 1);
}

/* 800CE554 */
void o2_aircraft_load_begin(u32 mode, u32 previousBuffer)
{
    
    GUEST_FRAME(frame, 40);
    /* (a JAILBREAK pilot's hangar has every pack too, in the story: asked for
     * the simulator here, it was given General Resource's whatever it wanted,
     * and an aircraft of another maker looked like one of theirs) */
    const bool every = o2x_free_hangar();
    const u32 group = every ? mem_r32(menu() + 196)
        : o2_aircraft_group(((u32)(mem_r16s(scene() + 908))), 0);
    u32 buffer = previousBuffer;
    if (mode == 0 || mode == 1) {
        const u32 loader = mem_r32(K_LOAD);
        mem_w32(loader + 96, ((u32)(mem_r16s(0x80109840u + 2 * group))));
        if (!mode) {
            buffer = mem_alloc(every ? o2x_hangar_room() : records_size(loader + 96, 1));
            mem_w32(menu() + 264, buffer);
        } else {
            buffer = mem_r32(menu() + 264);
            if (every && pantry_pack(group, buffer)) {                  /* (it has been read ahead: the music plays on) */
                mem_w32(menu() + 228, o2_aircraft_count(((u32)(mem_r16s(scene() + 908))), group));
                mem_w32(loader + 96, buffer);                           /* (as request_records leaves it) */
                mem_w32(scene() + 68, 0);
                advance_load();
                return;
            }
            cd_cancel_streams();                                        /* (what plays there would be read to its end first) */
        }
    }
    const u32 count = o2_aircraft_count(((u32)(mem_r16s(scene() + 908))), group);
    mem_w32(menu() + 228, count);
    mem_w32(scene() + 68, 1);
    request_records(mem_r32(K_LOAD) + 96, 1, buffer, 0x8009B904u);
    advance_load();
}

/* 800CE6B0 */
void o2_aircraft_load_wait(void)
{
    
    if (!mem_r32(scene() + 68)) advance_load();
}

/* 800CE6EC */
void o2_aircraft_load_relocate(void)
{
    
    GUEST_FRAME(frame, 24);
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    extern void pantry_check(u32 group, u32 at);
    if (o2x_free_hangar()) pantry_check(mem_r32(menu() + 196), mem_r32(menu() + 264));
#endif
    const u32 directory = ld_relocate_dir(mem_r32(mem_r32(K_LOAD) + 96));
    const u32 state = menu();
    mem_w32(state + 36, directory); mem_w32(state + 184, mem_r32(directory));
    const u32 nested = ld_relocate_dir(mem_r32(mem_r32(state + 36) + 4));
    mem_w32(menu() + 244, nested); mem_w16(menu() + K_LOAD_PHASE, 3);
    o2x_hangar_loaded();
}

/* 800CE754 */
u32 o2_aircraft_load_idle(u32 previousResult)
{
    
    return previousResult;
}

/* 800CED38 */
void o2_aircraft_screen_wait(void)
{
    
    GUEST_FRAME(frame, 24);
    if (!o2_entry_state(0, 1)) {
        const u32 state = menu(); mem_w32(state + 420, mem_r32(state + 420) + 1);
    }
    if (o2_fade_state(1) == 2) {
        const u32 state = menu(); mem_w16(state + K_MAIN_PHASE, mem_r16(state + K_MAIN_PHASE) + 1);
    }
}

/* 800CEDA8 */
void o2_aircraft_choice_input(void)
{
    
    GUEST_FRAME(frame, 32);
    o2_marker_grid_draw();
    const bool versus = replay_choice() && mem_r16s(menu() + K_LOAD_PHASE) == 3 && versus_waits();     /* (two players came for it, or are back from a match: its page opens) */
    if (versus) mem_w8(menu() + K_CHOICE, O2_CHOICE_BUILDER);
    if (versus || ((mem_r32(scene() + 300) & 16) && !(mem_r32(scene() + 296) & 0x2F)
        && mem_r16s(menu() + K_LOAD_PHASE) == 3)) {
        const u32 state = menu();
        mem_w16(state + K_MAIN_PHASE, mem_r16(state + K_MAIN_PHASE) + 1);
        if (!mem_r8(state + K_CHOICE)) {
            if (!replay_choice()) o2_entry_leave(0, 1);
            if (!mem_r8(menu() + K_CHOICE)
                && (mem_r16s(scene() + 908) == 59 || mem_r16s(scene() + 2388) == 3))
                mem_w16(menu() + K_LOAD_PHASE, 8);
        }
        if (mem_r8(menu() + K_CHOICE) == 1) {
            if (replay_choice()) mem_w16(menu() + K_LOAD_PHASE, 3);
            else {
                heap_set(mem_r32(menu() + 264));
                mem_w16(menu() + K_LOAD_PHASE, 4);
            }
        }
        const u32 own = !replay_choice() ? 0 : mem_r8(menu() + K_CHOICE);
        if (own == 2) o2x_free_flight_ask();            /* (it opens as Options does, on a page of its own; so does the builder) */
        else if (own == O2_CHOICE_BUILDER) o2x_builder_ask();
        else if (mem_r8(menu() + K_CHOICE) == 2) {
            heap_set(mem_r32(menu() + 264));
            mem_w32(0x80112DB8u, mem_alloc(188));
            mem_w16(menu() + K_LOAD_PHASE, 6);
        }
        o2_fade_set(1, 3, -1, -1); o2_fade_set(2, 3, -1, -1);
        if (!mem_r8(menu() + K_CHOICE)) o2_hangar_effect2_exit();
        if (mem_r8(menu() + K_CHOICE) == 3 || own == 2 || own == O2_CHOICE_BUILDER) {
            heap_set(mem_r32(menu() + 264));
            mem_w16(menu() + K_LOAD_PHASE, 10);
        }
        sound_play(60);
    }
    const u32 repeat = mem_r32(scene() + 304);
    if ((repeat & 12) && mem_r16s(menu() + K_LOAD_PHASE) == 3
        && o2_entry_state(0, 1) != 2 && mem_r16s(menu() + K_LOAD_PHASE) == 3) {
        const u32 state = menu(), choice = mem_r8(state + K_CHOICE);
        u32 next;
        /* (the simulator: Mission, Title, Free Flight, Options, Mission Builder; the original has only the first two) */
        const u32 last = replay_choice() ? O2_CHOICE_BUILDER : 3u;
        next = (repeat & 8) ? (choice < 3 ? choice + 1 : choice == last ? 0u : last) : choice == O2_CHOICE_BUILDER ? 3u : (choice ? choice - 1 : last);
        mem_w8(state + K_CHOICE, next); sound_play(61);
    }
    if (replay_choice()) o2x_builder_tab(mem_r8(menu() + K_CHOICE) == O2_CHOICE_BUILDER);
    o2_marker_spread(); o2_marker_map_draw(); o2_marker_tick();
}

/* 800CF1DC */
void o2_aircraft_choice_apply(void)
{
    
    GUEST_FRAME(frame, 32);
    if (o2_fade_state(1) || mem_r16s(menu() + K_LOAD_PHASE) != 3) return;
    const u32 state = menu(), choice = mem_r8(state + K_CHOICE);
    switch (choice) {
    case 0:
        mem_w8(state + 124, 1);
        if (mem_r16s(0x801127ACu + 12 * ((u32)(mem_r16s(scene() + 908)))) != -1) {
            o2_entry_enter(0, 5); o2_entry_enter(0, 6);
            mem_w32(FRAME_AT(frame, 16), 506); mem_w32(FRAME_AT(frame, 20), 0);
            o2_entry_set(0, 7, 0, 0, 506, 0);
            o2_group_set(0, 0xE1); o2_fade_set(1, 1, 0, 40); sound_play(90);
        }
        break;
    case 1:
        if (replay_choice()) {
            mem_w8(state + 127, 1);
            const u32 current = scene(); mem_w32(current + 2412, mem_r32(current + 2412) | 2);
        } else mem_w8(state + 124, 2);
        break;
    case 2: mem_w8(state + 124, replay_choice() ? 4u : 3u); break;
    case O2_CHOICE_BUILDER: mem_w8(state + 124, 4); break;
    case 3: mem_w8(state + 124, 4); sound_play(90); break;
    default: break;
    }
    mem_w8(menu() + 125, 0);
}

/* 800CF364 */
void o2_aircraft_screen_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = menu();
    mem_w16(state + K_MAIN_PHASE, 0); mem_w32(state + 80, 0); mem_w8(state + 125, 1);
    o2_fade_set(1, 1, 0, 40); o2_fade_set(2, 1, 0, 40);
    o2_prims_setup(); o2_marker_select(1, 0); o2_entry_reset(0, 2);
    if (mem_r8(menu() + K_CHOICE) == 4) {
        o2_entry_enter(0, 1); o2_entry_reset(0, 0); o2_fade_set(15, 1, 0, 25);
        mem_w8(menu() + K_CHOICE, 0);
    }
    o2_group_set(0, 7); o2_group_set(2, 0); o2_flag(1, mem_r8(menu() + K_CHOICE) + 1);
    const u32 current = scene();
    const u32 group = o2_aircraft_group(((u32)(mem_r16s(current + 908))), mem_r16s(current + 910));
    mem_w32(menu() + 196, group); sound_play(90); o2_hangar_sounds_restart(0);
}

/* 800CF494 */
void o2_aircraft_menu_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    call_guest(mem_r32(0x80109884u + 4 * ((u32)(mem_r16s(menu() + K_MAIN_PHASE)))), 0, 0);
    call_guest(mem_r32(0x8010984Cu + 4 * ((u32)(mem_r16s(menu() + K_LOAD_PHASE)))), 0, 0);
}
