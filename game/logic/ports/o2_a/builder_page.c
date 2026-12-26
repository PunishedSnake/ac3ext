/*
 * ports/o2_a/builder_page.c - MISSION BUILDER in the Mission Simulator.
 *
 * Its own circle in the simulator's main menu (o2_screens.c, free_flight_page.c).
 * The page says what a map begins with: the open sea, one of the game's maps as
 * it is, or a map saved before; whose sky, light and first tiles it has; and
 * what is flown over it. START goes there, and the editor opens in the air
 * (logic/map_editor.c). The page is made like Free Flight's.
 */
#include "logic/planes.h"
#include "logic/duo.h"
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include "logic/mission_names.h"
#include "logic/map_editor.h"
#include "logic/tile_sets.h"
#include "own_files.h"

#include <math.h>
#include <stdlib.h>

#define K_DIALOG 0x80112DDCu
#define K_MENU   0x80112DC4u
enum { PAD_UP = 1, PAD_DOWN = 2, PAD_LEFT = 4, PAD_RIGHT = 8, PAD_OK = 0x10, PAD_BACK = 0x20 };

enum { ROW_MAP, ROW_PLACE, ROW_AIRCRAFT, ROW_START, ROWS };
enum { MOST_SAVED = 80 };
static bool s_asked, s_trouble;
static bool s_build;                                 /* a saved map is flown, or built on */
static u32 s_row, s_from, s_since;                   /* s_from: 0 the sea, 1 a map of the game's, 2 and up the saved ones */
static s32 s_set, s_aircraft = 1;
static SavedMap *s_saved;
static u32 s_saved_n, s_looks;                       /* s_looks: how often a USB drive is still looked for */

void o2x_builder_ask(void) { s_asked = true; }
bool o2x_builder_asked(void) { return s_asked; }

/* The menu's button, beside its four circles and drawn as they are: a gold
 * ring, a black one, white in it, or orange for the one chosen. A menu's texel
 * is as wide as two lines are high. */
static void pill(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    for (s32 row = 0; row < h; ) {
        const float r = h * 0.5f, off = r - (float)row - 0.5f;
        const s32 in = (s32)((r - sqrtf(r * r - off * off)) * 0.5f + 0.5f);
        s32 n = 1;
        while (row + n < h) {
            const float next = r - (float)(row + n) - 0.5f;
            if ((s32)((r - sqrtf(r * r - next * next)) * 0.5f + 0.5f) != in) break;
            ++n;
        }
        kit_box(x + in, y + row, w - 2 * in, n, rgb);
        row += n;
    }
}
void o2x_builder_tab(bool chosen)
{
    enum { X = 212, Y = 112, W = 104, H = 44 };
    if (!g_settings_menu || !kit_ready(false)) return;
    const char *const k_word = duo_versus() ? "VERSUS" : "MISSION BUILDER";
    const s32 wide = kit_face_width(FACE_RING, k_word);
    kit_face(FACE_RING, X + (W - wide) / 2, Y + H / 2, W - 16, k_word, KIT_BLACK);      /* (what is asked for first lies on top) */
    pill(X + 5, Y + 10, W - 10, H - 20, chosen ? 0xF8A020u : KIT_WHITE);
    pill(X + 3, Y + 6, W - 6, H - 12, KIT_BLACK);
    pill(X + 2, Y + 4, W - 4, H - 8, 0xB8B890u);
    pill(X, Y, W, H, KIT_BLACK);
}

static const char *place(s32 set, bool title)
{
    const TileSetRecord *const r = tile_set_record((u32)set);
    if (!r || r->missions[0] >= MISSION_NAMES) return "";
    return title ? mission_title(r->missions[0]) : k_missions[r->missions[0]].place;
}
/* the sets by the missions that fly over them */
static s32 next_set(s32 now, s32 by)
{
    const s32 n = (s32)tile_library();
    return n ? (now + by + n) % n : 0;
}

/* the saved maps, and the same one of them chosen as before */
static void look_for_saved(void)
{
    const bool one = s_from >= 2 && s_from - 2 < s_saved_n;
    const s32 number = one ? s_saved[s_from - 2].number : 0, where = one ? s_saved[s_from - 2].where : 0;
    s_saved_n = s_saved ? builder_saved(s_saved, MOST_SAVED) : 0;
    if (one) for (u32 k = 0; k < s_saved_n; ++k) if (s_saved[k].number == number && s_saved[k].where == where) { s_from = 2 + k; return; }
    if (s_from >= 2 + s_saved_n || one) s_from = 0;
}

void o2x_builder_page(bool opened)
{
    if (duo_versus()) { s_asked = false; o2x_versus_page(opened); return; }
    const u32 d = mem_r32(K_DIALOG), scene = mem_r32(G_SCENE);
    if (opened) {
        s_asked = s_trouble = false; s_row = ROW_MAP; s_since = 0; sound_play(90);
        own_files_ready();
        s_looks = own_drive_there() ? 0 : 20;                       /* (its maps come when it does: up to three seconds) */
        if (!s_saved) s_saved = malloc(MOST_SAVED * sizeof *s_saved);
        s_saved_n = s_saved ? builder_saved(s_saved, MOST_SAVED) : 0;
        if (s_from >= 2 + s_saved_n) s_from = 0;
        o2_group_set(0, 1); o2_group_set(2, 0);                     /* (the backdrop alone) */
    }
    else if (s_looks && s_since % 5 == 4) {
        --s_looks;
        if (own_drive_there()) { s_looks = 0; look_for_saved(); }
    }
    const u32 repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300), held = mem_r32(scene + 296);
    if (repeat & PAD_DOWN) { s_row = (s_row + 1) % ROWS; sound_play(61); s_trouble = false; }
    if (repeat & PAD_UP) { s_row = (s_row + ROWS - 1) % ROWS; sound_play(61); s_trouble = false; }
    const bool ok = (pressed & PAD_OK) && !(held & 0x2F);
    const s32 by = (repeat & PAD_LEFT) ? -1 : (repeat & PAD_RIGHT) || (ok && s_row != ROW_START) ? 1 : 0;
    const SavedMap *const saved = s_from >= 2 ? &s_saved[s_from - 2] : NULL;
    if (by && s_row == ROW_START && saved) { s_build = !s_build; sound_play(0x2E); }        /* fly it, or go on building */
    if (by && s_row != ROW_START && !(s_row == ROW_PLACE && saved)) {
        if (s_row == ROW_MAP) s_from = (s_from + 2 + s_saved_n + (u32)by) % (2 + s_saved_n);
        if (s_row == ROW_PLACE) s_set = next_set(s_set, by);
        if (s_row == ROW_AIRCRAFT) { const s32 all = FF_AIRCRAFT_LAST + (s32)planes(); s_aircraft = (s_aircraft - FF_AIRCRAFT_FIRST + by + all) % all + FF_AIRCRAFT_FIRST; }
        s_since = 0;
        s_trouble = false;
        sound_play(0x2E);
    }
    if (ok && s_row == ROW_START) {
        const BuilderStart how = { .from = saved ? FROM_FILE : s_from ? FROM_GAME : FROM_SEA, .set = (s16)s_set, .number = saved ? saved->number : 0,
                                   .where = saved ? saved->where : 0, .aircraft = (s16)s_aircraft, .fly = saved && !s_build };
        if (builder_start(&how)) {
            sound_play(60);
            free(s_saved); s_saved = NULL;
            mem_w16(scene + SC_MISSION, (u32)g_free_flight.mission);
            mem_w16(scene + SC_AIRCRAFT, plane_board(s_aircraft));
            mem_w16(scene + 0x954, 1);
            mem_w32(mem_r32(K_MENU) + 0x94, 0x60000002u);          /* (as Free Flight does: off to the mission) */
        } else { s_trouble = true; sound_play(59); }
    } else if ((pressed & PAD_BACK) && !(held & 0x5F)) {
        free(s_saved); s_saved = NULL;
        sound_play(59);
        mem_w32(scene + 300, 0);
        mem_w8(d + 2, 1);                                          /* the dialog is done: the menu */
        return;
    }

    if (!kit_ready(true)) return;
    const SavedMap *const now = s_saved && s_from >= 2 ? &s_saved[s_from - 2] : NULL;
    static const char *const k_row[ROWS] = { "MAP", "PLACE", "AIRCRAFT", "START" };
    static const char *const k_where[] = { "SAVED HERE", "ON USB", "ON CARD 1", "ON CARD 2" };
    char value[ROWS][40], more[ROWS][40] = { { 0 } };
    if (now) {
        if (now->where == KEPT) snprintf(value[ROW_MAP], sizeof value[0], "%s", now->head.name);
        else snprintf(value[ROW_MAP], sizeof value[0], "MAP %03d  %s", now->number, now->head.name);
        snprintf(more[ROW_MAP], sizeof more[0], "%s", menu_word(now->where == KEPT ? "NOT SAVED YET" : k_where[now->where]));
    } else {
        snprintf(value[ROW_MAP], sizeof value[0], "%s", menu_word(s_from ? "A MAP OF THE GAME" : "THE OPEN SEA"));
        snprintf(more[ROW_MAP], sizeof more[0], "%s", menu_word(s_from ? "AS IT IS" : "NOTHING ON IT YET"));
    }
    const s32 set = now ? tile_set_of_mission(now->head.mission) : s_set;
    snprintf(value[ROW_PLACE], sizeof value[0], "%s", place(set, false));
    snprintf(more[ROW_PLACE], sizeof more[0], "%s", place(set, true));
    snprintf(value[ROW_AIRCRAFT], sizeof value[0], "%s  %s", plane_model(s_aircraft), plane_name(s_aircraft));
    snprintf(more[ROW_AIRCRAFT], sizeof more[0], "%s", plane_maker(s_aircraft));
    value[ROW_START][0] = 0;
    enum { TOP = 96, STEP = 74, HIGH = 52, NAME_X = 27, NAME_W = 74, X = 109, W = 133 };
    ++s_since;
    for (u32 k = 0; k < ROWS; ++k) {
        const char *const name = menu_word(k_row[k]);
        const s32 y = TOP + STEP * (s32)k;
        const bool on = k == s_row;
        const u32 ring = on ? KIT_ORANGE : KIT_GREY, letters = on ? KIT_ORANGE : k == ROW_PLACE && now ? 0x909090u : KIT_WHITE;
        if (k == ROW_START) {
            const char *const wrong = s_trouble ? builder_trouble() : NULL;
            kit_text_in(NAME_X, X + W - NAME_X, y + 19, wrong ? menu_word(wrong) : now ? menu_word(s_build ? "GO ON BUILDING" : "FLY THIS MAP") : name, letters);
            if (on && now) { kit_text(NAME_X + 8, y + 19, "<", KIT_ORANGE); kit_text(X + W - 13, y + 19, ">", KIT_ORANGE); }
            kit_button(NAME_X, y, X + W - NAME_X, HIGH, ring);
        } else {
            kit_text_in(NAME_X, NAME_W, y + 19, name, letters);
            kit_button(NAME_X, y, NAME_W, HIGH, ring);
            if (on && !(k == ROW_PLACE && now)) { kit_text(X + 8, y + 19, "<", KIT_ORANGE); kit_text(X + W - 13, y + 19, ">", KIT_ORANGE); }
            kit_text_run(X + 15, W - 30, more[k][0] ? y + 12 : y + 19, value[k], letters, s_since);
            if (more[k][0]) kit_text_run(X + 15, W - 30, y + 27, more[k], 0x909090u, s_since);
            kit_button(X, y, W, HIGH, on ? KIT_ORANGE : KIT_WHITE);
        }
        kit_box(0, y + HIGH / 2 - 1, 263, 2, KIT_BLACK);
        kit_frame(17, y - 8, 235, HIGH + 16, KIT_BLACK);
    }
    static const char *const k_says[ROWS] = { "WHAT TO BUILD ON", "WHOSE SKY AND TILES", "WHAT TO FLY", "BUILD" };
    kit_page(menu_say(k_says[s_row]), menu_word("MISSION BUILDER"), (s32)(held & 3u));
}
