/*
 * platform/cd.c - the PS1 CD drive as libcd presents it, on the field clock.
 *
 * Two ways the game reads the disc:
 *
 *   - CdRead(n, dst): a block read of n 2048-byte sectors. Done at once;
 *     the CD timing the game expects is charged by the field clock (the
 *     loader waits for completion with VSync).
 *   - Streaming (CdlReadN / CdlReadS): the drive delivers one sector after
 *     another at 75 (single speed) or 150 (double speed) sectors per second,
 *     i.e. 1.25 or 2.5 per field. Data sectors go to a one-sector buffer and
 *     raise the game's ready/data callbacks, which pull them with
 *     CdGetSector (movies, streamed level data). XA audio sectors (submode
 *     audio) go straight to the decoder below and out as CD audio, the way
 *     the drive's own ADPCM decoder fed the SPU.
 *
 * Delivery is paced with a sector credit: each field adds the drive's rate,
 * each delivered sector costs 60. A negative credit after a burst of reads
 * ahead is time the game owes the drive; VSync pays it (dev_cd_debt_frames).
 *
 * Behaviour follows upstream AC3-decomp's machine/cd.cpp (used with the
 * author's permission), rewritten in C over the platform/disc.h source.
 */
#include "core/hw.h"
#include "core/mem.h"
#include "platform/disc.h"
#include "platform/machine.h"
#include "platform/spu.h"

#include <string.h>

u32 call_guest(u32 fn, u32 a0, u32 a1);

/* Setmode bits. */
#define MODE_SIZE0  0x10u   /* deliver from the subheader (2328 bytes) */
#define MODE_SIZE1  0x20u   /* deliver the whole sector (2340 bytes) */
#define MODE_XA_RT  0x40u   /* decode XA audio sectors in real time */
#define MODE_SPEED  0x80u   /* double speed */

/* libcd commands. */
enum {
    CDL_NOP = 0x01, CDL_SETLOC = 0x02, CDL_PLAY = 0x03, CDL_FORWARD = 0x04, CDL_BACKWARD = 0x05,
    CDL_READN = 0x06, CDL_STANDBY = 0x07, CDL_STOP = 0x08, CDL_PAUSE = 0x09, CDL_MUTE = 0x0B,
    CDL_DEMUTE = 0x0C, CDL_SETFILTER = 0x0D, CDL_SETMODE = 0x0E, CDL_GETPARAM = 0x0F,
    CDL_GETLOCL = 0x10, CDL_GETLOCP = 0x11, CDL_GETTN = 0x13, CDL_GETTD = 0x14,
    CDL_SEEKL = 0x15, CDL_SEEKP = 0x16, CDL_READS = 0x1B,
};

/* Interrupt results passed to callbacks, and the BIOS event for commands. */
#define CDL_DATA_READY      1u
#define CDL_COMPLETE        2u
#define EVENT_CLASS_CD      0xF0000003u
#define EVENT_CD_COMPLETE   0x0020u

/* Drive status byte. */
#define STATUS_ERROR   0x01u
#define STATUS_MOTOR   0x02u
#define STATUS_SHELL   0x10u   /* lid open / no disc */
#define STATUS_READING 0x20u

/* Subheader fields within a whole sector. */
#define SUB_FILE    4
#define SUB_CHANNEL 5
#define SUB_MODE    6
#define SUB_CODING  7
#define SUBMODE_AUDIO 0x04u
#define SUBMODE_DATA  0x08u

#define FIELDS_PER_SECOND 60

static struct {
    u8  streaming;
    u32 lba;                   /* next sector the drive reads */
    u32 mode;                  /* Setmode */
    u8  filter_file, filter_channel;
    int credit;                /* sector credit, see the top of the file */

    /* The data sector waiting for CdGetSector. */
    u8  buffer[DISC_WHOLE_SECTOR];
    u8  buffer_full;
    u32 buffer_pos;

    /* Channel of the last sector the game took in full (for read-ahead). */
    u8  taken_channel, taken_known;

    u32 sync_callback, ready_callback, data_callback;
} cd;

/* ---- MSF / BCD -------------------------------------------------------- */

static u8 to_bcd(u32 v) { return (u8)((v / 10) << 4 | v % 10); }
static u32 from_bcd(u8 v) { return (u32)(v >> 4) * 10 + (v & 15); }

/* Writes lba as BCD minute, second, frame (with the 2-second lead-in). */
static void put_msf(u32 addr, u32 lba)
{
    u32 t = lba + 150;
    mem_w8(addr + 0, to_bcd(t / (75 * 60)));
    mem_w8(addr + 1, to_bcd(t / 75 % 60));
    mem_w8(addr + 2, to_bcd(t % 75));
}

static s32 get_msf(u32 addr)
{
    return (s32)((from_bcd(mem_r8(addr)) * 60 + from_bcd(mem_r8(addr + 1))) * 75 + from_bcd(mem_r8(addr + 2))) - 150;
}

/* ---- XA ADPCM audio ----------------------------------------------------
 * A Form 2 audio sector carries 18 sound groups of 128 bytes: 16 bytes of
 * unit parameters (shift and filter per 28-sample unit), then 112 bytes of
 * 4-bit (8 units) or 8-bit (4 units) samples. Stereo interleaves units
 * left/right. Output is resampled from 37.8 or 18.9 kHz to the mixer rate. */

#define XA_GROUPS       18
#define XA_REPACKED     0x80   /* coding bit 7: the builder repacked the sector as SPU ADPCM */
#define XA_MAX_SAMPLES  4032
static const int xa_filter_k0[4] = { 0, 60, 115, 98 };
static const int xa_filter_k1[4] = { 0, 0, -52, -55 };

static struct {
    u8  filter_on, file, channel;   /* only this file/channel plays */
    u8  enabled, muted;
    s32 history[2][2];              /* previous two samples per channel */
    s32 phase;                      /* resampler position, in output-rate units */
    s16 last[2];
    u8  have_last;
    u32 rate;
    s16 pcm[2][XA_MAX_SAMPLES];
} xa;

static s32 clamp16(s32 v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : v; }

/* The platform's SPU2 voice player for XA the builder repacked as SPU ADPCM
 * (tools/ac3lib/xa_spu.py, game/platform/ps2/xa_voice.c). xa_voice_sector
 * returns 1 when the hardware plays the sector (then the model's decoded
 * output only feeds the model); xa_voice_stop follows every restart of the
 * decoder (its history starts again at zero, as a key-on starts a voice's). */
__attribute__((weak)) int xa_voice_sector(const u8 *blocks, int stereo, u32 rate, int silent)
{
    (void)blocks; (void)stereo; (void)rate; (void)silent;
    return 0;
}
__attribute__((weak)) void xa_voice_stop(void) {}

static void xa_restart(void)
{
    xa_voice_stop();
    memset(xa.history, 0, sizeof xa.history);
    xa.have_last = 0;
    xa.phase = 0;
}

static void xa_reset(void)
{
    xa_restart();
    xa.last[0] = xa.last[1] = 0;
    xa.rate = 0;
    xa.filter_on = xa.file = xa.channel = 0;
    xa.enabled = xa.muted = 0;
    dev_spu_cd_flush();
}

static void xa_stop(void)
{
    xa_restart();
    dev_spu_cd_flush();
}

static void xa_set_filter(u8 file, u8 channel)
{
    if (!xa.filter_on || file != xa.file || channel != xa.channel)
        xa_restart();
    xa.filter_on = 1;
    xa.file = file;
    xa.channel = channel;
}

static void xa_set_enabled(int on)
{
    if (xa.enabled && !on)
        xa_stop();
    xa.enabled = (u8)on;
}

/* Linear interpolation from rate to SPU_MIX_RATE, to the CD input: queued
 * as a run (the model works a frame out only when it reads it), and worked
 * out here only for a sound output that plays it (not when the SPU2 plays
 * the repacked sector itself or a replacement plays: spu_cd_output_muted).
 * Frame k of the run lies at phase + k rate output-rate units from its first
 * input sample; n frames reach past the last input. */
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_SPU_CHECK)
#define XA_OUTPUT_ALWAYS 1   /* (test builds: worked out anyway, to check the runs against) */
#else
#define XA_OUTPUT_ALWAYS 0
#endif
static void xa_resample_out(const s16 *left, const s16 *right, int count, u32 rate);
extern int spu_cd_output_muted;
static void xa_resample(const s16 *left, const s16 *right, int count, u32 rate)
{
    if (rate != xa.rate) {
        xa.rate = rate;
        xa.phase = 0;
        xa.have_last = 0;
    }
    if (count <= 0) return;
    if (!xa.have_last) {
        xa.last[0] = left[0];
        xa.last[1] = right[0];
        xa.have_last = 1;
    }
    const u32 R = SPU_MIX_RATE, span = (u32)count * R, p0 = (u32)xa.phase;
    const u32 n = (span - p0 + rate - 1) / rate;
    dev_spu_cd_run(left, right, count, rate, p0, xa.last, xa.muted, n);
    const s32 phase = (s32)(p0 + n * rate - span);   /* (where the frame-by-frame loop leaves it) */
    if (XA_OUTPUT_ALWAYS || !spu_cd_output_muted) {
        xa_resample_out(left, right, count, rate);
#if XA_OUTPUT_ALWAYS
        static u32 checked, differ;
        checked++;
        if ((xa.phase != phase || xa.last[0] != left[count - 1] || xa.last[1] != right[count - 1]) && differ++ < 10) {
            extern void rt_log(const char *fmt, ...);
            rt_log("XA resampler check: phase %ld, the loop's %ld\n", (long)phase, (long)xa.phase);
        }
        if (!(checked & 1023)) { extern void rt_log(const char *fmt, ...); rt_log("XA resampler check: %lu sectors, %lu differ\n", (unsigned long)checked, (unsigned long)differ); }
#endif
        return;
    }
    xa.phase = phase;
    xa.last[0] = left[count - 1];
    xa.last[1] = right[count - 1];
}
/* the frames themselves, for the sound output */
static void xa_resample_out(const s16 *left, const s16 *right, int count, u32 rate)
{
    const s32 out_rate = SPU_MIX_RATE;
    s16 out[512 * 2];
    int fill = 0;
    for (int i = 0; i < count; i++) {
        if (!xa.have_last) {
            xa.last[0] = left[i];
            xa.last[1] = right[i];
            xa.have_last = 1;
        }
        for (; xa.phase < out_rate; xa.phase += (s32)rate) {
            s32 t = xa.phase;
            s32 l = (xa.last[0] * (out_rate - t) + left[i] * t) / out_rate;
            s32 r = (xa.last[1] * (out_rate - t) + right[i] * t) / out_rate;
            if (xa.muted)
                l = r = 0;
            out[fill * 2 + 0] = (s16)clamp16(l);
            out[fill * 2 + 1] = (s16)clamp16(r);
            if (++fill == 512) {
                dev_spu_cd_output(out, fill);
                fill = 0;
            }
        }
        xa.phase -= out_rate;
        xa.last[0] = left[i];
        xa.last[1] = right[i];
    }
    if (fill)
        dev_spu_cd_output(out, fill);
}

__attribute__((weak)) int music_replace_sector(u8 file, u8 channel, u8 coding, u32 lba)
{
    (void)file; (void)channel; (void)coding; (void)lba;
    return 0;
}
#ifndef SPU_HARDWARE_BUILD
__attribute__((weak)) int spu_cd_output_muted;
#endif

#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_SPU_CHECK)
/* test builds: the decoders as they were, sample by sample, to check the
 * faster ones against (xa_decode_sector) */
static s16 s_ref_pcm[2][XA_MAX_SAMPLES];
static u32 s_ref_sectors, s_ref_differ;
static void xa_decode_ref(const u8 *audio, int repacked, int stereo, int eight_bit, s32 hist[2][2], int count[2])
{
    count[0] = count[1] = 0;
    if (repacked) {
        const int per = stereo ? 72 : 144;
        for (int ch = 0; ch < (stereo ? 2 : 1); ch++) {
            s32 *h = hist[ch];
            for (int b = 0; b < per; b++) {
                const u8 *blk = audio + (ch * per + b) * 16;
                const int shift = blk[0] & 0x0F, filter = blk[0] >> 4 & 3;
                for (int k = 0; k < 28; k++) {
                    const int byte = blk[2 + (k >> 1)];
                    const int nibble = (k & 1) ? byte >> 4 & 15 : byte & 15;
                    const s32 sample = (s16)(u16)(nibble << 12);
                    s32 v = clamp16((sample >> shift) + ((xa_filter_k0[filter] * h[0] + xa_filter_k1[filter] * h[1] + 32) >> 6));
                    h[1] = h[0]; h[0] = v;
                    if (count[ch] < XA_MAX_SAMPLES) s_ref_pcm[ch][count[ch]++] = (s16)v;
                }
            }
        }
        return;
    }
    for (int g = 0; g < XA_GROUPS; g++) {
        const u8 *params = audio + g * 128, *data = params + 16;
        const int units = eight_bit ? 4 : 8;
        for (int u = 0; u < units; u++) {
            const u8 p = params[4 + u];
            const int shift = p & 0x0F, filter = p >> 4 & 3, ch = stereo ? (u & 1) : 0;
            s32 *h = hist[ch];
            for (int k = 0; k < 28; k++) {
                s32 sample;
                if (eight_bit) sample = (s16)(u16)((u32)data[k * 4 + u] << 8);
                else { const int byte = data[k * 4 + (u >> 1)]; sample = (s16)(u16)(((u & 1) ? byte >> 4 & 15 : byte & 15) << 12); }
                s32 v = clamp16((sample >> shift) + ((xa_filter_k0[filter] * h[0] + xa_filter_k1[filter] * h[1] + 32) >> 6));
                h[1] = h[0]; h[0] = v;
                if (count[ch] < XA_MAX_SAMPLES) s_ref_pcm[ch][count[ch]++] = (s16)v;
            }
        }
    }
}
#define XA_DECODE_CHECK 1
#endif

static void xa_decode_sector(const u8 *s, u32 lba)
{
    u8 submode = s[SUB_MODE];
    if (!(submode & SUBMODE_AUDIO) || (submode & SUBMODE_DATA) || !xa.enabled)
        return;
    if (xa.filter_on && (s[SUB_FILE] != xa.file || s[SUB_CHANNEL] != xa.channel))
        return;
    const u8 coding = s[SUB_CODING] & 0x7F;
    const int repacked = s[SUB_CODING] & XA_REPACKED;
    int stereo = (coding & 3) == 1;
    int eight_bit = (coding >> 4 & 3) == 1;
    u32 rate = (coding >> 2 & 3) == 1 ? 18900 : 37800;
    const u8 *audio = s + 12;
    /* (xa.pcm is read only up to count[]: no clearing) */
    int count[2] = { 0, 0 };
#ifdef XA_DECODE_CHECK
    s32 ref_hist[2][2] = { { xa.history[0][0], xa.history[0][1] }, { xa.history[1][0], xa.history[1][1] } };
    int ref_count[2];
    xa_decode_ref(audio, repacked, stereo, eight_bit, ref_hist, ref_count);
#endif
    if (repacked) {
        /* The same samples from SPU ADPCM blocks (stereo: 72 left, then 72
         * right; mono: 144), with the same filters and history: a block's
         * filter and shift once, its bytes two samples at a time (144 * 28
         * samples at most: within XA_MAX_SAMPLES) */
        const int per = stereo ? 72 : 144;
        for (int ch = 0; ch < (stereo ? 2 : 1); ch++) {
            s32 h0 = xa.history[ch][0], h1 = xa.history[ch][1];
            s16 *out = xa.pcm[ch];
            for (int b = 0; b < per; b++) {
                const u8 *blk = audio + (ch * per + b) * 16;
                const int shift = blk[0] & 0x0F, filter = blk[0] >> 4 & 3;
                const s32 k0 = xa_filter_k0[filter], k1 = xa_filter_k1[filter];
                for (int k = 0; k < 14; k++) {
                    const u32 byte = blk[2 + k];
                    s32 v = clamp16(((s32)(s16)(u16)((byte & 15) << 12) >> shift) + ((k0 * h0 + k1 * h1 + 32) >> 6));
                    h1 = h0; h0 = v; *out++ = (s16)v;
                    v = clamp16(((s32)(s16)(u16)((byte >> 4) << 12) >> shift) + ((k0 * h0 + k1 * h1 + 32) >> 6));
                    h1 = h0; h0 = v; *out++ = (s16)v;
                }
            }
            xa.history[ch][0] = h0; xa.history[ch][1] = h1;
            count[ch] = per * 28;
        }
    } else {
        /* (18 groups of 4 or 8 units of 28: 4032 samples at most, within
         * XA_MAX_SAMPLES; a unit's filter, shift and history held in
         * registers, the sample width chosen once) */
        s32 h[2][2] = { { xa.history[0][0], xa.history[0][1] }, { xa.history[1][0], xa.history[1][1] } };
        const int units = eight_bit ? 4 : 8;
        for (int g = 0; g < XA_GROUPS; g++) {
            const u8 *params = audio + g * 128;
            const u8 *data = params + 16;
            for (int u = 0; u < units; u++) {
                const u8 p = params[4 + u];
                const int shift = p & 0x0F, filter = p >> 4 & 3;
                const int ch = stereo ? (u & 1) : 0;
                const s32 k0 = xa_filter_k0[filter], k1 = xa_filter_k1[filter];
                s32 h0 = h[ch][0], h1 = h[ch][1];
                s16 *out = &xa.pcm[ch][count[ch]];
                if (eight_bit) {
                    for (int k = 0; k < 28; k++) {
                        const s32 v = clamp16(((s32)(s16)(u16)((u32)data[k * 4 + u] << 8) >> shift) + ((k0 * h0 + k1 * h1 + 32) >> 6));
                        h1 = h0; h0 = v; out[k] = (s16)v;
                    }
                } else {
                    const u8 *d = data + (u >> 1);
                    const int hi = u & 1;
                    for (int k = 0; k < 28; k++) {
                        const u32 byte = d[k * 4];
                        const u32 nibble = hi ? byte >> 4 : byte & 15;
                        const s32 v = clamp16(((s32)(s16)(u16)(nibble << 12) >> shift) + ((k0 * h0 + k1 * h1 + 32) >> 6));
                        h1 = h0; h0 = v; out[k] = (s16)v;
                    }
                }
                h[ch][0] = h0; h[ch][1] = h1;
                count[ch] += 28;
            }
        }
        xa.history[0][0] = h[0][0]; xa.history[0][1] = h[0][1];
        xa.history[1][0] = h[1][0]; xa.history[1][1] = h[1][1];
    }
#ifdef XA_DECODE_CHECK
    {
        extern void rt_log(const char *fmt, ...);
        int bad = ref_count[0] != count[0] || ref_count[1] != count[1] || memcmp(ref_hist, xa.history, sizeof ref_hist);
        for (int ch = 0; ch < 2 && !bad; ch++) bad = memcmp(s_ref_pcm[ch], xa.pcm[ch], (size_t)count[ch] * 2) != 0;
        s_ref_sectors++;
        if (bad && s_ref_differ++ < 20) rt_log("XA decode check: sector %lu differs from the reference decoder\n", (unsigned long)lba);
        if (!(s_ref_sectors & 1023)) rt_log("XA decode check: %lu sectors, %lu differ\n", (unsigned long)s_ref_sectors, (unsigned long)s_ref_differ);
    }
#endif
    /* The game's model always hears the disc's audio; the platform may play
     * its own (remastered music) in place of this sector. */
    const int replaced = music_replace_sector(s[SUB_FILE], s[SUB_CHANNEL], coding, lba);
    /* repacked 4-bit XA: the SPU2 plays the blocks themselves */
    const int by_voice = repacked && !eight_bit && xa_voice_sector(audio, stereo, rate, replaced || xa.muted);
    spu_cd_output_muted = replaced || by_voice;
    if (stereo)
        xa_resample(xa.pcm[0], xa.pcm[1], count[0] < count[1] ? count[0] : count[1], rate);
    else
        xa_resample(xa.pcm[0], xa.pcm[0], count[0], rate);
    spu_cd_output_muted = 0;
}

/* ---- the drive ------------------------------------------------------ */

/* Where CdGetSector starts within a whole sector, by Setmode size. */
static u32 delivery_offset(void)
{
    return (cd.mode & MODE_SIZE1) ? 0 : (cd.mode & MODE_SIZE0) ? 4 : 12;
}

/* Reads the next sector: audio goes to XA (0), data fills the buffer (1),
 * -1 at the end of the disc. */
static int read_next(void)
{
    if (!disc_read(cd.lba, cd.buffer))
        return -1;
    {   /* The header's address is where the sector is read from. On the
         * joined disc (tools/ac3lib/merge.py) disc 2's streams sit further
         * on but keep their disc-2 headers; the game takes a stream's
         * position from the header (kcd_stream_reader) and, ahead of its
         * end by the difference, never ended it: disc-2 missions stalled
         * after their first radio call. Elsewhere the same bytes. */
        const u32 t = cd.lba + 150;
        cd.buffer[0] = (u8)((t / 4500 / 10) << 4 | t / 4500 % 10);
        cd.buffer[1] = (u8)((t / 75 % 60 / 10) << 4 | t / 75 % 60 % 10);
        cd.buffer[2] = (u8)((t % 75 / 10) << 4 | t % 75 % 10);
    }
    cd.lba++;
    if (!(cd.buffer[SUB_MODE] & SUBMODE_DATA)) {
        xa_decode_sector(cd.buffer, cd.lba - 1);
        return 0;
    }
    cd.buffer_full = 1;
    cd.buffer_pos = delivery_offset();
    return 1;
}

/* The PS2 build reading from a disc: is the next sector in yet
 * (platform/ps2/disc.c)? Elsewhere always. */
#ifdef _EE
int disc_sector_ready(u32 lba);
#else
static inline int disc_sector_ready(u32 lba) { (void)lba; return 1; }
#endif

/* Reads until a data sector is buffered (skipping interleaved audio).
 * wait 0: stop (0) at a sector not read in yet. */
static int read_data_(int wait)
{
    for (int tries = 0; tries < 4096; tries++) {
        if (!wait && !disc_sector_ready(cd.lba))
            return 0;
        int r = read_next();
        if (r < 0)
            return 0;
        if (r > 0)
            return 1;
    }
    return 0;
}
static int read_data(void) { return read_data_(1); }

static u8 drive_status(void)
{
    if (!disc_present())
        return STATUS_SHELL | STATUS_ERROR;
    return STATUS_MOTOR | (cd.streaming ? STATUS_READING : 0);
}

/* The 8-byte libcd result: status first. */
static void write_status(u32 result)
{
    if (!result)
        return;
    for (u32 k = 0; k < 8; k++)
        mem_w8(result + k, 0);
    mem_w8(result, drive_status());
}

static void callback(u32 fn, u32 intr, u32 result)
{
    if (fn)
        call_guest(fn, intr, result);
}

static void command(u32 com, u32 param, u32 result)
{
    int reports_status = 1;   /* the Get* commands return their own result */
    switch (com) {
    case CDL_SETLOC:
        if (param) {
            s32 t = get_msf(param);
            u32 lba = t > 0 ? (u32)t : 0;
            if (lba != cd.lba) {
                cd.lba = lba;
                cd.buffer_full = 0;
                cd.taken_known = 0;
                if (cd.credit > 0)
                    cd.credit = 0;
            }
        }
        break;
    case CDL_SETMODE:
        cd.mode = param ? mem_r8(param) : 0;
        xa_set_enabled((cd.mode & MODE_XA_RT) != 0);
        break;
    case CDL_GETTN:   /* one track */
        if (result) {
            mem_w8(result, 0x01);
            mem_w8(result + 1, 0x01);
        }
        reports_status = 0;
        break;
    case CDL_GETTD:
        if (result)
            put_msf(result, disc_sector_count());
        reports_status = 0;
        break;
    case CDL_GETLOCL:
    case CDL_GETLOCP:
        if (result) {
            put_msf(result, cd.lba);
            mem_w8(result + 3, 1);
        }
        reports_status = 0;
        break;
    case CDL_READN:
    case CDL_READS:
        disc_note_read(cd.lba);
        cd.streaming = 1;
        break;
    case CDL_PAUSE:
    case CDL_STOP:
    case CDL_STANDBY:
        cd.streaming = 0;
        xa_stop();
        break;
    case CDL_MUTE:   xa.muted = 1; break;
    case CDL_DEMUTE: xa.muted = 0; break;
    case CDL_SETFILTER:
        if (param) {
            cd.filter_file = mem_r8(param);
            cd.filter_channel = mem_r8(param + 1);
            xa_set_filter(cd.filter_file, cd.filter_channel);
        }
        break;
    default:
        break;
    }
    if (reports_status)
        write_status(result);
    psx_deliver_event(EVENT_CLASS_CD, EVENT_CD_COMPLETE);
}

/* Sectors per second at the current speed. */
static int drive_rate(void) { return (cd.mode & MODE_SPEED) ? 150 : 75; }


/* Streams one sector; a data sector raises the ready and data callbacks.
 * -2: not read in yet (the drive waits, as through a seek). */
static int deliver_one(void)
{
    if (!disc_sector_ready(cd.lba))
        return -2;
    int r = read_next();
    if (r <= 0)
        return r;
    callback(cd.ready_callback, CDL_DATA_READY, 0);
    callback(cd.data_callback, CDL_DATA_READY, 0);
    return 1;
}

void dev_cd_tick(void)
{
    cd.credit += drive_rate();
    if (!cd.streaming) {
        if (cd.credit > 0)
            cd.credit = 0;
        return;
    }
    while (cd.credit >= FIELDS_PER_SECOND) {
        const int r = deliver_one();
        if (r == -2) { cd.credit = FIELDS_PER_SECOND; break; }   /* (waiting for the disc: no burst after) */
        if (r < 0)
            break;
        cd.credit -= FIELDS_PER_SECOND;
        if (!cd.streaming)
            break;
    }
}

/* Does the buffered sector end the movie frame the game is reading?
 * (STR sectors start with a header: 0x0160 tag, chunk number, chunk count.) */
static int buffer_ends_frame(void)
{
    if (cd.taken_known && cd.buffer[SUB_CHANNEL] != cd.taken_channel)
        return 0;
    const u8 *p = cd.buffer + 12;
    u32 chunks = p[2] | (u32)p[3] << 8;
    return p[0] == 1 && chunks != 0 && (u32)p[1] + 1 >= chunks;
}

/* While the MDEC decodes a frame, stream the next one in ahead of time (the
 * credit goes negative; VSync pays it back). */
void dev_cd_stream_ahead(void)
{
    if (!cd.streaming)
        return;
    for (int i = 0; i < 256; i++) {
        int r = deliver_one();
        if (r < 0)
            break;
        cd.credit -= FIELDS_PER_SECOND;
        if (!cd.streaming || (r == 1 && buffer_ends_frame()))
            break;
    }
}

int dev_cd_debt_frames(void)
{
    int rate = drive_rate();
    return cd.credit >= 0 ? 0 : (-cd.credit + rate - 1) / rate;
}

/* ---- libcd services ------------------------------------------------- */

u32 psx_cd_init(void)
{
    cd.lba = 0;
    cd.mode = 0;
    return disc_present() ? 1 : 0;
}

u32 psx_cd_reset(u32 mode)
{
    (void)mode;
    cd.streaming = 0;
    cd.lba = 0;
    xa_reset();
    return 1;
}

u32 psx_cd_both_discs(void) { return disc_both(); }
void psx_cd_pack_follow(u32 number) { disc_follow(number); }

static u32 swap_callback(u32 *slot, u32 fn)
{
    u32 prev = *slot;
    *slot = fn;
    return prev;
}
u32 psx_cd_sync_callback(u32 fn)  { return swap_callback(&cd.sync_callback, fn); }
u32 psx_cd_ready_callback(u32 fn) { return swap_callback(&cd.ready_callback, fn); }
u32 psx_cd_data_callback(u32 fn)  { return swap_callback(&cd.data_callback, fn); }

u32 psx_cd_control(u32 com, u32 param, u32 result)   { command(com & 0xFF, param, result); return 1; }
u32 psx_cd_control_b(u32 com, u32 param, u32 result) { command(com & 0xFF, param, result); return 1; }

/* CdControlF: no wait; completion is reported through the sync callback. */
u32 psx_cd_control_f(u32 com, u32 param)
{
    command(com & 0xFF, param, 0);
    callback(cd.sync_callback, CDL_COMPLETE, 0);
    return 1;
}

u32 psx_cd_sync(u32 mode, u32 result)
{
    (void)mode;
    write_status(result);
    return CDL_COMPLETE;
}

/* CD_ready (libcd internal): is the drive streaming? */
u32 psx_cd_ready_raw(u32 result)
{
    write_status(result);
    return cd.streaming;
}

/* CdReady: is a data sector waiting? */
u32 psx_cd_ready(u32 mode, u32 result)
{
    (void)mode;
    if (cd.streaming && !cd.buffer_full)
        read_data_(0);      /* (a disc still seeking: not ready yet) */
    write_status(result);
    return cd.streaming && cd.buffer_full;
}

u32 psx_cd_mix(u32 vol) { (void)vol; return 1; }

s32 psx_cd_pos_to_int(u32 loc) { return get_msf(loc); }

u32 psx_cd_int_to_pos(s32 lba, u32 loc)
{
    put_msf(loc, (u32)lba);
    mem_w8(loc + 3, 0);
    return loc;
}

/* CdSearchFile(fp, "\\DIR\\NAME;1"): fills a CdlFILE (position, size, name). */
u32 psx_cd_search_file(u32 fp, u32 name_addr)
{
    char path[64], name[64];
    u32 n = 0;
    for (; n < 63 && (path[n] = (char)mem_r8(name_addr + n)) != 0; n++)
        ;
    path[n] = 0;
    const char *base = path;
    for (const char *p = path; *p; p++)
        if (*p == '\\' || *p == '/')
            base = p + 1;
    n = 0;
    for (; base[n] && base[n] != ';' && n < 63; n++)
        name[n] = base[n];
    name[n] = 0;
    u32 lba, size;
    if (!fp || !disc_present() || !disc_find(name, &lba, &size))
        return 0;
    put_msf(fp, lba);
    mem_w8(fp + 3, 0);
    mem_w32(fp + 4, size);
    for (u32 k = 0; k < 16; k++)
        mem_w8(fp + 8 + k, k < 15 && k < n ? (u8)name[k] : 0);
    return fp;
}

/* CdRead: block read of 2048-byte sectors from the Setloc position. */
u32 psx_cd_read(u32 sectors, u32 dst, u32 mode)
{
    cd.mode = mode;
    u8 whole[DISC_WHOLE_SECTOR];
    u32 done = 0;
    disc_note_read(cd.lba);
    for (; done < sectors; done++) {
        if (!disc_read(cd.lba + done, whole))
            break;
        u8 *out = mem_ptr(dst + done * DISC_USER_SECTOR, DISC_USER_SECTOR);
        if (!out)
            break;
        memcpy(out, whole + 12, DISC_USER_SECTOR);
    }
    cd.lba += done;
    psx_deliver_event(EVENT_CLASS_CD, EVENT_CD_COMPLETE);
    return done == sectors;
}

u32 psx_cd_read_sync(u32 mode, u32 result)
{
    (void)mode;
    if (result)
        mem_w8(result, STATUS_MOTOR);
    return 0;
}

/* CdGetSector(dst, words): copies from the buffered data sector. */
u32 psx_cd_get_sector(u32 dst, u32 words)
{
    u32 bytes = words * 4;
    if (!cd.buffer_full && !read_data())
        return 0;
    u8 *out = mem_ptr(dst, bytes);
    if (!out)
        return 0;
    if (cd.buffer_pos >= DISC_WHOLE_SECTOR)
        cd.buffer_pos = delivery_offset();
    if (bytes > DISC_WHOLE_SECTOR - cd.buffer_pos)
        bytes = DISC_WHOLE_SECTOR - cd.buffer_pos;
    memcpy(out, cd.buffer + cd.buffer_pos, bytes);
    if (bytes >= 512) {
        cd.taken_channel = cd.buffer[SUB_CHANNEL];
        cd.taken_known = 1;
    }
    cd.buffer_pos += bytes;
    if (cd.buffer_pos >= DISC_WHOLE_SECTOR)
        cd.buffer_full = 0;
    return 1;
}
