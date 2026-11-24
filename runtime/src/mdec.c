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

static int32_t s10(uint32_t v) { return (int32_t)(v << 22) >> 22; }
static int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

static void idct(int32_t *blk)
{
    int32_t tmp[64], *src = blk, *dst = tmp;
    for (int pass = 0; pass < 2; pass++) {
        for (int x = 0; x < 8; x++)
            for (int y = 0; y < 8; y++) {
                int64_t sum = 0;
                for (int z = 0; z < 8; z++) sum += (int64_t)src[y + z * 8] * (s_scale[x + z * 8] / 8);
                dst[x + y * 8] = (int32_t)((sum + 0xFFF) / 0x2000);
            }
        int32_t *t = src; src = dst; dst = t;
    }
    /* after two passes the result is back in blk */
}

/* Decode one 8x8 block; returns the number of halfwords consumed (0 at end of input). */
static uint32_t rl_block(const uint16_t *src, uint32_t avail, int32_t *blk, const uint8_t *qt)
{
    uint32_t p = 0;
    memset(blk, 0, 64 * sizeof(int32_t));
    while (p < avail && src[p] == 0xFE00) p++;          /* padding */
    if (p >= avail) return 0;
    uint32_t n = src[p++];
    int i = 0;
    int32_t q = (int32_t)((n >> 10) & 0x3F);
    int32_t val = s10(n) * qt[0];
    for (;;) {
        if (q == 0) val = s10(n) * 2;
        val = clampi(val, -0x400, 0x3FF);
        if (q > 0) blk[zagzig[i]] = val; else blk[i] = val;
        if (p >= avail) break;
        n = src[p++];
        i += (int)((n >> 10) & 0x3F) + 1;
        if (i > 63) break;
        val = (s10(n) * qt[i] * q + 4) / 8;
    }
    idct(blk);
    return p;
}

static void out_word(uint32_t w) { if (s_out_len < OUT_WORDS) s_out[s_out_len++] = w; }

static void decode(void)
{
    uint32_t depth = (s_cmd >> 27) & 3, is_signed = (s_cmd >> 26) & 1, bit15 = (s_cmd >> 25) & 1;
    uint32_t avail = s_param_pos * 2, p = 0;
    int32_t blk[6][64];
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
            uint32_t used = rl_block(s_in + p, avail - p, blk[b], b < 2 ? s_qt + 64 : s_qt);
            if (!used) ok = 0; else p += used;
        }
        if (!ok) break;
        uint32_t rgb[256];
        for (int yb = 0; yb < 4; yb++) {
            int xx = (yb & 1) * 8, yy = (yb >> 1) * 8;
            for (int y = 0; y < 8; y++) for (int x = 0; x < 8; x++) {
                int ci = ((x + xx) >> 1) + ((y + yy) >> 1) * 8;
                double R = blk[0][ci], B = blk[1][ci];
                double G = -0.3437 * B - 0.7143 * R;
                R *= 1.402; B *= 1.772;
                int32_t Y = blk[2 + yb][x + y * 8];
                int32_t r = clampi(Y + (int32_t)R, -128, 127), g = clampi(Y + (int32_t)G, -128, 127), bl = clampi(Y + (int32_t)B, -128, 127);
                uint32_t c = (uint32_t)(r & 0xFF) | (uint32_t)(g & 0xFF) << 8 | (uint32_t)(bl & 0xFF) << 16;
                if (!is_signed) c ^= 0x808080u;
                rgb[(x + xx) + (y + yy) * 16] = c;
            }
        }
        if (depth == 2) {                                /* 24-bit: packed bytes */
            uint8_t bytes[768];
            for (int k = 0; k < 256; k++) { bytes[3 * k] = (uint8_t)rgb[k]; bytes[3 * k + 1] = (uint8_t)(rgb[k] >> 8); bytes[3 * k + 2] = (uint8_t)(rgb[k] >> 16); }
            for (int k = 0; k < 768; k += 4) out_word(bytes[k] | bytes[k + 1] << 8 | bytes[k + 2] << 16 | (uint32_t)bytes[k + 3] << 24);
        } else {                                         /* 15-bit */
            for (int k = 0; k < 256; k += 2) {
                uint32_t h[2];
                for (int j = 0; j < 2; j++) {
                    uint32_t c = rgb[k + j];
                    h[j] = ((c >> 3) & 0x1F) | ((c >> 11) & 0x1F) << 5 | ((c >> 19) & 0x1F) << 10 | bit15 << 15;
                }
                out_word(h[0] | h[1] << 16);
            }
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
    }
    if (--s_remaining == 0 && op == 1) decode();
}

void mdec_write(uint32_t port, uint32_t v)
{
    if (!zagzig[63]) for (int i = 0; i < 64; i++) zagzig[zigzag[i]] = (uint8_t)i;
    if (port == 0) {
        if (s_remaining) param_word(v); else command_word(v);
        return;
    }
    if (v & 0x80000000u) { s_remaining = 0; s_out_len = s_out_pos = 0; s_cmd = 0; }   /* reset */
    s_en_in = (v >> 30) & 1;
    s_en_out = (v >> 29) & 1;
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
