/*
 * ports/o2_a/free_flight_page.c - FREE FLIGHT in the Mission Simulator.
 *
 * The simulator's main menu has it on its third circle, which the original
 * leaves dark (o2_screens.c, menu_value). It opens the way Options does, on a
 * page of its own: which mission's map, which aircraft, what music, and off
 * (logic/free_flight.c). Back leads to the menu. The page is made like the
 * game's own settings (menu_kit.c). A name too long for its button runs
 * through it.
 */
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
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
static s32 s_map = 1, s_aircraft = 1, s_music;       /* as they were last; music: 0 the mission's, then free_flight_song's */
static u32 s_since;                     /* pictures since one of them changed */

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
static int song_ok(int k) { return !k || free_flight_song((u32)k - 1).name; }
static int map_ok(int m) { return k_missions[m].path < PATHS && free_flight_mission_ok(m); }

void o2x_free_flight_page(bool opened)
{
    const u32 d = mem_r32(K_DIALOG), scene = mem_r32(G_SCENE);
    if (opened) {
        s_asked = false; s_row = ROW_MAP; s_since = 0; sound_play(90);
        o2_group_set(0, 1); o2_group_set(2, 0);                     /* (the backdrop alone) */
    }
    const u32 repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300), held = mem_r32(scene + 296);
    if (repeat & PAD_DOWN) { s_row = (s_row + 1) % ROWS; sound_play(61); }
    if (repeat & PAD_UP) { s_row = (s_row + ROWS - 1) % ROWS; sound_play(61); }
    const bool ok = (pressed & PAD_OK) && !(held & 0x2F);
    const s32 by = (repeat & PAD_LEFT) ? -1 : (repeat & PAD_RIGHT) || (ok && s_row != ROW_START) ? 1 : 0;
    if (by && s_row != ROW_START) {
        if (s_row == ROW_MAP) s_map = step(s_map, by, 0, MISSION_NAMES - 1, map_ok);
        if (s_row == ROW_AIRCRAFT) s_aircraft = step(s_aircraft, by, FF_AIRCRAFT_FIRST, FF_AIRCRAFT_LAST, free_flight_aircraft_ok);
        if (s_row == ROW_MUSIC) s_music = step(s_music, by, 0, FF_MUSIC_TRACKS, song_ok);
        s_since = 0;
        sound_play(0x2E);
    }
    if (ok && s_row == ROW_START && free_flight_start(s_map, s_aircraft, s_music ? free_flight_song((u32)s_music - 1).track : FF_MUSIC_MISSION)) {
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

    if (!kit_ready(true)) return;
    static const char *const k_row[ROWS] = { "MAP", "AIRCRAFT", "MUSIC", "START" };
    char value[ROWS][40], more[ROWS][40] = { { 0 } };
    snprintf(value[ROW_MAP], sizeof value[0], "%s", k_missions[s_map].place);
    snprintf(more[ROW_MAP], sizeof more[0], "%s", mission_title((u32)s_map));
    snprintf(value[ROW_AIRCRAFT], sizeof value[0], "%s  %s", k_aircraft[s_aircraft].model, k_aircraft[s_aircraft].name);
    snprintf(more[ROW_AIRCRAFT], sizeof more[0], "%s", k_makers[k_aircraft[s_aircraft].maker]);
    snprintf(value[ROW_MUSIC], sizeof value[0], "%s", s_music ? free_flight_song((u32)s_music - 1).name : menu_word("OF THE MISSION"));
    value[ROW_START][0] = 0;
    enum { TOP = 96, STEP = 74, HIGH = 52, NAME_X = 27, NAME_W = 74, X = 109, W = 133 };
    ++s_since;
    for (u32 k = 0; k < ROWS; ++k) {
        const char *const name = menu_word(k_row[k]);
        const s32 y = TOP + STEP * (s32)k;
        const bool on = k == s_row;
        const u32 ring = on ? KIT_ORANGE : KIT_GREY, letters = on ? KIT_ORANGE : KIT_WHITE;
        if (k == ROW_START) {
            kit_text_in(NAME_X, X + W - NAME_X, y + 19, name, letters);
            kit_button(NAME_X, y, X + W - NAME_X, HIGH, ring);
        } else {
            kit_text_in(NAME_X, NAME_W, y + 19, name, letters);
            kit_button(NAME_X, y, NAME_W, HIGH, ring);
            if (on) { kit_text(X + 8, y + 19, "<", KIT_ORANGE); kit_text(X + W - 13, y + 19, ">", KIT_ORANGE); }
            kit_text_run(X + 15, W - 30, more[k][0] ? y + 12 : y + 19, value[k], letters, s_since);
            if (more[k][0]) kit_text_run(X + 15, W - 30, y + 27, more[k], 0x909090u, s_since);
            kit_button(X, y, W, HIGH, on ? KIT_ORANGE : KIT_WHITE);
        }
        kit_box(0, y + HIGH / 2 - 1, 263, 2, KIT_BLACK);
        kit_frame(17, y - 8, 235, HIGH + 16, KIT_BLACK);
    }
    static const char *const k_says[ROWS] = { "WHERE TO FLY", "WHAT TO FLY", "WHAT TO HEAR", "TAKE OFF" };
    kit_page(menu_say(k_says[s_row]), menu_word("FREE FLIGHT"), (s32)(held & 3u));
}

/* The simulator's third circle and the menu's title over it, in place of the
 * campaign's pictures at that place (o2_screens.c): the circles' words are the
 * same in every language, the title's box has the player's. */
bool o2x_free_flight_label(s32 x, u32 at)
{
    const u32 flags = mem_r32(G_SCENE) + 0x96C, menu = mem_r32(K_MENU);
    const bool chosen = mem_r8(menu + 0x7E) == 2 && (!mem_r8(menu + 0x7C) || mem_r8(menu + 0x7C) == 4);
    if (!(mem_r32(flags) & 0x10u) || (x != 108 && !(x == 200 && chosen))) return false;
    const s32 px = (s16)(at & 0xFFFFu), py = (s16)(at >> 16);
    if (!kit_ready(false)) return true;
    if (x == 200) kit_say(px, py + 11, 110, menu_say("FREE FLIGHT"), KIT_BLACK);
    else for (u32 k = 0; k < 2; ++k) {
        const char *const word = k ? "FLIGHT" : "FREE";
        kit_face(FACE_RING, px + 16 - kit_face_width(FACE_RING, word) / 2, py + (k ? 12 : -3), 40, word, KIT_BLACK);
    }
    return true;
}
