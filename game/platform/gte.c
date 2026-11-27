/*
 * platform/gte.c - the PS1 geometry coprocessor (GTE) for the native game.
 *
 * Fixed-point and bit-exact: every command, flag and saturation matches the
 * PS1 hardware (verified against the recompiled game and, through the game,
 * against upstream AC3-decomp's GTE). Moved from the recompiler runtime
 * (runtime/src/gte.c); on the EE the hot paths use MULT/MFHI and PLZCW.
 *
 * The game reaches it through five calls (logic/port.h): gte_mtc2 / gte_mfc2
 * for data registers, gte_ctc2 / gte_cfc2 for control registers, gte_op for
 * commands.
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "ac3/zone.h"

/* The register file (32 data + 32 control registers). Named CPUState so the
 * command code below keeps its original shape. */
typedef struct { uint32_t gte_data[32]; uint32_t gte_ctrl[32]; } CPUState;
static CPUState g_gte_regs;

#define prof_now() 0u
#define PROF_IN(x) ((void)0)
#define PROF_OUT() ((void)0)
#define PROF_D(...) ((void)0)
#define prof_add(a, b) ((void)0)
#define rt_log(...) fprintf(stderr, __VA_ARGS__)

#define D(i) (cpu->gte_data[i])
#define C(i) (cpu->gte_ctrl[i])

static uint8_t  s_unr[0x101];
static int      s_unr_ready;

static int clz16(uint32_t v);
static void unr_init(void)
{
    for (uint32_t v = 1; v < 0x10000; v++) {        /* self-check of the fast leading-zero count */
        int z = 0;
        while (z < 16 && !(v & (0x8000u >> z))) z++;
        if (clz16(v) != z) { rt_log("GTE: clz16(%04X) = %d, expected %d\n", (unsigned)v, clz16(v), z); break; }
    }
    for (int i = 0; i < 0x101; i++) {
        int v = (0x40000 / (i + 0x100) + 1) / 2 - 0x101;
        s_unr[i] = (uint8_t)(v < 0 ? 0 : v);
    }
    s_unr_ready = 1;
}

static int16_t lo16(uint32_t v) { return (int16_t)(v & 0xFFFF); }
static int16_t hi16(uint32_t v) { return (int16_t)(v >> 16); }

#define GTE_INLINE static inline __attribute__((always_inline))
/* Control registers are read in place (generated code also writes gte_ctrl[]
 * directly): matrices 0 = rotation (ctrl 0-4), 1 = light (8-12), 2 = light
 * colour (16-20), five words of 16-bit pairs; vectors 0 = TR (5-7),
 * 1 = BK (13-15), 2 = FC (21-23). */
GTE_INLINE int32_t mat(CPUState *cpu, int m, int row, int col)
{
    int idx = row * 3 + col;
    uint32_t w = C(m * 8 + (idx >> 1));
    return (idx & 1) ? hi16(w) : lo16(w);
}
GTE_INLINE int32_t vec_t(CPUState *cpu, int which, int i) { return (int32_t)C(which * 8 + 5 + i); }

/* ---- flag helpers ---- */
GTE_INLINE int64_t mac_check(uint32_t *fl, int i, int64_t v)       /* 44-bit overflow on MAC1..3 */
{
    if (__builtin_expect(((uint64_t)v + (1ull << 43)) >> 44, 0)) {        /* outside 44 bits (rare) */
        *fl |= v > 0 ? 1u << (31 - i) : 1u << (28 - i);
        return (int64_t)((uint64_t)v << 20) >> 20;   /* wrap to 44 bits */
    }
    return v;
}

GTE_INLINE int32_t mac0_check(uint32_t *fl, int64_t v)
{
    if (__builtin_expect(((uint64_t)v + (1ull << 31)) >> 32, 0)) *fl |= v > 0 ? 1u << 16 : 1u << 15;
    return (int32_t)v;
}

GTE_INLINE int32_t ir_sat(uint32_t *fl, int i, int32_t v, int lm)
{
    int32_t lo = lm ? 0 : -0x8000;
    if (v < lo) { *fl |= 1u << (25 - i); return lo; }
    if (v > 0x7FFF) { *fl |= 1u << (25 - i); return 0x7FFF; }
    return v;
}

GTE_INLINE void set_mac_ir(uint32_t *fl, CPUState *cpu, const int64_t m[3], int sf, int lm)
{
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) {
        int64_t v = mac_check(fl, i + 1, m[i]) >> (sf ? 12 : 0);
        D(25 + i) = (uint32_t)(int32_t)v;
        D(9 + i) = (uint32_t)(int32_t)ir_sat(fl, i + 1, (int32_t)v, lm);
    }
}

GTE_INLINE uint8_t col_sat(uint32_t *fl, int i, int32_t v)
{
    if (v < 0) { *fl |= 1u << (21 - i); return 0; }
    if (v > 255) { *fl |= 1u << (21 - i); return 255; }
    return (uint8_t)v;
}

GTE_INLINE void push_color(uint32_t *fl, CPUState *cpu)
{
    uint32_t code = D(6) & 0xFF000000u;
    uint32_t r = col_sat(fl, 0, (int32_t)D(25) >> 4), g = col_sat(fl, 1, (int32_t)D(26) >> 4), b = col_sat(fl, 2, (int32_t)D(27) >> 4);
    D(20) = D(21); D(21) = D(22);
    D(22) = code | b << 16 | g << 8 | r;
}

GTE_INLINE int32_t IR(CPUState *cpu, int i) { return (int16_t)D(8 + i); }   /* IR0..IR3 */

/* signed 32x32 -> 64 multiply. The EE has no 64-bit multiply; GCC widens
 * int64 products of 32-bit values only when it can see both are 32-bit and
 * otherwise calls __muldi3, so the widening is spelled out here. */
GTE_INLINE int64_t mul32(int32_t a, int32_t b)
{
#ifdef _EE
    uint32_t lo, hi;
    __asm__("mult %0, %2, %3\n\tmfhi %1" : "=r"(lo), "=r"(hi) : "r"(a), "r"(b) : "lo", "hi");
    return (int64_t)(((uint64_t)hi << 32) | lo);
#else
    return (int64_t)a * b;
#endif
}

/* ---- UNR division (perspective) ---- */
/* leading zeros of a 16-bit value v (1..FFFFh) */
static inline int clz16(uint32_t v)
{
#ifdef _EE
    uint64_t r;                                     /* PLZCW: leading sign-bit copies - 1 (v > 0) */
    __asm__("plzcw %0, %1" : "=r"(r) : "r"(v));
    return (int)(uint32_t)r + 1 - 16;
#else
    return __builtin_clz(v) - 16;
#endif
}

/* ---- enhancements (native PS2 build) ----------------------------------------
 * Sub-pixel vertices: projection computes screen X/Y in 16.16 fixed point and
 * the game keeps only the integer part (SXY). Each projected vertex's 1/16
 * pixel fraction is remembered here under its packed SXY value; the GS
 * backend looks it up when it draws a polygon with that vertex, so geometry
 * moves smoothly instead of snapping to whole pixels.
 * Widescreen: while the game draws the 3D world, projected X is squeezed
 * around the screen centre by gte_x_squeeze (16.16; 3/4 for 16:9), so a 4:3
 * frame holds a wider field of view, shown anamorphic on a 16:9 TV. The game
 * sets and clears it around its 3D passes (game/logic: draw_passes); the
 * option itself is gte_widescreen_on (game_vars.c).
 * Both are off unless the platform turns them on, so the game logic sees
 * exactly the PS1's results by default. */
int gte_subpixel_on;
extern int32_t gte_x_squeeze;
/* Terrain fade: while the game draws its terrain tiles (gte_terrain_tag set by
 * world_pass) each projected vertex's depth (SZ) is kept with it too, so the
 * GS backend can fade tiles in near the edge of the draw distance. */
int gte_note_on;
extern int gte_terrain_tag;

#define SUBPX_BITS 15
static struct { uint32_t key; uint16_t z; uint8_t fx, fy, gen, terrain; } subpx[1 << SUBPX_BITS];
static uint8_t subpx_gen;

void gte_subpixel_frame(void) { subpx_gen++; }

static inline void subpx_note(uint32_t key, int64_t sx, int64_t sy, uint32_t z)
{
    uint32_t h = (key * 2654435761u) >> (32 - SUBPX_BITS);
    subpx[h].key = key;
    subpx[h].fx = (uint8_t)((sx >> 12) & 15);
    subpx[h].fy = (uint8_t)((sy >> 12) & 15);
    subpx[h].gen = subpx_gen;
    subpx[h].z = (uint16_t)z;
    subpx[h].terrain = (uint8_t)gte_terrain_tag;
}

/* Exact projections of the last three vertices (the game's Exact FIFO, which
 * its effects code hands to fx_begin): kept while notes are on. */
struct gte_exact { float sx, sy, vz, vx, vy; _Bool ok; };
__attribute__((weak)) struct gte_exact g_gte_exact_fifo[3];
static inline void exact_push(int64_t sx, int64_t sy, int32_t z)
{
    g_gte_exact_fifo[0] = g_gte_exact_fifo[1];
    g_gte_exact_fifo[1] = g_gte_exact_fifo[2];
    struct gte_exact *e = &g_gte_exact_fifo[2];
    e->sx = (float)(int32_t)(sx >> 4) * (1.0f / 4096.0f);   /* 16.16 -> float (|sx| < 2^31 after >> 4) */
    e->sy = (float)(int32_t)(sy >> 4) * (1.0f / 4096.0f);
    e->vz = (float)z;
    e->ok = z > 0;
}

/* Notes a vertex projected outside the GTE (far terrain, game/logic):
 * fractions in 1/16 pixel. */
void gte_note_vertex(uint32_t key, int fx, int fy)
{
    if (!gte_note_on) return;
    subpx_note(key, (int64_t)fx << 12, (int64_t)fy << 12, 0);
}

/* The GS backend's depth lookup: SZ of a terrain vertex projected this frame
 * or the last, -1 for anything else. */
int terrain_depth_lookup(uint32_t xy)
{
    uint32_t h = (xy * 2654435761u) >> (32 - SUBPX_BITS);
    if (subpx[h].key != xy || !subpx[h].terrain || (uint8_t)(subpx_gen - subpx[h].gen) > 2) return -1;
    return subpx[h].z;
}

/* The GS backend's lookup: 1 and the fractions (1/16 px) if xy was projected
 * for the list being drawn (or the two before: gpu.c starts a generation
 * after each list it draws). */
int subpixel_lookup(uint32_t xy, int *fx, int *fy)
{
    uint32_t h = (xy * 2654435761u) >> (32 - SUBPX_BITS);
    if (!gte_subpixel_on || subpx[h].key != xy || (uint8_t)(subpx_gen - subpx[h].gen) > 2)
        return 0;
    *fx = subpx[h].fx;
    *fy = subpx[h].fy;
    return 1;
}

/* View distance: while the 3D world is drawn the depth cue (fog) is computed
 * as if everything were 2^gte_fog_shift times nearer, so the haze moves out
 * with the drawn distance. 0 (PS1 fog) otherwise. */
extern int32_t gte_fog_shift;
static inline int32_t fog_q(uint32_t q) { return (int32_t)(q << gte_fog_shift); }   /* q < 2^17 */

static inline int64_t widescreen_x(int64_t sx, int32_t ofx)
{
    if (gte_x_squeeze == 0x10000) return sx;
    const int64_t d = sx - ofx;
    if (d == (int32_t)d) return (mul32((int32_t)d, gte_x_squeeze) >> 16) + ofx;   /* (no 64-bit multiply) */
    return ((d * gte_x_squeeze) >> 16) + ofx;
}

static uint32_t divide(uint32_t *fl, uint32_t h, uint32_t sz3)
{
    if (h < sz3 * 2) {                              /* implies sz3 >= 1 */
        int z = clz16(sz3);
        uint32_t n = h << z, d = sz3 << z;
        uint32_t u = s_unr[(d - 0x7FC0) >> 7] + 0x101;
        d = (0x2000080u - d * u) >> 8;
        d = (0x0000080u + d * u) >> 8;
        uint64_t q = ((uint64_t)n * d + 0x8000u) >> 16;
        return q > 0x1FFFF ? 0x1FFFF : (uint32_t)q;
    }
    *fl |= 1u << 17;
    return 0x1FFFF;
}

GTE_INLINE void push_sz(uint32_t *fl, CPUState *cpu, int64_t v)
{
    D(16) = D(17); D(17) = D(18); D(18) = D(19);
    if (v < 0) { *fl |= 1u << 18; v = 0; }
    else if (v > 0xFFFF) { *fl |= 1u << 18; v = 0xFFFF; }
    D(19) = (uint32_t)v;
}

GTE_INLINE void push_sxy(uint32_t *fl, CPUState *cpu, int32_t x, int32_t y)
{
    if (x < -0x400) { *fl |= 1u << 14; x = -0x400; } else if (x > 0x3FF) { *fl |= 1u << 14; x = 0x3FF; }
    if (y < -0x400) { *fl |= 1u << 13; y = -0x400; } else if (y > 0x3FF) { *fl |= 1u << 13; y = 0x3FF; }
    D(12) = D(13); D(13) = D(14);
    D(14) = ((uint32_t)y & 0xFFFF) << 16 | ((uint32_t)x & 0xFFFF);
}

GTE_INLINE void rtp(uint32_t *fl, CPUState *cpu, int v, int sf, int lm, int last)
{
    int32_t vx = lo16(D(v * 2)), vy = hi16(D(v * 2)), vz = lo16(D(v * 2 + 1));
    int64_t m[3];
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++)                 /* 16x16 products fit 32 bits; the sum needs 44 */
        m[i] = ((int64_t)vec_t(cpu, 0, i) << 12) + (int64_t)(mat(cpu, 0, i, 0) * vx)
             + (int64_t)(mat(cpu, 0, i, 1) * vy) + (int64_t)(mat(cpu, 0, i, 2) * vz);
    set_mac_ir(fl, cpu, m, sf, lm);
    int64_t z12 = mac_check(fl, 3, m[2]) >> 12;
    /* IR3 saturation flag quirk: decided on MAC3 >> 12 whatever sf is */
    *fl &= ~(1u << 22);
    if (z12 < -0x8000 || z12 > 0x7FFF) *fl |= 1u << 22;
    push_sz(fl, cpu, z12);
    uint32_t q = divide(fl, (uint16_t)C(26), D(19));
    int64_t sx = mul32(IR(cpu, 1), (int32_t)q) + (int32_t)C(24);      /* q <= 1FFFFh: 32x32 widening */
    int64_t sy = mul32(IR(cpu, 2), (int32_t)q) + (int32_t)C(25);
    sx = widescreen_x(sx, (int32_t)C(24));
    mac0_check(fl, sx); mac0_check(fl, sy);
    push_sxy(fl, cpu, (int32_t)(sx >> 16), (int32_t)(sy >> 16));
    if (gte_note_on) { subpx_note(D(14), sx, sy, D(19)); exact_push(sx, sy, (int32_t)D(19)); }
    if (last) {
        int64_t m0 = mul32((int16_t)C(27), fog_q(q)) + (int32_t)C(28);
        D(24) = (uint32_t)mac0_check(fl, m0);
        int64_t ir0 = m0 >> 12;
        if (ir0 < 0) { *fl |= 1u << 12; ir0 = 0; } else if (ir0 > 0x1000) { *fl |= 1u << 12; ir0 = 0x1000; }
        D(8) = (uint32_t)ir0;
    }
}

/* [MAC] = (T*1000h + M*V) >> sf, IR = sat(MAC) */
GTE_INLINE void mat_vec(uint32_t *fl, CPUState *cpu, int mx, int32_t vx, int32_t vy, int32_t vz, int cv, int sf, int lm)
{
    int64_t m[3];
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) {
        int64_t t = cv < 3 ? ((int64_t)vec_t(cpu, cv, i) << 12) : 0;
        if (mx == 3) { m[i] = t; continue; }   /* "garbage" matrix select: unused by games */
        m[i] = t + (int64_t)(mat(cpu, mx, i, 0) * vx) + (int64_t)(mat(cpu, mx, i, 1) * vy) + (int64_t)(mat(cpu, mx, i, 2) * vz);
    }
    set_mac_ir(fl, cpu, m, sf, lm);
}

/* depth cue: [IR] = (FC*1000h - MAC) >> sf (lm=0); MAC = (IR*IR0 + MAC) >> sf; push colour */
GTE_INLINE void interpolate(uint32_t *fl, CPUState *cpu, int64_t m1, int64_t m2, int64_t m3, int sf, int lm)
{
    int64_t m[3] = { m1, m2, m3 }, t[3];
    int sh = sf ? 12 : 0;
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) {
        int64_t v = mac_check(fl, i + 1, ((int64_t)vec_t(cpu, 2, i) << 12) - m[i]) >> sh;
        int32_t ir = ir_sat(fl, i + 1, (int32_t)v, 0);
        t[i] = mul32(ir, IR(cpu, 0)) + m[i];
    }
    set_mac_ir(fl, cpu, t, sf, lm);
    push_color(fl, cpu);
}

GTE_INLINE void color_ir(CPUState *cpu, int64_t out[3])        /* [R*IR1, G*IR2, B*IR3] << 4 */
{
    uint32_t rgb = D(6);
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) out[i] = (int64_t)((int32_t)((rgb >> (8 * i)) & 0xFF) * IR(cpu, i + 1)) << 4;
}

static void nc(uint32_t *fl, CPUState *cpu, int v, int sf, int lm, int mode)   /* mode 0 NCS, 1 NCCS, 2 NCDS */
{
    int32_t vx = lo16(D(v * 2)), vy = hi16(D(v * 2)), vz = lo16(D(v * 2 + 1));
    mat_vec(fl, cpu, 1, vx, vy, vz, 3, sf, lm);
    mat_vec(fl, cpu, 2, IR(cpu, 1), IR(cpu, 2), IR(cpu, 3), 1, sf, lm);
    if (mode == 0) { push_color(fl, cpu); return; }
    int64_t m[3];
    color_ir(cpu, m);
    if (mode == 1) { set_mac_ir(fl, cpu, m, sf, lm); push_color(fl, cpu); return; }
    interpolate(fl, cpu, m[0], m[1], m[2], sf, lm);
}

static uint32_t g_gte_ops, g_gte_hist[64];

static void gte_execute_impl(CPUState *cpu, uint32_t cmd);
static void gte_execute(CPUState *cpu, uint32_t cmd) { gte_execute_impl(cpu, cmd); }

static void gte_execute_impl(CPUState *cpu, uint32_t cmd)
{
    if (!s_unr_ready) unr_init();
    int sf = (cmd >> 19) & 1, lm = (cmd >> 10) & 1;
    uint32_t flv = 0, *fl = &flv;
    g_gte_ops++;
#if !defined(_EE)
    g_gte_hist[cmd & 63]++;
#endif
    switch (cmd & 0x3F) {
    case 0x01: rtp(fl, cpu, 0, sf, lm, 1); break;                                     /* RTPS */
    case 0x30: rtp(fl, cpu, 0, sf, lm, 0); rtp(fl, cpu, 1, sf, lm, 0); rtp(fl, cpu, 2, sf, lm, 1); break;   /* RTPT */
    case 0x06: {                                                                  /* NCLIP */
        int32_t x0 = lo16(D(12)), y0 = hi16(D(12)), x1 = lo16(D(13)), y1 = hi16(D(13)), x2 = lo16(D(14)), y2 = hi16(D(14));
        /* 16x16 products fit 32 bits (the EE has no 64x64 multiply: keep them 32-bit) */
        D(24) = (uint32_t)mac0_check(fl, (int64_t)(x0 * y1) + (x1 * y2) + (x2 * y0) - (int64_t)(x0 * y2) - (x1 * y0) - (x2 * y1));
        break;
    }
    case 0x0C: {                                                                  /* OP */
        int32_t d1 = mat(cpu, 0, 0, 0), d2 = mat(cpu, 0, 1, 1), d3 = mat(cpu, 0, 2, 2);
        int32_t i1 = IR(cpu, 1), i2 = IR(cpu, 2), i3 = IR(cpu, 3);
        int64_t m[3] = { (int64_t)(i3 * d2) - (i2 * d3), (int64_t)(i1 * d3) - (i3 * d1), (int64_t)(i2 * d1) - (i1 * d2) };
        set_mac_ir(fl, cpu, m, sf, lm);
        break;
    }
    case 0x10: {                                                                  /* DPCS */
        uint32_t rgb = D(6);
        interpolate(fl, cpu, (int64_t)(rgb & 0xFF) << 16, (int64_t)((rgb >> 8) & 0xFF) << 16, (int64_t)((rgb >> 16) & 0xFF) << 16, sf, lm);
        break;
    }
    case 0x2A:                                                                    /* DPCT */
        for (int k = 0; k < 3; k++) {
            uint32_t rgb = D(20);
            interpolate(fl, cpu, (int64_t)(rgb & 0xFF) << 16, (int64_t)((rgb >> 8) & 0xFF) << 16, (int64_t)((rgb >> 16) & 0xFF) << 16, sf, lm);
        }
        break;
    case 0x11:                                                                    /* INTPL */
        interpolate(fl, cpu, (int64_t)IR(cpu, 1) << 12, (int64_t)IR(cpu, 2) << 12, (int64_t)IR(cpu, 3) << 12, sf, lm);
        break;
    case 0x29: { int64_t m[3]; color_ir(cpu, m); interpolate(fl, cpu, m[0], m[1], m[2], sf, lm); break; }   /* DCPL */
    case 0x12: {                                                                  /* MVMVA */
        int mx = (cmd >> 17) & 3, v = (cmd >> 15) & 3, cv = (cmd >> 13) & 3;
        int32_t vx, vy, vz;
        if (v == 3) { vx = IR(cpu, 1); vy = IR(cpu, 2); vz = IR(cpu, 3); }
        else { vx = lo16(D(v * 2)); vy = hi16(D(v * 2)); vz = lo16(D(v * 2 + 1)); }
        mat_vec(fl, cpu, mx, vx, vy, vz, cv, sf, lm);
        break;
    }
    case 0x13: nc(fl, cpu, 0, sf, lm, 2); break;                                      /* NCDS */
    case 0x16: nc(fl, cpu, 0, sf, lm, 2); nc(fl, cpu, 1, sf, lm, 2); nc(fl, cpu, 2, sf, lm, 2); break;   /* NCDT */
    case 0x1B: nc(fl, cpu, 0, sf, lm, 1); break;                                      /* NCCS */
    case 0x3F: nc(fl, cpu, 0, sf, lm, 1); nc(fl, cpu, 1, sf, lm, 1); nc(fl, cpu, 2, sf, lm, 1); break;   /* NCCT */
    case 0x1E: nc(fl, cpu, 0, sf, lm, 0); break;                                      /* NCS */
    case 0x20: nc(fl, cpu, 0, sf, lm, 0); nc(fl, cpu, 1, sf, lm, 0); nc(fl, cpu, 2, sf, lm, 0); break;   /* NCT */
    case 0x1C: {                                                                  /* CC */
        mat_vec(fl, cpu, 2, IR(cpu, 1), IR(cpu, 2), IR(cpu, 3), 1, sf, lm);
        int64_t m[3]; color_ir(cpu, m);
        set_mac_ir(fl, cpu, m, sf, lm); push_color(fl, cpu);
        break;
    }
    case 0x14: {                                                                  /* CDP */
        mat_vec(fl, cpu, 2, IR(cpu, 1), IR(cpu, 2), IR(cpu, 3), 1, sf, lm);
        int64_t m[3]; color_ir(cpu, m);
        interpolate(fl, cpu, m[0], m[1], m[2], sf, lm);
        break;
    }
    case 0x28: {                                                                  /* SQR */
        int64_t m[3] = { mul32(IR(cpu, 1), IR(cpu, 1)), mul32(IR(cpu, 2), IR(cpu, 2)), mul32(IR(cpu, 3), IR(cpu, 3)) };
        set_mac_ir(fl, cpu, m, sf, lm);
        break;
    }
    case 0x2D: case 0x2E: {                                                       /* AVSZ3 / AVSZ4 */
        int64_t sum = (cmd & 0x3F) == 0x2D ? mul32((int16_t)C(29), (int32_t)(D(17) + D(18) + D(19)))
                                           : mul32((int16_t)C(30), (int32_t)(D(16) + D(17) + D(18) + D(19)));
        D(24) = (uint32_t)mac0_check(fl, sum);
        int64_t otz = sum >> 12;
        if (otz < 0) { *fl |= 1u << 18; otz = 0; } else if (otz > 0xFFFF) { *fl |= 1u << 18; otz = 0xFFFF; }
        D(7) = (uint32_t)otz;
        break;
    }
    case 0x3D: {                                                                  /* GPF */
        int64_t m[3] = { mul32(IR(cpu, 0), IR(cpu, 1)), mul32(IR(cpu, 0), IR(cpu, 2)), mul32(IR(cpu, 0), IR(cpu, 3)) };
        set_mac_ir(fl, cpu, m, sf, lm); push_color(fl, cpu);
        break;
    }
    case 0x3E: {                                                                  /* GPL */
        int sh = sf ? 12 : 0;
        int64_t m[3];
        _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) m[i] = ((int64_t)(int32_t)D(25 + i) << sh) + mul32(IR(cpu, 0), IR(cpu, i + 1));
        set_mac_ir(fl, cpu, m, sf, lm); push_color(fl, cpu);
        break;
    }
    default: {
        static uint32_t warned[64];
        if (!warned[cmd & 0x3F]++) rt_log("GTE: unknown command %02" PRIX32 "\n", cmd & 0x3F);
    }
    }
    if (flv & 0x7F87E000u) flv |= 0x80000000u;
    C(31) = flv;
}

/* ---- RTPS/RTPT in their common form (sf=1, lm=0), called directly from
 * generated code (ac3_fast.h). Same results and flags as rtp(); written for
 * the EE: flags in a register, matrix loaded once, divide inlined. ---- */
GTE_INLINE int32_t sat16f(int32_t v, uint32_t *f, uint32_t bit)
{
    if (v < -0x8000) { *f |= bit; return -0x8000; }
    if (v > 0x7FFF) { *f |= bit; return 0x7FFF; }
    return v;
}
GTE_INLINE int32_t mac44f(int64_t v, uint32_t *f, int i)    /* flags; (44-bit wrap) >> 12 */
{
    if (__builtin_expect(((uint64_t)v + (1ull << 43)) >> 44, 0)) {   /* outside the 44-bit range (rare) */
        *f |= v > 0 ? 1u << (31 - i) : 1u << (28 - i);
        return (int32_t)(((int64_t)((uint64_t)v << 20) >> 20) >> 12);
    }
    return (int32_t)(v >> 12);
}
GTE_INLINE void mac0f(int64_t v, uint32_t *f)
{
    if (__builtin_expect(((uint64_t)v + (1ull << 31)) >> 32, 0)) *f |= v > 0 ? 1u << 16 : 1u << 15;
}
GTE_INLINE uint32_t dividef(uint32_t h, uint32_t sz3, uint32_t *f)
{
    if (h < sz3 * 2) {
        int z = clz16(sz3);
        uint32_t n = h << z, d = sz3 << z;
        uint32_t u = s_unr[(d - 0x7FC0) >> 7] + 0x101;
        d = (0x2000080u - d * u) >> 8;
        d = (0x0000080u + d * u) >> 8;
        uint64_t q = ((uint64_t)n * d + 0x8000u) >> 16;
        return q > 0x1FFFF ? 0x1FFFF : (uint32_t)q;
    }
    *f |= 1u << 17;
    return 0x1FFFF;
}

typedef struct { int32_t r[9]; int64_t t[3]; uint32_t h; int32_t ofx, ofy, dqa, dqb; } RtpCtx;

GTE_INLINE void rtp_ctx(CPUState *cpu, RtpCtx *k)
{
    uint32_t c0 = C(0), c1 = C(1), c2 = C(2), c3 = C(3), c4 = C(4);      /* rotation, 16-bit pairs */
    k->r[0] = lo16(c0); k->r[1] = hi16(c0); k->r[2] = lo16(c1); k->r[3] = hi16(c1); k->r[4] = lo16(c2);
    k->r[5] = hi16(c2); k->r[6] = lo16(c3); k->r[7] = hi16(c3); k->r[8] = lo16(c4);
    k->t[0] = (int64_t)(int32_t)C(5) << 12; k->t[1] = (int64_t)(int32_t)C(6) << 12; k->t[2] = (int64_t)(int32_t)C(7) << 12;
    k->h = (uint16_t)C(26); k->ofx = (int32_t)C(24); k->ofy = (int32_t)C(25);
    k->dqa = (int16_t)C(27); k->dqb = (int32_t)C(28);
}

GTE_INLINE void rtp_s1(CPUState *cpu, const RtpCtx *k, int v, int last, uint32_t *f)
{
    uint32_t w0 = D(v * 2), w1 = D(v * 2 + 1);
    int32_t vx = (int16_t)w0, vy = (int16_t)(w0 >> 16), vz = (int16_t)w1;
    int64_t m1 = k->t[0] + (int64_t)(k->r[0] * vx) + (k->r[1] * vy) + (k->r[2] * vz);
    int64_t m2 = k->t[1] + (int64_t)(k->r[3] * vx) + (k->r[4] * vy) + (k->r[5] * vz);
    int64_t m3 = k->t[2] + (int64_t)(k->r[6] * vx) + (k->r[7] * vy) + (k->r[8] * vz);
    int32_t a1 = mac44f(m1, f, 1), a2 = mac44f(m2, f, 2), a3 = mac44f(m3, f, 3);
    D(25) = (uint32_t)a1; D(26) = (uint32_t)a2; D(27) = (uint32_t)a3;
    int32_t i1 = sat16f(a1, f, 1u << 24), i2 = sat16f(a2, f, 1u << 23);
    *f &= ~(1u << 22);                                 /* IR3 flag: the last vertex decides */
    int32_t i3 = sat16f(a3, f, 1u << 22);
    D(9) = (uint32_t)i1; D(10) = (uint32_t)i2; D(11) = (uint32_t)i3;
    int32_t z = a3;
    if (z < 0) { *f |= 1u << 18; z = 0; } else if (z > 0xFFFF) { *f |= 1u << 18; z = 0xFFFF; }
    D(16) = D(17); D(17) = D(18); D(18) = D(19); D(19) = (uint32_t)z;
    uint32_t q = dividef(k->h, (uint32_t)z, f);
    int64_t sx = mul32(i1, (int32_t)q) + k->ofx, sy = mul32(i2, (int32_t)q) + k->ofy;
    sx = widescreen_x(sx, k->ofx);
    mac0f(sx, f); mac0f(sy, f);
    int32_t x = (int32_t)(sx >> 16), y = (int32_t)(sy >> 16);
    if (x < -0x400) { *f |= 1u << 14; x = -0x400; } else if (x > 0x3FF) { *f |= 1u << 14; x = 0x3FF; }
    if (y < -0x400) { *f |= 1u << 13; y = -0x400; } else if (y > 0x3FF) { *f |= 1u << 13; y = 0x3FF; }
    D(12) = D(13); D(13) = D(14);
    D(14) = ((uint32_t)y & 0xFFFF) << 16 | ((uint32_t)x & 0xFFFF);
    if (gte_note_on) { subpx_note(D(14), sx, sy, D(19)); exact_push(sx, sy, (int32_t)D(19)); }
    if (last) {
        int64_t m0 = mul32(k->dqa, fog_q(q)) + k->dqb;
        mac0f(m0, f);
        D(24) = (uint32_t)(int32_t)m0;
        int64_t ir0 = m0 >> 12;
        if (ir0 < 0) { *f |= 1u << 12; ir0 = 0; } else if (ir0 > 0x1000) { *f |= 1u << 12; ir0 = 0x1000; }
        D(8) = (uint32_t)ir0;
    }
}

#define GTE_CHECK_BEGIN
#define GTE_CHECK_END(cmd)

static void gte_rtps_s1(CPUState *cpu)
{
    GTE_CHECK_BEGIN
    PROF_IN(1);
    if (!s_unr_ready) unr_init();
    g_gte_ops++;
    RtpCtx k; rtp_ctx(cpu, &k);
    uint32_t f = 0;
    rtp_s1(cpu, &k, 0, 1, &f);
    if (f & 0x7F87E000u) f |= 0x80000000u;
    C(31) = f;
    PROF_OUT();
    GTE_CHECK_END(0x00080001u)
}

static void gte_rtpt_s1(CPUState *cpu)
{
    GTE_CHECK_BEGIN
    PROF_IN(1);
    if (!s_unr_ready) unr_init();
    g_gte_ops++;
    RtpCtx k; rtp_ctx(cpu, &k);
    uint32_t f = 0;
    rtp_s1(cpu, &k, 0, 0, &f); rtp_s1(cpu, &k, 1, 0, &f); rtp_s1(cpu, &k, 2, 1, &f);
    if (f & 0x7F87E000u) f |= 0x80000000u;
    C(31) = f;
    PROF_OUT();
    GTE_CHECK_END(0x00080030u)
}

/* ---- register access ---- */
static uint32_t gte_read_data(CPUState *cpu, uint8_t reg)
{
    reg &= 31;
    switch (reg) {
    case 1: case 3: case 5: case 8: case 9: case 10: case 11:
        return (uint32_t)(int32_t)(int16_t)D(reg);
    case 7: case 16: case 17: case 18: case 19:
        return D(reg) & 0xFFFF;
    case 15: return D(14);
    case 28: case 29: {
        uint32_t r = 0;
        _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) {
            int32_t v = IR(cpu, i + 1) >> 7;
            r |= (uint32_t)(v < 0 ? 0 : v > 0x1F ? 0x1F : v) << (5 * i);
        }
        return r;
    }
    case 31: {
        uint32_t v = D(30), n = 0, sign = v >> 31;
        while (n < 32 && ((v >> (31 - n)) & 1) == sign) n++;
        return n;
    }
    }
    return D(reg);
}

static void gte_write_data(CPUState *cpu, uint8_t reg, uint32_t v)
{
    reg &= 31;
    switch (reg) {
    case 15: D(12) = D(13); D(13) = D(14); D(14) = v; return;    /* SXYP pushes the FIFO */
    case 28:
        D(28) = v & 0x7FFF;
        D(9) = (v & 0x1F) << 7; D(10) = ((v >> 5) & 0x1F) << 7; D(11) = ((v >> 10) & 0x1F) << 7;
        return;
    case 29: case 31: return;                                      /* read-only */
    }
    D(reg) = v;
}

static uint32_t gte_read_ctrl(CPUState *cpu, uint8_t reg)
{
    reg &= 31;
    switch (reg) {
    case 4: case 12: case 20: case 26: case 27: case 29: case 30:
        return (uint32_t)(int32_t)(int16_t)C(reg);
    }
    return C(reg);
}

static void gte_write_ctrl(CPUState *cpu, uint8_t reg, uint32_t v)
{
    reg &= 31;
    if (reg == 31) { v &= 0x7FFFF000u; if (v & 0x7F87E000u) v |= 0x80000000u; }
    C(reg) = v;
}

/* Precision (PGXP-style) hook: unused, the VU0 GTE will keep sub-pixel results itself. */


/* ---- the game's interface ------------------------------------------------ */
/* RTPT on a vertex group as the game stores it (five words: x0y0 x1y1 x2y2
 * z0|z1<<16 z2), with the register reads the game does after it: exactly the
 * same as the six MTC2s, the RTPT and the nine MFC2s, without the calls.
 * out: SXY0..2, SZ1..3, IR0 (sign-extended). */
/* ---- fast vertex groups (native build, enhancements on) -------------------
 * gte_rtpt_group_fast: the same results as gte_rtpt_group computed on VU0 in
 * floating point, plus each vertex's sub-pixel fraction (frac: fx | fy << 4 |
 * 0x100). Screen positions agree with the GTE to within a pixel; the game
 * only draws them, so this is used for terrain when the platform turns it on
 * (gte_fast_on) and never in the reference build. */
int gte_fast_on;
void gte_rtpt_group(const uint32_t g[5], uint32_t out[7]);

/* Packet side channel: the sub-pixel fractions of a polygon's vertices,
 * noted by the game code that writes the packet, under the address of its
 * first command word. The GS backend asks for them by the address the GPU
 * list walk is at, so no value lookup (and no collision) is involved. */
#define PKT_BITS 14
static struct { uint32_t addr; uint8_t gen, n; uint8_t f[4]; } s_pkt_frac[1 << PKT_BITS];

void gte_packet_note(uint32_t cmd_addr, const uint16_t *frac, int n)
{
    cmd_addr &= 0x00FFFFFFu;
    const uint32_t h = (cmd_addr >> 2) & ((1u << PKT_BITS) - 1);
    for (int i = 0; i < n; i++) if (!(frac[i] & 0x100)) { s_pkt_frac[h].addr = 0; return; }
    s_pkt_frac[h].addr = cmd_addr;
    s_pkt_frac[h].gen = subpx_gen;
    s_pkt_frac[h].n = (uint8_t)n;
    for (int i = 0; i < n; i++) s_pkt_frac[h].f[i] = (uint8_t)frac[i];
}

/* 1 and the fractions (1/16 px) for vertex i of the polygon whose first
 * command word is at cmd_addr, if noted for the list being drawn. */
int gte_packet_frac(uint32_t cmd_addr, int i, int *fx, int *fy)
{
    cmd_addr &= 0x00FFFFFFu;
    const uint32_t h = (cmd_addr >> 2) & ((1u << PKT_BITS) - 1);
    if (!gte_subpixel_on || s_pkt_frac[h].addr != cmd_addr || (uint8_t)(subpx_gen - s_pkt_frac[h].gen) > 2 || i >= s_pkt_frac[h].n)
        return 0;
    *fx = s_pkt_frac[h].f[i] & 15;
    *fy = s_pkt_frac[h].f[i] >> 4;
    return 1;
}

#ifdef _EE
static float s_fast[8][4] __attribute__((aligned(16)));
static uint32_t s_fast_key[10];

static void fast_setup(CPUState *cpu)
{
    const uint32_t key[10] = { C(0), C(1), C(2), C(3), C(4), C(5), C(6), C(7), C(24) ^ (C(26) << 7), C(25) ^ (uint32_t)gte_x_squeeze };
    if (!memcmp(key, s_fast_key, sizeof key)) return;
    memcpy(s_fast_key, key, sizeof key);
    const float k = 1.0f / 4096.0f;
    const int32_t r[9] = { lo16(C(0)), hi16(C(0)), lo16(C(1)), hi16(C(1)), lo16(C(2)), hi16(C(2)), lo16(C(3)), hi16(C(3)), lo16(C(4)) };
    for (int col = 0; col < 3; col++) {          /* columns of R: vf20..vf22 */
        s_fast[col][0] = r[col] * k; s_fast[col][1] = r[3 + col] * k; s_fast[col][2] = r[6 + col] * k; s_fast[col][3] = 0;
    }
    s_fast[3][0] = (float)(int32_t)C(5); s_fast[3][1] = (float)(int32_t)C(6); s_fast[3][2] = (float)(int32_t)C(7); s_fast[3][3] = 0;
    s_fast[4][0] = (float)(uint16_t)C(26); s_fast[4][1] = s_fast[4][2] = s_fast[4][3] = 0;            /* h */
    s_fast[5][0] = (float)gte_x_squeeze / 65536.0f; s_fast[5][1] = 1.0f; s_fast[5][2] = s_fast[5][3] = 1.0f;
    s_fast[6][0] = (float)(int32_t)C(24) / 65536.0f + 2048.0f; s_fast[6][1] = (float)(int32_t)C(25) / 65536.0f + 2048.0f;
    s_fast[6][2] = s_fast[6][3] = 0;
    s_fast[7][0] = 32767.0f; s_fast[7][1] = 32767.0f; s_fast[7][2] = 1e9f; s_fast[7][3] = 131071.0f / 65536.0f;   /* limits */
}

static void fast_group(CPUState *cpu, const uint32_t g[5], uint32_t out[7], uint16_t frac[3], int load);

void gte_rtpt_group_fast(const uint32_t g[5], uint32_t out[7], uint16_t frac[3])
{
    CPUState *cpu = &g_gte_regs;
    fast_setup(cpu);
    fast_group(cpu, g, out, frac, 1);
}

/* A whole vertex stream (count vertices in 5-word groups of three) projected
 * into the game's projected-vertex records (16 bytes: SXY, SZ, IR0), with the
 * fractions: one set-up for all of it. */
void gte_project_stream_fast(const uint32_t *src, int32_t count, uint32_t *dst, uint16_t *frac, int max_slots)
{
    CPUState *cpu = &g_gte_regs;
    fast_setup(cpu);
    int load = 1, slot = 0;
    do {
        uint32_t out[7];
        if (slot + 3 > max_slots) break;
        fast_group(cpu, src, out, &frac[slot], load);
        load = 0;
        for (int c = 0; c < 3; c++) { dst[4 * c] = out[c]; dst[4 * c + 1] = out[3 + c]; dst[4 * c + 2] = out[6]; }
        src += 5; dst += 12; slot += 3; count -= 3;
    } while (count > 0);
}

static void fast_group(CPUState *cpu, const uint32_t g[5], uint32_t out[7], uint16_t frac[3], int load)
{
    static int32_t vin[3][4] __attribute__((aligned(16)));
    static float view[3][4] __attribute__((aligned(16)));
    static int32_t fix[3][4] __attribute__((aligned(16)));
    static float qs[3][4] __attribute__((aligned(16)));
    vin[0][0] = (int16_t)g[0]; vin[0][1] = (int16_t)(g[0] >> 16); vin[0][2] = (int16_t)g[3];
    vin[1][0] = (int16_t)g[1]; vin[1][1] = (int16_t)(g[1] >> 16); vin[1][2] = (int16_t)(g[3] >> 16);
    vin[2][0] = (int16_t)g[2]; vin[2][1] = (int16_t)(g[2] >> 16); vin[2][2] = (int16_t)g[4];
    if (load) __asm__ volatile(
        "lqc2 $vf20, 0x00(%0)\n"
        "lqc2 $vf21, 0x10(%0)\n"
        "lqc2 $vf22, 0x20(%0)\n"
        "lqc2 $vf23, 0x30(%0)\n"
        "lqc2 $vf24, 0x40(%0)\n"
        "lqc2 $vf25, 0x50(%0)\n"
        "lqc2 $vf26, 0x60(%0)\n"
        "lqc2 $vf27, 0x70(%0)\n"
        "vsub.xyzw $vf28, $vf0, $vf27\n"          /* -limits */
        : : "r"(s_fast) : "memory");
    for (int i = 0; i < 3; i++) {
        __asm__ volatile(
            "lqc2        $vf11, 0(%0)\n"
            "vitof0.xyz  $vf11, $vf11\n"
            "vmulax.xyz  $ACC, $vf20, $vf11\n"
            "vmadday.xyz $ACC, $vf21, $vf11\n"
            "vmaddaz.xyz $ACC, $vf22, $vf11\n"
            "vmaddw.xyz  $vf12, $vf23, $vf0\n"     /* view = R v + T */
            "vmini.xy    $vf13, $vf12, $vf27\n"    /* IR1, IR2 saturate */
            "vmax.xy     $vf13, $vf13, $vf28\n"
            "vdiv        $Q, $vf24x, $vf12z\n"     /* h / z */
            "vwaitq\n"
            "vaddq.x     $vf14, $vf0, $Q\n"
            "vminiw.x    $vf14, $vf14, $vf27\n"   /* GTE divide limit (0x1FFFF/65536) */
            "vmulx.xy    $vf15, $vf13, $vf14\n"
            "vmul.xy     $vf15, $vf15, $vf25\n"    /* widescreen squeeze */
            "vadd.xy     $vf15, $vf15, $vf26\n"    /* + offset + 2048 */
            "vftoi4.xy   $vf15, $vf15\n"
            "sqc2        $vf12, 0(%1)\n"
            "sqc2        $vf15, 0(%2)\n"
            "sqc2        $vf14, 0(%3)\n"
            : : "r"(vin[i]), "r"(view[i]), "r"(fix[i]), "r"(qs[i]) : "memory");
    }
    for (int i = 0; i < 3; i++) {
        const float z = view[i][2];
        int32_t sz = z <= 0.0f ? 0 : z >= 65535.0f ? 0xFFFF : (int32_t)z;
        int32_t x16 = fix[i][0], y16 = fix[i][1];
        if (z <= 0.0f) { x16 = y16 = 2048 * 16; }         /* (behind: the GTE gives the offset) */
        int32_t x = (x16 >> 4) - 2048, y = (y16 >> 4) - 2048;
        if (x < -0x400) x = -0x400; else if (x > 0x3FF) x = 0x3FF;
        if (y < -0x400) y = -0x400; else if (y > 0x3FF) y = 0x3FF;
        out[i] = ((uint32_t)y & 0xFFFF) << 16 | ((uint32_t)x & 0xFFFF);
        out[3 + i] = (uint32_t)sz;
        frac[i] = (uint16_t)(0x100 | (x16 & 15) | (y16 & 15) << 4);
        if (gte_note_on) subpx_note(out[i], (int64_t)x16 << 12, (int64_t)y16 << 12, (uint32_t)sz);
    }
    /* depth cue from the last vertex, as RTPT */
    uint32_t q = (uint32_t)(qs[2][0] * 65536.0f);
    if (q > 0x1FFFF) q = 0x1FFFF;
    int64_t m0 = mul32((int16_t)C(27), fog_q(q)) + (int32_t)C(28);
    int64_t ir0 = m0 >> 12;
    if (ir0 < 0) ir0 = 0; else if (ir0 > 0x1000) ir0 = 0x1000;
    out[6] = (uint32_t)ir0;
    /* the GTE registers the game may look at afterwards */
    D(12) = out[0]; D(13) = out[1]; D(14) = out[2];
    D(16) = D(19); D(17) = out[3]; D(18) = out[4]; D(19) = out[5];
    D(8) = (uint32_t)ir0; D(24) = (uint32_t)(int32_t)m0;
}
#else
void gte_rtpt_group_fast(const uint32_t g[5], uint32_t out[7], uint16_t frac[3])
{
    gte_rtpt_group(g, out);
    frac[0] = frac[1] = frac[2] = 0;
}
void gte_project_stream_fast(const uint32_t *src, int32_t count, uint32_t *dst, uint16_t *frac, int max_slots)
{
    int slot = 0;
    do {
        uint32_t out[7];
        if (slot + 3 > max_slots) break;
        gte_rtpt_group(src, out);
        frac[slot] = frac[slot + 1] = frac[slot + 2] = 0;
        for (int c = 0; c < 3; c++) { dst[4 * c] = out[c]; dst[4 * c + 1] = out[3 + c]; dst[4 * c + 2] = out[6]; }
        src += 5; dst += 12; slot += 3; count -= 3;
    } while (count > 0);
}
#endif

/* The sub-pixel fraction of a value projected for the list being built:
 * 0x100 | fx | fy << 4, or 0 if unknown. For game code that places corners
 * at whole-pixel offsets from a projected point. */
uint32_t gte_value_frac(uint32_t xy)
{
    const uint32_t h = (xy * 2654435761u) >> (32 - SUBPX_BITS);
    if (!gte_note_on || subpx[h].key != xy || (uint8_t)(subpx_gen - subpx[h].gen) > 2) return 0;
    return 0x100u | subpx[h].fx | (uint32_t)subpx[h].fy << 4;
}

/* Everything the GS backend wants about a polygon's vertices, in one call:
 * sub-pixel fractions (from the packet side channel, else by value) and the
 * largest terrain depth (-1 unless every vertex is a terrain vertex).
 * Returns how many vertices have fractions, with a mask of which (bits 4-7)
 * and 0x100 when they came from the packet side channel. */
int gte_poly_notes(uint32_t cmd_addr, const uint32_t *xy, int n, int *fx, int *fy, int *zmax)
{
    int found = 0, zm = 0, all_terrain = 1, mask = 0;
    int by_packet = 0;
    if (cmd_addr) {
        const uint32_t a = cmd_addr & 0x00FFFFFFu, h = (a >> 2) & ((1u << PKT_BITS) - 1);
        by_packet = gte_subpixel_on && s_pkt_frac[h].addr == a && (uint8_t)(subpx_gen - s_pkt_frac[h].gen) <= 2 &&
                    s_pkt_frac[h].n >= n;
        if (by_packet)
            for (int i = 0; i < n; i++) { fx[i] = s_pkt_frac[h].f[i] & 15; fy[i] = s_pkt_frac[h].f[i] >> 4; }
    }
    for (int i = 0; i < n; i++) {
        const uint32_t h = (xy[i] * 2654435761u) >> (32 - SUBPX_BITS);
        const int hit = subpx[h].key == xy[i] && (uint8_t)(subpx_gen - subpx[h].gen) <= 2;
        if (!by_packet && hit && gte_subpixel_on) { fx[i] = subpx[h].fx; fy[i] = subpx[h].fy; found++; mask |= 1 << i; }
        if (hit && subpx[h].terrain) { if (subpx[h].z > zm) zm = subpx[h].z; }
        else all_terrain = 0;
    }
    *zmax = all_terrain ? zm : -1;
    /* count, which vertices (bits 4..7), 0x100: all from the packet side channel */
    return by_packet ? n | 0xF0 | 0x100 : found | mask << 4;
}

/* NCLIP of three screen points as MTC2 12/13/14 + NCLIP + MFC2 24 would do. */
int32_t gte_nclip3(uint32_t s0, uint32_t s1, uint32_t s2)
{
    CPUState *cpu = &g_gte_regs;
    D(12) = s0; D(13) = s1; D(14) = s2;
    gte_execute(cpu, 0x1400006);
    return (int32_t)D(24);
}

void gte_rtpt_group(const uint32_t g[5], uint32_t out[7])
{
    CPUState *cpu = &g_gte_regs;
    D(0) = g[0]; D(2) = g[1]; D(4) = g[2];
    D(1) = g[3]; D(3) = g[3] >> 16; D(5) = g[4];
    gte_rtpt_s1(cpu);
    out[0] = D(12); out[1] = D(13); out[2] = D(14);
    out[3] = D(17) & 0xFFFF; out[4] = D(18) & 0xFFFF; out[5] = D(19) & 0xFFFF;
    out[6] = (uint32_t)(int32_t)(int16_t)D(8);
}

uint32_t gte_mfc2(uint32_t reg)              { return gte_read_data(&g_gte_regs, (uint8_t)reg); }
void     gte_mtc2(uint32_t reg, uint32_t v)  { gte_write_data(&g_gte_regs, (uint8_t)reg, v); }
uint32_t gte_cfc2(uint32_t reg)              { return gte_read_ctrl(&g_gte_regs, (uint8_t)reg); }
void     gte_ctc2(uint32_t reg, uint32_t v)  { gte_write_ctrl(&g_gte_regs, (uint8_t)reg, v); }
void gte_op(uint32_t command)
{
    ZONE(Z_GTE);
    /* RTPS / RTPT with sf=1, lm=0 (all the game uses) take the direct paths */
    const uint32_t op = command & 0x3F, sf = (command >> 19) & 1, lm = (command >> 10) & 1;
    if (op == 0x01 && sf && !lm) gte_rtps_s1(&g_gte_regs);
    else if (op == 0x30 && sf && !lm) gte_rtpt_s1(&g_gte_regs);
    else gte_execute(&g_gte_regs, command);
}
