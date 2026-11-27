/*
 * platform/ps2/spu2.c - the game's 24 voices on the PS2's sound processor.
 *
 * SPU2 is two PS1 SPUs in one chip: the same 4-bit ADPCM sample format, the
 * same ADSR envelope registers, the same volume/sweep registers and reverb
 * modes, 2 MB of sound RAM. So the game's sound maps onto core 0 directly:
 *
 *   PS1 sound RAM byte a        -> SPU2 byte SOUND_BASE + a
 *   PS1 voice v                 -> core 0 voice v
 *   pitch (0x1000 = 44.1 kHz)   -> scaled to SPU2's 48 kHz output rate
 *   libspu reverb mode / depth  -> core 0 effect mode / effect volume
 *   master volume               -> core 0 master volume
 *
 * Core 0's output feeds core 1, where audsrv (runtime/src/audio_out.c)
 * streams the CD audio (XA music and voice) as PCM; core 1 drives the DAC.
 *
 * The IOP side is libsd behind sdrdrv's RPC server (ps2sdk). Register
 * changes made during a field are queued as one sceSdProcBatch and sent in
 * a single RPC at the end of the field (spu2_flush); sample uploads go to an
 * IOP buffer with sceSdTransToIOP and from there to sound RAM with
 * sceSdVoiceTrans.
 *
 * What the game reads back (key status, envelope levels, decoded output)
 * still comes from platform/spu.c's model, so the game behaves the same as
 * on the PS1 regardless of the hardware. One difference is audible in
 * principle: SPU2 steps envelopes at 48 kHz, so attack/decay/release run
 * about 9% faster than on the PS1.
 */
#include "platform/spu.h"

#include <kernel.h>
#include <libsdr.h>
#include <loadfile.h>
#include <iopheap.h>
#include <sifrpc.h>
#include <string.h>

void rt_log(const char *fmt, ...);

extern unsigned char irx_sdrdrv[];
extern unsigned int irx_sdrdrv_size;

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

/* Mixer routing bits (SD_PARAM_MMIX): core input (from core 0) dry and wet,
 * and the core's own voices dry and wet. */
#define MMIX_CORE_INPUT 0x00Fu
#define MMIX_VOICES     0xF00u

static int ready;
static void *iop_buffer;
static u8 upload[UPLOAD_CHUNK] __attribute__((aligned(64)));
static sceSdBatch batch[BATCH_MAX] __attribute__((aligned(64)));
static void *iop_batch;
static int batch_count;
static int effect_mode = -1;

/* ---- batch -------------------------------------------------------------- */

/* sdrdrv's RPC buffer is 64 bytes, so a batch is sent the way libsd takes
 * it on the IOP: copied to IOP memory, then sceSdProcBatch on that copy. */
void spu2_flush(void)
{
    if (!ready || !batch_count)
        return;
    u32 bytes = ((u32)batch_count * sizeof(sceSdBatch) + 63u) & ~63u;
    FlushCache(0);
    sceSdTransToIOP(batch, iop_batch, bytes, 1);
    sceSdRemote(1, rSdProcBatch, iop_batch, 0, batch_count);
    batch_count = 0;
}

static void queue(u16 func, u16 entry, u32 value)
{
    if (batch_count == BATCH_MAX)
        spu2_flush();
    batch[batch_count++] = (sceSdBatch){ .func = func, .entry = entry, .value = value };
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

/* ---- hooks from platform/spu.c ------------------------------------------ */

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

/* Copies changed sound RAM to SPU2, in 64-byte aligned pieces (the model's
 * copy supplies the bytes around the edges). */
void snd_hw_ram_write(u32 addr, u32 size)
{
    if (!ready || !size)
        return;
    spu2_flush();   /* register writes queued before the upload happen first */
    const u8 *ram = spu_ram();
    u32 start = addr & ~63u, end = (addr + size + 63u) & ~63u;
    if (end > 0x80000u)
        end = 0x80000u;
    for (u32 a = start; a < end; a += UPLOAD_CHUNK) {
        u32 n = end - a < UPLOAD_CHUNK ? end - a : UPLOAD_CHUNK;
        memcpy(upload, ram + a, n);
        FlushCache(0);
        sceSdTransToIOP(upload, iop_buffer, n, 1);
        sceSdRemote(1, rSdVoiceTrans, CORE0, SD_TRANS_WRITE | SD_TRANS_MODE_DMA, iop_buffer, sound_address(a), n);
        sceSdRemote(1, rSdVoiceTransStatus, CORE0, 1);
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
}

void snd_hw_master(const s16 vol[2], const s16 mode[2])
{
    if (!ready)
        return;
    set_param(SD_CORE_0 | SD_PARAM_MVOLL, volume_register(vol[0], mode[0]));
    set_param(SD_CORE_0 | SD_PARAM_MVOLR, volume_register(vol[1], mode[1]));
}

void snd_hw_reverb(const struct snd_reverb *rv)
{
    if (!ready)
        return;
    if (rv->mode != effect_mode) {
        /* A new mode: SPU2 has the same presets as libspu; the work area is
         * placed below EFFECT_END and cleared. */
        spu2_flush();
        static union { sceSdEffectAttr attr; u8 rpc[64]; } msg __attribute__((aligned(64)));   /* sent as 64 bytes */
        memset(&msg, 0, sizeof msg);
        msg.attr = (sceSdEffectAttr){ .core = CORE0, .mode = rv->mode | SD_EFFECT_MODE_CLEAR,
                                      .delay = rv->delay, .feedback = rv->feedback };
        sceSdRemote(1, rSdSetEffectAttr, CORE0, &msg.attr);
        effect_mode = rv->mode;
    }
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
    spu2_flush();
    int sounding = 0;
    for (int v = 0; v < 24; v++)
        sounding += sceSdRemote(1, rSdGetParam, SD_VOICE(CORE0, v) | SD_VPARAM_ENVX) != 0;
    u32 ended = (u32)sceSdRemote(1, rSdGetSwitch, SD_CORE_0 | SD_SWITCH_ENDX);
    rt_log("spu2: %d voices sounding, ENDX %06X\n", sounding, (unsigned)ended);
}
#endif

/* ---- start-up ------------------------------------------------------------ */

/* After audio_out_init (audsrv has initialised libsd and set up core 1):
 * loads sdrdrv, then routes core 0's voices into core 1. */
int spu2_init(void)
{
    int ret;
    if (SifExecModuleBuffer(irx_sdrdrv, irx_sdrdrv_size, 0, NULL, &ret) < 0 || ret == 1) {
        rt_log("spu2: could not load sdrdrv; sound effects disabled\n");
        return -1;
    }
    rt_log("spu2: sdrdrv loaded (%d)\n", ret);
    sceSdRemoteInit();
    rt_log("spu2: rpc bound\n");
    iop_buffer = SifAllocIopHeap(UPLOAD_CHUNK);
    iop_batch = SifAllocIopHeap(sizeof batch);
    if (!iop_buffer || !iop_batch) {
        rt_log("spu2: no IOP memory for uploads\n");
        return -1;
    }
    ready = 1;
    int core1_mix = sceSdRemote(1, rSdGetParam, SD_CORE_1 | SD_PARAM_MMIX);
    rt_log("spu2: core 1 mix %x\n", core1_mix);
    set_param(SD_CORE_1 | SD_PARAM_MMIX, (u32)core1_mix | MMIX_CORE_INPUT);
    set_param(SD_CORE_0 | SD_PARAM_MMIX, MMIX_VOICES);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXL, 0xFFFFFF);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXR, 0xFFFFFF);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXEL, 0);
    set_switch(SD_CORE_0 | SD_SWITCH_VMIXER, 0);
    set_switch(SD_CORE_0 | SD_SWITCH_PMON, 0);
    set_switch(SD_CORE_0 | SD_SWITCH_NON, 0);
    set_addr(SD_CORE_0 | SD_ADDR_EEA, EFFECT_END);
    snd_hw_reset();
    spu2_flush();
    rt_log("spu2: 24 voices on core 0, sound RAM at %05X, core 1 mix %03X\n", SOUND_BASE,
           (unsigned)core1_mix | MMIX_CORE_INPUT);
    return 0;
}

/* The ps2sdk libsdr.a this is built against declares its callback server's
 * state (sdr_cb.c: g_libsdr_cb_data) but the archive does not define it.
 * Storage for it, comfortably larger than the struct (a 4 KB thread stack
 * plus RPC server/queue records); AC3ext uses no libsdr callbacks. */
__attribute__((weak, aligned(64))) u8 g_libsdr_cb_data[8192];
