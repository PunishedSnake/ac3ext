/*
 * ps1_gte.h - the PS1's geometry coprocessor, command by command, every flag
 * and saturation: what the game's geometry (game/logic/geom.h) is held
 * against (tools/tests/geom.c). It was the port's own until December 2026,
 * checked there against the recompiled game and upstream's decompilation.
 * Commands on a register file; no part of the game or its renderer.
 */
#include <stdint.h>
#include <stdlib.h>
extern int32_t g_view_squeeze, g_haze_shift;

/* The register file (32 data + 32 control registers). Named CPUState so the
 * command code below keeps its original shape. */
typedef struct { uint32_t gte_data[32]; uint32_t gte_ctrl[32]; } CPUState;
static uint32_t g_gte_file[64];
#define g_gte_regs (*(CPUState *)g_gte_file)

#define D(i) (cpu->gte_data[i])
#define C(i) (cpu->gte_ctrl[i])

static uint8_t  s_unr[0x101];
static int      s_unr_ready;

static int clz16(uint32_t v) { return __builtin_clz(v) - 16; }      /* (v: 1 to FFFFh) */
static void unr_init(void)
{
    for (int i = 0; i < 0x101; i++) {
        int v = (0x40000 / (i + 0x100) + 1) / 2 - 0x101;
        s_unr[i] = (uint8_t)(v < 0 ? 0 : v);
    }
    s_unr_ready = 1;
}

static int16_t lo16(uint32_t v) { return (int16_t)(v & 0xFFFF); }
static int16_t hi16(uint32_t v) { return (int16_t)(v >> 16); }

#define GTE_INLINE static inline __attribute__((always_inline))
/* Control registers: matrices 0 = rotation (ctrl 0-4), 1 = light (8-12), 2 = light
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

GTE_INLINE int64_t mul32(int32_t a, int32_t b) { return (int64_t)a * b; }

/* ---- UNR division (perspective) ---- */
/* (the port's own two: the picture's squeeze, the haze pushed out) */
static inline int32_t fog_q(uint32_t q) { return (int32_t)(q << g_haze_shift); }
static inline int64_t widescreen_x(int64_t sx, int32_t ofx) { return g_view_squeeze == 0x10000 ? sx : (((sx - ofx) * g_view_squeeze) >> 16) + ofx; }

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

static void gte_execute(CPUState *cpu, uint32_t cmd)
{
    if (!s_unr_ready) unr_init();
    int sf = (cmd >> 19) & 1, lm = (cmd >> 10) & 1;
    uint32_t flv = 0, *fl = &flv;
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
    default: abort();
    }
    if (flv & 0x7F87E000u) flv |= 0x80000000u;
    C(31) = flv;
}

static void     gte_op_slow(uint32_t command) { gte_execute(&g_gte_regs, command); }
static uint32_t gte_sign_bits(uint32_t v)      /* LZCS to LZCR */
{
    v ^= (uint32_t)((int32_t)v >> 31);
    return v ? (uint32_t)__builtin_clz(v) : 32;
}
