/*
 * platform/ps2/disc.c - the game disc on the PS2: DISC1.BIN in the game
 * folder (mass:/AC3EXT/ on USB, or host: under PCSX2), read through
 * fileXio by the runtime's storage layer.
 *
 * DISC1.BIN is the image tools/prepare_gamefiles.py writes: disc 1 as raw
 * 2352-byte sectors with disc 2's streams appended and ACE.SPH pointing at
 * them, so one image serves the whole game and the disc never changes
 * (disc_both() is 0: the game sees a single disc that holds everything).
 *
 * Languages (tools/resub_build.py): a translation is stored as a sector
 * delta against DISC1.BIN, LANG/<id>.DLT. Its image is a list of runs that
 * cover it in order; a run either takes sectors from DISC1.BIN (where the
 * translation left them alone, wherever they moved) or from the literal
 * sectors in the .DLT itself (what the translation changed, and what lies
 * between two changes: a disc drive should not go to and fro for it):
 *
 *   0   "AC3DLT2\0"
 *   8   u32 sectors in the translated image
 *   12  u32 runs, u32 literal sectors, u32 places
 *   24  runs: u32 first lba, u32 count, u32 source (bit 31: literal index,
 *       else the DISC1.BIN lba of the run's first sector), s32 address
 *       difference: a DISC1.BIN sector's header (BCD minute, second, frame)
 *       is moved by that many frames, so the sector reads exactly as on the
 *       translated disc
 *   ..  literal sectors, 2352 bytes each
 *   ..  places: u32 first lba, u32 count, u32 DISC1.BIN lba: literal sectors
 *       that are DISC1.BIN's too, carried along with what is around them
 *
 * disc_base_lba() gives the DISC1.BIN sector behind a translated one, so the
 * remastered music map (made against DISC1.BIN) works for every language.
 */
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#include "ac3/emotion_pool.h"
#endif

#include "platform/disc.h"
#include "platform/ps2/cdread.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <malloc.h>
#include <kernel.h>
#include <unistd.h>

FILE *storage_open_mode(const char *name, const char *mode);   /* runtime/src/storage.c */

#define RAW_SECTOR   2352u
#define SYNC_BYTES   12u
#define READ_AHEAD   32u      /* sectors fetched per fread: streams read sequentially */

#define DELTA_LITERAL 0x80000000u
#define DELTA_HEADER  24u

typedef struct { u32 lba, count, source; s32 msf_delta; } DeltaRun;
typedef struct { u32 lba, count, base; } DeltaPlace;

static FILE *image;                 /* DISC1.BIN */
static int s_both = -1;             /* disc_both(), once known */
static u32 image_sectors;           /* of the disc the game sees */
static FILE *delta;                 /* the language's .DLT, or NULL */
static DeltaRun *runs;
static u32 run_count, literal_base; /* file offset of the literal sectors */
static DeltaPlace places[32];
static u32 place_count;
static u8 cache_bank[2][READ_AHEAD * RAW_SECTOR] __attribute__((aligned(64)));
static u8 *cache = cache_bank[0];
void spu2_service_stream(void);
static u32 cache_lba = 0xFFFFFFFFu, cache_count;
static FILE *last_read_file;
static long last_read_end = -1;

static const DeltaRun *run_of(u32 lba)
{
    u32 lo = 0, hi = run_count;
    while (hi - lo > 1) {
        const u32 mid = (lo + hi) / 2;
        if (runs[mid].lba <= lba) lo = mid; else hi = mid;
    }
    return run_count && lba - runs[lo].lba < runs[lo].count ? &runs[lo] : NULL;
}

/* Where sector lba of the game's disc comes from: file, sector index in it
 * (DISC1.BIN or the literal area) and how many follow contiguously. */
static FILE *source_of(u32 lba, long *offset, u32 *contiguous, s32 *msf_delta)
{
    *msf_delta = 0;
    if (!delta) {
        *offset = (long)lba * RAW_SECTOR;
        *contiguous = image_sectors - lba;
        return image;
    }
    const DeltaRun *r = run_of(lba);
    if (!r) return NULL;
    const u32 k = lba - r->lba;
    *contiguous = r->count - k;
    if (r->source & DELTA_LITERAL) {
        *offset = (long)literal_base + (long)((r->source & ~DELTA_LITERAL) + k) * RAW_SECTOR;
        return delta;
    }
    *offset = (long)(r->source + k) * RAW_SECTOR;
    *msf_delta = r->msf_delta;
    return image;
}

static u8 to_bcd(u32 v) { return (u8)((v / 10) << 4 | v % 10); }
static u32 from_bcd(u8 v) { return (u32)(v >> 4) * 10 + (v & 15); }

/* Moves a sector header's address by d frames. */
static void move_header(u8 *sector, s32 d)
{
    u8 *h = sector + SYNC_BYTES;
    const u32 t = (u32)((s32)((from_bcd(h[0]) * 60 + from_bcd(h[1])) * 75 + from_bcd(h[2])) + d);
    h[0] = to_bcd(t / 4500);
    h[1] = to_bcd(t / 75 % 60);
    h[2] = to_bcd(t % 75);
}

/* One outstanding physical request. Worker owns its descriptor and bank
 * until it signals completion. The game thread never waits for speculative
 * work to complete; if a read is late it uses the usual demand path. fileXio
 * may still serialize the two physical reads on the IOP. */
#define AHEAD_TRIGGER 8u
#define AHEAD_MAX 16u
static struct {
    int fd, busy, ready, ok;
    long offset;
    u32 lba, count, ticks;
    s32 msf_delta;
    u8 *data;
} ahead;
static int ahead_thread = -1, ahead_request = -1, ahead_done = -1;
static int ahead_base_fd = -1, ahead_delta_fd = -1;
static u32 ahead_last_request = ~(u32)0, ahead_last_lba = ~(u32)0;
static u8 ahead_stack[16384] __attribute__((aligned(64)));

static void ahead_worker(void *arg)
{
    (void)arg;
    for (;;) {
        if (WaitSema(ahead_request) < 0) { ExitThread(); return; }
        __asm__ volatile("sync.l" ::: "memory");
        const u32 started = prof_now();
        const size_t bytes = (size_t)ahead.count * RAW_SECTOR;
        const int seek = lseek(ahead.fd, ahead.offset, SEEK_SET) == ahead.offset;
        const ssize_t got = seek ? read(ahead.fd, ahead.data, bytes) : -1;
        ahead.ok = got >= 0 && (size_t)got == bytes;
        if (ahead.ok && ahead.msf_delta)
            for (u32 i = 0; i < ahead.count; i++)
                move_header(ahead.data + i * RAW_SECTOR, ahead.msf_delta);
        ahead.ticks = prof_now() - started;
        __asm__ volatile("sync.l" ::: "memory");
        SignalSema(ahead_done);
    }
}

/* Called only during disc setup or rebinding, never during playback. */
static void ahead_close(void)
{
    if (ahead_thread >= 0) {
        if (ahead.busy) WaitSema(ahead_done);
        TerminateThread(ahead_thread);
        DeleteThread(ahead_thread);
        ahead_thread = -1;
    }
    if (ahead_request >= 0) { DeleteSema(ahead_request); ahead_request = -1; }
    if (ahead_done >= 0) { DeleteSema(ahead_done); ahead_done = -1; }
    if (ahead_base_fd >= 0) { close(ahead_base_fd); ahead_base_fd = -1; }
    if (ahead_delta_fd >= 0) { close(ahead_delta_fd); ahead_delta_fd = -1; }
    ahead.busy = ahead.ready = 0;
    ahead_last_request = ahead_last_lba = ~(u32)0;
    cache = cache_bank[0];
    ahead.data = cache_bank[1];
}

static void ahead_open(const char *delta_path)
{
    /* Opt-in on USB (DISCFAST.CFG); a disc reads with libcdvd (cd_fetch). */
    FILE *marker = storage_open_mode("DISCFAST.CFG", "rb");
    if (!marker) return;
    fclose(marker);
    extern int storage_open_prefetch_fd(const char *);
    extern void rt_log(const char *, ...);
    ahead_base_fd = storage_open_prefetch_fd("DISC1.BIN");
    if (ahead_base_fd < 0) return; /* No experiment on CD, PCSX2 host or non-USB filesystems. */
    if (delta_path) ahead_delta_fd = storage_open_prefetch_fd(delta_path);

    ee_thread_status_t caller;
    if (ReferThreadStatus(TH_SELF, &caller) < 0) goto failed;
    ee_sema_t sema = { .init_count = 0, .max_count = 1 };
    ahead_request = CreateSema(&sema);
    ahead_done = CreateSema(&sema);
    if (ahead_request < 0 || ahead_done < 0) goto failed;
    ee_thread_t worker = {
        .func = ahead_worker, .stack = ahead_stack, .stack_size = sizeof ahead_stack,
        .gp_reg = &_gp, .initial_priority = caller.current_priority > 1 ? caller.current_priority - 1 : 1,
    };
    int id = CreateThread(&worker);
    if (id < 0) goto failed;
    if (StartThread(id, NULL) < 0) { DeleteThread(id); goto failed; }
    ahead_thread = id;
    rt_log("disc: experimental USB read-ahead enabled\n");
    return;
failed:
    ahead_close();
    rt_log("disc: read-ahead unavailable; using demand reads\n");
}

static void ahead_poll(void)
{
    if (!ahead.busy || PollSema(ahead_done) < 0) return;
    __asm__ volatile("sync.l" ::: "memory");
    ahead.busy = 0;
    ahead.ready = ahead.ok;
    hw_max(&hw_stats.prefetch_max, ahead.ticks);
    if (!ahead.ok) hw_stats.prefetch_errors++;
}

static int ahead_take(u32 lba)
{
    ahead_poll();
    if (ahead.ready && lba - ahead.lba < ahead.count) {
        u8 *old = cache;
        cache = ahead.data;
        ahead.data = old;
        cache_lba = ahead.lba;
        cache_count = ahead.count;
        ahead.ready = 0;
        hw_stats.prefetch_hits++;
        return 1;
    }
    if (ahead.busy && lba - ahead.lba < ahead.count) hw_stats.prefetch_late++;
    return 0;
}

static int ahead_next_window(u32 lba, u32 previous, u32 start, u32 count,
                             u32 limit, u32 *next)
{
    if (!count || !lba || lba - 1 != previous || lba - start >= count ||
        count - (lba - start) > AHEAD_TRIGGER ||
        start >= limit || count >= limit - start)
        return 0;
    *next = start + count;
    return 1;
}

static void ahead_after_read(u32 lba)
{
    if (ahead_thread < 0) return;
    const u32 previous = ahead_last_lba;
    ahead_last_lba = lba;
    u32 next;
    if (!ahead_next_window(lba, previous, cache_lba, cache_count, image_sectors, &next) ||
        next == ahead_last_request)
        return;
    ahead_poll();
    if (ahead.busy || (ahead.ready && ahead.lba == next)) return;

    long offset;
    u32 count;
    s32 shift;
    FILE *source = source_of(next, &offset, &count, &shift);
    const int fd = source == image ? ahead_base_fd : source && source == delta ? ahead_delta_fd : -1;
    if (fd < 0 || !count || offset < 0) return;
    ahead.fd = fd;
    ahead.offset = offset;
    ahead.count = count < AHEAD_MAX ? count : AHEAD_MAX;
    ahead.lba = next;
    ahead.msf_delta = shift;
    ahead.ready = 0;
    ahead.busy = 1;
    __asm__ volatile("sync.l" ::: "memory");
    if (SignalSema(ahead_request) < 0) {
        ahead.busy = 0;
        hw_stats.prefetch_errors++;
        return;
    }
    ahead_last_request = next;
    hw_stats.prefetch_queued++;
}

/* ---- on a disc: libcdvd (platform/ps2/cdread.c) ----
 * DISC1.BIN's (and the .DLT's) sectors come from sceCdRead: the 2048-byte
 * disc sectors under the wanted raw sectors into a bounce buffer, then into
 * the cache. The window after each one is read ahead while the game works;
 * the next miss there waits only for what is left of that read. */
static int cd_mode;
static u32 cd_image_lbn, cd_delta_lbn;
/* Windows of raw sectors kept from the disc: the game reads two or three
 * places in turn (its music, a voice, data), so one window (the old cache)
 * was read again at every switch, a seek each time. */
#define CD_WINDOW 96u             /* raw sectors a command: 0.64 s of the game's 2x stream (48 left
                                   * a slow drive too little time for the next one: movies lagged) */
#define CD_SLOTS 6
#define CD_BOUNCE ((CD_WINDOW * RAW_SECTOR + 2047u) / 2048u + 1u)
static u8 cd_bounce[CD_SLOTS][CD_BOUNCE * 2048] __attribute__((aligned(64)));
static struct { u32 lba, count; long offset; s32 msf; u32 used; int valid; } cd_slot[CD_SLOTS];
static u32 cd_clock;
#define CD_STREAMS (CD_SLOTS / 2)
static struct { CdJob job; int slot; } cda[CD_STREAMS];   /* each stream's read ahead */

/* The game reads several places in turn: its music, a voice, sound data,
 * each a short stream of its own, returned to every second or two (with
 * one cache window, each switch was a seek and a read). So the slots are
 * three streams of two windows each, the one being read and the next one,
 * read ahead; a read that continues no stream takes the least recently
 * used stream's slots. */
static u32 cd_stream_used[CD_STREAMS], cd_stream_end[CD_STREAMS];
static int cd_busy(int i) { return cda[i >> 1].job.state && cda[i >> 1].slot == i; }

/* slot i is to hold the window from lba: its disc command */
static int cd_prepare(int i, u32 lba, CdJob *j)
{
    long offset; u32 n; s32 msf;
    FILE *f = source_of(lba, &offset, &n, &msf);
    if (!f || !n) return 0;
    /* raw_read also has a fast alias into the last demand window. */
    if (cd_slot[i].valid && cache == cd_bounce[i] + cd_slot[i].offset % 2048)
        cache_count = 0;
    cd_slot[i].valid = 0;
    cd_slot[i].lba = lba;
    cd_slot[i].count = n < CD_WINDOW ? n : CD_WINDOW;
    cd_slot[i].offset = offset;
    cd_slot[i].msf = msf;
    const u32 first = (u32)(offset / 2048), last = (u32)((offset + (long)cd_slot[i].count * RAW_SECTOR + 2047) / 2048);
    j->lbn = (f == image ? cd_image_lbn : cd_delta_lbn) + first;
    j->sectors = last - first;
    j->buf = cd_bounce[i];
    j->state = 0;
    return 1;
}

static void cd_settle(int i)
{
    cd_slot[i].valid = 1;
    u8 *data = cd_bounce[i] + cd_slot[i].offset % 2048;
    for (u32 k = 0; cd_slot[i].msf && k < cd_slot[i].count; k++)
        move_header(data + k * RAW_SECTOR, cd_slot[i].msf);
}

/* the window after slot from's, into the other slot of its stream */
static void cd_ahead(int from)
{
    const int p = from >> 1, v = from ^ 1;
    const u32 next = cd_slot[from].lba + cd_slot[from].count;
    if (cda[p].job.state || next >= image_sectors) return;
    for (int i = 0; i < CD_SLOTS; i++)
        if ((cd_slot[i].valid || cd_busy(i)) && next - cd_slot[i].lba < cd_slot[i].count) return;   /* (already here) */
    if (!cd_prepare(v, next, &cda[p].job)) return;
    cda[p].slot = v;
    cdr_submit(&cda[p].job);
    hw_stats.prefetch_queued++;
}

/* finished reads ahead become kept windows */
static void cd_collect(void)
{
    cdr_poll();
    for (int p = 0; p < CD_STREAMS; p++) {
        if (cda[p].job.state == 3) { cd_settle(cda[p].slot); cda[p].job.state = 0; hw_stats.prefetch_hits++; }
        else if (cda[p].job.state == 4) {
            cda[p].job.state = 0;
            hw_stats.prefetch_errors++;
        }
    }
}

/* the window holding lba into the cache: kept, read ahead, or read now */
static int cd_fetch(u32 lba)
{
    int s = -1;
    cd_collect();
    for (int i = 0; i < CD_SLOTS; i++)
        if (cd_slot[i].valid && lba - cd_slot[i].lba < cd_slot[i].count) s = i;
    for (int p = 0; s < 0 && p < CD_STREAMS; p++)
        if (cda[p].job.state && lba - cd_slot[cda[p].slot].lba < cd_slot[cda[p].slot].count) {
            hw_stats.prefetch_late++;
            const int ok = cdr_wait(&cda[p].job);
            cda[p].job.state = 0;
            if (!ok) { hw_stats.prefetch_errors++; return 0; }
            s = cda[p].slot;
            cd_settle(s);
        }
    if (s < 0) {
        int p = -1;                                   /* the stream it continues, or the oldest */
        for (int q = 0; q < CD_STREAMS && p < 0; q++) if (cd_stream_end[q] == lba) p = q;
        if (p < 0) { p = 0; for (int q = 1; q < CD_STREAMS; q++) if (cd_stream_used[q] < cd_stream_used[p]) p = q; }
        if (cda[p].job.state) {
            const int ok = cdr_wait(&cda[p].job);
            cda[p].job.state = 0;
            if (ok) cd_settle(cda[p].slot);
            else hw_stats.prefetch_errors++;
        }
        s = 2 * p + (cd_slot[2 * p].used > cd_slot[2 * p + 1].used);   /* (its older slot) */
        CdJob j;
        if (s < 0 || !cd_prepare(s, lba, &j)) return 0;
        cdr_submit(&j);
        if (!cdr_wait(&j)) return 0;
        cd_settle(s);
    }
    cd_slot[s].used = cd_stream_used[s >> 1] = ++cd_clock;
    cache = cd_bounce[s] + cd_slot[s].offset % 2048;
    cache_lba = cd_slot[s].lba;
    cache_count = cd_slot[s].count;
    cd_stream_end[s >> 1] = cache_lba + cache_count;
    cd_ahead(s);                  /* (the next window too: jumps are mostly short streams) */
    return 1;
}

/* ---- the shelf ----
 * The menus share their picture memory, so the game reads the same packs again
 * at every way back into them: the office after each mission, a page after the
 * one before it. A record (disc_shelf) is kept as it goes by, the oldest make
 * room, and the next time neither the drive nor a stream has to move for it.
 * The game's own reading goes on as ever, from a drive that has it ready. */
#define SHELF_RECORDS 16
#define SHELF_BYTES   0x280000u          /* of the 10 MB that are free in the menus and 7 in flight (docs/PS2_FIT.md) */
#define SHELF_LEAVES  0x300000u          /* and only while there is so much left in one piece */
static struct { u32 lba, count, have, used; u8 *raw; } shelf[SHELF_RECORDS];
static u32 shelf_bytes, shelf_clock;
#ifdef AC3_EMOTION_POOL_H
static EpHandle shelf_handle[SHELF_RECORDS];
#endif
static int shelf_last;                   /* where the last sector was found */

static void shelf_drop(int i)
{
    if (!shelf[i].raw) return;
    /* (raw_read hands out places in it: only for the sector being read) */
#ifdef AC3_EMOTION_POOL_H
    if (shelf_handle[i]) ep_release(&shelf_handle[i]);
    else
#endif
        free(shelf[i].raw);
    shelf_bytes -= shelf[i].count * RAW_SECTOR;
    memset(&shelf[i], 0, sizeof shelf[i]);
}
/* Only called between game steps, after the last raw_read consumer.
 * Never tear down a record while its sectors are still arriving. */
uint32_t disc_trim_record(void)
{
    int old = -1;
    for (int i = 0; i < SHELF_RECORDS; ++i)
        if (shelf[i].raw && shelf[i].have == shelf[i].count &&
            (old < 0 || shelf_clock - shelf[i].used > shelf_clock - shelf[old].used)) old = i;
    if (old < 0) return 0;
    const u32 n = shelf[old].count * RAW_SECTOR;
    shelf_drop(old);
    return n;
}
static int shelf_oldest(void)
{
    int old = -1;
    for (int i = 0; i < SHELF_RECORDS; i++) if (shelf[i].raw && (old < 0 || shelf[i].used < shelf[old].used)) old = i;
    return old;
}
void disc_shelf_room(u32 bytes)
{
    for (int i; (i = shelf_oldest()) >= 0; shelf_drop(i)) {
        void *volatile p = bytes == ~0u ? NULL : malloc(bytes);          /* (volatile: a block that is only freed again is left out) */
        free(p);
        if (p) return;
    }
}
void disc_shelf(u32 lba, u32 sectors)
{
    if (!sectors || sectors > SHELF_BYTES / 2 / RAW_SECTOR) return;
    const u32 bytes = sectors * RAW_SECTOR;
    for (int i = 0; i < SHELF_RECORDS; i++) if (shelf[i].raw && shelf[i].lba == lba && shelf[i].count == sectors) {
        shelf[i].used = ++shelf_clock;
        hw_stats.shelf_hits += shelf[i].have == sectors;
        return;
    }
    int at = 0;
#ifdef AC3_EMOTION_POOL_H
    /* Shrinking a soft limit stops new admissions. Do not evict an
     * entire menu on one request. Existing hits above still work. */
    if ((ep_mode & EP_POOL) && ep_stats.pressure && shelf_bytes + bytes > ep_shelf_limit(SHELF_BYTES)) {
        ++ep_stats.refused;
        return;
    }
#endif
    while (at < SHELF_RECORDS && shelf[at].raw) at++;
    while (at == SHELF_RECORDS || shelf_bytes + bytes > SHELF_BYTES) { at = shelf_oldest(); shelf_drop(at); }
    u8 *const raw =
#ifdef AC3_EMOTION_POOL_H
        ep_mode & EP_POOL ? ep_open(&shelf_handle[at], EP_SHELF, bytes) :
#endif
        malloc(bytes);
    void *volatile rest = raw ? malloc(SHELF_LEAVES) : NULL;
    free(rest);
    if (!rest) {
#ifdef AC3_EMOTION_POOL_H
        if (shelf_handle[at]) ep_release(&shelf_handle[at]);
        else
#endif
            free(raw);
        return;
    }
    shelf[at].lba = lba; shelf[at].count = sectors; shelf[at].have = 0; shelf[at].raw = raw; shelf[at].used = ++shelf_clock;
    shelf_bytes += bytes;
}
static const u8 *shelf_has(u32 lba)
{
    if (lba - shelf[shelf_last].lba < shelf[shelf_last].have) return shelf[shelf_last].raw + (lba - shelf[shelf_last].lba) * RAW_SECTOR;
    for (int i = 0; i < SHELF_RECORDS; i++) if (lba - shelf[i].lba < shelf[i].have) {
        shelf_last = i;
        return shelf[i].raw + (lba - shelf[i].lba) * RAW_SECTOR;
    }
    return NULL;
}
/* a sector has been read: is it the next one of a record that is wanted? */
static void shelf_keep(u32 lba, const u8 *raw)
{
    for (int i = 0; i < SHELF_RECORDS; i++) if (shelf[i].raw && shelf[i].have < shelf[i].count && lba == shelf[i].lba + shelf[i].have) {
        memcpy(shelf[i].raw + shelf[i].have++ * RAW_SECTOR, raw, RAW_SECTOR);
        return;
    }
}

/* Is sector lba at hand? A disc's streams (the music, voices, movies, which
 * the drive delivers at its own pace, platform/cd.c) ask before each
 * sector: when it is not, its read starts in the background and the drive
 * waits, as the PS1's would through a seek, instead of the whole game. */
int disc_sector_ready(u32 lba)
{
    if (!cd_mode || lba - cache_lba < cache_count || shelf_has(lba)) return 1;
    cd_collect();
    for (int i = 0; i < CD_SLOTS; i++)
        if (cd_slot[i].valid && lba - cd_slot[i].lba < cd_slot[i].count) return 1;
    for (int q = 0; q < CD_STREAMS; q++)
        if (cda[q].job.state && lba - cd_slot[cda[q].slot].lba < cd_slot[cda[q].slot].count) return 0;   /* (on its way) */
    int p = -1;
    for (int q = 0; q < CD_STREAMS && p < 0; q++) if (cd_stream_end[q] == lba) p = q;
    if (p < 0) { p = 0; for (int q = 1; q < CD_STREAMS; q++) if (cd_stream_used[q] < cd_stream_used[p]) p = q; }
    if (cda[p].job.state) return 0;                   /* (its stream's slot is busy: next time) */
    const int v = 2 * p + (cd_slot[2 * p].used > cd_slot[2 * p + 1].used);
    if (!cd_prepare(v, lba, &cda[p].job)) return 1;   /* (not on the disc: let the read fail as before) */
    cda[p].slot = v;
    cd_stream_used[p] = ++cd_clock;
    cdr_submit(&cda[p].job);
    hw_stats.prefetch_queued++;
    return 0;
}

void disc_service(void) { if (cd_mode || cdr_init_done()) cdr_poll(); }

static int raw_read(u32 lba, const u8 **sector)
{
    if (!image || lba >= image_sectors)
        return 0;
    if ((*sector = shelf_has(lba)) != NULL) return 1;
    if (cd_mode && lba - cache_lba >= cache_count) {
        uint32_t started = prof_now();
        hw_stats.disc_misses++;
        spu2_service_stream();
        const int ok = cd_fetch(lba);
        if (!ok) { cache_lba = 0xFFFFFFFFu; cache_count = 0; }
        spu2_service_stream();
        hw_max(&hw_stats.disc_max, prof_now() - started);
        if (!ok) { hw_stats.disc_errors++; return 0; }
    } else if (lba - cache_lba >= cache_count && !ahead_take(lba)) {
        /* Invalidate first: a failed seek or read must not leave a cache
         * that claims to hold the requested sectors. */
        cache_lba = 0xFFFFFFFFu;
        cache_count = 0;
        uint32_t started = prof_now();
        hw_stats.disc_misses++;
        long offset;
        u32 n;
        s32 msf_delta;
        FILE *f = source_of(lba, &offset, &n, &msf_delta);
        spu2_service_stream();
        const int seek = f != last_read_file || offset != last_read_end;
        last_read_file = NULL;
        last_read_end = -1;
        if (!f || (seek && fseek(f, offset, SEEK_SET) != 0)) { hw_stats.disc_errors++; return 0; }
        const u32 wanted = n < READ_AHEAD ? n : READ_AHEAD;
        u32 got = (u32)fread(cache, RAW_SECTOR, wanted, f);
        spu2_service_stream();
        hw_max(&hw_stats.disc_max, prof_now() - started);
        if (!got) { hw_stats.disc_errors++; return 0; }
        /* Only a complete read guarantees the next physical file offset. */
        if (got == wanted) {
            last_read_file = f;
            last_read_end = offset + (long)got * RAW_SECTOR;
        }
        for (u32 i = 0; msf_delta && i < got; i++)
            move_header(cache + i * RAW_SECTOR, msf_delta);
        cache_count = got;
        cache_lba = lba;
    }
    *sector = cache + (lba - cache_lba) * RAW_SECTOR;
    shelf_keep(lba, *sector);
    return 1;
}

static u32 rd32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

/* LANG/<id>.DLT on top of DISC1.BIN; 0 if missing or malformed (then the
 * caller falls back to DISC1.BIN as it is). */
static int open_delta(const char *path)
{
    FILE *f = storage_open_mode(path, "rb");
    u8 head[DELTA_HEADER];
    if (!f) return 0;
    if (fread(head, 1, DELTA_HEADER, f) != DELTA_HEADER || memcmp(head, "AC3DLT2", 8) != 0) {
        fclose(f);
        return 0;
    }
    const u32 sectors = rd32(head + 8), count = rd32(head + 12);
    if (!count || !sectors || fseek(f, 0, SEEK_END)) { fclose(f); return 0; }
    const long end = ftell(f);
    if (end < (long)DELTA_HEADER || count > ((u32)end - DELTA_HEADER) / sizeof(DeltaRun) ||
        fseek(f, DELTA_HEADER, SEEK_SET)) { fclose(f); return 0; }
    DeltaRun *r = count ? malloc(count * sizeof *r) : NULL;
    if (!r || fread(r, sizeof *r, count, f) != count) {   /* (little endian, as the file) */
        free(r);
        fclose(f);
        return 0;
    }
    const u32 literals = ((u32)end - DELTA_HEADER - count * sizeof *r) / RAW_SECTOR;
    if (literals != rd32(head + 16)) { free(r); fclose(f); return 0; }
    u32 next = 0;
    for (u32 i = 0; i < count; ++i) {
        const u32 src = r[i].source & ~DELTA_LITERAL;
        const u32 limit = (r[i].source & DELTA_LITERAL) ? literals : image_sectors;
        if (!r[i].count || r[i].lba != next || r[i].count > sectors - next ||
            src > limit || r[i].count > limit - src) { free(r); fclose(f); return 0; }
        next += r[i].count;
    }
    if (next != sectors) { free(r); fclose(f); return 0; }
    const u32 more = rd32(head + 20);
    place_count = 0;
    if (more && more <= sizeof places / sizeof places[0] && !fseek(f, (long)(DELTA_HEADER + count * sizeof *r + (size_t)literals * RAW_SECTOR), SEEK_SET) &&
        fread(places, sizeof places[0], more, f) == more) place_count = more;
    delta = f;
    runs = r;
    run_count = count;
    literal_base = DELTA_HEADER + count * (u32)sizeof *r;
    image_sectors = sectors;
    return 1;
}

/* Opens the game's disc: DISC1.BIN, seen through the language's delta when
 * one is given. The game cannot start without it. */
static char delta_name[48];                             /* (for a second handle: disc_fetch) */
int disc_open_language(const char *delta_path)
{
    disc_shelf_room(~0u);               /* (the same places hold other words now) */
    snprintf(delta_name, sizeof delta_name, "%s", delta_path ? delta_path : "");
    s_both = -1;
    ahead_close();
    if (delta) fclose(delta);
    if (image) fclose(image);
    free(runs);
    delta = image = NULL;
    runs = NULL;
    run_count = literal_base = image_sectors = 0;
    last_read_file = NULL;
    last_read_end = -1;
    cache_count = 0;
    image = storage_open_mode("DISC1.BIN", "rb");
    if (!image)
        return 0;
    if (fseek(image, 0, SEEK_END)) return 0;
    const long bytes = ftell(image);
    if (bytes < 17L * (long)RAW_SECTOR || bytes % (long)RAW_SECTOR) return 0;
    image_sectors = (u32)(bytes / (long)RAW_SECTOR);
    if (delta_path && !open_delta(delta_path))
        return 0;
    if (image_sectors <= 16) return 0;
    {   /* on a disc: libcdvd for the big reads */
        extern int storage_read_only(void);
        extern void rt_log(const char *, ...);
        u32 size;
        cd_mode = 0;
        for (int p = 0; p < CD_STREAMS; p++) { if (cda[p].job.state == 1 || cda[p].job.state == 2) cdr_wait(&cda[p].job); cda[p].job.state = 0; cd_stream_end[p] = ~0u; }
        for (int i = 0; i < CD_SLOTS; i++) cd_slot[i].valid = 0;
        if (storage_read_only() && cdr_find("DISC1.BIN", &cd_image_lbn, &size)) {
            cd_mode = 1;
            if (delta_path && !cdr_find(delta_path, &cd_delta_lbn, &size)) cd_mode = 0;
            rt_log("disc: %s\n", cd_mode ? "read with libcdvd (whole commands, read ahead)" : "the language file is not on the disc's file system: read through it");
        }
    }
    if (!cd_mode) ahead_open(delta_path);
    return 1;
}

int disc_open(void) { return disc_open_language(NULL); }

/* The DISC1.BIN sector the game's sector lba is (or lba when it is not one). */
u32 disc_base_lba(u32 lba)
{
    if (!delta) return lba;
    const DeltaRun *r = run_of(lba);
    if (r && !(r->source & DELTA_LITERAL)) return r->source + (lba - r->lba);
    for (u32 i = 0; i < place_count; ++i) if (lba - places[i].lba < places[i].count) return places[i].base + (lba - places[i].lba);
    return 0xFFFFFFFFu;
}

int disc_present(void) { return image != 0; }
u32 disc_sector_count(void) { return image_sectors; }

int disc_read(u32 lba, u8 out[DISC_WHOLE_SECTOR])
{
    const u8 *raw;
    if (!raw_read(lba, &raw))
        return 0;
    memcpy(out, raw + SYNC_BYTES, DISC_WHOLE_SECTOR);
    ahead_after_read(lba);
    return 1;
}

static u32 le32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

/* ISO 9660: the primary volume descriptor (sector 16) holds the root
 * directory record at byte 156; directory records are [length, ext. attr,
 * LBA (LE, BE), size (LE, BE), date, flags, ..., name length at 32, name]. */
int disc_find(const char *name, u32 *lba, u32 *size)
{
    const u8 *raw;
    if (!raw_read(16, &raw))
        return 0;
    const u8 *root = raw + SYNC_BYTES + 12 + 156;   /* + Mode 2 header + subheader */
    u32 dir_lba = le32(root + 2), dir_size = le32(root + 10);
    size_t want = strlen(name);
    for (u32 s = 0; s * DISC_USER_SECTOR < dir_size; s++) {
        if (!raw_read(dir_lba + s, &raw))
            return 0;
        const u8 *data = raw + SYNC_BYTES + 12;
        for (u32 off = 0; off < DISC_USER_SECTOR;) {
            const u8 *rec = data + off;
            if (rec[0] == 0)
                break;   /* records never cross sectors: rest is padding */
            u32 len = rec[32];
            const char *id = (const char *)rec + 33;
            u32 id_len = len;
            for (u32 i = 0; i < len; i++)
                if (id[i] == ';') {
                    id_len = i;
                    break;
                }
            if (id_len == want && strncasecmp(id, name, want) == 0) {
                *lba = le32(rec + 2);
                *size = le32(rec + 10);
                return 1;
            }
            off += rec[0];
        }
    }
    return 0;
}

/* One image holds both discs' data: nothing to follow. */
void disc_note_read(u32 lba) { (void)lba; }
void disc_follow(u32 number) { (void)number; }

/* The booted disc (1) when the image is the joined one (every disc-2
 * stream in ACE.SPH flagged "on this disc", tools/ac3lib/merge.py), else 0.
 * The briefing then takes the mission's own disc as the one in the drive
 * (o2_brief_disc_check), and kcd_read_index calls the disc 3, the game's
 * disc that holds both, for its other disc checks: the disc-2 missions
 * (Zero Gravity on) asked for a disc swap that can never come. */
u32 disc_both(void)
{
    if (s_both >= 0) return (u32)s_both;
    s_both = 0;
    u32 lba, size;
    if (!disc_find("ACE.SPH", &lba, &size) || size < 24) return 0;
    static u8 sec[DISC_WHOLE_SECTOR];
    u32 cached = ~0u, other = 0, here = 0;
    for (u32 at = 20; at + 4 <= size; at += 8) {
        if (at / 2048 != cached) {
            cached = at / 2048;
            if (!disc_read(lba + cached, sec)) return 0;
        }
        const u8 *p = sec + 12 + at % 2048;              /* (flags sit at 4 mod 8: never across sectors) */
        const u32 flags = rd32(p);
        if (flags & 0x40000000u) { other++; if (flags & 0x80000000u) here++; }
    }
    s_both = other && here == other;
    return (u32)s_both;
}

/* ---- reading ahead for a page (platform/disc.h) ----
 * By handles and a job of its own: the windows above belong to the streams,
 * which would lose their place. */
#define FETCH_MOST 8u
static struct { FILE *image, *delta, *file; char name[24]; u32 file_at; CdJob job; u8 *bounce; } fetch;

/* the drive's: sectors of a disc file to `to`, in the background */
static int fetch_disc(u32 lbn, u32 sectors, void *to)
{
    cdr_poll();
    if (fetch.job.state == 3 && fetch.job.lbn == lbn && fetch.job.buf == to) { fetch.job.state = 0; return 1; }
    if (fetch.job.state == 1 || fetch.job.state == 2) return 0;
    if (fetch.job.state == 4) { fetch.job.state = 0; return -1; }
    fetch.job = (CdJob){ .lbn = lbn, .sectors = sectors, .buf = to };
    cdr_submit(&fetch.job);
    return 0;
}

int disc_fetch(u32 lba, u32 sectors, u8 *to)
{
    long offset; u32 n; s32 msf;
    if (!image || !sectors || sectors > FETCH_MOST || lba + sectors > image_sectors) return -1;
    FILE *const from = source_of(lba, &offset, &n, &msf);
    if (!from) return -1;
    const u32 raw = FETCH_MOST * RAW_SECTOR + 4096;
    if (!fetch.bounce && !(fetch.bounce = memalign(64, raw))) return -1;
    if (n < sectors) {                                  /* (a translation's changed sector in between: one at a time) */
        for (u32 k = 0; k < sectors; ++k) {
            u8 one[DISC_WHOLE_SECTOR];
            if (!disc_sector_ready(lba + k)) return 0;
            if (!disc_read(lba + k, one)) return -1;
            memcpy(to + k * DISC_USER_SECTOR, one + 12, DISC_USER_SECTOR);
        }
        return 1;
    }
    const u8 *at = fetch.bounce;
    if (cd_mode) {
        const u32 first = (u32)(offset / 2048), last = (u32)((offset + (long)sectors * RAW_SECTOR + 2047) / 2048);
        const int got = fetch_disc((from == image ? cd_image_lbn : cd_delta_lbn) + first, last - first, fetch.bounce);
        if (got <= 0) return got;
        at += offset % 2048;
    } else {
        FILE **const own = from == image ? &fetch.image : &fetch.delta;
        if (!*own) *own = from == image ? storage_open_mode("DISC1.BIN", "rb") : delta_name[0] ? storage_open_mode(delta_name, "rb") : NULL;
        if (!*own || (ftell(*own) != offset && fseek(*own, offset, SEEK_SET)) || fread(fetch.bounce, RAW_SECTOR, sectors, *own) != sectors) return -1;
    }
    for (u32 k = 0; k < sectors; ++k) memcpy(to + k * DISC_USER_SECTOR, at + k * RAW_SECTOR + SYNC_BYTES + 12, DISC_USER_SECTOR);
    return 1;
}

s32 disc_file_size(const char *name)
{
    u32 lbn, size;
    if (cd_mode) return cdr_find(name, &lbn, &size) ? (s32)size : -1;
    FILE *const f = storage_open_mode(name, "rb");
    if (!f) return -1;
    const long end = fseek(f, 0, SEEK_END) ? -1 : ftell(f);
    fclose(f);
    return (s32)end;
}

int disc_fetch_bytes(const char *name, u32 first, u32 bytes, u8 *to)
{
    if (!bytes || first > 0x7fffffffu / 2048 || bytes > 0x7fffffffu - first * 2048) return -1;
    const u32 offset = first * 2048;
    if (cd_mode) {
        u32 lbn, size;
        if (!cdr_find(name, &lbn, &size) || offset + bytes > size) return -1;
        return fetch_disc(lbn + first, (bytes + 2047) / 2048, to);
    }
    if (!fetch.file || strcmp(fetch.name, name)) {
        if (fetch.file) fclose(fetch.file);
        fetch.file = storage_open_mode(name, "rb");
        snprintf(fetch.name, sizeof fetch.name, "%s", name);
        fetch.file_at = 0;
    }
    if (!fetch.file) return -1;
    if ((fetch.file_at != offset && fseek(fetch.file, (long)offset, SEEK_SET)) ||
        fread(to, 1, bytes, fetch.file) != bytes || ferror(fetch.file)) {
        /* Neither the cursor nor the partial data can be reused. */
        fclose(fetch.file);
        fetch.file = NULL;
        return -1;
    }
    fetch.file_at = offset + bytes;
    return 1;
}

void disc_fetch_end(void)
{
    if (fetch.job.state == 1 || fetch.job.state == 2) (void)cdr_wait(&fetch.job);
    if (fetch.image) fclose(fetch.image);
    if (fetch.delta) fclose(fetch.delta);
    if (fetch.file) fclose(fetch.file);
    free(fetch.bounce);
    memset(&fetch, 0, sizeof fetch);
}
