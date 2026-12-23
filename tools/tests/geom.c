/* geom.c - the game's geometry (game/logic/geom.h, game/platform/geom.c)
 * against the PS1's coprocessor: random matrices, vectors and colours, small
 * and huge, every result and what went past its range.
 *   gcc -std=gnu11 -O2 -w -Igame -Igame/include tools/tests/geom.c -lm && ./a.out */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "ps1_gte.h"
#undef D
#undef C
#include "../../game/platform/geom.c"
u8 g_ram[0x200000], g_scratch[1024], *g_mem_ram = g_ram, *g_mem_scratch = g_scratch;
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
s32 g_view_squeeze = 0x10000, g_haze_shift;
static u32 s_rnd = 1;
static u32 rnd(void) { s_rnd = s_rnd * 1664525u + 1013904223u; return s_rnd ^ s_rnd >> 15; }
static u32 some(void) { const u32 v = rnd(); switch (rnd() >> 7 & 3) { case 0: return v; case 1: return (u32)((s32)v >> 20); case 2: return (u32)((s32)v >> 24) * 0x10001u; default: return v & 0x0FFF0FFFu; } }
#define D(i) g_gte_file[i]
#define C(i) g_gte_file[32 + (i)]
static V3 v0(int k) { return v3((s16)D(2 * k), (s32)D(2 * k) >> 16, (s16)D(2 * k + 1)); }
static V3 ir(void) { return v3((s16)D(9), (s16)D(10), (s16)D(11)); }
static void same(const char *what, s32 a, s32 b) { if (a != b) { printf("%s: %08X, the PS1's %08X\n", what, a, b); exit(1); } }
static void same3(const char *what, V3 v, u32 at) { same(what, v.x, (s32)D(at)); same(what, v.y, (s32)D(at + 1)); same(what, v.z, (s32)D(at + 2)); }
static void spot(const char *what, const Spot *p, u32 past, u32 xy, u32 z)     /* past: of three, the last one's */
{
    same(what, (s32)p->xy, (s32)xy); same(what, p->z, (s32)z);
    if (!(past & (PAST_SCREEN_X | PAST_SCREEN_Y | PAST_HIGH | PAST_LOW))) { same(what, p->ex >> 12, (s16)xy); same(what, p->ey >> 12, (s32)xy >> 16); }
}
int main(void)
{
    for (int t = 0; t < 400000; ++t) {
        for (int i = 0; i < 31; ++i) C(i) = some();
        for (int i = 0; i < 28; ++i) D(i) = some();
        for (int i = 5; i < 8; ++i) if (t & 1) C(i) = (u32)((s32)rnd() >> 14);
        if (t & 2) { C(24) = 160 << 16; C(25) = 120 << 16; C(26) = 200 + (rnd() & 255); C(27) = (u32)-4194; C(28) = 0x1400000; }
        g_view_squeeze = t & 4 ? 0xC000 : 0x10000; g_haze_shift = t & 8 ? 2 : 0;
        u32 keep[32]; memcpy(keep, g_gte_file, sizeof keep);
        memcpy(&geom, &C(0), sizeof geom);
        #define BACK() memcpy(g_gte_file, keep, sizeof keep)
        Spot p[3];
        geom_project(p, v0(0)); gte_op_slow(0x180001);
        spot("projection", p, p->past, D(14), D(19)); same("its haze", p->fog, (s16)D(8)); same("past", (s32)p->past, (s32)C(31)); same3("in view", p->view, 25); BACK();
        const V3 three[3] = { v0(0), v0(1), v0(2) };
        geom_project3(p, three); gte_op_slow(0x280030);
        for (int k = 0; k < 3; ++k) spot("three", p + k, p[2].past, D(12 + k), D(17 + k));
        same("their haze", p[2].fog, (s16)D(8)); same("past, three", (s32)p[2].past, (s32)C(31)); same3("in view, three", p[2].view, 25); BACK();
        same("area", screen_area(D(12), D(13), D(14)), (gte_op_slow(0x1400006), (s32)D(24))); BACK();
        V3 a = in_view(v0(0)); gte_op_slow(0x486012); same3("turned", a, 25); same3("turned, short", v3_short(a), 9); BACK();
        a = seen_at(v0(0)); gte_op_slow(0x480012); same3("turned and moved", a, 25); BACK();
        a = in_view(ir()); gte_op_slow(0x49E012); same3("turned IR", a, 25); BACK();
        a = turned_whole(geom.rot, ir()); gte_op_slow(0x41E012); same3("turned, whole", a, 25); BACK();
        a = v3_scale(ir(), (s16)D(8)); gte_op_slow(0x198003D); same3("scaled", a, 25); same3("scaled, short", v3_short(a), 9); BACK();
        a = v3_times(ir(), (s16)D(8)); gte_op_slow(0x190003D); same3("times", a, 25); BACK();
        same("hazed", (s32)hazed(D(6), (s16)D(8)), (gte_op_slow(0x780010), (s32)D(22))); BACK();
        a = v3_faded(ir(), (s16)D(8)); { const u32 c = rgb_of(v3(faded((s16)D(9), geom.far[0], (s16)D(8)), faded((s16)D(10), geom.far[1], (s16)D(8)), faded((s16)D(11), geom.far[2], (s16)D(8))), D(6));
            gte_op_slow(0x980011); same3("faded", a, 9); same("faded to a colour", (s32)c, (s32)D(22)); } BACK();
        same("order 3", order_of((s16)geom.zsf3, (s32)(D(17) + D(18) + D(19))), (gte_op_slow(0x158002D), (s32)D(7))); BACK();
        same("order 4", order_of((s16)geom.zsf4, (s32)(D(16) + D(17) + D(18) + D(19))), (gte_op_slow(0x168002E), (s32)D(7))); BACK();
        same("lit", (s32)lit(D(6), v0(0)), (gte_op_slow(0x108041B), (s32)D(22))); BACK();
        D(30) = some(); same("sign bits", sign_bits(D(30)), (s32)gte_sign_bits(D(30)));
    }
    puts("geometry: 400000 rounds, the same as the PS1's");
    return 0;
}
