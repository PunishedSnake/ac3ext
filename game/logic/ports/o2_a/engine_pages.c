/*
 * ports/o2_a/engine_pages.c - the Re-Sublimation settings pages of the
 * Data Swallow options dialog.
 *
 * The options dialog (module 2's front end, 800D2568 and friends) gets two
 * more buttons under its own six when g_settings_menu is set: GRAPHICS and
 * EXTRAS (o2x_options_buttons, drawn by the dialog's input routine). Choosing
 * one sets the dialog's page byte to K_ENGINE_PAGE + which; the parent dialog
 * tick then runs o2x_page_tick instead of the game's own page routine.
 *
 * Both open the same page of tabs, at GRAPHICS or at SOUND; L1 and R1 change
 * the tab. A tab lists the rows of k_settings (logic/settings.c) that belong
 * to it: up/down picks a row, left/right (or confirm) changes its value, which
 * takes effect at once; back returns to the dialog and saves AC3EXT.CFG if
 * anything changed. GRAPHICS has a row that is no setting: ORIGINAL or
 * ENHANCED sets every row of DETAILS, and CUSTOM is what it says once one of
 * those was changed.
 *
 * One page more is SAVE in the Mission Simulator (dialog_choices.c): opened, it
 * has saved the options, the game's own among them, into AC3EXT.CFG
 * (logic/game_options.c), without the memory card's dialog and its slots.
 * That one, which also writes the pilot's records, is a choice on the page.
 *
 * Drawing uses the game's own primitives: flat rectangles (GPU 60h) linked
 * into the menu's ordering table from the dialog's packet buffer, and text
 * through the game's font routines (o2_text_*), so the pages look like the
 * rest of the dialog. Things are linked front to back: what is drawn first
 * here ends up on top.
 *
 * Based on the layout of upstream AC3-decomp's PC settings pages
 * (engine/sim/game/ports/o2_a/engine_pages.cpp, used with permission),
 * rewritten for the native game with its own settings table.
 */
#include "logic/screen_draw.h"

#define K_DIALOG 0x80112DDCu    /* current dialog: +0 page, +1 page state, +4 choice, +8 packet cursor */
#define K_MENU   0x80112DC4u    /* menu state: +8 ordering table entry for the dialog */
#define K_TEXT   0x80112E00u    /* the font state of o2_text_* */

/* scene: pad words (held, pressed this field, auto-repeat) */
#define K_HELD    296
#define K_PRESSED 300
#define K_REPEAT  304
#define PAD_UP     0x01u
#define PAD_DOWN   0x02u
#define PAD_LEFT   0x04u
#define PAD_RIGHT  0x08u
#define PAD_OK     0x10u
#define PAD_BACK   0x20u
#define PAD_L1     0x100u
#define PAD_R1     0x200u

/* font state fields (K_TEXT) */
#define T_QUAD_CURSOR    0x5DC0      /* next glyph quad in the text packet buffer */
#define T_POSITION       0xA8E4      /* pen x */
#define T_WIDTH          0xA900      /* fixed glyph width */
#define T_FIRST_GLYPH    0xA902
#define T_VARIABLE_WIDTH 0xA903
#define T_WIDTHS         0xA904      /* -> per-glyph widths */
#define T_SPACE          0xA90A
#define TEXT_BUFFER      12000u      /* bytes of glyph quads per buffer (two, by field parity) */

#define FONT_SMALL 7
#define ROWS_SHOWN 9

/* colours (0xRRGGBB) */
#define C_BLACK  0x000000u
#define C_GREY   0xB0B0B0u
#define C_WHITE  0xFFFFFFu
#define C_VALUE  0xC8C8C8u
#define C_HINT   0x909090u
#define C_ORANGE 0xF08818u
#define C_DIM    0x603008u

/* sounds of the game's menus */
#define SND_MOVE   0x3D
#define SND_CHANGE 0x2E
#define SND_BACK   0x3B
#define SND_FAILED 0x30
#define SND_OPEN   90

static u32 dialog(void) { return mem_r32(K_DIALOG); }
static u32 scene(void) { return mem_r32(G_SCENE); }

/* A flat rectangle, linked at the front of the dialog's ordering table entry. */
void o2x_rect(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    if (w <= 0 || h <= 0) return;
    put_box(mem_r32(mem_r32(K_MENU) + 8), 0x60000000u | ((rgb >> 16) & 0xFFu) | (rgb & 0xFF00u) | ((rgb & 0xFFu) << 16),
            dr_pt((u32)x, (u32)y), dr_pt((u32)w, (u32)h));
}

/* The dialog's box style: a border with clipped corners around a fill. */
void o2x_box(s32 x, s32 y, s32 w, s32 h, u32 border, u32 fill)
{
    const s32 fx = x + 2, fy = y + 4, fw = w - 4, fh = h - 8;
    o2x_rect(fx + 1, fy, fw - 2, fh, fill);
    o2x_rect(fx, fy + 2, fw, fh - 4, fill);
    o2x_rect(x + 2, y, w - 4, h, border);
    o2x_rect(x, y + 4, w, h - 8, border);
}

/* the font has the stroke and the dash where ASCII has ? and ; */
static char glyph_of(char c) { return c == '/' ? '?' : c == '-' ? ';' : c; }
static s32 glyph_advance(u32 t, char c)
{
    c = glyph_of(c);
    const bool variable = mem_r8(t + T_VARIABLE_WIDTH) != 0;
    if (c == ' ') return variable ? mem_r8(t + T_SPACE) : mem_r8(t + T_WIDTH) + 1;
    const u32 glyph = ((u8)c - mem_r8(t + T_FIRST_GLYPH)) & 255u;
    return variable ? mem_r8(mem_r32(t + T_WIDTHS) + glyph) : mem_r8(t + T_WIDTH) + 1;
}

s32 o2x_text_width(const char *s, u32 font)
{
    o2_text_font(font);
    const u32 t = mem_r32(K_TEXT);
    s32 w = 0;
    for (; *s; ++s) w += glyph_advance(t, *s);
    return w;
}

/* Text in the game's font at (x, y), scale 1 or 2 (glyph quads stretched). */
void o2x_text(s32 x, s32 y, const char *s, u32 rgb, u32 font, s32 scale)
{
    o2_text_font(font);
    o2_text_semi(-1);
    /* the font's colour is a modulation: 80h is the glyph's own colour */
    if (rgb == O2X_BLACK) o2_text_rgb(0, 0, 0);
    else o2_text_rgb(((rgb >> 16) & 0xFFu) / 2 + 0x40, ((rgb >> 8) & 0xFFu) / 2 + 0x40, (rgb & 0xFFu) / 2 + 0x40);
    o2_text_at((u32)x & 0xFFFFu, (u32)y & 0xFFFFu);
    const u32 t = mem_r32(K_TEXT);
    const u32 end = t + TEXT_BUFFER * (mem_r32(scene() + 4) & 1u) + TEXT_BUFFER;
    for (; *s; ++s) {
        const u32 from = mem_r16(t + T_POSITION);
        if (*s == ' ') {
            mem_w16(t + T_POSITION, from + (u32)(scale * glyph_advance(t, ' ')));
            continue;
        }
        const u32 quad = mem_r32(t + T_QUAD_CURSOR);
        if (quad + 40 > end) break;                                /* text buffer full */
        o2_text_glyph((u8)glyph_of(*s));
        if (scale > 1) {
            const s32 x0 = mem_r16s(quad + 8), y0 = mem_r16s(quad + 10);
            const s32 x1 = x0 + scale * (mem_r16s(quad + 16) - x0 + 1) - 1;
            const s32 y1 = y0 + scale * (mem_r16s(quad + 26) - y0 + 1) - 1;
            mem_w16(quad + 16, (u32)x1);
            mem_w16(quad + 32, (u32)x1);
            mem_w16(quad + 26, (u32)y1);
            mem_w16(quad + 34, (u32)y1);
            mem_w16(t + T_POSITION, from + (u32)scale * (mem_r16(t + T_POSITION) - from));
        }
    }
}

/* Black letters like those of the game's pictures, for labels among them: five
 * rows of dots, each dot wide and 2 * dot lines high. The width comes back. */
s32 o2x_letters(u32 table, s32 x, s32 y, const char *word, s32 dot)
{
    static const struct { char c; u8 width, row[5]; } k_letter[] = {
        { 'D', 4, { 14, 9, 9, 9, 14 } }, { 'E', 3, { 7, 4, 6, 4, 7 } }, { 'F', 3, { 7, 4, 6, 4, 4 } },
        { 'G', 3, { 7, 4, 5, 5, 7 } }, { 'H', 3, { 5, 5, 7, 5, 5 } }, { 'I', 3, { 7, 2, 2, 2, 7 } },
        { 'L', 3, { 4, 4, 4, 4, 7 } }, { 'M', 5, { 17, 27, 21, 17, 17 } }, { 'N', 4, { 9, 13, 11, 9, 9 } },
        { 'O', 4, { 6, 9, 9, 9, 6 } }, { 'R', 3, { 6, 5, 6, 5, 5 } }, { 'T', 3, { 7, 2, 2, 2, 2 } },
    };
    const s32 from = x;
    for (; *word; ++word) {
        u32 k = 0;
        while (k < AC3_COUNT(k_letter) && k_letter[k].c != *word) ++k;
        if (k == AC3_COUNT(k_letter)) { x += 4 * dot; continue; }           /* (a space) */
        const s32 width = k_letter[k].width;
        for (s32 row = 0; table && row < 5; ++row)
            for (s32 at = 0, n; at < width; at += n + 1) {
                for (n = 0; at + n < width && ((k_letter[k].row[row] >> (width - 1 - at - n)) & 1); ++n) {}
                if (n) put_box(table, 0x60000000u, dr_pt((u32)(x + at * dot), (u32)(y + 2 * dot * row)), dr_pt((u32)(n * dot), (u32)(2 * dot)));
            }
        x += (width + 1) * dot;
    }
    return x - from - dot;
}

/* ---- the two buttons under the dialog's own choices --------------------- */

static const char *const k_button[ENGINE_BUTTONS] = { "GRAPHICS", "EXTRAS" };

void o2x_options_buttons(void)
{
    const u32 choice = mem_r8(dialog() + 4);
    for (u32 page = 0; page < ENGINE_BUTTONS; page++) {
        const s32 x = 233, y = page == 0 ? 218 : 303, w = 78, h = 72;
        const bool on = choice == 6 + page;
        const char *label = k_button[page];
        o2x_text(x + (w - o2x_text_width(label, FONT_SMALL)) / 2, y + (h - 10) / 2, label, on ? C_ORANGE : C_WHITE,
                 FONT_SMALL, 1);
        o2x_box(x, y, w, h, on ? C_ORANGE : C_GREY, C_BLACK);
    }
    o2x_rect(231, 213, 82, 168, C_BLACK);
    o2x_rect(229, 211, 86, 172, 0xE0E0E0u);
}

/* ---- a settings page ---------------------------------------------------- */

static const char *const k_tab[SETTING_PAGES] = { "GRAPHICS", "DETAILS", "SOUND", "CONTROL", "GAME" };
static const char *const k_graphics[] = { "ORIGINAL", "ENHANCED", "CUSTOM" };
enum { ROW_GRAPHICS = 255 };            /* the preset's row */
static u32 s_tab;

static u32 page_rows(u32 page, u8 *rows)
{
    /* as they are shown */
    static const u8 k_order[] = {
        SET_FRAME_RATE, SET_WIDESCREEN, SET_HUD_WIDTH, SET_OUTPUT, SET_SCANLINES,
        SET_HIRES, SET_EDGE_SMOOTHING, SET_VIEW_DISTANCE, SET_FAR_DETAIL, SET_TERRAIN_FADE, SET_TERRAIN_VARIETY, SET_GROUND_DETAIL,
        SET_MODEL_DETAIL, SET_FILTER, SET_MIPMAPS, SET_SMOOTH_SKY, SET_DITHER, SET_PRECISION, SET_BLOOM, SET_LIGHT_SHAFTS, SET_MOTION_BLUR,
        SET_TEXCACHE, SET_SOUNDTRACK, SET_MENU_MUSIC, SET_HIGH_G, SET_SPECIAL_WEAPONS, SET_MISSILE_CAM, SET_AUTOLEVEL, SET_PRESSURE, SET_STICK, SET_RUMBLE,
        SET_FIXES, SET_LANGUAGE_MENU,
    };
    u32 n = 0;
    if (page == PAGE_GRAPHICS) rows[n++] = ROW_GRAPHICS;
    for (u32 i = 0; i < sizeof k_order; i++)
        if (k_settings[k_order[i]].page == page) rows[n++] = k_order[i];
    return n;
}
static const char *row_name(u32 row) { return row == ROW_GRAPHICS ? "GRAPHICS" : k_settings[row].name; }
static const char *row_value(u32 row) { return row == ROW_GRAPHICS ? k_graphics[settings_graphics()] : settings_label((int)row); }

/* back to the dialog's first page */
static void page_leave(void)
{
    const u32 d = dialog();
    o2_entry_enter(0, 1);
    mem_w8(d, 0);
    mem_w8(d + 1, 0);
    sound_play(SND_BACK);
    mem_w32(scene() + K_PRESSED, 0);
}

/* Input: returns 1 when the page closed, 2 when another tab opened. */
static int page_input(u8 *rows, u32 n)
{
    const u32 sc = scene();
    const u32 repeat = mem_r32(sc + K_REPEAT), pressed = mem_r32(sc + K_PRESSED), held = mem_r32(sc + K_HELD);
    if (repeat & PAD_DOWN) { g_o2x_cursor = (g_o2x_cursor + 1) % n; sound_play(SND_MOVE); }
    if (repeat & PAD_UP) { g_o2x_cursor = (g_o2x_cursor + n - 1) % n; sound_play(SND_MOVE); }

    const int id = rows[g_o2x_cursor];
    const bool forward = (repeat & PAD_RIGHT) || ((pressed & PAD_OK) && !(held & 0x2F));
    if (id == ROW_GRAPHICS) {
        if (forward || (repeat & PAD_LEFT)) {
            settings_graphics_set(settings_graphics() == GRAPHICS_ENHANCED ? GRAPHICS_ORIGINAL : GRAPHICS_ENHANCED);
            sound_play(SND_CHANGE);
        }
    } else if (forward || (repeat & PAD_LEFT)) {
        const int count = (int)k_settings[id].count, value = g_setting[id];
        int next = value;
        if (count == 2) next ^= 1;                                 /* switches toggle either way */
        else if (forward) next = value + 1 < count ? value + 1 : value;
        else next = value > 0 ? value - 1 : value;
        if (next != value) {
            settings_set(id, next);
            sound_play(SND_CHANGE);
        }
    }
    if (pressed & (PAD_L1 | PAD_R1)) {
        s_tab = (s_tab + ((pressed & PAD_R1) ? 1 : SETTING_PAGES - 1)) % SETTING_PAGES;
        g_o2x_cursor = g_o2x_scroll = 0;
        sound_play(SND_MOVE);
        return 2;
    }
    if ((pressed & PAD_BACK) && !(held & 0x5F)) {
        settings_commit();
        page_leave();
        return 1;
    }
    return 0;
}

enum { FRAME_LEFT = 14, FRAME_TOP = 214, FRAME_WIDTH = 298, FRAME_HEIGHT = 166 };

void o2x_page_title(const char *title)
{
    o2x_text(FRAME_LEFT + 12, FRAME_TOP + 6, title, C_ORANGE, FONT_SMALL, 2);
    o2x_text(FRAME_LEFT + FRAME_WIDTH - 12 - o2x_text_width("X  BACK", FONT_SMALL), FRAME_TOP + 11, "X  BACK", C_HINT, FONT_SMALL, 1);
}
/* the tabs, the open one between lines of its colour */
static void page_tabs(void)
{
    s32 room = FRAME_WIDTH - 24;
    for (u32 t = 0; t < SETTING_PAGES; ++t) room -= o2x_text_width(k_tab[t], FONT_SMALL);
    const s32 gap = room / (SETTING_PAGES - 1);
    s32 x = FRAME_LEFT + 12;
    for (u32 t = 0; t < SETTING_PAGES; ++t) {
        const s32 w = o2x_text_width(k_tab[t], FONT_SMALL);
        const bool on = t == s_tab;
        o2x_text(x, FRAME_TOP + 6, k_tab[t], on ? C_ORANGE : C_WHITE, FONT_SMALL, 1);
        if (on) o2x_rect(x - 4, FRAME_TOP + 4, w + 8, 13, C_DIM);
        x += w + gap;
    }
    o2x_text(FRAME_LEFT + 12, FRAME_TOP + 19, "L1 R1  TAB", C_HINT, FONT_SMALL, 1);
    o2x_text(FRAME_LEFT + FRAME_WIDTH - 12 - o2x_text_width("X  BACK", FONT_SMALL), FRAME_TOP + 19, "X  BACK", C_HINT, FONT_SMALL, 1);
}
void o2x_page_frame(void)
{
    o2x_rect(FRAME_LEFT + 6, FRAME_TOP + 30, FRAME_WIDTH - 12, 2, C_ORANGE);
    o2x_box(FRAME_LEFT, FRAME_TOP, FRAME_WIDTH, FRAME_HEIGHT, C_GREY, C_BLACK);
}

/* SAVE in the Mission Simulator: done when it opens; what is left to choose
 * is the way out, by the card's dialog or not. */
static void saved_page(bool opened)
{
    static const char *const k_choice[2] = { "BACK", "SAVE PILOT RECORDS TO A CARD TOO" };
    static bool s_saved;
    if (opened) {
        game_options_keep();
        s_saved = settings_save() != 0;
        sound_play(s_saved ? SND_CHANGE : SND_FAILED);
    }
    const u32 sc = scene(), d = dialog();
    const u32 pressed = mem_r32(sc + K_PRESSED), held = mem_r32(sc + K_HELD);
    if (mem_r32(sc + K_REPEAT) & (PAD_UP | PAD_DOWN)) { g_o2x_cursor ^= 1; sound_play(SND_MOVE); }
    const bool ok = (pressed & PAD_OK) && !(held & 0x2F);
    if (((pressed & PAD_BACK) && !(held & 0x5F)) || (ok && !g_o2x_cursor)) { page_leave(); return; }
    if (ok) {                                                      /* the game's own SAVE (o2_dialog_first_choice_apply) */
        mem_w16(mem_r32(K_MENU) + 134, 0);
        mem_w8(d, 6);
        mem_w8(d + 1, 0);
        o2_group_set(2, 0);
        o2_group_set(0, 0x8000);
        o2_entry_enter(0, 15);
        o2_fade_set(1, 1, 0, 40);
        o2_fade_set(2, 1, 0, 40);
        sound_play(SND_OPEN);
        return;
    }
    o2x_page_title("SAVE");
    const s32 x = FRAME_LEFT + 14, y = FRAME_TOP + 44;
    o2x_text(x, y, s_saved ? "OPTIONS SAVED" : "THE OPTIONS COULD NOT BE SAVED", s_saved ? C_WHITE : C_ORANGE, FONT_SMALL, 1);
    o2x_text(x, y + 20, s_saved ? "NO PILOT OR MISSION SLOT IS USED" : "NO ROOM OR NOTHING TO WRITE TO", C_HINT, FONT_SMALL, 1);
    for (u32 k = 0; k < 2; ++k) {
        const s32 row = y + 68 + 20 * (s32)k;
        const bool on = k == g_o2x_cursor;
        o2x_text(x, row, k_choice[k], on ? C_ORANGE : C_WHITE, FONT_SMALL, 1);
        if (on) o2x_rect(FRAME_LEFT + 6, row - 5, FRAME_WIDTH - 12, 20, C_DIM);
    }
    o2x_page_frame();
}

void o2x_page_tick(void)
{
    const u32 d = dialog(), page = mem_r8(d) - K_ENGINE_PAGE;
    const bool opened = mem_r8(d + 1) == 0;
    if (opened) {
        g_o2x_cursor = 0;
        g_o2x_scroll = 0;
        mem_w8(d + 1, 1);
        s_tab = page == ENGINE_EXTRAS ? PAGE_SOUND : PAGE_GRAPHICS;
    }
    if (page == ENGINE_SAVED) { saved_page(opened); return; }
    if (page == ENGINE_FREE_FLIGHT) { o2x_free_flight_page(opened); return; }
    u8 rows[SETTING_COUNT + 1];
    u32 n = page_rows(s_tab, rows);
    if (g_o2x_cursor >= n) g_o2x_cursor = 0;
    const int happened = page_input(rows, n);
    if (happened == 1) return;
    if (happened == 2) n = page_rows(s_tab, rows);

    const s32 left = FRAME_LEFT, top = FRAME_TOP, width = FRAME_WIDTH, height = FRAME_HEIGHT;
    page_tabs();

    if (rows[g_o2x_cursor] == SET_STICK) {   /* the response curve of the value shown, under the rows */
        const s32 gx = left + width - 100, gy = top + height - 40, gw = 80, gh = 26;
        const int k = g_setting[SET_STICK];
        for (s32 i = 0; i < gw - 4; i += 2) {
            const s32 in = i * 4096 / (gw - 5);                      /* stick travel 0..100% */
            const s32 past = in <= 410 ? 0 : (in - 410) * 4096 / (3891 - 410);   /* (dead zone 10%, full at 95%) */
            const s32 out = k ? stick_response(k, past > 4096 ? 4096 : past) : (past > 4096 ? 4096 : past);
            o2x_rect(gx + 2 + i, gy + gh - 3 - out * (gh - 5) / 4096, 2, 2, C_ORANGE);
        }
        o2x_rect(gx + 2, gy + gh - 3, gw - 4, 1, C_HINT);           /* (axes) */
        o2x_rect(gx + 2, gy + 2, 1, gh - 4, C_HINT);
        o2x_rect(gx, gy, gw, gh, C_DIM);
    }
    const u32 shown = n < ROWS_SHOWN ? n : ROWS_SHOWN;
    if (g_o2x_cursor < g_o2x_scroll) g_o2x_scroll = g_o2x_cursor;
    if (g_o2x_cursor >= g_o2x_scroll + shown) g_o2x_scroll = g_o2x_cursor + 1 - shown;
    if (g_o2x_scroll + shown > n) g_o2x_scroll = n - shown;
    const bool scrolls = n > shown;
    const s32 first = shown > 6 ? 37 : 40;
    const s32 step = shown > 6 ? AC3_CLAMP((height - first - 16) / (s32)(shown - 1), 14, 18) : 20;
    const s32 right = left + width - (scrolls ? 22 : 16);
    for (u32 k = 0; k < shown; ++k) {
        const u32 i = g_o2x_scroll + k;
        const s32 y = top + first + step * (s32)k;
        const bool on = i == g_o2x_cursor;
        const char *value = row_value(rows[i]);
        o2x_text(left + 14, y, row_name(rows[i]), on ? C_ORANGE : C_WHITE, FONT_SMALL, 1);
        o2x_text(right - o2x_text_width(value, FONT_SMALL), y, value, on ? C_ORANGE : C_VALUE, FONT_SMALL, 1);
        if (on) o2x_rect(left + 6, y - (step - 10) / 2, width - (scrolls ? 20 : 12), step, C_DIM);
    }
    if (scrolls) {
        const s32 y0 = top + first - (step - 10) / 2, track = step * (s32)shown;
        const s32 thumb = track * (s32)shown / (s32)n;
        const s32 at = (track - thumb) * (s32)g_o2x_scroll / (s32)(n - shown);
        o2x_rect(left + width - 11, y0 + at, 3, thumb, C_ORANGE);
        o2x_rect(left + width - 11, y0, 3, track, C_DIM);
    }
    o2x_page_frame();
}
