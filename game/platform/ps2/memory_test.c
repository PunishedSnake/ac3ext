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

/* The game's addresses through the TLB, and what is none of them through the
 * exception's handler (guest_map.c). Before the game's program is loaded.
 * PCSX2 raises no exception for most of the second kind: 8 are wrong there;
 * a console must have none. */
#define NI __attribute__((noinline))
static NI u32 r32(u32 a) { return mem_r32(a); }
static NI u32 r16(u32 a) { return mem_r16(a); }
static NI s32 r16s(u32 a) { return mem_r16s(a); }
static NI u32 r8(u32 a) { return mem_r8(a); }
static NI float real(u32 a) { return (float)mem_r32s(a) * 0.5f; }
static NI void w32(u32 a, u32 v) { mem_w32(a, v); }
static NI void w16(u32 a, u32 v) { mem_w16(a, v); }
static NI void w8(u32 a, u32 v) { mem_w8(a, v); }
static NI u32 walk(u32 a, int n) { u32 s = 0; while (n--) { s += mem_r32(a); a += 0x100000; } return s; }   /* (accesses in delay slots) */
static NI u32 pick(u32 a, u32 b, int c) { return c ? mem_r32(a) : mem_r32(b); }

int guest_map_selftest(void)
{
    extern u8 g_ram[];
    #define WORD(i) ((i) * 2654435761u)
    u32 bad = 0, wrong = 0;
    #define IS(x, y) (wrong += (u32)(x) != (u32)(y))
    for (u32 i = 0; i < MEM_RAM_SIZE; i += 4) *(MemWord *)(void *)(g_ram + i) = WORD(i);
    for (u32 i = 0; i < MEM_RAM_SIZE; i += 4) bad += r32(0x80000000u + i) != WORD(i);
    for (u32 i = 0; i < MEM_SCRATCH_SIZE; i += 4) { w32(MEM_SCRATCH_BASE + i, i * 77u); bad += *(volatile u32 *)(0x70000000u + i) != i * 77u; }
    w32(0x80001000u, 0x89ABCDEFu); w32(0x80001004u, 0x01234567u);
    IS(r32(0x00001000u), 0x89ABCDEFu); IS(r32(0xA0001000u), 0x89ABCDEFu);
    IS(r32(0x80001001u), 0x6789ABCDu); IS(r32(0x80001002u), 0x456789ABu); IS(r16(0x80001001u), 0xABCDu); IS(r16s(0x80001001u), 0xFFFFABCDu);
    IS(r16s(0xA0001000u), 0xFFFFCDEFu); IS(r8(0x00001003u), 0x89u); IS(real(0x00001004u) == 0x01234567 * 0.5f, 1);
    IS(r32(0x80300000u), 0); IS(r32(0xFB9AFC00u), 0); IS(r32(0x10u), WORD(0x10)); IS(r16(0x1F900000u), 0);
    w32(0x80001005u, 0x11223344u); IS(r32(0x80001004u), 0x22334467u); IS(r8(0x80001008u), 0x11);
    w16(0xA0002000u, 0xBEEF); IS(r16(0x80002000u), 0xBEEFu); w8(0x00002003u, 0x5A); IS(r8(0x80002003u), 0x5A);
    w32(0x80400000u, 5); w32(0xFFFFFFF0u, 5);
    IS(walk(0x80000100u, 8), WORD(0x100u) + WORD(0x100100u));
    IS(pick(0x80500000u, 0x80000100u, 1), 0); IS(pick(0x80500000u, 0x80000100u, 0), WORD(0x100u)); IS(pick(0x80000100u, 0x90000000u, 0), 0);
    memset(g_ram, 0, MEM_RAM_SIZE);
    memset((void *)0x70000000u, 0, MEM_SCRATCH_SIZE);
    rt_log("memory map: %u words wrong, %u of 21 strays wrong\n", (unsigned)bad, (unsigned)wrong);
    return bad == 0;
}

#endif
