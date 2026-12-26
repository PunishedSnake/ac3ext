/*
 * ports/o2_a/versus_page.c - VERSUS in the Mission Simulator, for two players.
 *
 * It has the Mission Builder's place in the simulator's menu (builder_page.c)
 * and opens by itself once Versus has been chosen at the title. What is chosen
 * here is g_versus (logic/versus.c). The page is made like Free Flight's.
 */
#include "logic/duo.h"
#include "logic/map_editor.h"
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include "logic/mission_names.h"
#include "logic/planes.h"
#include "logic/tile_sets.h"
#include "logic/versus.h"
#include "logic/wing_planes.h"

#define K_DIALOG 0x80112DDCu
#define K_MENU   0x80112DC4u
enum { PAD_UP = 1, PAD_DOWN = 2, PAD_LEFT = 4, PAD_RIGHT = 8, PAD_OK = 0x10, PAD_BACK = 0x20 };
enum { ROW_MODE, ROW_PLACE, ROW_NEMO, ROW_AHAB, ROW_TIME, ROW_RULE, ROW_ENEMIES, ROW_START, ROWS };

static u32 s_row, s_since;
static bool s_trouble;

static s32 next_place(s32 now, s32 by)
{
    const s32 n = (s32)tile_library();
    for (s32 k = 0; k < n; ++k) { now = (now + by + n) % n; if (versus_place_ok((u32)now)) return now; }
    return -1;
}
static s32 next_plane(u32 who, s32 now, s32 by)
{
    const s32 all = FF_AIRCRAFT_LAST + (s32)planes();
    for (s32 k = 0; k < all; ++k) {
        now = (now - FF_AIRCRAFT_FIRST + by + all) % all + FF_AIRCRAFT_FIRST;
        if (!who || wing_plane_lib((u32)now) >= 0) return now;          /* (Ahab's comes from the library of units) */
    }
    return now;
}
static u8 next_of(const u8 *list, u32 n, u8 now, s32 by)
{
    u32 k = 0;
    while (k < n && list[k] != now) ++k;
    return list[(k + n + (u32)by) % n];
}
static bool there(u32 row) { return row != ROW_ENEMIES || g_versus.mode == VERSUS_HUNT; }

static void change(s32 by)
{
    static const u8 k_minutes[] = { 3, 5, 8, 10, 15 }, k_to[] = { 1, 3, 5, 10 };
    Versus *const v = &g_versus;
    switch (s_row) {
    case ROW_MODE:    v->mode = (u8)((v->mode + VERSUS_MODES + (u32)by) % VERSUS_MODES); break;
    case ROW_PLACE:   v->set = (s16)next_place(v->set, by); break;
    case ROW_NEMO:    v->plane[0] = (s16)next_plane(0, v->plane[0], by); break;
    case ROW_AHAB:    v->plane[1] = (s16)next_plane(1, v->plane[1], by); break;
    case ROW_TIME:    v->minutes = next_of(k_minutes, sizeof k_minutes, v->minutes, by); break;
    case ROW_RULE:    if (v->mode == VERSUS_HUNT) v->points = !v->points; else v->to = next_of(k_to, sizeof k_to, v->to, by); break;
    case ROW_ENEMIES: v->skill = (u8)((v->skill + 4u + (u32)by) % 4u); break;
    default: break;
    }
}

void o2x_versus_page(bool opened)
{
    const u32 d = mem_r32(K_DIALOG), scene = mem_r32(G_SCENE);
    Versus *const v = &g_versus;
    if (opened) {
        s_trouble = false; s_row = ROW_MODE; s_since = 0; sound_play(90);
        if (v->set < 0 || !versus_place_ok((u32)v->set)) v->set = (s16)next_place(-1, 1);
        if (wing_plane_lib((u32)v->plane[1]) < 0) v->plane[1] = (s16)next_plane(1, v->plane[1], 1);
        o2_group_set(0, 1); o2_group_set(2, 0);                     /* (the backdrop alone) */
    }
    const u32 repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300), held = mem_r32(scene + 296);
    if (repeat & (PAD_DOWN | PAD_UP)) {
        do s_row = (s_row + ((repeat & PAD_DOWN) ? 1u : ROWS - 1u)) % ROWS; while (!there(s_row));
        s_trouble = false;
        sound_play(61);
    }
    const bool ok = (pressed & PAD_OK) && !(held & 0x2F);
    const s32 by = (repeat & PAD_LEFT) ? -1 : (repeat & PAD_RIGHT) || (ok && s_row != ROW_START) ? 1 : 0;
    if (by && s_row != ROW_START) { change(by); s_since = 0; sound_play(0x2E); }
    if (ok && s_row == ROW_START) {
        if (versus_start()) {
            sound_play(60);
            mem_w16(scene + SC_MISSION, (u32)g_free_flight.mission);
            mem_w16(scene + SC_AIRCRAFT, plane_board(v->plane[0]));
            mem_w16(scene + 0x954, 1);
            mem_w32(mem_r32(K_MENU) + 0x94, 0x60000002u);          /* (as Free Flight does: off to the mission) */
        } else { s_trouble = true; sound_play(59); }
    } else if ((pressed & PAD_BACK) && !(held & 0x5F)) {
        sound_play(59);
        mem_w32(scene + 300, 0);
        mem_w8(d + 2, 1);                                          /* the dialog is done: the menu */
        return;
    }

    if (!kit_ready(true)) return;
    static const char *const k_skill[4] = { "EASY", "NORMAL", "HARD", "VERY HARD" };
    const TileSetRecord *const r = v->set < 0 ? NULL : tile_set_record((u32)v->set);
    const u32 mission = r && r->missions[0] < MISSION_NAMES ? r->missions[0] : 59;
    const bool hunt = v->mode == VERSUS_HUNT;
    const char *name[ROWS] = { menu_word("MODE"), menu_word("PLACE"), duo_name(0), duo_name(1), menu_word("TIME"), menu_word(hunt ? "SCORE BY" : "FIRST TO"), menu_word("ENEMIES"),
                               menu_word("START") };
    char value[ROWS][64];
    snprintf(value[ROW_MODE], sizeof value[0], "%s", menu_word(hunt ? "MOST KILLS" : "ONE ON ONE"));
    snprintf(value[ROW_PLACE], sizeof value[0], "%s: %s", k_missions[mission].place ? k_missions[mission].place : "", mission_title(mission));
    for (u32 k = 0; k < 2; ++k) snprintf(value[ROW_NEMO + k], sizeof value[0], "%s  %s", plane_model(v->plane[k]), plane_name(v->plane[k]));
    snprintf(value[ROW_TIME], sizeof value[0], "%u:00", v->minutes);
    if (hunt) snprintf(value[ROW_RULE], sizeof value[0], "%s", menu_word(v->points ? "POINTS" : "KILLS"));
    else snprintf(value[ROW_RULE], sizeof value[0], "%u %s", v->to, menu_word(v->to == 1 ? "KILL" : "KILLS"));
    snprintf(value[ROW_ENEMIES], sizeof value[0], "28  %s", menu_word(k_skill[v->skill & 3u]));
    value[ROW_START][0] = 0;
    enum { TOP = 90, STEP = 36, HIGH = 32, NAME_X = 27, NAME_W = 74, X = 109, W = 133 };
    ++s_since;
    u32 at = 0;
    for (u32 k = 0; k < ROWS; ++k) {
        if (!there(k)) continue;
        const s32 y = TOP + STEP * (s32)at++;
        const bool on = k == s_row;
        const u32 letters = on ? KIT_ORANGE : KIT_WHITE;
        if (k == ROW_START) {
            const char *const wrong = s_trouble ? builder_trouble() : NULL;
            kit_text_in(NAME_X, X + W - NAME_X, y + 9, wrong ? menu_word(wrong) : name[k], letters);
            kit_button(NAME_X, y, X + W - NAME_X, HIGH, on ? KIT_ORANGE : KIT_GREY);
        } else {
            kit_text_in(NAME_X, NAME_W, y + 9, name[k], letters);
            kit_button(NAME_X, y, NAME_W, HIGH, on ? KIT_ORANGE : KIT_GREY);
            if (on) { kit_text(X + 8, y + 9, "<", KIT_ORANGE); kit_text(X + W - 13, y + 9, ">", KIT_ORANGE); }
            kit_text_run(X + 15, W - 30, y + 9, value[k], letters, on ? s_since : 0);
            kit_button(X, y, W, HIGH, on ? KIT_ORANGE : KIT_WHITE);
        }
        kit_box(0, y + HIGH / 2 - 1, 263, 2, KIT_BLACK);
    }
    kit_frame(17, TOP - 8, 235, STEP * (s32)at + 11, KIT_BLACK);
    static const char *const k_says[ROWS] = { "CHOOSE A MODE", "CHOOSE A PLACE", "THE FIRST PLAYER'S AIRCRAFT", "THE SECOND PLAYER'S AIRCRAFT", "TIME LIMIT", "HOW TO WIN", "HOW GOOD THE ENEMIES ARE", "BEGIN" };
    kit_page(menu_say(k_says[s_row]), menu_word("VERSUS"), (s32)(held & 3u));
}
