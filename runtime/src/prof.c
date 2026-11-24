/* Lightweight frame profiler: time in rasterisation, present and VSync wait,
 * the rest is game code (recompiled guest + devices). Printed every 60 frames. */
#include "ac3rt.h"
#include "devices.h"
#include <stdlib.h>

#ifdef _EE
uint32_t prof_now(void) { uint32_t c; __asm__ volatile("mfc0 %0, $9" : "=r"(c)); return c; }
#define TICKS_PER_MS 294912u
#else
#include <time.h>
uint32_t prof_now(void) { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint32_t)(ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec); }
#define TICKS_PER_MS 1000000u
#endif

static uint64_t s_acc[PROF_COUNT];
uint32_t g_prof_dispatches, g_prof_edges, g_prof_gp0, g_gs_readbacks;
extern uint32_t g_idle_skips;
static uint32_t s_frame_start, s_frames;
static uint64_t s_total;

void prof_add(int bucket, uint32_t start) { s_acc[bucket] += (uint32_t)(prof_now() - start); }

void prof_frame(void)
{
    uint32_t now = prof_now();
    if (s_frames) s_total += (uint32_t)(now - s_frame_start);
    s_frame_start = now;
    if (++s_frames % 60 == 0 && s_total) {
        uint64_t other = s_total - s_acc[PROF_RASTER] - s_acc[PROF_PRESENT] - s_acc[PROF_VSYNC_WAIT]
                       - s_acc[PROF_MDEC] - s_acc[PROF_UPLOAD] - s_acc[PROF_GSB] - s_acc[PROF_SPU];
        extern uint32_t g_gate_slow, g_gate_crc_bytes;
        { rt_log("prof: gate slow %lu crc-bytes %lu per frame, %lu GS tile readbacks\n", (unsigned long)(g_gate_slow / 60), (unsigned long)(g_gate_crc_bytes / 60), (unsigned long)g_gs_readbacks); g_gs_readbacks = 0; }
        g_gate_slow = g_gate_crc_bytes = 0;
#if defined(AC3_TRACE) && !defined(_EE)
        { extern uint32_t g_touch_hist[]; extern CPUState *g_rt_cpu; static uint32_t n;
          if (++n % 50 == 0) for (int k = 0; k < 6; k++) { uint32_t best = 0, bi = 0;
              for (uint32_t i = 0; i < 32768; i++) if (g_touch_hist[i] > best) { best = g_touch_hist[i]; bi = i; }
              if (!best) break;
              rt_log("touch: line %08X x%u\n", 0x80000000u + bi * 64, best); g_touch_hist[bi] = 0; }
          if (n % 50 == 0) for (uint32_t i = 0; i < 32768; i++) g_touch_hist[i] = 0; }
#endif
        rt_log("prof: detail mdec %llu upload %llu gs-build %llu spu %llu (ms)\n",
               (unsigned long long)(s_acc[PROF_MDEC] / TICKS_PER_MS), (unsigned long long)(s_acc[PROF_UPLOAD] / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_GSB] / TICKS_PER_MS), (unsigned long long)(s_acc[PROF_SPU] / TICKS_PER_MS));
        rt_log("prof: 60 frames in %llu ms | game %llu raster %llu present %llu vsync-wait %llu (ms) | per frame: %lu dispatches, %lu edges, %lu gp0 words, %lu idle skips\n",
               (unsigned long long)(s_total / TICKS_PER_MS), (unsigned long long)(other / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_RASTER] / TICKS_PER_MS), (unsigned long long)(s_acc[PROF_PRESENT] / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_VSYNC_WAIT] / TICKS_PER_MS),
               (unsigned long)(g_prof_dispatches / 60), (unsigned long)(g_prof_edges / 60), (unsigned long)(g_prof_gp0 / 60),
               (unsigned long)(g_idle_skips / 60));
        if (s_frames % 300 == 0) prof_pc_dump();
        g_prof_dispatches = g_prof_edges = g_prof_gp0 = 0; g_idle_skips = 0;
        s_total = 0;
        for (int i = 0; i < PROF_COUNT; i++) s_acc[i] = 0;
    }
}

/* ---- PC sampling (EE, build with PROF_PC=1) ----
 * TIM0 interrupts at ~4 kHz; the handler reads COP0 EPC (the interrupted PC)
 * into a histogram of 64-byte buckets over .text. prof_pc_dump() prints the
 * hottest buckets; tools/prof_map.py maps them to functions with nm. */
#if defined(_EE) && defined(AC3_PROF_PC)
#include <kernel.h>
#include <timer.h>
extern char _ftext[], _etext[];
static uint16_t *s_hist;
static uint32_t s_buckets, s_samples, s_last_epc[4];

static uint32_t s_probe[96], s_probe_sp, s_probed;
static int tim0_handler(int cause)
{
    (void)cause;
    uint32_t epc, sp;
    __asm__ volatile("mfc0 %0, $14" : "=r"(epc));
    __asm__ volatile("move %0, $sp" : "=r"(sp));
    if (s_samples == 1000 && !s_probed) {
        s_probed = 1; s_probe_sp = sp;
        for (int i = 0; i < 96; i++) s_probe[i] = ((volatile uint32_t *)(sp & ~3u))[i];
    }
    uint32_t b = (epc - (uint32_t)_ftext) >> 6;
    if (b < s_buckets && s_hist[b] != 0xFFFF) s_hist[b]++;
    s_last_epc[s_samples & 3] = epc;
    s_samples++;
    *T0_MODE |= (1 << 10);                       /* clear the compare flag */
    ExitHandler();
    return 0;
}

void prof_pc_init(void)
{
    s_buckets = (uint32_t)(_etext - _ftext) >> 6;
    s_hist = (uint16_t *)calloc(s_buckets, 2);
    if (!s_hist) return;
    *T0_MODE = 0;
    *T0_COUNT = 0;
    AddIntcHandler(INTC_TIM0, tim0_handler, 0);
    EnableIntc(INTC_TIM0);
    /* CLKS=1 (BUSCLK/16 = 9.216 MHz), ZRET (reset on compare), CUE (count), CMPE (irq on compare) */
    *T0_COMP = 2304;                              /* 9.216 MHz / 2304 = 4 kHz */
    *T0_MODE = 1 | (1 << 6) | (1 << 7) | (1 << 8);
}

void prof_pc_dump(void)
{
    if (!s_hist || !s_samples) return;
    rt_log("pcprof: %lu samples, text %08lX, last epc %08lX %08lX %08lX %08lX\n", (unsigned long)s_samples, (unsigned long)(uint32_t)_ftext,
           (unsigned long)s_last_epc[0], (unsigned long)s_last_epc[1], (unsigned long)s_last_epc[2], (unsigned long)s_last_epc[3]);
    if (s_probed == 1) {
        s_probed = 2;
        rt_log("pcprobe sp %08lX\n", (unsigned long)s_probe_sp);
        for (int i = 0; i < 96; i += 8)
            rt_log("pcprobe +%03X: %08lX %08lX %08lX %08lX %08lX %08lX %08lX %08lX\n", i * 4,
                   (unsigned long)s_probe[i], (unsigned long)s_probe[i+1], (unsigned long)s_probe[i+2], (unsigned long)s_probe[i+3],
                   (unsigned long)s_probe[i+4], (unsigned long)s_probe[i+5], (unsigned long)s_probe[i+6], (unsigned long)s_probe[i+7]);
    }
    for (int k = 0; k < 60; k++) {
        uint32_t best = 0, bi = 0;
        for (uint32_t i = 0; i < s_buckets; i++) if (s_hist[i] > best) { best = s_hist[i]; bi = i; }
        if (!best) break;
        rt_log("pcprof %08lX %lu\n", (unsigned long)((uint32_t)_ftext + bi * 64), (unsigned long)best);
        s_hist[bi] = 0;
    }
    for (uint32_t i = 0; i < s_buckets; i++) s_hist[i] = 0;
    s_samples = 0;
}
#else
void prof_pc_init(void) {}
void prof_pc_dump(void) {}
#endif
