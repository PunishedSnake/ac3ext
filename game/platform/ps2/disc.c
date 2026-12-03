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
 * sectors in the .DLT itself (what the translation changed):
 *
 *   0   "AC3DLT2\0"
 *   8   u32 sectors in the translated image
 *   12  u32 runs, u32 literal sectors, u32 0
 *   24  runs: u32 first lba, u32 count, u32 source (bit 31: literal index,
 *       else the DISC1.BIN lba of the run's first sector), s32 address
 *       difference: a DISC1.BIN sector's header (BCD minute, second, frame)
 *       is moved by that many frames, so the sector reads exactly as on the
 *       translated disc
 *   ..  literal sectors, 2352 bytes each
 *
 * disc_base_lba() gives the DISC1.BIN sector behind a translated one, so the
 * remastered music map (made against DISC1.BIN) works for every language.
 */
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif

#include "platform/disc.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <kernel.h>
#include <unistd.h>

FILE *storage_open_mode(const char *name, const char *mode);   /* runtime/src/storage.c */

#define RAW_SECTOR   2352u
#define SYNC_BYTES   12u
#define READ_AHEAD   32u      /* sectors fetched per fread: streams read sequentially */

#define DELTA_LITERAL 0x80000000u
#define DELTA_HEADER  24u

typedef struct { u32 lba, count, source; s32 msf_delta; } DeltaRun;

static FILE *image;                 /* DISC1.BIN */
static u32 image_sectors;           /* of the disc the game sees */
static FILE *delta;                 /* the language's .DLT, or NULL */
static DeltaRun *runs;
static u32 run_count, literal_base; /* file offset of the literal sectors */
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

static int raw_read(u32 lba, const u8 **sector)
{
    if (!image || lba >= image_sectors)
        return 0;
    if (lba - cache_lba >= cache_count && !ahead_take(lba)) {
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
    DeltaRun *r = count ? malloc(count * sizeof *r) : NULL;
    if (!r || fread(r, sizeof *r, count, f) != count) {   /* (little endian, as the file) */
        free(r);
        fclose(f);
        return 0;
    }
    delta = f;
    runs = r;
    run_count = count;
    literal_base = DELTA_HEADER + count * (u32)sizeof *r;
    image_sectors = sectors;
    return 1;
}

/* Opens the game's disc: DISC1.BIN, seen through the language's delta when
 * one is given. The game cannot start without it. */
int disc_open_language(const char *delta_path)
{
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
    fseek(image, 0, SEEK_END);
    image_sectors = (u32)(ftell(image) / (long)RAW_SECTOR);
    if (delta_path && !open_delta(delta_path))
        return 0;
    if (image_sectors <= 16) return 0;
    ahead_open(delta_path);
    return 1;
}

int disc_open(void) { return disc_open_language(NULL); }

/* The DISC1.BIN sector the game's sector lba is (or lba when it is not one). */
u32 disc_base_lba(u32 lba)
{
    if (!delta) return lba;
    const DeltaRun *r = run_of(lba);
    return r && !(r->source & DELTA_LITERAL) ? r->source + (lba - r->lba) : 0xFFFFFFFFu;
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
u32  disc_both(void) { return 0; }
void disc_follow(u32 number) { (void)number; }
