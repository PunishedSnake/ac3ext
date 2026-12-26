/*
 * platform/ps2/cdread.c - everything that is read from the disc, when the game
 * folder is on one (a DVD-R, or OPL's disc emulation: storage_read_only()).
 *
 * The disc's own file system driver (cdrom0:, fopen/fread) is not used, but
 * for the one look at the start that says there is a disc (storage.c):
 * - It reads a file a few sectors at a time, each request paying the drive's
 *   (or the emulator's) latency: DISC1.BIN's 32-sector reads took 0.6 s in
 *   PCSX2, against 1.5 ms from USB or the host. And each fopen() goes back to
 *   the directory first.
 * - It is gone once the USB drivers are loaded beside it for the player's own
 *   files (PHOTO MODE, the Mission Builder: iop_load_usb_beside). iomanX puts
 *   itself in the place of the ROM's ioman, and the next fopen() of a file on
 *   the disc jumped into nowhere on the I/O processor.
 *
 * So the disc's directory is read once, and files are read by their sectors:
 * sceCdRead takes a stretch of them in one command and returns at once;
 * sceCdSync says when they are in. The streams (DISC1.BIN, a language's .DLT,
 * the remastered music) hand in their jobs ahead of time (CdJob); any other
 * file is an ordinary FILE from cdr_open().
 *
 * A job is read in slices, and one that somebody waits for goes before the
 * others at the next slice: what the game needs now does not wait for half a
 * megabyte of music that has seconds to come.
 */
#include "ac3/types.h"

#include <errno.h>
#include <kernel.h>
#include <libcdvd.h>
#include <malloc.h>
#include <sifrpc.h>
#include <string.h>
#include <strings.h>
#include <stdint.h>

void rt_log(const char *fmt, ...);
void iop_delay_ms(unsigned ms);
void spu2_service_stream(void);

#include "platform/ps2/cdread.h"

#define QUEUE 8
#define SLICE 64u                   /* sectors a command: 128 KB, 25 ms of a DVD at 4x */
#define TRIES 4
static CdJob *queue[QUEUE];         /* (a job stays until all of it is in) */
static int queued;
static CdJob *running;              /* the one with a command under way, */
static u32 running_sectors;         /* for so many */
static int ready = -1;

/* ---- the directory ---- */
typedef struct DiscFile { char name[28]; u32 lbn, size; } DiscFile;
static DiscFile *files;
static int file_count;

static u32 le32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

/* one directory's entries, behind `folder`; 0 if it cannot be read */
static int read_folder(u32 lbn, u32 size, const char *folder)
{
    static u8 sector[2048] __attribute__((aligned(64)));
    for (u32 s = 0; s * 2048 < size; ++s) {
        if (!cdr_read(lbn + s, 1, sector)) return 0;
        for (u32 at = 0; at + 33 < 2048 && sector[at]; at += sector[at]) {
            const u8 *const r = sector + at;
            const char *const id = (const char *)r + 33;
            u32 n = 0;
            while (n < r[32] && id[n] != ';') ++n;
            if (r[32] == 1 && (u8)id[0] <= 1) continue;              /* (itself, and the one above) */
            if (!(file_count & 31)) {
                DiscFile *const more = realloc(files, (u32)(file_count + 32) * sizeof *files);
                if (!more) return 0;
                files = more;
            }
            DiscFile *const f = &files[file_count++];
            snprintf(f->name, sizeof f->name, "%s%.*s%s", folder, (int)n, id, r[25] & 2 ? "/" : "");
            f->lbn = le32(r + 2);
            f->size = le32(r + 10);
        }
    }
    return 1;
}

static int read_directory(void)
{
    static u8 sector[2048] __attribute__((aligned(64)));
    if (!cdr_read(16, 1, sector) || memcmp(sector + 1, "CD001", 5)) return 0;
    if (!read_folder(le32(sector + 158), le32(sector + 166), "")) return 0;
    for (int i = 0, top = file_count; i < top; ++i) {                /* (one level: LANG, MUSIC) */
        char folder[28];
        memcpy(folder, files[i].name, sizeof folder);
        if (strchr(folder, '/') && !read_folder(files[i].lbn, files[i].size, folder)) return 0;
    }
    return 1;
}

int cdr_init_done(void) { return ready > 0; }

int cdr_init(void)
{
    if (ready >= 0) return ready;
    ready = 0;
    if (sceCdInit(SCECdINoD)) {
        for (int i = 0; i < 1000 && sceCdDiskReady(1) != SCECdComplete; ++i) iop_delay_ms(10);
        ready = 1;                                                   /* (what cdr_read asks) */
        ready = read_directory();
    }
    rt_log(ready ? "cdread: %d files on the disc\n" : "cdread: libcdvd cannot read the disc (%d); its file system does\n", file_count);
    return ready;
}

/* The disc file's first sector and size. */
int cdr_find(const char *name, u32 *lbn, u32 *size)
{
    if (cdr_init() <= 0) return 0;
    for (int i = 0; i < file_count; ++i)
        if (!strcasecmp(files[i].name, name)) {
            *lbn = files[i].lbn;
            *size = files[i].size;
            return 1;
        }
    return 0;
}

/* ---- the drive ---- */
static void leave(CdJob *j, int state)
{
    int k = 0;
    for (int i = 0; i < queued; ++i) if (queue[i] != j) queue[k++] = queue[i];
    queued = k;
    j->state = state;
}

static void start_next(void)
{
    if (running || !queued) return;
    CdJob *j = queue[0];
    for (int i = 0; i < queued; ++i) if (queue[i]->urgent) { j = queue[i]; break; }
    sceCdRMode mode = { 16, SCECdSpinMax, SCECdSecS2048, 0 };
    const u32 n = j->sectors - j->in < SLICE ? j->sectors - j->in : SLICE;
    u8 *const to = (u8 *)j->buf + j->in * 2048;
    SifWriteBackDCache(to, (int)(n * 2048));
    if (!sceCdRead(j->lbn + j->in, n, to, &mode)) {
        if (++j->tries >= TRIES) leave(j, 4);
        return;
    }
    j->state = 2;
    running = j;
    running_sectors = n;
}

/* Starts the next command when the drive is free; notes what has finished. */
void cdr_poll(void)
{
    if (running && sceCdSync(1) == 0) {         /* 0: the command is complete */
        CdJob *const j = running;
        u8 *const to = (u8 *)j->buf + j->in * 2048;
        running = NULL;
        InvalidDCache(to, to + running_sectors * 2048 - 1);
        if (sceCdGetError()) {
            if (++j->tries >= TRIES) leave(j, 4);
        } else {
            j->tries = 0;
            j->in += running_sectors;
            if (j->in >= j->sectors) leave(j, 3);
        }
    }
    start_next();
}

void cdr_submit(CdJob *j)
{
    if (j->state == 1 || j->state == 2) return;
    if (queued == QUEUE) { j->state = 4; return; }
    j->state = 1;
    j->in = 0;
    j->urgent = j->tries = 0;
    queue[queued++] = j;
    cdr_poll();
}

/* Waits for the job. 1 if its sectors are in. The sound goes on meanwhile. */
int cdr_wait(CdJob *j)
{
    j->urgent = 1;
    for (;;) {
        cdr_poll();
        if (j->state == 3) return 1;
        if (j->state == 4 || j->state == 0) return 0;
        spu2_service_stream();
    }
}

int cdr_read(u32 lbn, u32 sectors, void *buf)
{
    CdJob j = { .lbn = lbn, .sectors = sectors, .buf = buf };
    if (ready <= 0) return 0;
    while (queued == QUEUE) cdr_poll();
    cdr_submit(&j);
    return cdr_wait(&j);
}

/* ---- files ----
 * The stream has no buffer of the C library's: a read of any size comes here
 * whole. What it needs is read at once, up to CDFILE sectors; a short read
 * takes some more, and all of them when it goes on where the last one ended. */
#define CDFILE 64u
typedef struct CdFile {
    u32 lbn, size, at;              /* at: where the reader is */
    u32 from, held;                 /* the bytes in buf */
    u8 *buf;
} CdFile;

static int file_read(void *cookie, char *to, int n)
{
    CdFile *const f = cookie;
    int got = 0;
    if (f->at >= f->size || n <= 0) return 0;
    if ((u32)n > f->size - f->at) n = (int)(f->size - f->at);
    if (!f->buf && !(f->buf = memalign(64, CDFILE * 2048))) { errno = ENOMEM; return -1; }
    while (got < n) {
        if (f->at - f->from >= f->held) {
            const u32 sector = f->at / 2048, left = (f->size + 2047) / 2048 - sector;
            u32 want = (f->at % 2048 + (u32)(n - got) + 2047) / 2048;
            const u32 least = f->held && f->at == f->from + f->held ? CDFILE : 4;
            if (want < least) want = least;
            if (want > CDFILE) want = CDFILE;
            if (want > left) want = left;
            f->held = 0;
            if (!cdr_read(f->lbn + sector, want, f->buf)) { errno = EIO; return got ? got : -1; }
            f->from = sector * 2048;
            f->held = f->size - f->from < want * 2048 ? f->size - f->from : want * 2048;
        }
        const u32 off = f->at - f->from, room = f->held - off, some = (u32)(n - got) < room ? (u32)(n - got) : room;
        memcpy(to + got, f->buf + off, some);
        got += (int)some;
        f->at += some;
    }
    return got;
}
static fpos_t file_seek(void *cookie, fpos_t offset, int whence)
{
    CdFile *const f = cookie;
    const s32 to = (s32)offset + (whence == SEEK_CUR ? (s32)f->at : whence == SEEK_END ? (s32)f->size : 0);
    if (to < 0) { errno = EINVAL; return -1; }
    f->at = (u32)to;
    return to;
}
static int file_close(void *cookie)
{
    free(((CdFile *)cookie)->buf);
    free(cookie);
    return 0;
}

FILE *cdr_open(const char *name)
{
    u32 lbn, size;
    if (!cdr_find(name, &lbn, &size)) return NULL;
    CdFile *const f = calloc(1, sizeof *f);
    if (!f) return NULL;
    f->lbn = lbn;
    f->size = size;
    FILE *const s = funopen(f, file_read, NULL, file_seek, file_close);
    if (!s) { free(f); return NULL; }
    setvbuf(s, NULL, _IONBF, 0);
    return s;
}
