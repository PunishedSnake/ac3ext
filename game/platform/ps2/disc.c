/*
 * platform/ps2/disc.c - the game disc on the PS2: DISC1.BIN in the game
 * folder (mass:/AC3EXT/ on USB, or host: under PCSX2), read through
 * fileXio by the runtime's storage layer.
 *
 * DISC1.BIN is the image tools/prepare_gamefiles.py writes: disc 1 as raw
 * 2352-byte sectors with disc 2's streams appended and ACE.SPH pointing at
 * them, so one image serves the whole game and the disc never changes
 * (disc_both() is 0: the game sees a single disc that holds everything).
 */
#include "platform/disc.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>

FILE *storage_open_mode(const char *name, const char *mode);   /* runtime/src/storage.c */

#define RAW_SECTOR   2352u
#define SYNC_BYTES   12u
#define READ_AHEAD   32u      /* sectors fetched per fread: streams read sequentially */

static FILE *image;
static u32 image_sectors;
static u8 cache[READ_AHEAD * RAW_SECTOR] __attribute__((aligned(64)));
static u32 cache_lba = 0xFFFFFFFFu, cache_count;

static int raw_read(u32 lba, const u8 **sector)
{
    if (!image || lba >= image_sectors)
        return 0;
    if (lba - cache_lba >= cache_count) {
        u32 n = image_sectors - lba < READ_AHEAD ? image_sectors - lba : READ_AHEAD;
        /* Invalidate first: a failed seek or read must not leave a cache
         * that claims to hold the requested sectors. */
        cache_lba = 0xFFFFFFFFu;
        cache_count = 0;
        if (fseek(image, (long)lba * RAW_SECTOR, SEEK_SET) != 0)
            return 0;
        u32 got = (u32)fread(cache, RAW_SECTOR, n, image);
        if (!got)
            return 0;
        cache_count = got;
        cache_lba = lba;
    }
    *sector = cache + (lba - cache_lba) * RAW_SECTOR;
    return 1;
}

/* Opens the image; the game cannot start without it. */
int disc_open(void)
{
    image = storage_open_mode("DISC1.BIN", "rb");
    if (!image)
        return 0;
    fseek(image, 0, SEEK_END);
    image_sectors = (u32)(ftell(image) / (long)RAW_SECTOR);
    return image_sectors > 16;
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
