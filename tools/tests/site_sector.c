/* Where a gun or a missile site may fire: its sector, or all round (logic/ground.c). */
#include <assert.h>
#include <stdio.h>
#include "logic/ground.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
void ot_watch_write(u32 a, u32 v) { abort(); }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
static bool s_fight;
bool enemies_fight(void) { return s_fight; }

enum { SITE = 0x80010000u, ARMS = 0x80011000u, QUARTER = 4096, DEGREES_10 = 455 };
/* of 72 directions round it, how many it fires in */
static u32 round_it(s32 pitch)
{
    u32 n = 0;
    for (u32 k = 0; k < 72; ++k) {
        mem_w16(SITE + 124, (u32)pitch); mem_w16(SITE + 126, (k * 16384 / 72 + 5) & 0x3FFF);
        n += aim_within(SITE, ARMS);
    }
    return n;
}
static void site(u32 side, s32 low, s32 high, s32 left, s32 right)
{
    mem_w32(SITE, 0x4000 | side);
    mem_w16(ARMS + 8, (u32)low); mem_w16(ARMS + 10, (u32)high); mem_w16(ARMS + 12, (u32)left); mem_w16(ARMS + 14, (u32)right);
}

int main(void)
{
    enum { HIS = 0x80, OURS = 0x40 };
    for (s_fight = false;; s_fight = true) {
        site(HIS, DEGREES_10, 3640, 3 * QUARTER, 5 * QUARTER);          /* half of the circle, across north */
        assert(round_it(1000) == (s_fight ? 72 : 36));
        assert(round_it(4000) == (s_fight ? 72 : 0));                   /* nearly above */
        assert(round_it(200) == 0);                                     /* under it: low is still safe */
        site(OURS, DEGREES_10, 3640, 3 * QUARTER, 5 * QUARTER);
        assert(round_it(1000) == 36 && round_it(4000) == 0);
        site(HIS, -2048, 2048, 2048, 6144);                             /* on an airship's side; its belly */
        assert(round_it(0) == 18 && round_it(3000) == 0);
        site(HIS, -4096, 0, 0, 4 * QUARTER);
        assert(round_it(-3000) == 72 && round_it(1000) == 0);
        if (s_fight) break;
    }
    puts("site sectors ok");
    return 0;
}
