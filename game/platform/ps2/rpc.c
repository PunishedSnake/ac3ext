/*
 * platform/ps2/rpc.c - an answer of the I/O processor counts once.
 *
 * A call to the I/O processor (SifCallRpc) ends with a message that names the
 * client it was made with. Files, pads and cards each have one client, used
 * for one call after another. Since the sound has a server of its own
 * (runtime/iop/ac3snd.c), two servers answer at a time, and then a message
 * that was already delivered now and then comes a second time, with its data:
 * in PCSX2 once in some 100,000 calls (ROM modules of a real console's BIOS;
 * never seen without the second server). By then the client is waiting for the
 * next call's answer. That call returned before there was one, its real answer
 * found nobody waiting and wrote to address 10h, which stops a console, and
 * four bytes of an old answer landed on a stack that had moved on.
 *
 * So a call that is waited for gets a client and a place for its answer that
 * nobody has used for the last 64 calls, and a packet not used for the last
 * 32. A message for a client without a call is dropped.
 *
 * The linker puts these functions round ps2sdk's own (Makefile.native, --wrap).
 */
#include <kernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <string.h>

unsigned g_rpc_twice;                   /* messages dropped (heartbeat) */

enum { TURNS = 64, ANSWER = 128, NOWAIT = 1, PACKET = 64, TAKEN = 1 };
static struct {
    SifRpcClientData_t client __attribute__((aligned(64)));
    unsigned char answer[ANSWER] __attribute__((aligned(64)));
} s_turn[TURNS];
static unsigned s_next;

static void *uncached(void *p) { return (void *)(((unsigned)p & 0x1FFFFFFFu) | 0x20000000u); }

int __real_sceSifCallRpc(SifRpcClientData_t *client, int function, int mode, void *send, int send_size, void *receive, int receive_size,
                         SifRpcEndFunc_t end, void *end_param);
int __wrap_sceSifCallRpc(SifRpcClientData_t *client, int function, int mode, void *send, int send_size, void *receive, int receive_size,
                         SifRpcEndFunc_t end, void *end_param)
{
    if (mode & NOWAIT) return __real_sceSifCallRpc(client, function, mode, send, send_size, receive, receive_size, end, end_param);
    const int enabled = DIntr();        /* (another thread may call too: disc.c) */
    const unsigned turn = s_next++ % TURNS;
    if (enabled) EIntr();
    SifRpcClientData_t *const c = &s_turn[turn].client;
    /* (never touched through the cache: nothing of it can be written back over an answer) */
    unsigned char *const answer = s_turn[turn].answer;
    const int small = receive_size > 0 && receive_size <= ANSWER;
    *c = *client;
    if (small) {
        if (!(mode & SIF_RPC_M_NOWBDC)) SifWriteBackDCache(receive, receive_size);
        SifWriteBackDCache(answer, ANSWER);
        memcpy(uncached(answer), uncached(receive), (unsigned)receive_size);           /* (a server may leave some of it alone) */
    }
    const int result = __real_sceSifCallRpc(c, function, mode, send, send_size, small ? answer : receive, receive_size, end, end_param);
    if (small && result >= 0) memcpy(uncached(receive), uncached(answer), (unsigned)receive_size);
    *client = *c;
    return result;
}

/* ps2sdk takes the first free packet. Here: the one free the longest. */
void *__wrap__rpc_get_packet(void *rpc)
{
    struct { int id; unsigned packets; int count; } *const table = rpc;
    static unsigned next;
    SifRpcPktHeader_t *found = 0;
    const int enabled = DIntr();
    for (int n = 0; n < table->count && !found; ++n) {
        const unsigned i = next++ % (unsigned)table->count;
        SifRpcPktHeader_t *const p = (SifRpcPktHeader_t *)(table->packets + PACKET * i);
        if (p->rec_id & TAKEN) continue;
        if (!++table->id) table->id = 1;
        p->rec_id = (int)(i << 16 | 4 | TAKEN);
        p->pkt_addr = p;
        p->rpc_id = table->id;
        found = p;
    }
    if (enabled) EIntr();
    return found;
}

static SifCmdHandler_t s_sdk_end;
static void ended(void *message, void *data)     /* (in an interrupt) */
{
    const SifRpcClientData_t *const client = ((const SifRpcRendPkt_t *)message)->cd;
    if (!client || !client->hdr.pkt_addr) { ++g_rpc_twice; return; }
    s_sdk_end(message, data);
}
void __real_sceSifAddCmdHandler(int command, SifCmdHandler_t handler, void *data);
void __wrap_sceSifAddCmdHandler(int command, SifCmdHandler_t handler, void *data)
{
    if ((unsigned)command == (unsigned)SIF_CMD_RPC_END) { s_sdk_end = handler; handler = ended; }
    __real_sceSifAddCmdHandler(command, handler, data);
}
