/*
 * platform/ps2/card_store.c - saves on the PS2 memory card, as a PS2 title.
 *
 * The game still talks to a PS1 card (platform/card.c: libcard and the
 * "bu00:" file calls, kept exact so the game's save code runs unchanged),
 * but that card exists only in memory. What is stored is a PS2 save
 * directory on the physical card in the same slot:
 *
 *   mc0:/BISLPS-02020RESUB/          (slot 1; slot 2 is mc1:)
 *       icon.sys, RESUB.ICN,        Browser title and icons: list, copy,
 *       COPY.ICN, DEL.ICN           delete (from the game folder:
 *                                   tools/resub_build.py makes them from the
 *                                   game's own aircraft models)
 *       PHOTO001.JPG ...            PHOTO MODE's, when there is no USB drive
 *       BISLPS-02020...             one file per file the game saved, under
 *                                   the game's own name and at its size
 *
 * Loading builds the in-memory PS1 card from those files. Saving writes,
 * once the game has stopped writing for half a second, only the files that
 * changed: each goes to NAME.TMP and is read back before NAME.OK
 * commits it. Loading prefers the committed stage until replacement finishes. Files the game deleted are deleted.
 *
 * First run: if the directory does not exist yet, a PS1 card image from an
 * earlier AC3ext build (MEMCARD1.MCR / MEMCARD2.MCR in the game folder) is
 * imported once. A card without a format is formatted only when the player
 * says so on the game's own screens (card_store_format).
 *
 * The icon is the MiG-33 (the game folder's RESUB.ICN) until a pilot on the
 * card has reached all five endings; from the save that records the last
 * one it is the X-49 Night Raven (RAVEN*.ICN), written over the card's
 * icons so icon.sys stays the same.
 */
#include "platform/card.h"

#include <libmc.h>
#include <stdio.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);

#define SAVE_DIR "/BISLPS-02020RESUB"
#define ICON_SYS "icon.sys"
#define ICON_ICN "RESUB.ICN"
enum { ICON_FILES = 4 };
static const char *const s_card_icon[ICON_FILES] = { ICON_SYS, ICON_ICN, "COPY.ICN", "DEL.ICN" };
static const char *const s_folder_icon[2][ICON_FILES] = {
    { ICON_SYS, "RESUB.ICN", "RESUBC.ICN", "RESUBD.ICN" },   /* MiG-33 */
    { ICON_SYS, "RAVEN.ICN", "RAVENC.ICN", "RAVEND.ICN" },   /* X-49 */
};
#define SETTINGS "AC3EXT.CFG"   /* the settings, when the game runs from a disc */
#define FLUSH_AFTER_FIELDS 30
#define MAX_ENTRIES 160         /* (15 saves with their stages, the icons, OWN_ON_CARD_MOST photos and the maps) */
#define RES_NO_ENTRY (-4)
/* mcOpen takes the IOP's open flags, not newlib's (whose O_RDONLY is 0). */
#define MC_RDONLY 0x0001
#define MC_RDWR   0x0003
#define MC_CREAT  0x0200

static const char *const legacy_image[2] = { "MEMCARD1.MCR", "MEMCARD2.MCR" };

static struct {
    u8 shadow[CARD_IMAGE_SIZE];     /* the image as stored on the card */
    const u8 *pending;              /* image to write when the game goes quiet */
    u32 quiet;
    u8 changed;                     /* stop writes until the game reloads a changed card */
    u8 usable;                      /* a formatted PS2 card was there at load */
    u8 icon;                        /* icon on the card this session: 0 not yet, ICON_MIG, ICON_RAVEN */
} s_slot[2];
enum { ICON_MIG = 1, ICON_X49 = 2 };
static u8 s_buffer[CARD_IMAGE_SIZE] __attribute__((aligned(64)));
static sceMcTblGetDir s_dir[MAX_ENTRIES] __attribute__((aligned(64)));
static int s_mc_ready = -1;
int g_mc_type;   /* MC_TYPE_XMC when main loaded XMCMAN/XMCSERV */

int card_store_changed(int slot) { return s_slot[slot].changed; }

/* ---- libmc, synchronously --------------------------------------------- */

static int mc_wait(int request)
{
    int result;
    if (request < 0)
        return request;
    if (mcSync(0, NULL, &result) < 0) return -1;
    return result;
}

static int mc_ready(void)
{
    if (s_mc_ready < 0)
        s_mc_ready = mcInit(g_mc_type ? MC_TYPE_XMC : MC_TYPE_MC) >= 0;
    return s_mc_ready;
}

/* 1 formatted PS2 card, CARD_STORE_UNFORMATTED, or CARD_STORE_ABSENT. */
static int card_state(int port)
{
    int type = 0, free_kb = 0, format = 0;
    const int r = mc_wait(mcGetInfo(port, 0, &type, &free_kb, &format));
    if (type != MC_TYPE_PS2 || (r != 0 && r != -2) || !!format != s_slot[port].usable)
        s_slot[port].changed = 1;
    if ((r != 0 && r != -1 && r != -2) || type != MC_TYPE_PS2)
        return CARD_STORE_ABSENT;
    return format ? 1 : CARD_STORE_UNFORMATTED;
}


void card_store_probe(int slot) { if (mc_ready()) card_state(slot); }

static void path_of(char *out, size_t n, const char *name) { snprintf(out, n, SAVE_DIR "/%s", name); }

static int read_file(int port, const char *name, u8 *out, u32 max)
{
    char path[64];
    path_of(path, sizeof path, name);
    const int fd = mc_wait(mcOpen(port, 0, path, MC_RDONLY));
    if (fd < 0)
        return fd;
    int got = 0;
    while ((u32)got < max) {   /* in 8 KB pieces */
        const int want = max - (u32)got < 8192 ? (int)(max - (u32)got) : 8192;
        const int n = mc_wait(mcRead(fd, out + got, want));
        if (n < 0) {
            rt_log("memcard %d: reading %s: error %d at %d\n", port + 1, name, n, got);
            got = n;
            break;
        }
        got += n;
        if (n < want)
            break;
    }
    if (mc_wait(mcClose(fd)) < 0) return -1;
    return got;
}

static int write_file(int port, const char *name, const void *data, u32 size)
{
    char path[64];
    path_of(path, sizeof path, name);
    const int fd = mc_wait(mcOpen(port, 0, path, MC_RDWR | MC_CREAT));
    if (fd < 0)
        return 0;
    const int put = mc_wait(mcWrite(fd, data, (int)size));
    return mc_wait(mcClose(fd)) >= 0 && put == (int)size;
}

/* The .OK marker commits the verified .TMP file. Original MCMAN
 * lacks rename, so leave both in place until the base is complete. */
/* Icon writes and save verification are serial. Share the larger scratch
 * buffer while keeping the original size limit for save payloads. */
#define ICON_MAX (192u * 1024u)
static u8 verify[ICON_MAX + 64] __attribute__((aligned(64)));

static int remove_file(int port, const char *name)
{
    char path[64];
    path_of(path, sizeof path, name);
    int result = mc_wait(mcDelete(port, 0, path));
    return result >= 0 || result == RES_NO_ENTRY;
}

static int exists(int port, const char *name)
{
    char path[64];
    path_of(path, sizeof path, name);
    int fd = mc_wait(mcOpen(port, 0, path, MC_RDONLY));
    if (fd == RES_NO_ENTRY) return 0;
    if (fd < 0 || mc_wait(mcClose(fd)) < 0) return -1;
    return 1;
}

/* Only the transient commit marker changes. Save payloads and legacy
 * zero-length markers retain their previous on-card representation. */
#define COMMIT_V1 0x31434D41u
static u32 commit_words[4] __attribute__((aligned(64)));
static u32 stage_hash(const u8 *p, u32 n)
{
    u32 h = 2166136261u;
    while (n--) h = (h ^ *p++) * 16777619u;
    return h;
}

static int stage_valid(int port, const char *marker, const u8 *data, int bytes)
{
    if (bytes <= 0) return 0;
    int n = read_file(port, marker, (u8 *)commit_words, sizeof commit_words);
    if (!n) return 1;   /* legacy, length checked by caller */
    return n == 12 && commit_words[0] == COMMIT_V1 && commit_words[1] == (u32)bytes &&
           commit_words[2] == stage_hash(data, (u32)bytes);
}

/* Files of the port's own beside the game's: PHOTO MODE's pictures and the
 * Mission Builder's maps (card_own_write). They are no part of the card the
 * game sees, whose 15 blocks they would not fit into. */
static int is_own_file(const char *name)
{
    const size_t n = strlen(name);
    return (n > 4 && strcmp(name + n - 4, ".JPG") == 0) || (n > 5 && strcmp(name + n - 5, ".AC3M") == 0);
}

static int finish_replace(int port, const char *name, const char *tmp, const char *marker)
{
    static sceMcTblGetDir entry __attribute__((aligned(64)));
    char path[64];
    u32 limit = is_own_file(name) ? sizeof verify : CARD_IMAGE_SIZE;
    for (int i = 0; i < ICON_FILES; ++i)
        if (!strcmp(name, s_card_icon[i])) limit = ICON_MAX;
    path_of(path, sizeof path, tmp);
    if (mc_wait(mcGetDir(port, 0, path, 0, 1, &entry)) != 1 ||
        !entry.FileSizeByte || entry.FileSizeByte > limit) return 0;
    int bytes = read_file(port, tmp, verify, sizeof verify);
    if (bytes != (int)entry.FileSizeByte || !stage_valid(port, marker, verify, bytes)) return 0;
    const u32 hash = stage_hash(verify, (u32)bytes);
    if (!remove_file(port, name)) return 0;
    if (!write_file(port, name, verify, (u32)bytes)) return 0;
    if (read_file(port, name, verify, sizeof verify) != bytes ||
        stage_hash(verify, (u32)bytes) != hash) return 0;
    /* Once the marker is gone, the base is authoritative again. */
    return remove_file(port, marker) && remove_file(port, tmp);
}

static int replace_file(int port, const char *name, const void *data, u32 size)
{
    char tmp[40], marker[40];
    snprintf(tmp, sizeof tmp, "%s.TMP", name);
    snprintf(marker, sizeof marker, "%s.OK", name);
    int committed = exists(port, marker);
    if (committed < 0 || (committed && !finish_replace(port, name, tmp, marker))) return 0;
    if (!remove_file(port, tmp) || !write_file(port, tmp, data, size)) return 0;
    if (read_file(port, tmp, verify, sizeof verify) != (int)size ||
        memcmp(verify, data, size) != 0) return 0;
    commit_words[0] = COMMIT_V1;
    commit_words[1] = size;
    commit_words[2] = stage_hash(data, size);
    if (!write_file(port, marker, commit_words, 12)) return 0;
    return finish_replace(port, name, tmp, marker);
}

static int is_game_file(const char *name)
{
    const size_t n = strlen(name);
    return name[0] != '.' && !is_own_file(name) && strcmp(name, ICON_SYS) != 0 && strcmp(name, SETTINGS) != 0 &&
           !(n > 4 && strcmp(name + n - 4, ".ICN") == 0) &&
           !(n > 4 && (strcmp(name + n - 4, ".NEW") == 0 || strcmp(name + n - 4, ".TMP") == 0)) &&
           !(n > 3 && strcmp(name + n - 3, ".OK") == 0);
}

/* ---- load --------------------------------------------------------------- */

static int import_legacy(int slot, u8 *image)
{
    FILE *f = storage_open_mode(legacy_image[slot], "rb");
    if (!f)
        return 0;
    const size_t got = fread(image, 1, CARD_IMAGE_SIZE, f);
    fclose(f);
    if (got != CARD_IMAGE_SIZE || image[0] != 'M' || image[1] != 'C')
        return 0;
    rt_log("memcard %d: importing %s from an earlier build\n", slot + 1, legacy_image[slot]);
    return 1;
}

static void install_icon(int slot, const u8 *image, const u32 *on_card);

int card_store_load(int slot, u8 *destination, u32 size)
{
    /* Publish only after the complete directory has been reconstructed. */
    static u8 image[CARD_IMAGE_SIZE] __attribute__((aligned(64)));
    if (size != CARD_IMAGE_SIZE || !mc_ready())
        return CARD_STORE_ABSENT;
    int state = card_state(slot);
#ifdef AC3_TEST_SCRIPT
    {   /* test builds: TESTFMT.TXT in the game folder formats blank cards (to make test cards) */
        FILE *t = state == CARD_STORE_UNFORMATTED ? storage_open_mode("TESTFMT.TXT", "r") : NULL;
        if (t) {
            fclose(t);
            rt_log("memcard %d: test: formatting\n", slot + 1);
            mc_wait(mcFormat(slot, 0));
            state = card_state(slot);
        }
    }
#endif
    s_slot[slot].pending = NULL;
    s_slot[slot].icon = 0;
    s_slot[slot].changed = state == CARD_STORE_ABSENT;
    s_slot[slot].usable = state == 1;
    if (state != 1) {
        static int told[2];
        if (!told[slot]++)
            rt_log("memcard %d: %s\n", slot + 1, state == CARD_STORE_ABSENT ? "no PS2 memory card" : "PS2 memory card not formatted");
        return state;
    }
    card_image_format(image);
    const int n = mc_wait(mcGetDir(slot, 0, SAVE_DIR "/*", 0, MAX_ENTRIES, s_dir));
    if (n == RES_NO_ENTRY) {   /* no save directory yet */
        memcpy(s_slot[slot].shadow, image, CARD_IMAGE_SIZE);
        if (import_legacy(slot, image)) {
            memcpy(destination, image, size);
            card_store_save(slot, destination, size);
            return (int)size;
        }
        card_image_format(destination);
        return (int)size;
    }
    if (n < 0 || n == MAX_ENTRIES) return CARD_STORE_ABSENT;
    int files = 0;
    for (int i = 0; i < n; i++) {
        const char *name = (const char *)s_dir[i].EntryName;
        if (!(s_dir[i].AttrFile & MC_ATTR_FILE)) continue;
        size_t len = strlen(name);
        char base[40], tmp[40], marker[40];
        const char *source = name;
        int committed = len > 3 && strcmp(name + len - 3, ".OK") == 0;
        if (committed) {
            snprintf(base, sizeof base, "%.*s", (int)(len - 3), name);
            snprintf(tmp, sizeof tmp, "%s.TMP", base);
            if (!is_game_file(base)) continue;
            source = tmp;
        } else {
            if (!is_game_file(name)) {
                /* Legacy builds left a raw .NEW without a commit marker. */
                if (len <= 4 || strcmp(name + len - 4, ".NEW") != 0) continue;
                snprintf(base, sizeof base, "%.*s", (int)(len - 4), name);
                int present = exists(slot, base);
                if (present < 0) return CARD_STORE_ABSENT;
                if (present) continue;
            } else snprintf(base, sizeof base, "%s", name);
            snprintf(marker, sizeof marker, "%s.OK", base);
            int present = exists(slot, marker);
            if (present < 0) return CARD_STORE_ABSENT;
            if (present) continue;
        }
        int got = read_file(slot, source, s_buffer, sizeof s_buffer);
        if (committed) {
            /* Check the selected stage's length
             * against its own directory entry, including on a legacy IOP. */
            int expected = -1;
            for (int k = 0; k < n; k++)
                if (strcmp((const char *)s_dir[k].EntryName, source) == 0)
                    expected = (int)s_dir[k].FileSizeByte;
            if (got != expected || !stage_valid(slot, name, s_buffer, got)) got = -1;
        }
        if (!committed && got != (int)s_dir[i].FileSizeByte) return CARD_STORE_ABSENT;
        if (got > 0 && card_image_add(image, base, s_buffer, (u32)got)) {
            files++;
            if (committed) finish_replace(slot, base, tmp, name);
        } else {
            rt_log("memcard %d: could not load %s (%d)\n", slot + 1, source, got);
            return CARD_STORE_ABSENT;
        }
    }
    memcpy(s_slot[slot].shadow, image, CARD_IMAGE_SIZE);
    memcpy(destination, image, size);
    rt_log("memcard %d: %d saved file(s) from mc%d:" SAVE_DIR "\n", slot + 1, files, slot);
    u32 icon_sizes[ICON_FILES] = { 0 };   /* the Browser icons: the aircraft this card has earned */
    for (int i = 0; i < n; i++)
        for (int k = 0; k < ICON_FILES; k++)
            if (strcmp((const char *)s_dir[i].EntryName, s_card_icon[k]) == 0)
                icon_sizes[k] = s_dir[i].FileSizeByte;
    install_icon(slot, image, icon_sizes);
    return (int)size;
}

/* ---- save --------------------------------------------------------------- */

struct found { const char *name; int first; u32 size; };

static void find_cb(const char *name, int first, u32 size, void *ctx)
{
    struct found *f = ctx;
    if (strcmp(name, f->name) == 0)
        f->first = first, f->size = size;
}

struct flush { int slot, ok; const u8 *image; };
static u8 s_old[CARD_IMAGE_SIZE] __attribute__((aligned(64)));

static void write_changed(const char *name, int first, u32 size, void *ctx)
{
    struct flush *fl = ctx;
    if (size > sizeof s_old)
        size = sizeof s_old;
    card_image_read(fl->image, first, 0, s_buffer, size);
    struct found old = { name, 0, 0 };
    card_image_files(s_slot[fl->slot].shadow, find_cb, &old);
    if (old.first && old.size == size) {
        card_image_read(s_slot[fl->slot].shadow, old.first, 0, s_old, size);
        if (memcmp(s_old, s_buffer, size) == 0)
            return;
    }
    if (replace_file(fl->slot, name, s_buffer, size))
        rt_log("memcard %d: saved %s\n", fl->slot + 1, name);
    else
        fl->ok = 0, rt_log("memcard %d: could not save %s\n", fl->slot + 1, name);
}

static void delete_gone(const char *name, int first, u32 size, void *ctx)
{
    struct flush *fl = ctx;
    (void)first; (void)size;
    struct found now = { name, 0, 0 };
    card_image_files(fl->image, find_cb, &now);
    if (!now.first) {
        char tmp[40], marker[40], legacy[40];
        snprintf(tmp, sizeof tmp, "%s.TMP", name);
        snprintf(marker, sizeof marker, "%s.OK", name);
        snprintf(legacy, sizeof legacy, "%s.NEW", name);
        if (!remove_file(fl->slot, legacy) || !remove_file(fl->slot, marker) ||
            !remove_file(fl->slot, tmp) || !remove_file(fl->slot, name)) {
            fl->ok = 0;
            return;
        }
        rt_log("memcard %d: deleted %s\n", fl->slot + 1, name);
    }
}

/* ---- which aircraft the Browser shows ------------------------------------
 * The game's save file (BISLPSP02020AC3ES...) starts with a 128-byte header
 * at 640 and three 1152-byte pilot records from 768, each led by a checksum
 * word: 0x41434533 ('3ECA') XORed with every other word of the record. Header
 * byte 8 has a bit per pilot in use. A pilot's best ranks are packed two
 * missions a byte, 30 bytes per difficulty from record byte 514 (the game's
 * pilot snapshot, 800E2AB4). The endings are those the game itself checks
 * before saving its campaign milestones (800F5B04): missions 34, 39, 18, 53
 * and 48 each cleared on some difficulty. */
#define SAVE_NAME       "BISLPSP02020AC3ES"
#define SAVE_HEADER     640u
#define SAVE_PILOTS     768u
#define PILOT_SIZE      1152u
#define PILOT_RANKS     514u
#define SAVE_MAGIC      0x00990426u
#define RECORD_SEED     0x41434533u

static u32 le32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

static int record_valid(const u8 *p, u32 size)
{
    u32 sum = RECORD_SEED;
    for (u32 i = 4; i < size; i += 4)
        sum ^= le32(p + i);
    return sum == le32(p);
}

static int pilot_has_every_ending(const u8 *pilot)
{
    static const u8 endings[] = { 34, 39, 18, 53, 48 };
    for (u32 i = 0; i < sizeof endings; i++) {
        int cleared = 0;
        for (u32 difficulty = 0; difficulty < 4 && !cleared; difficulty++) {
            const u8 packed = pilot[PILOT_RANKS + 30u * difficulty + endings[i] / 2u];
            cleared = (endings[i] & 1 ? packed >> 4 : packed & 15) != 0;
        }
        if (!cleared)
            return 0;
    }
    return 1;
}

static void endings_cb(const char *name, int first, u32 size, void *ctx)
{
    struct { const u8 *image; int found; } *e = ctx;
    static u8 file[SAVE_PILOTS + 3 * PILOT_SIZE];
    if (e->found || strncmp(name, SAVE_NAME, sizeof SAVE_NAME - 1) != 0 || size < sizeof file)
        return;
    if (card_image_read(e->image, first, 0, file, sizeof file) != sizeof file)
        return;
    const u8 *header = file + SAVE_HEADER;
    if (le32(header + 4) != SAVE_MAGIC || !record_valid(header, 128))
        return;
    for (u32 pilot = 0; pilot < 3; pilot++) {
        const u8 *record = file + SAVE_PILOTS + PILOT_SIZE * pilot;
        if ((header[8] >> pilot & 1) && record_valid(record, PILOT_SIZE) && pilot_has_every_ending(record))
            e->found = 1;
    }
}

static int card_has_every_ending(const u8 *image)
{
    struct { const u8 *image; int found; } e = { image, 0 };
    if (image)
        card_image_files(image, endings_cb, &e);
    return e.found;
}

/* The Browser files, made by the builder in the game folder: icon.sys and
 * each aircraft's list, copy and delete icons (an animated barrel roll for
 * copying, a stalling spin for deleting). On the card they always have the
 * names icon.sys gives them, whichever aircraft the card has earned. */

static u8 s_icon_new[ICON_MAX] __attribute__((aligned(64)));

/* Puts the icons this card has earned on it, writing only files that differ
 * (on_card: the sizes of the card's files, s_card_icon order, 0 = missing
 * or unknown; a file of the same size is read back and compared). A game
 * folder from an older builder has no copy or delete icons: the list icon
 * stands in for them. */
static void install_icon(int slot, const u8 *image, const u32 *on_card)
{
    /* Replay a verified icon even if the source medium is now absent.
     * Directory sizes predate replay. Do not trust them afterwards. */
    for (int i = 0; i < ICON_FILES; ++i) {
        char tmp[40], marker[40];
        snprintf(marker, sizeof marker, "%s.OK", s_card_icon[i]);
        int pending = exists(slot, marker);
        if (pending < 0) return;
        if (!pending) continue;
        snprintf(tmp, sizeof tmp, "%s.TMP", s_card_icon[i]);
        if (!finish_replace(slot, s_card_icon[i], tmp, marker)) return;
        on_card = NULL;
    }
    int want = card_has_every_ending(image) ? ICON_X49 : ICON_MIG;
    if (s_slot[slot].icon == want)
        return;
    FILE *f = NULL;
    if (want == ICON_X49 && !(f = storage_open_mode(s_folder_icon[1][1], "rb")))
        want = ICON_MIG;   /* (no X-49 icons from an older builder) */
    if (f)
        fclose(f);
    const char *const *folder = s_folder_icon[want == ICON_X49];
    int written = 0, complete = 1;
    for (int i = 0; i < ICON_FILES; i++) {
        f = storage_open_mode(folder[i], "rb");
        if (!f && i > 1)
            f = storage_open_mode(folder[1], "rb");
        if (!f) {
            complete = 0;
            rt_log("memcard %d: %s not in the game folder\n", slot + 1, folder[i]);
            continue;
        }
        const u32 n = (u32)fread(s_icon_new, 1, ICON_MAX, f);
        const int valid = n && fgetc(f) == EOF && !ferror(f);
        fclose(f);
        if (!valid) { complete = 0; continue; }
        if ((!on_card || on_card[i] == n) &&
            read_file(slot, s_card_icon[i], verify, sizeof verify) == (int)n && memcmp(verify, s_icon_new, n) == 0)
            continue;   /* already there */
        if (!replace_file(slot, s_card_icon[i], s_icon_new, n))
            return;     /* tried again after the next save */
        written++;
    }
    if (complete) s_slot[slot].icon = want;
    if (written)
        rt_log("memcard %d: Browser icons: %s\n", slot + 1, want == ICON_X49 ? "X-49 (every ending reached)" : "MiG-33");
}

static void count_cb(const char *name, int first, u32 size, void *ctx)
{
    (void)name; (void)first; (void)size;
    ++*(int *)ctx;
}

static void flush(int slot)
{
    const u8 *image = s_slot[slot].pending;
    s_slot[slot].pending = NULL;
    int files = 0;
    card_image_files(image, count_cb, &files);
    card_image_files(s_slot[slot].shadow, count_cb, &files);
    if (!files && s_slot[slot].usable)
        return;   /* nothing saved yet: leave the card alone */
    if (s_slot[slot].usable) {
        /* No delayed write or automatic retry may follow a card change.
         * mcGetInfo reports the change only once, so every probe latches it. */
        if (card_state(slot) != 1 || s_slot[slot].changed) {
            rt_log("memcard %d: card changed, reload before saving\n", slot + 1);
            return;
        }
    } else
        return;       /* no format, and only card_store_format gives it one */
    const int made = mc_wait(mcMkDir(slot, 0, SAVE_DIR));
    if (made < 0 && made != RES_NO_ENTRY) {
        rt_log("memcard %d: directory error %d, retry after quiet interval\n", slot + 1, made);
        card_store_save(slot, image, CARD_IMAGE_SIZE);
        return;
    }
    struct flush fl = { slot, 1, image };
    card_image_files(image, write_changed, &fl);
    card_image_files(s_slot[slot].shadow, delete_gone, &fl);
    if (fl.ok) {
        memcpy(s_slot[slot].shadow, image, CARD_IMAGE_SIZE);
        install_icon(slot, image, NULL);
    } else
        card_store_save(slot, image, CARD_IMAGE_SIZE);
}

/* The player chose to format, and the game has written its card's header.
 * Done at once and not with the next save, so that the screen that asked can
 * tell him if it failed. */
int card_store_format(int slot, const u8 *image)
{
    s_slot[slot].pending = NULL;
    if (!mc_ready() || s_slot[slot].usable || image[0] != 'M' || image[1] != 'C') return 0;
    const int state = card_state(slot);
    if (state != CARD_STORE_UNFORMATTED || s_slot[slot].changed) {
        s_slot[slot].changed = 1;       /* (a new card needs a new decision) */
        rt_log("memcard %d: not the card that was to be formatted\n", slot + 1);
        return 0;
    }
    rt_log("memcard %d: formatting the PS2 memory card\n", slot + 1);
    const int r = mc_wait(mcFormat(slot, 0));
    s_slot[slot].usable = 1;
    if (r < 0 || card_state(slot) != 1) {
        s_slot[slot].usable = 0;
        s_slot[slot].changed = 1;
        rt_log("memcard %d: format failed (%d)\n", slot + 1, r);
        return 0;
    }
    s_slot[slot].changed = 0;           /* (the format itself counts as a change) */
    card_image_format(s_slot[slot].shadow);     /* an empty card, whichever was in the slot before */
    return 1;
}

void card_store_save(int slot, const u8 *image, u32 size)
{
    (void)size;
    s_slot[slot].pending = image;
    s_slot[slot].quiet = 0;
}

/* Once per field: writes what the game has finished changing. */
void card_store_tick(void)
{
    for (int slot = 0; slot < 2; slot++)
        if (s_slot[slot].pending && ++s_slot[slot].quiet >= FLUSH_AFTER_FIELDS)
            flush(slot);
}

/* ---- the settings, from a disc --------------------------------------------
 * A disc is read-only: AC3EXT.CFG lives in the save directory of the card
 * in slot 1 instead (the image's own copy gives the defaults). */
int card_store_read_settings(char *out, u32 max)
{
    if (!mc_ready() || card_state(0) != 1 || max < 2)
        return -1;
    const int marker = exists(0, SETTINGS ".OK");
    if (marker < 0 || (marker && !finish_replace(0, SETTINGS, SETTINGS ".TMP", SETTINGS ".OK"))) return -1;
    const int n = read_file(0, SETTINGS, s_buffer, max - 1 < sizeof s_buffer ? max - 1 : sizeof s_buffer);
    if (n < 0)
        return -1;
    memcpy(out, s_buffer, (size_t)n);
    out[n] = 0;
    return n;
}

int card_store_write_settings(const char *text, u32 size)
{
    if (!mc_ready() || card_state(0) != 1 || size > sizeof s_buffer)
        return 0;
    if (mc_wait(mcMkDir(0, 0, SAVE_DIR)) == 0)   /* a new directory: its Browser icon too */
        install_icon(0, s_slot[0].shadow, NULL);
    memcpy(s_buffer, text, size);
    return replace_file(0, SETTINGS, s_buffer, size);
}

/* The player's own files, photos and maps (runtime/include/own_files.h), in
 * the save's directory. */
/* Finish committed maps and photos before looking up or reusing a number.
 * Do not turn a failed probe or a damaged stage into a free slot. */
static int recover_own(int port, const char *name)
{
    char marker[40], tmp[40];
    snprintf(marker, sizeof marker, "%s.OK", name);
    const int committed = exists(port, marker);
    if (committed <= 0) return committed;
    snprintf(tmp, sizeof tmp, "%s.TMP", name);
    return finish_replace(port, name, tmp, marker) ? 1 : -1;
}

int card_own_there(int port, const char *name)
{
    if (!mc_ready() || card_state(port) != 1) return -1;
    const int recovered = recover_own(port, name);
    return recovered ? recovered : exists(port, name);
}
int card_own_read(int port, const char *name, u8 *to, u32 max)
{
    return card_own_there(port, name) == 1 ? read_file(port, name, to, max) : -1;
}
int card_own_list(int port, const char *form, int most, int *numbers)
{
    char path[64];
    if (!mc_ready() || card_state(port) != 1) return 0;
    snprintf(path, sizeof path, SAVE_DIR "/%c%c%c*", form[0], form[1], form[2]);
    const int files = mc_wait(mcGetDir(port, 0, path, 0, MAX_ENTRIES, s_dir));
    int n = 0;
    for (int k = 1; k <= most; ++k) {               /* (in order, whatever the card's is) */
        char name[24];
        snprintf(name, sizeof name, form, k);
        int present = 0;
        char marker[32];
        snprintf(marker, sizeof marker, "%s.OK", name);
        for (int i = 0; i < files; ++i) {
            const char *entry = (const char *)s_dir[i].EntryName;
            if (!strncmp(entry, marker, sizeof s_dir[i].EntryName)) {
                present = recover_own(port, name) == 1;
                break;
            }
            if (!strncmp(entry, name, sizeof s_dir[i].EntryName)) present = 1;
        }
        if (present) numbers[n++] = k;
    }
    return n;
}
int card_own_write(int port, const char *name, const u8 *data, u32 size)
{
    if (!mc_ready()) return -1;
    int type = 0, free_kb = 0, format = 0;
    const int r = mc_wait(mcGetInfo(port, 0, &type, &free_kb, &format));
    if (r != 0 || type != MC_TYPE_PS2 || !format) s_slot[port].changed = 1;
    if ((r != 0 && r != -1 && r != -2) || type != MC_TYPE_PS2 || !format || free_kb < (int)(size / 1024 + 24)) return -1;     /* (some left for a save) */
    if (mc_wait(mcMkDir(port, 0, SAVE_DIR)) == 0) install_icon(port, s_slot[port].shadow, NULL);
    if (size <= sizeof verify) return replace_file(port, name, data, size) ? 0 : -1;
    /* Large photos cannot be staged in verify. Only create a new file. */
    if (card_own_there(port, name) != 0) return -1;
    if (write_file(port, name, data, size)) return 0;
    char path[64];
    path_of(path, sizeof path, name);
    mc_wait(mcDelete(port, 0, path));
    return -1;
}

void card_store_note(int slot, const char *what) { rt_log("memcard %d: %s\n", slot + 1, what); }

void card_store_set_path(int slot, const char *path, int persist) { (void)slot; (void)path; (void)persist; }
