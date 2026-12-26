/*
 * logic/duo.c - two players: the key 2P on the title's page of files.
 *
 * It is one more in the place that N, S and J share (jailbreak.c), and for every
 * pilot. Behind it is a page as NEW GAME's levels are on, with that one's own
 * parts; it asks what the two want:
 *
 *   new game    a story from its beginning: the level is asked for as after N
 *   load game   a story under way: one of the six files, and a second pilot joins
 *   versus      the Mission Simulator, on the page VERSUS (versus.c)
 *
 * The first player is Nemo, as ever. The second is Ahab.
 *
 * A file does not remember it: whoever loads it alone goes on alone.
 */
#include "logic/duo.h"
#include "logic/versus.h"
#include "logic/duo_art.h"
#include "logic/screen_draw.h"
#include "logic/settings.h"

#define K_STATE   0x800DD9D0u
#define K_SCREENS 0x800DD9DCu
enum { FEATURES = 2412, SIMULATOR = 16 };
enum { SUBSTATE = 76, TIMER = 78, CARD = 90, KEY = 95 };                        /* of the account pages' state */
enum { FILES = 9, LEVELS = 10 };                                               /* its substates */
enum { LAYER_FILES = 9, LAYERS_OF_LEVELS = 0x43E, PROMPT = 1, PROMPT_LEVEL = 11, BACKDROP = 4 };
enum { ART_X = 680, ART_Y = 300, CLUT_X = 672, CLUT_Y = 380, ASK_X = 672, ASK_Y = 384 };     /* beside JAILBREAK's picture, with its colours */
enum { ROWS = 3, NEW_GAME = 0, LOAD_GAME, VERSUS };

static bool s_on, s_versus, s_open, s_loads;
static u32 s_row;

bool duo_on(void) { return s_on || g_setting[SET_SPLIT_SCREEN]; }
bool duo_versus(void) { return s_on && s_versus; }
bool duo_loads(void) { return s_loads; }
const char *duo_name(u32 player) { return player ? "AHAB" : "NEMO"; }

void duo_page(void) { s_on = s_versus = s_open = s_loads = false; }

static void picture(const u8 *dots, u32 row, u32 h, u32 x, u32 at_y)
{
    GUEST_FRAME(f, 0x40);
    const u32 rect = FRAME_AT(f, 0x10), words = (row + 1) / 2, buf = mem_alloc(2 * words * h);
    for (u32 y = 0; y < h; ++y) for (u32 k = 0; k < row; ++k) mem_w8(buf + 2 * words * y + k, dots[row * y + k]);
    mem_w16(rect, x); mem_w16(rect + 2, at_y); mem_w16(rect + 4, words); mem_w16(rect + 6, h);
    psx_load_image(rect, buf);
    heap_set(buf);
}
static void art_load(void)
{
    picture(k_duo[0], sizeof k_duo[0], 60, ART_X, ART_Y);
    picture(k_duo_ask[0], sizeof k_duo_ask[0], DUO_ASK_H, ASK_X, ASK_Y);
    GUEST_FRAME(f, 0x40);
    const u32 rect = FRAME_AT(f, 0x10), buf = mem_alloc(32);
    for (u32 k = 0; k < 16; ++k) mem_w16(buf + 2 * k, k ? 0x8000u | (31 * k / 15) * 0x421u : 0);
    mem_w16(rect, CLUT_X); mem_w16(rect + 2, CLUT_Y); mem_w16(rect + 4, 16); mem_w16(rect + 6, 1);
    psx_load_image(rect, buf);
    heap_set(buf);
}
/* blend 1 adds it, 2 takes it away */
static void art(u32 entry, u32 from, u32 row, u32 x, u32 y, u32 w, u32 h, u32 rgb, u32 blend)
{
    const u32 run = gr_pos(), u = (from & 63) * 4, v = row & 255;
    GsPoly *const q = dr_poly(0x2E000000u | rgb);
    dr_corners(q, x, y, x + w, y + h);
    dr_image(q, u, v, u + w, v + h, dr_clut(CLUT_X, CLUT_Y), dr_page(from, row, 0, blend));
    dr_put(entry, run);
}
static u32 table(void) { return mem_r32(mem_r32(K_SCREENS) + 0x10); }
static bool chosen(void)                /* the page of files shows our key */
{
    return (mem_r32(mem_r32(K_SCREENS) + 0x1C) >> LAYER_FILES & 1u) && mem_r8(mem_r32(K_STATE) + 211) == 1 && mem_r8(mem_r32(K_STATE) + KEY) == DUO_KEY;
}

void duo_draw(void)
{
    static u32 s_beat;
    if (!s_open && !chosen()) { s_beat = 0; return; }
    if ((++s_beat & 63u) == 1u) art_load();     /* (others may have been there) */
    if (s_open) {                       /* over the level's question: ours */
        art(table(), ASK_X, ASK_Y, 92, 105, DUO_ASK_W, DUO_ASK_H, 0x808080u, 1);
        put_box(table(), 0x60000000u, dr_pt(84, 98), dr_pt(156, 32));
        return;
    }
    const u32 entry = table() + 4;
    art(entry, ART_X, ART_Y, 270, 161, 24, 60, 0x7C7C7Cu, 2);
    art(entry, ART_X, ART_Y, 70, 320, 24, 60, 0x383C60u, 1);   /* in the panel, where a file has its number */
    /* the key: as the others are when they are chosen (their commands) */
    const u32 run = gr_pos(), u = (552 & 63) * 4;
    GsPoly *const q = dr_poly(0x2E808080u);
    dr_corners(q, 267, 150, 299, 234);
    dr_image(q, u, 99, u + 32, 183, dr_clut(400, 15), dr_page(552, 99, 0, 2));
    dr_put(entry, run);
    put_box(entry, 0x60C8C8C8u, dr_pt(270, 156), dr_pt(24, 72));
}
/* Over the level's drawing: a panel for what the row means. (Put down after the
 * texts: they lie on it.) */
void duo_box(void)
{
    if (!s_open) return;
    const u32 entry = table() + 4;
    put_box(entry, 0x60D8D098u, dr_pt(130, 322), dr_pt(104, 118));
    put_box(entry, 0x60000000u, dr_pt(127, 318), dr_pt(110, 126));
}

static void say(u32 x, u32 y, const char *text)
{
    GUEST_FRAME(f, 0x40);
    const u32 at = FRAME_AT(f, 0x20);
    for (u32 c = 0; !c || text[c - 1]; ++c) mem_w8(at + c, (u8)text[c]);
    o1_text_origin_set(x, y);
    t1_printf(at, 0, 0, 0);
}
void duo_details(void)
{
    say(106, 280, "two players");
    say(106, 320, "1p"); say(150, 320, "nemo");
    say(106, 340, "2p"); say(150, 340, "ahab");
    say(106, 370, "with a second pad");
}

void duo_choose(void)
{
    s_open = true; s_loads = false; s_row = NEW_GAME;
    sound_play(89);
    /* the page of the levels (o1_account_confirmation_begin) */
    o1_screen_text_select(LAYERS_OF_LEVELS); o1_fade_set(15, 1, 0, 60);
    o1_animation_command(PROMPT, PROMPT_LEVEL); o1_animation_command(BACKDROP, 6);
    o1_marker_set(64, 50, 1, 0);
}
static void to(u32 substate)
{
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + SUBSTATE, substate); mem_w16(state + TIMER, 0);
}

bool duo_runs(void)
{
    static const char *const k_row[ROWS] = { "new game", "load game", "versus" };
    static const char *const k_says[ROWS][4] = {
        { "a story from", "its beginning,", "for nemo and", "ahab" }, { "a story under", "way: ahab joins", "nemo in it", "" }, { "one against one,", "or who shoots", "down more", "" } };
    const u32 scene = mem_r32(G_SCENE), pressed = mem_r32(scene + 300), repeat = mem_r32(scene + 304);
    if (!s_open) {
        if (!s_loads || !(pressed & 32u)) return false;
        duo_choose(); s_row = LOAD_GAME;                /* (back from the files: to the question) */
        return true;
    }
    const s32 card = t1_card_status(mem_r8(mem_r32(K_STATE) + CARD));
    t1_prim_mode(4); o1_text_rgb_set(128, 128, 128); o1_text_style(2);
    for (u32 i = 0; i < ROWS; ++i) say(106, 166 + 52 * i, k_row[i]);
    t1_prim_mode(3);
    for (u32 i = 0; i < 4; ++i) say(138, 340 + 20 * i, k_says[s_row][i]);
    if (repeat & 3u) { s_row = (s_row + ((repeat & 2u) ? 1 : ROWS - 1)) % ROWS; sound_play(61); }
    for (u32 i = 0; i < ROWS; ++i) t1_flag(6 + i, i == s_row ? 0 : 1);
    if (card == 2 || card == 6) { s_open = false; to(FILES); return false; }        /* (it was pulled: the page of files knows what to do) */
    if (pressed & 32u) {
        s_open = false; s_loads = false;
        mem_w8(mem_r32(K_STATE) + KEY, DUO_KEY);
        to(FILES); sound_play(59);
        return true;
    }
    if (!(pressed & 16u)) return true;
    sound_play(89);
    s_open = false;
    s_on = true;
    s_versus = s_row == VERSUS;
    if (s_versus) versus_wait();
    const u32 state = mem_r32(K_STATE);
    if (s_row == NEW_GAME) {                /* as o1_saved_rank_choice after N */
        mem_w32(scene + FEATURES, mem_r32(scene + FEATURES) & ~(u32)SIMULATOR);
        mem_w8(scene + 2397, 6);
        mem_w8(state + KEY, 6);
        to(LEVELS);
    } else if (s_row == LOAD_GAME) {
        s_on = false;                       /* (once a file is chosen) */
        s_loads = true;
        mem_w8(state + KEY, 0);
        to(FILES);
    } else {                                /* as after S */
        mem_w32(scene + FEATURES, mem_r32(scene + FEATURES) | (u32)SIMULATOR);
        mem_w8(scene + 2397, 7);
        mem_w16(state + 12, 6); mem_w16(state + 14, 0);
    }
    return true;
}
/* a file was chosen on the page (account_selectors.c) */
void duo_file(void) { if (s_loads) { s_on = true; s_versus = s_loads = false; } }
