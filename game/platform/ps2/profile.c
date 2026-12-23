/*
 * platform/ps2/profile.c - how often each block of the program ran, for the
 * compiler (make PROFILE=gen; docs/BUILDING.md, "The profile").
 *
 * The counters are GCC's own (-fprofile-generate). At a field listed in
 * VRAMDUMP.TXT they are written as PROFILE_<field>.BIN, a stream that
 * gcov-tool takes apart again (tools/profile.py).
 */
#ifdef AC3_PROFILE_GEN
#include <gcov.h>
#include <stdio.h>
#include <stdlib.h>

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);

extern const struct gcov_info *const __gcov_info_start[], *const __gcov_info_end[];     /* (ac3.ld) */

static void put(const void *data, unsigned n, void *file) { fwrite(data, 1, n, file); }
static void put_name(const char *name, void *file) { __gcov_filename_to_gcfn(name, put, file); }
static void *room(unsigned n, void *file) { (void)file; return malloc(n); }

void profile_write(unsigned n)
{
    char name[32];
    snprintf(name, sizeof name, "PROFILE_%u.BIN", n);
    FILE *f = storage_open_mode(name, "wb");
    if (!f) return;
    for (const struct gcov_info *const *i = __gcov_info_start; i < __gcov_info_end; ++i) __gcov_info_to_gcda(*i, put_name, put, room, f);
    fclose(f);
    rt_log("profile: %u files' counters written\n", (unsigned)(__gcov_info_end - __gcov_info_start));
}
#endif
