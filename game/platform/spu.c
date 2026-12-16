/*
 * platform/spu.c - the sound processor as libspu presents it, with a
 * software voice engine.
 *
 * The game drives sound through libspu: it uploads ADPCM samples into the
 * 512 KB sound RAM (SpuSetTransferStartAddr + SpuWrite), sets voice
 * attributes (pitch, volume, ADSR envelope, start and loop addresses), keys
 * voices on and off, configures reverb, and polls key status to know when
 * a sound has finished. CD audio (XA, from platform/cd.c) is mixed in too.
 *
 * This file models all of that and mixes the 24 voices in software at
 * 44.1 kHz, one field of samples per field (dev_spu_pump), exactly as the
 * PS1's SPU would: ADPCM decoding, 4-tap Gaussian interpolation, ADSR
 * envelopes, volume sweeps, and the reverb unit running at 22.05 kHz in the
 * work area at the top of sound RAM. The game reads some of this back (key
 * status follows the envelopes; SpuReadDecodedData returns the CD and
 * voice 1/3 output), so the timing matters, not just the sound.
 *
 * The host check compares this mixer's output with the reference bit for
 * bit. On the PS2 the mixed stream goes out through the runtime's audio
 * output; moving the voices onto SPU2 (same ADPCM format, same envelope
 * model) is the planned replacement (docs/PLATFORM.md).
 *
 * Only the libspu services the game calls are provided. The game manages
 * sound RAM itself (no SpuMalloc), uses no noise or pitch-LFO voices, and
 * never mutes the SPU, so those parts of libspu are absent.
 *
 * Behaviour follows upstream AC3-decomp's machine/spu.cpp (used with the
 * author's permission), rewritten in C.
 */
#include "core/hw.h"
#include "core/mem.h"
#include "platform/machine.h"
#include "platform/spu.h"

#include <math.h>
#include <string.h>

#include "platform/spu_gauss.h"

void rt_log(const char *fmt, ...);

/* Hardware sound (the PS2 build): the voices play on SPU2 (platform/ps2/
 * spu2.c), driven through the snd_hw_* hooks below. This file then runs only
 * the parts of the model the game can observe -- envelopes and sample ends
 * (key status), the CD and voice 1/3 output rings (SpuReadDecodedData), the
 * master volume readback -- and skips interpolation, voice volume sweeps and
 * the reverb unit, which only shape the sound. CD audio goes straight to the
 * audio output. The host build mixes everything in software. */
#if defined(_EE) && !defined(SPU_SOFTWARE)
#define SPU_HARDWARE 1
#endif

/* Default hooks: nothing to drive (the software mixer is the sound). */
__attribute__((weak)) void snd_hw_reset(void) {}
__attribute__((weak)) void snd_hw_ram_write(u32 addr, u32 size) { (void)addr; (void)size; }
__attribute__((weak)) void snd_hw_voice(int v, const struct snd_voice *sv) { (void)v; (void)sv; }
__attribute__((weak)) void snd_hw_loop(int v, u32 addr) { (void)v; (void)addr; }
__attribute__((weak)) void snd_hw_keys(u32 on, u32 off) { (void)on; (void)off; }
__attribute__((weak)) void snd_hw_master(const s16 vol[2], const s16 mode[2]) { (void)vol; (void)mode; }
__attribute__((weak)) void snd_hw_reverb(const struct snd_reverb *rv) { (void)rv; }
__attribute__((weak)) void snd_hw_cd_settings(const s32 vol[2], int mix, int reverb) { (void)vol; (void)mix; (void)reverb; }

#define SPU_RAM_SIZE   0x80000u
#define SPU_VOICES     24
#define ADDR_MASK      (SPU_RAM_SIZE - 16u)   /* ADPCM blocks are 16 bytes */

/* Sound RAM layout: 0x000..0x3FF CD left, 0x400..0x7FF CD right,
 * 0x800..0xBFF voice 1, 0xC00..0xFFF voice 3 (512 samples each, ring). */
#define DECODED_FRAMES 0x200u

/* Mix rate per NTSC field: 44100 * 1001 / 60000 frames (735.735). */
#define FIELD_FRAMES_NUM (44100u * 1001u)
#define FIELD_FRAMES_DEN 60000u

/* libspu on/off arguments. */
#define LIB_OFF        0
#define LIB_ON         1
#define LIB_CD_ONLY    5
#define LIB_VOICE_ONLY 6
#define LIB_BIT        8

/* SpuGetKeyStatus results. */
enum { KEY_OFF = 0, KEY_ON = 1, KEY_OFF_ENV_ON = 2, KEY_ON_ENV_OFF = 3 };

/* Volume (and envelope) modes. */
enum {
    VOL_DIRECT, VOL_LINEAR_INC, VOL_LINEAR_INC_REV, VOL_LINEAR_DEC, VOL_LINEAR_DEC_REV,
    VOL_EXP_INC, VOL_EXP_INC_REV, VOL_EXP_DEC,
};
#define VOL_MAX 0x3FFF

enum { ENV_OFF, ENV_ATTACK, ENV_DECAY, ENV_SUSTAIN, ENV_RELEASE };

/* ADPCM block flags (byte 1 of each 16-byte block). */
#define BLOCK_LOOP_END   0x01u
#define BLOCK_REPEAT     0x02u   /* at loop end: jump to the loop start and keep playing */
#define BLOCK_LOOP_START 0x04u

/* SpuVoiceAttr layout and SpuSetVoiceAttr mask bits. */
enum {
    VA_VOICES = 0, VA_MASK = 4, VA_VOL_L = 8, VA_VOL_R = 10, VA_VOLMODE_L = 12, VA_VOLMODE_R = 14,
    VA_PITCH = 20, VA_NOTE = 22, VA_SAMPLE_NOTE = 24, VA_ADDR = 28, VA_LOOP_ADDR = 32,
    VA_A_MODE = 36, VA_S_MODE = 40, VA_R_MODE = 44, VA_AR = 48, VA_DR = 50, VA_SR = 52, VA_RR = 54,
    VA_SL = 56, VA_ADSR1 = 58, VA_ADSR2 = 60,
};
enum {
    SV_VOL_L = 1u << 0, SV_VOL_R = 1u << 1, SV_VOLMODE_L = 1u << 2, SV_VOLMODE_R = 1u << 3,
    SV_PITCH = 1u << 4, SV_NOTE = 1u << 5, SV_SAMPLE_NOTE = 1u << 6, SV_ADDR = 1u << 7,
    SV_A_MODE = 1u << 8, SV_S_MODE = 1u << 9, SV_R_MODE = 1u << 10, SV_AR = 1u << 11, SV_DR = 1u << 12,
    SV_SR = 1u << 13, SV_RR = 1u << 14, SV_SL = 1u << 15, SV_LOOP_ADDR = 1u << 16, SV_ADSR1 = 1u << 17,
    SV_ADSR2 = 1u << 18,
};

/* SpuCommonAttr layout and mask bits. */
enum {
    CA_MASK = 0, CA_MVOL_L = 4, CA_MVOL_R = 6, CA_MVOLMODE_L = 8, CA_MVOLMODE_R = 10,
    CA_MVOLX_L = 12, CA_MVOLX_R = 14, CA_CD_VOL_L = 16, CA_CD_VOL_R = 18, CA_CD_REVERB = 20, CA_CD_MIX = 24,
};
enum {
    SC_MVOL_L = 1u << 0, SC_MVOL_R = 1u << 1, SC_MVOLMODE_L = 1u << 2, SC_MVOLMODE_R = 1u << 3,
    SC_CD_VOL_L = 1u << 6, SC_CD_VOL_R = 1u << 7, SC_CD_REVERB = 1u << 8, SC_CD_MIX = 1u << 9,
};

/* SpuReverbAttr layout and mask bits. */
enum { RA_MASK = 0, RA_MODE = 4, RA_DEPTH_L = 8, RA_DEPTH_R = 10, RA_DELAY = 12, RA_FEEDBACK = 16 };
enum { SR_MODE = 1u << 0, SR_DEPTH_L = 1u << 1, SR_DEPTH_R = 1u << 2, SR_DELAY = 1u << 3, SR_FEEDBACK = 1u << 4 };

#define REVERB_MODES      10
#define REVERB_ECHO       7
#define REVERB_DELAY      8
#define REVERB_CLEAR_WORK 0x100u

/* ---- reverb presets (libspu SpuSetReverbModeParam) --------------------
 * Work area start (in 8-byte units) and the 32 reverb unit registers per
 * mode: off, room, studio small/medium/large, hall, space echo, echo,
 * delay, pipe. */
static const u16 reverb_work_start_units[REVERB_MODES] = {
    0xFFFE, 0xFB28, 0xFC18, 0xF6F8, 0xF204, 0xEA44, 0xE128, 0xCFF8, 0xCFF8, 0xF880,
};
static const u16 reverb_preset[REVERB_MODES][32] = {
    {0},
    {0x007D, 0x005B, 0x6D80, 0x54B8, 0xBED0, 0x0000, 0x0000, 0xBA80, 0x5800, 0x5300, 0x04D6, 0x0333, 0x03F0, 0x0227,
     0x0374, 0x01EF, 0x0334, 0x01B5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01B4, 0x0136,
     0x00B8, 0x005C, 0x8000, 0x8000},
    {0x0033, 0x0025, 0x70F0, 0x4FA8, 0xBCE0, 0x4410, 0xC0F0, 0x9C00, 0x5280, 0x4EC0, 0x03E4, 0x031B, 0x03A4, 0x02AF,
     0x0372, 0x0266, 0x031C, 0x025D, 0x025C, 0x018E, 0x022F, 0x0135, 0x01D2, 0x00B7, 0x018F, 0x00B5, 0x00B4, 0x0080,
     0x004C, 0x0026, 0x8000, 0x8000},
    {0x00B1, 0x007F, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xB4C0, 0x5280, 0x4EC0, 0x0904, 0x076B, 0x0824, 0x065F,
     0x07A2, 0x0616, 0x076C, 0x05ED, 0x05EC, 0x042E, 0x050F, 0x0305, 0x0462, 0x02B7, 0x042F, 0x0265, 0x0264, 0x01B2,
     0x0100, 0x0080, 0x8000, 0x8000},
    {0x00E3, 0x00A9, 0x6F60, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xA680, 0x5680, 0x52C0, 0x0DFB, 0x0B58, 0x0D09, 0x0A3C,
     0x0BD9, 0x0973, 0x0B59, 0x08DA, 0x08D9, 0x05E9, 0x07EC, 0x04B0, 0x06EF, 0x03D2, 0x05EA, 0x031D, 0x031C, 0x0238,
     0x0154, 0x00AA, 0x8000, 0x8000},
    {0x01A5, 0x0139, 0x6000, 0x5000, 0x4C00, 0xB800, 0xBC00, 0xC000, 0x6000, 0x5C00, 0x15BA, 0x11BB, 0x14C2, 0x10BD,
     0x11BC, 0x0DC1, 0x11C0, 0x0DC3, 0x0DC0, 0x09C1, 0x0BC4, 0x07C1, 0x0A00, 0x06CD, 0x09C2, 0x05C1, 0x05C0, 0x041A,
     0x0274, 0x013A, 0x8000, 0x8000},
    {0x033D, 0x0231, 0x7E00, 0x5000, 0xB400, 0xB000, 0x4C00, 0xB000, 0x6000, 0x5400, 0x1ED6, 0x1A31, 0x1D14, 0x183B,
     0x1BC2, 0x16B2, 0x1A32, 0x15EF, 0x15EE, 0x1055, 0x1334, 0x0F2D, 0x11F6, 0x0C5D, 0x1056, 0x0AE1, 0x0AE0, 0x07A2,
     0x0464, 0x0232, 0x8000, 0x8000},
    {0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x8100, 0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005,
     0x0000, 0x0000, 0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1004, 0x1002,
     0x0004, 0x0002, 0x8000, 0x8000},
    {0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005,
     0x0000, 0x0000, 0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1004, 0x1002,
     0x0004, 0x0002, 0x8000, 0x8000},
    {0x0017, 0x0013, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0x8500, 0x5F80, 0x54C0, 0x0371, 0x02AF, 0x02E5, 0x01DF,
     0x02B0, 0x01D7, 0x0358, 0x026A, 0x01D6, 0x011E, 0x012D, 0x00B1, 0x011F, 0x0059, 0x01A0, 0x00E3, 0x0058, 0x0040,
     0x0028, 0x0014, 0x8000, 0x8000},
};

/* Reverb unit registers (index into the 32). */
enum {
    RV_FB_SRC_A = 0, RV_FB_SRC_B = 1, RV_IIR_ALPHA = 2, RV_ACC_COEF_A = 3, RV_ACC_COEF_B = 4, RV_ACC_COEF_C = 5,
    RV_ACC_COEF_D = 6, RV_IIR_COEF = 7, RV_FB_ALPHA = 8, RV_FB_X = 9, RV_IIR_DEST_A = 10, RV_ACC_SRC_A = 12,
    RV_ACC_SRC_B = 14, RV_IIR_SRC_A = 16, RV_IIR_DEST_B = 18, RV_ACC_SRC_C = 20, RV_ACC_SRC_D = 22, RV_IIR_SRC_B = 24,
    RV_MIX_DEST_A = 26, RV_MIX_DEST_B = 28, RV_IN_COEF = 30,
};

/* ---- state ------------------------------------------------------------ */

/* What the game set for a voice. */
struct voice_attr {
    u32 start_addr;
    u16 pitch, note, sample_note;
    s16 vol[2], vol_mode[2];
    u16 adsr1, adsr2;
    u8  keyed_on;
};

/* What the voice engine is doing with it. */
struct voice_run {
    u32 addr;             /* current ADPCM block */
    u8  have_block, flags;
    s16 samples[28];      /* decoded current block */
    s16 history[2];
    int index;            /* next sample in the block */
    u32 counter;          /* pitch counter: 12 fractional bits */
    s16 window[4];        /* interpolation taps */
    int phase;            /* envelope phase */
    s32 env;
    u32 env_div;
    s32 vol[2], vol_cycles[2];   /* current (sweeping) volume */
    u32 loop_addr;
    u8  keep_loop_addr;   /* loop address set while playing: ignore loop-start flags */
};

#define CD_FIFO_FRAMES 32768u

static struct {
    u8 ram[SPU_RAM_SIZE];
    u8 ready;

    struct voice_attr attr[SPU_VOICES];
    struct voice_run run[SPU_VOICES];

    /* Master volume as set, and as currently swept. */
    s16 mvol[2], mvol_mode[2];
    s32 master[2], master_mode[2], master_cur[2], master_cycles[2];

    /* CD audio input. */
    s16 cd_vol_set[2];
    s32 cd_vol[2];
    u8  cd_reverb, cd_mix;
    u32 cd_read, cd_write;   /* frames queued (dev_spu_cd_run), read; at most CD_FIFO_FRAMES apart */

    u32 reverb_voices;
    u32 decoded_pos;
    u32 voice_rings_read;   /* the game has read voices 1/3's output rings (SpuReadDecodedData) */
    u32 field_frac;
    u32 transfer_addr, transfer_mode;

    /* Reverb unit. */
    u16 rv[32];
    u32 rv_base, rv_cur;
    s32 rv_vol[2];
    u8  rv_enable;
    s16 rv_down[2][128], rv_up[2][64];
    u32 rv_pos;

    /* libspu reverb settings. */
    u8  rev_on, rev_reserved;
    u16 rev_start_units;
    int rev_mode;
    s16 rev_depth[2];
    s32 rev_delay, rev_feedback;
} spu = {
    .mvol = { 0x3FFF, 0x3FFF },
    .cd_vol_set = { 0x7FFF, 0x7FFF },
    .transfer_addr = 0x1010,
};

/* Pitch from note: 32768 * 2^(semitone / 12) and 32768 * 2^(fine / 1536). */
static u16 semitone_ratio[12], fine_ratio[128];

static void pitch_tables_init(void)
{
    if (semitone_ratio[0])
        return;
    for (int i = 0; i < 12; i++)
        semitone_ratio[i] = (u16)floor(32768.0 * pow(2.0, i / 12.0));
    for (int i = 0; i < 128; i++)
        fine_ratio[i] = (u16)floor(32768.0 * pow(2.0, i / 1536.0));
}

const u8 *spu_ram(void) { return spu.ram; }

/* ---- helpers ---------------------------------------------------------- */

static s32 clamp16(s32 v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : v; }
static s16 sat16(s32 v) { return (s16)clamp16(v); }

static u32 adsr_attack_rate(u16 a1)    { return (a1 >> 8) & 0x7Fu; }
static u32 adsr_attack_exp(u16 a1)     { return (a1 >> 15) & 1u; }
static u32 adsr_decay_rate(u16 a1)     { return (a1 >> 4) & 0x0Fu; }
static u32 adsr_sustain_level(u16 a1)  { return a1 & 0x0Fu; }
static u32 adsr_sustain_rate(u16 a2)   { return (a2 >> 6) & 0x7Fu; }
static u32 adsr_sustain_exp(u16 a2)    { return (a2 >> 15) & 1u; }
static u32 adsr_sustain_dec(u16 a2)    { return (a2 >> 14) & 1u; }
static u32 adsr_release_rate(u16 a2)   { return a2 & 0x1Fu; }
static u32 adsr_release_exp(u16 a2)    { return (a2 >> 5) & 1u; }

static int mode_exponential(s32 m) { return m == VOL_EXP_INC || m == VOL_EXP_INC_REV || m == VOL_EXP_DEC; }
static int mode_decreasing(s32 m)  { return m == VOL_LINEAR_DEC || m == VOL_LINEAR_DEC_REV || m == VOL_EXP_DEC; }

static s16 ram16(u32 byte_addr)
{
    s16 v;
    memcpy(&v, spu.ram + byte_addr, 2);
    return v;
}

static void ram16_put(u32 byte_addr, s16 v) { memcpy(spu.ram + byte_addr, &v, 2); }

/* ---- ADPCM ------------------------------------------------------------
 * A 16-byte block: shift/filter byte, flags byte, 14 bytes of 4-bit samples
 * (28 samples), each predicted from the previous two. */

static const int adpcm_k0[16] = { 0, 60, 115, 98, 122 };
static const int adpcm_k1[16] = { 0, 0, -52, -55, -60 };

static u8 adpcm_decode(const u8 *block, s16 out[28], s16 history[2])
{
    int shift = block[0] & 0x0F, filter = block[0] >> 4 & 0x0F, nibble_mask = 0x0F;
    if (shift > 12) {   /* invalid shifts behave as shift 8 with the low nibble bits cleared */
        shift = 8;
        nibble_mask = 0x08;
    }
    for (int i = 0; i < 28; i++) {
        int nibble = block[2 + i / 2] >> ((i & 1) ? 4 : 0) & nibble_mask;
        s32 s = (s32)(s16)(u16)(nibble << 12) >> shift;
        s += (history[1] * adpcm_k1[filter]) >> 6;
        s += (history[0] * adpcm_k0[filter]) >> 6;
        out[i] = sat16(s);
        history[1] = history[0];
        history[0] = out[i];
    }
    return block[1];
}

static void voice_load_block(struct voice_run *r, int decode)
{
    r->addr &= ADDR_MASK;
    if (decode)
        r->flags = adpcm_decode(spu.ram + r->addr, r->samples, r->history);
    else
        r->flags = spu.ram[r->addr + 1];   /* only the loop flags matter */
    if ((r->flags & BLOCK_LOOP_START) && !r->keep_loop_addr)
        r->loop_addr = r->addr;
    r->index = 0;
    r->have_block = 1;
}

static void voice_silence(struct voice_run *r)
{
    r->env = 0;
    r->phase = ENV_OFF;
}

/* Shifts the next decoded sample into the interpolation window; 0 when the
 * sample ended (a loop end without repeat). */
static int voice_next_sample(struct voice_run *r, int decode)
{
    if (!r->have_block || r->index >= 28) {
        if (r->have_block) {
            if (r->flags & BLOCK_LOOP_END) {
                r->addr = r->loop_addr;
                if (!(r->flags & BLOCK_REPEAT)) {
                    voice_silence(r);
                    return 0;
                }
            } else {
                r->addr += 16;
            }
        }
        voice_load_block(r, decode);
    }
    r->window[0] = r->window[1];
    r->window[1] = r->window[2];
    r->window[2] = r->window[3];
    r->window[3] = r->samples[r->index++];
    return 1;
}

static s32 voice_interpolate(const struct voice_run *r)
{
    int i = (int)(r->counter >> 4 & 0xFF);
    s32 sum = spu_gauss_table[0x0FF - i] * r->window[0] + spu_gauss_table[0x1FF - i] * r->window[1] +
              spu_gauss_table[0x100 + i] * r->window[2] + spu_gauss_table[0x000 + i] * r->window[3];
    return sum >> 15;
}

/* ---- envelope (ADSR) ----------------------------------------------------
 * Every sample the envelope counter advances by a rate-dependent amount;
 * when it overflows, the level steps by a rate-dependent delta
 * (exponential modes scale it by the level). */

static void envelope_step(int zero_speed, int speed, int exponential, int decreasing, int invert, s32 level,
                          s32 *delta, s32 *counter_inc)
{
    *delta = 7 - (speed & 3);
    if (invert)
        *delta = ~*delta;
    *counter_inc = 32768;
    if (speed < 0x2C)
        *delta = (s32)((u32)*delta << ((0x2F - speed) >> 2));
    if (speed >= 0x30)
        *counter_inc >>= (speed - 0x2C) >> 2;
    if (exponential) {
        if (decreasing) {
            *delta = (level * *delta) >> 15;
        } else if ((level & 0x7FFF) >= 0x6000) {   /* exponential attack slows at the top */
            if (speed < 0x28) {
                *delta >>= 2;
            } else if (speed >= 0x2C) {
                *counter_inc >>= 2;
            } else {
                *delta >>= 1;
                *counter_inc >>= 1;
            }
        }
    }
    if (*counter_inc == 0 && speed < zero_speed)
        *counter_inc = 1;
}

/* This tick's envelope rates (with the attack's end at the top, as the tick
 * itself makes it); 0 for an envelope that does not run. */
static int envelope_rates(struct voice_run *r, const struct voice_attr *a, s32 *delta_out, s32 *inc_out,
                          u16 *limit_out)
{
    if (r->phase == ENV_OFF)
        return 0;
    if (r->phase == ENV_ATTACK && r->env == 0x7FFF)
        r->phase = ENV_DECAY;
    s32 delta = 0, counter_inc = 0;
    u16 limit = 0;
    int sustain_dec = (int)adsr_sustain_dec(a->adsr2);
    switch (r->phase) {
    case ENV_ATTACK:
        envelope_step(0x7F, (int)adsr_attack_rate(a->adsr1), (int)adsr_attack_exp(a->adsr1), 0, 0, r->env,
                      &delta, &counter_inc);
        limit = 0x7FFF;
        break;
    case ENV_DECAY:
        envelope_step(0x1F << 2, (int)adsr_decay_rate(a->adsr1) << 2, 1, 1, 1, r->env, &delta, &counter_inc);
        break;
    case ENV_SUSTAIN:
        envelope_step(0x7F, (int)adsr_sustain_rate(a->adsr2), (int)adsr_sustain_exp(a->adsr2), sustain_dec,
                      sustain_dec, r->env, &delta, &counter_inc);
        limit = sustain_dec ? 0 : 0x7FFF;
        break;
    case ENV_RELEASE:
        envelope_step(0x1F << 2, (int)adsr_release_rate(a->adsr2) << 2, (int)adsr_release_exp(a->adsr2), 1, 1,
                      r->env, &delta, &counter_inc);
        break;
    default:
        return 0;
    }
    *delta_out = delta;
    *inc_out = counter_inc;
    *limit_out = limit;
    return 1;
}

/* One envelope tick with this tick's rates already worked out (envelope_rates). */
static void envelope_apply(struct voice_run *r, const struct voice_attr *a, s32 delta, s32 counter_inc, u16 limit)
{
    r->env_div += (u32)counter_inc;
    if (!(r->env_div & 0x8000u))
        return;
    r->env_div = 0;
    u16 prev = (u16)r->env, next = (u16)(prev + delta);
    if (r->phase == ENV_ATTACK) {
        if ((prev ^ next) & next & 0x8000u)   /* overflowed past the top */
            next = limit;
    } else if (next & 0x8000u) {
        next = limit;
    }
    r->env = next;
    if (r->phase == ENV_DECAY && next < (u16)(((s32)adsr_sustain_level(a->adsr1) + 1) << 11))
        r->phase = ENV_SUSTAIN;
    if (r->phase == ENV_RELEASE && next == 0)
        r->phase = ENV_OFF;
}

static void envelope_tick(struct voice_run *r, const struct voice_attr *a)
{
    s32 delta, counter_inc;
    u16 limit;
    if (envelope_rates(r, a, &delta, &counter_inc, &limit))
        envelope_apply(r, a, delta, counter_inc, limit);
}

/* ---- volume sweeps ----------------------------------------------------- */

static void sweep_tick(s32 *level, s32 *cycles, int mode, s32 rate)
{
    if (mode == VOL_DIRECT || --*cycles > 0)
        return;
    int increase = mode == VOL_LINEAR_INC || mode == VOL_LINEAR_INC_REV || mode == VOL_EXP_INC ||
                   mode == VOL_EXP_INC_REV;
    int exponential = mode >= VOL_EXP_INC;
    int negative = *level < 0;
    s32 magnitude = negative ? -*level : *level;

    int r = (int)(rate & 0x7F), shift = r >> 2 & 31, sel = r & 3;
    s32 step = increase ? 7 - sel : -8 + sel;
    s32 wait = 1;
    if (shift > 11)
        wait = 1 << (shift - 11);
    else
        step <<= 11 - shift;
    if (exponential) {
        s32 level2 = magnitude * 2;
        if (increase) {
            if (level2 > 0x6000)
                wait *= 4;
        } else {
            step = (s32)(((s64)step * level2) >> 15);
            if (step == 0)
                step = -1;
        }
    }
    magnitude += step;
    magnitude = magnitude > VOL_MAX ? VOL_MAX : magnitude < 0 ? 0 : magnitude;
    *cycles = wait;
    *level = negative ? -magnitude : magnitude;
}

/* n frames of sweep_tick at once (same result): the frames between steps
 * only count down, and a level held at its limit only keeps the count
 * cycling. */
static void sweep_run(s32 *level, s32 *cycles, int mode, s32 rate, u32 n)
{
    if (mode == VOL_DIRECT)
        return;
    while (n) {
        if (*cycles > (s32)n) {
            *cycles -= (s32)n;
            return;
        }
        n -= (u32)(*cycles > 0 ? *cycles : 1);
        const s32 before = *level;
        *cycles = 1;
        sweep_tick(level, cycles, mode, rate);
        if (*level == before && (before == VOL_MAX || before == -VOL_MAX || before == 0)) {
            /* at the limit: every later step leaves it there with the same wait */
            const s32 wait = *cycles;
            if ((s32)n < wait) {
                *cycles -= (s32)n;
            } else {
                const u32 r = n - (u32)wait;
                *cycles = wait - (s32)(r % (u32)wait);
            }
            return;
        }
    }
}

/* ---- reverb unit --------------------------------------------------------
 * Runs at half rate, alternating left and right, on a ring buffer (the work
 * area) at the top of sound RAM; addresses are in 16-bit words. Input is
 * downsampled and output upsampled with a 39-tap half-band filter. */

static const s16 halfband[20] = {
    -1, 2, -10, 35, -103, 266, -616, 1332, -2960, 10246, 10246, -2960, 1332, -616, 266, -103, 35, -10, 2, -1,
};

static s32 reverb_downsample(const s16 *src)
{
    s32 sum = 0;
    for (int i = 0; i < 20; i++)
        sum += halfband[i] * src[i * 2];
    sum += 0x4000 * src[19];
    return sat16(sum >> 15);
}

static s32 reverb_upsample(const s16 *src)
{
    s32 sum = 0;
    for (int i = 0; i < 20; i++)
        sum += halfband[i] * src[i];
    return sat16(sum >> 14);
}

static s32 iir_complement(s16 alpha, s16 x)
{
    if (alpha == -32768)
        return x == -32768 ? 0 : x * -65536;
    return x * (32768 - alpha);
}

static s32 negate_sat(s32 v) { return v == -32768 ? 0x7FFF : -v; }

static u32 reverb_word(u32 offset)
{
    u32 a = spu.rv_cur + (offset & 0x3FFFFu);
    a += spu.rv_base & (0u - (a >> 18 & 1u));   /* wrap back into the work area */
    return a & 0x3FFFFu;
}

static s16 reverb_read(u16 reg, s32 extra) { return ram16(reverb_word(((u32)reg << 2) + (u32)extra) * 2u); }

static void reverb_write(u16 reg, s16 v)
{
    if (spu.rv_enable)
        ram16_put(reverb_word((u32)reg << 2) * 2u, v);
}

static s32 rv_signed(int i) { return (s16)spu.rv[i]; }

static void reverb_side(int lr, s32 in)
{
    s32 in_coef = rv_signed(RV_IN_COEF + lr), iir_coef = rv_signed(RV_IIR_COEF);
    s16 alpha = (s16)spu.rv[RV_IIR_ALPHA];
    s32 in_part = (in * in_coef) >> 14;
    s16 iir_in_a = sat16((((reverb_read(spu.rv[RV_IIR_SRC_A + lr], 0) * iir_coef) >> 14) + in_part) >> 1);
    s16 iir_in_b = sat16((((reverb_read(spu.rv[RV_IIR_SRC_B + (lr ^ 1)], 0) * iir_coef) >> 14) + in_part) >> 1);
    s16 iir_a = sat16((((iir_in_a * alpha) >> 14) +
                       (iir_complement(alpha, reverb_read(spu.rv[RV_IIR_DEST_A + lr], -1)) >> 14)) >> 1);
    s16 iir_b = sat16((((iir_in_b * alpha) >> 14) +
                       (iir_complement(alpha, reverb_read(spu.rv[RV_IIR_DEST_B + lr], -1)) >> 14)) >> 1);
    reverb_write(spu.rv[RV_IIR_DEST_A + lr], iir_a);
    reverb_write(spu.rv[RV_IIR_DEST_B + lr], iir_b);

    s32 acc = ((reverb_read(spu.rv[RV_ACC_SRC_A + lr], 0) * rv_signed(RV_ACC_COEF_A)) >> 14) +
              ((reverb_read(spu.rv[RV_ACC_SRC_B + lr], 0) * rv_signed(RV_ACC_COEF_B)) >> 14) +
              ((reverb_read(spu.rv[RV_ACC_SRC_C + lr], 0) * rv_signed(RV_ACC_COEF_C)) >> 14) +
              ((reverb_read(spu.rv[RV_ACC_SRC_D + lr], 0) * rv_signed(RV_ACC_COEF_D)) >> 14);
    s32 fb_alpha = rv_signed(RV_FB_ALPHA), fb_x = rv_signed(RV_FB_X);
    s16 fb_a = reverb_read((u16)(spu.rv[RV_MIX_DEST_A + lr] - spu.rv[RV_FB_SRC_A]), 0);
    s16 fb_b = reverb_read((u16)(spu.rv[RV_MIX_DEST_B + lr] - spu.rv[RV_FB_SRC_B]), 0);
    s16 mix_a = sat16((acc + ((fb_a * negate_sat(fb_alpha)) >> 14)) >> 1);
    s16 mix_b = sat16(fb_a + ((((mix_a * fb_alpha) >> 14) + ((fb_b * negate_sat(fb_x)) >> 14)) >> 1));
    s16 out = sat16(fb_b + ((mix_b * fb_x) >> 15));
    reverb_write(spu.rv[RV_MIX_DEST_A + lr], mix_a);
    reverb_write(spu.rv[RV_MIX_DEST_B + lr], mix_b);
    spu.rv_up[lr][(spu.rv_pos >> 1) | 0x20] = spu.rv_up[lr][spu.rv_pos >> 1] = out;
}

static void reverb_tick(const s32 in[2], s32 out[2])
{
    u32 pos = spu.rv_pos;
    for (int lr = 0; lr < 2; lr++)
        spu.rv_down[lr][pos] = spu.rv_down[lr][pos | 0x40] = (s16)in[lr];
    if (pos & 1) {
        reverb_side(0, reverb_downsample(&spu.rv_down[0][(pos - 38) & 0x3F]));
    } else {
        reverb_side(1, reverb_downsample(&spu.rv_down[1][(pos - 38) & 0x3F]));
        spu.rv_cur = (spu.rv_cur + 1) & 0x3FFFFu;
        if (!spu.rv_cur)
            spu.rv_cur = spu.rv_base;
    }
    const s16 *l = &spu.rv_up[0][((pos >> 1) - 19) & 0x1F];
    const s16 *r = &spu.rv_up[1][((pos >> 1) - 19) & 0x1F];
    if (pos & 1) {
        out[0] = reverb_upsample(l);
        out[1] = r[9];
    } else {
        out[0] = l[9];
        out[1] = reverb_upsample(r);
    }
    spu.rv_pos = (pos + 1) & 0x3Fu;
}

static void reverb_set_base(u16 units)
{
    spu.rv_base = ((u32)units << 2) & 0x3FFFFu;
    spu.rv_cur = spu.rv_base;
}

static void reverb_unit_reset(void)
{
    memset(spu.rv, 0, sizeof spu.rv);
    memset(spu.rv_down, 0, sizeof spu.rv_down);
    memset(spu.rv_up, 0, sizeof spu.rv_up);
    spu.rv_vol[0] = spu.rv_vol[1] = 0;
    spu.rv_enable = 0;
    spu.rv_pos = 0;
    spu.rv_base = spu.rv_cur = 0;
}

/* ---- mixer ------------------------------------------------------------- */

static void decoded_put(int area, s16 v)
{
    u32 off = (u32)area * 0x400u + spu.decoded_pos * 2u;
    ram16_put(off, v);
}

/* ---- CD audio input, as runs ----
 * Each queued sector is a run: its input samples (kept in a ring) and the
 * resampler's numbers. Frame g of a run starting at frame `first` lies at
 * T = p0 + (g - first) rate output-rate units from its first input sample:
 * input i = T / SPU_MIX_RATE, t = T mod SPU_MIX_RATE, the value
 * (in[i-1] (R - t) + in[i] t) / R, as the resampler worked it out frame by
 * frame (cd.c, before). Only frames the model reads are worked out. */
#define CD_SRC 32768u          /* input frames kept (stereo): >= what CD_FIFO_FRAMES needs at 37.8 kHz, + a sector */
#define CD_RUNS 32u
typedef struct { u32 first, n, src, count, p0, rate; s16 last[2]; u8 muted; } CdRun;
static s16 s_cd_src[CD_SRC * 2];
static CdRun s_cd_run[CD_RUNS];
static u32 s_cd_src_w, s_cd_runs, s_cd_cur;   /* (counts; s_cd_cur: the run the last frame was in) */
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_SPU_CHECK)
#define CD_SHADOW 1   /* test builds: the frames as the old FIFO held them, compared as they are read */
static s16 s_cd_shadow[CD_FIFO_FRAMES * 2];
static u32 s_cd_shadow_w, s_cd_checked, s_cd_differ;
#endif

static void cd_frame(u32 g, s32 *l, s32 *r)
{
    if (!s_cd_runs) { *l = *r = 0; return; }
    u32 c = s_cd_cur;
    if (c >= s_cd_runs || c + CD_RUNS < s_cd_runs) c = s_cd_runs - 1;
    while (c + 1 < s_cd_runs && g >= s_cd_run[(c + 1) % CD_RUNS].first) c++;
    while (c > 0 && c + CD_RUNS > s_cd_runs && g < s_cd_run[c % CD_RUNS].first) c--;
    s_cd_cur = c;
    const CdRun *run = &s_cd_run[c % CD_RUNS];
    const u32 R = SPU_MIX_RATE, T = run->p0 + (g - run->first) * run->rate, i = T / R, t = T - i * R;
    if (run->muted || g - run->first >= run->n) { *l = *r = 0; return; }
    const s16 *b = &s_cd_src[((run->src + i) % CD_SRC) * 2];
    const s16 *a = i ? &s_cd_src[((run->src + i - 1) % CD_SRC) * 2] : run->last;
    *l = ((s32)a[0] * (s32)(R - t) + (s32)b[0] * (s32)t) / (s32)R;
    *r = ((s32)a[1] * (s32)(R - t) + (s32)b[1] * (s32)t) / (s32)R;
#ifdef CD_SHADOW
    if (s_cd_shadow_w - g <= CD_FIFO_FRAMES && s_cd_shadow_w > g) {
        s_cd_checked++;
        const s16 *s = &s_cd_shadow[(g % CD_FIFO_FRAMES) * 2];
        if (s[0] != *l || s[1] != *r) {
            extern void rt_log(const char *fmt, ...);
            if (s_cd_differ++ < 20) rt_log("CD input check: frame %lu is %d %d, the old FIFO's %d %d\n", (unsigned long)g, (int)*l, (int)*r, s[0], s[1]);
        }
        if (!(s_cd_checked & 0x3FFFF)) { extern void rt_log(const char *fmt, ...); rt_log("CD input check: %lu frames, %lu differ\n", (unsigned long)s_cd_checked, (unsigned long)s_cd_differ); }
    }
#endif
}

/* x / SPU_MIX_RATE, truncated (as C's division), for |x| < 2^31: the
 * product by ceil(2^47 / 44100) = 3191326267, >> 47 (exact over that range: the error
 * M R - 2^47 = 19372, and 2^47 / 19372 > 2^31); MULTU on the EE, which GCC
 * would otherwise spell as a long run of 64-bit shifts and adds */
static inline u32 divr_u(u32 x)
{
#ifdef _EE
    u32 hi;
    __asm__("multu %1, %2\n\tmfhi %0" : "=r"(hi) : "r"(x), "r"(3191326267u) : "lo", "hi");
    return hi >> 15;
#else
    return (u32)(((u64)x * 3191326267u) >> 47);
#endif
}
static inline s32 divr_s(s32 x) { return x < 0 ? -(s32)divr_u((u32)-x) : (s32)divr_u((u32)x); }

/* frames g.. into the decoded areas from ring position pos, n of them
 * (all queued): run by run, the phase stepped frame by frame */
static void cd_frames(u32 g, u32 n, s16 *dl, s16 *dr, u32 pos)
{
#ifdef CD_SHADOW
    const u32 g_at = g, n_at = n, pos_at = pos;
#endif
    const s32 R = SPU_MIX_RATE;
    while (n) {
        s32 l0, r0;
        cd_frame(g, &l0, &r0);   /* (finds the run: s_cd_cur) */
        const CdRun *run = &s_cd_run[s_cd_cur % CD_RUNS];
        dl[pos] = (s16)l0; dr[pos] = (s16)r0; pos = (pos + 1) % DECODED_FRAMES;
        g++; n--;
        u32 k = g - run->first;
        if (k >= run->n || !n) continue;
        u32 m = run->n - k < n ? run->n - k : n;
        n -= m; g += m;
        if (run->muted) { for (; m; m--) { dl[pos] = dr[pos] = 0; pos = (pos + 1) % DECODED_FRAMES; } continue; }
        const u32 T = run->p0 + k * run->rate;
        u32 i = divr_u(T);
        s32 t = (s32)(T - i * (u32)R);
        const s32 step = (s32)run->rate;
        const s16 *src = s_cd_src;
        for (; m; m--) {
            const s16 *b = &src[((run->src + i) % CD_SRC) * 2];
            const s16 *a = i ? &src[((run->src + i - 1) % CD_SRC) * 2] : run->last;
            dl[pos] = (s16)divr_s((s32)a[0] * (R - t) + (s32)b[0] * t);
            dr[pos] = (s16)divr_s((s32)a[1] * (R - t) + (s32)b[1] * t);
            pos = (pos + 1) % DECODED_FRAMES;
            t += step;
            if (t >= R) { t -= R; i++; }
        }
    }
#ifdef CD_SHADOW
    for (u32 k = 0; k < n_at; k++) {   /* (the batch against the old FIFO's frames) */
        const u32 gk = g_at + k, pk = (pos_at + k) % DECODED_FRAMES;
        if (!(s_cd_shadow_w - gk <= CD_FIFO_FRAMES && s_cd_shadow_w > gk)) continue;
        s_cd_checked++;
        const s16 *s = &s_cd_shadow[(gk % CD_FIFO_FRAMES) * 2];
        if (s[0] != dl[pk] || s[1] != dr[pk]) {
            extern void rt_log(const char *fmt, ...);
            if (s_cd_differ++ < 20) rt_log("CD input check (batch): frame %lu is %d %d, the old FIFO's %d %d\n", (unsigned long)gk, dl[pk], dr[pk], s[0], s[1]);
        }
    }
#endif
}

static void cd_take(s32 *l, s32 *r)
{
    if (spu.cd_read == spu.cd_write) {
        *l = *r = 0;
        return;
    }
    cd_frame(spu.cd_read, l, r);
    spu.cd_read++;
}

#ifdef SPU_HARDWARE
#define SOFTWARE_SOUND 0
#else
#define SOFTWARE_SOUND 1
#endif

#if !SOFTWARE_SOUND
/* Advances a voice n samples exactly as n voice_next_sample(r, 0) calls
 * would, a block at a time; 0 (and r unchanged) if the voice would end on
 * the way (the caller then goes frame by frame). */
static int voice_skip(struct voice_run *r, u32 n)
{
    struct voice_run v = *r;
    while (n) {
        if (!v.have_block || v.index >= 28) {
            if (v.have_block) {
                if (v.flags & BLOCK_LOOP_END) {
                    if (!(v.flags & BLOCK_REPEAT))
                        return 0;
                    v.addr = v.loop_addr;
                } else {
                    v.addr += 16;
                }
            }
            voice_load_block(&v, 0);
        }
        u32 take = 28u - (u32)v.index;
        if (take > n)
            take = n;
        /* the window shifts in samples[index .. index + take - 1] */
        if (take >= 4) {
            for (int k = 0; k < 4; k++)
                v.window[k] = v.samples[v.index + (int)take - 4 + k];
        } else {
            for (u32 k = 0; k < take; k++) {
                v.window[0] = v.window[1];
                v.window[1] = v.window[2];
                v.window[2] = v.window[3];
                v.window[3] = v.samples[v.index + (int)k];
            }
        }
        v.index += (int)take;
        n -= take;
    }
    *r = v;
    return 1;
}

/* A voice whose output nobody reads (all but 1 and 3): between envelope
 * steps nothing but counters move, so those frames go in one stretch (the
 * envelope divider by inc * frames, the samples a block at a time); a frame
 * on which the envelope steps runs as the frame mixer runs it. Returns the
 * frames done: all of them, or where the voice would end (the caller goes
 * on frame by frame from there). */
static int voice_run_batched(struct voice_run *r, const struct voice_attr *a, u32 step, int frames)
{
    int f = 0;
    while (f < frames) {
        s32 delta, inc;
        u16 limit;
        if (!envelope_rates(r, a, &delta, &inc, &limit))
            return f;   /* off: the frame loop finishes */
        /* ticks until the divider sets bit 15 (it is below it between steps) */
        u32 k = inc > 0 ? (0x8000u - (r->env_div & 0x7FFFu) + (u32)inc - 1u) / (u32)inc : 0xFFFFFFFFu;
        u32 left = (u32)(frames - f);
        u32 quiet = k <= left ? k - 1u : left;   /* frames with no envelope step */
        if (quiet) {
            const u32 total = r->counter + step * quiet;
            if (!voice_skip(r, total >> 12))
                return f;
            r->counter = total & 0xFFFu;
            r->env_div += (u32)inc * quiet;
            f += (int)quiet;
        }
        if (k > left)
            break;
        /* the stepping frame, as the frame mixer runs it (with the rates above:
         * nothing has changed since they were worked out) */
        envelope_apply(r, a, delta, inc, limit);
        r->counter += step;
        while (r->counter >= 0x1000u) {
            r->counter -= 0x1000u;
            if (!voice_next_sample(r, 0))
                return f + 1;
        }
        f++;
    }
    return f;
}

/* Voices 1 and 3, whose output goes to the decoded rings: frame by frame,
 * but the envelope's rates are worked out once per envelope step instead of
 * every frame (between steps only the divider moves). From frame f; returns
 * where it stopped: frames, or a frame on which the voice went off. */
static int voice_run_output(struct voice_run *r, const struct voice_attr *a, u32 step, int area, u32 *pos_io,
                            int f, int frames)
{
    u32 pos = *pos_io;
    while (f < frames && r->phase != ENV_OFF) {
        s32 delta, inc;
        u16 limit;
        const int has = envelope_rates(r, a, &delta, &inc, &limit);
        /* frames before the one on which the envelope steps */
        u32 quiet = (u32)(frames - f);
        if (has && inc > 0) {
            const u32 k = (0x8000u - (r->env_div & 0x7FFFu) + (u32)inc - 1u) / (u32)inc;
            if (k - 1u < quiet)
                quiet = k - 1u;
        }
        int ended = 0;
        for (u32 q = 0; q <= quiet && f < frames; q++) {
            spu.decoded_pos = pos;
            decoded_put(area, sat16((voice_interpolate(r) * r->env) >> 15));
            pos = (pos + 1) % DECODED_FRAMES;
            if (q < quiet)
                r->env_div += has ? (u32)inc : 0u;   /* no step on this frame */
            else if (has)
                envelope_apply(r, a, delta, inc, limit);
            r->counter += step;
            while (r->counter >= 0x1000u) {
                r->counter -= 0x1000u;
                if (!voice_next_sample(r, 1)) {
                    ended = 1;
                    break;
                }
            }
            f++;
            if (ended)
                break;
        }
        if (!has && !ended)
            break;   /* (no envelope: the stretch ran to its end) */
    }
    *pos_io = pos;
    return f;
}

/* Hardware sound: only the state the game can observe is kept (envelopes,
 * play positions, block flags, the decoded rings of voices 1 and 3, the CD
 * ring and the master sweep); SPU2 makes the sound. Voices share no state,
 * so each runs through the whole stretch on its own (the same result as
 * the frame-by-frame mixer below, without its per-frame pass over all 24
 * voices: about a tenth of the EE's time before). */
static void mix_state(int frames)
{
    const u32 pos0 = spu.decoded_pos;
    for (int v = 0; v < SPU_VOICES; v++) {
        struct voice_run *r = &spu.run[v];
        const struct voice_attr *a = &spu.attr[v];
        const int area = !spu.voice_rings_read ? -1 : v == 1 ? 2 : v == 3 ? 3 : -1;   /* output to the decoded rings (once read) */
        const u32 step = a->pitch > 0x3FFFu ? 0x3FFFu : a->pitch;
        u32 pos = pos0;
        int f = 0;
        if (area < 0)
            f = voice_run_batched(r, a, step, frames);
        else
            f = voice_run_output(r, a, step, area, &pos, f, frames);
        for (; f < frames; f++) {
            if (r->phase == ENV_OFF) {
                if (area >= 0) {
                    for (; f < frames; f++) {
                        spu.decoded_pos = pos;
                        decoded_put(area, 0);
                        pos = (pos + 1) % DECODED_FRAMES;
                    }
                }
                break;
            }
            if (area >= 0) {
                spu.decoded_pos = pos;
                decoded_put(area, sat16((voice_interpolate(r) * r->env) >> 15));
                pos = (pos + 1) % DECODED_FRAMES;
            }
            envelope_tick(r, a);
            r->counter += step;
            while (r->counter >= 0x1000u) {
                r->counter -= 0x1000u;
                if (!voice_next_sample(r, area >= 0))
                    break;
            }
        }
    }
    /* the CD's frames into decoded areas 0 and 1 (what cd_take and
     * decoded_put do frame by frame). The areas hold the last 512 frames:
     * of a longer stretch only those are worked out, the others passed over
     * (read from the queue, overwritten before anyone could see them). */
    u32 pos = pos0;
    s16 *dl = (s16 *)(void *)spu.ram, *dr = (s16 *)(void *)(spu.ram + 0x400u);
    u32 left = (u32)frames;
    if (left > DECODED_FRAMES) {
        const u32 skip = left - DECODED_FRAMES, avail = spu.cd_write - spu.cd_read;
        spu.cd_read += skip < avail ? skip : avail;
        pos = (pos + skip) % DECODED_FRAMES;
        left = DECODED_FRAMES;
    }
    {
        const u32 avail = spu.cd_write - spu.cd_read, n = left < avail ? left : avail;
        cd_frames(spu.cd_read, n, dl, dr, pos);
        spu.cd_read += n;
        pos = (pos + n) % DECODED_FRAMES;
        for (left -= n; left; left--) { dl[pos] = dr[pos] = 0; pos = (pos + 1) % DECODED_FRAMES; }
    }
    spu.decoded_pos = pos;
    /* the master sweeps share nothing with the rest: the whole stretch at once */
    sweep_run(&spu.master_cur[0], &spu.master_cycles[0], spu.master_mode[0], spu.master[0], (u32)frames);
    sweep_run(&spu.master_cur[1], &spu.master_cycles[1], spu.master_mode[1], spu.master[1], (u32)frames);
}
#endif

/* One stretch of frames: the full mix into out, or (hardware sound) only
 * the observable state, out unused. */
/* Test builds (not profiling ones) check mix_state against the frame-by-frame
 * mixer during play. */
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_PROF_NATIVE) && !defined(AC3_NO_SPU_CHECK)
#define SPU_MIX_CHECK 1
#endif
#if !SOFTWARE_SOUND && defined(SPU_MIX_CHECK)
static int mix_reference;   /* test builds: the frame-by-frame mixer, to check mix_state against */
#else
#define mix_reference 0
#endif

static void mix(s16 *out, int frames)
{
#if !SOFTWARE_SOUND
    if (!out && !mix_reference) {
        mix_state(frames);
        return;
    }
#endif
    for (int f = 0; f < frames; f++) {
        s32 dry[2] = { 0, 0 }, wet[2] = { 0, 0 };
        for (int v = 0; v < SPU_VOICES; v++) {
            struct voice_run *r = &spu.run[v];
            const struct voice_attr *a = &spu.attr[v];
            /* voices 1 and 3's output goes to the decoded rings, written once
             * the game has read them (mix_state: they cost per frame) */
            const int observed = (v == 1 || v == 3) && (SOFTWARE_SOUND || spu.voice_rings_read);
            if (r->phase == ENV_OFF) {
                if (observed && v == 1)
                    decoded_put(2, 0);
                else if (observed && v == 3)
                    decoded_put(3, 0);
                continue;
            }
            if (SOFTWARE_SOUND || observed) {
                s32 shaped = (voice_interpolate(r) * r->env) >> 15;
                if (observed && v == 1)
                    decoded_put(2, sat16(shaped));
                else if (observed && v == 3)
                    decoded_put(3, sat16(shaped));
                if (SOFTWARE_SOUND) {
                    s32 l = (shaped * r->vol[0]) >> 14, rr = (shaped * r->vol[1]) >> 14;
                    dry[0] += l;
                    dry[1] += rr;
                    if (spu.reverb_voices & (1u << v)) {
                        wet[0] += l;
                        wet[1] += rr;
                    }
                    sweep_tick(&r->vol[0], &r->vol_cycles[0], a->vol_mode[0], a->vol[0]);
                    sweep_tick(&r->vol[1], &r->vol_cycles[1], a->vol_mode[1], a->vol[1]);
                }
            }
            envelope_tick(r, a);
            u32 step = a->pitch > 0x3FFFu ? 0x3FFFu : a->pitch;
            r->counter += step;
            while (r->counter >= 0x1000u) {
                r->counter -= 0x1000u;
                if (!voice_next_sample(r, SOFTWARE_SOUND || observed))
                    break;
            }
        }
        s32 cd_l, cd_r;
        cd_take(&cd_l, &cd_r);
        decoded_put(0, sat16(cd_l));
        decoded_put(1, sat16(cd_r));
        if (!SOFTWARE_SOUND) {
            sweep_tick(&spu.master_cur[0], &spu.master_cycles[0], spu.master_mode[0], spu.master[0]);
            sweep_tick(&spu.master_cur[1], &spu.master_cycles[1], spu.master_mode[1], spu.master[1]);
            spu.decoded_pos = (spu.decoded_pos + 1) % DECODED_FRAMES;
            continue;
        }
        if (spu.cd_mix) {
            s32 gl = (cd_l * spu.cd_vol[0]) >> 15, gr = (cd_r * spu.cd_vol[1]) >> 15;
            dry[0] += gl;
            dry[1] += gr;
            if (spu.cd_reverb) {
                wet[0] += gl;
                wet[1] += gr;
            }
        }
        s32 rin[2] = { clamp16(wet[0]), clamp16(wet[1]) }, rout[2];
        reverb_tick(rin, rout);
        for (int ch = 0; ch < 2; ch++)
            dry[ch] = clamp16(dry[ch] + ((rout[ch] * spu.rv_vol[ch]) >> 15));
        sweep_tick(&spu.master_cur[0], &spu.master_cycles[0], spu.master_mode[0], spu.master[0]);
        sweep_tick(&spu.master_cur[1], &spu.master_cycles[1], spu.master_mode[1], spu.master[1]);
        out[f * 2] = sat16((dry[0] * spu.master_cur[0]) >> 14);
        out[f * 2 + 1] = sat16((dry[1] * spu.master_cur[1]) >> 14);
        spu.decoded_pos = (spu.decoded_pos + 1) % DECODED_FRAMES;
    }
}

void dev_spu_pump(void)
{
    if (!spu.ready)
        return;
    spu.field_frac += FIELD_FRAMES_NUM;
    int frames = (int)(spu.field_frac / FIELD_FRAMES_DEN);
    spu.field_frac %= FIELD_FRAMES_DEN;
#ifdef SPU_HARDWARE
#ifdef SPU_MIX_CHECK
    /* every 16th field: both mixers from the same state must agree */
    static unsigned field, checks, mismatches;
    if (++field % 16 == 0) {
        static __typeof__(spu) saved, reference;
        saved = spu;
        mix_reference = 1;
        mix(0, frames);
        mix_reference = 0;
        reference = spu;
        spu = saved;
        mix(0, frames);
        checks++;
        if (memcmp(&spu, &reference, sizeof spu) != 0) {
            const u8 *x = (const u8 *)&spu, *y = (const u8 *)&reference;
            size_t at = 0;
            while (x[at] == y[at]) at++;
            rt_log("spu: state mixer differs from the reference at byte %u (check %u)\n", (unsigned)at, checks);
            mismatches++;
        }
        if (checks % 64 == 0)
            rt_log("spu: state mixer checks %u, mismatches %u\n", checks, mismatches);
        return;
    }
#endif
    mix(0, frames);
#else
    s16 buffer[1024 * 2];
    while (frames > 0) {
        int n = frames > 1024 ? 1024 : frames;
        mix(buffer, n);
        dev_audio_submit(buffer, n);
        frames -= n;
    }
#endif
}

#ifdef SPU_HARDWARE
/* CD audio with hardware voices: the frames go to SPU2's sound data input,
 * where the hardware applies the CD volume, reverb send and master volume
 * (snd_hw_cd_settings). Sectors whose music is replaced (platform/ps2/
 * music.c) still feed the model above but are not played. */
int spu_cd_output_muted;

static void cd_output(const s16 *frames, int count)
{
    if (!spu_cd_output_muted)
        dev_audio_submit(frames, count);
}
#endif

void dev_spu_cd_output(const s16 *frames, int count)
{
#ifdef SPU_HARDWARE
    cd_output(frames, count);
#endif
#ifdef CD_SHADOW
    for (int i = 0; i < count; i++, s_cd_shadow_w++) {
        s_cd_shadow[(s_cd_shadow_w % CD_FIFO_FRAMES) * 2] = frames[i * 2];
        s_cd_shadow[(s_cd_shadow_w % CD_FIFO_FRAMES) * 2 + 1] = frames[i * 2 + 1];
    }
#else
    (void)frames; (void)count;
#endif
}

void dev_spu_cd_run(const s16 *left, const s16 *right, int count, u32 rate, u32 p0, const s16 last[2], int muted, u32 n)
{
    if (count <= 0 || !n) return;
    CdRun *run = &s_cd_run[s_cd_runs % CD_RUNS];
    run->first = spu.cd_write; run->n = n; run->src = s_cd_src_w; run->count = (u32)count;
    run->p0 = p0; run->rate = rate; run->last[0] = last[0]; run->last[1] = last[1]; run->muted = (u8)(muted != 0);
    for (int i = 0; i < count; i++, s_cd_src_w++) {
        s_cd_src[(s_cd_src_w % CD_SRC) * 2] = left[i];
        s_cd_src[(s_cd_src_w % CD_SRC) * 2 + 1] = right[i];
    }
    s_cd_runs++;
    spu.cd_write += n;
    /* full: drop the oldest (as the frame-by-frame queue did: at most
     * CD_FIFO_FRAMES queued after a push); and never further back than the
     * runs and inputs kept */
    if (spu.cd_write - spu.cd_read > CD_FIFO_FRAMES) spu.cd_read = spu.cd_write - CD_FIFO_FRAMES;
    const CdRun *oldest = &s_cd_run[(s_cd_runs - (s_cd_runs < CD_RUNS ? s_cd_runs : CD_RUNS)) % CD_RUNS];
    if ((s32)(spu.cd_read - oldest->first) < 0) spu.cd_read = oldest->first;
    for (u32 k = s_cd_runs - (s_cd_runs < CD_RUNS ? s_cd_runs : CD_RUNS); k < s_cd_runs; k++) {
        const CdRun *o = &s_cd_run[k % CD_RUNS];
        if (s_cd_src_w - o->src > CD_SRC && (s32)(spu.cd_read - (o->first + o->n)) < 0) spu.cd_read = o->first + o->n;
    }
}

void dev_spu_cd_flush(void) { spu.cd_read = spu.cd_write; }

/* ---- voices ----------------------------------------------------------- */

static void key_on(int v)
{
    struct voice_run *r = &spu.run[v];
    const struct voice_attr *a = &spu.attr[v];
    u32 loop_addr = r->loop_addr;   /* survives key-on: set by attributes or the last sample */
    memset(r, 0, sizeof *r);
    r->loop_addr = loop_addr;
    r->addr = a->start_addr & ADDR_MASK;
    r->phase = ENV_ATTACK;
    r->vol[0] = a->vol_mode[0] == VOL_DIRECT ? a->vol[0] : 0;
    r->vol[1] = a->vol_mode[1] == VOL_DIRECT ? a->vol[1] : 0;
    r->vol_cycles[0] = r->vol_cycles[1] = 1;
    voice_next_sample(r, 1);
}

static void key_off(int v)
{
    if (spu.run[v].phase == ENV_OFF)
        return;
    spu.run[v].phase = ENV_RELEASE;
    spu.run[v].env_div = 0;
}

static int key_status(int v)
{
    int env = spu.run[v].env != 0;
    if (spu.attr[v].keyed_on)
        return env ? KEY_ON : KEY_ON_ENV_OFF;
    return env ? KEY_OFF_ENV_ON : KEY_OFF;
}

static u16 note_to_pitch(u16 note, u16 sample_note)
{
    pitch_tables_init();
    u32 fine = ((u32)(note & 0xFF) + (u32)(sample_note & 0xFF)) & 0xFFFFu;
    s32 semis = (s16)((note >> 8) + (fine >> 7) - (sample_note >> 8));
    s32 octave = semis / 12, shift = octave - 2, semi = semis - octave * 12;
    if (semi < 0) {
        semi += 12;
        shift = octave - 3;
    }
    u32 ratio = ((u32)semitone_ratio[semi] * fine_ratio[fine & 0x7F]) >> 16;
    if (shift >= 0)
        return 0x3FFF;
    u32 n = (u32)-shift;
    return (u16)((ratio + (1u << (n - 1))) >> n);
}

static void voice_attr_apply(u32 p, int v, u32 mask)
{
    struct voice_attr *a = &spu.attr[v];
#define SET(bit) (mask == 0 || (mask & (bit)))
    if (SET(SV_VOL_L))       a->vol[0] = (s16)mem_r16(p + VA_VOL_L);
    if (SET(SV_VOL_R))       a->vol[1] = (s16)mem_r16(p + VA_VOL_R);
    if (SET(SV_VOLMODE_L))   a->vol_mode[0] = (s16)mem_r16(p + VA_VOLMODE_L);
    if (SET(SV_VOLMODE_R))   a->vol_mode[1] = (s16)mem_r16(p + VA_VOLMODE_R);
    if (SET(SV_PITCH))       a->pitch = mem_r16(p + VA_PITCH);
    if (SET(SV_SAMPLE_NOTE)) a->sample_note = mem_r16(p + VA_SAMPLE_NOTE);
    if (SET(SV_NOTE)) {
        a->note = mem_r16(p + VA_NOTE);
        a->pitch = note_to_pitch(a->note, a->sample_note);
    }
    if (SET(SV_ADDR))        a->start_addr = mem_r32(p + VA_ADDR);
    if (SET(SV_LOOP_ADDR)) {
        struct voice_run *r = &spu.run[v];
        r->loop_addr = mem_r32(p + VA_LOOP_ADDR) & ADDR_MASK;
        if (r->phase != ENV_OFF)
            r->keep_loop_addr = 1;
        snd_hw_loop(v, r->loop_addr);
    }
    if (SET(SV_A_MODE))
        a->adsr1 = (u16)((a->adsr1 & 0x7FFFu) | (u32)mode_exponential((s32)mem_r32(p + VA_A_MODE)) << 15);
    if (SET(SV_S_MODE)) {
        s32 m = (s32)mem_r32(p + VA_S_MODE);
        a->adsr2 = (u16)((a->adsr2 & 0x3FFFu) | (u32)mode_exponential(m) << 15 | (u32)mode_decreasing(m) << 14);
    }
    if (SET(SV_R_MODE))
        a->adsr2 = (u16)((a->adsr2 & ~0x20u) | (u32)((s32)mem_r32(p + VA_R_MODE) == VOL_EXP_DEC) << 5);
    if (SET(SV_AR))    a->adsr1 = (u16)((a->adsr1 & ~0x7F00u) | (mem_r16(p + VA_AR) & 0x7Fu) << 8);
    if (SET(SV_DR))    a->adsr1 = (u16)((a->adsr1 & ~0x00F0u) | (mem_r16(p + VA_DR) & 0x0Fu) << 4);
    if (SET(SV_SL))    a->adsr1 = (u16)((a->adsr1 & ~0x000Fu) | (mem_r16(p + VA_SL) & 0x0Fu));
    if (SET(SV_SR))    a->adsr2 = (u16)((a->adsr2 & ~0x1FC0u) | (mem_r16(p + VA_SR) & 0x7Fu) << 6);
    if (SET(SV_RR))    a->adsr2 = (u16)((a->adsr2 & ~0x001Fu) | (mem_r16(p + VA_RR) & 0x1Fu));
    if (SET(SV_ADSR1)) a->adsr1 = mem_r16(p + VA_ADSR1);
    if (SET(SV_ADSR2)) a->adsr2 = mem_r16(p + VA_ADSR2);
#undef SET
    /* A direct volume takes effect at once; a sweep starts from where it is. */
    if (a->vol_mode[0] == VOL_DIRECT)
        spu.run[v].vol[0] = a->vol[0];
    if (a->vol_mode[1] == VOL_DIRECT)
        spu.run[v].vol[1] = a->vol[1];
    struct snd_voice sv = { a->start_addr, a->pitch, { a->vol[0], a->vol[1] }, { a->vol_mode[0], a->vol_mode[1] },
                            a->adsr1, a->adsr2 };
    snd_hw_voice(v, &sv);
}

/* Tells the hardware backend the current reverb settings. */
static void reverb_report(void)
{
    struct snd_reverb rv = { spu.rev_mode, spu.rv_enable, { (s16)spu.rv_vol[0], (s16)spu.rv_vol[1] },
                             spu.reverb_voices, spu.rev_delay, spu.rev_feedback, spu.cd_reverb };
    snd_hw_reverb(&rv);
}

/* ---- libspu ------------------------------------------------------------ */

static void reverb_settings_reset(void)
{
    spu.rev_on = spu.rev_reserved = 0;
    spu.rev_mode = 0;
    spu.rev_depth[0] = spu.rev_depth[1] = 0;
    spu.rev_delay = spu.rev_feedback = 0;
    spu.rev_start_units = 0xFFFE;
    spu.rv_vol[0] = spu.rv_vol[1] = 0;
    spu.reverb_voices = 0;
    spu.rv_enable = 0;
    reverb_set_base(spu.rev_start_units);
}

static void spu_reset(void)
{
    memset(spu.run, 0, sizeof spu.run);
    for (int v = 0; v < SPU_VOICES; v++)
        spu.run[v].phase = ENV_OFF;
    for (int i = 0; i < 2; i++) {
        spu.master[i] = spu.master_cur[i] = 0x3FFF;
        spu.master_mode[i] = VOL_DIRECT;
        spu.master_cycles[i] = 1;
        spu.cd_vol[i] = 0x7FFF;
    }
    spu.cd_reverb = 0;
    spu.cd_mix = 1;
    spu.cd_read = spu.cd_write = 0;
    s_cd_runs = s_cd_src_w = s_cd_cur = 0;
#ifdef CD_SHADOW
    s_cd_shadow_w = 0;
#endif
    spu.reverb_voices = 0;
    reverb_unit_reset();
    memset(spu.ram, 0, 0x1000);   /* the decoded-data areas */
    spu.decoded_pos = 0;
}

void psx_spu_init(void)
{
    memset(spu.attr, 0, sizeof spu.attr);
    for (int v = 0; v < SPU_VOICES; v++)
        spu.attr[v].pitch = 0x1000;
    spu.transfer_addr = 0x1010;
    spu.transfer_mode = 0;
    spu.ready = 1;
    spu_reset();
    reverb_settings_reset();
    snd_hw_reset();
}

void psx_spu_start(void) { spu.ready = 1; }

void psx_spu_quit(void)
{
    spu.ready = 0;
    for (int v = 0; v < SPU_VOICES; v++)
        spu.attr[v].keyed_on = 0;
    spu_reset();
    reverb_settings_reset();
    snd_hw_reset();
}

u32 psx_spu_set_transfer_mode(u32 mode) { return spu.transfer_mode = mode; }

u32 psx_spu_set_transfer_start_addr(u32 addr)
{
    addr &= ~7u;
    if (addr >= SPU_RAM_SIZE)
        return 0;
    return spu.transfer_addr = addr;
}

static u32 transfer_size(u32 size)
{
    return spu.transfer_addr + size > SPU_RAM_SIZE ? SPU_RAM_SIZE - spu.transfer_addr : size;
}

/* SpuWrite: main RAM -> sound RAM at the transfer address. (The transfer
 * completes at once; the game sets no completion callback.) */
u32 psx_spu_write(u32 src, u32 size)
{
    size = transfer_size(size);
    const u8 *from = mem_ptr(src, size);
    if (!from)
        return 0;
    memcpy(spu.ram + spu.transfer_addr, from, size);
    snd_hw_ram_write(spu.transfer_addr, size);
    spu.transfer_addr += size;
    return size;
}

u32 psx_spu_write0(u32 size)
{
    size = transfer_size(size);
    memset(spu.ram + spu.transfer_addr, 0, size);
    snd_hw_ram_write(spu.transfer_addr, size);
    spu.transfer_addr += size;
    return size;
}

u32 psx_spu_is_transfer_completed(u32 flag) { (void)flag; return 1; }

/* SpuReadDecodedData: the CD (first 0x800 bytes) and voice 1/3 (second)
 * output rings. */
u32 psx_spu_read_decoded_data(u32 dst, s32 flag)
{
    u8 *to = dst ? mem_ptr(dst, 0x1000) : 0;
    if (!to)
        return 0;
    if (flag != LIB_VOICE_ONLY)
        memcpy(to, spu.ram, 0x800);
    if (flag != LIB_CD_ONLY) {
        memcpy(to + 0x800, spu.ram + 0x800, 0x800);
        spu.voice_rings_read = 1;   /* (from now on mix_state writes them) */
    }
    return 0;
}

void psx_spu_set_voice_attr(u32 p)
{
    if (!p)
        return;
    u32 voices = mem_r32(p + VA_VOICES), mask = mem_r32(p + VA_MASK);
    for (int v = 0; v < SPU_VOICES; v++)
        if (voices & (1u << v))
            voice_attr_apply(p, v, mask);
}

void psx_spu_set_key(s32 on, u32 voices)
{
    voices &= (1u << SPU_VOICES) - 1;
    snd_hw_keys(on == LIB_ON ? voices : 0, on == LIB_ON ? 0 : voices);
    for (int v = 0; v < SPU_VOICES; v++) {
        if (!(voices & (1u << v)))
            continue;
        spu.attr[v].keyed_on = on == LIB_ON;
        if (on == LIB_ON)
            key_on(v);
        else
            key_off(v);
    }
}

void psx_spu_get_all_keys_status(u32 out)
{
    if (out)
        for (int v = 0; v < SPU_VOICES; v++)
            mem_w8(out + (u32)v, (u32)key_status(v));
}

u32 psx_spu_rget_all_keys_status(s32 lo, s32 hi, u32 out)
{
    if (!out || lo < 0 || hi >= SPU_VOICES || lo > hi)
        return (u32)-3;   /* SPU_INVALID_ARGS */
    for (int v = lo; v <= hi; v++)
        mem_w8(out + (u32)v, (u32)key_status(v));
    return 0;
}

void psx_spu_set_common_attr(u32 p)
{
    if (!p)
        return;
    u32 mask = mem_r32(p + CA_MASK);
#define SET(bit) (mask == 0 || (mask & (bit)))
    if (SET(SC_MVOL_L))     spu.mvol[0] = (s16)mem_r16(p + CA_MVOL_L);
    if (SET(SC_MVOL_R))     spu.mvol[1] = (s16)mem_r16(p + CA_MVOL_R);
    if (SET(SC_MVOLMODE_L)) spu.mvol_mode[0] = (s16)mem_r16(p + CA_MVOLMODE_L);
    if (SET(SC_MVOLMODE_R)) spu.mvol_mode[1] = (s16)mem_r16(p + CA_MVOLMODE_R);
    for (int i = 0; i < 2; i++) {
        spu.master[i] = spu.mvol[i];
        spu.master_mode[i] = spu.mvol_mode[i];
        if (spu.mvol_mode[i] == VOL_DIRECT)
            spu.master_cur[i] = spu.mvol[i];
        if (spu.master_cycles[i] < 1)
            spu.master_cycles[i] = 1;
    }
    if (SET(SC_CD_VOL_L))   spu.cd_vol_set[0] = (s16)mem_r16(p + CA_CD_VOL_L);
    if (SET(SC_CD_VOL_R))   spu.cd_vol_set[1] = (s16)mem_r16(p + CA_CD_VOL_R);
    spu.cd_vol[0] = spu.cd_vol_set[0];
    spu.cd_vol[1] = spu.cd_vol_set[1];
    if (SET(SC_CD_REVERB))  spu.cd_reverb = (s32)mem_r32(p + CA_CD_REVERB) == LIB_ON;
    if (SET(SC_CD_MIX))     spu.cd_mix = (s32)mem_r32(p + CA_CD_MIX) == LIB_ON;
#undef SET
    snd_hw_cd_settings(spu.cd_vol, spu.cd_mix, spu.cd_reverb);
    snd_hw_master(spu.mvol, spu.mvol_mode);
    reverb_report();
    mem_w16(p + CA_MVOLX_L, (u32)spu.master_cur[0]);
    mem_w16(p + CA_MVOLX_R, (u32)spu.master_cur[1]);
}

/* ---- libspu reverb ---------------------------------------------------- */

static u32 reverb_work_start(int mode)
{
    if (mode <= 0 || mode >= REVERB_MODES)
        return SPU_RAM_SIZE - 0x80u;
    return reverb_work_start_units[mode] * 8u;
}

static void reverb_registers_set(u32 mask, const u16 regs[32])
{
    for (int i = 0; i < 32; i++)
        if (!mask || (mask & (1u << i)))
            spu.rv[i] = regs[i];
}

/* SpuClearReverbWorkArea: zero the work area of `mode`. */
u32 psx_spu_clear_reverb_work_area(u32 mode)
{
    if (mode >= REVERB_MODES)
        return (u32)-1;
    u32 start = reverb_work_start((int)mode);
    memset(spu.ram + start, 0, SPU_RAM_SIZE - start);
    return 0;
}

u32 psx_spu_set_reverb(s32 on)
{
    if (on == LIB_OFF || on == LIB_ON)
        spu.rev_on = spu.rv_enable = (u8)(on == LIB_ON);
    reverb_report();
    return spu.rev_on;
}

/* SpuSetReverbModeParam: a preset (registers, work area), its echo delay
 * and feedback, or the depth. Changing the mode silences the reverb output
 * until a depth is set again. */
u32 psx_spu_set_reverb_mode_param(u32 p)
{
    if (!p)
        return (u32)-1;
    u32 mask = mem_r32(p + RA_MASK);
    int all = mask == 0, mode_set = 0, delay_set = 0, feedback_set = 0, clear = 0;
    u32 regmask = 0;
    u16 regs[32] = { 0 };
    if (all || (mask & SR_MODE)) {
        u32 mode = mem_r32(p + RA_MODE);
        if (mode & REVERB_CLEAR_WORK) {
            mode &= ~REVERB_CLEAR_WORK;
            clear = 1;
        }
        if (mode >= REVERB_MODES)
            return (u32)-1;
        mode_set = 1;
        spu.rev_mode = (int)mode;
        spu.rev_start_units = reverb_work_start_units[mode];
        memcpy(regs, reverb_preset[mode], sizeof regs);
        spu.rev_delay = mode == REVERB_ECHO || mode == REVERB_DELAY ? 0x7F : 0;
        spu.rev_feedback = mode == REVERB_ECHO ? 0x7F : 0;
    }
    int echo = spu.rev_mode == REVERB_ECHO || spu.rev_mode == REVERB_DELAY;
    if ((all || (mask & SR_DELAY)) && echo) {
        if (!mode_set) {
            delay_set = 1;
            memcpy(regs, reverb_preset[spu.rev_mode], sizeof regs);
            regmask = 0x0C011C00u;   /* the registers the delay time moves */
        }
        s32 d = (s32)mem_r32(p + RA_DELAY);
        spu.rev_delay = d;
        s32 d13 = (s32)((u32)d << 13) / 127, d12 = (s32)((u32)d << 12) / 127;
        regs[10] = (u16)(d13 - regs[0]);
        regs[11] = (u16)(d12 - regs[1]);
        regs[16] = (u16)(regs[17] + d12);
        regs[12] = (u16)(regs[13] + d12);
        regs[27] = (u16)(regs[29] + d12);
        regs[26] = (u16)(regs[28] + d12);
    }
    if ((all || (mask & SR_FEEDBACK)) && echo) {
        feedback_set = 1;
        if (!mode_set) {
            if (!delay_set) {
                memcpy(regs, reverb_preset[spu.rev_mode], sizeof regs);
                regmask = 0x80u;
            } else {
                regmask |= 0x80u;
            }
        }
        s32 fb = (s32)mem_r32(p + RA_FEEDBACK);
        spu.rev_feedback = fb;
        regs[7] = (u16)((s32)((u32)fb * 0x8100u) / 127);
    }
    int was_on = 0;
    if (mode_set) {
        was_on = spu.rv_enable;
        spu.rv_enable = 0;
        spu.rv_vol[0] = spu.rv_vol[1] = 0;
        spu.rev_depth[0] = spu.rev_depth[1] = 0;
    } else {
        if (all || (mask & SR_DEPTH_L))
            spu.rv_vol[0] = spu.rev_depth[0] = (s16)mem_r16(p + RA_DEPTH_L);
        if (all || (mask & SR_DEPTH_R))
            spu.rv_vol[1] = spu.rev_depth[1] = (s16)mem_r16(p + RA_DEPTH_R);
    }
    if (mode_set || delay_set || feedback_set)
        reverb_registers_set(regmask, regs);
    if (clear)
        psx_spu_clear_reverb_work_area((u32)spu.rev_mode);
    if (mode_set) {
        reverb_set_base(spu.rev_start_units);
        if (was_on)
            spu.rv_enable = 1;
    }
    reverb_report();
    return 0;
}

void psx_spu_set_reverb_depth(u32 p)
{
    if (!p)
        return;
    u32 mask = mem_r32(p + RA_MASK);
    if (mask == 0 || (mask & SR_DEPTH_L))
        spu.rv_vol[0] = spu.rev_depth[0] = (s16)mem_r16(p + RA_DEPTH_L);
    if (mask == 0 || (mask & SR_DEPTH_R))
        spu.rv_vol[1] = spu.rev_depth[1] = (s16)mem_r16(p + RA_DEPTH_R);
    reverb_report();
}

/* SpuSetReverbVoice(on, voices): on/off for those voices, or (SPU_BIT) set
 * exactly that voice mask. */
u32 psx_spu_set_reverb_voice(s32 on, u32 voices)
{
    if (on == LIB_ON)
        spu.reverb_voices |= voices;
    else if (on == LIB_OFF)
        spu.reverb_voices &= ~voices;
    else if (on == LIB_BIT)
        spu.reverb_voices = voices;
    spu.reverb_voices &= 0xFFFFFFu;
    reverb_report();
    return spu.reverb_voices;
}

/* _spu_setReverbAttr (libspu internal): raw register mask + 32 registers. */
void psx_spu_set_reverb_attr(u32 p)
{
    u16 regs[32];
    for (u32 i = 0; i < 32; i++)
        regs[i] = mem_r16(p + 4 + 2 * i);
    reverb_registers_set(mem_r32(p), regs);
}

/* _spu_FsetRXX (libspu internal): writes an SPU register; the ones that
 * matter here are the reverb work area start and the reverb output volume.
 * Returns the register's hardware address, as libspu does. */
u32 psx_spu_fset_rxx(u32 reg, u32 value, u32 in_bytes)
{
    u32 v = in_bytes ? value >> 3 : value;
    switch (reg) {
    case 0xD1: reverb_set_base((u16)v); break;
    case 0xC2: spu.rv_vol[0] = (s16)v; break;
    case 0xC3: spu.rv_vol[1] = (s16)v; break;
    default: break;
    }
    if (reg == 0xC2 || reg == 0xC3)
        reverb_report();
    return 0x1F801C00u + 2u * reg;
}

/* _SpuIsInAllocateArea_: does the reverb work area overlap allocated sound
 * RAM? Nothing is allocated through libspu, so never. */
u32 psx_spu_is_in_allocate_area(u32 start_units) { (void)start_units; return 0; }
