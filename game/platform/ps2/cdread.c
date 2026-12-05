/*
 * platform/ps2/cdread.c - big reads straight from the disc, when the game
 * folder is on one (a DVD-R, or OPL's disc emulation: storage_read_only()).
 *
 * The disc's file system driver (cdrom0:, fopen/fread) reads a file a few
 * sectors at a time, each request paying the drive's (or the emulator's)
 * latency: DISC1.BIN's 32-sector reads took 0.6 s in PCSX2, against 1.5 ms
 * from USB or the host, and the game, which streams its music and voices
 * from that file, ran at a fifth of its speed. sceCdRead takes the file's
 * sectors in one command and returns at once; sceCdSync says when they are
 * in. So the large streams (DISC1.BIN, a language's .DLT, the remastered
 * music) are read here: synchronously when the game needs a sector now,
 * and ahead of time otherwise, one command at a time, in the order asked.
 */
#include "ac3/types.h"

#include <kernel.h>
#include <libcdvd.h>
#include <sifrpc.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>

void rt_log(const char *fmt, ...);

#include "platform/ps2/cdread.h"

#define QUEUE 8
static CdJob *queue[QUEUE];
static int queued;
static CdJob *running;
static int ready = -1;

int cdr_init_done(void) { return ready > 0; }

int cdr_init(void)
{
    if (ready >= 0) return ready;
    ready = sceCdInit(SCECdINoD) ? 1 : 0;
    if (!ready) rt_log("cdread: libcdvd unavailable; the disc is read through its file system\n");
    return ready;
}

/* The disc file's first sector and size; name as ISO 9660 ("\\MUSIC\\T01.PCM;1"). */
int cdr_find(const char *name, u32 *lbn, u32 *size)
{
    if (cdr_init() <= 0) return 0;
    while (running || queued) {                 /* (the drive takes one command at a time:
                                                 * a search beside a read just fails) */
        cdr_poll();
        if (running) sceCdSync(0);
    }
    sceCdlFILE f;
    memset(&f, 0, sizeof f);
    if (!sceCdSearchFile(&f, name)) return 0;
    *lbn = f.lsn;
    *size = f.size;
    return 1;
}

/* "MUSIC/t01.pcm" -> "\\MUSIC\\T01.PCM;1" */
void cdr_iso_name(char *out, size_t n, const char *name)
{
    size_t k = 0;
    out[k++] = '\\';
    for (const char *c = name; *c && k + 3 < n; c++)
        out[k++] = *c == '/' ? '\\' : (*c >= 'a' && *c <= 'z') ? (char)(*c - 32) : *c;
    snprintf(out + k, n - k, ";1");
}

static void start_next(void)
{
    if (running || !queued) return;
    CdJob *j = queue[0];
    for (int i = 1; i < queued; i++) queue[i - 1] = queue[i];
    queued--;
    sceCdRMode mode = { 16, SCECdSpinMax, SCECdSecS2048, 0 };
    SifWriteBackDCache(j->buf, (int)(j->sectors * 2048));
    if (!sceCdRead(j->lbn, j->sectors, j->buf, &mode)) {
        j->state = 4;
        return;
    }
    j->state = 2;
    running = j;
}

/* Starts the next command when the drive is free; notes what has finished. */
void cdr_poll(void)
{
    if (running && sceCdSync(1) == 0) {         /* 0: the command is complete */
        CdJob *j = running;
        running = NULL;
        InvalidDCache(j->buf, (u8 *)j->buf + j->sectors * 2048 - 1);
        j->state = sceCdGetError() ? 4 : 3;
    }
    start_next();
}

void cdr_submit(CdJob *j)
{
    if (j->state == 1 || j->state == 2) return;
    if (queued == QUEUE) { j->state = 4; return; }
    j->state = 1;
    queue[queued++] = j;
    cdr_poll();
}

/* Waits for the job (and the ones before it). 1 if its sectors are in. */
int cdr_wait(CdJob *j)
{
    for (;;) {
        cdr_poll();
        if (j->state == 3) return 1;
        if (j->state == 4 || j->state == 0) return 0;
        if (running) sceCdSync(0);
    }
}

int cdr_read(u32 lbn, u32 sectors, void *buf)
{
    static CdJob j;
    j.lbn = lbn; j.sectors = sectors; j.buf = buf; j.state = 0;
    cdr_submit(&j);
    return cdr_wait(&j);
}
