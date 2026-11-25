/* Audio output: 44.1 kHz stereo int16 from the SPU mixer.
 *
 * PS2: audsrv (IOP modules libsd.irx + audsrv.irx, embedded in the ELF). Samples
 * are queued without blocking; if the IOP buffer is full (we are running ahead)
 * the excess is dropped, if it runs dry (we are behind) audsrv plays silence.
 * Host: AC3_WAV=file.wav records the output for inspection. */
#include <stdlib.h>
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

#ifdef _EE
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <audsrv.h>
#include <iopheap.h>
#include <sbv_patches.h>

extern unsigned char irx_libsd[], irx_audsrv[];
extern unsigned int irx_libsd_size, irx_audsrv_size;
static int s_ok;

int audio_out_init(void)
{
    int ret;
    SifInitIopHeap();
    sbv_patch_enable_lmb();                   /* the ROM's MODLOAD can't load modules from EE memory otherwise */
    sbv_patch_disable_prefix_check();
    if (SifExecModuleBuffer(irx_libsd, irx_libsd_size, 0, NULL, &ret) < 0 ||
        SifExecModuleBuffer(irx_audsrv, irx_audsrv_size, 0, NULL, &ret) < 0) {
        rt_log("audio: could not load libsd/audsrv\n");
        return -1;
    }
    if (audsrv_init() != 0) { rt_log("audio: audsrv_init failed\n"); return -1; }
    struct audsrv_fmt_t fmt = { .freq = 44100, .bits = 16, .channels = 2 };
    if (audsrv_set_format(&fmt) != 0) { rt_log("audio: 44.1 kHz stereo rejected\n"); return -1; }
    audsrv_set_volume(MAX_VOLUME);
    s_ok = 1;
    rt_log("audio: audsrv 44100 Hz stereo\n");
    return 0;
}

void audio_out_push(const int16_t *lr, uint32_t frames)
{
    if (!s_ok || !frames) return;
    PROF_IN(7);
    int bytes = (int)(frames * 4);
    int room = audsrv_available();
    if (room > 0) {
        if (bytes > room) bytes = room & ~3;
        audsrv_play_audio((const char *)lr, bytes);
    }
    PROF_OUT();
}

#else
#include <stdio.h>
static FILE *s_wav;
static uint32_t s_frames;

static void wav_header(void)
{
    uint32_t data = s_frames * 4;
    uint8_t h[44];
    memcpy(h, "RIFF", 4); uint32_t v = 36 + data; memcpy(h + 4, &v, 4);
    memcpy(h + 8, "WAVEfmt ", 8); v = 16; memcpy(h + 16, &v, 4);
    uint16_t s = 1; memcpy(h + 20, &s, 2); s = 2; memcpy(h + 22, &s, 2);
    v = 44100; memcpy(h + 24, &v, 4); v = 44100 * 4; memcpy(h + 28, &v, 4);
    s = 4; memcpy(h + 32, &s, 2); s = 16; memcpy(h + 34, &s, 2);
    memcpy(h + 36, "data", 4); memcpy(h + 40, &data, 4);
    fseek(s_wav, 0, SEEK_SET); fwrite(h, 1, 44, s_wav); fseek(s_wav, 0, SEEK_END);
}

static void wav_close(void) { if (s_wav) { wav_header(); fclose(s_wav); s_wav = NULL; } }

int audio_out_init(void)
{
    const char *p = getenv("AC3_WAV");
    if (!p) return 0;
    s_wav = fopen(p, "wb");
    if (s_wav) { wav_header(); atexit(wav_close); rt_log("audio: recording %s\n", p); }
    return 0;
}

void audio_out_push(const int16_t *lr, uint32_t frames)
{
    if (!s_wav) return;
    fwrite(lr, 4, frames, s_wav);
    s_frames += frames;
    if ((s_frames & 0xFFFF) < frames) wav_header();        /* keep the file playable while running */
}
#endif
