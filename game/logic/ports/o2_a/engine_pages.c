/*
 * ports/o2_a/engine_pages.c - the Re-Sublimation settings pages of the
 * Data Swallow options dialog.
 *
 * The options dialog (module 2's front end, 800D2568 and friends) gets two
 * more buttons under its own six when g_settings_menu is set: DISPLAY and
 * EXTRAS (o2x_options_buttons, drawn by the dialog's input routine). Choosing
 * one sets the dialog's page byte to K_ENGINE_PAGE + page; the parent dialog
 * tick then runs o2x_page_tick instead of the game's own page routine.
 *
 * A page lists the rows of k_settings (logic/settings.c) that belong to it:
 * up/down picks a row, left/right (or confirm) changes its value, which
 * takes effect at once; back returns to the dialog and saves AC3EXT.CFG if
 * anything changed.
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
#include "logic/port.h"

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

static u32 dialog(void) { return mem_r32(K_DIALOG); }
static u32 scene(void) { return mem_r32(G_SCENE); }

/* A flat rectangle, linked at the front of the dialog's ordering table entry. */
void o2x_rect(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    if (w <= 0 || h <= 0) return;
    const u32 d = dialog(), packet = mem_r32(d + 8), ot = mem_r32(mem_r32(K_MENU) + 8);
    mem_w8(packet + 3, 3);                                         /* 3 words follow the tag */
    mem_w32(packet + 4, 0x60000000u | ((rgb >> 16) & 0xFFu) | (rgb & 0xFF00u) | ((rgb & 0xFFu) << 16));
    mem_w16(packet + 8, (u32)x);
    mem_w16(packet + 10, (u32)y);
    mem_w16(packet + 12, (u32)w);
    mem_w16(packet + 14, (u32)h);
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    mem_w32(d + 8, packet + 16);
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

static s32 glyph_advance(u32 t, char c)
{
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
    o2_text_rgb(((rgb >> 16) & 0xFFu) / 2 + 0x40, ((rgb >> 8) & 0xFFu) / 2 + 0x40, (rgb & 0xFFu) / 2 + 0x40);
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
        o2_text_glyph((u8)*s);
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

/* ---- the two buttons under the dialog's own choices --------------------- */

static const char *const k_page_title[SETTING_PAGES] = { "DISPLAY", "EXTRAS" };

void o2x_options_buttons(void)
{
    const u32 choice = mem_r8(dialog() + 4);
    for (u32 page = 0; page < SETTING_PAGES; page++) {
        const s32 x = 233, y = page == 0 ? 218 : 303, w = 78, h = 72;
        const bool on = choice == 6 + page;
        const char *label = k_page_title[page];
        o2x_text(x + (w - o2x_text_width(label, FONT_SMALL)) / 2, y + (h - 10) / 2, label, on ? C_ORANGE : C_WHITE,
                 FONT_SMALL, 1);
        o2x_box(x, y, w, h, on ? C_ORANGE : C_GREY, C_BLACK);
    }
    o2x_rect(231, 213, 82, 168, C_BLACK);
    o2x_rect(229, 211, 86, 172, 0xE0E0E0u);
}

/* ---- a settings page ---------------------------------------------------- */

static u32 page_rows(u32 page, u8 *rows)
{
    u32 n = 0;
    for (u32 i = 0; i < SETTING_COUNT; i++)
        if (k_settings[i].page == page) rows[n++] = (u8)i;
    return n;
}

/* Input: returns 1 when the page closed. */
static int page_input(u8 *rows, u32 n)
{
    const u32 sc = scene(), d = dialog();
    const u32 repeat = mem_r32(sc + K_REPEAT), pressed = mem_r32(sc + K_PRESSED), held = mem_r32(sc + K_HELD);
    if (repeat & PAD_DOWN) { g_o2x_cursor = (g_o2x_cursor + 1) % n; sound_play(SND_MOVE); }
    if (repeat & PAD_UP) { g_o2x_cursor = (g_o2x_cursor + n - 1) % n; sound_play(SND_MOVE); }

    const int id = rows[g_o2x_cursor], count = k_settings[id].count, value = g_setting[id];
    const bool forward = (repeat & PAD_RIGHT) || ((pressed & PAD_OK) && !(held & 0x2F));
    if (forward || (repeat & PAD_LEFT)) {
        int next = value;
        if (count == 2) next ^= 1;                                 /* switches toggle either way */
        else if (forward) next = value + 1 < count ? value + 1 : value;
        else next = value > 0 ? value - 1 : value;
        if (next != value) {
            settings_set(id, next);
            sound_play(SND_CHANGE);
        }
    }
    if ((pressed & PAD_BACK) && !(held & 0x5F)) {
        settings_commit();
        o2_entry_enter(0, 1);
        mem_w8(d, 0);                                              /* back to the dialog's first page */
        mem_w8(d + 1, 0);
        sound_play(SND_BACK);
        mem_w32(sc + K_PRESSED, 0);
        return 1;
    }
    return 0;
}

void o2x_page_tick(void)
{
    const u32 d = dialog(), page = mem_r8(d) - K_ENGINE_PAGE;
    if (mem_r8(d + 1) == 0) {                                      /* page just opened */
        g_o2x_cursor = 0;
        g_o2x_scroll = 0;
        mem_w8(d + 1, 1);
    }
    u8 rows[SETTING_COUNT];
    const u32 n = page < SETTING_PAGES ? page_rows(page, rows) : 0;
    if (!n) return;
    if (g_o2x_cursor >= n) g_o2x_cursor = 0;
    if (page_input(rows, n)) return;

    const s32 left = 14, top = 214, width = 298, height = 166;
    o2x_text(left + 12, top + 6, k_page_title[page], C_ORANGE, FONT_SMALL, 2);
    o2x_text(left + width - 12 - o2x_text_width("X  BACK", FONT_SMALL), top + 11, "X  BACK", C_HINT, FONT_SMALL, 1);

    if (rows[g_o2x_cursor] == SET_STICK) {   /* the response curve of the value shown, in the title bar */
        const s32 gx = left + 140, gy = top + 4, gw = 80, gh = 26;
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
        const char *value = settings_label(rows[i]);
        o2x_text(left + 14, y, k_settings[rows[i]].name, on ? C_ORANGE : C_WHITE, FONT_SMALL, 1);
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
    o2x_rect(left + 6, top + 30, width - 12, 2, C_ORANGE);
    o2x_box(left, top, width, height, C_GREY, C_BLACK);
}
