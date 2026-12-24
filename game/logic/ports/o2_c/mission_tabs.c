/*
 * ports/o2_c/mission_tabs.c - the tabs over the Mission Simulator's list.
 *
 * The original's list is every mission the pilot has completed, four to a
 * page. Left and right, which it has no use for, change the tab. The two
 * missions no path leads to have one of their own: nobody can have completed
 * them, so they are open to every pilot.
 */
#include "logic/screen_draw.h"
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
        s_tab = (s_tab + TABS + (u32)by) % TABS;
        o2x_mission_list(s_tab);
        sound_play(61);
    }
    if (s_tab == TAB_UNUSED) {                                     /* (their title pictures are empty) */
        const u32 state = mem_r32(K_CINEMATIC), first = 4u * mem_r8(state + 5), n = mem_r16(state + 0x42);
        for (u32 row = 0; row < 4 && first + row < n; ++row)
            o2x_text(56, 226 + 42 * (s32)row, mission_title(mem_r8(state + 6 + first + row)), O2X_BLACK, 7, 1);
    }
    s32 x = 44;
    for (u32 t = 0; t < TABS; ++t) {
        const s32 w = o2x_text_width(k_tab[t], 7);
        o2x_text(x, 199, k_tab[t], t == s_tab ? 0xF08818u : 0xFFFFFFu, 7, 1);
        o2x_rect(x - 4, 196, w + 8, 15, t == s_tab ? 0x603008u : 0x000000u);
        x += w + 14;
    }
    return by != 0;
}
