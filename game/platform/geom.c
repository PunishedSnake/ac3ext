/*
 * platform/geom.c - the projection (logic/geom.h).
 *
 * The divide is the PS1's: h / z by a table of 257 first guesses and one
 * Newton step, 16 bits after the point. The game's effects, its aiming and
 * its culling were tuned on what it gives, so it stays to the bit; what the
 * renderer needs beyond (the place inside the pixel) is what the same
 * arithmetic had left over.
 */
#include "logic/geom.h"

Geom geom __attribute__((aligned(16)));

static u8 s_guess[0x101];
static bool s_ready;
static void guesses(void)
{
    for (s32 i = 0; i < 0x101; ++i) { const s32 v = (0x40000 / (i + 0x100) + 1) / 2 - 0x101; s_guess[i] = (u8)(v < 0 ? 0 : v); }
    s_ready = true;
}

/* h / z, 16.16, 1.99998 at most */
static inline u32 over(u32 h, u32 z, u32 *past)
{
    if (h >= z * 2) { *past |= PAST_NEAR; return 0x1FFFF; }
    const u32 up = (u32)ac3_clz_nonzero(z) - 16, n = h << up;
    u32 d = z << up;
    const u32 u = s_guess[(d - 0x7FC0) >> 7] + 0x101u;
    d = (0x2000080u - d * u) >> 8;
    d = (0x80u + d * u) >> 8;
    const u32 q = (u32)(((u64)n * d + 0x8000u) >> 16);
    return q > 0x1FFFF ? 0x1FFFF : q;
}
static inline s64 wide(s32 a, s32 b)
{
#ifdef _EE                      /* (GCC calls a function for it unless it sees both are 32 bits) */
    u32 lo, hi;
    __asm__("mult %0, %2, %3\n\tmfhi %1" : "=r"(lo), "=r"(hi) : "r"(a), "r"(b) : "lo", "hi");
    return (s64)((u64)hi << 32 | lo);
#else
    return (s64)a * b;
#endif
}
static inline s32 in_sum(s64 v, u32 *past, u32 high)
{
    if (__builtin_expect((u64)(v + (1ll << 43)) >> 44, 0)) *past |= v > 0 ? high : high >> 3;
    return (s32)(v >> 12);
}
static inline s32 in_short(s32 v, u32 *past, u32 bit)
{
    if (v < -0x8000) { *past |= bit; return -0x8000; }
    if (v > 0x7FFF) { *past |= bit; return 0x7FFF; }
    return v;
}
static inline void in_word(s64 v, u32 *past) { if (__builtin_expect((u64)(v + (1ll << 31)) >> 32, 0)) *past |= v > 0 ? PAST_HIGH : PAST_LOW; }
static inline s32 in_screen(s32 v, u32 *past, u32 bit)
{
    if (v < -0x400) { *past |= bit; return -0x400; }
    if (v > 0x3FF) { *past |= bit; return 0x3FF; }
    return v;
}

static inline __attribute__((always_inline)) void project(Spot *o, V3 v, bool last, u32 *past)
{
    const s16 *const m = geom.rot;
    const s32 x = in_sum(dot3(m, v) + (s64)geom.move[0] * 4096, past, 1u << 30);
    const s32 y = in_sum(dot3(m + 3, v) + (s64)geom.move[1] * 4096, past, 1u << 29);
    const s32 z = in_sum(dot3(m + 6, v) + (s64)geom.move[2] * 4096, past, 1u << 28);
    o->view.x = x; o->view.y = y; o->view.z = z;
    const s32 sx = in_short(x, past, PAST_VIEW_X), sy = in_short(y, past, PAST_VIEW_Y);
    *past &= ~PAST_VIEW_Z;              /* (of three, the last decides) */
    in_short(z, past, PAST_VIEW_Z);
    if (z < 0 || z > 0xFFFF) *past |= PAST_DEPTH;
    o->z = z < 0 ? 0 : z > 0xFFFF ? 0xFFFF : z;
    const u32 q = over((u16)geom.h, (u32)o->z, past);
    s64 px = wide(sx, (s32)q);
    const s64 py = wide(sy, (s32)q) + geom.cy;
    if (g_view_squeeze != 0x10000) px = px == (s32)px ? wide((s32)px, g_view_squeeze) >> 16 : px * g_view_squeeze >> 16;
    px += geom.cx;
    in_word(px, past); in_word(py, past);
    o->ex = (s32)(px >> 4); o->ey = (s32)(py >> 4);
    o->xy = ((u32)in_screen((s32)(px >> 16), past, PAST_SCREEN_X) & 0xFFFFu) | (u32)in_screen((s32)(py >> 16), past, PAST_SCREEN_Y) << 16;
    if (!last) return;
    const s64 f = wide((s16)geom.dqa, (s32)(q << g_haze_shift)) + geom.dqb;
    in_word(f, past);
    const s64 fog = f >> 12;
    if (fog < 0 || fog > 0x1000) *past |= PAST_FOG;
    o->fog = fog < 0 ? 0 : fog > 0x1000 ? 0x1000 : (s32)fog;
    if (*past & PAST_COUNTS) *past |= PAST_BAD;
    o->past = *past;
}

void geom_project(Spot *out, V3 v)
{
    if (!s_ready) guesses();
    u32 past = 0;
    project(out, v, true, &past);
}
void geom_project3(Spot out[3], const V3 v[3])
{
    if (!s_ready) guesses();
    u32 past = 0;
    project(&out[0], v[0], false, &past);
    project(&out[1], v[1], false, &past);
    project(&out[2], v[2], true, &past);
}

static inline s32 up_to_short(s64 v) { return v < 0 ? 0 : v > 0x7FFF ? 0x7FFF : (s32)v; }
V3 light_on(V3 n)
{
    const V3 l = { up_to_short((s32)(dot3(geom.light, n) >> 12)), up_to_short((s32)(dot3(geom.light + 3, n) >> 12)), up_to_short((s32)(dot3(geom.light + 6, n) >> 12)) };
    return v3(up_to_short((s32)((dot3(geom.tint, l) + (s64)geom.back[0] * 4096) >> 12)),
              up_to_short((s32)((dot3(geom.tint + 3, l) + (s64)geom.back[1] * 4096) >> 12)),
              up_to_short((s32)((dot3(geom.tint + 6, l) + (s64)geom.back[2] * 4096) >> 12)));
}

void matrix_mul(s16 out[9], const s16 a[9], const s16 b[9])
{
    s16 r[9];
    for (u32 c = 0; c < 3; ++c) {
        const V3 v = v3_short(turned(a, v3(b[c], b[3 + c], b[6 + c])));
        r[c] = (s16)v.x; r[3 + c] = (s16)v.y; r[6 + c] = (s16)v.z;
    }
    for (u32 k = 0; k < 9; ++k) out[k] = r[k];
}
