/* When an enemy throws flares: a throw of the dice for an attack, not for a missile (logic/dogfight.c). */
#include <assert.h>
#include <stdio.h>
#include "logic/dogfight.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
int g_setting[SETTING_COUNT];
void ot_watch_write(u32 a, u32 v) { abort(); }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
u32 slot(u32 i) { return mem_r32(mem_r32(G_SLOTS) + 4 * i); }

enum { BASE = 0x80010000u, SLOTS = 0x80018000u, PLANE = 0x80019000u, SCENE = 0x80020000u, INFO = 0x80022000u, FITS = 0x80026000u, KIND = 0x80028000u, BRIEF = 0x80028100u, HIM = 7 };
static u32 s_thrown;
void flares_throw(u32 i) { assert(i == HIM); ++s_thrown; }

static void scene(u32 hard, u32 briefed)
{
    memset(ram, 0, sizeof ram);
    g_setting[SET_ENEMIES] = 1;
    mem_w32(G_WEAPONS, BASE); mem_w32(G_SLOTS, SLOTS); mem_w32(G_SCENE, SCENE); mem_w32(G_AI_INFO, INFO); mem_w32(G_SLOT_RECORDS, FITS);
    mem_w16(SCENE + SC_MISSION, 1); mem_w32(SCENE + 916, hard);
    for (u32 i = 0; i < 64; ++i) mem_w32(SLOTS + 4 * i, PLANE + 256 * i);
    mem_w32(slot(HIM), 0x4080); mem_w16(slot(HIM) + 78, 100);
    mem_w32(G_SLOT_FLAGS + 4 * HIM, 1);
    mem_w32(FITS + 64 * HIM + 20, KIND); mem_w32(FITS + 64 * HIM + 24, BRIEF); mem_w32(FITS + 64 * HIM + 28, 1); mem_w8(BRIEF, briefed);
    enemies_reset();
    s_thrown = 0;
}
/* so many of the player's missiles nearly at him, three ticks apart, and out again */
static void attack(u32 missiles)
{
    for (u32 n = 0; n < missiles; ++n) {
        const u32 w = BASE + 200 + 164 * n;
        mem_w32(w + 112, HIM); mem_w32(w + 108, 0x40); mem_w32(w + 104, 2000);
        mem_w32(BASE + 5448, mem_r32(BASE + 5448) | 1u << n);
        for (u32 k = 0; k < 3; ++k) enemies_tick();
    }
    mem_w32(BASE + 5448, 0);
    for (u32 k = 0; k < 200; ++k) enemies_tick();
}
/* of a thousand aircraft, how many threw theirs against their n-th attack, when none had before */
static u32 share(u32 hard, u32 briefed, u32 missiles, u32 nth, u32 mode)
{
    u32 thrown = 0, asked = 0;
    while (asked < 1000) {
        const u32 random = s_all.random;
        scene(hard, briefed);
        s_all.random = random;
        for (u32 k = 1; k < nth; ++k) { pilot(HIM)->mode = (u8)mode; attack(missiles); }
        if (s_thrown) continue;
        pilot(HIM)->mode = (u8)mode;
        attack(missiles);
        ++asked; thrown += s_thrown;
    }
    return thrown;
}
static bool near(u32 is, u32 wanted) { return is + 45 > wanted && is < wanted + 45; }

int main(void)
{
    u32 got[3];
    for (u32 n = 0; n < 3; ++n) got[n] = share(VERY_HARD, 3, 1, n + 1, CHASE);
    printf("the best pilot, of a thousand: %u, %u, %u\n", got[0], got[1], got[2]);
    assert(near(got[0], 183) && near(got[1], 367) && near(got[2], 550));
    assert(near(share(VERY_HARD, 3, 1, 5, CHASE), 550));                /* (and no more than that) */
    assert(near(share(VERY_HARD, 3, 2, 1, CHASE), 183));                /* two at once: one attack */
    assert(near(share(VERY_HARD, 3, 8, 1, CHASE), 183));
    assert(near(share(NORMAL, 2, 1, 1, CHASE), 100));
    assert(!share(NORMAL, 1, 1, 3, CHASE) && !share(EASY, 3, 1, 3, CHASE));     /* the poorer ones have none */
    assert(!share(VERY_HARD, 3, 1, 3, TURN) && !share(VERY_HARD, 3, 1, 3, FIGURE) && !share(VERY_HARD, 3, 1, 3, SCISSORS));
    puts("enemy flares ok");
    return 0;
}
