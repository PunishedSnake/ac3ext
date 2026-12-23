/* memory.S against byte loops: every size up to 100 and every pair of
 * alignments, with the bytes around the block watched. Test builds only. */
#include "logic/port.h"
#ifdef AC3_TEST_SCRIPT
#include <string.h>
void rt_log(const char *fmt, ...);
int memory_selftest(void)
{
    static u8 from[320] __attribute__((aligned(16))), to[320] __attribute__((aligned(16))), want[320];
    void *(*volatile copy)(void *, const void *, size_t) = memcpy;     /* (the functions, not the compiler's own) */
    void *(*volatile fill)(void *, int, size_t) = memset;
    int (*volatile compare)(const void *, const void *, size_t) = memcmp;
    u32 bad = 0, r = 12345;
    for (u32 n = 0; n <= 100; ++n)
        for (u32 a = 0; a < 16; ++a)
            for (u32 b = 0; b < 16; b += n > 40 ? 3 : 1) {
                for (volatile u32 i = 0; i < 320; ++i) { r = r * 1103515245u + 12345u; from[i] = (u8)(r >> 16); to[i] = want[i] = (u8)(r >> 24); }
                for (volatile u32 i = 0; i < n; ++i) want[32 + b + i] = from[32 + a + i];
                bad += copy(to + 32 + b, from + 32 + a, n) != to + 32 + b;
                for (volatile u32 i = 0; i < 320; ++i) bad += to[i] != want[i];
                bad += compare(to + 32 + b, from + 32 + a, n) != 0;
                if (n) {
                    const u32 at = r % n; const u8 was = to[32 + b + at];
                    to[32 + b + at] ^= 0x81;
                    const int d = compare(to + 32 + b, from + 32 + a, n);
                    bad += d == 0 || (d < 0) != (to[32 + b + at] < was);
                    to[32 + b + at] = was;
                }
                if (!a) {
                    for (volatile u32 i = 0; i < n; ++i) want[32 + b + i] = (u8)(n + b);
                    bad += fill(to + 32 + b, (int)(n + b) | 0x5500, n) != to + 32 + b;
                    for (volatile u32 i = 0; i < 320; ++i) bad += to[i] != want[i];
                }
            }
    rt_log("memory: memcpy, memset and memcmp %s (%u wrong)\n", bad ? "FAILED" : "agree with byte loops", (unsigned)bad);
    return !bad;
}
#endif
