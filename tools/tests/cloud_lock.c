/* A cloud hides an aircraft from the missiles that are after it (logic/flares.c). */
#include <assert.h>
#include <stdio.h>
#include "logic/flares.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
int g_setting[SETTING_COUNT];
void ot_watch_write(u32 a, u32 v) { abort(); }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
u32 slot(u32 i) { return mem_r32(mem_r32(G_SLOTS) + 4 * i); }

enum { BASE = 0x80010000u, SLOTS = 0x80018000u, PLANE = 0x80019000u };
static bool s_fight;
static u32 s_hidden;                    /* a bit an aircraft: it is in a cloud */
bool enemies_fight(void) { return s_fight; }
float clouds_about(u32 pos) { return s_hidden >> (pos - 8 - PLANE) / 256 & 1u ? 1.0f : 0.0f; }

static void missile(u32 i, u32 at, u32 kind)
{
    const u32 w = weapon_at(i);
    mem_w32(BASE + 5448, mem_r32(BASE + 5448) | 1u << i);
    mem_w32(w + 112, at); mem_w8(w + 4, 0); mem_w8(w + 5, kind);
    mem_w8(BASE + 136 + at, mem_r8(BASE + 136 + at) + 1);
    mem_w32(BASE, mem_r32(BASE) | 1u << at);
    flares_launched(w);
}
static void scene(bool fight)
{
    memset(ram, 0, sizeof ram);
    mem_w32(G_WEAPONS, BASE); mem_w32(G_SLOTS, SLOTS);
    for (u32 i = 0; i < 64; ++i) mem_w32(SLOTS + 4 * i, PLANE + 256 * i);
    flares_reset();
    s_fight = fight; s_hidden = 0;
    missile(0, 0, 1); missile(1, 0, 1); missile(2, 5, 1); missile(3, 6, 2); missile(4, 7, 1);
}
static bool after(u32 i) { return mem_r32(weapon_at(i) + 112) != 0xFFFFFFFFu; }
static void ticks(u32 n) { while (n--) flares_decoy(); }

int main(void)
{
    const u32 lead = 0x80000100u;
    scene(true);
    s_hidden = 1u << 0;
    ticks(LOST - 1);
    assert(after(0) && after(1) && !flares_lead(weapon_at(0), lead));
    s_hidden = 0; ticks(1);             /* (out again in time: it begins anew) */
    s_hidden = 1u << 0; ticks(LOST - 1);
    assert(after(0) && after(1));
    ticks(1);
    assert(!after(0) && !after(1) && after(2) && after(3) && after(4));
    assert(!mem_r8(BASE + 136) && !(mem_r32(BASE) & 1u) && mem_r32(BASE) == (1u << 5 | 1u << 6 | 1u << 7));     /* (the warning goes by these) */
    assert(flares_lead(weapon_at(0), lead));                            /* (straight on, and not at him again) */
    s_hidden = 0; ticks(60);
    assert(!after(0) && !mem_r8(BASE + 136));
    /* theirs too, and their record says it was a miss; not from the homing laser */
    s_hidden = 1u << 5 | 1u << 6; ticks(LOST);
    assert(!after(2) && after(3) && after(4) && mem_r32(slot(5) + 84) == 0x8000u && !mem_r32(slot(7) + 84));
    /* a new one in the place of a lost one is none */
    missile(0, 0, 1);
    assert(after(0) && !flares_lead(weapon_at(0), lead));
    ticks(60);
    assert(after(0));
    /* pilots as the original has them, or EASY: a cloud is only a picture */
    scene(false);
    s_hidden = ~0u; ticks(200);
    for (u32 i = 0; i < 5; ++i) assert(after(i));
    puts("cloud lock ok");
    return 0;
}
