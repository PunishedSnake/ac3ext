/*
 * ports/o2_a/free_flight_page.c - FREE FLIGHT in the Mission Simulator.
 *
 * The simulator's main menu has it on its third circle, which the original
 * leaves dark (o2_screens.c, menu_value). It opens the way Options does, on a
 * page of its own: which mission's map, which aircraft, what music, and off
 * (logic/free_flight.c). Back leads to the menu.
 */
#include "logic/screen_draw.h"
#include "logic/mission_names.h"

#define K_DIALOG 0x80112DDCu
#define K_MENU   0x80112DC4u
#define PAD_UP     0x01u
#define PAD_DOWN   0x02u
#define PAD_LEFT   0x04u
#define PAD_RIGHT  0x08u
#define PAD_OK     0x10u
#define PAD_BACK   0x20u

enum { ROW_MAP, ROW_AIRCRAFT, ROW_MUSIC, ROW_START, ROWS };
static bool s_asked;
static u32 s_row;
static s32 s_map = 1, s_aircraft = 1, s_music = FF_MUSIC_MISSION;       /* as they were last */

void o2x_free_flight_ask(void) { s_asked = true; }
bool o2x_free_flight_asked(void) { return s_asked; }

/* the next one there is, either way round */
static s32 step(s32 now, s32 by, s32 first, s32 last, int (*ok)(int))
{
    for (s32 k = first; k <= last; ++k) {
        now += by;
        if (now > last) now = first;
        if (now < first) now = last;
        if (ok(now)) break;
    }
    return now;
}
static int map_ok(int m) { return k_missions[m].path < PATHS && free_flight_mission_ok(m); }

void o2x_free_flight_page(bool opened)
{
    const u32 d = mem_r32(K_DIALOG), scene = mem_r32(G_SCENE);
    if (opened) { s_asked = false; s_row = ROW_MAP; sound_play(90); }
    const u32 repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300), held = mem_r32(scene + 296);
    if (repeat & PAD_DOWN) { s_row = (s_row + 1) % ROWS; sound_play(61); }
    if (repeat & PAD_UP) { s_row = (s_row + ROWS - 1) % ROWS; sound_play(61); }
    const bool ok = (pressed & PAD_OK) && !(held & 0x2F);
    const s32 by = (repeat & PAD_LEFT) ? -1 : (repeat & PAD_RIGHT) || (ok && s_row != ROW_START) ? 1 : 0;
    if (by && s_row != ROW_START) {
        if (s_row == ROW_MAP) s_map = step(s_map, by, 0, MISSION_NAMES - 1, map_ok);
        if (s_row == ROW_AIRCRAFT) s_aircraft = step(s_aircraft, by, FF_AIRCRAFT_FIRST, FF_AIRCRAFT_LAST, free_flight_aircraft_ok);
        if (s_row == ROW_MUSIC) s_music = step(s_music, by, FF_MUSIC_MISSION, FF_MUSIC_TRACKS - 1, free_flight_music_ok);
        sound_play(0x2E);
    }
    if (ok && s_row == ROW_START && free_flight_start(s_map, s_aircraft, s_music)) {
        sound_play(60);
        mem_w16(scene + SC_MISSION, (u32)s_map);
        mem_w16(scene + SC_AIRCRAFT, (u32)s_aircraft);
        mem_w16(scene + 0x954, 1);
        mem_w32(mem_r32(K_MENU) + 0x94, 0x60000002u);              /* (as o2_campaign_brief_begin does: off to the mission) */
    } else if ((pressed & PAD_BACK) && !(held & 0x5F)) {
        sound_play(59);
        mem_w32(scene + 300, 0);
        mem_w8(d + 2, 1);                                          /* the dialog is done: the menu */
        return;
    }

    static const char *const k_row[ROWS] = { "MAP", "AIRCRAFT", "MUSIC", "START" };
    char value[ROWS][40];
    snprintf(value[ROW_MAP], sizeof value[0], "%s", k_missions[s_map].place);
    snprintf(value[ROW_AIRCRAFT], sizeof value[0], "%s  %s", k_aircraft[s_aircraft].model, k_aircraft[s_aircraft].name);
    if (s_music == FF_MUSIC_MISSION) snprintf(value[ROW_MUSIC], sizeof value[0], "OF THE MISSION");
    else snprintf(value[ROW_MUSIC], sizeof value[0], "TRACK %d", (int)s_music + 1);
    value[ROW_START][0] = 0;
    o2x_page_title("FREE FLIGHT");
    enum { LEFT = 28, RIGHT = 296, TOP = 252, STEP = 31 };
    for (u32 k = 0; k < ROWS; ++k) {
        const s32 y = TOP + STEP * (s32)k;
        const bool on = k == s_row;
        o2x_text(LEFT, y, k_row[k], on ? 0xF08818u : 0xFFFFFFu, 7, 1);
        o2x_text(RIGHT - o2x_text_width(value[k], 7), y, value[k], on ? 0xF08818u : 0xC8C8C8u, 7, 1);
        if (k == ROW_AIRCRAFT) o2x_text(RIGHT - o2x_text_width(k_makers[k_aircraft[s_aircraft].maker], 7), y + 12, k_makers[k_aircraft[s_aircraft].maker], 0x909090u, 7, 1);
        if (k == ROW_MAP) o2x_text(RIGHT - o2x_text_width(mission_title((u32)s_map), 7), y + 12, mission_title((u32)s_map), 0x909090u, 7, 1);
        if (on) o2x_rect(20, y - 4, 286, k <= ROW_AIRCRAFT ? 28 : 18, 0x603008u);
    }
    o2x_page_frame();
}

/* The simulator's third circle and the menu's title over it, in place of the
 * campaign's pictures at that place (o2_screens.c). */
bool o2x_free_flight_label(u32 table, s32 x, u32 at)
{
    const u32 flags = mem_r32(G_SCENE) + 0x96C, menu = mem_r32(K_MENU);
    const bool chosen = mem_r8(menu + 0x7E) == 2 && (!mem_r8(menu + 0x7C) || mem_r8(menu + 0x7C) == 4);
    if (!(mem_r32(flags) & 0x10u) || (x != 108 && !(x == 200 && chosen))) return false;
    const s32 px = (s16)(at & 0xFFFFu), py = (s16)(at >> 16);
    if (x == 200) { o2x_letters(table, px, py + 2, "FREE FLIGHT", 2); return true; }
    o2x_letters(table, px + 8, py - 4, "FREE", 1);
    o2x_letters(table, px + 4, py + 8, "FLIGHT", 1);
    return true;
}
