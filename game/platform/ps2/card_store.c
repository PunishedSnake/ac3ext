/* Native PS2 save directory. Each physical port holds one AC3ext card.
 * Game-visible PS1 sectors remain intact for compatibility with existing saves.
 * Run from the EE thread after mcman/mcserv are loaded; libmc RPC is serialized. */
#include "platform/card.h"
#include <fcntl.h>
#include <libmc.h>
#include "campaign_icon.h"
#include <stdio.h>
#include <string.h>

FILE *storage_open_mode(const char *, const char *);
void rt_log(const char *, ...);

#define DIR "/BISLPS-02020AC3X"
#define SIZE (128 * 1024)
#define MISSING (-4)  /* sceMcResNoEntry */
#define INVALID (-10000)
#define IO_ERROR (-10001)

__asm__(".pushsection .rodata\n.balign 64\nac3_model:\n"
        ".incbin \"game/assets/card/upeo.icn\"\nac3_model_end:\n"
        ".balign 64\nac3_raven:\n.incbin \"game/assets/card/raven.icn\"\nac3_raven_end:\n"
        ".balign 64\nac3_browser:\n.incbin \"game/assets/card/icon.sys\"\nac3_browser_end:\n.popsection");
extern const u8 ac3_model[], ac3_model_end[], ac3_browser[], ac3_browser_end[];
extern const u8 ac3_raven[], ac3_raven_end[];
static const char *const bank_path[] = {DIR "/save-a.bin", DIR "/save-b.bin"};
static const char *const legacy[] = {"MEMCARD1.MCR","MEMCARD2.MCR"};
static struct slot_state {
    const u8 *dirty;
    unsigned quiet, generation;
    int active, mounted, desired_icon, installed_icon, icon_pending;
} slots[2];
static u8 scratch[SIZE] __attribute__((aligned(64)));
static int initialized;

static int finish(int request)
{
    int result;
    if (request < 0 || mcSync(MC_WAIT, NULL, &result) != 1)
        return IO_ERROR;
    return result;
}

static int present(int port, int initial)
{
    int type = 0, format = 0;
    int result = finish(mcGetInfo(port, 0, &type, NULL, &format));
    return (result == 0 || (initial && result == -1)) && type == MC_TYPE_PS2 && format;
}

static unsigned checksum(unsigned generation, const u8 *data)
{
    unsigned hash = 2166136261u;
    for (int i=0; i<4; ++i)
        hash = (hash ^ ((generation >> (8*i)) & 255)) * 16777619u;
    for (int i=0; i<SIZE; ++i)
        hash = (hash ^ data[i]) * 16777619u;
    return hash;
}

/* A valid header binds the serial number to the entire payload. */
static int read_bank(int port, int bank, unsigned *serial)
{
    unsigned header[3] __attribute__((aligned(64)));
    int fd = finish(mcOpen(port, 0, bank_path[bank], O_RDONLY));
    if (fd < 0) return fd;
    int n = finish(mcRead(fd, header, sizeof header));
    int payload = n == sizeof header ? finish(mcRead(fd, scratch, SIZE)) : 0;
    if (finish(mcClose(fd)) < 0 || n < 0 || payload < 0) return IO_ERROR;
    if (n != sizeof header || payload != SIZE || header[0] != 0x31583341 ||
        header[2] != checksum(header[1], scratch)) return INVALID;
    *serial = header[1];
    return 0;
}

int card_store_load(int port, u8 *image, u32 size)
{
    if ((unsigned)port >= 2 || size != SIZE) return -1;
    struct slot_state *s = &slots[port];
    if (!initialized) initialized = mcInit(MC_TYPE_MC) >= 0;
    if (!initialized || !present(port, 1)) return -1;
    memset(s, 0, sizeof *s);
    s->installed_icon = -1;
    s->active = -1;
    int damaged = 0;
    for (int bank=0; bank<2; ++bank) {
        unsigned serial;
        int result = read_bank(port, bank, &serial);
        if (result == MISSING) continue;
        if (result == INVALID) { damaged = 1; continue; }
        if (result < 0) return -1;
        if (s->active < 0 || (int)(serial - s->generation) > 0) {
            memcpy(image, scratch, SIZE);
            s->active = bank;
            s->generation = serial;
        }
    }
    if (s->active >= 0) {
        s->mounted = 1;
        s->desired_icon = card_has_all_endings(image);
        s->icon_pending = 1;
        return SIZE;
    }
    if (damaged) return -1; /* Protect unreadable existing saves. */
    FILE *old = storage_open_mode(legacy[port], "rb");
    if (old) {
        int ok = fread(scratch, 1, SIZE, old) == SIZE && fgetc(old) == EOF &&
                 !ferror(old) && scratch[0] == 'M' && scratch[1] == 'C';
        fclose(old);
        if (!ok) return -1;
        memcpy(image, scratch, SIZE);
        s->dirty = image;
        s->mounted = 1;
        return SIZE;
    }
    s->mounted = 1;
    return -1; /* The guest initializes an empty image. */
}

static int write_file(int port, const char *path, const void *prefix, int n,
                      const void *data, int size)
{
    int fd = finish(mcOpen(port, 0, path, O_CREAT | O_TRUNC | O_WRONLY));
    if (fd < 0) return 0;
    int ok = !n || finish(mcWrite(fd, prefix, n)) == n;
    if (ok) ok = finish(mcWrite(fd, data, size)) == size;
    if (ok) ok = finish(mcFlush(fd)) >= 0;
    return finish(mcClose(fd)) >= 0 && ok;
}

/* Avoid rewriting Browser metadata on every boot. Repair interrupted installs. */
static int install_asset(int port, const char *path, const u8 *data, int size)
{
    int fd = finish(mcOpen(port, 0, path, O_RDONLY));
    if (fd >= 0) {
        int got = finish(mcRead(fd, scratch, size + 1));
        if (finish(mcClose(fd)) < 0 || got < 0) return 0;
        if (got == size && memcmp(scratch, data, size) == 0) return 1;
    } else if (fd != MISSING) return 0;
    return write_file(port, path, NULL, 0, data, size);
}

static int persist(int port, struct slot_state *s)
{
    if (!present(port, 0)) {
        s->mounted = 0; /* Reboot to bind another physical card. */
        return 0;
    }
    if (s->active < 0) finish(mcMkDir(port, 0, DIR));
    int bank = s->active == 0 ? 1 : 0;
    unsigned serial = s->generation + 1;
    unsigned header[3] __attribute__((aligned(64))) = {
        0x31583341, serial, checksum(serial, s->dirty)
    };
    unsigned verified;
    if (!write_file(port, bank_path[bank], header, sizeof header, s->dirty, SIZE) ||
        read_bank(port, bank, &verified) != 0 || verified != serial ||
        memcmp(scratch, s->dirty, SIZE) != 0) return 0;
    s->active = bank;
    s->generation = serial;
    s->desired_icon = card_has_all_endings(scratch);
    s->icon_pending = s->installed_icon != s->desired_icon;
    return 1;
}

void card_store_save(int port, const u8 *image, u32 size)
{
    if ((unsigned)port >= 2 || size != SIZE) return;
    slots[port].dirty = image;
    slots[port].quiet = 0;
}

void card_store_tick(void)
{
    for (int port=0; port<2; ++port) {
        struct slot_state *s = &slots[port];
        if (!s->mounted || (!s->dirty && !s->icon_pending) || ++s->quiet < 30) continue;
        if (s->dirty) {
            if (persist(port, s)) s->dirty = NULL;
            else rt_log("card %d: save pending after storage failure\n", port+1);
        }
        if (!s->dirty && s->icon_pending) {
            const u8 *model = s->desired_icon ? ac3_raven : ac3_model;
            int size = s->desired_icon ? ac3_raven_end-ac3_raven : ac3_model_end-ac3_model;
            if (!present(port, 0)) s->mounted = 0;
            else if (install_asset(port, DIR "/upeo.icn", model, size) &&
                     install_asset(port, DIR "/icon.sys", ac3_browser, ac3_browser_end-ac3_browser)) {
                s->installed_icon = s->desired_icon;
                s->icon_pending = 0;
            } else s->installed_icon = -1;
        }
        s->quiet = 0;
    }
}

void card_store_note(int port, const char *what) { rt_log("card %d: %s\n", port+1, what); }
void card_store_set_path(int port, const char *path, int persist_flag)
{ (void)port; (void)path; (void)persist_flag; }

