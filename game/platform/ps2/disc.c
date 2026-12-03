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
static u8 cache[READ_AHEAD * RAW_SECTOR] __attribute__((aligned(64)));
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

static int raw_read(u32 lba, const u8 **sector)
{
    if (!image || lba >= image_sectors)
        return 0;
    if (lba - cache_lba >= cache_count) {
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
    return image_sectors > 16;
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
