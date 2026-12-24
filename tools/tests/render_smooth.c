/* render_smooth.c - logic/smooth.c (FRAME RATE 60), the poses half-way between
 * two ticks, on a small made-up flight:
 *
 *   gcc -std=gnu11 -O2 -ffunction-sections -fdata-sections -Igame -Igame/include tools/tests/render_smooth.c \
 *       game/core/mem.c -Wl,--gc-sections -lm -o /tmp/render_smooth && /tmp/render_smooth
 *
 * With a real flight's RAM: flight_compare.py --between. */
#undef NDEBUG
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "logic/smooth.c"
static u32 s_looked;                    /* the replay's camera was asked for this part (of eight) */
void replay_player_look(u32 v, float part) { s_looked = v == mem_r32(mem_r32(G_WORLD) + 40) ? (u32)(part * 8 + 0.5f) : 0; }

u32 g_map_generation = 1;
int g_tail_drew, g_ot_watch;
int g_setting[SETTING_COUNT];
struct ac3_state g_ac3;
Geom geom;
static int room = 1;
int display_room_between(void) { return room; }
u8 *g_mem_ram, *g_mem_scratch;
static u8 ram[MEM_RAM_SIZE + 64], before[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
void ot_watch_write(uint32_t a, uint32_t v) { (void)a; (void)v; abort(); }
u32 mem_slow_read(u32 a, u32 n) { (void)a; (void)n; abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { (void)a; (void)v; (void)n; abort(); }

enum { WORLD = 0x80140000, VIEW = WORLD + 0x100, SLOTS = WORLD + 0x400, BODY = WORLD + 0x1000, POOL = 0x80148000, GUNS = 0x80168000,
       FX = 0x80170000, SCENE = 0x800BF2D0 };
static u32 s_seed = 7;
static s32 rnd(s32 lo, s32 hi) { s_seed = s_seed * 1664525u + 1013904223u; return lo + (s32)((s_seed >> 8) % (u32)(hi - lo + 1)); }

/* the attitude as a matrix (Y, X, Z as the game turns), to compare angles by what they mean */
static void matrix(const s16 a[3], double m[9])
{
    const double k = M_PI / 0x2000, x = a[0] * k, y = a[1] * k, z = a[2] * k;
    const double sx = sin(x), cx = cos(x), sy = sin(y), cy = cos(y), sz = sin(z), cz = cos(z);
    const double r[9] = { cy*cz + sy*sx*sz, sy*sx*cz - cy*sz, sy*cx, cx*sz, cx*cz, -sx, cy*sx*sz - sy*cz, sy*sz + cy*sx*cz, cy*cx };
    memcpy(m, r, sizeof r);
}
static double apart(const s16 a[3], const s16 b[3])       /* the turn from one to the other, in degrees */
{
    double p[9], q[9], t = 0;
    matrix(a, p); matrix(b, q);
    for (int i = 0; i < 9; ++i) t += p[i] * q[i];
    return acos(fmin(1, fmax(-1, (t - 1) / 2))) * 180 / M_PI;
}
static void angles(void)
{
    for (int i = 0; i < 200000; ++i) {
        s16 a[3] = { (s16)rnd(-0x1000, 0x1000), (s16)rnd(-0x2000, 0x1FFF), (s16)rnd(-0x2000, 0x1FFF) }, b[3], m[3];
        /* a tick's turn: up to 8 degrees each way, over the top of a loop too */
        s32 p = a[0] + rnd(-364, 364), y = a[1] + rnd(-364, 364), r = a[2] + rnd(-364, 364);
        if (p > 0x1000 || p < -0x1000) { p = (p > 0 ? 0x2000 : -0x2000) - p; y += 0x2000; r += 0x2000; }
        b[0] = (s16)p; b[1] = (s16)turn(y); b[2] = (s16)turn(r);
        mid_angles(a, b, m);
        const double whole = apart(a, b), one = apart(a, m), two = apart(m, b);
        assert(m[0] >= -0x1000 && m[0] <= 0x1000);
        assert(one <= whole / 2 + 1.2 && two <= whole / 2 + 1.2);
    }
}

static void tick(u32 n)
{
    mem_w32(SCENE + 36, n);
    mem_w32(VIEW + 4, n * 40960); mem_w16(VIEW + 20, (u16)(n * 10));
    mem_w32(BODY + 8, n * 1000 + 1); mem_w16(BODY + 26, (u16)(n * 6));
    mem_w32(GUNS + WEAPON_FIRST + 28, n * 300);
    mem_w32(GUNS + SEGMENT_FIRST + 8, n * 50); mem_w32(GUNS + SEGMENT_FIRST + 24, n * 70);
    mem_w32(POOL + 4, n + 1);                               /* a new sample every tick */
    mem_w32(POOL + 4 + TRAIL_SAMPLES + 64 * (n & 31), n * 90);
    mem_w16(FX + 0x600 + 12, (u16)n); mem_w32(FX + 0x600 + 16, n * 24);
}
static void flight(void)
{
    g_mem_ram = ram; g_mem_scratch = scratch;
    g_setting[SET_FRAME_RATE] = 1;
    for (u32 i = 0; i < MEM_RAM_SIZE; i += 4) mem_w32(0x80000000u + i, 0);
    mem_w32(G_WORLD, WORLD); mem_w32(G_SCENE, SCENE); mem_w32(WORLD + 40, VIEW); mem_w32(G_SLOTS, SLOTS); mem_w32(SLOTS, BODY);
    mem_w32(BODY, 0x4000); mem_w32(G_WEAPONS, GUNS); mem_w32(GUNS + LIVE_WEAPONS, 1); mem_w32(GUNS + SEGMENT_MASKS, 1);
    mem_w32(G_TRAILS, POOL); mem_w32(POOL, 1); mem_w32(K_FX, FX); mem_w32(FX + 0x600, 1);
    u32 n = 5;
    tick(n);
    assert(!smooth_capture(1, false));                              /* (nothing before it) */
    for (; n < 40; ) {
        tick(++n);
        assert(smooth_capture(1, false));
        memcpy(before, ram, MEM_RAM_SIZE);
        smooth_enter();
        assert(mem_r32(VIEW + 4) == n * 40960 - 20480 && mem_r16(VIEW + 20) == (u16)(n * 10 - 5));
        assert(mem_r32(BODY + 8) == n * 1000 - 499 && mem_r16(BODY + 26) == (u16)(n * 6 - 3));
        assert(mem_r32(GUNS + WEAPON_FIRST + 28) == n * 300 - 150);
        assert(mem_r32(GUNS + SEGMENT_FIRST + 8) == n * 50 - 25 && mem_r32(GUNS + SEGMENT_FIRST + 24) == n * 70 - 35);
        assert(mem_r32(POOL + 4 + TRAIL_SAMPLES + 64 * (n & 31)) == n * 90 - 45);
        assert(mem_r32(FX + 0x600 + 16) == n * 24 - 12);
        /* what the draw passes write goes too */
        mem_w32(0x800C6000u, 1); mem_w32(BODY + 40, 9); mem_w32(0x800CBF58u, 3); mem_w32(SCENE + 0x370, 4);
        /* the missiles' seeker (moved on here, it never locked), the speaker's picture, the sun's depth */
        mem_w32(0x800BCEC8u, n); mem_w32(0x800BCECCu, n); mem_w32(0x800BCE90u, n); mem_w32(0x800BCE94u, n); mem_w32(FX + 1484, n);
        smooth_leave();
        assert(!memcmp(before, ram, MEM_RAM_SIZE));
    }
    /* cuts: another camera, a jump, another weapon in the slot, a tick left out, the pause, a tick's end that drew, no time */
    tick(++n); mem_w32(VIEW + 80, 7); assert(!smooth_capture(1, false));
    tick(++n); assert(smooth_capture(1, false));
    tick(++n); mem_w32(VIEW + 4, (u32)(900 << 12) + n * 40960); assert(!smooth_capture(1, false));
    mem_w32(VIEW + 4, n * 40960); tick(++n); smooth_reset(); assert(!smooth_capture(1, false));
    tick(++n); mem_w8(GUNS + WEAPON_FIRST + 52, 5);
    assert(smooth_capture(1, false)); smooth_enter(); assert(mem_r32(GUNS + WEAPON_FIRST + 28) == n * 300); smooth_leave();
    n += 2; tick(n); assert(!smooth_capture(1, false));
    tick(++n); mem_w32(SCENE, 0x20000000u); assert(!smooth_capture(1, false)); mem_w32(SCENE, 0);
    tick(++n); assert(!smooth_capture(1, false));
    tick(++n); g_tail_drew = 1; assert(!smooth_capture(1, false)); g_tail_drew = 0;
    tick(++n); room = 0; assert(!smooth_capture(1, false)); room = 1;
    tick(++n); assert(smooth_capture(1, false));
    tick(++n); g_setting[SET_FRAME_RATE] = 0; assert(!smooth_capture(1, false));
    /* The replay's slow motion: a tick every four pictures, shown in eighths,
     * with FRAME RATE 30 too and when no picture between would do. */
    smooth_reset(); tick(n); assert(!smooth_capture(1, true));
    g_tail_drew = 1; room = 0;
    for (u32 k = 0; k < 6; ++k) {
        const s32 was = (s32)n * 40960;
        n += 4; tick(n);
        assert(smooth_capture(4, true));
        memcpy(before, ram, MEM_RAM_SIZE);
        for (u32 part = 1; part < 8; ++part) {
            smooth_part(part, 8);
            smooth_enter();
            assert(mem_r32s(VIEW + 4) == was + 4 * 40960 * (s32)part / 8 && mem_r32s(BODY + 8) == (s32)(n - 4) * 1000 + 1 + 4000 * (s32)part / 8);
            assert(g_smooth_half == (part < 6) && s_looked == part);
            smooth_leave();
            assert(!memcmp(before, ram, MEM_RAM_SIZE));
        }
    }
    smooth_part(1, 2);
    n += 3; tick(n); assert(!smooth_capture(4, true));
}

int main(void)
{
    angles();
    flight();
    printf("half-way poses, cuts, and the game's RAM as it was\n");
    return 0;
}
void view_matrices(u32 view, u32 out, u32 back) { (void)view; mem_w32(out, 1); mem_w32(back, 2); }
