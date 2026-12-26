/*
 * platform/sound.c - what the game asks of its sound library, for the SPU2.
 *
 * The game drives sound through some twenty services of its library: it
 * uploads samples into sound RAM, sets voices up (pitch, volume, envelope,
 * start and loop addresses), keys them on and off, chooses a reverb and asks
 * which voices are still to be heard. The 24 voices play on the SPU2, which
 * has the same sample format and the same envelope registers: this file keeps
 * the settings, turns them into registers and hands them on through the
 * snd_hw_* hooks (platform/spu.h; platform/ps2/spu2.c).
 *
 * Whether a voice still sounds is what the chip says (snd_hw_sounding). On
 * the host, where nothing plays, a voice sounds for a second.
 *
 * Only the services the game calls are here. It manages sound RAM itself,
 * uses no noise or pitch-LFO voices and never mutes the chip.
 */
#include "core/hw.h"
#include "core/mem.h"
#include "platform/machine.h"
#include "platform/spu.h"

#include <math.h>
#include <string.h>

/* Without a sound chip (the host): nothing to drive. */
__attribute__((weak)) void snd_hw_reset(void) {}
__attribute__((weak)) void snd_hw_ram_write(u32 addr, const u8 *data, u32 size) { (void)addr; (void)data; (void)size; }
__attribute__((weak)) void snd_hw_voice(int v, const struct snd_voice *sv) { (void)v; (void)sv; }
__attribute__((weak)) void snd_hw_loop(int v, u32 addr) { (void)v; (void)addr; }
__attribute__((weak)) void snd_hw_keys(u32 on, u32 off) { (void)on; (void)off; }
__attribute__((weak)) void snd_hw_master(const s16 vol[2], const s16 mode[2]) { (void)vol; (void)mode; }
__attribute__((weak)) void snd_hw_reverb(const struct snd_reverb *rv) { (void)rv; }
__attribute__((weak)) void snd_hw_cd_settings(const s32 vol[2], int mix, int reverb) { (void)vol; (void)mix; (void)reverb; }
__attribute__((weak)) void snd_hw_beam_load(const u8 *blocks, u32 bytes) { (void)blocks; (void)bytes; }
__attribute__((weak)) void snd_hw_beam(u32 volume, u32 rate) { (void)volume; (void)rate; }
__attribute__((weak)) int  snd_hw_sounding(int v) { (void)v; return -1; }

#define SOUND_RAM_SIZE 0x80000u
#define VOICES         24
#define ADDR_MASK      (SOUND_RAM_SIZE - 16u)   /* sample blocks are 16 bytes */

/* on/off arguments of the services */
#define LIB_OFF        0
#define LIB_ON         1
#define LIB_BIT        8

/* a voice's state as the game reads it */
enum { KEY_OFF = 0, KEY_ON = 1, KEY_OFF_ENV_ON = 2, KEY_ON_ENV_OFF = 3 };

/* Volume (and envelope) modes. */
enum {
    VOL_DIRECT, VOL_LINEAR_INC, VOL_LINEAR_INC_REV, VOL_LINEAR_DEC, VOL_LINEAR_DEC_REV,
    VOL_EXP_INC, VOL_EXP_INC_REV, VOL_EXP_DEC,
};

/* a voice's attributes in the game's memory, and which of them to set */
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

/* the common attributes */
enum {
    CA_MASK = 0, CA_MVOL_L = 4, CA_MVOL_R = 6, CA_MVOLMODE_L = 8, CA_MVOLMODE_R = 10,
    CA_MVOLX_L = 12, CA_MVOLX_R = 14, CA_CD_VOL_L = 16, CA_CD_VOL_R = 18, CA_CD_REVERB = 20, CA_CD_MIX = 24,
};
enum {
    SC_MVOL_L = 1u << 0, SC_MVOL_R = 1u << 1, SC_MVOLMODE_L = 1u << 2, SC_MVOLMODE_R = 1u << 3,
    SC_CD_VOL_L = 1u << 6, SC_CD_VOL_R = 1u << 7, SC_CD_REVERB = 1u << 8, SC_CD_MIX = 1u << 9,
};

/* the reverb's */
enum { RA_MASK = 0, RA_MODE = 4, RA_DEPTH_L = 8, RA_DEPTH_R = 10, RA_DELAY = 12, RA_FEEDBACK = 16 };
enum { SR_MODE = 1u << 0, SR_DEPTH_L = 1u << 1, SR_DEPTH_R = 1u << 2, SR_DELAY = 1u << 3, SR_FEEDBACK = 1u << 4 };

#define REVERB_MODES 10
#define REVERB_ECHO  7
#define REVERB_DELAY 8

static struct {
    struct { s16 vol[2], vol_mode[2]; u16 pitch, note, sample_note, adsr1, adsr2; u32 start_addr; u8 keyed_on, fields; } voice[VOICES];
    s16 mvol[2], mvol_mode[2];
    s32 cd_vol[2];
    u8  cd_reverb, cd_mix;
    u32 transfer_addr, transfer_mode;
    struct snd_reverb reverb;
} snd = { .mvol = { 0x3FFF, 0x3FFF }, .cd_vol = { 0x7FFF, 0x7FFF }, .cd_mix = 1, .transfer_addr = 0x1010 };

/* ---- pitch from a note: 32768 * 2^(semitone / 12) and 32768 * 2^(fine / 1536) ---- */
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

static int mode_exponential(s32 m) { return m == VOL_EXP_INC || m == VOL_EXP_INC_REV || m == VOL_EXP_DEC; }
static int mode_decreasing(s32 m)  { return m == VOL_LINEAR_DEC || m == VOL_LINEAR_DEC_REV || m == VOL_EXP_DEC; }

static void voice_attr_apply(u32 p, int v, u32 mask)
{
    __typeof__(snd.voice[0]) *a = &snd.voice[v];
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
    if (SET(SV_LOOP_ADDR))   snd_hw_loop(v, mem_r32(p + VA_LOOP_ADDR) & ADDR_MASK);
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
    struct snd_voice sv = { a->start_addr, a->pitch, { a->vol[0], a->vol[1] }, { a->vol_mode[0], a->vol_mode[1] },
                            a->adsr1, a->adsr2 };
    snd_hw_voice(v, &sv);
}

/* ---- the services ---- */

static void reverb_report(void)
{
    snd.reverb.cd_reverb = snd.cd_reverb;
    snd_hw_reverb(&snd.reverb);
}

void psx_spu_init(void)
{
    memset(snd.voice, 0, sizeof snd.voice);
    for (int v = 0; v < VOICES; v++) snd.voice[v].pitch = 0x1000;
    snd.transfer_addr = 0x1010;
    snd.transfer_mode = 0;
    snd.cd_vol[0] = snd.cd_vol[1] = 0x7FFF;
    snd.cd_reverb = 0; snd.cd_mix = 1;
    memset(&snd.reverb, 0, sizeof snd.reverb);
    dev_spu_cd_flush();
    snd_hw_reset();
}

void psx_spu_start(void) {}

void psx_spu_quit(void)
{
    for (int v = 0; v < VOICES; v++) snd.voice[v].keyed_on = 0;
    memset(&snd.reverb, 0, sizeof snd.reverb);
    dev_spu_cd_flush();
    snd_hw_reset();
}

u32 psx_spu_set_transfer_mode(u32 mode) { return snd.transfer_mode = mode; }

u32 psx_spu_set_transfer_start_addr(u32 addr)
{
    addr &= ~7u;
    return addr >= SOUND_RAM_SIZE ? 0 : (snd.transfer_addr = addr);
}

/* Samples into sound RAM at the transfer address, which moves on. Done when
 * it returns: the game sets no completion callback. */
static u32 transfer_size(u32 size) { return snd.transfer_addr + size > SOUND_RAM_SIZE ? SOUND_RAM_SIZE - snd.transfer_addr : size; }
u32 psx_spu_write(u32 src, u32 size)
{
    size = transfer_size(size);
    const u8 *from = mem_ptr(src, size);
    if (!from) return 0;
    snd_hw_ram_write(snd.transfer_addr, from, size);
    snd.transfer_addr += size;
    return size;
}
u32 psx_spu_write0(u32 size)
{
    size = transfer_size(size);
    snd_hw_ram_write(snd.transfer_addr, NULL, size);           /* (zeros) */
    snd.transfer_addr += size;
    return size;
}
u32 psx_spu_is_transfer_completed(u32 flag) { (void)flag; return 1; }

void psx_spu_set_voice_attr(u32 p)
{
    if (!p) return;
    const u32 voices = mem_r32(p + VA_VOICES), mask = mem_r32(p + VA_MASK);
    for (int v = 0; v < VOICES; v++)
        if (voices & (1u << v)) voice_attr_apply(p, v, mask);
}

void psx_spu_set_key(s32 on, u32 voices)
{
    voices &= (1u << VOICES) - 1;
    snd_hw_keys(on == LIB_ON ? voices : 0, on == LIB_ON ? 0 : voices);
    for (int v = 0; v < VOICES; v++) {
        if (!(voices & (1u << v))) continue;
        snd.voice[v].keyed_on = on == LIB_ON;
        if (on == LIB_ON) snd.voice[v].fields = 60;
        else if (snd.voice[v].fields > 4) snd.voice[v].fields = 4;
    }
}

/* once a field (platform/machine.c) */
static u32 s_meter_read, s_meter_write;           /* the disc's audio, in frames: played, handed over */
static u32 s_meter_wanted;                        /* fields for which somebody still asks for its level */
void dev_spu_pump(void)
{
    for (int v = 0; v < VOICES; v++) if (snd.voice[v].fields) --snd.voice[v].fields;
    if (s_meter_wanted) --s_meter_wanted;
    s_meter_read = s_meter_write - s_meter_read > 735u ? s_meter_read + 735u : s_meter_write;   /* (frames of 44.1 kHz) */
}

static u32 key_status(int v)
{
    const int heard = snd_hw_sounding(v);
    const int sounds = heard < 0 ? snd.voice[v].fields != 0 : heard;
    return snd.voice[v].keyed_on ? sounds ? KEY_ON : KEY_ON_ENV_OFF : sounds ? KEY_OFF_ENV_ON : KEY_OFF;
}

void psx_spu_get_all_keys_status(u32 out)
{
    if (out) for (int v = 0; v < VOICES; v++) mem_w8(out + (u32)v, key_status(v));
}

u32 psx_spu_rget_all_keys_status(s32 lo, s32 hi, u32 out)
{
    if (!out || lo < 0 || hi >= VOICES || lo > hi) return (u32)-3;
    for (int v = lo; v <= hi; v++) mem_w8(out + (u32)v, key_status(v));
    return 0;
}

void psx_spu_set_common_attr(u32 p)
{
    if (!p) return;
    const u32 mask = mem_r32(p + CA_MASK);
#define SET(bit) (mask == 0 || (mask & (bit)))
    if (SET(SC_MVOL_L))     snd.mvol[0] = (s16)mem_r16(p + CA_MVOL_L);
    if (SET(SC_MVOL_R))     snd.mvol[1] = (s16)mem_r16(p + CA_MVOL_R);
    if (SET(SC_MVOLMODE_L)) snd.mvol_mode[0] = (s16)mem_r16(p + CA_MVOLMODE_L);
    if (SET(SC_MVOLMODE_R)) snd.mvol_mode[1] = (s16)mem_r16(p + CA_MVOLMODE_R);
    if (SET(SC_CD_VOL_L))   snd.cd_vol[0] = (s16)mem_r16(p + CA_CD_VOL_L);
    if (SET(SC_CD_VOL_R))   snd.cd_vol[1] = (s16)mem_r16(p + CA_CD_VOL_R);
    if (SET(SC_CD_REVERB))  snd.cd_reverb = (s32)mem_r32(p + CA_CD_REVERB) == LIB_ON;
    if (SET(SC_CD_MIX))     snd.cd_mix = (s32)mem_r32(p + CA_CD_MIX) == LIB_ON;
#undef SET
    snd_hw_cd_settings(snd.cd_vol, snd.cd_mix, snd.cd_reverb);
    snd_hw_master(snd.mvol, snd.mvol_mode);
    reverb_report();
    mem_w16(p + CA_MVOLX_L, (u32)(u16)snd.mvol[0]);
    mem_w16(p + CA_MVOLX_R, (u32)(u16)snd.mvol[1]);
}

/* ---- reverb: the SPU2 has the same presets ---- */

u32 psx_spu_clear_reverb_work_area(u32 mode) { return mode >= REVERB_MODES ? (u32)-1 : 0; }   /* (snd_hw_reverb clears a new mode's) */

u32 psx_spu_set_reverb(s32 on)
{
    if (on == LIB_OFF || on == LIB_ON) snd.reverb.enabled = on == LIB_ON;
    reverb_report();
    return (u32)snd.reverb.enabled;
}

/* A preset, its echo's delay and feedback, or the depth. A new mode is
 * silent until a depth is set again. */
u32 psx_spu_set_reverb_mode_param(u32 p)
{
    if (!p) return (u32)-1;
    const u32 mask = mem_r32(p + RA_MASK);
    const int all = mask == 0, new_mode = all || (mask & SR_MODE);
    if (new_mode) {
        const u32 mode = mem_r32(p + RA_MODE) & ~0x100u;       /* (100h: clear its work area) */
        if (mode >= REVERB_MODES) return (u32)-1;
        snd.reverb.mode = (int)mode;
        snd.reverb.delay = mode == REVERB_ECHO || mode == REVERB_DELAY ? 0x7F : 0;
        snd.reverb.feedback = mode == REVERB_ECHO ? 0x7F : 0;
        snd.reverb.depth[0] = snd.reverb.depth[1] = 0;
    }
    if (snd.reverb.mode == REVERB_ECHO || snd.reverb.mode == REVERB_DELAY) {
        if (all || (mask & SR_DELAY)) snd.reverb.delay = (s32)mem_r32(p + RA_DELAY);
        if (all || (mask & SR_FEEDBACK)) snd.reverb.feedback = (s32)mem_r32(p + RA_FEEDBACK);
    }
    if (!new_mode) {
        if (mask & SR_DEPTH_L) snd.reverb.depth[0] = (s16)mem_r16(p + RA_DEPTH_L);
        if (mask & SR_DEPTH_R) snd.reverb.depth[1] = (s16)mem_r16(p + RA_DEPTH_R);
    }
    reverb_report();
    return 0;
}

void psx_spu_set_reverb_depth(u32 p)
{
    if (!p) return;
    const u32 mask = mem_r32(p + RA_MASK);
    if (mask == 0 || (mask & SR_DEPTH_L)) snd.reverb.depth[0] = (s16)mem_r16(p + RA_DEPTH_L);
    if (mask == 0 || (mask & SR_DEPTH_R)) snd.reverb.depth[1] = (s16)mem_r16(p + RA_DEPTH_R);
    reverb_report();
}

/* on or off for those voices, or (SPU_BIT) exactly those */
u32 psx_spu_set_reverb_voice(s32 on, u32 voices)
{
    u32 *const to = &snd.reverb.voices;
    if (on == LIB_ON) *to |= voices;
    else if (on == LIB_OFF) *to &= ~voices;
    else if (on == LIB_BIT) *to = voices;
    *to &= 0xFFFFFFu;
    reverb_report();
    return *to;
}

/* The library's inner routines, called by its translation: single reverb
 * registers. The SPU2's preset has them; the output volume is the depth. */
void psx_spu_set_reverb_attr(u32 p) { (void)p; }
u32 psx_spu_fset_rxx(u32 reg, u32 value, u32 in_bytes)
{
    if (reg == 0xC2 || reg == 0xC3) {
        snd.reverb.depth[reg - 0xC2] = (s16)(in_bytes ? value >> 3 : value);
        reverb_report();
    }
    return 0x1F801C00u + 2u * reg;
}
u32 psx_spu_is_in_allocate_area(u32 start_units) { (void)start_units; return 0; }   /* (nothing is allocated through the library) */

/* ---- how loud the disc's audio is ----
 * Two menus (sound settings, the plane selector's radio) draw a level from
 * the disc's audio as it plays: the mean of 100 samples a channel, out of
 * what the PlayStation's chip keeps of its CD input. A sector of the stream
 * (platform/cd.c) leaves its middle samples here with the frame it begins
 * at, while somebody asks. */
#define METER_RUNS 32u
#define METER_SAMPLES 200
static struct { u32 first; s16 v[2][METER_SAMPLES]; } s_meter[METER_RUNS];
static u32 s_meter_runs;

int dev_spu_cd_wanted(void) { return s_meter_wanted != 0; }

void dev_spu_cd_run(const s16 *left, const s16 *right, int count, int muted, u32 frames)
{
    if (count > 0) {
        __typeof__(s_meter[0]) *m = &s_meter[s_meter_runs++ % METER_RUNS];
        const int n = muted ? 0 : count < METER_SAMPLES ? count : METER_SAMPLES, from = (count - n) / 2;
        memset(m, 0, sizeof *m);
        m->first = s_meter_write;
        if (left && n) memcpy(m->v[0], left + from, (size_t)n * 2);
        if (right && n) memcpy(m->v[1], right + from, (size_t)n * 2);
    }
    s_meter_write += frames;
}

void dev_spu_cd_flush(void) { s_meter_read = s_meter_write; s_meter_runs = 0; }

/* (dst: the game's buffer for the chip's memory, left at 0, right at 400h) */
u32 psx_spu_read_decoded_data(u32 dst, s32 flag)
{
    (void)flag;
    s16 *const left = dst ? (s16 *)(void *)mem_ptr(dst, 0x800) : NULL;
    s_meter_wanted = 120;
    if (!left) return 0;
    memset(left, 0, METER_SAMPLES * 2);
    memset(left + 0x200, 0, METER_SAMPLES * 2);
    if (s_meter_read == s_meter_write) return 0;               /* (nothing is playing) */
    for (u32 k = s_meter_runs, end = k > METER_RUNS ? k - METER_RUNS : 0; k-- > end; ) {
        const __typeof__(s_meter[0]) *m = &s_meter[k % METER_RUNS];
        if ((s32)(m->first - s_meter_read) > 0) continue;
        memcpy(left, m->v[0], sizeof m->v[0]);
        memcpy(left + 0x200, m->v[1], sizeof m->v[1]);
        break;
    }
    return 0;
}
