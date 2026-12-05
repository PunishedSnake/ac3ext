/*
 * platform/mdec.c - the PS1 movie decoder (libpress DecDCT*), in software.
 *
 * The game's movies (title, briefings, endings) are STR streams: each frame
 * is a run-length coded stream of DCT blocks, which the game hands to
 * DecDCTin and pulls back as 16-bit or 24-bit pixels, one 16x16 macroblock
 * column at a time, with DecDCTout.
 *
 * Coded stream: a 32-bit MDEC command word (low 16 bits: length in words),
 * then per 8x8 block a header half-word (quantiser scale << 10 | DC level)
 * and run/level half-words (run of zero coefficients << 10 | level) up to an
 * end-of-block code. A macroblock is six blocks: Cr, Cb (8x8 chroma for the
 * whole 16x16) and four 8x8 luma blocks.
 *
 * Results match upstream AC3-decomp's reference decoder bit for bit (same
 * rounding), so movie frames are identical on the host check. The PS2 has a
 * hardware decoder for this job (the IPU); it replaces this file once movie
 * output is verified against it.
 */
#include "core/hw.h"
#include "core/mem.h"
#include "platform/machine.h"

#include <math.h>
#include <string.h>

u32 call_guest(u32 fn, u32 a0, u32 a1);

#define MDEC_END_OF_BLOCK   0xFE00u
#define MDEC_MAX_WORDS      (512u * 1024u / 4u)   /* longest coded frame accepted */
#define MDEC_CMD_DEPTH_SHIFT 27                    /* 2 = 24-bit output, else 15-bit */
#define MDEC_CMD_STP_BIT    0x02000000u            /* set bit 15 of 15-bit pixels */
#define MDEC_CMD_15BIT      0x08000000u

/* Coefficient order within a block (standard zig-zag scan). */
static const u8 zigzag[64] = {
     0,  1,  8, 16,  9,  2,  3, 10, 17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
};

/* libpress's default quantisation matrix (DecDCTPutEnv replaces it). */
static const u8 default_quant[64] = {
     2, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83,
};

static struct {
    u8  quant[64];
    u8  quant_loaded;
    u32 stream;            /* guest address of the command word, 0 = idle */
    u32 read_pos, end;     /* coded data still to decode */
    u8  out_24bit, out_stp;
    u32 in_callback, out_callback;
} mdec;

/* IDCT basis: basis[x][u] = C(u) cos((2x + 1) u pi / 16).
 *
 * The host build computes in double precision, which reproduces the
 * reference decoder bit for bit. The EE has no double-precision FPU (each
 * double operation is a library call), so the PS2 build uses single
 * precision: frames can differ from the reference by one level in rare
 * pixels, which is invisible, and decoding is fast enough for full-rate
 * movies. (The IPU replaces this on the PS2 later.) */
#ifdef _EE
typedef float idct_t;
#else
typedef double idct_t;
#endif

static idct_t basis[8][8];
static int basis_ready;

static void basis_init(void)
{
    for (int x = 0; x < 8; x++)
        for (int u = 0; u < 8; u++)
            basis[x][u] = (idct_t)(cos((2.0 * x + 1.0) * u * 3.14159265358979 / 16.0) *
                                   (u == 0 ? 0.353553390593274 : 0.5));
    basis_ready = 1;
}

static const u8 *quant_table(void)
{
    return mdec.quant_loaded ? mdec.quant : default_quant;
}

/* Separable 8x8 inverse DCT, rows then columns, rounded and clamped to the
 * signed 9-bit range the colour conversion takes. */
static void idct_block(const s16 coef[64], s16 out[64])
{
    idct_t rows[64];
    if (!basis_ready)
        basis_init();
    for (int y = 0; y < 8; y++) {
        const s16 *c = coef + y * 8;
        int any = 0;
        for (int u = 0; u < 8; u++)
            any |= c[u];
        for (int x = 0; x < 8; x++) {
            idct_t sum = 0;
            if (any)   /* most rows of a coded block are all zero */
                for (int u = 0; u < 8; u++)
                    sum += basis[x][u] * c[u];
            rows[y * 8 + x] = sum;
        }
    }
    for (int x = 0; x < 8; x++)
        for (int y = 0; y < 8; y++) {
            idct_t sum = 0;
            for (int v = 0; v < 8; v++)
                sum += basis[y][v] * rows[v * 8 + x];
            int value = (int)(sum + (sum < 0 ? (idct_t)-0.5 : (idct_t)0.5));
            out[y * 8 + x] = (s16)(value < -256 ? -256 : value > 255 ? 255 : value);
        }
}

static int sign_extend10(u32 v)
{
    int x = (int)(v & 0x3FF);
    return (x & 0x200) ? x - 0x400 : x;
}

/* Reads the next block's dequantised coefficients (natural order); 0 when
 * the data ran out. */
static int parse_block(u32 *pos, u32 end, s16 coef[64])
{
    const u8 *q = quant_table();
    memset(coef, 0, 64 * sizeof coef[0]);
    if (*pos + 2 > end)
        return 0;
    u32 header = mem_r16(*pos);
    *pos += 2;
    int scale = (int)((header >> 10) & 0x3F);
    coef[0] = (s16)(sign_extend10(header) * q[0]);
    for (int index = 0; *pos + 2 <= end;) {
        u32 code = mem_r16(*pos);
        *pos += 2;
        if (code == MDEC_END_OF_BLOCK)
            return 1;
        index += (int)((code >> 10) & 0x3F) + 1;
        if (index > 63)
            break;
        int k = zigzag[index];
        coef[k] = (s16)(sign_extend10(code) * q[k] * scale / 8);
    }
    return 0;
}

/* Decodes the next block of the stream into pixels; 0 when the data ran out. */
static int decode_block(u32 *pos, u32 end, s16 out[64])
{
    s16 coef[64];
    if (!parse_block(pos, end, coef))
        return 0;
    idct_block(coef, out);
    return 1;
}

static u8 clamp_u8(int v) { return (u8)(v < 0 ? 0 : v > 255 ? 255 : v); }

/* YCbCr to RGB (ITU-R BT.601 in 16.16 fixed point, level-shifted by 128). */
static void ycc_to_rgb(int y, int cb, int cr, u8 rgb[3])
{
    rgb[0] = clamp_u8(y + ((91881 * cr) >> 16) + 128);
    rgb[1] = clamp_u8(y - ((22554 * cb + 46802 * cr) >> 16) + 128);
    rgb[2] = clamp_u8(y + ((116130 * cb) >> 16) + 128);
}

#if defined(_EE) && !defined(AC3_MDEC_SOFTWARE)
#define MDEC_USE_IPU 1   /* the PS2's IPU decodes the frames (see below) */
static void ipu_decode_frame(void);
#endif

/* DecDCTin(buf, mode): mode bit 0 = 24-bit output, bit 1 = set STP bit. */
void dev_mdec_in(u32 buf, u32 mode)
{
    if (!buf)
        return;
    u32 cmd = mem_r32(buf);
    u32 words = cmd & 0xFFFF;
    if (words > MDEC_MAX_WORDS)
        words = MDEC_MAX_WORDS;
    cmd = (mode & 1) ? cmd & ~MDEC_CMD_15BIT : cmd | MDEC_CMD_15BIT;
    cmd = (mode & 2) ? cmd | MDEC_CMD_STP_BIT : cmd & ~MDEC_CMD_STP_BIT;
    mem_w32(buf, cmd);
    mdec.stream = buf;
    mdec.read_pos = buf + 4;
    mdec.end = buf + 4 + words * 4;
    mdec.out_24bit = ((cmd >> MDEC_CMD_DEPTH_SHIFT) & 3) == 2;
    mdec.out_stp = (cmd & MDEC_CMD_STP_BIT) != 0;
#ifdef MDEC_USE_IPU
    ipu_decode_frame();
#endif
}

static u32 software_out(u32 dst, u32 words);
#ifdef MDEC_USE_IPU
/* ---- PS2: the IPU decodes (platform/ps2/ipu.c) ----------------------------
 * DecDCTin re-encodes the whole frame for the IPU and decodes it at once;
 * DecDCTout hands the RGB32 macroblocks out in the PS1's pixel format. */
void ipu_frame_begin(void);
int ipu_put_macroblock(const s16 blocks[6][64]);
const u32 *ipu_frame_decode(int *count);

static const u32 *ipu_pixels;
static int ipu_count, ipu_next;

/* Hardware produces little-endian RGBX. Four pixels become three words
 * without twelve byte stores. Guest buffers need not be word-aligned. */
static void ipu_pack_rgb24(u8 *out, const u32 *src, u32 count)
{
    for (u32 i = 0; i < count; i += 4) {
        const u32 a = src[i] & 0xFFFFFFu, b = src[i + 1] & 0xFFFFFFu;
        const u32 c = src[i + 2] & 0xFFFFFFu, d = src[i + 3] & 0xFFFFFFu;
        const u32 words[3] = {a | b << 24, b >> 8 | c << 16, c >> 16 | d << 8};
        memcpy(out, words, sizeof words);
        out += sizeof words;
    }
}

static void ipu_decode_frame(void)
{
    s16 blocks[6][64];
    u32 pos = mdec.read_pos;
    ipu_pixels = NULL;
    ipu_count = ipu_next = 0;
    ipu_frame_begin();
    for (;;) {
        int i = 0;
        for (; i < 6; i++)
            if (!parse_block(&pos, mdec.end, blocks[i]))
                break;
        if (i < 6)   /* the end (a partial macroblock: the frame's padding, which the
                      * game never asks for; returning here sent every such frame
                      * through the software decoder at a third of the speed) */
            break;
        if (!ipu_put_macroblock(blocks)) return;
    }
    ipu_pixels = ipu_frame_decode(&ipu_count);
    ipu_next = 0;
}

#ifdef AC3_TEST_SCRIPT
void rt_log(const char *fmt, ...);
/* Test builds: the first frames are also decoded in software and compared. */
static void ipu_compare(u32 pos, const u32 *pixels, u32 count)
{
    static int frames;
    if (frames >= 8)
        return;
    frames++;
    s16 blocks[6][64];
    int worst = 0;
    long total = 0, samples = 0;
    for (u32 m = 0; m < count; m++) {
        for (int i = 0; i < 6; i++)
            if (!decode_block(&pos, mdec.end, blocks[i]))
                return;
        for (int p = 0; p < 256; p++) {
            int y = p >> 4, x = p & 15;
            int luma = blocks[2 + (y >= 8 ? 2 : 0) + (x >= 8 ? 1 : 0)][(y & 7) * 8 + (x & 7)];
            int chroma = (y >> 1) * 8 + (x >> 1);
            u8 rgb[3];
            ycc_to_rgb(luma, blocks[1][chroma], blocks[0][chroma], rgb);
            u32 hw = pixels[m * 256 + (u32)p];
            for (int c = 0; c < 3; c++) {
                int d = (int)((hw >> (8 * c)) & 0xFF) - rgb[c];
                d = d < 0 ? -d : d;
                worst = d > worst ? d : worst;
                total += d;
                samples++;
            }
        }
    }
    rt_log("mdec: IPU vs software, %u macroblocks: mean error %d.%02d, worst %d (levels of 255)\n",
           (unsigned)count, (int)(total / samples), (int)(total * 100 / samples % 100), worst);
}
#endif

u32 psx_dec_dct_out(u32 dst, u32 words)
{
    if (!mdec.stream || !dst || !words)
        return 0;
    if (!ipu_pixels || words / (64u * (mdec.out_24bit ? 3u : 2u)) > (u32)(ipu_count - ipu_next)) {
        if (ipu_pixels && ipu_next) {
            /* Continue software output at the first unconsumed macroblock. */
            s16 scratch[64];
            for (int m = 0; m < ipu_next; m++)
                for (int b = 0; b < 6; b++) parse_block(&mdec.read_pos, mdec.end, scratch);
        }
        ipu_pixels = NULL;
        return software_out(dst, words);
    }
    u32 pixel_bytes = mdec.out_24bit ? 3 : 2;
    u32 count = words / (64 * pixel_bytes);
    if (count > (u32)(ipu_count - ipu_next))
        count = (u32)(ipu_count - ipu_next);
    if (!count) {
        if (mdec.out_callback) call_guest(mdec.out_callback, 1, 0);
        return 0;
    }
    const u32 *src = ipu_pixels + ipu_next * 256;
#ifdef AC3_TEST_SCRIPT
    if (ipu_next == 0)
        ipu_compare(mdec.read_pos, src, (u32)ipu_count);
#endif
    u8 *out = mem_ptr(dst, count * 256 * pixel_bytes);
    if (!out) return 0;
    if (mdec.out_24bit) {
        ipu_pack_rgb24(out, src, count * 256);
    } else {
        const u32 stp = mdec.out_stp ? 0x8000u : 0u;
        for (u32 i = 0; i < count * 256; i++) {
            const u32 c = src[i];
            const u16 v = (u16)(stp | ((c >> 19) & 31u) << 10 | ((c >> 11) & 31u) << 5 | ((c >> 3) & 31u));
            memcpy(out + i * 2, &v, 2);
        }
    }
    ipu_next += (int)count;
    if (mdec.out_callback)
        call_guest(mdec.out_callback, 1, 0);
    return count;
}
#endif

/* DecDCTout(dst, words): decodes as many whole macroblocks as fit, then
 * runs the game's output callback. Returns the macroblocks written. */
static u32 software_out(u32 dst, u32 words)
{
    if (!mdec.stream || !dst || !words)
        return 0;
    u32 pixel_bytes = mdec.out_24bit ? 3 : 2;
    u32 macroblocks = words / (64 * pixel_bytes);
    u32 pos = mdec.read_pos;
    s16 blocks[6][64];   /* Cr, Cb, Y top-left, top-right, bottom-left, bottom-right */
    u32 done = 0;
    for (; done < macroblocks; done++) {
        for (int i = 0; i < 6; i++)
            if (!decode_block(&pos, mdec.end, blocks[i])) {
                mdec.read_pos = pos;
                /* Conceal an incomplete tail with black pixels. Every byte
                 * promised to the guest is initialized before the callback. */
                for (u32 m = done; m < macroblocks; m++)
                    for (u32 b = 0; b < 256 * pixel_bytes; b++)
                        mem_w8(dst + m * 256 * pixel_bytes + b, 0);
                if (mdec.out_callback) call_guest(mdec.out_callback, 1, 0);
                return done;
            }
        for (int y = 0; y < 16; y++)
            for (int x = 0; x < 16; x++) {
                int luma = blocks[2 + (y >= 8 ? 2 : 0) + (x >= 8 ? 1 : 0)][(y & 7) * 8 + (x & 7)];
                int chroma = (y >> 1) * 8 + (x >> 1);
                u8 rgb[3];
                ycc_to_rgb(luma, blocks[1][chroma], blocks[0][chroma], rgb);
                u32 pixel = done * 256 + (u32)(y * 16 + x);
                if (mdec.out_24bit) {
                    mem_w8(dst + pixel * 3 + 0, rgb[0]);
                    mem_w8(dst + pixel * 3 + 1, rgb[1]);
                    mem_w8(dst + pixel * 3 + 2, rgb[2]);
                } else {
                    mem_w16(dst + pixel * 2, (mdec.out_stp ? 0x8000u : 0u) | (u32)(rgb[2] >> 3) << 10 |
                                             (u32)(rgb[1] >> 3) << 5 | (u32)(rgb[0] >> 3));
                }
            }
    }
    mdec.read_pos = pos;
    if (mdec.out_callback)
        call_guest(mdec.out_callback, 1, 0);
    return done;
}

#ifndef MDEC_USE_IPU
u32 psx_dec_dct_out(u32 dst, u32 words) { return software_out(dst, words); }
#endif

u32 psx_dec_dct_reset(u32 mode)
{
    (void)mode;
    mdec.stream = mdec.read_pos = mdec.end = 0;
    return 0;
}

/* DecDCTPutEnv(env): a new quantisation matrix (64 bytes). */
u32 psx_dec_dct_put_env(u32 env)
{
    if (env) {
        for (u32 i = 0; i < 64; i++)
            mdec.quant[i] = mem_r8(env + i);
        mdec.quant_loaded = 1;
    }
    return 0;
}

u32 psx_dec_dct_in_callback(u32 fn)
{
    u32 prev = mdec.in_callback;
    mdec.in_callback = fn;
    return prev;
}

u32 psx_dec_dct_out_callback(u32 fn)
{
    u32 prev = mdec.out_callback;
    mdec.out_callback = fn;
    return prev;
}
