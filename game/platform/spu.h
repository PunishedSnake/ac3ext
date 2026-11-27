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

/* Queues interleaved stereo frames of CD audio for mixing. */
void dev_spu_cd_push(const s16 *frames, int count);

/* Drops queued CD audio (the drive stopped or changed track). */
void dev_spu_cd_flush(void);

/* Mixed output, SPU_MIX_RATE stereo frames: the platform's audio output. */
void dev_audio_submit(const s16 *frames, int count);

#endif
