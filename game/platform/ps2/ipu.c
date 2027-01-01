/*
 * platform/ps2/ipu.c - movie frames decoded by the PS2's IPU.
 *
 * The PS1 MDEC takes run-length coded DCT blocks (the game has already
 * undone the Huffman coding of its STR streams). The IPU takes an MPEG
 * bitstream. So each movie frame is re-encoded on the EE into the simplest
 * MPEG-2 intra bitstream that reproduces the same picture, and the IPU's
 * IDEC command does the inverse quantisation, IDCT and colour conversion:
 *
 *   per macroblock   macroblock_type '1' (intra), the six blocks Y0 Y1 Y2
 *                    Y3 Cb Cr, then macroblock_address_increment '1' before
 *                    the next one (IDEC's order: type first)
 *   per block        DC: dct_dc_size VLC + differential (10-bit precision)
 *                    AC: every coefficient as an escape code (6-bit run,
 *                        12-bit level), then end-of-block
 *   quantisation     a flat intra matrix of 16 and quantiser scale 1
 *                    (non-linear scale), so a coded level IS the coefficient
 *
 * The coefficients are the PS1's dequantised values, rescaled so the IPU's
 * ITU-R BT.601 colour conversion (studio range: 16-235 luma, 16-240 chroma)
 * produces the PS1's full-range colours: luma x 219/255 plus the 16 + 128
 * offset in the DC, chroma x 224/255 around 128. The IDCT is the same
 * orthonormal 8x8 transform on both machines. Remaining differences: MPEG-2
 * mismatch control can flip the lowest bit of the highest-frequency
 * coefficient, and rounding of the rescaled values; a test build compares
 * against the software decoder (platform/mdec.c) and logs the error.
 *
 * Output: RGB32 macroblocks (16x16, row-major) into EE memory through DMA
 * channel 3 while channel 4 feeds the bitstream in.
 */
#include "ac3/emotion_pool.h"
#include "ac3/types.h"

#include <ee_regs.h>
#include <kernel.h>
#include <string.h>
#include <stdio.h>

void rt_log(const char *fmt, ...);

#define IPU_CMD_IDEC   0x10000000u
#define IPU_CMD_SETIQ  0x50000000u
#define IPU_CMD_BCLR   0x00000000u
#define IPU_CTRL_BUSY  (1u << 31)
#define IPU_CTRL_RST   (1u << 30)
#define IPU_CTRL_ECD   (1u << 14)   /* error: bad code in the bitstream */
#define IPU_CTRL_SCD   (1u << 15)   /* start code reached */
#define IPU_CTRL_IDP_10BIT (2u << 16)
#define IPU_CTRL_QST   (1u << 22)   /* non-linear quantiser scale */
#define IPU_CTRL_PCT_I (1u << 24)   /* picture coding type: intra */
#define IDEC_QSC(c)    ((u32)(c) << 16)

/* A whole picture of 320 x 240 is 300 macroblocks. (More than fits here, or no
 * memory: the decoder in C takes the frame, platform/mdec.c.) */
#define MAX_MACROBLOCKS 512         /* D3 QWC is 16 bits, 64 QW per macroblock */
#define STREAM_BYTES    (512u * 1024u)

/* A megabyte that only a movie needs: Emotion Pool's while one plays, and the
 * heap's again two seconds after its last frame (ipu_rest). Both halves were
 * there for good once, twice the size. */
static EpHandle room;
static u8  *stream;
static u32 *rgb32;
static int used;
static int ipu_room(void)
{
    used = 1;
    if (stream) return 1;
    u8 *const at = ep_open(&room, EP_WORK, STREAM_BYTES + MAX_MACROBLOCKS * 1024u);
    if (!at) return 0;
    stream = at; rgb32 = (u32 *)(at + STREAM_BYTES);
    return 1;
}
void ipu_rest(void)                  /* (once a second, between the game's steps: main.c) */
{
    static int quiet;
    if (used) { used = quiet = 0; return; }
    if (!stream || ++quiet < 2) return;
    stream = NULL; rgb32 = NULL;
    ep_release(&room);
}
static u32 bit_pos;                  /* bits written to stream */
static int dc_predictor[3];          /* Y, Cb, Cr */
static int macroblocks;

/* ---- bit writer (MSB first) ---------------------------------------------- */

static void put_bits(u32 value, int count)
{
    /* the partial byte's bits and the new ones, written a byte at a time
     * (count <= 32: at most 39 bits) */
    const u32 at = bit_pos >> 3, r = bit_pos & 7;
    const u64 v = ((u64)(r ? stream[at] >> (8 - r) : 0) << count) | ((u64)value & ((1ull << count) - 1));
    const int total = (int)r + count, full = total >> 3, rem = total & 7;
    for (int i = 0; i < full; i++)
        stream[at + (u32)i] = (u8)(v >> (total - 8 * (i + 1)));
    if (rem)
        stream[at + (u32)full] = (u8)(v << (8 - rem));
    bit_pos += (u32)count;
}

/* ---- MPEG-2 intra block coding -------------------------------------------- */

/* dct_dc_size VLCs (ISO/IEC 13818-2 tables B.12 and B.13): {code, length}. */
static const u16 dc_size_luma[12][2] = {   /* (u16: the 9-bit codes of sizes 10 and 11) */
    {0x4, 3}, {0x0, 2}, {0x1, 2}, {0x5, 3}, {0x6, 3}, {0xE, 4},
    {0x1E, 5}, {0x3E, 6}, {0x7E, 7}, {0xFE, 8}, {0x1FE, 9}, {0x1FF, 9},
};
static const u16 dc_size_chroma[12][2] = {
    {0x0, 2}, {0x1, 2}, {0x2, 2}, {0x6, 3}, {0xE, 4}, {0x1E, 5},
    {0x3E, 6}, {0x7E, 7}, {0xFE, 8}, {0x1FE, 9}, {0x3FE, 10}, {0x3FF, 10},
};

/* Standard zig-zag scan: scan position -> natural (row-major) position. */
static const u8 zigzag[64] = {
     0,  1,  8, 16,  9,  2,  3, 10, 17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
};

static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* Rounded v * num / den, to nearest (ties away from zero). */
static int scale(int v, int num, int den)
{
    int p = v * num;
    return p >= 0 ? (p + den / 2) / den : -((-p + den / 2) / den);
}

/* One 8x8 block. coef: the PS1's dequantised coefficients in natural order;
 * component 0 luma, 1 Cb, 2 Cr. */
static void put_block(const s16 coef[64], int component)
{
    int luma = component == 0;
    int num = luma ? 219 : 224;

    /* DC: the IPU outputs F0/8 for a flat block, with F0 = 2 * dc_level at
     * 10-bit precision; the colour offset is folded in here. */
    int f0 = scale(coef[0], num, 255) + (luma ? 1007 : 1024);   /* 8 * (16 + 128*219/255), 8 * 128 */
    int dc_level = clamp((f0 + 1) >> 1, 0, 1023);
    int diff = dc_level - dc_predictor[component];
    dc_predictor[component] = dc_level;
    int magnitude = diff < 0 ? -diff : diff, size = 0;
    while (magnitude >> size)
        size++;
    if (luma)
        put_bits(dc_size_luma[size][0], dc_size_luma[size][1]);
    else
        put_bits(dc_size_chroma[size][0], dc_size_chroma[size][1]);
    if (size)
        put_bits((u32)(diff > 0 ? diff : diff + (1 << size) - 1), size);

    /* AC: escape codes (000001, run, level), then end of block (10). */
    int last = 0;
    for (int i = 1; i < 64; i++) {
        int level = clamp(scale(coef[zigzag[i]], num, 255), -2047, 2047);
        if (!level)
            continue;
        put_bits(0x01u << 18 | (u32)(i - last - 1) << 12 | ((u32)level & 0xFFF), 24);   /* escape, run, level */
        last = i;
    }
    put_bits(0x2, 2);
}

/* ---- frame ------------------------------------------------------------------ */

void ipu_frame_begin(void)
{
    macroblocks = MAX_MACROBLOCKS;   /* (no room: it takes none) */
    if (!ipu_room()) return;
    /* The stream starts with the 64-byte intra matrix SETIQ consumes. */
    memset(stream, 16, 64);
    bit_pos = 64 * 8;
    dc_predictor[0] = dc_predictor[1] = dc_predictor[2] = 512;   /* reset value at 10-bit precision */
    macroblocks = 0;
}

/* One macroblock in the PS1's block order: Cr, Cb, Y0..Y3. */
int ipu_put_macroblock(const s16 blocks[6][64])
{
    if (macroblocks == MAX_MACROBLOCKS || bit_pos / 8 + 4096 > STREAM_BYTES)
        return 0;
    /* IDEC reads a macroblock, then the address increment to the next one:
     * the stream starts directly with the first macroblock's type. */
    if (macroblocks)
        put_bits(1, 1);   /* macroblock_address_increment = 1 */
    put_bits(1, 1);       /* macroblock_type: intra */
    for (int y = 0; y < 4; y++)
        put_block(blocks[2 + y], 0);
    put_block(blocks[1], 1);
    put_block(blocks[0], 2);
    macroblocks++;
    return 1;
}

static int wait_clear(volatile u32 *reg, u32 mask, const char *what)
{
    for (u32 spin = 0; spin < 50000000u; spin++)
        if (!(*reg & mask))
            return 1;
    rt_log("ipu: timeout waiting for %s (ctrl %08X)\n", what, (unsigned)*R_EE_IPU_CTRL);
    return 0;
}

/* Decodes the frame; returns its RGB32 macroblocks (256 pixels each) or 0. */
const u32 *ipu_frame_decode(int *count)
{
    *count = 0;
    if (!macroblocks || !stream)
        return 0;
    /* A sequence end code stops IDEC; zero padding fills the last quadword
     * and keeps the input FIFO fed past it. */
    while (bit_pos & 7)
        put_bits(0, 1);
    put_bits(0x000001B7u, 32);
    u32 bytes = (bit_pos / 8 + 15u) & ~15u;
    memset(stream + bit_pos / 8, 0, bytes + 64 - bit_pos / 8);
    bytes += 64;
    if (bytes / 16 > 65535u) return 0;

    *R_EE_IPU_CTRL = IPU_CTRL_RST;
    if (!wait_clear(R_EE_IPU_CTRL, IPU_CTRL_BUSY, "reset")) return 0;
    *R_EE_IPU_CMD = IPU_CMD_BCLR;
    if (!wait_clear(R_EE_IPU_CTRL, IPU_CTRL_BUSY, "clear")) return 0;
    *R_EE_IPU_CTRL = IPU_CTRL_IDP_10BIT | IPU_CTRL_QST | IPU_CTRL_PCT_I;   /* MPEG-2, intra VLC table B.14 */

    FlushCache(0);
    *R_EE_D3_MADR = (u32)rgb32 & 0x0FFFFFFFu;
    *R_EE_D3_QWC = (u32)macroblocks * 64u;
    *R_EE_D3_CHCR = 0x100;     /* from IPU, start */
    *R_EE_D4_MADR = (u32)stream & 0x0FFFFFFFu;
    *R_EE_D4_QWC = bytes / 16;
    *R_EE_D4_CHCR = 0x101;     /* to IPU, start */

    *R_EE_IPU_CMD = IPU_CMD_SETIQ;   /* intra matrix from the first 64 bytes */
    int ok = wait_clear(R_EE_IPU_CTRL, IPU_CTRL_BUSY, "SETIQ");
    if (ok) {
        *R_EE_IPU_CMD = IPU_CMD_IDEC | IDEC_QSC(1);   /* RGB32 out, no dither */
        ok = wait_clear(R_EE_D3_CHCR, 0x100, "output DMA") && wait_clear(R_EE_IPU_CTRL, IPU_CTRL_BUSY, "IDEC");
    }
    u32 ctrl = *R_EE_IPU_CTRL;
    *R_EE_D4_CHCR = 0;
    *R_EE_D3_CHCR = 0;
    if (!ok || (ctrl & IPU_CTRL_ECD)) {
        rt_log("ipu: frame of %d macroblocks failed (ctrl %08X)\n", macroblocks, (unsigned)ctrl);
#ifdef AC3_TEST_SCRIPT
        static int dumped;
        if (!dumped++) {   /* the first failing bitstream, for tools/ checks */
            FILE *storage_open_mode(const char *name, const char *mode);
            FILE *f = storage_open_mode("IPUFAIL.BIN", "wb");
            if (f) { fwrite(&macroblocks, 4, 1, f); fwrite(stream, 1, bytes, f); fclose(f); }
        }
#endif
        return 0;
    }
    InvalidDCache(rgb32, (u8 *)rgb32 + macroblocks * 1024);
    *count = macroblocks;
    return rgb32;
}
