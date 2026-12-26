/*
 * runtime/iop/ac3snd.c - the game's sound on the I/O processor.
 *
 * Once a field the EE hands over one packet and goes on without waiting
 * (game/platform/ps2/spu2.c): the SPU2's register changes, the sound data to
 * upload, and it gets back what the chip shows: every voice's envelope, so
 * nobody has to work out on the EE which sounds are still to be heard, and
 * where the streams are.
 *
 * With libsd's own RPC (sdrdrv) each of these was a round trip of 0.1 to 0.3
 * ms the EE stood still for, and the voices' envelopes were followed by a
 * model of the PlayStation's sound chip.
 *
 * What nothing hurries comes here too, one call each: the start, a mission's
 * samples, a new reverb. sdrdrv did that until 26 December 2026, from memory
 * that was not its own: it ends its start with MODULE_REMOVABLE_END, which the
 * module loader in a console's ROM does not know. That takes it for a module
 * that does not want to stay, frees its memory and lets it run on. The next
 * module loaded into that place (the USB drivers, for the player's own files)
 * was then where the next sample was sent: "jump to unaligned address". So
 * _start here says MODULE_RESIDENT_END, and so must any other module.
 */
#include <irx.h>
#include <libsd.h>
#include <loadcore.h>
#include <sifcmd.h>
#include <thbase.h>

#include "ac3snd.h"

IRX_ID("ac3snd", 1, 0);

#define UPLOAD_DMA 1                       /* core 1's channel: core 0's plays the PCM stream */
#define STREAM_DMA 0
#define TRIES      5000                    /* of 100 us: half a second */
#ifndef SD_CORE_1
#define SD_CORE_1  1                       /* the core in a register's number */
#endif

static unsigned char s_packet[SND_PACKET] __attribute__((aligned(64)));
static SndState s_state __attribute__((aligned(64)));
static SifRpcDataQueue_t s_queue;
static SifRpcServerData_t s_server;

/* one block into sound RAM, and wait until it is there (this thread only) */
static int upload(const void *from, unsigned int to, unsigned int bytes)
{
    int tries;
    for (tries = 0; sceSdVoiceTrans(UPLOAD_DMA, SD_TRANS_WRITE | SD_TRANS_MODE_DMA, (u8 *)from, (u32 *)to, bytes) < 0; ++tries) {
        if (tries == TRIES) return -1;
        DelayThread(100);
    }
    for (tries = 0; sceSdVoiceTransStatus(UPLOAD_DMA, 0) != 1; ++tries) {
        if (tries == TRIES) return -1;
        DelayThread(100);
    }
    return 0;
}

static int direct(int function, const SndCall *c)
{
    switch (function) {
    case SND_START: return sceSdInit(0);                                 /* (cold) */
    case SND_BLOCK: return upload((const void *)c->from, c->to, c->bytes);
    case SND_STREAM: return sceSdBlockTrans(STREAM_DMA, SD_TRANS_WRITE | SD_TRANS_LOOP, (u8 *)c->from, c->bytes, 0);
    case SND_EFFECT: {
        sceSdEffectAttr attr;
        attr.core = 0;
        attr.mode = c->mode;
        attr.depth_L = attr.depth_R = 0;
        attr.delay = c->delay;
        attr.feedback = c->feedback;
        return sceSdSetEffectAttr(0, &attr); }
    case SND_QUIET:
        sceSdSetParam(SD_CORE_1 | SD_PARAM_MVOLL, 0);
        sceSdSetParam(SD_CORE_1 | SD_PARAM_MVOLR, 0);
        return sceSdBlockTrans(STREAM_DMA, SD_TRANS_STOP, 0, 0, 0);
    }
    return -1;
}

static void *call(int function, void *data, int size)
{
    static int s_answer[16] __attribute__((aligned(64)));
    const SndHead *head = data;
    unsigned int i;
    (void)size;
    if (function != SND_FIELD) { s_answer[0] = direct(function, data); return s_answer; }
    if (head->batch) sceSdProcBatch((sceSdBatch *)(head + 1), 0, head->batch);
    for (i = 0; i < head->uploads && i < SND_UPLOADS; ++i)
        if (upload((unsigned char *)data + head->upload[i].from, head->upload[i].to, head->upload[i].bytes) < 0) ++s_state.failed;
    for (i = 0; i < 24; ++i) s_state.envelope[i] = sceSdGetParam(SD_VOICE(0, i) | SD_VPARAM_ENVX);
    s_state.ended = sceSdGetSwitch(SD_SWITCH_ENDX);
    s_state.nax = sceSdGetAddr(SD_VOICE(1, 0) | SD_VADDR_NAX);
    s_state.stream = (int)sceSdBlockTransStatus(STREAM_DMA, 0);
    s_state.serial = head->serial;
    return &s_state;
}

static void serve(void *unused)
{
    (void)unused;
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&s_queue, GetThreadId());
    sceSifRegisterRpc(&s_server, SND_SERVER, call, s_packet, 0, 0, &s_queue);
    sceSifRpcLoop(&s_queue);
}

int _start(int argc, char *argv[])
{
    iop_thread_t t;
    int id;
    (void)argc; (void)argv;
    FlushDcache();
    t.attr = TH_C;
    t.option = 0;
    t.thread = serve;
    t.stacksize = 0x1000;
    t.priority = 0x28;
    id = CreateThread(&t);
    if (id <= 0 || StartThread(id, 0) < 0) return MODULE_NO_RESIDENT_END;
    return MODULE_RESIDENT_END;
}
