/*
 * ports/o2_a/engine_pages.c - the Re-Sublimation settings pages of the
 * Data Swallow options dialog.
 *
 * GAME CONFIG in the options dialog lists four pages of the game's. When
 * g_settings_menu is set the list goes on: below its last entry (and above its
 * first) are GRAPHICS and EXTRAS. The page of the dialog is then ours, with the
 * last of the game's own entries still in sight (list_page); it is a page
 * byte of K_ENGINE_PAGE + which, and the parent dialog tick runs
 * o2x_page_tick for those instead of the game's routines.
 *
 * Both open the same page of tabs, at GRAPHICS or at SOUND; L1 and R1 change
 * the tab. A tab lists the rows of k_settings (logic/settings.c) that belong
 * to it: up/down picks a row, left/right (or confirm) changes its value, which
 * takes effect at once; back returns to the list and saves AC3EXT.CFG if
 * anything changed. GRAPHICS has a row that is no setting: ORIGINAL or
 * ENHANCED sets every row of DETAILS, and CUSTOM is what it says once one of
 * those was changed.
 *
 * One page more is SAVE in the Mission Simulator (dialog_choices.c): opened, it
 * has saved the options, the game's own among them, into AC3EXT.CFG
 * (logic/game_options.c), without the memory card's dialog and its slots.
 * That one, which also writes the pilot's records, is a choice on the page.
 *
 * They look as the game's own GAME SETTINGS does (menu_kit.c has its letters,
 * buttons and page): a row is a black button with the name and, joined to it
 * by a line, one for each choice, or one with the value where there are more
 * than fit; the row chosen is orange, what is set elsewhere white. What is
 * linked first ends up on top. The words are menu_words.c's.
 *
 * Based on the layout of upstream AC3-decomp's PC settings pages
 * (engine/sim/game/ports/o2_a/engine_pages.cpp, used with permission),
 * rewritten for the native game with its own settings table.
 */
#include "logic/menu_kit.h"
#include "logic/menu_words.h"

#define K_DIALOG 0x80112DDCu    /* current dialog: +0 page, +1 page state, +4 choice */
#define K_MENU   0x80112DC4u    /* menu state: +8 ordering table entry for the dialog */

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

#define ROWS_SHOWN 7

/* sounds of the game's menus */
#define SND_MOVE   0x3D
#define SND_CHANGE 0x2E
#define SND_BACK   0x3B
#define SND_FAILED 0x30
#define SND_OPEN   90
#define SND_OK     60

static u32 dialog(void) { return mem_r32(K_DIALOG); }
static u32 scene(void) { return mem_r32(G_SCENE); }

/* ---- a settings page ---------------------------------------------------- */

static const char *const k_tab[SETTING_PAGES] = { "GRAPHICS", "DETAILS", "SOUND", "CONTROL", "GAME" };
static const char *const k_graphics[] = { "ORIGINAL", "ENHANCED", "CUSTOM" };
enum { ROW_GRAPHICS = 255 };            /* the preset's row */
static u32 s_tab;

static u32 page_rows(u32 page, u8 *rows)
{
    /* as they are shown */
    static const u8 k_order[] = {
        SET_FRAME_RATE, SET_WIDESCREEN, SET_HUD_WIDTH, SET_HUD_SIZE, SET_OUTPUT, SET_SCANLINES,
        SET_HIRES, SET_EDGE_SMOOTHING, SET_VIEW_DISTANCE, SET_FAR_DETAIL, SET_TERRAIN_FADE, SET_TERRAIN_VARIETY, SET_GROUND_DETAIL,
        SET_MODEL_DETAIL, SET_FILTER, SET_MIPMAPS, SET_SMOOTH_SKY, SET_DITHER, SET_CLOUDS, SET_VAPOUR, SET_BLOOM, SET_LIGHT_SHAFTS, SET_MOTION_BLUR,
        SET_SOUNDTRACK, SET_MENU_MUSIC, SET_HIGH_G, SET_SPECIAL_WEAPONS, SET_FLARES, SET_MISSILE_CAM, SET_AUTOLEVEL, SET_PRESSURE, SET_STICK_HANDLING, SET_STICK, SET_RUMBLE,
        SET_ENEMIES, SET_WING_PAGE, SET_FAST_LOADING, SET_FIXES, SET_LANGUAGE_MENU,
    };
    u32 n = 0;
    if (page == PAGE_GRAPHICS) rows[n++] = ROW_GRAPHICS;
    for (u32 i = 0; i < sizeof k_order; i++)
        if (k_settings[k_order[i]].page == page) rows[n++] = k_order[i];
    return n;
}
static const char *row_name(u32 row) { return row == ROW_GRAPHICS ? "GRAPHICS" : k_settings[row].name; }
static const char *row_value(u32 row) { return row == ROW_GRAPHICS ? k_graphics[settings_graphics()] : settings_label((int)row); }

/* another page of ours, or the dialog's first */
static void page_to(u32 which)
{
    mem_w8(dialog(), K_ENGINE_PAGE + which);
    mem_w8(dialog() + 1, 0);
    mem_w32(scene() + K_PRESSED, 0);
}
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
        sound_play(SND_BACK);
        page_to(ENGINE_LIST);
        return 1;
    }
    return 0;
}

/* a page of ours: the game's own backdrop without the dialog's circles */
static void page_open(void)
{
    o2_group_set(0, 1);
    o2_group_set(2, 0);
}
static s32 held_arrows(void) { return (s32)(mem_r32(scene() + K_HELD) & 3u); }

/* the tabs, as KEY CONFIG has its two: orange the open one */
static void page_tabs(void)
{
    enum { FROM = 12, W = 246, SIDE = 15, Y = 84, H = 19 };
    s32 letters = 0;
    for (u32 t = 0; t < SETTING_PAGES; ++t) letters += kit_width(menu_word(k_tab[t]));
    const s32 pad = AC3_MAX(2, AC3_MIN(4, (W - 2 * SIDE - letters) / (2 * SETTING_PAGES))), wide = letters + 2 * pad * SETTING_PAGES;
    const s32 left = AC3_MIN(26, FROM + (W - wide) / 2);
    s32 x = left;
    for (u32 t = 0; t < SETTING_PAGES; ++t) {
        const char *const name = menu_word(k_tab[t]);
        const s32 w = kit_width(name) + 2 * pad;
        kit_text(x + pad, Y + 3, name, t == s_tab ? KIT_BLACK : 0x808080u);
        if (t == s_tab) kit_box(x + 1, Y + 2, w - 2, H - 4, 0xF07800u);
        kit_box(x, Y, w, H, KIT_BLACK);
        x += w;
    }
    kit_text(left - 14, Y + 3, "L1", KIT_BLACK);
    kit_text(x + 4, Y + 3, "R1", KIT_BLACK);
}

/* One of the rows: the name's button and those of its choices. */
static void page_row(s32 y, s32 h, const char *name, const char *const *choice, u32 count, u32 now, bool on)
{
    enum { NAME_X = 10, NAME_W = 108, X = 122, W = 133, MARGIN = 7 };
    const u32 ring = on ? KIT_ORANGE : KIT_GREY, mark = on ? KIT_ORANGE : KIT_WHITE;
    const s32 text = y + (h - 13) / 2;
    kit_text_in(NAME_X + 8, NAME_W - 16, text, menu_word(name), on ? KIT_ORANGE : KIT_WHITE);
    kit_button(NAME_X, y, NAME_W, h, ring);
    bool apart = count >= 2 && count <= 3;
    for (u32 k = 0; apart && k < count; ++k) apart = kit_width(menu_word(choice[k])) <= W / (s32)count - 2 * MARGIN + 4;
    if (apart) {
        for (u32 k = 0; k < count; ++k) {
            const s32 from = X + W * (s32)k / (s32)count, to = X + W * (s32)(k + 1) / (s32)count;
            kit_text_in(from + MARGIN, to - from - 2 * MARGIN, text, menu_word(choice[k]), k == now && on ? KIT_ORANGE : KIT_WHITE);
            kit_button(from, y, to - from, h, k == now ? mark : KIT_GREY);
        }
        kit_box(X + 14, y, W - 28, h, KIT_BLACK);
    } else {
        if (on && now > 0) kit_text(X + 9, text, "<", KIT_ORANGE);
        if (on && now + 1 < count) kit_text(X + W - 13, text, ">", KIT_ORANGE);
        kit_text_in(X + 17, W - 34, text, menu_word(choice[now]), on ? KIT_ORANGE : KIT_WHITE);
        kit_button(X, y, W, h, mark);
    }
    kit_box(0, y + h / 2 - 1, 263, 2, KIT_BLACK);
}

/* GAME CONFIG's list, scrolled down by two: up from GRAPHICS and down from EXTRAS
 * is the game's own. Its words are English in every translation. */
static u32 s_entry;                     /* ENGINE_GRAPHICS or ENGINE_EXTRAS */
void o2x_list_open(bool last)
{
    s_entry = last ? ENGINE_EXTRAS : ENGINE_GRAPHICS;
    mem_w8(dialog(), K_ENGINE_PAGE + ENGINE_LIST);
    mem_w8(dialog() + 1, 0);
}
static void list_close(u32 choice)      /* to the game's list as it was: opened, nothing moving */
{
    const u32 d = dialog();
    mem_w8(d, 3); mem_w8(d + 1, 2); mem_w8(d + 6, choice);
    o2_group_set(2, 0x1000);
}
static void list_page(void)
{
    const u32 sc = scene(), repeat = mem_r32(sc + K_REPEAT), pressed = mem_r32(sc + K_PRESSED), held = mem_r32(sc + K_HELD);
    if ((pressed & PAD_BACK) && !(held & 0x5F)) { page_leave(); return; }
    if ((pressed & PAD_OK) && !(held & 0x2F)) { sound_play(SND_OK); sound_play(SND_OPEN); page_to(s_entry); return; }
    if (repeat & PAD_UP) {
        sound_play(SND_MOVE);
        if (s_entry == ENGINE_GRAPHICS) { list_close(3); return; }
        s_entry = ENGINE_GRAPHICS;
    } else if (repeat & PAD_DOWN) {
        sound_play(SND_MOVE);
        if (s_entry == ENGINE_EXTRAS) { list_close(0); return; }
        s_entry = ENGINE_EXTRAS;
    }
    if (!kit_ready(true)) return;
    enum { X = 58, W = 178, FIRST = 100, STEP = 68, HIGH = 51 };
    static const char *const k_entry[4] = { "ADJUST SCREEN", "GAME SETTINGS", "GRAPHICS", "EXTRAS" };
    for (u32 k = 0; k < 4; ++k) {
        const s32 y = FIRST + STEP * (s32)k;
        const bool on = k == 2 + s_entry;
        kit_text(X + 16, y + 19, k_entry[k], on ? KIT_ORANGE : KIT_WHITE);
        kit_button(X, y, W, HIGH, on ? KIT_ORANGE : KIT_GREY);
        kit_box(0, y + 25, 263, 2, KIT_BLACK);
    }
    kit_page(menu_say(k_entry[2 + s_entry]), "GAME CONFIG", held_arrows());
}

/* SAVE in the Mission Simulator: done when it opens; what is left to choose
 * is the way out, by the card's dialog or not. */
static void saved_page(bool opened)
{
    static const char *const k_choice[2] = { "BACK", "PILOT RECORDS TO A CARD" };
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
    if (!kit_ready(true)) return;
    kit_text_in(24, 216, 113, menu_word(s_saved ? "OPTIONS SAVED" : "THE OPTIONS COULD NOT BE SAVED"), s_saved ? KIT_WHITE : KIT_ORANGE);
    kit_text_in(24, 216, 136, menu_word(s_saved ? "NO PILOT OR MISSION SLOT IS USED" : "NO ROOM, OR NOTHING TO WRITE TO"), 0xA0A0A0u);
    kit_button(14, 92, 236, 76, KIT_GREY);
    for (u32 k = 0; k < 2; ++k) {
        const s32 row = 206 + 68 * (s32)k;
        const bool on = k == g_o2x_cursor;
        kit_text_in(70, 154, row + 19, menu_word(k_choice[k]), on ? KIT_ORANGE : KIT_WHITE);
        kit_button(58, row, 178, 51, on ? KIT_ORANGE : KIT_GREY);
        kit_box(0, row + 25, 263, 2, KIT_BLACK);
    }
    kit_page(menu_say(s_saved ? "SAVED" : "NOT SAVED"), menu_word("SAVE"), held_arrows());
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
        page_open();
    }
    if (page == ENGINE_LIST) { list_page(); return; }
    if (page == ENGINE_SAVED) { saved_page(opened); return; }
    if (page == ENGINE_ROUTES) { if (o2x_route_page(opened)) page_leave(); return; }
    if (page == ENGINE_FREE_FLIGHT) { o2x_free_flight_page(opened); return; }
    if (page == ENGINE_BUILDER) { o2x_builder_page(opened); return; }
    if (page == ENGINE_ACES) { o2x_aces_page(opened); return; }
    u8 rows[SETTING_COUNT + 1];
    u32 n = page_rows(s_tab, rows);
    if (g_o2x_cursor >= n) g_o2x_cursor = 0;
    const int happened = page_input(rows, n);
    if (happened == 1) return;
    if (happened == 2) n = page_rows(s_tab, rows);

    if (!kit_ready(true)) return;
    static const char *const k_none[] = { "" };
    enum { FIRST = 114, STEP = 38, ROW = 34 };
    const u32 shown = n < ROWS_SHOWN ? n : ROWS_SHOWN;
    if (g_o2x_cursor < g_o2x_scroll) g_o2x_scroll = g_o2x_cursor;
    if (g_o2x_cursor >= g_o2x_scroll + shown) g_o2x_scroll = g_o2x_cursor + 1 - shown;
    if (g_o2x_scroll + shown > n) g_o2x_scroll = n - shown;
    for (u32 k = 0; k < shown; ++k) {
        const u32 i = g_o2x_scroll + k, id = rows[i];
        const s32 y = FIRST + STEP * (s32)k;
        if (id == ROW_GRAPHICS) {           /* (CUSTOM is no choice, only what it says) */
            const int now = settings_graphics();
            page_row(y, ROW, row_name(id), now == GRAPHICS_CUSTOM ? &k_graphics[GRAPHICS_CUSTOM] : k_graphics, now == GRAPHICS_CUSTOM ? 1 : 2, now == GRAPHICS_CUSTOM ? 0 : (u32)now, i == g_o2x_cursor);
        } else page_row(y, ROW, row_name(id), k_settings[id].labels ? k_settings[id].labels : k_none, k_settings[id].count, (u32)g_setting[id], i == g_o2x_cursor);
    }
    page_tabs();

    if (rows[g_o2x_cursor] == SET_STICK) {  /* the response curve of the value shown, under the arrows */
        enum { X = 268, Y = 300, W = 46, H = 70 };
        const int k = g_setting[SET_STICK];
        for (s32 i = 0; i < W - 4; ++i) {
            const s32 in = i * 4096 / (W - 5);                       /* stick travel 0..100% */
            const s32 past = in <= 410 ? 0 : (in - 410) * 4096 / (3891 - 410);   /* (dead zone 10%, full at 95%) */
            const s32 out = k ? stick_response(k, past > 4096 ? 4096 : past) : (past > 4096 ? 4096 : past);
            kit_box(X + 2 + i, Y + H - 5 - out * (H - 9) / 4096, 1, 3, KIT_ORANGE);
        }
        kit_frame(X, Y, W, H, KIT_GREY);
    } else if (n > shown) {                 /* how far down this is */
        enum { X = 278, Y = 290, H = 80 };
        const s32 thumb = H * (s32)shown / (s32)n;
        kit_box(X, Y + (H - thumb) * (s32)g_o2x_scroll / (s32)(n - shown), 4, thumb, KIT_GREY);
        kit_box(X + 1, Y, 2, H, 0x383838u);
    }
    /* what the two kinds of a high-G turn are is not in their names */
    const char *const said = settings_modern_only(rows[g_o2x_cursor]) && !g_setting[SET_CONTROLS] ? menu_say("MODERN ONLY") : rows[g_o2x_cursor] == SET_HIGH_G && g_setting[SET_HIGH_G]
        ? menu_say(g_setting[SET_HIGH_G] == 1 ? "HIGH-G A" : "HIGH-G B") : menu_pair(row_name(rows[g_o2x_cursor]), row_value(rows[g_o2x_cursor]));
    kit_page(said, menu_word(k_tab[s_tab]), held_arrows());
}
