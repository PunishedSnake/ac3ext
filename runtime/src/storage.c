/* Game file storage: finds the folder holding ACE3.BIN, ACE.BPB, ACE.SPB, ...
 *
 * Search order (first folder that has ACE3.BIN wins):
 *   1. a folder given on the command line (host harness / PCSX2 -gameargs)
 *   2. host:            PCSX2 HostFs (the ELF's folder)          [AC3_HOST_BOOT]
 *   3. cdrom0:\         the disc, when the ELF was booted from it (a burned
 *                       DVD, or OPL from its HDD / USB / SMB image: the image
 *                       tools/resub_build.py --image writes). ISO9660 names:
 *                       "LANG/X.DLT" is opened as cdrom0:\LANG\X.DLT;1, and
 *                       the disc is read-only (storage_read_only()). That is
 *                       only to find it: from then on its files are read
 *                       with libcdvd (game/platform/ps2/cdread.c).
 *   4. mass:/AC3EXT/    USB mass storage on real hardware (USB stack loaded on demand)
 */
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>
#include <strings.h>
#ifdef AC3_NATIVE_PS2
#include <fcntl.h>
#endif
#include "ac3rt.h"

static char s_base[128];
static int s_disc;   /* the game files are on cdrom0: */

/* "LANG/X.DLT" -> "cdrom0:\\LANG\\X.DLT;1" on the disc, else base + name */
static void path_of(char *out, size_t n, const char *base, const char *name)
{
    if (strncmp(base, "cdrom0:", 7) != 0) { snprintf(out, n, "%s%s", base, name); return; }
    size_t k = (size_t)snprintf(out, n, "cdrom0:\\");
    for (const char *c = name; *c && k + 3 < n; c++)
        out[k++] = *c == '/' ? '\\' : (*c >= 'a' && *c <= 'z') ? (char)(*c - 32) : *c;
    snprintf(out + k, n - k, ";1");
}

int storage_read_only(void) { return s_disc; }
#ifdef AC3_NATIVE_PS2
int cdr_init(void);
FILE *cdr_open(const char *name);
#else
static int cdr_init(void) { return 0; }
static FILE *cdr_open(const char *name) { (void)name; return NULL; }
#endif

static int has_exe(const char *base)
{
    char path[160];
    path_of(path, sizeof path, base, "ACE3.BIN");
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    fclose(f);
    return 1;
}

const char *storage_init(const char *override, const char *boot)
{
    static const char *candidates[] = {
#if !defined(_EE) || defined(AC3_HOST_BOOT)
        "host:",
#endif
        NULL
    };
    extern int iop_load_usb(void);
    extern void iop_delay_ms(unsigned ms);
    if (override && override[0]) {
        size_t n = strlen(override);
        snprintf(s_base, sizeof s_base, "%s%s", override,
                 (override[n - 1] == '/' || override[n - 1] == ':') ? "" : "/");
        if (has_exe(s_base)) return s_base;
        rt_log("storage: no ACE3.BIN in %s\n", s_base);
    }
    for (size_t i = 0; candidates[i]; i++) {
        if (has_exe(candidates[i])) {
            snprintf(s_base, sizeof s_base, "%s", candidates[i]);
            return s_base;
        }
    }
    /* booted from the disc (SYSTEM.CNF, OPL): the files are beside the ELF */
    if (boot && strncmp(boot, "cdrom0:", 7) == 0 && has_exe("cdrom0:")) {
        snprintf(s_base, sizeof s_base, "cdrom0:");
        s_disc = 1;
        cdr_init();
        return s_base;
    }
#ifdef _EE
    /* real hardware: bring up USB mass storage and give the drive time to enumerate */
    if (iop_load_usb() == 0) {
        for (int i = 0; i < 50; i++) {                       /* up to ~5 s */
            if (has_exe("mass:/AC3EXT/")) { snprintf(s_base, sizeof s_base, "mass:/AC3EXT/"); return s_base; }
            iop_delay_ms(100);
        }
        rt_log("storage: no mass:/AC3EXT/ACE3.BIN\n");
    }
#endif
    s_base[0] = 0;
    return NULL;
}

FILE *storage_open_mode(const char *name, const char *mode)
{
    char path[192];
    if (s_disc && mode[0] != 'r') return NULL;   /* (read-only) */
    if (s_disc && cdr_init() > 0) return cdr_open(name);
    path_of(path, sizeof path, s_base, name);
    return fopen(path, mode);
}

FILE *storage_open(const char *name) { return storage_open_mode(name, "rb"); }

#ifdef AC3_NATIVE_PS2
/* A separate descriptor means speculative reads never move the guest
 * disc reader's FILE cursor. The experiment is limited to USB folders. */
int storage_open_prefetch_fd(const char *name)
{
    char path[192];
    if (strncmp(s_base, "mass:", 5) != 0) return -1;
    path_of(path, sizeof path, s_base, name);
    return open(path, O_RDONLY);
}
#endif

/* ---- the player's own files (own_files.h) ---- */
#include "own_files.h"
#define PHOTO_NAME "PHOTO%03d.JPG"
#define USB_DIR "mass:/AC3EXT"
extern int iop_load_usb_beside(void);
__attribute__((weak)) int card_own_there(int port, const char *name) { (void)port; (void)name; return -1; }
__attribute__((weak)) int card_own_read(int port, const char *name, uint8_t *to, uint32_t max) { (void)port; (void)name; (void)to; (void)max; return -1; }
__attribute__((weak)) int card_own_list(int port, const char *form, int most, int *numbers) { (void)port; (void)form; (void)most; (void)numbers; return 0; }
__attribute__((weak)) int card_own_write(int port, const char *name, const uint8_t *data, uint32_t size) { (void)port; (void)name; (void)data; (void)size; return -1; }

#ifdef AC3_NATIVE_PS2
#define NEWLIB_PORT_AWARE
#include <fileXio_rpc.h>
#include <io_common.h>
/* The drive needs a second or two after its driver is there: so that is
 * loaded when PHOTO MODE or the Mission Builder opens. Who only wants to know
 * what is on it asks and goes on (own_drive_there); a file waits for the rest,
 * once: with no drive in the console every list took a second and a half. */
void own_files_ready(void) { if (s_disc) iop_load_usb_beside(); }
static int drive_there(int wait)
{
    extern void iop_delay_ms(unsigned ms);
    static int s_there, s_tries = 30;
    if (s_there) return 1;
    if (iop_load_usb_beside() < 0) return 0;
    int root;
    while ((root = fileXioDopen("mass:/")) < 0) {
        if (!wait || s_tries <= 0) return 0;
        --s_tries;
        iop_delay_ms(50);
    }
    fileXioDclose(root);
    fileXioMkdir(USB_DIR, 0777);
    return s_there = 1;
}
int own_drive_there(void) { return s_disc && drive_there(0); }

/* What a driver says of a missing name is its own affair (-1, its file
 * system's number, an I/O error). Only a complete directory scan tells it
 * from a file that cannot be read. An existing but unreadable commit marker
 * must stop the write. */
static int drive_probe_error(const char *name, int error)
{
    if (error == -ENOENT) return -2;
    const int dir = fileXioDopen(USB_DIR);
    if (dir < 0) return -1;
    iox_dirent_t entry __attribute__((aligned(64)));
    int result;
    while ((result = fileXioDread(dir, &entry)) > 0) {
        if (!strncasecmp(entry.name, name, sizeof entry.name)) break;
    }
    return fileXioDclose(dir) == 0 && result == 0 ? -2 : -1;
}

static int drive_read(const char *name, uint8_t *to, uint32_t max)
{
    char path[48];
    if (!drive_there(1)) return -1;
    snprintf(path, sizeof path, USB_DIR "/%s", name);
    const int fd = fileXioOpen(path, FIO_O_RDONLY);
    if (fd < 0) return drive_probe_error(name, fd);
    const int got = max ? fileXioRead(fd, to, (int)max) : 0;
    return fileXioClose(fd) < 0 || got < 0 ? -1 : got;
}
static int drive_put(const char *path, const uint8_t *data, uint32_t size)
{
    const int fd = fileXioOpen(path, FIO_O_WRONLY | FIO_O_CREAT | FIO_O_TRUNC, 0666);
    if (fd < 0) return -1;
    const int put = fileXioWrite(fd, data, (int)size), shut = fileXioClose(fd);
    if (put == (int)size && shut >= 0) return 0;
    fileXioRemove(path);
    return -1;
}

#else
void own_files_ready(void) {}
int own_drive_there(void) { return 0; }
static int drive_there(int wait) { (void)wait; return 0; }
static int drive_read(const char *name, uint8_t *to, uint32_t max) { (void)name; (void)to; (void)max; return -1; }
#endif

/* The same for the game's folder: PCSX2's host: has EIO for a missing name.
 * -2: it is not there, or the folder cannot be listed at all. */
static int beside_probe_error(const char *name)
{
    char path[128];
    size_t n = strlen(s_base);
    if (errno == ENOENT || n >= sizeof path) return -2;
    memcpy(path, s_base, n + 1);
    if (n > 1 && path[n - 1] == '/' && path[n - 2] != ':') path[n - 1] = 0;
    DIR *const dir = opendir(n ? path : ".");
    if (!dir) return -2;
    const struct dirent *entry;
    while ((entry = readdir(dir)) && strcasecmp(entry->d_name, name)) {}
    const int there = entry != NULL;
    closedir(dir);
    return there ? -1 : -2;
}

static int beside_read(const char *name, uint8_t *to, uint32_t max)
{
    FILE *f = storage_open_mode(name, "rb");
    if (!f) return beside_probe_error(name);
    const int got = max ? (int)fread(to, 1, max, f) : 0;
    const int error = ferror(f);
    return fclose(f) || error ? -1 : got;
}
static int beside_put(const char *name, const uint8_t *data, uint32_t size)
{
    FILE *f = storage_open_mode(name, "wb");
    if (!f) return -1;
    const int whole = fwrite(data, 1, size, f) == size;
    return fclose(f) || !whole ? -1 : 0;
}
/* Folder saves and a disc's auxiliary USB drive use different I/O APIs.
 * Prefer an atomic rename. On drivers without replacement rename, keep
 * a committed copy until the base write succeeds. Never promote bare TMP. */
static int local_read(const char *name, uint8_t *data, uint32_t size)
{
    return s_disc ? drive_read(name, data, size) : beside_read(name, data, size);
}

static int local_put(const char *name, const uint8_t *data, uint32_t size)
{
#ifdef AC3_NATIVE_PS2
    if (s_disc) {
        char path[48];
        snprintf(path, sizeof path, USB_DIR "/%s", name);
        return drive_put(path, data, size);
    }
#endif
    return beside_put(name, data, size);
}

/* 0: it is not there any more. That is looked up where the driver says it
 * failed: the ROM's FILEIO says so of files on host: that it has deleted. */
static int local_remove(const char *name)
{
    char path[192];
#ifdef AC3_NATIVE_PS2
    if (s_disc) {
        snprintf(path, sizeof path, USB_DIR "/%s", name);
        return fileXioRemove(path) >= 0 || local_read(name, NULL, 0) == -2 ? 0 : -1;
    }
#endif
    path_of(path, sizeof path, s_base, name);
    return remove(path) == 0 || local_read(name, NULL, 0) == -2 ? 0 : -1;
}

static uint32_t checksum(const uint8_t *data, uint32_t n)
{
    uint32_t h = 2166136261u;
    while (n--) h = (h ^ *data++) * 16777619u;
    return h;
}

static int finish_local(const char *name, const char *tmp, const char *ok,
                        const uint8_t *data, uint32_t size)
{
    if (local_put(name, data, size) < 0 || local_remove(ok) < 0) return -1;
    local_remove(tmp);
    return 0;
}

static int recover_local(const char *name)
{
    char tmp[32], ok[32];
    snprintf(ok, sizeof ok, "%s.OK", name);
    uint32_t mark[3];
    const int got = local_read(ok, (uint8_t *)mark, sizeof mark);
    if (got == -2) return 0;  /* no marker */
    if (got != sizeof mark || mark[0] != 0x41433301u || !mark[1] || mark[1] > 4u*1024*1024) return -1;
    snprintf(tmp, sizeof tmp, "%s.TMP", name);
    uint8_t *data = malloc(mark[1]);
    if (!data) return -1;
    int result = -1;
    if (local_read(tmp, data, mark[1]) == (int)mark[1] && checksum(data, mark[1]) == mark[2])
        result = finish_local(name, tmp, ok, data, mark[1]);
    free(data);
    return result;
}

static int local_write(const char *name, const uint8_t *data, uint32_t size)
{
    char spare[32], ok[32], path[192], tmp[192];
    if (!size || size > 4u*1024*1024 || (s_disc && !drive_there(1)) || recover_local(name) < 0) return -1;
    snprintf(spare, sizeof spare, "%s.TMP", name);
    snprintf(ok, sizeof ok, "%s.OK", name);
    if (local_put(spare, data, size) < 0) { local_remove(spare); return -1; }
    const char *base = s_disc ? USB_DIR "/" : s_base;
    path_of(path, sizeof path, base, name);
    path_of(tmp, sizeof tmp, base, spare);
#ifdef AC3_NATIVE_PS2
    if (s_disc) {
        if (fileXioRename(tmp, path) >= 0) return 0;
    } else
#endif
    if (rename(tmp, path) == 0) return 0;

    const uint32_t mark[3] = { 0x41433301u, size, checksum(data, size) };
    if (local_put(ok, (const uint8_t *)mark, sizeof mark) < 0) {
        local_remove(ok);
        return -1;
    }
    return finish_local(name, spare, ok, data, size);
}

int storage_recover_settings(void) { return s_disc ? 0 : recover_local("AC3EXT.CFG"); }
int storage_save_settings(const char *text, uint32_t size)
{
    return !s_disc && local_write("AC3EXT.CFG", (const uint8_t *)text, size) == 0;
}
/* the place that is no card */
static int drive(void) { return s_disc || !strncmp(s_base, "mass:", 5) ? OWN_ON_USB : OWN_ON_FOLDER; }

static int place_there(int where, const char *name)
{
    if (where >= OWN_ON_CARD) return card_own_there(where - OWN_ON_CARD, name);
    if (where != drive() || (s_disc && !drive_there(1))) return -1;
    if (recover_local(name) < 0) return -1;
    const int probe = local_read(name, NULL, 0);
    return probe == -2 ? 0 : probe < 0 ? -1 : 1;
}
static int place_write(int where, const char *name, const uint8_t *data, uint32_t size)
{
    if (where >= OWN_ON_CARD) return card_own_write(where - OWN_ON_CARD, name, data, size);
    return local_write(name, data, size);
}

int own_read(const char *form, int number, int where, uint8_t *to, uint32_t max)
{
    char name[24];
    snprintf(name, sizeof name, form, number);
    if (where >= OWN_ON_CARD) return card_own_read(where - OWN_ON_CARD, name, to, max);
    return where != drive() || recover_local(name) < 0 ? -1 : local_read(name, to, max);
}

int own_list(const char *form, int where, int most, int *numbers)
{
    if (where >= OWN_ON_CARD) return card_own_list(where - OWN_ON_CARD, form, most, numbers);
    if (where != drive() || (s_disc && !drive_there(0))) return 0;       /* (looked for once, not for every number) */
    int n = 0;
    for (int k = 1; k <= most; ++k) {
        char name[24];
        snprintf(name, sizeof name, form, k);
        if (place_there(where, name) > 0) numbers[n++] = k;
    }
    return n;
}

int own_store(const char *form, int number, int most, const uint8_t *data, uint32_t size, int *where)
{
    char name[24];
    int done = -1;
    if (number > 0) {
        snprintf(name, sizeof name, form, number);
        done = place_write(*where, name, data, size) < 0 ? -1 : number;
    } else for (int k = 0; k < 3 && done < 0; ++k) {
        const int place = k ? OWN_ON_CARD + k - 1 : drive();
        const int last = k && most > OWN_ON_CARD_MOST ? OWN_ON_CARD_MOST : most;
        int n = 1, there = 1;
        for (; n <= last; ++n) {
            snprintf(name, sizeof name, form, n);
            if ((there = place_there(place, name)) <= 0) break;
        }
        if (there || n > last || place_write(place, name, data, size) < 0) continue;
        *where = place;
        done = n;
    }
    static const char *const k_place[] = { "folder", "USB", "memory card 1", "memory card 2" };
    rt_log("own files: %s, %u bytes: %d, %s\n", name, size, done, done < 0 ? "nowhere" : k_place[*where]);
    return done;
}

void photo_storage_ready(void) { own_files_ready(); }
/* the number it got, or -1 */
int photo_store(const uint8_t *data, uint32_t size, int *where)
{
    const int number = own_store(PHOTO_NAME, 0, 999, data, size, where);
    if (*where > OWN_ON_CARD) *where = OWN_ON_CARD;                     /* (what PHOTO MODE says) */
    return number;
}
