/*
 * platform/ps2/pcprof.c - statistical profiler for the native build.
 *
 * make -f Makefile.native PROF_NATIVE=1: timer 0 interrupts the EE at about
 * 4 kHz and the handler bins the interrupted PC (COP0 EPC) into 64-byte
 * buckets of the program's code. pcprof_dump() logs the hottest buckets;
 * tools/prof/symbolize.py turns them into functions with the ELF's symbols.
 * Without PROF_NATIVE both functions are empty.
 */
#include "ac3/types.h"
#include "ac3/zone.h"
#include <stdio.h>

#if defined(_EE) && defined(AC3_PROF_NATIVE)
#include <kernel.h>
#include <timer.h>

void rt_log(const char *fmt, ...);
extern char _ftext[], _etext[];

#define MAX_BUCKETS 0x20000          /* 8 MB of code */
static u16 s_hist[MAX_BUCKETS];
static u32 s_base, s_buckets, s_samples, s_outside, s_last_out;

static int tim0_handler(int cause)
{
    (void)cause;
    u32 epc;
    __asm__ volatile("mfc0 %0, $14" : "=r"(epc));
    const u32 b = (epc - s_base) >> 6;
    if (b < s_buckets) { if (s_hist[b] != 0xFFFF) s_hist[b]++; }
    else { s_outside++; s_last_out = epc; }
    s_samples++;
    *T0_MODE |= (1 << 10);                       /* clear the compare flag */
    ExitHandler();
    return 0;
}

void pcprof_init(void)
{
    s_base = (u32)_ftext & ~63u;
    s_buckets = ((u32)_etext - s_base + 63) >> 6;
    if (s_buckets > MAX_BUCKETS) s_buckets = MAX_BUCKETS;
    *T0_MODE = 0;
    *T0_COUNT = 0;
    AddIntcHandler(INTC_TIM0, tim0_handler, 0);
    EnableIntc(INTC_TIM0);
    /* BUSCLK/16 = 9.216 MHz, reset and interrupt on compare: 4 kHz */
    *T0_COMP = 2304;
    *T0_MODE = 1 | (1 << 6) | (1 << 7) | (1 << 8);
    rt_log("pcprof: %u buckets from %08X\n", (unsigned)s_buckets, (unsigned)s_base);
}

u64 g_zone_cycles[Z_COUNT];
u32 g_zone_packet_bytes[Z_COUNT];
u32 g_zone_packet_range[Z_COUNT][2];
u32 g_zone_subpx[Z_COUNT][3];   /* polygons: all, some, none vertices with fractions */
u32 g_zone_calls[Z_COUNT];
static const char *const zone_names[Z_COUNT] = {
    "tick", "draw", "effects", "segments", "models", "world", "terrain", "far", "sky",
    "hud", "messages", "face", "cockpit", "gpu-list", "gte", "spu", "present", "view",
    "t-list", "t-project", "t-polys", "t-patch",
    "g-poly", "g-state", "g-tex", "g-sync", "g-flush", "g-rect", "g-exec", "g-look", "g-emit", "g-mark", "g-native", "g-clut", "n-pre", "n-emit", "n-page", "g-hook", "g-walk", "g-vut", "g-vuf" };

void pcprof_dump(void)
{
    {   /* zones: ms per field over the last 600 fields */
        char line[1024];
        int n = 0;
        for (int z = 0; z < Z_COUNT; z++) {
            const u32 us100 = (u32)(g_zone_cycles[z] / 600 / 2949);   /* 0.01 ms */
            if (!g_zone_calls[z]) continue;
            n += snprintf(line + n, sizeof line - n, " %s %u.%02u/%u", zone_names[z], (unsigned)(us100 / 100), (unsigned)(us100 % 100),
                          (unsigned)(g_zone_calls[z] / 600));
            g_zone_cycles[z] = 0; g_zone_calls[z] = 0;
            if (n > 300) { rt_log("zones (ms/field):%s\n", line); n = 0; line[0] = 0; }   /* (the log's line limit) */
        }
        if (n) rt_log("zones (ms/field):%s\n", line);
        n = 0;
        for (int z = 0; z < Z_COUNT; z++) {
            if (!g_zone_packet_bytes[z]) continue;
            n += snprintf(line + n, sizeof line - n, " %s %u", zone_names[z], (unsigned)(g_zone_packet_bytes[z] / 600));
            g_zone_packet_bytes[z] = 0;
        }
        rt_log("PS1 packet bytes/field:%s\n", line);
        {   /* emulated primitives by the pass that made them, and by kind */
            extern u32 g_exec_by_pass[Z_COUNT + 1][2], g_exec_by_op[8][2];
            static const char *const kinds[8] = { "misc", "tri", "quad", "line", "rect", "vram", "env", "?" };
            n = 0;
            for (int z = 0; z <= Z_COUNT; z++) {
                if (!g_exec_by_pass[z][1]) continue;
                const u32 us100 = g_exec_by_pass[z][0] / 600 / 2949;
                n += snprintf(line + n, sizeof line - n, " %s %u.%02u/%u", z < Z_COUNT ? zone_names[z] : "other",
                              (unsigned)(us100 / 100), (unsigned)(us100 % 100), (unsigned)(g_exec_by_pass[z][1] / 600));
                g_exec_by_pass[z][0] = g_exec_by_pass[z][1] = 0;
            }
            rt_log("exec by pass:%s\n", line);
            n = 0;
            for (int c = 0; c < 8; c++) {
                if (!g_exec_by_op[c][1]) continue;
                const u32 us100 = g_exec_by_op[c][0] / 600 / 2949;
                n += snprintf(line + n, sizeof line - n, " %s %u.%02u/%u", kinds[c], (unsigned)(us100 / 100), (unsigned)(us100 % 100), (unsigned)(g_exec_by_op[c][1] / 600));
                g_exec_by_op[c][0] = g_exec_by_op[c][1] = 0;
            }
            rt_log("exec by kind:%s\n", line);
        }
        n = 0;
        for (int z = 0; z < Z_COUNT; z++) {
            const u32 *c = g_zone_subpx[z];
            if (!(c[0] | c[1] | c[2])) continue;
            n += snprintf(line + n, sizeof line - n, " %s %u/%u/%u", zone_names[z], (unsigned)(c[0] / 600), (unsigned)(c[1] / 600), (unsigned)(c[2] / 600));
            g_zone_subpx[z][0] = g_zone_subpx[z][1] = g_zone_subpx[z][2] = 0;
        }
        rt_log("sub-pixel polygons/field (all/some/none):%s\n", line);
    }
    if (!s_samples) return;
    rt_log("pcprof: %u samples, %u outside the program (last %08X)\n", (unsigned)s_samples, (unsigned)s_outside, (unsigned)s_last_out);
    u32 bucket[60], hits[60];
    int used = 0;
    for (u32 i = 0; i < s_buckets; i++) {
        u32 count = s_hist[i];
        s_hist[i] = 0;
        if (!count || (used == 60 && count <= hits[59])) continue;
        int j = used < 60 ? used++ : 59;
        while (j && hits[j - 1] < count) {
            hits[j] = hits[j - 1];
            bucket[j] = bucket[j - 1];
            j--;
        }
        hits[j] = count;
        bucket[j] = i;
    }
    for (int j = 0; j < used; j++)
        rt_log("pcprof %08X %u\n", (unsigned)(s_base + bucket[j] * 64), (unsigned)hits[j]);
    s_samples = s_outside = 0;
}
#else
void pcprof_init(void) {}
void pcprof_dump(void) {}
#endif
