/*
 * ports/o2_c/mission_tabs.c - the tabs over the Mission Simulator's list.
 *
 * The original's list is every mission the pilot has completed, four to a
 * page. Left and right, which it has no use for, change the tab. The two
 * missions no path leads to have one of their own: nobody can have completed
 * them, so they are open to every pilot.
 */
#include "logic/menu_kit.h"
#include "logic/settings.h"
#include "logic/mission_names.h"

#define K_CINEMATIC 0x80112E1Cu

enum { TAB_MISSIONS, TAB_UNUSED, TABS };
static const char *const k_tab[TABS] = { "MISSIONS", "UNUSED" };
static u32 s_tab;

u32 o2x_mission_tab(u32 mission) { return k_missions[mission].path == PATH_UNUSED ? TAB_UNUSED : TAB_MISSIONS; }
bool o2x_mission_always(u32 mission)
{
    return k_missions[mission].path == PATH_UNUSED || (g_setting[SET_RESEARCH_SIMULATOR] && k_missions[mission].path != PATH_NONE);
}
u32 o2x_mission_tabs_open(void) { return s_tab = TAB_MISSIONS; }

/* The titles in the list are pictures, and those of the two missions are
 * empty. Every picture is set in the same letters, seven and a half texels
 * apart: so theirs are put together from the letters of the others' (their
 * texts are in the program, mission_title). row: 0 .. 3 of the list, where
 * the title goes in the texture memory. */
enum { TITLE_X = 960, TITLE_Y = 340, TITLE_WORDS = 64, TITLE_ROWS = 18, TITLE_DATA = 64, LAST_TITLE = 48 };
static u32 letter_at(u32 k) { return 15u * k / 2u; }

void o2x_mission_picture(u32 mission, u32 row)
{
    if (k_missions[mission].path != PATH_UNUSED) return;
    static u16 picture[TITLE_ROWS][TITLE_WORDS] __attribute__((aligned(4)));
    char title[32];
    u32 length = 0;
    for (const char *from = mission_title(mission); *from && length < 31; ++from) title[length++] = *from;
    for (u32 y = 0; y < TITLE_ROWS; ++y) for (u32 w = 0; w < TITLE_WORDS; ++w) picture[y][w] = 0;

    GUEST_FRAME(f, 0x20);
    const u32 rect = FRAME_AT(f, 0x10), buf = mem_alloc(0x1000), pictures = mem_r32(mem_r32(0x80112DC4u) + 0x1D4);
    u32 done = 0;                       /* a bit for each letter that is there */
    /* (first of all one that lies on its texels the same way: at an even place for an even one) */
    for (u32 even = 0; even < 2; ++even) for (u32 other = 1; other <= LAST_TITLE; ++other) {
        if (k_missions[other].path == PATH_UNUSED) continue;
        const char *const has = mission_title(other);
        bool open = false;
        for (u32 k = 0; k < length; ++k) {
            if (title[k] == ' ' || (done >> k & 1u)) continue;
            u32 at = 0;
            while (has[at] && (has[at] != title[k] || (!even && ((at ^ k) & 1u)))) ++at;
            if (!has[at]) continue;
            if (!open) ulz_decode(mem_r32(pictures + 4 * other), buf);
            open = true;
            if (mem_r16(buf + 60) != TITLE_WORDS || mem_r16(buf + 62) != TITLE_ROWS) break;
            for (u32 y = 0; y < TITLE_ROWS; ++y) for (u32 x = 0; x < letter_at(at + 1) - letter_at(at); ++x) {
                const u32 from = letter_at(at) + x, to = letter_at(k) + x;
                const u32 v = mem_r16(buf + TITLE_DATA + 2 * (TITLE_WORDS * y + from / 4)) >> 4 * (from & 3) & 15u;
                picture[y][to / 4] |= (u16)(v << 4 * (to & 3));
            }
            done |= 1u << k;
        }
    }
    for (u32 w = 0; w < sizeof picture / 4; ++w) mem_w32(buf + 4 * w, ((const u32 *)(const void *)picture)[w]);
    mem_w16(rect, TITLE_X); mem_w16(rect + 2, TITLE_Y + TITLE_ROWS * row); mem_w16(rect + 4, TITLE_WORDS); mem_w16(rect + 6, TITLE_ROWS);
    psx_load_image(rect, buf);
    heap_set(buf);
}

/* true when another tab opened: its first page has to be shown */
bool o2x_mission_tabs_step(void)
{
    const u32 repeat = mem_r32(mem_r32(G_SCENE) + 304);
    const s32 by = (repeat & 8) ? 1 : (repeat & 4) ? -1 : 0;
    if (by) {
        s_tab = (s_tab + TABS + (u32)by) % TABS;
        o2x_mission_list(s_tab);
        sound_play(61);
    }
    /* as the list's own rows: a thin black frame, orange over the one that is open */
    if (!kit_ready(false)) return by != 0;
    s32 x = 47;
    for (u32 t = 0; t < TABS; ++t) {
        const s32 w = kit_width(k_tab[t], KIT_SMALL) + 14;
        kit_text(x + 7, 194, k_tab[t], KIT_BLACK, KIT_SMALL);
        if (t == s_tab) kit_box(x + 1, 193, w - 2, 15, 0xB08428u);
        kit_frame(x, 191, w, 19, KIT_BLACK);
        x += w + 5;
    }
    return by != 0;
}
