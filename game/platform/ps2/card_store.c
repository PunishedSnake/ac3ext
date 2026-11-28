/*
 * platform/ps2/card_store.c - saves on the PS2 memory card, as a PS2 title.
 *
 * The game still talks to a PS1 card (platform/card.c: libcard and the
 * "bu00:" file calls, kept exact so the game's save code runs unchanged),
 * but that card exists only in memory. What is stored is a PS2 save
 * directory on the physical card in the same slot:
 *
 *   mc0:/BISLPS-02020RESUB/          (slot 1; slot 2 is mc1:)
 *       icon.sys, RESUB.ICN         Browser title and icon (from the game
 *                                   folder: tools/resub_build.py makes them)
 *       BISLPS-02020...             one file per file the game saved, under
 *                                   the game's own name and at its size
 *
 * Loading builds the in-memory PS1 card from those files. Saving writes,
 * once the game has stopped writing for half a second, only the files that
 * changed: each goes to NAME.NEW first, then replaces NAME (a power cut
 * leaves either the old or the new file; a leftover .NEW is finished at the
 * next load). Files the game deleted are deleted.
 *
 * First run: if the directory does not exist yet, a PS1 card image from an
 * earlier AC3ext build (MEMCARD1.MCR / MEMCARD2.MCR in the game folder) is
 * imported once. The card must be a formatted PS2 card; the game never
 * formats it.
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
#define SETTINGS "AC3EXT.CFG"   /* the settings, when the game runs from a disc */
#define FLUSH_AFTER_FIELDS 30
#define MAX_ENTRIES 40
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
    u8 usable;                      /* a formatted PS2 card was there at load */
    u8 icon_done;
} s_slot[2];
static u8 s_buffer[CARD_IMAGE_SIZE] __attribute__((aligned(64)));
static sceMcTblGetDir s_dir[MAX_ENTRIES] __attribute__((aligned(64)));
static int s_mc_ready = -1;
int g_mc_type;   /* MC_TYPE_XMC when main loaded XMCMAN/XMCSERV */

/* ---- libmc, synchronously --------------------------------------------- */

static int mc_wait(int request)
{
    int result;
    if (request < 0)
        return request;
    mcSync(0, NULL, &result);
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
    if ((r != 0 && r != -1 && r != -2) || type != MC_TYPE_PS2)
        return CARD_STORE_ABSENT;
    return format ? 1 : CARD_STORE_UNFORMATTED;
}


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
    mc_wait(mcClose(fd));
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

/* Writes NAME through NAME.NEW, so a cut leaves the old or the new file. */
static int replace_file(int port, const char *name, const void *data, u32 size)
{
    char tmp[40], path[64], tmp_path[64];
    snprintf(tmp, sizeof tmp, "%s.NEW", name);
    path_of(path, sizeof path, name);
    path_of(tmp_path, sizeof tmp_path, tmp);
    mc_wait(mcDelete(port, 0, tmp_path));
    if (!write_file(port, tmp, data, size))
        return 0;
    mc_wait(mcDelete(port, 0, path));
    const int renamed = mc_wait(mcRename(port, 0, tmp_path, name));
    if (renamed >= 0)
        return 1;
    /* no rename (old MCMAN): write the file itself */
    mc_wait(mcDelete(port, 0, tmp_path));
    return write_file(port, name, data, size);
}

static int is_game_file(const char *name)
{
    const size_t n = strlen(name);
    return name[0] != '.' && strcmp(name, ICON_SYS) != 0 && strcmp(name, ICON_ICN) != 0 && strcmp(name, SETTINGS) != 0 &&
           !(n > 4 && strcmp(name + n - 4, ".NEW") == 0);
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

int card_store_load(int slot, u8 *image, u32 size)
{
    if (size != CARD_IMAGE_SIZE || !mc_ready())
        return -1;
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
    s_slot[slot].usable = state == 1;
    if (state != 1) {
        static int told[2];
        if (!told[slot]++)
            rt_log("memcard %d: %s\n", slot + 1, state == CARD_STORE_ABSENT ? "no PS2 memory card" : "PS2 memory card not formatted");
        return state;
    }
    card_image_format(image);
    const int n = mc_wait(mcGetDir(slot, 0, SAVE_DIR "/*", 0, MAX_ENTRIES, s_dir));
    if (n < 0) {   /* no save directory yet */
        memcpy(s_slot[slot].shadow, image, CARD_IMAGE_SIZE);
        if (import_legacy(slot, image)) {
            card_store_save(slot, image, size);
            return (int)size;
        }
        return -1;
    }
    /* finish a replacement a power cut interrupted */
    for (int i = 0; i < n; i++) {
        char *name = (char *)s_dir[i].EntryName;
        const size_t len = strlen(name);
        if (len > 4 && strcmp(name + len - 4, ".NEW") == 0) {
            char base[40], path[64];
            snprintf(base, sizeof base, "%.*s", (int)(len - 4), name);
            path_of(path, sizeof path, name);
            int has_base = 0;
            for (int k = 0; k < n; k++)
                has_base |= strcmp((char *)s_dir[k].EntryName, base) == 0;
            if (!has_base && mc_wait(mcRename(slot, 0, path, base)) >= 0)
                snprintf(name, 32, "%s", base);
        }
    }
    int files = 0;
    for (int i = 0; i < n; i++) {
        const char *name = (const char *)s_dir[i].EntryName;
        if (!(s_dir[i].AttrFile & MC_ATTR_FILE) || !is_game_file(name))
            continue;
        const int got = read_file(slot, name, s_buffer, CARD_IMAGE_SIZE);
        if (got > 0 && card_image_add(image, name, s_buffer, (u32)got))
            files++;
        else
            rt_log("memcard %d: could not load %s (%d bytes read)\n", slot + 1, name, got);
    }
    memcpy(s_slot[slot].shadow, image, CARD_IMAGE_SIZE);
    rt_log("memcard %d: %d saved file(s) from mc%d:" SAVE_DIR "\n", slot + 1, files, slot);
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
        char path[64];
        path_of(path, sizeof path, name);
        mc_wait(mcDelete(fl->slot, 0, path));
        rt_log("memcard %d: deleted %s\n", fl->slot + 1, name);
    }
}

/* icon.sys and the icon, from the game folder (made by the builder). */
static void install_icon(int slot)
{
    static const char *const files[] = { ICON_SYS, ICON_ICN };
    for (int i = 0; i < 2; i++) {
        FILE *f = storage_open_mode(files[i], "rb");
        if (!f) {
            rt_log("memcard %d: %s not in the game folder; no Browser icon\n", slot + 1, files[i]);
            return;
        }
        const size_t n = fread(s_buffer, 1, sizeof s_buffer, f);
        fclose(f);
        write_file(slot, files[i], s_buffer, (u32)n);
    }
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
    if (!s_slot[slot].usable) {
        const int state = card_state(slot);
        if (state == CARD_STORE_UNFORMATTED && !(image[0] == 'M' && image[1] == 'C')) {
            return;   /* only the game's own format (its card header written) formats the PS2 card */
        }
        if (state == CARD_STORE_UNFORMATTED) {   /* the player chose to format: format the PS2 card */
            rt_log("memcard %d: formatting the PS2 memory card\n", slot + 1);
            if (mc_wait(mcFormat(slot, 0)) < 0) {
                rt_log("memcard %d: format failed; not saved\n", slot + 1);
                return;
            }
        } else if (state != 1) {
            rt_log("memcard %d: no PS2 memory card; not saved\n", slot + 1);
            return;
        }
        s_slot[slot].usable = 1;
    }
    const int made = mc_wait(mcMkDir(slot, 0, SAVE_DIR));
    if (made < 0 && made != RES_NO_ENTRY) {
        rt_log("memcard %d: cannot create the save directory (%d); not saved\n", slot + 1, made);
        return;
    }
    if (!s_slot[slot].icon_done) {
        install_icon(slot);
        s_slot[slot].icon_done = 1;
    }
    struct flush fl = { slot, 1, image };
    card_image_files(image, write_changed, &fl);
    card_image_files(s_slot[slot].shadow, delete_gone, &fl);
    if (fl.ok)
        memcpy(s_slot[slot].shadow, image, CARD_IMAGE_SIZE);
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
        install_icon(0);
    memcpy(s_buffer, text, size);
    return replace_file(0, SETTINGS, s_buffer, size);
}

void card_store_note(int slot, const char *what) { rt_log("memcard %d: %s\n", slot + 1, what); }

void card_store_set_path(int slot, const char *path, int persist) { (void)slot; (void)path; (void)persist; }
