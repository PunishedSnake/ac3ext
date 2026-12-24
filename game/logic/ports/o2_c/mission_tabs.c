/*
 * ports/o2_c/mission_tabs.c - the tabs over the Mission Simulator's list.
 *
 * The original's list is every mission the pilot has completed in one row,
 * four to a page. Here it is one tab for each of the story's paths: UPEO,
 * where everybody begins, the two companies one can go over to, and Ouroboros
 * as seen from either of them (the story leaves General Resource or Neucom
 * for it at different places, and the missions are not the same ones). Left
 * and right, which the original's list has no use for, change the tab; L1 and
 * R1 the page, as before. Tabs without a mission are left out. The two
 * missions no path leads to have one of their own: nobody can have completed
 * them, so they are open to every pilot.
 */
#include "logic/screen_draw.h"
#include "logic/settings.h"
#include "logic/mission_names.h"

#define K_CINEMATIC 0x80112E1Cu

enum { TABS = PATHS, TAB_UNUSED = PATH_UNUSED };
static const struct { const char *name, *from; } k_tab[TABS] = {
    [PATH_UPEO] = { "UPEO", "" }, [PATH_GENERAL] = { "GENERAL RESOURCE", "" }, [PATH_NEUCOM] = { "NEUCOM", "" },
    [PATH_OUROBOROS_GR] = { "OUROBOROS", "FROM GR" }, [PATH_OUROBOROS_NEU] = { "OUROBOROS", "FROM NEUCOM" }, [PATH_UNUSED] = { "UNUSED", "" },
};
static u32 s_tab;

u32 o2x_mission_tab(u32 mission) { return k_missions[mission].path; }
bool o2x_mission_always(u32 mission)
{
    return k_missions[mission].path == PATH_UNUSED || (g_setting[SET_RESEARCH_SIMULATOR] && k_missions[mission].path != PATH_NONE);
}
static u32 missions_in(u32 tab)
{
    o2x_mission_list(tab);
    return mem_r16(mem_r32(K_CINEMATIC) + 0x42);
}
/* the next tab with something in it, either way round (0: the first one) */
static u32 tab_from(u32 tab, s32 by)
{
    for (u32 k = 0; k < TABS; ++k) {
        if (by) tab = (tab + TABS + (u32)by) % TABS;
        if (missions_in(tab)) return tab;
        if (!by) by = 1;
    }
    return tab;
}
u32 o2x_mission_tabs_open(void) { return s_tab = tab_from(PATH_UPEO, 0); }

/* over the difficulties: the two missions' titles there are empty pictures too */
void o2x_mission_title(void)
{
    const u32 state = mem_r32(K_CINEMATIC);
    if (s_tab == TAB_UNUSED) o2x_text(34, 229, mission_title(mem_r8(state + 6 + 4u * mem_r8(state + 5) + mem_r8(state + 4))), O2X_BLACK, 7, 1);
}

/* true when another tab opened: its first page has to be shown */
bool o2x_mission_tabs_step(void)
{
    const u32 repeat = mem_r32(mem_r32(G_SCENE) + 304);
    const s32 by = (repeat & 8) ? 1 : (repeat & 4) ? -1 : 0;
    if (by) {
        s_tab = tab_from(s_tab, by);
        sound_play(61);
    }
    if (s_tab == TAB_UNUSED) {                                     /* (their title pictures are empty) */
        const u32 state = mem_r32(K_CINEMATIC), first = 4u * mem_r8(state + 5), n = mem_r16(state + 0x42);
        for (u32 row = 0; row < 4 && first + row < n; ++row)
            o2x_text(56, 226 + 42 * (s32)row, mission_title(mem_r8(state + 6 + first + row)), O2X_BLACK, 7, 1);
    }
    /* the open tab by name between two arrows: six names have no room in the row */
    const char *name = k_tab[s_tab].name, *from = k_tab[s_tab].from;
    const s32 w = o2x_text_width(name, 7), more = *from ? o2x_text_width(from, 7) + 8 : 0;
    s32 x = 40;
    for (s32 k = 0; k < 5; ++k) o2x_rect(x + k, 203 - k, 1, 2 * k + 1, 0xFFFFFFu);        /* (the font has no such letters) */
    x += 12;
    o2x_text(x, 199, name, 0xF08818u, 7, 1);
    if (more) o2x_text(x + w + 8, 199, from, 0xFFFFFFu, 7, 1);
    x += w + more + 6;
    for (s32 k = 0; k < 5; ++k) o2x_rect(x + k, 199 + k, 1, 9 - 2 * k, 0xFFFFFFu);
    o2x_rect(36, 196, x + 14 - 36, 15, 0x000000u);
    return by != 0;
}
