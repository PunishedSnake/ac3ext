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
 */
#include "logic/port.h"
#include "logic/settings.h"

enum { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8, OK = 0x10, BACK = 0x20, START = 0x40 };
enum { OPTIONS = 1, PHOTO };
int g_pause_page;                       /* 0: the menu itself */
static s32 s_row, s_first;

static const char *const k_name[PAUSE_ROWS + 1] = { "OPTIONS", "PHOTO MODE", 0 };

u32 pause_rows(void) { return g_settings_menu ? PAUSE_ROWS : 0; }
const char *pause_row_name(u32 row) { return k_name[row]; }
void pause_page_open(u32 row)
{
    g_pause_page = (int)row + 1;
    s_row = s_first = 0;
    if (g_pause_page == PHOTO) photo_open();
}

/* ---- a list in a box ---- */
enum { LEFT_X = 36, WIDTH = 248, LINE = 10, SHOWN = 15 };

/* rows from the top; the newest link is drawn first, so the box comes last */
u32 pause_list(u32 ot, u32 p, const char *title, u32 n, u32 at, const char *(*name)(u32), const char *(*value)(u32))
{
    GUEST_FRAME(f, 32);
    const u32 rows = AC3_MIN(n, (u32)SHOWN), top = 120 - (LINE * (rows + 2) + 8) / 2, rect = FRAME_AT(f, 0x10);
    if ((s32)at < s_first) s_first = (s32)at;
    if ((s32)at >= s_first + SHOWN) s_first = (s32)at - SHOWN + 1;
    p = text_chars(ot, p, LEFT_X + (WIDTH - 8 * (u32)strlen(title)) / 2, top + 5, 0xC0C0C0u, title);
    for (u32 k = 0; k < rows; ++k) {
        const u32 row = (u32)s_first + k, y = top + 4 + LINE * (k + 2), level = row == at ? 0x909090u : 0x505050u;
        const char *const v = value(row);
        p = text_chars(ot, p, LEFT_X + 10, y, level, name(row));
        p = text_chars(ot, p, LEFT_X + WIDTH - 10 - 8 * (u32)strlen(v), y, level, v);
    }
    mem_w16(rect, LEFT_X + 3); mem_w16(rect + 2, top + 1 + LINE * (at - (u32)s_first + 2)); mem_w16(rect + 4, WIDTH - 6); mem_w16(rect + 6, 16);
    p = pause_box(ot, p, rect, 1);
    p = pause_mode(ot, p, 0x55);
    mem_w16(rect, LEFT_X); mem_w16(rect + 2, top); mem_w16(rect + 4, WIDTH); mem_w16(rect + 6, LINE * (rows + 2) + 10);
    p = pause_box(ot, p, rect, 2);
    return pause_mode(ot, p, 0x15);
}

/* ---- OPTIONS ---- */
static const u8 k_option[] = {
    SET_CONTROLS, SET_HIGH_G, SET_MISSILE_CAM, SET_AUTOLEVEL, SET_PRESSURE, SET_STICK, SET_RUMBLE,
    SET_FRAME_RATE, SET_HUD_WIDTH, SET_FILTER, SET_SMOOTH_SKY, SET_BLOOM, SET_LIGHT_SHAFTS, SET_MOTION_BLUR, SET_SCANLINES,
};
static const char *option_name(u32 k) { return k_settings[k_option[k]].name; }
static const char *option_value(u32 k) { return settings_label(k_option[k]); }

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
void pause_page_step(void)
{
    const u32 scene = mem_r32(G_SCENE), repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300);
    if (g_pause_page == PHOTO) { if (!photo_step(repeat)) g_pause_page = 0; return; }
    if (pressed & (BACK | START)) {
        settings_commit();
        g_pause_page = 0;
        if (pressed & START) mem_w32(scene, mem_r32(scene) | 0x8000000u);          /* (as the menu's first row) */
        return;
    }
    options_step(repeat, pressed);
}
u32 pause_page_draw(u32 ot, u32 p)
{
    if (g_pause_page == PHOTO) return photo_draw(ot, p);
    return pause_list(ot, p, "OPTIONS", AC3_COUNT(k_option), (u32)s_row, option_name, option_value);
}
