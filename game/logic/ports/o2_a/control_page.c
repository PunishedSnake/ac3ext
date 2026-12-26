/*
 * ports/o2_a/control_page.c - MODERN on the game's own Key Config page.
 *
 * The page's first row, CONTROL, has EASY (turns bank by themselves) and
 * NORMAL. MODERN is a third choice there: NORMAL's flying with the buttons
 * where the later games have them (main_loop.c, input_map). It is no part of
 * the game's record for the controller: it lies in AC3EXT.CFG (SET_CONTROLS),
 * and the page's OK keeps it with the rest. It needs the DualShock's sticks,
 * so other controllers do not have it.
 */
#include "logic/menu_kit.h"
#include "logic/menu_words.h"

#define K_DIALOG 0x80112DDCu

static bool s_modern;                   /* as the page has it, until OK */

void o2x_control_open(void) { s_modern = g_setting[SET_CONTROLS] != 0; }

/* left (-1) or right (1) on the row; what the game's own two become comes
 * back: 0 EASY, 1 NORMAL */
u32 o2x_control_step(u32 now, s32 by, bool analog)
{
    const s32 count = analog ? 3 : 2, at = s_modern && analog ? 2 : (s32)now;
    const s32 next = (at + by + count) % count;
    if (analog) s_modern = next == 2;
    return next ? 1u : 0u;
}
bool o2x_control_modern(bool analog) { return s_modern && analog; }

void o2x_control_keep(void)
{
    settings_set(SET_CONTROLS, s_modern);
    settings_commit();
}

/* ---- the pictures: the page's own, where they lie in the texture memory ---- */

/* a cell of the row, two black lines and twenty of its colour, with the page's round ends */
static void cell(s32 x, s32 y, s32 w, bool on, bool focus)
{
    static const KitPiece k_end[3][2] = {
        { { 4 * 796, 256, 8, 24, 416, 41 }, { 4 * 798, 256, 8, 24, 416, 41 } },         /* another one's: grey */
        { { 4 * 768, 306, 8, 24, 416, 40 }, { 4 * 770, 306, 8, 24, 416, 40 } },         /* the one chosen: white */
        { { 4 * 790, 256, 8, 24, 416, 43 }, { 4 * 788, 256, 8, 24, 416, 43 } },         /* and in the row one is in: orange */
    };
    static const u32 k_rgb[3] = { 0xA8A8A8u, 0xF8F8E8u, 0xF07800u };
    static const KitPiece k_line[2] = { { 4 * 794, 256, 8, 24, 416, 42 }, { 4 * 792, 256, 8, 24, 416, 42 } };
    const u32 look = !on ? 0 : focus ? 2 : 1;
    kit_piece(&k_line[0], x, y, 8, 24, KIT_WHITE, KIT_SUBTRACT);
    kit_piece(&k_line[1], x + w - 8, y, 8, 24, KIT_WHITE, KIT_SUBTRACT);
    kit_piece(&k_end[look][0], x, y, 8, 24, KIT_WHITE, KIT_SOLID);
    kit_piece(&k_end[look][1], x + w - 8, y, 8, 24, KIT_WHITE, KIT_SOLID);
    kit_box(x + 8, y + 2, w - 16, 20, k_rgb[look]);
    kit_box(x + 8, y, w - 16, 24, KIT_BLACK);
}
/* The page has no picture of the word: its letters are those of MEDIUM and
 * NORMAL. A translation that drew the page anew has others there: then it and
 * the notes are written with the port's letters. */
static void modern(s32 x, s32 y, s32 w)
{
    if (!menu_english_art()) {
        const char *const word = menu_word("MODERN");
        const s32 wide = kit_face_width(FACE_LABEL, word);
        if (kit_ready(false)) kit_face(FACE_LABEL, x - 3 + AC3_MAX(0, (w - wide) / 2), y + 8, w, word, KIT_BLACK);
        return;
    }
    enum { MEDIUM_X = 4 * 910, MEDIUM_Y = 394, NORMAL_X = 4 * 904, NORMAL_Y = 273 };
    static const KitPiece k_letter[6] = {
        { MEDIUM_X + 1, MEDIUM_Y, 6, 17, 400, 47 }, { NORMAL_X + 7, NORMAL_Y, 4, 17, 400, 47 }, { MEDIUM_X + 13, MEDIUM_Y, 4, 17, 400, 47 },
        { MEDIUM_X + 8, MEDIUM_Y, 4, 17, 400, 47 }, { NORMAL_X + 12, NORMAL_Y, 5, 17, 400, 47 }, { NORMAL_X + 1, NORMAL_Y, 5, 17, 400, 47 },
    };
    for (u32 k = 0; k < AC3_COUNT(k_letter); ++k) {
        kit_piece(&k_letter[k], x, y, k_letter[k].w, 17, 0xC8C8C8u, KIT_SUBTRACT);
        x += k_letter[k].w + 1;
    }
}

/* What a button does, as the page's own notes have it: its sign, a dash and
 * the word, on black, with a line to it. */
#define NOTE(x, y, w) { 4 * (x), y, 4 * (w), 17, 416, 21 }
static void note(s32 x, s32 y, const KitPiece *sign, const KitPiece *word, const char *written)
{
    static const KitPiece k_dash = NOTE(934, 256, 1);
    static const u8 k_in[5] = { 4, 2, 1, 1, 0 };
    enum { HIGH = 21 };
    const s32 wide = written ? kit_face_width(FACE_LABEL, written) + 8 : 4 + sign->w + 4 + word->w + 4;
    if (written) kit_face(FACE_LABEL, x + 4, y + 10, 200, written, KIT_WHITE);
    else {
        kit_piece(sign, x + 4, y + 2, sign->w, 17, KIT_WHITE, KIT_SOLID);
        kit_piece(&k_dash, x + 4 + sign->w, y + 2, 4, 17, KIT_WHITE, KIT_SOLID);
        kit_piece(word, x + 8 + sign->w, y + 2, word->w, 17, KIT_WHITE, KIT_SOLID);
    }
    for (s32 k = 0; k < 5; ++k) {
        kit_box(x + k_in[k], y + k, wide - 2 * k_in[k], 1, KIT_BLACK);
        kit_box(x + k_in[k], y + HIGH - 1 - k, wide - 2 * k_in[k], 1, KIT_BLACK);
    }
    kit_box(x, y + 5, wide, HIGH - 10, KIT_BLACK);
}
static s32 note_width(const KitPiece *sign, const KitPiece *word, const char *written) { return written ? kit_face_width(FACE_LABEL, written) + 8 : 12 + sign->w + word->w; }

/* The choice itself, and while it is on, what the buttons do. */
void o2x_control_draw(bool analog, bool focus)
{
    static u32 s_shown;                 /* pictures since it was chosen */
    enum { X = 207, Y = 68, W = 47 };
    const bool on = s_modern && analog;
    modern(X + 7, Y + 3, W - 8);
    cell(X, Y, W, on, focus);
    if (!on) { s_shown = 0; return; }

    static const KitPiece k_word[] = {
        NOTE(919, 375, 12), NOTE(953, 341, 7), NOTE(896, 394, 9), NOTE(896, 341, 7), NOTE(918, 358, 11), NOTE(931, 375, 11), NOTE(911, 341, 8), NOTE(903, 341, 5),
    }, k_sign[] = {
        NOTE(909, 256, 3), NOTE(956, 256, 2), NOTE(938, 256, 3), NOTE(935, 256, 3), NOTE(923, 256, 3), NOTE(914, 256, 3), NOTE(931, 256, 3), NOTE(926, 256, 2),
    };
    /* the button in the page's picture of the controller, and the note's top line */
    static const struct { s16 x, y, top; } k_at[] = {
        { 100, 210, 200 }, { 100, 234, 224 }, { 222, 210, 200 }, { 222, 234, 224 }, { 196, 311, 250 }, { 220, 289, 279 }, { 236, 320, 310 }, { 220, 350, 340 },
    };
    static const char *const k_written[] = { "L2-DECELERA", "L1-IMBARDATA SX", "R2-ACCELERA", "R1-IMBARDATA DX", "ZOOM RADAR", "BERSAGLIO", "MISSILE", "CANNONE" };
    const bool own = !menu_english_art();
    if (own && !kit_ready(false)) return;
    for (u32 k = 0; k < AC3_COUNT(k_at); ++k) {
        const bool left = k < 2;
        const char *const written = own ? k_written[k] : NULL;
        const s32 wide = note_width(&k_sign[k], &k_word[k], written), x = left ? 4 : 316 - wide, line = k_at[k].top + 10;
        note(x, k_at[k].top, &k_sign[k], &k_word[k], written);
        if (left) kit_box(x + wide, line, k_at[k].x - x - wide, 2, KIT_BLACK);
        else kit_box(k_at[k].x, line, x - k_at[k].x, 2, KIT_BLACK);
        if (k_at[k].y > line + 2) kit_box(k_at[k].x, line, 1, k_at[k].y - line, KIT_BLACK);
    }

    /* the rest one after another in the box below, over the game's own line */
    static const char *const k_high_g[] = { "", "MODERN HIGH-G A", "MODERN HIGH-G B" };
    const char *const k_more[] = {
        "MODERN BUTTONS", k_high_g[g_setting[SET_HIGH_G]], "MODERN AUTOPILOT", "MODERN WEAPON", g_setting[SET_FLARES] ? "MODERN FLARES" : "", "MODERN VIEW", "MODERN LOOK", "MODERN BACK", "MODERN WINGMEN", "MODERN FOLLOW", "MODERN TARGET", "MODERN MAP",
    };
    enum { EACH = 165 };                                    /* five and a half seconds: time to read it and to find the button */
    if (kit_ready(false)) {
        if (!k_more[s_shown / EACH % AC3_COUNT(k_more)][0]) s_shown += EACH;               /* (HIGH-G is off) */
        kit_say(40, 391, 240, menu_say(k_more[s_shown++ / EACH % AC3_COUNT(k_more)]), KIT_BLACK);
        kit_box(32, 378, 253, 26, KIT_CREAM);
    }
}
