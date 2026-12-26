/* platform/ps2/cdread.c: the disc, read through libcdvd (the game folder on a disc). */
#ifndef AC3_PS2_CDREAD_H
#define AC3_PS2_CDREAD_H
#include "ac3/types.h"
#include <stdio.h>

typedef struct CdJob {
    u32 lbn, sectors;
    void *buf;                      /* 64-byte aligned EE buffer, sectors * 2048 bytes */
    volatile int state;             /* 0 idle, 1 queued, 2 reading, 3 done, 4 failed */
    u32 in;                         /* its sectors that are in (cdread.c's) */
    u8 urgent, tries;               /* the game waits for it; reads of the same part that failed */
} CdJob;

int  cdr_init(void);
int  cdr_init_done(void);
int  cdr_find(const char *name, u32 *lbn, u32 *size);   /* "MUSIC/T01.PCM", in any case */
void cdr_submit(CdJob *j);         /* queued; the drive takes one command at a time */
void cdr_poll(void);
int  cdr_wait(CdJob *j);           /* goes before the others; 1: its sectors are in */
int  cdr_read(u32 lbn, u32 sectors, void *buf);
FILE *cdr_open(const char *name);  /* a file of the disc as a stream for reading, or NULL */
#endif
