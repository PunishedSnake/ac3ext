/*
 * logic/pause_pages.c - the pause menu's rows the original does not have, and
 * the pages behind them.
 *
 * The rows stand under the game's own five (pause_menu, pause_draw in
 * mission_flow.c), in the same box. A page takes the menu's place: it gets the
 * pad and draws over the picture, which goes on being drawn while the game
 * stands still. Back leads to the menu, START to the game.
 *
 * OPTIONS: the settings that can change between two pictures. What the memory
 * of the GS is laid out by (resolution, edge smoothing, precision, texture
 * cache, video output), what is prepared while a mission loads (view distance)
 * and the shape of the picture stay with the Options in the menus.
 * ORDERS: the wingmen's, for each, with their weapons and aircraft; a mission
 * begins with it (wingmen.c). EDITOR, in the Mission
 * Builder's test flight: back to its map (map_editor.c).
 */
#include "logic/draw.h"
#include "logic/settings.h"
#include "logic/menu_words.h"
#include "logic/map_editor.h"

enum { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8, OK = 0x10, BACK = 0x20, START = 0x40 };
enum { OPTIONS = 1, PHOTO, ORDERS, EDITOR };
int g_pause_page;                       /* 0: the menu itself */
static s32 s_row, s_first;
const char *g_pause_title;              /* over the list in place of PAUSE */

static const char *const k_name[PAUSE_ROWS + 1] = { "OPTIONS", "PHOTO MODE", "ORDERS", 0 };

u32 pause_rows(void) { return !g_settings_menu ? 0 : wing_present() || builder_active() ? PAUSE_ROWS : PAUSE_ROWS - 1; }     /* (ORDERS: with somebody to hear them) */
const char *pause_row_name(u32 row) { return row == ORDERS - 1 && builder_active() ? "EDITOR" : k_name[row]; }     /* (a test flight has nobody else) */
void pause_page_builder(void) { g_pause_page = EDITOR; builder_open(); }
void pause_page_open(u32 row)
{
    g_pause_page = (int)row + 1;
    s_row = s_first = 0;
    if (g_pause_page == PHOTO) photo_open();
    if (g_pause_page == ORDERS && builder_active()) pause_page_builder();
}

/* ---- the rows' names, in the letters of the game's own rows ----
 * Those are pictures of words (EXIT START, HUD ON OFF RE, LEAVE MISSION, 32
 * texels into 128 .. of a page), so the letters are cut from them. There is no
 * P: it is an R without its leg. A translation that drew them anew gets the
 * HUD's letters. */
u32 pause_word(u32 ot, u32 p, u32 x, u32 y, u32 level, const char *word)
{
    static const struct { char c; u8 u, v, w; } k_letter[] = {
        { 'D', 148, 84, 10 }, { 'E', 128, 77, 9 }, { 'H', 128, 84, 10 }, { 'I', 147, 77, 8 }, { 'M', 180, 91, 10 },
        { 'N', 168, 84, 10 }, { 'O', 158, 84, 10 }, { 'P', 212, 84, 10 }, { 'R', 212, 84, 10 }, { 'S', 166, 77, 10 }, { 'T', 176, 77, 10 },
    };
    enum { CLUT = 0x5D16, HIGH = 6 };
    if (!menu_english_art())            /* (a translation has other words there) */
        return text_chars_onto(ot, p, x, y - 1, level * 0x10101u, menu_hud_word(word), level > 0x50 ? 0x36 : 0x56);
    u32 put(u32 to, u32 at, u32 u, u32 v, u32 w, u32 h) {
        const u32 run = gr_pos();
        GsRect *r = dr_rect(level * 0x10101u | 0x66000000u, dr_pt(to, at), dr_pt(w, h));
        r->uv = (u16)(u | v << 8); r->clut = CLUT;
        return dr_link(ot, run, p);
    }
    for (; *word; ++word) {
        u32 k = 0;
        while (k < AC3_COUNT(k_letter) && k_letter[k].c != *word) ++k;
        if (k == AC3_COUNT(k_letter)) { x += 8; continue; }         /* (a space) */
        const u32 u = k_letter[k].u, v = k_letter[k].v, w = k_letter[k].w;
        if (*word == 'P') { p = put(x, y + 4, u, v + 4, 4, 2); p = put(x, y, u, v, w, 4); }
        else p = put(x, y, u, v, w, HIGH);
        x += w;
    }
    return p;
}

/* ---- a list ----
 * It has everything of the menu's: box, bar and title, eleven lines a row,
 * the row chosen lit (its letters are added to the bar) and the others dark
 * (taken from the box). */
enum { ROW = 11, SHOWN = 11, UNDER_TITLE = 14 };
#define K_PAUSE_TITLE 0x800B0A58u

/* one row's text */
u32 pause_line(u32 ot, u32 p, u32 x, u32 y, const char *text, bool chosen)
{
    return text_chars_onto(ot, p, x, y, chosen ? 0x606060u : 0x404040u, text, chosen ? 0x36u : 0x56u);
}
/* the bar of the row chosen and the box; what lies on them is linked before
 * (the newest link is drawn first) */
u32 pause_panel(u32 ot, u32 p, u32 x, u32 y, u32 w, u32 rows, u32 at)
{
    GUEST_FRAME(f, 32);
    const u32 rect = FRAME_AT(f, 0x10);
    mem_w16(rect, x + 2); mem_w16(rect + 2, y + 1 + ROW * at); mem_w16(rect + 4, w - 4); mem_w16(rect + 6, 16);
    p = pause_box(ot, p, rect, 1);
    p = pause_mode(ot, p, 0x55);
    mem_w16(rect, x); mem_w16(rect + 2, y); mem_w16(rect + 4, w); mem_w16(rect + 6, ROW * rows + 8);
    return pause_box(ot, p, rect, 2);
}
u32 pause_list(u32 ot, u32 p, u32 n, u32 at, const char *(*name)(u32), const char *(*value)(u32))
{
    enum { X = 36, W = 248 };
    const u32 rows = AC3_MIN(n, (u32)SHOWN), top = 124 - (ROW * rows + 8) / 2;
    if ((s32)at < s_first) s_first = (s32)at;
    if ((s32)at >= s_first + SHOWN) s_first = (s32)at - SHOWN + 1;
    for (u32 k = 0; k < rows; ++k) {
        const u32 row = (u32)s_first + k, y = top + 6 + ROW * k;
        const char *const v = value(row);
        p = pause_line(ot, p, X + 8, y, name(row), row == at);
        p = pause_line(ot, p, X + W - 8 - 8 * (u32)strlen(v), y, v, row == at);
    }
    p = pause_panel(ot, p, X, top, W, rows, at - (u32)s_first);
    if (n > rows) {                     /* there are more: which one this is */
        char count[12];
        p = pause_mode(ot, p, 0x15);    /* (the box's: the letters have another) */
        snprintf(count, sizeof count, "%u/%u", (unsigned)at + 1, (unsigned)n);
        p = text_chars(ot, p, X + W - 8 - 8 * (u32)strlen(count), top - UNDER_TITLE + 3, 0x606060u, count);
    }
    if (g_pause_title) {
        p = pause_mode(ot, p, 0x15);
        p = text_chars(ot, p, X + 8, top - UNDER_TITLE + 3, 0x808080u, g_pause_title);
    } else p = pause_text(125, top - UNDER_TITLE, ot, p, K_PAUSE_TITLE, 0xC0);
    return pause_mode(ot, p, 0x15);
}

/* ---- OPTIONS ---- */
static const u8 k_option[] = {
    SET_CONTROLS, SET_HIGH_G, SET_FLARES, SET_MISSILE_CAM, SET_AUTOLEVEL, SET_PRESSURE, SET_STICK, SET_RUMBLE, SET_ENEMIES,
    SET_FRAME_RATE, SET_HUD_WIDTH, SET_HUD_SIZE, SET_FILTER, SET_SMOOTH_SKY, SET_CLOUDS, SET_VAPOUR, SET_BLOOM, SET_LIGHT_SHAFTS, SET_MOTION_BLUR, SET_SCANLINES,
};
static const char *option_name(u32 k) { return menu_hud_word(k_settings[k_option[k]].name); }
static const char *option_value(u32 k)
{
    if (settings_modern_only(k_option[k]) && !g_setting[SET_CONTROLS]) return menu_hud_word("NEEDS MODERN");
    if (k_option[k] == SET_HIGH_G && g_setting[SET_HIGH_G]) return menu_hud_word(g_setting[SET_HIGH_G] == 1 ? "A ACCEL+BRAKE" : "B BRAKE");
    return menu_hud_word(settings_label(k_option[k]));
}

static void options_step(u32 repeat, u32 pressed)
{
    const s32 n = AC3_COUNT(k_option);
    if (repeat & UP) s_row = (s_row + n - 1) % n;
    if (repeat & DOWN) s_row = (s_row + 1) % n;
    const s32 by = (repeat & LEFT) ? -1 : (repeat & RIGHT) || (pressed & OK) ? 1 : 0;
    if (!by) return;
    const int id = k_option[s_row], count = (int)k_settings[id].count;
    settings_set(id, count == 2 ? !g_setting[id] : AC3_MAX(0, AC3_MIN(count - 1, g_setting[id] + (int)by)));
}

/* ---- the pages ---- */
static void page_shut(bool flies)
{
    const u32 scene = mem_r32(G_SCENE);
    settings_commit();
    if (g_pause_page == ORDERS) wing_page_left();
    g_pause_page = 0;
    if (flies) mem_w32(scene, mem_r32(scene) | 0x8000000u);             /* (as the menu's first row) */
}
void pause_page_wingmen(void) { g_pause_page = ORDERS; s_row = s_first = 0; }

void pause_page_step(void)
{
    const u32 scene = mem_r32(G_SCENE), repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300);
    if (g_pause_page == PHOTO) { if (!photo_step(repeat)) g_pause_page = 0; return; }
    if (g_pause_page == EDITOR) { if (!builder_step(repeat)) g_pause_page = 0; return; }
    if (pressed & (BACK | START)) { page_shut(pressed & START); return; }
    if (g_pause_page != ORDERS) options_step(repeat, pressed);
    else if (wing_page_step(&s_row, repeat, pressed)) page_shut(true);
}
u32 pause_page_draw(u32 ot, u32 p)
{
    if (g_pause_page == PHOTO) return photo_draw(ot, p);
    if (g_pause_page == EDITOR) return builder_draw(ot, p);
    if (g_pause_page == ORDERS) return wing_page_draw(ot, p, s_row);
    return pause_list(ot, p, AC3_COUNT(k_option), (u32)s_row, option_name, option_value);
}
