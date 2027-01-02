/* Clouds are cover, as in Ace Combat 7: what a missile can still do in one (logic/flares.c). */
#include <assert.h>
#include <math.h>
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
static u32 s_cloud;                     /* a bit a weapon: it is in one */
bool enemies_fight(void) { return s_fight; }
bool cloud_cover(u32 pos) { return s_fight && s_cloud >> weapon_number(pos - 28) & 1u; }

/* a missile at the origin that flies along z, after an aircraft so many degrees to the side */
static void missile(u32 i, u32 at, u32 kind, double side)
{
    const u32 w = weapon_at(i);
    memset(ram + (w & 0x1FFFFFu), 0, 164);
    mem_w32(BASE + 5448, mem_r32(BASE + 5448) | 1u << i);
    mem_w32(w + 112, at); mem_w8(w + 5, kind);
    mem_w32(w + 64, 200 << 12);
    mem_w32(slot(at) + 8, (u32)(s32)(3000 * sin(side * M_PI / 180)) << 12); mem_w32(slot(at) + 16, (u32)(s32)(3000 * cos(side * M_PI / 180)) << 12);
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
    s_fight = fight; s_cloud = 0;
}
static bool after(u32 i) { return mem_r32(weapon_at(i) + 112) != 0xFFFFFFFFu; }
static s32 turn(u32 i) { return cloud_turn(weapon_at(i), 40); }
static void ticks(u32 n) { while (n--) flares_decoy(); }

int main(void)
{
    const u32 lead = 0x80000100u;
    /* in a cloud it turns 30% slower, for as long as it is there, and follows all the same */
    scene(true);
    missile(0, 0, 1, 70);
    ticks(60); assert(after(0) && turn(0) == 40);
    s_cloud = 1; ticks(200);
    assert(after(0) && turn(0) == 28 && !flares_lead(weapon_at(0), lead));
    s_cloud = 0; ticks(1); assert(after(0) && turn(0) == 40);
    /* who gets out of its sight there is rid of it, for good; outside that is no help */
    missile(1, 0, 1, 80); ticks(60);
    assert(after(0) && after(1) && mem_r8(BASE + 136) == 2);
    s_cloud = 2; ticks(1);
    assert(after(0) && !after(1) && mem_r8(BASE + 136) == 1 && (mem_r32(BASE) & 1u) && flares_lead(weapon_at(1), lead));
    s_cloud = 1; ticks(1);
    assert(!after(0) && !mem_r8(BASE + 136) && !(mem_r32(BASE) & 1u));      /* (the warning goes by these) */
    s_cloud = 0; ticks(60); assert(!after(0));
    missile(0, 0, 1, 0); assert(after(0) && turn(0) == 40 && !flares_lead(weapon_at(0), lead));     /* (a new one in its place) */
    /* theirs too, and their record says it was a miss; not from the homing laser */
    scene(true);
    missile(2, 5, 1, 100); missile(3, 6, 2, 100); s_cloud = ~0u; ticks(1);
    assert(!after(2) && mem_r32(slot(5) + 84) == 0x8000u && after(3) && turn(3) == 40);
    /* at the ground as well, whose locks are counted in a word of their own; what flies straight is left alone */
    scene(true);
    missile(5, 33, 1, 20); missile(6, 34, 0, 100); missile(7, 0, 3, 100); mem_w32(BASE, 1);
    mem_w32(BASE + 4, 1u << 1 | 1u << 2);
    s_cloud = ~0u; ticks(1);
    assert(after(5) && turn(5) == 28 && !after(6) && mem_r32(BASE + 4) == 1u << 1 && mem_r32(BASE) == 1 && !mem_r8(BASE + 136 + 34));
    assert(after(7) && turn(7) == 40);
    /* pilots as the original has them, or EASY: a cloud is only a picture */
    scene(false);
    missile(0, 0, 1, 120); s_cloud = ~0u; ticks(200);
    assert(after(0) && turn(0) == 40);
    puts("cloud lock ok");
    return 0;
}
