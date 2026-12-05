/* platform/ps2/cdread.c: big disc reads through libcdvd (the game folder on a disc). */
#ifndef AC3_PS2_CDREAD_H
#define AC3_PS2_CDREAD_H
#include "ac3/types.h"
#include <stddef.h>

typedef struct CdJob {
    u32 lbn, sectors;
    void *buf;                      /* 64-byte aligned EE buffer, sectors * 2048 bytes */
    volatile int state;             /* 0 idle, 1 queued, 2 reading, 3 done, 4 failed */
} CdJob;

int  cdr_init(void);
int  cdr_init_done(void);
int  cdr_find(const char *iso_name, u32 *lbn, u32 *size);
void cdr_iso_name(char *out, size_t n, const char *name);
void cdr_submit(CdJob *j);         /* queued; the drive takes one at a time */
void cdr_poll(void);
int  cdr_wait(CdJob *j);           /* 1: its sectors are in */
int  cdr_read(u32 lbn, u32 sectors, void *buf);
#endif
