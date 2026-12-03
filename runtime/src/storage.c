/* Game file storage: finds the folder holding ACE3.BIN, ACE.BPB, ACE.SPB, ...
 *
 * Search order (first folder that has ACE3.BIN wins):
 *   1. a folder given on the command line (host harness / PCSX2 -gameargs)
 *   2. host:            PCSX2 HostFs (the ELF's folder)          [AC3_HOST_BOOT]
 *   3. cdrom0:\         the disc, when the ELF was booted from it (a burned
 *                       DVD, or OPL from its HDD / USB / SMB image: the image
 *                       tools/resub_build.py --image writes). ISO9660 names:
 *                       "LANG/X.DLT" is opened as cdrom0:\LANG\X.DLT;1, and
 *                       the disc is read-only (storage_read_only()).
 *   4. mass:/AC3EXT/    USB mass storage on real hardware (USB stack loaded on demand)
 */
#include <string.h>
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
