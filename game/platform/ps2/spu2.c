/*
 * platform/ps2/spu2.c - the game's 24 voices on the PS2's sound processor.
 *
 * SPU2 is two PS1 SPUs in one chip: the same 4-bit ADPCM sample format, the
 * same ADSR envelope registers, the same volume/sweep registers and reverb
 * modes, 2 MB of sound RAM. So the game's sound (platform/sound.c) maps onto
 * core 0 directly:
 *
 *   PS1 sound RAM byte a        -> SPU2 byte SOUND_BASE + a
 *   PS1 voice v                 -> core 0 voice v
 *   pitch (0x1000 = 44.1 kHz)   -> scaled to SPU2's 48 kHz output rate
 *   libspu reverb mode / depth  -> core 0 effect mode / effect volume
 *   master volume               -> core 0 master volume
 *
 * CD audio (XA music and radio voices, or the remastered music that
 * replaces it, platform/ps2/music.c) is PCM: on the PS1 it entered the
 * SPU's mixer through the CD input. Here it is streamed into core 0's sound
 * data input (a looping block transfer from an IOP buffer, refilled half by
 * half), so the game's CD volume and CD reverb send apply to it in hardware
 * as they did on the PS1. Core 0's output feeds core 1, which drives the DAC.
 * No other sound driver is involved (no audsrv).
 *
 * The IOP side is our own module, runtime/iop/ac3snd.c, on libsd. Once a field
 * it gets one packet with the register changes and the sound data of that
 * field, and answers with the state of the chip: which voices still sound
 * (the game asks), where the streams read. The EE waits for neither: the
 * answer is there a field later. It waits where nothing hurries: at the start,
 * for a mission's samples, a new reverb (ask()).
 *
 * SPU2 steps envelopes at 48 kHz, so attack, decay and release run about 9%
 * faster than on the PS1.
 *
 * Nothing here waits on the IOP without a time limit. libsd's own waits
 * (sceSdVoiceTransStatus with the wait flag, sceSdClearEffectWorkArea) spin
 * until an interrupt shows up; if one never does, the console hangs at a black
 * screen. So transfers are polled
 * with a deadline, the reverb area is cleared with our own polled uploads,
 * and the RPC server is looked for with a bounded bind first. Any failure
 * turns hardware sound off (the game carries on silent) and is logged.
 * An empty NOSPU2.CFG in the game folder starts with hardware sound off.
 */
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif

#include "platform/spu.h"
#include "ac3/zone.h"

#include "../../../runtime/iop/ac3snd.h"

#include <stddef.h>
#include <kernel.h>
#include <libsd-common.h>
#include <loadfile.h>
#include <iopheap.h>
#include <sifrpc.h>
#include <stdio.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);

void rt_log(const char *fmt, ...);
void iop_delay_ms(unsigned ms);

extern unsigned char irx_libsd[], irx_ac3snd[];
extern unsigned int irx_libsd_size __attribute__((section(".rodata"))),
                    irx_ac3snd_size __attribute__((section(".rodata")));   /* irx_blobs.S (.rodata) */

#define CORE0          0
#ifndef SD_CORE_0
#define SD_CORE_0 0   /* core select bit of a libsd register id */
#define SD_CORE_1 1
#endif
#define CORE1          1
#define SOUND_BASE     0x20000u         /* clear of the cores' input/output areas */
#define EFFECT_END     0x1FFFFFu        /* core 0 reverb work area ends at the top of RAM */
#define UPLOAD_CHUNK   0x10000u         /* bytes per IOP transfer */
#define BATCH_MAX      256
#define TICKS_PER_MS   294912u          /* COP0 Count */
#define TRANS_TIMEOUT_MS 500u           /* one 64 KB upload takes well under 1 ms */

/* Mixer routing bits (SD_PARAM_MMIX): core input (from core 0) dry and wet,
 * and the core's own voices dry and wet. */
#define MMIX_CORE_INPUT 0x00Fu
#define MMIX_DATA_DRY   0x0C0u    /* sound data input (our PCM stream), dry */
#define MMIX_DATA_WET   0x030u    /* ... into the effect unit */
#define MMIX_VOICES     0xF00u

#define UPLOAD_DMA      1         /* sample uploads use core 1's DMA: core 0's runs the stream */
#define STREAM_DMA      0
#define STREAM_HALF     16384u    /* bytes per half buffer: 4096 frames, 85 ms at 48 kHz */
#define FIFO_FRAMES     32768u    /* EE queue ahead of the stream, 0.68 s */

static int ready;
static void *iop_buffer;
static u8 upload[UPLOAD_CHUNK] __attribute__((aligned(64)));
static int effect_mode = -1;
static int cd_reverb_send;

/* The PCM stream: the EE queue (48 kHz stereo frames), the IOP loop buffer
 * and the 44.1 -> 48 kHz converter for CD audio. */
static s16 fifo[FIFO_FRAMES * 2];
static u32 fifo_read, fifo_write;
static void *iop_stream;
static int stream_half = -1;
static int stream_running;
static u32 stream_flips;          /* half-buffer changes seen (the stream is running) */
static u8 half_buffer[STREAM_HALF] __attribute__((aligned(64)));
static int stream_primed;          /* enough queued to play without gaps */
/* Three sectors (160 ms) before the first half is taken. Sectors bring 2560
 * frames at a time and a half takes 4096: between two halves come one or two
 * sectors, so what is left swings by a whole sector, and with less than
 * 4096 + 2560 at the start a later half is not full: a gap a few times a
 * minute. (The rest is for a sector that comes a field late.) */
#define PRIME_FRAMES 7680u
static u32 stream_dry;             /* halves that ran out in the middle */
static u32 resample_phase;          /* in 1/48000 s units */
static s16 resample_last[2];

/* ---- the field's packet ------------------------------------------------- */

/* One is filled while the other is on its way; the head and the register
 * changes first, the sound data from DATA_FROM on. */
typedef struct {
    SndHead head;
    sceSdBatch batch[BATCH_MAX];
    u8 data[SND_PACKET - sizeof(SndHead) - BATCH_MAX * sizeof(sceSdBatch)];
} Packet;
#define DATA_FROM ((u32)offsetof(Packet, data))
_Static_assert(sizeof(sceSdBatch) == 8 && DATA_FROM % 64 == 0 && sizeof(Packet) == SND_PACKET, "ac3snd.h");
static Packet packets[2] __attribute__((aligned(64)));
static int filling;
static u32 packet_data;                 /* bytes of data in the one being filled */
static SifRpcClientData_t server __attribute__((aligned(64)));
static SifRpcClientData_t calls[8] __attribute__((aligned(64))), *call_out = calls;     /* (copies of it, in turn: rpc.c says why) */
static SndState answer __attribute__((aligned(64)));   /* (written by the IOP's DMA: read through state) */
static SndState state;                  /* the last answer */
static u32 state_at, sent_at;           /* ticks when that packet went out; the last one */
static int under_way;
static u32 serial;                      /* of the packet being filled is serial + 1 */
static u32 keyed_in[24];                /* the packet that keyed a voice on or off last */

static u32 ticks(void)
{
    u32 t;
    __asm__ volatile("mfc0 %0, $9" : "=r"(t));
    return t;
}
static void sound_off(const char *why);
static void xa_voice_cd(const s32 vol[2], int mix);
void xa_voice_service(void);
static void beam_service(void);
static void xa_voice_master(const s16 vol[2], const s16 mode[2]);
void spu2_service_stream(void);
void disc_service(void);   /* disc.c: the next disc read starts as soon as the drive is free */

/* has the last packet's answer come? */
static int packet_done(void)
{
    if (!under_way) return 1;
    if (SifCheckStatRpc(call_out)) return 0;
    under_way = 0;
    memcpy(&state, (const void *)((u32)&answer | 0x20000000u), sizeof state);
    state_at = sent_at;
    return 1;
}
static int packet_wait(void)
{
    for (const u32 start = ticks(); !packet_done(); )
        if (ticks() - start > 4u * TRANS_TIMEOUT_MS * TICKS_PER_MS) {
            sound_off("the sound module does not answer");
            return 0;
        }
    return 1;
}
/* With a function to call at the end the answer is a message like any other.
 * Without one the I/O processor writes straight into the call's packet, and
 * when that came twice (rpc.c) the program was gone within a minute. */
static void answered(void *unused) { (void)unused; }

/* One call of the kind that is waited for (ac3snd.h); below 0: it failed. */
static int ask(int function, const SndCall *what)
{
    static SndCall send __attribute__((aligned(64)));
    static int back[16] __attribute__((aligned(64)));
    if (what) send = *what; else memset(&send, 0, sizeof send);
    back[0] = -1;
    if (SifCallRpc(&server, function, 0, &send, sizeof send, back, sizeof back, NULL, NULL) < 0) return -1;
    return *(volatile int *)((u32)back | 0x20000000u);
}
/* EE memory (written back) into I/O memory; wait: until it is there */
static int to_iop(const void *from, void *to, u32 bytes, int wait)
{
    SifDmaTransfer_t t = { .src = (void *)from, .dest = to, .size = (int)bytes, .attr = 0 };
    int id = 0;
    for (const u32 start = ticks(); !(id = SifSetDma(&t, 1)); )       /* (its queue is full) */
        if (ticks() - start > 20u * TICKS_PER_MS) return -1;
    while (wait && SifDmaStat(id) >= 0) ;
    return 0;
}

/* Sends what has gathered (wait: even if that means waiting for the packet
 * before it). Without anything to send too: the answer is the point. */
static void packet_send(int wait)
{
    if (!ready) return;
    if (!packet_done() && (!wait || !packet_wait())) return;
    Packet *const p = &packets[filling];
    p->head.serial = ++serial;
    const u32 bytes = packet_data ? DATA_FROM + packet_data : (u32)sizeof(SndHead) + ((p->head.batch * (u32)sizeof(sceSdBatch) + 63u) & ~63u);
    sent_at = ticks();
    call_out = &calls[serial % (sizeof calls / sizeof calls[0])];
    *call_out = server;
    if (SifCallRpc(call_out, SND_FIELD, SIF_RPC_M_NOWAIT, p, (int)bytes, &answer, sizeof answer, answered, NULL) < 0) {
        sound_off("the sound module cannot be called");
        return;
    }
    under_way = 1;
    filling ^= 1;
    packets[filling].head.batch = packets[filling].head.uploads = 0;
    packet_data = 0;
}
/* everything asked for so far has happened (before libsd is called directly) */
static void packet_sync(void)
{
    if (packets[filling].head.batch || packets[filling].head.uploads) packet_send(1);
    if (ready) packet_wait();
}

void spu2_flush(void)                   /* once a field (main.c) */
{
    ZONE(Z_SPU);
    disc_service();
    if (!ready) return;
    spu2_service_stream();
    packet_send(0);
}

static void queue(u16 func, u16 entry, u32 value)
{
    if (!ready) return;
    if (packets[filling].head.batch == BATCH_MAX) {
        packet_send(1);
        if (!ready) return;
    }
    Packet *const p = &packets[filling];
    p->batch[p->head.batch++] = (sceSdBatch){ .func = func, .entry = entry, .value = value };
}

/* room for a piece of sound data in the packet (bytes: a multiple of 64), and
 * its way into sound RAM */
static u8 *packet_piece(u32 bytes)
{
    if (!ready || bytes > sizeof packets[0].data) return NULL;
    if (packet_data > sizeof packets[0].data - bytes || packets[filling].head.uploads + 2 > SND_UPLOADS) {
        packet_send(1);
        if (!ready) return NULL;          /* failure leaves the old packet in place */
    }
    u8 *const at = packets[filling].data + packet_data;
    packet_data += bytes;
    return at;
}
static void packet_upload(const u8 *piece, u32 to, u32 bytes)
{
    SndHead *const h = &packets[filling].head;
    h->upload[h->uploads].from = DATA_FROM + (u32)(piece - packets[filling].data);
    h->upload[h->uploads].to = to;
    h->upload[h->uploads++].bytes = bytes;
}

static void set_param(u16 entry, u32 value)  { queue(SD_BATCH_SETPARAM, entry, value); }
static void set_switch(u16 entry, u32 value) { queue(SD_BATCH_SETSWITCH, entry, value); }
static void set_addr(u16 entry, u32 value)   { queue(SD_BATCH_SETADDR, entry, value); }
static void set_core(u16 entry, u32 value)   { queue(SD_BATCH_SETCORE, entry, value); }

/* ---- conversions ------------------------------------------------------- */

/* A libspu volume (value + mode) as the hardware register: direct volumes
 * are the 15-bit level; sweeps set bit 15, the mode in bits 12-14 and the
 * rate in bits 0-6. */
static u16 volume_register(s16 vol, s16 mode)
{
    if (mode <= 0 || mode > 7)
        return (u16)(vol & 0x7FFF);
    return (u16)(0x8000u | (u32)(mode - 1) << 12 | (vol & 0x7F));
}

/* 44.1 kHz pitch to 48 kHz pitch (x 147/160). */
static u16 pitch_48k(u16 pitch)
{
    u32 p = (u32)pitch * 147u / 160u;
    return (u16)(p > 0x3FFF ? 0x3FFF : p);
}

static u32 sound_address(u32 ps1_addr) { return SOUND_BASE + (ps1_addr & 0x7FFF8u); }

/* Something on the IOP side failed: the game carries on with hardware sound
 * off (platform/sound.c answers the game). */
static void sound_off(const char *why)
{
    if (!ready)
        return;
    rt_log("spu2: %s; hardware sound off\n", why);
    ready = 0;
    /* The RPC server still answers (the failure was a transfer): silence
     * the outputs and stop the stream loop so it does not repeat. */
    ask(SND_QUIET, NULL);
    stream_running = 0;
}

/* One sound RAM upload from the IOP buffer, through core 1's DMA channel:
 * the module polls it to its end, for half a second at most. */
static int voice_upload(const void *iop_src, u32 spu_addr, u32 bytes)
{
    if (ask(SND_BLOCK, &(SndCall){ .from = (u32)iop_src, .to = spu_addr, .bytes = bytes }) >= 0) return 0;
    sound_off("sound RAM upload did not finish");
    return -1;
}

/* ---- hooks from platform/sound.c ---------------------------------------- */

void snd_hw_reset(void)
{
    if (!ready)
        return;
    set_switch(SD_CORE_0 | SD_SWITCH_KOFF, 0xFFFFFF);
    for (int v = 0; v < 24; v++) {
        set_param(SD_VOICE(CORE0, v) | SD_VPARAM_VOLL, 0);
        set_param(SD_VOICE(CORE0, v) | SD_VPARAM_VOLR, 0);
    }
    set_param(SD_CORE_0 | SD_PARAM_MVOLL, 0x3FFF);
    set_param(SD_CORE_0 | SD_PARAM_MVOLR, 0x3FFF);
    set_core(SD_CORE_0 | SD_CORE_EFFECT_ENABLE, 0);
    effect_mode = -1;
}

/* Samples into sound RAM, in 64-byte aligned pieces. The copy supplies the
 * bytes around the edges: other samples lie there. */
static u8 sound_ram[0x80000] __attribute__((aligned(64)));
void snd_hw_ram_write(u32 addr, const u8 *data, u32 size)
{
    if (data) memcpy(sound_ram + addr, data, size);
    else memset(sound_ram + addr, 0, size);
    if (!ready || !size)
        return;
    packet_sync();                      /* register changes from before the upload happen first */
    u32 start = addr & ~63u, end = (addr + size + 63u) & ~63u;
    if (end > sizeof sound_ram)
        end = sizeof sound_ram;
    SyncDCache(sound_ram + start, sound_ram + end);
    for (u32 a = start; a < end && ready; a += UPLOAD_CHUNK) {
        u32 n = end - a < UPLOAD_CHUNK ? end - a : UPLOAD_CHUNK;
        to_iop(sound_ram + a, iop_buffer, n, 1);
        if (voice_upload(iop_buffer, sound_address(a), n) < 0)
            return;
    }
}

void snd_hw_voice(int v, const struct snd_voice *sv)
{
    if (!ready)
        return;
    u16 voice = SD_VOICE(CORE0, v);
    set_param(voice | SD_VPARAM_VOLL, volume_register(sv->vol[0], sv->vol_mode[0]));
    set_param(voice | SD_VPARAM_VOLR, volume_register(sv->vol[1], sv->vol_mode[1]));
    set_param(voice | SD_VPARAM_PITCH, pitch_48k(sv->pitch));
    set_param(voice | SD_VPARAM_ADSR1, sv->adsr1);
    set_param(voice | SD_VPARAM_ADSR2, sv->adsr2);
    set_addr(voice | SD_VADDR_SSA, sound_address(sv->start_addr));
}

void snd_hw_loop(int v, u32 addr)
{
    if (ready)
        set_addr(SD_VOICE(CORE0, v) | SD_VADDR_LSAX, sound_address(addr));
}

void snd_hw_keys(u32 on, u32 off)
{
    if (!ready)
        return;
    if (off)
        set_switch(SD_CORE_0 | SD_SWITCH_KOFF, off);
    if (on)
        set_switch(SD_CORE_0 | SD_SWITCH_KON, on);
    for (u32 v = 0; v < 24; v++)
        if ((on | off) & (1u << v)) keyed_in[v] = serial + 1;
}

/* By the voice's envelope, in the last answer that knows of its last key */
int snd_hw_sounding(int v)
{
    if (!ready || (s32)(state.serial - keyed_in[v]) < 0)
        return -1;
    return state.envelope[v] != 0;
}

void snd_hw_master(const s16 vol[2], const s16 mode[2])
{
    if (!ready)
        return;
    set_param(SD_CORE_0 | SD_PARAM_MVOLL, volume_register(vol[0], mode[0]));
    set_param(SD_CORE_0 | SD_PARAM_MVOLR, volume_register(vol[1], mode[1]));
    xa_voice_master(vol, mode);
}

/* Zeroes the mode's reverb work area (it ends at EFFECT_END) with polled
 * uploads through core 1's DMA channel. Not libsd's sceSdClearEffectWorkArea:
 * that waits for each 1 KB piece without a time limit, and core 0's channel
 * (its default) carries the PCM stream. Sizes are libsd's EffectSizes, in
 * 16-byte units, rounded up to whole 64-byte DMA blocks. */
static void clear_effect_area(int mode)
{
    static const u16 effect_sizes[10] = { 0x1, 0x26C, 0x1F4, 0x484, 0x6FE, 0xADE, 0xF6C, 0x1804, 0x1804, 0x3C0 };
    if (mode <= 0 || mode > 9)
        return;
    u32 bytes = ((u32)effect_sizes[mode] * 16u + 63u) & ~63u;
    u32 zeros = bytes < UPLOAD_CHUNK ? bytes : UPLOAD_CHUNK;
    memset(upload, 0, zeros);
    SyncDCache(upload, upload + zeros);
    to_iop(upload, iop_buffer, zeros, 1);
    for (u32 a = EFFECT_END + 1u - bytes; a <= EFFECT_END; ) {
        u32 n = EFFECT_END + 1u - a < zeros ? EFFECT_END + 1u - a : zeros;
        if (voice_upload(iop_buffer, a, n) < 0)
            return;
        a += n;
    }
}

void snd_hw_reverb(const struct snd_reverb *rv)
{
    if (!ready)
        return;
    if (rv->mode != effect_mode) {
        /* A new mode: SPU2 has the same presets as libspu; the work area is
         * placed below EFFECT_END and cleared. */
        packet_sync();
        ask(SND_EFFECT, &(SndCall){ .mode = rv->mode, .delay = rv->delay, .feedback = rv->feedback });
        clear_effect_area(rv->mode);
        if (!ready)
            return;
        effect_mode = rv->mode;
    }
    cd_reverb_send = rv->cd_reverb;
    set_param(SD_CORE_0 | SD_PARAM_MMIX, MMIX_VOICES | MMIX_DATA_DRY | (cd_reverb_send ? MMIX_DATA_WET : 0));
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXEL, rv->voices);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXER, rv->voices);
    set_param(SD_CORE_0 | SD_PARAM_EVOLL, (u16)(rv->depth[0] & 0x7FFF));
    set_param(SD_CORE_0 | SD_PARAM_EVOLR, (u16)(rv->depth[1] & 0x7FFF));
    set_core(SD_CORE_0 | SD_CORE_EFFECT_ENABLE, rv->enabled && rv->mode != 0);
}

#ifdef AC3_TEST_SCRIPT
/* Test builds: proof the hardware is playing -- how many core 0 voices have
 * a nonzero envelope right now, and the keys-ended bits. */
void spu2_report(void)
{
    if (!ready)
        return;
    int sounding = 0;
    for (int v = 0; v < 24; v++)
        sounding += state.envelope[v] != 0;
    rt_log("spu2: %d voices sounding, ENDX %06X; stream %u half-buffers played, %u frames queued, ran dry %u times; packets %u, uploads failed %u\n", sounding,
           (unsigned)state.ended, (unsigned)stream_flips, (unsigned)(fifo_write - fifo_read), (unsigned)stream_dry, (unsigned)serial, (unsigned)state.failed);
}
#endif

/* ---- the PCM stream ------------------------------------------------------- */

/* 48 kHz stereo frames into the queue (remastered music comes this way). */
void spu2_pcm_push(const s16 *frames, int count)
{
    if (count <= 0) return;
    const u32 end = fifo_write + (u32)count;
    /* The ring only retains the newest FIFO_FRAMES. Copy at most two
     * contiguous spans and preserve the original drop-oldest semantics. */
    if ((u32)count > FIFO_FRAMES) {
        frames += ((u32)count - FIFO_FRAMES) * 2u;
        count = FIFO_FRAMES;
    }
    const u32 at = (end - (u32)count) % FIFO_FRAMES;
    const u32 first = (u32)count < FIFO_FRAMES - at ? (u32)count : FIFO_FRAMES - at;
    memcpy(fifo + at * 2u, frames, first * 2u * sizeof(s16));
    if (first < (u32)count)
        memcpy(fifo, frames + first * 2u, ((u32)count - first) * 2u * sizeof(s16));
    if (end - fifo_read > FIFO_FRAMES) fifo_read = end - FIFO_FRAMES;
    fifo_write = end;
}

/* CD audio from the model (44.1 kHz), converted to 48 kHz by linear
 * interpolation. */
void dev_audio_submit(const s16 *frames, int count)
{
    s16 out[256 * 2];
    int n = 0;
    for (int i = 0; i < count; i++) {
        for (; resample_phase < 48000u; resample_phase += 44100u) {
            u32 t = resample_phase;
            for (int ch = 0; ch < 2; ch++)
                out[n * 2 + ch] = (s16)((resample_last[ch] * (s32)(48000u - t) + frames[i * 2 + ch] * (s32)t) / 48000);
            if (++n == 256) {
                spu2_pcm_push(out, n);
                n = 0;
            }
        }
        resample_phase -= 48000u;
        resample_last[0] = frames[i * 2];
        resample_last[1] = frames[i * 2 + 1];
    }
    if (n)
        spu2_pcm_push(out, n);
}

/* One half of the loop buffer from the queue, in the SPU2's input layout:
 * 512-byte runs of 256 left samples, then 256 right, alternating. */
static void stream_fill(int half)
{
    s16 *dst = (s16 *)half_buffer;
    u32 queued = fifo_write - fifo_read;
    if (!stream_primed && queued >= PRIME_FRAMES)
        stream_primed = 1;
    else if (stream_primed && queued == 0)
        stream_primed = 0;            /* ran dry (the CD stopped): build the cushion again */
    /* blocks of 256 left then 256 right samples, from the queue in runs
     * (what it holds, up to the ring's end), silence past it */
    for (u32 block = 0; block < STREAM_HALF / 1024u; block++, dst += 512) {
        int i = 0;
        while (i < 256 && stream_primed && fifo_read != fifo_write) {
            const u32 at = fifo_read % FIFO_FRAMES, avail = fifo_write - fifo_read;
            u32 n = 256u - (u32)i;
            if (n > avail) n = avail;
            if (n > FIFO_FRAMES - at) n = FIFO_FRAMES - at;
            const s16 *src = &fifo[at * 2u];
            for (u32 k = 0; k < n; k++, i++) { dst[i] = src[2 * k]; dst[256 + i] = src[2 * k + 1]; }
            fifo_read += n;
        }
        for (; i < 256; i++) dst[i] = dst[256 + i] = 0;
    }
    SyncDCache(half_buffer, half_buffer + sizeof half_buffer);
    /* A partial half has already run dry even if samples arrive before
     * the next service call. Rebuild the cushion once, after this fill. */
    if (stream_primed && queued < STREAM_HALF / 4u) { stream_primed = 0; stream_dry++; }
    if (to_iop(half_buffer, (u8 *)iop_stream + (u32)half * STREAM_HALF, STREAM_HALF, 0) < 0) {
        ++hw_stats.audio_dma;
        ++hw_stats.audio_errors;
    }
}

/* A 4096-frame half lasts 25,165,824 EE ticks. state_at is the
 * request time, not the time we consumed the answer. Two consecutive
 * answers can be close together but BOTH predate a long loading stall.
 * The previous observation bounds the earliest possible transition.
 * Reserve the 20 ms SIF queue timeout
 * plus 2 ms for packing and DMA. The first fresh sample after a gap
 * establishes phase only. Both halves are initialized before startup. */
enum { STREAM_STALE=-2, STREAM_RELOCK=-1, STREAM_WAIT=0, STREAM_REFILL=1 };
static int stream_observe(u32 now, u32 observed, int playing, int *half, u32 *last)
{
    const u32 limit=(STREAM_HALF / 4u) * 6144u - 22u * 294912u;
    if (now-observed >= limit) {
        *half=-1;
        return STREAM_STALE;
    }
    const int old=*half;
    const u32 span=now-*last;
    *last=observed;
    *half=playing;
    if (old<0) return STREAM_WAIT;
    if (span>=limit) return STREAM_RELOCK;
    return old==playing ? STREAM_WAIT : STREAM_REFILL;
}

/* Once per field: when the hardware moves to the other half, refill the one
 * it left. */
void spu2_service_stream(void)
{
    if (!stream_running)
        return;
    static u32 last_poll;
    u32 now;
    __asm__ volatile("mfc0 %0, $9" : "=r"(now));
    if (last_poll && now - last_poll < 2949120u) return; /* 10 ms */
    if (last_poll) hw_max(&hw_stats.audio_gap, now - last_poll);
    hw_stats.audio_polls++;
    last_poll = now;
    packet_send(0);                     /* (also from the disc's long waits: the answers keep coming) */
    xa_voice_service();
    beam_service();
    static u32 seen;
    if (state.serial == seen) return;   /* (nothing new) */
    seen = state.serial;
    const int status = state.stream;
    if (status < 0) {
        ++hw_stats.audio_status;
        ++hw_stats.audio_errors;
        stream_half=-1;
        stream_primed=0;
        return;
    }
    const int playing = ((u32)status >> 24) & 1;
    static u32 last_status;
    const int action=stream_observe(ticks(),state_at,playing,&stream_half,&last_status);
    if (action<0) {
        if (action==STREAM_STALE) ++hw_stats.audio_stale;
        else ++hw_stats.audio_relock;
        stream_primed=0;
        ++hw_stats.audio_errors;
        return;
    }
    if (action==STREAM_REFILL) {
        stream_flips++;
        stream_fill(1 - playing);
        hw_max(&hw_stats.audio_refill, prof_now() - now);
    }
}

void snd_hw_cd_settings(const s32 vol[2], int mix, int reverb)
{
    if (!ready)
        return;
    (void)reverb;   /* the send follows the reverb settings (snd_hw_reverb) */
    set_param(SD_CORE_0 | SD_PARAM_BVOLL, mix ? (u16)(vol[0] & 0x7FFF) : 0);
    set_param(SD_CORE_0 | SD_PARAM_BVOLR, mix ? (u16)(vol[1] & 0x7FFF) : 0);
    xa_voice_cd(vol, mix);
}

/* ---- start-up ------------------------------------------------------------ */

/* looks for the module's server for up to two seconds */
static int server_present(SifRpcClientData_t *client, int id)
{
    for (int i = 0; i < 2000; i++) {
        memset(client, 0, sizeof *client);
        if (SifBindRpc(client, id, 0) < 0)
            return 0;
        if (client->server)
            return 1;
        iop_delay_ms(1);
    }
    return 0;
}

static int marker_present(const char *name)
{
    FILE *f = storage_open_mode(name, "rb");
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

/* (2, MODULE_REMOVABLE_END, is no better than 1: the ROM's loader has freed
 * the memory the module runs in. ac3snd.c tells that story.) */
static int module_stays(const char *name, void *irx, u32 size)
{
    int ret = -1;
    const int id = SifExecModuleBuffer(irx, size, 0, NULL, &ret);
    if (id >= 0 && !(ret & 3)) return 1;
    rt_log("spu2: %s did not load (%d, %d); no sound\n", name, id, ret);
    return 0;
}

int spu2_init(void)
{
    if (marker_present("NOSPU2.CFG")) {
        rt_log("spu2: NOSPU2.CFG found; hardware sound off\n");
        return -1;
    }
    rt_log("spu2: loading libsd and ac3snd\n");
    if (!module_stays("libsd", irx_libsd, irx_libsd_size) || !module_stays("ac3snd", irx_ac3snd, irx_ac3snd_size)) return -1;
    if (!server_present(&server, SND_SERVER)) {
        rt_log("spu2: the sound module's server did not appear; no sound\n");
        return -1;
    }
    rt_log("spu2: initialising SPU2\n");
    ask(SND_START, NULL);
    rt_log("spu2: SPU2 initialised\n");
    iop_buffer = SifAllocIopHeap(UPLOAD_CHUNK);
    iop_stream = SifAllocIopHeap(2 * STREAM_HALF);
    if (!iop_buffer || !iop_stream) {
        rt_log("spu2: no IOP memory\n");
        return -1;
    }
    ready = 1;
    /* Core 1 passes core 0 through to the outputs. */
    set_param(SD_CORE_1 | SD_PARAM_MMIX, MMIX_CORE_INPUT | 0xC00u);   /* + its voices 0-1, dry: XA; and 2, the beam */
    set_switch(SD_CORE_1 | SD_SWITCH_VMIXL, 7);
    set_switch(SD_CORE_1 | SD_SWITCH_VMIXR, 7);
    set_switch(SD_CORE_1 | SD_SWITCH_VMIXEL, 0);
    set_switch(SD_CORE_1 | SD_SWITCH_VMIXER, 0);
    set_param(SD_CORE_1 | SD_PARAM_AVOLL, 0x7FFF);
    set_param(SD_CORE_1 | SD_PARAM_AVOLR, 0x7FFF);
    set_param(SD_CORE_1 | SD_PARAM_MVOLL, 0x3FFF);
    set_param(SD_CORE_1 | SD_PARAM_MVOLR, 0x3FFF);
    /* Core 0: the game's voices and the CD stream, dry, into its effect unit
     * as the game asks. */
    set_param(SD_CORE_0 | SD_PARAM_MMIX, MMIX_VOICES | MMIX_DATA_DRY);
    set_param(SD_CORE_0 | SD_PARAM_BVOLL, 0x7FFF);
    set_param(SD_CORE_0 | SD_PARAM_BVOLR, 0x7FFF);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXL, 0xFFFFFF);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXR, 0xFFFFFF);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXEL, 0);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXER, 0);
    set_switch(SD_CORE_0 | SD_SWITCH_PMON, 0);
    set_switch(SD_CORE_0 | SD_SWITCH_NON, 0);
    set_addr(SD_CORE_0 | SD_ADDR_EEA, EFFECT_END);
    snd_hw_reset();
    packet_sync();
    rt_log("spu2: mixer set; starting the PCM stream\n");
    /* Start the stream on silence. */
    stream_fill(0);
    stream_fill(1);
    stream_running = ask(SND_STREAM, &(SndCall){ .from = (u32)iop_stream, .bytes = 2 * STREAM_HALF }) >= 0;
    if (!stream_running) rt_log("spu2: PCM DMA start failed\n");
    rt_log("spu2: 24 voices + CD stream on core 0, sound RAM at %05X\n", SOUND_BASE);
    return 0;
}

/* ---- XA on SPU2 voices -------------------------------------------------------
 * The builder repacks the disc's 4-bit XA audio as SPU ADPCM in place
 * (tools/ac3lib/xa_spu.py); platform/cd.c hands each sector the game would
 * hear to xa_voice_sector. Two voices of core 1 play it from rings in sound
 * RAM at the stream's own rate: voice 0 the left channel (or mono), voice 1
 * the right. No decoding or resampling for the speakers on the EE, and one
 * conversion (the SPU2's) instead of two linear ones (37.8 -> 44.1 -> 48 kHz).
 *
 * Each ring holds XA_RING sectors' blocks; its first block carries the
 * loop-start flag and its last loop-end + repeat, so the voice cycles
 * through it. The writer keeps ahead of the voice's address (NAX): a sector
 * arriving goes in right after what was written, and silence is kept
 * written past that (the guard, not counted as written) so the voice never
 * plays a lap old data. The voices are keyed on XA_START_FIELDS after the
 * first sector came (a cushion of 67 ms for sectors that come a little
 * late), and silence is never queued between sectors: a voice that ran out
 * plays the guard and is keyed off; the next sector starts the stream again
 * the same way, so a stall of the disc is a gap of its own length and no
 * more. (Silence used to be put in as a cushion, a sector's worth or two:
 * 0.1 to 0.4 s of delay at 18.9 kHz, the pilots' lips well ahead of their
 * voices, and moving the writer up to a voice that ran out left a gap of up
 * to a sector, the intro's sound cutting out every few seconds.) A stream
 * silent for two seconds is keyed off.
 *
 * Volume: the CD input's volume and core 0's master volume, as on core 0
 * (the voices sit on core 1, after core 0's mix). The CD reverb send does
 * not apply to them (core 1's effect unit is unused). */
#define XA_BASE        0x100000u          /* sound RAM: left ring, then right */
#define XA_SECTOR_BLKS 72u                /* blocks per channel per stereo sector */
#define XA_RING        28u                /* sectors of each channel in a ring (1.5 s at 37.8 kHz) */
#define XA_RING_BLKS   (XA_SECTOR_BLKS * XA_RING)
#define XA_RING_BYTES  (XA_RING_BLKS * 16u)
#define XA_LEAD_MIN    (2u * XA_SECTOR_BLKS)   /* the guard's length */
#define XA_START_FIELDS 4u                /* (one of them for the packet with the data) */
#define XA_IDLE_FIELDS 120

static struct {
    int on;          /* a stream is in the ring */
    int keyed;       /* the voices are playing it (else keyed on in start_in fields) */
    u32 key_serial, key_at;   /* the packet that keyed them on, and when */
    u32 start_in, cushion, calm, win, win_min;
    u16 base_pitch, pitch;   /* (xa_voice_service steers the pitch by the lead) */
    u32 rate;        /* 37800 or 18900 */
    u32 w;           /* next block to write, of the ring */
    u32 written, played, played_at;   /* blocks since the start: put in; read by the voice, at that time */
    u32 idle;        /* fields since real data came */
    u32 sectors, silent_blocks, drops, starts, resyncs;   /* for the log */
    s16 cd_vol[2];   /* the CD input volume (0..0x7FFF), 0 if not mixed */
    s16 master[2];   /* core 0 master volume, direct (0..0x3FFF) */
} xv = { .cd_vol = { 0x7FFF, 0x7FFF }, .master = { 0x3FFF, 0x3FFF } };

static void xa_voice_volumes(void)
{
    if (!ready)
        return;
    u16 v[2];
    for (int c = 0; c < 2; c++) {
        s32 x = (s32)(xv.cd_vol[c] >> 1) * xv.master[c] / 0x3FFF;
        v[c] = (u16)(x < 0 ? 0 : x > 0x3FFF ? 0x3FFF : x);
    }
    set_param(SD_VOICE(CORE1, 0) | SD_VPARAM_VOLL, v[0]);
    set_param(SD_VOICE(CORE1, 0) | SD_VPARAM_VOLR, 0);
    set_param(SD_VOICE(CORE1, 1) | SD_VPARAM_VOLL, 0);
    set_param(SD_VOICE(CORE1, 1) | SD_VPARAM_VOLR, v[1]);
}

static void xa_guard(void);

static void xa_key_on(void)
{
    set_switch(SD_CORE_1 | SD_SWITCH_KON, 3);
    xv.keyed = 1;
    xv.key_serial = serial + 1;
    xv.key_at = xv.played_at = ticks();
    xv.played = 0;
}

/* the block the left voice is reading, of the ring: where it was at the last
 * answer (or its start) and what it has played since */
static u32 xa_play_block(void)
{
    const int known = (s32)(state.serial - xv.key_serial) >= 0;
    const u32 since = ticks() - (known ? state_at : xv.key_at), off = state.nax - XA_BASE;
    const u32 moved = (u32)((float)since * ((float)xv.rate / (28.0f * 1000.0f * TICKS_PER_MS)));
    return ((known && off < XA_RING_BYTES ? off / 16u : 0) + moved) % XA_RING_BLKS;
}

/* How far the writer is ahead of the voice, in blocks (before the voices are
 * keyed on: what lies in the ring). Below 0 the voice has run out. The
 * voice's place in the ring says it but for whole laps; the time since it was
 * asked last says which: the game can be away for half a second (a movie's
 * start), and then a voice far past the writer looks like one far behind. */
#define XA_FULL (XA_RING_BLKS - 4u * XA_SECTOR_BLKS)
static s32 xa_lead(void)
{
    if (!xv.keyed) return (s32)xv.written;
    const u32 now = ticks(), about = xv.played + (u32)((float)(now - xv.played_at) * ((float)xv.rate / (28.0f * 1000.0f * TICKS_PER_MS)));
    s32 off = (s32)((xa_play_block() + XA_RING_BLKS - about % XA_RING_BLKS) % XA_RING_BLKS);
    if (off > (s32)XA_RING_BLKS / 2) off -= (s32)XA_RING_BLKS;
    xv.played = (s32)about + off < 0 ? 0 : about + (u32)off;
    xv.played_at = now;
    return (s32)(xv.written - xv.played);
}

/* the ring's loop flags, for blocks that go to ring block w on */
static void xa_flags(u8 *blocks, u32 n, u32 w)
{
    for (u32 i = 0; i < n; i++) {
        const u32 b = (w + i) % XA_RING_BLKS;
        blocks[i * 16u + 1] = b == 0 ? 0x04 : b == XA_RING_BLKS - 1 ? 0x03 : 0x00;
    }
}

/* a sector's blocks (NULL: silence) of one channel at ring block w */
static void xa_put(int ch, const u8 *blocks, u32 w)
{
    const u32 bytes = XA_SECTOR_BLKS * 16u;
    u8 *const piece = packet_piece(bytes);
    if (!piece) return;
    if (blocks) memcpy(piece, blocks, bytes);
    else memset(piece, 0, bytes);
    xa_flags(piece, XA_SECTOR_BLKS, w);
    packet_upload(piece, XA_BASE + (u32)ch * XA_RING_BYTES + w * 16u, bytes);
}

/* the guard: XA_LEAD_MIN blocks of silence from the writer on, which the
 * writer does not move past (the next sector goes over them) */
static void xa_guard(void)
{
    for (u32 k = 0, w = xv.w; k < XA_LEAD_MIN; k += XA_SECTOR_BLKS, w = (w + XA_SECTOR_BLKS) % XA_RING_BLKS)
        for (int ch = 0; ch < 2; ch++) xa_put(ch, NULL, w);
}

void xa_voice_stop(void)
{
    if (!ready || !xv.on)
        return;
    if (xv.keyed) set_switch(SD_CORE_1 | SD_SWITCH_KOFF, 3);
    xv.on = xv.keyed = 0;
}

/* a sector's blocks after what was written (silent: zeros of its length) */
static void xa_append(const u8 *blocks, int stereo, int silent)
{
    const u32 n = stereo ? XA_SECTOR_BLKS : 2u * XA_SECTOR_BLKS;
    for (u32 part = 0; part < n; part += XA_SECTOR_BLKS) {
        for (int ch = 0; ch < 2; ch++)
            xa_put(ch, silent ? NULL : blocks + (stereo ? (u32)ch * XA_SECTOR_BLKS * 16u : part * 16u), xv.w);
        xv.w = (xv.w + XA_SECTOR_BLKS) % XA_RING_BLKS;
    }
    xv.written += n;
}

/* A sector and the guard after it, one upload a channel: they lie together
 * but where the ring ends (0 there: the caller sends them apart). */
static int xa_append_guarded(const u8 *blocks, int stereo, int silent)
{
    const u32 n = stereo ? XA_SECTOR_BLKS : 2u * XA_SECTOR_BLKS, all = n + XA_LEAD_MIN;
    if (xv.w + all > XA_RING_BLKS) return 0;
    const u8 *piece = NULL;
    for (int ch = 0; ch < 2; ch++) {
        if (ch == 0 || stereo) {                      /* (mono: both from the one piece) */
            u8 *const at = packet_piece(all * 16u);
            if (!at) return 0;
            if (silent) memset(at, 0, n * 16u);
            else memcpy(at, blocks + (stereo ? (u32)ch * XA_SECTOR_BLKS * 16u : 0), n * 16u);
            memset(at + n * 16u, 0, XA_LEAD_MIN * 16u);
            xa_flags(at, all, xv.w);
            piece = at;
        }
        packet_upload(piece, XA_BASE + (u32)ch * XA_RING_BYTES + xv.w * 16u, all * 16u);
    }
    xv.w = (xv.w + n) % XA_RING_BLKS;
    xv.written += n;
    return 1;
}

/* Either the sector callback or the poll can notice the same starvation
 * first. Adapt once, before stopping the stream, in both cases. */
static void xa_starved(int sector)
{
    if (sector) ++hw_stats.xa_sector_dry;
    else ++hw_stats.xa_service_dry;
    const u32 deficit=xv.played-xv.written;
    if (deficit>hw_stats.xa_deficit) {
        hw_stats.xa_deficit=deficit;
        hw_stats.xa_cushion=xv.cushion;
    }
    ++xv.resyncs;
    xv.cushion = xv.cushion < 12u ? xv.cushion + 3u : 15u;
    xv.calm = 0;
    xa_voice_stop();
}

int xa_voice_sector(const u8 *blocks, int stereo, u32 rate, int silent)
{
    if (!ready)
        return 0;
    if (xv.on && rate != xv.rate)
        xa_voice_stop();
    if (xv.on && xv.keyed && xa_lead() < 0) xa_starved(1);
    if (!xv.on) {
        /* a fresh ring from its start: this sector, the guard; keyed on
         * XA_START_FIELDS later (xa_voice_service) */
        xv.w = xv.written = 0;
        xv.rate = rate;
        xa_append(blocks, stereo, silent);
        xa_guard();
        /* (the ring's end is there from the start: a voice that runs out in
         * the first lap goes round and is found, not off into other sounds) */
        for (int ch = 0; ch < 2; ch++) xa_put(ch, NULL, XA_RING_BLKS - XA_SECTOR_BLKS);
        /* The drive hands sectors over at its rate per field of 60 a second
         * (platform/cd.c), and NTSC has 59.94: played at the stream's own
         * rate the voices ran 0.1% ahead of what came, ran out every half
         * minute or so (the sound cut out) and pulled ahead of the movie.
         * Rounded down, a hair slower than what comes. */
        const u16 pitch = (u16)((u64)rate * 4096u * 1000u / (48000u * 1001u));
        xv.pitch = xv.base_pitch = pitch;
        for (int v = 0; v < 2; v++) {
            const u16 voice = SD_VOICE(CORE1, v);
            set_param(voice | SD_VPARAM_PITCH, pitch);
            set_param(voice | SD_VPARAM_ADSR1, 0x000F);   /* instant attack, no decay */
            set_param(voice | SD_VPARAM_ADSR2, 0x1FC0);   /* hold; instant release */
            set_addr(voice | SD_VADDR_SSA, XA_BASE + (u32)v * XA_RING_BYTES);
        }
        xa_voice_volumes();
        if (!ready) return 0;
        xv.on = 1;
        xv.keyed = 0;
        if (xv.cushion < XA_START_FIELDS) xv.cushion = XA_START_FIELDS;
        xv.start_in = xv.cushion;
        xv.win = 0; xv.win_min = ~0u;
        xv.starts++;
        xv.sectors++;
        xv.idle = 0;
        return 1;
    }
    const u32 n = stereo ? XA_SECTOR_BLKS : 2u * XA_SECTOR_BLKS;
    if (xa_lead() + (s32)n >= (s32)XA_FULL) {
        ++hw_stats.xa_full;
        hw_stats.audio_errors++;   /* the ring is full: drop this one */
        xv.drops++;
        return 1;
    }
    if (!xa_append_guarded(blocks, stereo, silent)) {
        if (!ready) return 0;
        xa_append(blocks, stereo, silent);
        xa_guard();
    }
    if (!ready) return 0;
    if (!silent)
        xv.idle = 0;
    xv.sectors++;
    /* Sectors faster than fields while the voices wait for their cushion
     * (the drive catching up on fields the game missed, platform/ps2's
     * pacing: a movie's first frames): the cushion is in, the voices go now
     * rather than the ring filling and sectors being dropped. */
    if (!xv.keyed && xa_lead() >= 6 * (s32)XA_SECTOR_BLKS) {
        xa_key_on();
        xv.start_in = 0;
    }
    return 1;
}

/* Room in the voices' ring for the drive to catch up on fields the game
 * missed (platform/machine.c): the sectors those fields would have brought
 * go in while the ring is under half full. Past that the voices have not
 * played that long (a movie's first fields, held up by its own start):
 * streaming on dropped sectors and cut the sound. */
int xa_voice_room(void)
{
    return !ready || !xv.on || xa_lead() < (s32)XA_RING_BLKS / 2;
}

/* Once a field: key a new stream's voices on when its cushion is in; key off
 * a voice that ran past the writer (into the guard: the next sector starts
 * the stream again) or a stream silent for long. */
void xa_voice_service(void)
{
    if (!ready || !xv.on)
        return;
    if (++xv.idle > XA_IDLE_FIELDS) {
        xa_voice_stop();
        return;
    }
    if (!xv.keyed) {
        if (xv.start_in && --xv.start_in) return;
        xa_key_on();
        return;
    }
    const s32 lead = xa_lead();
    if (lead < 0) {
        /* Ran dry: the sectors came less evenly than the cushion allowed
         * for (a disc's seeks, a stream of one sector in eight). The next
         * streams start with a longer one, up to a quarter of a second. */
        xa_starved(0);
        return;
    }
    if (++xv.calm >= 1800 && xv.cushion > XA_START_FIELDS) { xv.cushion--; xv.calm = 0; }   /* (30 s without: shorter again) */
    {   /* The pitch follows how far ahead the writer stays at its lowest
         * (just before each sector comes), by up to 1%, inaudible: towards
         * 30 ms, so sectors that come unevenly or a drive a hair slower
         * than the voices do not run them dry, and the voices do not drift
         * behind the picture either. (The average was steered before: with
         * 18.9 kHz voices a sector is 213 ms, so the lowest point fell
         * below zero and the voices kept running out.) */
        if ((u32)lead < xv.win_min) xv.win_min = (u32)lead;
        if (++xv.win >= 30) {
            const s32 target = (s32)(xv.rate * 3u / 100u / 28u);
            s32 d = (s32)xv.win_min - target;
            if (d > 2 * target) d = 2 * target;
            if (d < -2 * target) d = -2 * target;
            const u16 want = (u16)((s32)xv.base_pitch + (s32)xv.base_pitch * d / (200 * target));
            if (want != xv.pitch) {
                xv.pitch = want;
                set_param(SD_VOICE(CORE1, 0) | SD_VPARAM_PITCH, want);
                set_param(SD_VOICE(CORE1, 1) | SD_VPARAM_PITCH, want);
            }
            xv.win = 0; xv.win_min = ~0u;
        }
    }
    static u32 fields;
    if (++fields % 600 == 0)
        rt_log("xa voices: %u sectors, %u started, %u dropped, %u ran out; lead %d\n",
               xv.sectors, xv.starts, xv.drops, xv.resyncs, lead);
}

/* ---- the beam: a sound of our own on core 1's third voice (platform/spu.h) ---- */

#define BEAM_BASE  0x140000u        /* sound RAM: between the rings and the effect unit's */
#define BEAM_VOICE SD_VOICE(CORE1, 2)
static struct { int there, on; u32 idle; } beam;

void snd_hw_beam_load(const u8 *blocks, u32 bytes)
{
    if (!ready || bytes > UPLOAD_CHUNK) return;
    packet_sync();
    const u32 n = (bytes + 63u) & ~63u;
    memset(upload, 0, n);
    memcpy(upload, blocks, bytes);
    SyncDCache(upload, upload + n);
    to_iop(upload, iop_buffer, n, 1);
    beam.there = voice_upload(iop_buffer, BEAM_BASE, n) >= 0;
}

static void beam_off(void)
{
    if (!beam.on) return;
    beam.on = 0;
    set_param(BEAM_VOICE | SD_VPARAM_VOLL, 0);
    set_param(BEAM_VOICE | SD_VPARAM_VOLR, 0);
    set_switch(SD_CORE_1 | SD_SWITCH_KOFF, 4);
}

void snd_hw_beam(u32 volume, u32 rate)
{
    if (!ready || !beam.there) return;
    if (!volume) { beam_off(); return; }
    beam.idle = 0;
    for (u32 c = 0; c < 2; c++) {
        const u32 v = volume * (u32)(xv.master[c] < 0 ? 0 : xv.master[c]) / 0x3FFFu;
        set_param(BEAM_VOICE | (c ? SD_VPARAM_VOLR : SD_VPARAM_VOLL), (u16)(v > 0x3FFF ? 0x3FFF : v));
    }
    set_param(BEAM_VOICE | SD_VPARAM_PITCH, (u16)(rate * 4096u / 48000u));
    if (beam.on) return;
    beam.on = 1;
    set_param(BEAM_VOICE | SD_VPARAM_ADSR1, 0x000F);        /* there at once and held: it is louder and softer by its volume */
    set_param(BEAM_VOICE | SD_VPARAM_ADSR2, 0x1FC0);
    set_addr(BEAM_VOICE | SD_VADDR_SSA, BEAM_BASE);
    set_switch(SD_CORE_1 | SD_SWITCH_KON, 4);
}
/* nobody has asked for it for some fields (the flight is over): it stops */
static void beam_service(void) { if (beam.on && ++beam.idle > 20) beam_off(); }

/* the CD input's volume and core 0's master volume, for the XA voices */
static void xa_voice_cd(const s32 vol[2], int mix)
{
    xv.cd_vol[0] = mix ? (s16)(vol[0] & 0x7FFF) : 0;
    xv.cd_vol[1] = mix ? (s16)(vol[1] & 0x7FFF) : 0;
    if (xv.on)
        xa_voice_volumes();
}

static void xa_voice_master(const s16 vol[2], const s16 mode[2])
{
    for (int c = 0; c < 2; c++)
        if (mode[c] <= 0 || mode[c] > 7)
            xv.master[c] = (s16)(vol[c] & 0x3FFF);
    if (xv.on)
        xa_voice_volumes();
}
