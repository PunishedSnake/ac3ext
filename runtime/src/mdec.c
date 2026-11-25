/* MDEC: motion decoder (1F801820 command/data, 1F801824 status/control), fed by
 * DMA0 and read by DMA1. Implementation follows the psx-spx hardware notes:
 *   command 1: decode macroblocks (RLE coefficients -> dequant -> IDCT -> RGB)
 *   command 2: set quant tables (luma, or luma + chroma)
 *   command 3: set IDCT scale table (64 signed halfwords)
 * Decoding happens when a command's last parameter arrives; output is queued
 * and read word by word. Reference model in C; a VU0 path is an M3 option. */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

#define OUT_WORDS (192 * 1024)          /* 768 KB: a full 320x240x24 frame fits */

static uint32_t s_cmd, s_remaining, s_param_pos;
static uint16_t s_in[0x20000];          /* RLE halfwords of the current decode command */
static uint8_t  s_qt[128];
static int16_t  s_scale[64];
static uint32_t s_out[OUT_WORDS];
static uint32_t s_out_len, s_out_pos;
static int      s_en_in, s_en_out;
uint32_t        g_mdec_decodes;           /* decode commands completed (diagnostics) */

static const uint8_t zigzag[64] = {
     0,  1,  5,  6, 14, 15, 27, 28,  2,  4,  7, 13, 16, 26, 29, 42,
     3,  8, 12, 17, 25, 30, 41, 43,  9, 11, 18, 24, 31, 40, 44, 53,
    10, 19, 23, 32, 39, 45, 52, 54, 20, 22, 33, 38, 46, 51, 55, 60,
    21, 34, 37, 47, 50, 56, 59, 61, 35, 36, 48, 49, 57, 58, 62, 63 };
static uint8_t zagzig[64];

/* clamp(-128..127) as bytes: signed output at [v], unsigned (+128) at [v + CLIP_UNSIGNED] */
#define CLIP_BIAS 17408                 /* IDCT output (|Y| <= 16384) + chroma term */
#define CLIP_UNSIGNED (2 * CLIP_BIAS)
static uint8_t s_clip[4 * CLIP_BIAS];
static void clip_init(void)
{
    for (int v = -CLIP_BIAS; v < CLIP_BIAS; v++) {
        int c = v < -128 ? -128 : v > 127 ? 127 : v;
        s_clip[CLIP_BIAS + v] = (uint8_t)c;
        s_clip[CLIP_BIAS + CLIP_UNSIGNED + v] = (uint8_t)(c + 128);
    }
}

static int32_t s10(uint32_t v) { return (int32_t)(v << 22) >> 22; }
static int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

/* IDCT exactly as psx-spx describes it: two passes of
 *   out[y][x] = round(sum_z in[z][y] * (S[z][x] / 8)),  round(s) = trunc((s + FFFh) / 2000h)
 * in 16-bit data with 32-bit sums (|coef| <= 400h, |S / 8| <= 1000h keep every
 * intermediate in range). Blocks are kept transposed so each output is a dot
 * product of two contiguous 8-halfword rows: on the EE that is R5900 MMI
 * (mdec_mmi.S), elsewhere this reference, bit for bit the same. */
static int16_t s_scaleT[64] __attribute__((aligned(16)));    /* ST[x*8 + z] = S[z*8 + x] / 8 */
static uint8_t zagzigT[64];                                   /* zigzag index -> transposed slot */

static int s_dc_flat;                                         /* S row 0 constant (always, for the real table) */

static inline int32_t rdiv(int32_t sum)
{
    int32_t t = sum + 0xFFF;
    return (t + ((t >> 31) & 0x1FFF)) >> 13;                  /* truncate toward zero */
}

#ifdef _EE
void idct16_mmi(const int16_t *inT, int16_t *out, const int16_t *ST, int16_t *tmp);
#define IDCT16(inT, out, tmp) idct16_mmi((inT), (out), s_scaleT, (tmp))
#else
static void idct16_ref(const int16_t *inT, int16_t *out, const int16_t *ST, int16_t *tmp)
{
    for (int x = 0; x < 8; x++)
        for (int y = 0; y < 8; y++) {
            int32_t sum = 0;
            for (int z = 0; z < 8; z++) sum += inT[y * 8 + z] * ST[x * 8 + z];
            tmp[x * 8 + y] = (int16_t)rdiv(sum);
        }
    for (int y = 0; y < 8; y++)
        for (int x = 0; x < 8; x++) {
            int32_t sum = 0;
            for (int z = 0; z < 8; z++) sum += tmp[y * 8 + z] * ST[x * 8 + z];
            out[y * 8 + x] = (int16_t)rdiv(sum);
        }
}
#define IDCT16(inT, out, tmp) idct16_ref((inT), (out), s_scaleT, (tmp))
#endif

/* Decode one 8x8 block into out (row-major); returns the halfwords consumed (0 at end of input). */
uint32_t g_mdec_cyc[4], g_mdec_cnt[4];             /* 0 rl+idct per block, 1 idct, 2 colour per macroblock */
static uint32_t rl_block(const uint16_t *src, uint32_t avail, int16_t *out, const uint8_t *qt)
{
    static int16_t coefT[64] __attribute__((aligned(16)));
    static int16_t tmp[64] __attribute__((aligned(16)));
    uint32_t p = 0;
    memset(coefT, 0, sizeof coefT);
    while (p < avail && src[p] == 0xFE00) p++;          /* padding */
    if (p >= avail) return 0;
    uint32_t n = src[p++];
    int i = 0, ac = 0;
    int32_t q = (int32_t)((n >> 10) & 0x3F);
    int32_t val = s10(n) * qt[0];
    for (;;) {
        if (q == 0) val = s10(n) * 2;
        val = clampi(val, -0x400, 0x3FF);
        coefT[q > 0 ? zagzigT[i] : ((i & 7) << 3 | i >> 3)] = (int16_t)val;
        ac |= i;
        if (p >= avail) break;
        n = src[p++];
        i += (int)((n >> 10) & 0x3F) + 1;
        if (i > 63) break;
        val = (s10(n) * qt[i] * q + 4) / 8;
    }
    if (!ac && s_dc_flat) {                              /* DC only: the IDCT output is flat */
        int32_t c = rdiv(rdiv(coefT[0] * s_scaleT[0]) * s_scaleT[0]);
        uint32_t w = (uint16_t)c | (uint32_t)(uint16_t)c << 16;
        uint32_t *o = (uint32_t *)out;
        for (int k = 0; k < 32; k++) o[k] = w;
        return p;
    }
    { PROF_D(uint32_t t0 = prof_now();) PROF_IN(8); IDCT16(coefT, out, tmp); PROF_OUT(); PROF_D(g_mdec_cyc[1] += prof_now() - t0; g_mdec_cnt[1]++;) }
    return p;
}

static void out_word(uint32_t w) { if (s_out_len < OUT_WORDS) s_out[s_out_len++] = w; }



static void decode(void)
{
    uint32_t depth = (s_cmd >> 27) & 3, is_signed = (s_cmd >> 26) & 1, bit15 = (s_cmd >> 25) & 1;
    uint32_t avail = s_param_pos * 2, p = 0;
    static int16_t blk[6][64] __attribute__((aligned(16)));
    s_out_len = s_out_pos = 0;
    g_mdec_decodes++;
    while (p < avail) {
        if (depth <= 1) {                                /* monochrome: one Y block, 8x8 */
            uint32_t used = rl_block(s_in + p, avail - p, blk[0], s_qt);
            if (!used) break;
            p += used;
            uint8_t px[64];
            for (int k = 0; k < 64; k++) {
                int32_t y = clampi(blk[0][k], -128, 127);
                px[k] = (uint8_t)(is_signed ? y : y + 128);
            }
            if (depth == 1) for (int k = 0; k < 64; k += 4)
                out_word(px[k] | px[k + 1] << 8 | px[k + 2] << 16 | (uint32_t)px[k + 3] << 24);
            else for (int k = 0; k < 64; k += 8) {
                uint32_t w = 0;
                for (int j = 0; j < 8; j++) w |= (uint32_t)(px[k + j] >> 4) << (4 * j);
                out_word(w);
            }
            continue;
        }
        int ok = 1;                                      /* colour: Cr, Cb, Y1..Y4 -> 16x16 */
        for (int b = 0; b < 6 && ok; b++) {
            PROF_D(uint32_t tb = prof_now();)
            uint32_t used = rl_block(s_in + p, avail - p, blk[b], b < 2 ? s_qt + 64 : s_qt);
            PROF_D(g_mdec_cyc[0] += prof_now() - tb; g_mdec_cnt[0]++;)
            if (!used) ok = 0; else p += used;
        }
        if (!ok) break;
        /* YCbCr -> RGB in 8.8 fixed point, per chroma sample (shared by 4 pixels):
         * R = 1.402 Cr, G = -0.3437 Cb - 0.7143 Cr, B = 1.772 Cb; clamping to
         * -128..127 and the unsigned offset come from one lookup table. */
        PROF_IN(9);
        PROF_D(uint32_t tc0 = prof_now();)
        int16_t cr_r[64], cg[64], cb_b[64];
        for (int k = 0; k < 64; k++) {
            int32_t Cr = blk[0][k], Cb = blk[1][k];
            int32_t r = Cr * 359, g = -88 * Cb - 183 * Cr, b = Cb * 454;
            cr_r[k] = (int16_t)((r + ((r >> 31) & 255)) >> 8);      /* truncate toward zero, like (int) */
            cg[k]   = (int16_t)((g + ((g >> 31) & 255)) >> 8);
            cb_b[k] = (int16_t)((b + ((b >> 31) & 255)) >> 8);
        }
        const uint8_t *clip = s_clip + CLIP_BIAS + (is_signed ? 0 : CLIP_UNSIGNED);
        if (depth == 2) {                                /* 24-bit: R,G,B bytes, 16x16 pixels row by row */
            if (s_out_len + 192 > OUT_WORDS) break;
            uint8_t *o = (uint8_t *)&s_out[s_out_len];

            for (int cy = 0; cy < 8; cy++)                  /* per chroma sample: its 2x2 pixels */
                for (int cx = 0; cx < 8; cx++) {
                    int c = cy * 8 + cx;
                    const uint8_t *cr = clip + cr_r[c], *cgp = clip + cg[c], *cb = clip + cb_b[c];
                    const int16_t *Yb = blk[2 + (cy >> 2) * 2 + (cx >> 2)] + ((cy * 2) & 7) * 8 + ((cx * 2) & 7);
                    uint8_t *o0 = o + ((cy * 2) * 16 + cx * 2) * 3;
                    for (int dy = 0; dy < 2; dy++)
                        for (int dx = 0; dx < 2; dx++) {
                            int32_t Y = Yb[dy * 8 + dx];
                            uint8_t *q = o0 + (dy * 16 + dx) * 3;
                            q[0] = cr[Y]; q[1] = cgp[Y]; q[2] = cb[Y];
                        }
                }

            s_out_len += 192;
            PROF_OUT(); PROF_D(g_mdec_cyc[2] += prof_now() - tc0; g_mdec_cnt[2]++;)
        } else {                                         /* 15-bit */
            if (s_out_len + 128 > OUT_WORDS) break;
            uint16_t *o = (uint16_t *)&s_out[s_out_len];
            uint16_t top = (uint16_t)(bit15 << 15);

            for (int cy = 0; cy < 8; cy++)                  /* per chroma sample: its 2x2 pixels */
                for (int cx = 0; cx < 8; cx++) {
                    int c = cy * 8 + cx;
                    const uint8_t *cr = clip + cr_r[c], *cgp = clip + cg[c], *cb = clip + cb_b[c];
                    const int16_t *Yb = blk[2 + (cy >> 2) * 2 + (cx >> 2)] + ((cy * 2) & 7) * 8 + ((cx * 2) & 7);
                    uint16_t *o0 = o + (cy * 2) * 16 + cx * 2;
                    for (int dy = 0; dy < 2; dy++)
                        for (int dx = 0; dx < 2; dx++) {
                            int32_t Y = Yb[dy * 8 + dx];
                            o0[dy * 16 + dx] = (uint16_t)(top | cr[Y] >> 3 | (cgp[Y] >> 3) << 5 | (cb[Y] >> 3) << 10);
                        }
                }

            s_out_len += 128;
            PROF_OUT(); PROF_D(g_mdec_cyc[2] += prof_now() - tc0; g_mdec_cnt[2]++;)
        }
    }
}

static void command_word(uint32_t w)
{
    s_cmd = w;
    s_param_pos = 0;
    switch (w >> 29) {
    case 1: s_remaining = w & 0xFFFF; break;
    case 2: s_remaining = (w & 1) ? 32 : 16; break;
    case 3: s_remaining = 32; break;
    default: s_remaining = 0; break;
    }
}

static void param_word(uint32_t w)
{
    uint32_t op = s_cmd >> 29, i = s_param_pos++;
    if (op == 1) {
        if (2 * i + 1 < sizeof s_in / sizeof s_in[0]) { s_in[2 * i] = (uint16_t)w; s_in[2 * i + 1] = (uint16_t)(w >> 16); }
    } else if (op == 2) {
        for (int k = 0; k < 4; k++) s_qt[4 * i + k] = (uint8_t)(w >> (8 * k));
    } else if (op == 3) {
        s_scale[2 * i] = (int16_t)w; s_scale[2 * i + 1] = (int16_t)(w >> 16);
        for (int k = 0; k < 2; k++) {
            int idx = (int)(2 * i) + k;                     /* S[z*8 + x] -> ST[x*8 + z] */
            s_scaleT[(idx & 7) * 8 + (idx >> 3)] = (int16_t)(s_scale[idx] / 8);
        }
        s_dc_flat = 1;
        for (int x = 1; x < 8; x++) if (s_scaleT[x * 8] != s_scaleT[0]) s_dc_flat = 0;
    }
    if (--s_remaining == 0 && op == 1) { uint32_t t0 = prof_now(); PROF_IN(10); decode(); PROF_OUT(); prof_add(PROF_MDEC, t0); }
}

void mdec_write(uint32_t port, uint32_t v)
{
    if (!zagzig[63]) {
        for (int i = 0; i < 64; i++) zagzig[zigzag[i]] = (uint8_t)i;
        for (int i = 0; i < 64; i++) zagzigT[i] = (uint8_t)((zagzig[i] & 7) << 3 | zagzig[i] >> 3);
        clip_init();
    }
    if (port == 0) {
        if (s_remaining) param_word(v); else command_word(v);
        return;
    }
    if (v & 0x80000000u) { s_remaining = 0; s_out_len = s_out_pos = 0; s_cmd = 0; }   /* reset */
    s_en_in = (v >> 30) & 1;
    s_en_out = (v >> 29) & 1;
}

/* DMA1 fast path: up to n queued output words into dst; returns how many. */
uint32_t mdec_read_bulk(uint32_t *dst, uint32_t n)
{
    uint32_t left = s_out_len - s_out_pos;
    if (n > left) n = left;
    memcpy(dst, s_out + s_out_pos, n * 4);
    s_out_pos += n;
    return n;
}

uint32_t mdec_read(uint32_t port)
{
    if (port == 0) return s_out_pos < s_out_len ? s_out[s_out_pos++] : 0;
    uint32_t out_left = s_out_len - s_out_pos;
    uint32_t st = 0;
    st |= (uint32_t)(out_left == 0) << 31;
    st |= (uint32_t)(s_remaining || out_left) << 29;               /* busy */
    st |= (uint32_t)(s_en_in && s_remaining) << 28;                 /* data-in request */
    st |= (uint32_t)(s_en_out && out_left) << 27;                   /* data-out request */
    st |= ((s_cmd >> 25) & 0xF) << 23;
    st |= (s_remaining ? s_remaining - 1 : 0xFFFF) & 0xFFFF;
    return st;
}
