/*
 * logic/jailbreak.c - JAILBREAK, the story again without its limits.
 *
 * Who has seen all five endings is given the Mission Simulator, and there the
 * original ends. From then on NEW GAME has a fourth level under easy, normal
 * and hard. The game's code has always had it: its record of a pilot keeps
 * times and ranks for four levels, enemies ask whether it is the third or the
 * fourth, and no screen let anybody choose it. On it an enemy that has been
 * hit goes on with what it was at in place of breaking off, its best pilots
 * fire the best missile, and everything that is so on hard is so here.
 *
 * What makes it a new game plus: such a pilot's hangar is the simulator's
 * (free_hangar.c), every aircraft in every version of it, from the first
 * mission on. The pilot is an ordinary one otherwise, with a name, a slot, the
 * choices of the story and its endings; the level is in its save as any other,
 * and that is all there is to tell it by.
 */
#include "logic/port.h"
#include "logic/settings.h"

enum { LEVEL = 916, JAILBREAK = 3 };

bool jailbroken(void) { return mem_r32(mem_r32(G_SCENE) + LEVEL) == JAILBREAK; }

/* the simulator is there (o2_load.c): from now on, for every pilot to come */
void jailbreak_found(void)
{
    if (g_setting[SET_JAILBREAK] || !g_settings_menu) return;
    settings_set(SET_JAILBREAK, 1);
    settings_commit();
}
/* how many levels a new pilot may choose from */
s32 levels(void) { return g_setting[SET_JAILBREAK] ? 4 : 3; }
/* the game's pictures of the level's name are three */
u32 level_shown(u32 level) { return AC3_MIN(level, 2u); }

/* The level's page has three rows. With the fourth chosen they stand for the
 * second to the fourth. words: the guest's three names, 8 bytes each. */
u32 level_row(u32 words, u32 row, s32 chosen, u32 at)
{
    static const char k_name[] = "jailbreak";
    if (chosen < JAILBREAK) return words + 8 * row;
    if (row < 2) return words + 8 * (row + 1);
    for (u32 k = 0; k < sizeof k_name; ++k) mem_w8(at + k, (u8)k_name[k]);
    return at;
}
