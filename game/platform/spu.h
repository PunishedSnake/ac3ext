/*
 * platform/spu.h - sound: what platform/sound.c asks of the sound chip
 * (platform/ps2/spu2.c), and what the disc's audio (platform/cd.c) feeds.
 */
#ifndef AC3_PLATFORM_SPU_H
#define AC3_PLATFORM_SPU_H

#include "ac3/types.h"

#define SPU_MIX_RATE 44100

/* A sector of the disc's audio, for the level two menus show: count samples a
 * channel that last frames of 44.1 kHz. Only worth decoding for it when
 * dev_spu_cd_wanted says so (left, right NULL otherwise). */
int  dev_spu_cd_wanted(void);
void dev_spu_cd_run(const s16 *left, const s16 *right, int count, int muted, u32 frames);
void dev_spu_cd_flush(void);                 /* the drive stopped or changed track */

/* ---- the chip ----
 * Every change the game makes comes through these hooks. Defaults do nothing. */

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

void snd_hw_ram_write(u32 addr, const u8 *data, u32 size);   /* into the game's 512 KB of sound RAM; data NULL: zeros */
int  snd_hw_sounding(int v);                 /* is voice v still to be heard: 1, 0, or -1 (not known yet) */
void snd_hw_voice(int v, const struct snd_voice *sv);
void snd_hw_loop(int v, u32 addr);
void snd_hw_keys(u32 on, u32 off);
void snd_hw_master(const s16 vol[2], const s16 mode[2]);
void snd_hw_reverb(const struct snd_reverb *rv);
void snd_hw_cd_settings(const s32 vol[2], int mix, int reverb);

/* The beam: one sound of our own beside the game's 24 voices (logic/tls_sound.c).
 * Its samples, in the chip's form, that repeat by themselves; and once a field,
 * for as long as it is to be heard, how loud (to 3FFFh; 0: it stops) and at how
 * many samples a second. The game's master volume holds for it too. */
void snd_hw_beam_load(const u8 *blocks, u32 bytes);
void snd_hw_beam(u32 volume, u32 rate);

/* Platform music replacement: 1 if the platform plays its own audio for
 * this XA sector (file, channel, coding byte, disc LBA); default 0. */
int music_replace_sector(u8 file, u8 channel, u8 coding, u32 lba);

/* The disc's audio as SPU_MIX_RATE stereo frames, where no voice plays the
 * sector itself. */
void dev_audio_submit(const s16 *frames, int count);

#endif
