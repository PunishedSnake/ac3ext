/* ac3snd.irx and the EE (game/platform/ps2/spu2.c): what one call carries.
 *
 * A call is a packet: this head, the register changes, then the uploads'
 * data, each part on 64 bytes. The answer is what the SPU2 shows after it. */
#ifndef AC3SND_H
#define AC3SND_H

#define SND_SERVER   0x41433353            /* 'AC3S' */
/* the calls: a field's packet, and what nothing hurries (SndCall in, one int
 * back: below 0 it failed) */
enum { SND_FIELD = 1, SND_START, SND_BLOCK, SND_STREAM, SND_EFFECT, SND_QUIET };
#define SND_PACKET   (20 * 1024)           /* bytes at most */
#define SND_UPLOADS  12

typedef struct {
    unsigned int batch;                    /* register changes (sceSdBatch, 8 bytes each), behind the head */
    unsigned int uploads;
    unsigned int serial;                   /* comes back in the answer */
    unsigned int pad;
    struct { unsigned int from, to, bytes, pad; } upload[SND_UPLOADS];   /* offset in the packet, sound RAM address */
    unsigned int fill[12];
} SndHead;                                 /* 256 bytes */

typedef struct {
    unsigned int serial;                   /* the packet this is the state after */
    unsigned int ended;                    /* core 0's ENDX: voices that have reached their sample's end */
    unsigned int nax;                      /* where core 1's voice 0 reads (the XA ring) */
    int stream;                            /* sceSdBlockTransStatus of core 0's channel */
    unsigned int failed;                   /* uploads that did not finish, since the start */
    unsigned int pad[3];
    unsigned short envelope[24];           /* core 0's ENVX: 0, the voice is silent */
    unsigned int fill[12];
} SndState;                                /* 128 bytes */

typedef struct {
    unsigned int from, to, bytes;          /* SND_BLOCK: I/O memory to sound RAM; SND_STREAM: the PCM loop */
    int mode, delay, feedback;             /* SND_EFFECT: core 0's */
    unsigned int fill[10];
} SndCall;                                 /* 64 bytes */

typedef char snd_head_is_256[sizeof(SndHead) == 256 ? 1 : -1];
typedef char snd_call_is_64[sizeof(SndCall) == 64 ? 1 : -1];
typedef char snd_state_is_128[sizeof(SndState) == 128 ? 1 : -1];

#endif
