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
#include "ac3/gte_ks.h"

/* The register file (32 data + 32 control registers). Named CPUState so the
 * command code below keeps its original shape. */
typedef struct { uint32_t gte_data[32]; uint32_t gte_ctrl[32]; } CPUState;
/* The register file is shared with the game's inline MTC2/MFC2/CFC2/CTC2
 * (logic/port.h): data registers 0-31, then control registers. */
uint32_t g_gte_file[64] __attribute__((aligned(16)));
#define g_gte_regs (*(CPUState *)g_gte_file)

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

#include "gte/gte_notes.c"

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
        m[i] = ((int64_t)vec_t(cpu, 0, i) * 4096) + (int64_t)(mat(cpu, 0, i, 0) * vx)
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
        int64_t t = cv < 3 ? ((int64_t)vec_t(cpu, cv, i) * 4096) : 0;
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
        int64_t v = mac_check(fl, i + 1, ((int64_t)vec_t(cpu, 2, i) * 4096) - m[i]) >> sh;
        int32_t ir = ir_sat(fl, i + 1, (int32_t)v, 0);
        t[i] = mul32(ir, IR(cpu, 0)) + m[i];
    }
    set_mac_ir(fl, cpu, t, sf, lm);
    push_color(fl, cpu);
}

GTE_INLINE void color_ir(CPUState *cpu, int64_t out[3])        /* [R*IR1, G*IR2, B*IR3] << 4 */
{
    uint32_t rgb = D(6);
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) out[i] = (int64_t)((int32_t)((rgb >> (8 * i)) & 0xFF) * IR(cpu, i + 1)) * 16;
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

/* Every command, for a given command word: inlined into gte_execute_impl
 * (any word) and into each gte_k_ function (one word, its fields constant:
 * no decoding, the flag branches folded). */
GTE_INLINE void gte_exec_k(CPUState *cpu, uint32_t cmd)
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
        interpolate(fl, cpu, (int64_t)IR(cpu, 1) * 4096, (int64_t)IR(cpu, 2) * 4096, (int64_t)IR(cpu, 3) * 4096, sf, lm);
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
        _Pragma("GCC unroll 3") for (int i = 0; i < 3; i++) m[i] = ((int64_t)(int32_t)D(25 + i) * (1 << sh)) + mul32(IR(cpu, 0), IR(cpu, i + 1));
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
static void gte_execute_impl(CPUState *cpu, uint32_t cmd) { gte_exec_k(cpu, cmd); }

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
    k->t[0] = (int64_t)(int32_t)C(5) * 4096; k->t[1] = (int64_t)(int32_t)C(6) * 4096; k->t[2] = (int64_t)(int32_t)C(7) * 4096;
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
#include "gte/gte_native.c"

/* NCLIP of three screen points as MTC2 12/13/14 + NCLIP + MFC2 24 would do. */
int32_t gte_nclip3(uint32_t s0, uint32_t s1, uint32_t s2)
{
    CPUState *cpu = &g_gte_regs;
    D(12) = s0; D(13) = s1; D(14) = s2;
    extern void gte_k_1400006(void);
    gte_k_1400006();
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

/* The registers with side effects or packed reads (logic/port.h inlines the rest) */
uint32_t gte_mfc2_slow(uint32_t reg)             { return gte_read_data(&g_gte_regs, (uint8_t)reg); }
void     gte_mtc2_slow(uint32_t reg, uint32_t v) { gte_write_data(&g_gte_regs, (uint8_t)reg, v); }
void     gte_ctc2_slow(uint32_t reg, uint32_t v) { gte_write_ctrl(&g_gte_regs, (uint8_t)reg, v); }
#ifdef AC3_TEST_SCRIPT
uint32_t g_gte_op_count[64];
uint32_t g_gte_site[512][3];   /* (test builds) return address, command, count */
#endif
uint32_t g_geometry_route[10];
void gte_op_slow(uint32_t command)
{
    ++g_geometry_route[0];
    ZONE(Z_GTE);
#ifdef AC3_TEST_SCRIPT
    g_gte_op_count[command & 0x3F]++;
    {   /* (who: by return address and command, for prof.c's dump) */
        const uint32_t ra = (uint32_t)(uintptr_t)__builtin_return_address(0);
        uint32_t h = ((ra >> 2) ^ (command & 0x3F) * 0x9E37u) & 511u;
        for (int k = 0; k < 512; ++k, h = (h + 1) & 511u)
            if (g_gte_site[h][0] == ra && g_gte_site[h][1] == (command & 0x3F)) { g_gte_site[h][2]++; break; }
            else if (!g_gte_site[h][0]) { g_gte_site[h][0] = ra; g_gte_site[h][1] = command & 0x3F; g_gte_site[h][2] = 1; break; }
    }
#endif
    /* RTPS / RTPT with sf=1, lm=0 (all the game uses) take the direct paths */
    const uint32_t op = command & 0x3F, sf = (command >> 19) & 1, lm = (command >> 10) & 1;
    if (op == 0x01 && sf && !lm) gte_rtps_s1(&g_gte_regs);
    else if (op == 0x30 && sf && !lm) gte_rtpt_s1(&g_gte_regs);
    else gte_execute(&g_gte_regs, command);
}

/* ---- the native GTE: one function per command word the game uses ----
 * logic/port.h's gte_op calls these directly when its command is a
 * constant (every call site): the command's fields are known, so nothing is
 * decoded and only its own arithmetic and flags remain. Bit-exact: test
 * builds run the general path on a copy of the registers after each one and
 * compare all 64 (AC3_NO_GTE_CHECK to leave that out). */
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_PROF_NATIVE) && !defined(AC3_NO_GTE_CHECK)
#define GTE_K_CHECK 1
#undef rt_log
void rt_log(const char *fmt, ...);   /* (the platform's log, not stderr) */
uint32_t g_gte_k_checked, g_gte_k_mismatch;
#endif
/* NCS and NCT as used by model lighting (sf=1, lm=1). The first
 * matrix has no translation. Three signed 16-bit products cannot overflow
 * a 44-bit MAC, but can exceed 32 bits before the shift. Only the clamped
 * IRs and flags survive into the colour stage. Keep the general arithmetic
 * and its overflow handling for the translated colour matrix. */
int g_gte_model_light = 1;
int g_light_reuse = 1;
int g_native_origins = 1;
/* Terrain uses the rotation matrix, V0 and translation with a 12-bit
 * shift. Keep the MAC overflow and IR saturation visible to the caller. */
static inline void terrain_origin(CPUState *cpu)
{
    const int32_t x = lo16(D(0)), y = hi16(D(0)), z = lo16(D(1));
    uint32_t flags = 0;
    ++g_geometry_route[4];
    ++g_gte_ops;
#ifndef _EE
    ++g_gte_hist[0x12];
#endif
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; ++i) {
        const int64_t dot = (int64_t)(mat(cpu,0,i,0)*x) + mat(cpu,0,i,1)*y + mat(cpu,0,i,2)*z;
        const int64_t v = mac_check(&flags, i+1, (int64_t)(int32_t)C(5+i)*4096 + dot) >> 12;
        D(25+i) = (uint32_t)v;
        D(9+i) = (uint32_t)ir_sat(&flags, i+1, (int32_t)v, 0);
    }
    C(31) = flags | ((flags & 0x7F87E000u) ? 0x80000000u : 0);
}
GTE_INLINE void model_light_stage(CPUState *cpu, uint32_t *flags, int vertex)
{
    const int32_t x = lo16(D(2 * vertex)), y = hi16(D(2 * vertex)), z = lo16(D(2 * vertex + 1));
    int32_t light[3];
    _Pragma("GCC unroll 3") for (int i = 0; i < 3; ++i) {
        const int64_t dot = (int64_t)(mat(cpu, 1, i, 0) * x) + (mat(cpu, 1, i, 1) * y) + (mat(cpu, 1, i, 2) * z);
        light[i] = ir_sat(flags, i + 1, (int32_t)(dot >> 12), 1);
    }
    mat_vec(flags, cpu, 2, light[0], light[1], light[2], 1, 1, 1);
}

/* NCS and NCT depend on C8..C20, constant for one native Lit list.
 * Tag actual normal values, not guest addresses or normal indices. */
int g_light_list_cache = 1;
uint32_t g_light_list_hits, g_light_list_misses;
typedef struct {
    uint32_t epoch, xy, z, flags, rgb, mac[3], ir[3];
} LightResult;
static LightResult s_lights[64];
static uint32_t s_light_list;

void gte_light_list(int begin)
{
    static uint32_t epoch;
    if (!begin || !g_light_list_cache || !g_light_reuse) {
        s_light_list = 0;
        return;
    }
    if (!++epoch) {
        memset(s_lights, 0, sizeof s_lights);
        epoch = 1;
    }
    s_light_list = epoch;
}

static void model_light_vertex(CPUState *cpu, uint32_t *flags, int vertex)
{
    if (!s_light_list) {
        model_light_stage(cpu, flags, vertex);
        push_color(flags, cpu);
        return;
    }
    const uint32_t xy = D(2 * vertex), z = D(2 * vertex + 1) & 65535u;
    LightResult *e = &s_lights[((xy ^ (z * 65537u)) * 0x9E3779B1u) >> 26];
    if (e->epoch == s_light_list && e->xy == xy && e->z == z) {
        D(20) = D(21);
        D(21) = D(22);
        D(22) = (D(6) & 0xFF000000u) | e->rgb;
        for (int i = 0; i < 3; ++i) {
            D(25 + i) = e->mac[i];
            D(9 + i) = e->ir[i];
        }
        ++g_light_list_hits;
        ++g_geometry_route[3];
    } else {
        /* Cache only this normal's saturation flags, never the running
         * union from the first two vertices of a triple. */
        uint32_t own = 0;
        model_light_stage(cpu, &own, vertex);
        push_color(&own, cpu);
        e->epoch = s_light_list;
        e->xy = xy;
        e->z = z;
        e->flags = own;
        e->rgb = D(22) & 0xFFFFFFu;
        for (int i = 0; i < 3; ++i) {
            e->mac[i] = D(25 + i);
            e->ir[i] = D(9 + i);
        }
        ++g_light_list_misses;
    }
    *flags |= e->flags;
}

static void model_light(CPUState *cpu, int count)
{
    uint32_t flags = 0;
    ++g_gte_ops;
#ifndef _EE
    ++g_gte_hist[count == 3 ? 0x20 : 0x1E];
#endif
    g_geometry_route[2] += count;
    model_light_vertex(cpu, &flags, 0);
    for (int v = 1; v < count; ++v) {
        /* Adjacent identical normals have identical MAC, IR and flags.
         * Advance the RGB FIFO even when both matrix products are reused. */
        if (g_light_reuse && D(2*v) == D(2*v-2) && lo16(D(2*v+1)) == lo16(D(2*v-1))) {
            D(20) = D(21); D(21) = D(22);
            ++g_geometry_route[3];
        } else model_light_vertex(cpu, &flags, v);
    }
    C(31) = flags | ((flags & 0x7F87E000u) ? 0x80000000u : 0);
}

/* Fixed-format render operations. The translated callers can observe the
 * last MAC, IR, flags and FIFO even when all draw output is native. */
int g_native_fixed = 1;
GTE_INLINE void native_fixed(CPUState *cpu, uint32_t cmd)
{
    uint32_t flags = 0;
    ++g_gte_ops;
#ifndef _EE
    ++g_gte_hist[cmd & 63];
#endif
    const int op = cmd & 63, shift = (cmd & 0x80000) ? 12 : 0;
    if (op == 6) {
        /* Projected coordinates normally fit eleven bits. Keep the wide
         * determinant for callers which write full halfwords to SXY. */
        const int x0=lo16(D(12)), y0=hi16(D(12)), x1=lo16(D(13)), y1=hi16(D(13));
        const int x2=lo16(D(14)), y2=hi16(D(14));
        const int64_t area = mul32(x1-x0,y2-y0) - mul32(x2-x0,y1-y0);
        D(24) = (uint32_t)mac0_check(&flags,area);
        ++g_geometry_route[9];
    } else if (op == 0x12 && cmd == 0x4DA412u) {
        /* Colour matrix, IR vector and background. Snapshot IR before
         * writing any row. Translation can overflow the 44-bit MAC. */
        mat_vec(&flags,cpu,2,IR(cpu,1),IR(cpu,2),IR(cpu,3),1,1,1);
        ++g_geometry_route[5];
    } else if (op == 0x1b) {
        model_light_stage(cpu,&flags,0);
        /* NCCS has one FIFO shift after modulation. Undoing a push would
         * lose RGB0, so this path uses the no-push light stage. */
        _Pragma("GCC unroll 3") for (int i=0;i<3;i++) {
            const int a = (IR(cpu,i+1) * (int)((D(6) >> (8*i)) & 255)) >> 8;
            D(25+i) = (uint32_t)a;
            D(9+i) = (uint32_t)ir_sat(&flags,i+1,a,1);
        }
        push_color(&flags,cpu);
        ++g_geometry_route[2];
    } else if (op == 0x11 || op == 0x29) {
        /* INTPL and DCPL share the signed far-colour interpolation. */
        int64_t base[3];
        _Pragma("GCC unroll 3") for (int i=0;i<3;i++) {
            const int scale = op == 0x11 ? 4096 : (int)((D(6) >> (8*i)) & 255)*16;
            base[i] = IR(cpu,i+1)*scale;
        }
        interpolate(&flags,cpu,base[0],base[1],base[2],1,0);
        ++g_geometry_route[7];
    } else if (op == 0x28 || op == 0x3d || op == 0x3e || op == 0x0c) {
        const int ir[3] = {IR(cpu,1),IR(cpu,2),IR(cpu,3)};
        _Pragma("GCC unroll 3") for (int i=0;i<3;i++) {
            int64_t a;
            if (op == 0x0c) {
                const int j=(i+1)%3, k=(i+2)%3;
                a = (int64_t)(ir[k]*mat(cpu,0,j,j)) - ir[j]*mat(cpu,0,k,k);
            } else {
                a = ir[i]*(op == 0x28 ? ir[i] : IR(cpu,0));
                if (op == 0x3e)
                    a = mac_check(&flags,i+1,a+(int64_t)(int32_t)D(25+i)*4096);
            }
            const int v = (int)(a >> shift);
            D(25+i) = (uint32_t)v;
            D(9+i) = (uint32_t)ir_sat(&flags,i+1,v,(cmd>>10)&1);
        }
        if (op == 0x3d || op == 0x3e) push_color(&flags,cpu);
        ++g_geometry_route[9];
    } else if ((cmd & 63) == 0x12) {
        /* No translation. A signed halfword dot product fits 33 bits,
         * so MAC1..3 cannot overflow the 44-bit accumulator. */
        const unsigned v = (cmd >> 15) & 3, m = (cmd >> 17) & 3;
        const int x = v == 3 ? IR(cpu,1) : lo16(D(2*v));
        const int y = v == 3 ? IR(cpu,2) : hi16(D(2*v));
        const int z = v == 3 ? IR(cpu,3) : lo16(D(2*v+1));
        _Pragma("GCC unroll 3") for (int i=0; i<3; ++i) {
            const int64_t dot = (int64_t)(mat(cpu,m,i,0)*x) +
                                mat(cpu,m,i,1)*y + mat(cpu,m,i,2)*z;
            const int32_t a = (int32_t)(dot >> ((cmd & 0x80000) ? 12 : 0));
            D(25+i) = (uint32_t)a;
            D(9+i) = (uint32_t)ir_sat(&flags,i+1,a,(cmd>>10)&1);
        }
        ++g_geometry_route[5];
    } else if (cmd == 0x158002Du || cmd == 0x168002Eu) {
        const int four = cmd == 0x168002Eu;
        const int32_t total = (int32_t)(D(17)+D(18)+D(19)+(four ? D(16) : 0u));
        const int64_t a = mul32(lo16(C(29+four)),total);
        D(24) = (uint32_t)mac0_check(&flags,a);
        const int64_t z = a >> 12;
        if ((uint64_t)z > 65535) flags |= 1u << 18;
        D(7) = z < 0 ? 0 : z > 65535 ? 65535 : (uint32_t)z;
        ++g_geometry_route[6];
    } else if (cmd == 0x780010u || cmd == 0xF8002Au) {
        /* DPCS/DPCT. RGB bytes are already in 16.16. Subtract the
         * 12.4 value before scaling. Only the FC subtraction can wrap.
         * The final signed halfword product plus RGB fits 32 bits. */
        const int n = cmd == 0xF8002Au ? 3 : 1;
        const int fog = IR(cpu,0);
        const uint32_t code = D(6) & 0xff000000u;
        for (int k=0; k<n; ++k) {
            const uint32_t rgb = n == 1 ? D(6) : D(20+k);
            uint32_t out = code;
            _Pragma("GCC unroll 3") for (int i=0; i<3; ++i) {
                const int c = (rgb >> (8*i)) & 255;
                const int64_t delta = (int64_t)(int32_t)C(21+i) - 16*c;
                const int32_t diff = (int32_t)(mac_check(&flags,i+1,delta*4096) >> 12);
                const int a = (ir_sat(&flags,i+1,diff,0)*fog + (c<<16)) >> 12;
                const int ir = ir_sat(&flags,i+1,a,0);
                if (k == n-1) { D(25+i) = (uint32_t)a; D(9+i) = (uint32_t)ir; }
                out |= (uint32_t)col_sat(&flags,i,a>>4) << (8*i);
            }
            if (n == 1) { D(20) = D(21); D(21) = D(22); D(22) = out; }
            else D(20+k) = out;
        }
        g_geometry_route[7] += n;
    }
    C(31) = flags | ((flags & 0x7F87E000u) ? 0x80000000u : 0);
}

GTE_INLINE void gte_k_run(uint32_t cmd)
{
    ZONE(Z_GTE);
#ifdef AC3_TEST_SCRIPT
    g_gte_op_count[cmd & 0x3F]++;
#endif
#ifdef GTE_K_CHECK
    CPUState ref = g_gte_regs;
#endif
    if (cmd == 0x180001u) gte_rtps_s1(&g_gte_regs);
    else if (cmd == 0x280030u) gte_rtpt_s1(&g_gte_regs);
    else if (cmd == 0x480012u && g_native_origins && gte_fast_on) terrain_origin(&g_gte_regs);
    else if ((cmd == 0xC8041Eu || cmd == 0xD80420u) && g_gte_model_light)
        model_light(&g_gte_regs, cmd == 0xD80420u ? 3 : 1);
    /* The fixed catalogue is closed. Unknown runtime commands still
     * enter gte_op_slow. Keep each disabled route on its reference path. */
    else if (g_native_fixed && gte_fast_on &&
             ((((cmd & 63) == 0x12 && ((cmd >> 13)&3) == 3 && ((cmd >> 17)&3) < 3) || cmd == 0x4DA412u) || cmd == 0x1400006u ||
              cmd == 0x780010u || cmd == 0xF8002Au || cmd == 0x158002Du || cmd == 0x168002Eu ||
              cmd == 0x190003Du || cmd == 0x198003Du || cmd == 0x980011u || cmd == 0x680029u ||
              cmd == 0xA00428u || cmd == 0xA80428u || cmd == 0x1A8003Eu || cmd == 0x108041Bu ||
              cmd == 0x178000Cu))
        native_fixed(&g_gte_regs, cmd);
    else { ++g_geometry_route[8]; gte_exec_k(&g_gte_regs, cmd); }
#ifdef GTE_K_CHECK
    const int keep = gte_note_on;
    gte_note_on = 0;
    gte_execute_impl(&ref, cmd);
    gte_note_on = keep;
    g_gte_k_checked++;
    for (int i = 0; i < 64; i++) {
        const uint32_t a = i < 32 ? ref.gte_data[i] : ref.gte_ctrl[i - 32], b = g_gte_file[i];
        if (a != b) {
            if (g_gte_k_mismatch++ < 20) rt_log("GTE check: command %08" PRIX32 " register %d: %08" PRIX32 ", the general path %08" PRIX32 "\n", cmd, i, b, a);
            break;
        }
    }
    if (!(g_gte_k_checked & 0x3FFFF)) rt_log("GTE check: %" PRIu32 " commands, %" PRIu32 " differ\n", g_gte_k_checked, g_gte_k_mismatch);
#endif
}
#define GTE_K_DEF(x) void gte_k_##x(void) { gte_k_run(0x##x##u); }
GTE_KS(GTE_K_DEF)

/* Model scratch layout differs from terrain: separate SXY and SZ arrays.
 * Keep vf20..28 live only within this loop, as in gte_project_stream_fast. */
void gte_project_model_fast(const uint32_t *src, uint32_t groups, uint32_t *xy, uint16_t *sz, uint16_t *frac)
{
#ifdef GTE_K_CHECK
    static uint32_t checked, mismatches;
    CPUState initial = g_gte_regs;
#endif
    g_geometry_route[1] += groups;
#ifdef _EE
    CPUState *cpu = &g_gte_regs;
    fast_setup(cpu);
#endif
    for (uint32_t i = 0; i < groups; ++i) {
#ifdef _EE
        fast_group(cpu, src + 5 * i, frac + 3 * i, i == 0);
        for (int c = 0; c < 3; ++c) {
            xy[3 * i + c] = D(12+c);
            sz[3 * i + c] = (uint16_t)D(17+c);
        }
#else
        uint32_t out[7];
        gte_rtpt_group_fast(src + 5 * i, out, frac + 3 * i);
        for (int c = 0; c < 3; ++c) {
            xy[3 * i + c] = out[c];
            sz[3 * i + c] = (uint16_t)out[3 + c];
        }
#endif
    }
#ifdef GTE_K_CHECK
    CPUState result = g_gte_regs;
    g_gte_regs = initial;
    const int notes = gte_note_on;
    gte_note_on = 0;
    int bad = 0;
    for (uint32_t i = 0; i < groups; ++i) {
        uint32_t out[7];
        uint16_t f[3];
        gte_rtpt_group_fast(src + 5 * i, out, f);
        for (int c = 0; c < 3; ++c)
            bad |= xy[3 * i + c] != out[c] || sz[3 * i + c] != (uint16_t)out[3 + c] || frac[3 * i + c] != f[c];
    }
    bad |= memcmp(&result, &g_gte_regs, sizeof result) != 0;
    g_gte_regs = result;
    gte_note_on = notes;
    if (bad) ++mismatches;
    ++checked;
    if ((bad && mismatches <= 10) || checked == 1 || !(checked & 4095))
        rt_log("Model projection: %" PRIu32 " streams, %" PRIu32 " differ\n", checked, mismatches);
#endif
}
