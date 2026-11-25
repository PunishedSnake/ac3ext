/* Game file storage: finds the folder holding ACE3.BIN, ACE.BPB, ACE.SPB, ...
 *
 * Search order (first folder that has ACE3.BIN wins):
 *   1. a folder given on the command line (host harness / PCSX2 -gameargs)
 *   2. host:            PCSX2 HostFs (the ELF's folder)          [AC3_HOST_BOOT]
 *   3. mass:/AC3EXT/    USB mass storage on real hardware (USB stack loaded on demand)
 */
#include <string.h>
#include "ac3rt.h"

static char s_base[128];

static int has_exe(const char *base)
{
    char path[160];
    snprintf(path, sizeof path, "%sACE3.BIN", base);
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    fclose(f);
    return 1;
}

const char *storage_init(const char *override)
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
    snprintf(path, sizeof path, "%s%s", s_base, name);
    return fopen(path, mode);
}

FILE *storage_open(const char *name)
{
    char path[192];
    snprintf(path, sizeof path, "%s%s", s_base, name);
    return fopen(path, "rb");
}
