/*
 * logic/jailbreak.c - JAILBREAK, the story again without its limits.
 *
 * Who has seen all five endings is given the Mission Simulator: a key S after
 * the six files on his page of the title, and N, a new story, in the same place.
 * There the original ends. J comes after them, for the same pilots by the same
 * test (o1_mission_feature_complete). It begins a new story as N does, but
 * asks for no level: it is on the fourth, which the game's code has always had
 * and calls "very hard", and which no screen of the original's lets anybody
 * choose (the simulator's does here: ports/o2_c/cinematic_textures.c).
 * Its record of a pilot keeps times and ranks for four levels, and enemies ask
 * whether it is the third or the fourth. On it one that has been hit goes on
 * with what it was at in place of breaking off, its best pilots fire the best
 * missile, and everything that is so on hard is so here.
 *
 * What makes it a new game plus: such a pilot's hangar is the simulator's
 * (free_hangar.c), every aircraft in every version of it, from the first
 * mission on. The story is an ordinary one otherwise, with a file, its choices
 * and its endings; the level is in the file as any other, and that is all
 * there is to tell it by.
 *
 * The page shows S in its last place, and N there while that is chosen. J is a
 * third one in it, after N.
 */
#include "logic/screen_draw.h"
#include "logic/jailbreak_art.h"

#define K_STATE   0x800DD9D0u
#define K_SCREENS 0x800DD9DCu
enum { LEVEL = 916, VERY_HARD = 3, FEATURES = 2412, SIMULATOR = 16 };
enum { SUBSTATE = 76, TIMER = 78, KEY = 95 };                                   /* of the account pages' state */
enum { SLOTS_PAGE = 9 };
enum { ART_X = 672, ART_Y = 300, ART_CLUT = 380 };                              /* its picture: in the page the title leaves empty (menu_kit.c has it later) */
enum { IN = 24, FULL = 38, STANDS = 82, DARK = 96 };                            /* the static comes, is all there is and goes; the page stands, and gets dark */

static u32 s_clock;                     /* pictures since it was chosen, or 0 */
static bool s_gone;                     /* off to the story: dark until the title is */

/* (the simulator has the level too, and its own rules for who may fly what) */
bool jailbroken(void) { return mem_r32(mem_r32(G_SCENE) + LEVEL) == VERY_HARD && !(mem_r32(mem_r32(G_SCENE) + FEATURES) & SIMULATOR); }
/* the game's pictures of the level's name are three on most pages */
u32 level_shown(u32 level) { return AC3_MIN(level, 2u); }

static bool there(void)
{
    return (mem_r32(mem_r32(K_SCREENS) + 0x1C) >> SLOTS_PAGE & 1u) && (mem_r32(mem_r32(G_SCENE) + FEATURES) & SIMULATOR) && mem_r8(mem_r32(K_STATE) + 211) == 1;
}

static void art_load(void)
{
    GUEST_FRAME(f, 0x40);
    const u32 rect = FRAME_AT(f, 0x10), words = (sizeof k_jail[0] + 1) / 2, buf = mem_alloc(2 * words * JAIL_H);
    for (u32 y = 0; y < JAIL_H; ++y) for (u32 x = 0; x < sizeof k_jail[0]; ++x) mem_w8(buf + 2 * words * y + x, k_jail[y][x]);
    mem_w16(rect, ART_X); mem_w16(rect + 2, ART_Y); mem_w16(rect + 4, words); mem_w16(rect + 6, JAIL_H);
    psx_load_image(rect, buf);
    for (u32 k = 0; k < 16; ++k) mem_w16(buf + 2 * k, k ? 0x8000u | (31 * k / 15) * 0x421u : 0);
    mem_w16(rect + 2, ART_CLUT); mem_w16(rect + 4, 16); mem_w16(rect + 6, 1);
    psx_load_image(rect, buf);
    heap_set(buf);
}
/* blend 1 adds it, 2 takes it away */
static void art(u32 entry, u32 x, u32 y, u32 rgb, u32 blend)
{
    const u32 run = gr_pos(), u = (ART_X & 63) * 4, v = ART_Y & 255;
    GsPoly *const q = dr_poly(0x2E000000u | rgb);
    dr_corners(q, x, y, x + JAIL_W, y + JAIL_H);
    dr_image(q, u, v, u + JAIL_W, v + JAIL_H, dr_clut(ART_X, ART_CLUT), dr_page(ART_X, ART_Y, 0, blend));
    dr_put(entry, run);
}

/* Before the page's own commands: what is put down first lies on top. */
void jailbreak_draw(void)
{
    const u32 table = mem_r32(mem_r32(K_SCREENS) + 0x10), entry = table + 4;
    if (s_clock) {
        const s32 much = s_clock <= IN ? (s32)(s_clock * 16 / IN) : s_clock <= FULL ? 16 : AC3_MAX(16 - (s32)((s_clock - FULL) * 16 / IN), 0);
        noise_dissolve(table, 0, dr_pt(320, 480), much);
    }
    if (s_gone || s_clock > STANDS) {
        const u32 run = gr_pos();
        dr_state(0xE1000240u);
        dr_rect(0x62000000u | dr_grey(s_gone ? 255 : (s_clock - STANDS) * 255 / (DARK - STANDS)), 0, dr_pt(320, 480));
        dr_state(0xE1000220u);
        dr_put(table, run);
    }
    if (!there() || mem_r8(mem_r32(K_STATE) + KEY) != JAILBREAK_KEY) return;
    static u32 s_beat;
    if ((++s_beat & 63u) == 1u) art_load();     /* (others may have been there) */
    art(entry, 270, 161, 0x7C7C7Cu, 2);
    art(entry, 70, 320, 0x383C60u, 1);          /* in the panel, where a file has its number */
    /* the key: as the others are when they are chosen (their commands) */
    const u32 run = gr_pos(), u = (552 & 63) * 4;
    GsPoly *const q = dr_poly(0x2E808080u);
    dr_corners(q, 267, 150, 299, 234);
    dr_image(q, u, 99, u + 32, 183, dr_clut(400, 15), dr_page(552, 99, 0, 2));
    dr_put(entry, run);
    const u32 rest = s_beat % 50u;              /* something is loose in it */
    if (rest < 6 && !s_clock) noise_over(entry, dr_pt(270, 156), dr_pt(24, 72), rest < 3 ? 0xA00 : 0x500);
    put_box(entry, 0x60C8C8C8u, dr_pt(270, 156), dr_pt(24, 72));
}

/* What the panel says of it (o1_profile_details). */
void jailbreak_details(void)
{
    static const struct { u8 x; s16 y; const char *text; } k_line[] = { { 106, 280, "jailbreak" }, { 106, 320, "level" }, { 150, 320, "very hard" }, { 106, 340, "hangar" }, { 150, 340, "all aircraft" } };
    GUEST_FRAME(f, 0x40);
    const u32 at = FRAME_AT(f, 0x20);
    for (u32 k = 0; k < AC3_COUNT(k_line); ++k) {
        const char *t = k_line[k].text;
        for (u32 c = 0; !c || t[c - 1]; ++c) mem_w8(at + c, (u8)t[c]);
        o1_text_origin_set(k_line[k].x, k_line[k].y);
        t1_printf(at, 0, 0, 0);
    }
}

void jailbreak_choose(void) { s_clock = 1; sound_play(89); }
void jailbreak_page(void) { s_clock = 0; s_gone = false; }                      /* the title is there again */

/* true: it was chosen, and the page has nothing else to do. At its end the
 * story begins, as after N and its level (o1_new_pilot_difficulty). */
bool jailbreak_runs(void)
{
    if (!s_clock) return false;
    o1_profile_details(mem_r8(mem_r32(K_STATE) + 93), JAILBREAK_KEY);
    if (++s_clock <= DARK) return true;
    s_clock = 0;
    s_gone = true;
    const u32 scene = mem_r32(G_SCENE), state = mem_r32(K_STATE);
    mem_w32(scene + LEVEL, VERY_HARD);
    for (u32 i = 0; i < 60; ++i) {
        mem_w8(scene + 3340 + i, 0);
        mem_w16(scene + 2980 + 2 * i, 0xD2F0);
        mem_w32(scene + 3660 + 4 * i, 0); mem_w32(scene + 3900 + 4 * i, 0);
    }
    mem_w32(scene + FEATURES, mem_r32(scene + FEATURES) & ~(u32)SIMULATOR);
    mem_w16(scene + 2388, 2); mem_w16(scene + 908, 1);
    mem_w8(scene + 2397, 6);            /* (a new file) */
    mem_w8(state + KEY, 6);
    mem_w16(state + SUBSTATE, 11); mem_w16(state + TIMER, 0);
    return true;
}
