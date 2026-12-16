/*
 * platform/spu.h - the sound side the other devices feed.
 *
 * The SPU mixes the game's 24 voices and the CD audio input (XA music and
 * voice, decoded in platform/cd.c) at SPU_MIX_RATE. On the host test build
 * this is upstream's SPU model; on the PS2 the voices run on SPU2 and the CD
 * input is fed to SPU2's PCM input.
 */
#ifndef AC3_PLATFORM_SPU_H
#define AC3_PLATFORM_SPU_H

#include "ac3/types.h"

#define SPU_MIX_RATE 44100

/* Queues CD audio for mixing as a run: count input samples per channel at
 * rate, resampled to SPU_MIX_RATE by linear interpolation from phase p0
 * (output-rate units into the first input sample, < SPU_MIX_RATE), last the
 * sample before the first; n frames. A frame's value is worked out only
 * when the model reads it (most are overwritten unread). muted: zeros. */
void dev_spu_cd_run(const s16 *left, const s16 *right, int count, u32 rate, u32 p0, const s16 last[2], int muted, u32 n);
/* The same frames worked out, for the sound output (and test builds' check) */
void dev_spu_cd_output(const s16 *frames, int count);

/* Drops queued CD audio (the drive stopped or changed track). */
void dev_spu_cd_flush(void);

/* ---- hardware voices ---------------------------------------------------
 * When the voices play on real sound hardware (the PS2's SPU2), spu.c
 * reports every change the game makes through these hooks; the hardware
 * backend (platform/ps2/spu2.c) applies them. Defaults do nothing. */

struct snd_voice {
    u32 start_addr;          /* sound RAM byte address (PS1 layout) */
    u16 pitch;               /* 0x1000 = 44.1 kHz */
    s16 vol[2], vol_mode[2]; /* libspu volume and mode (0 direct, 1..7 sweeps) */
    u16 adsr1, adsr2;        /* envelope registers, PS1 format */
};

struct snd_reverb {
    int mode;                /* libspu reverb mode 0..9 */
    int enabled;
    s16 depth[2];
    u32 voices;              /* voices fed to the reverb */
    s32 delay, feedback;     /* echo / delay modes */
    u8  cd_reverb;           /* CD audio fed to the reverb */
};

void snd_hw_reset(void);

/* The model's copy of the 512 KB sound RAM (PS1 layout). */
const u8 *spu_ram(void);
void snd_hw_ram_write(u32 addr, u32 size);   /* sound RAM changed: see spu_ram() */
void snd_hw_voice(int v, const struct snd_voice *sv);
void snd_hw_loop(int v, u32 addr);
void snd_hw_keys(u32 on, u32 off);
void snd_hw_master(const s16 vol[2], const s16 mode[2]);
void snd_hw_reverb(const struct snd_reverb *rv);
void snd_hw_cd_settings(const s32 vol[2], int mix, int reverb);

/* Set while cd.c decodes a sector whose audio is replaced (hardware sound). */
extern int spu_cd_output_muted;

/* Platform music replacement: 1 if the platform plays its own audio for
 * this XA sector (file, channel, coding byte, disc LBA); default 0. */
int music_replace_sector(u8 file, u8 channel, u8 coding, u32 lba);

/* Mixed output, SPU_MIX_RATE stereo frames: the platform's audio output
 * (with hardware sound: the CD audio only). */
void dev_audio_submit(const s16 *frames, int count);

#endif
