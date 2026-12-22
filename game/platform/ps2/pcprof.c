/* EE PC sampler. In the diagnostic build, PCPROF.CFG enables Timer 0.
 * PROF_NATIVE's existing software zones are independent of the interrupt. */
#include "ac3/types.h"
#include "ac3/zone.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef _EE
#include <kernel.h>
#include <timer.h>

void rt_log(const char *fmt, ...);
FILE *storage_open_mode(const char *name, const char *mode);
extern char _ftext[], _etext[];

#define MAX_BUCKETS 0x20000u
#define CHECK_TICKS 5898240u /* roughly 20 ms */
static volatile u16 *s_hist;
static u32 s_base, s_buckets;
static volatile u32 s_samples, s_outside, s_last_out;
static int s_handler = -1;
static volatile int s_check;
static struct { volatile u32 total, context, direct, last_context, last_direct; } s_probe[2];

#define CHECK_LOOP(F, LABEL) \
    extern char LABEL##_begin[], LABEL##_end[]; \
    __attribute__((noinline,noclone)) static void F(u32 ticks) \
    { \
        u32 start, now; \
        __asm__ volatile( \
            ".set push\n\t.set noreorder\n\t" \
            "mfc0 %0,$9\n\t" \
            ".globl " #LABEL "_begin\n\t" #LABEL "_begin:\n\t" \
            "mfc0 %1,$9\n\tnop\n\t" \
            "subu %1,%1,%0\n\tsltu %1,%1,%2\n\t" \
            "bnez %1," #LABEL "_begin\n\tnop\n\t" \
            ".globl " #LABEL "_end\n\t" #LABEL "_end:\n\t.set pop\n\t" \
            : "=&r"(start), "=&r"(now) : "r"(ticks) : "memory"); \
    }

CHECK_LOOP(check_a, ac3_pc_check_a)
CHECK_LOOP(check_b, ac3_pc_check_b)

static int in_range(u32 pc, u32 lo, u32 hi)
{
    return pc - lo < hi - lo;
}

static int tim0_handler(int cause, void *arg, void *addr)
{
    (void)cause;
    (void)arg;
    /* The SDK Timer 2 callback receives this same interrupted-PC argument. */
    const u32 pc = (u32)(uintptr_t)addr;
    const int which = s_check;
    if (which) {
        const int i = which - 1;
        const u32 lo = (u32)(uintptr_t)(i ? ac3_pc_check_b_begin : ac3_pc_check_a_begin);
        const u32 hi = (u32)(uintptr_t)(i ? ac3_pc_check_b_end : ac3_pc_check_a_end);
        u32 direct;
        __asm__ volatile("mfc0 %0,$14" : "=r"(direct));
        s_probe[i].total++;
        s_probe[i].context += in_range(pc, lo, hi);
        s_probe[i].direct += in_range(direct, lo, hi);
        s_probe[i].last_context = pc;
        s_probe[i].last_direct = direct;
    } else {
        const u32 b = (pc - s_base) >> 6;
        if (b < s_buckets) {
            if (s_hist[b] != 0xFFFF) s_hist[b]++;
        } else {
            s_outside++;
            s_last_out = pc;
        }
        s_samples++;
    }
    *T0_MODE |= 1u << 10;
    ExitHandler();
    return 0;
}

static void pcprof_disable(void)
{
    if (s_handler >= 0) {
        DisableIntc(INTC_TIM0);
        *T0_MODE = 0;
        RemoveIntcHandler(INTC_TIM0, s_handler);
        s_handler = -1;
    }
    free((void *)s_hist);
    s_hist = NULL;
}

void pcprof_init(void)
{
    FILE *marker = storage_open_mode("PCPROF.CFG", "rb");
    if (!marker) return;
    fclose(marker);
    if (*T0_MODE & (1u << 7)) {
        rt_log("pcprof: Timer 0 already running; sampler disabled\n");
        return;
    }
    s_base = (u32)(uintptr_t)_ftext & ~63u;
    s_buckets = ((u32)(uintptr_t)_etext - s_base + 63u) >> 6;
    if (s_buckets > MAX_BUCKETS) s_buckets = MAX_BUCKETS;
    s_hist = calloc(s_buckets, sizeof *s_hist);
    if (!s_hist) { rt_log("pcprof: no histogram memory\n"); return; }
    s_handler = AddIntcHandler2(INTC_TIM0, tim0_handler, 0, NULL);
    if (s_handler < 0) {
        pcprof_disable();
        rt_log("pcprof: Timer 0 handler registration failed\n");
        return;
    }
    *T0_MODE = (1u << 10) | (1u << 11);
    *T0_COUNT = 0;
    *T0_COMP = 2304;
    s_check = 1;
    *T0_MODE = 1u | (1u << 6) | (1u << 7) | (1u << 8);
    EnableIntc(INTC_TIM0);
    check_a(CHECK_TICKS);
    s_check = 2;
    check_b(CHECK_TICKS);
    DisableIntc(INTC_TIM0);
    s_check = 0;

    int passed = 1;
    for (int i = 0; i < 2; i++) {
        const u32 total = s_probe[i].total, hits = s_probe[i].context;
        if (hits < 4 || hits <= total / 2) passed = 0;
        rt_log("pcprof check %c: context %u/%u (last %08X), raw EPC %u/%u (last %08X)\n",
               'A' + i, hits, total, s_probe[i].last_context, s_probe[i].direct, total, s_probe[i].last_direct);
    }
    if (!passed) {
        pcprof_disable();
        rt_log("pcprof: calibration failed; no gameplay PC samples will be reported\n");
        return;
    }
    *T0_MODE |= 1u << 10;
    EnableIntc(INTC_TIM0);
    rt_log("pcprof: calibration passed; %u buckets from %08X\n", s_buckets, s_base);
}

#ifdef AC3_PROF_NATIVE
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

#endif

void pcprof_dump(void)
{
#ifdef AC3_PROF_NATIVE
    {   /* zones: ms per field over the last 600 fields */
        char line[1024];
        int n = 0;
        line[0] = 0;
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
        line[0] = 0;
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
        line[0] = 0;
            for (int z = 0; z <= Z_COUNT; z++) {
                if (!g_exec_by_pass[z][1]) continue;
                const u32 us100 = g_exec_by_pass[z][0] / 600 / 2949;
                n += snprintf(line + n, sizeof line - n, " %s %u.%02u/%u", z < Z_COUNT ? zone_names[z] : "other",
                              (unsigned)(us100 / 100), (unsigned)(us100 % 100), (unsigned)(g_exec_by_pass[z][1] / 600));
                g_exec_by_pass[z][0] = g_exec_by_pass[z][1] = 0;
            }
            rt_log("exec by pass:%s\n", line);
            n = 0;
        line[0] = 0;
            for (int c = 0; c < 8; c++) {
                if (!g_exec_by_op[c][1]) continue;
                const u32 us100 = g_exec_by_op[c][0] / 600 / 2949;
                n += snprintf(line + n, sizeof line - n, " %s %u.%02u/%u", kinds[c], (unsigned)(us100 / 100), (unsigned)(us100 % 100), (unsigned)(g_exec_by_op[c][1] / 600));
                g_exec_by_op[c][0] = g_exec_by_op[c][1] = 0;
            }
            rt_log("exec by kind:%s\n", line);
        }
        n = 0;
        line[0] = 0;
        for (int z = 0; z < Z_COUNT; z++) {
            const u32 *c = g_zone_subpx[z];
            if (!(c[0] | c[1] | c[2])) continue;
            n += snprintf(line + n, sizeof line - n, " %s %u/%u/%u", zone_names[z], (unsigned)(c[0] / 600), (unsigned)(c[1] / 600), (unsigned)(c[2] / 600));
            g_zone_subpx[z][0] = g_zone_subpx[z][1] = g_zone_subpx[z][2] = 0;
        }
        rt_log("sub-pixel polygons/field (all/some/none):%s\n", line);
    }
#endif
    if (s_handler < 0) return;
    DisableIntc(INTC_TIM0);
    if (!s_samples) { EnableIntc(INTC_TIM0); return; }
    rt_log("pcprof: %u samples, %u outside the program (last %08X)\n", (unsigned)s_samples, (unsigned)s_outside, (unsigned)s_last_out);
    /* Every bucket, for tools/prof/symbolize.py: a flat program's 60
     * fullest hold about a third of its samples. */
    {
        static unsigned window;
        char name[32];
        snprintf(name, sizeof name, "PCPROF_%02u.BIN", ++window);
        FILE *f = storage_open_mode(name, "wb");
        if (f) {
            const u32 head[4] = { s_base, s_buckets, s_samples, s_outside };
            fwrite(head, 1, sizeof head, f);
            fwrite((const void *)s_hist, sizeof *s_hist, s_buckets, f);
            fclose(f);
        }
    }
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
    *T0_MODE |= 1u << 10;
    EnableIntc(INTC_TIM0);
}
#else
void pcprof_init(void) {}
void pcprof_dump(void) {}
#endif
