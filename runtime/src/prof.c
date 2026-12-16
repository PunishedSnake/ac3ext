/* Lightweight frame profiler: time in rasterisation, present and VSync wait,
 * the rest is game code (recompiled guest + devices). Printed every 60 frames. */
#include "ac3rt.h"
#include "devices.h"
#include <stdlib.h>
#include <string.h>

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
                       - s_acc[PROF_MDEC] - s_acc[PROF_UPLOAD] - s_acc[PROF_GSB] - s_acc[PROF_SPU] - s_acc[PROF_GTE];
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
#if !defined(_EE)
        { extern uint32_t g_gte_hist[64]; char b[200]; int o = 0;
          for (int k = 0; k < 64; k++) if (g_gte_hist[k]) { o += snprintf(b + o, sizeof b - o, " %02X:%u", k, g_gte_hist[k] / 60); g_gte_hist[k] = 0; if (o > 180) break; }
          rt_log("prof: gte per frame%s\n", b); }
#endif
#ifdef AC3_PROF_DETAIL
        { extern uint32_t g_gte_cyc[66], g_gte_cnt[66]; char b[400]; int o = 0;
          for (int k = 0; k < 66; k++) if (g_gte_cnt[k]) { o += snprintf(b + o, sizeof b - o, " %02X:%lux%lu", k, (unsigned long)(g_gte_cnt[k] / 60), (unsigned long)(g_gte_cyc[k] / (g_gte_cnt[k] ? g_gte_cnt[k] : 1))); g_gte_cnt[k] = g_gte_cyc[k] = 0; if (o > 360) break; }
          rt_log("prof: gte ops/frame x ticks/op%s\n", b); }
        { extern uint32_t g_prof_links, g_gp0_cyc[8], g_gp0_cnt[8], g_ll_cyc;
          rt_log("prof: gp0 links/frame %lu, list ms %lu | misc %lux%lu poly %lux%lu line %lux%lu rect %lux%lu copy %lux%lu env %lux%lu (n/frame x cyc)\n",
                 (unsigned long)(g_prof_links / 60), (unsigned long)(g_ll_cyc / TICKS_PER_MS),
                 (unsigned long)(g_gp0_cnt[0] / 60), (unsigned long)(g_gp0_cyc[0] / (g_gp0_cnt[0] ? g_gp0_cnt[0] : 1)),
                 (unsigned long)(g_gp0_cnt[1] / 60), (unsigned long)(g_gp0_cyc[1] / (g_gp0_cnt[1] ? g_gp0_cnt[1] : 1)),
                 (unsigned long)(g_gp0_cnt[2] / 60), (unsigned long)(g_gp0_cyc[2] / (g_gp0_cnt[2] ? g_gp0_cnt[2] : 1)),
                 (unsigned long)(g_gp0_cnt[3] / 60), (unsigned long)(g_gp0_cyc[3] / (g_gp0_cnt[3] ? g_gp0_cnt[3] : 1)),
                 (unsigned long)(g_gp0_cnt[4] / 60), (unsigned long)(g_gp0_cyc[4] / (g_gp0_cnt[4] ? g_gp0_cnt[4] : 1)),
                 (unsigned long)(g_gp0_cnt[5] / 60), (unsigned long)(g_gp0_cyc[5] / (g_gp0_cnt[5] ? g_gp0_cnt[5] : 1)));
          g_prof_links = g_ll_cyc = 0; for (int i = 0; i < 8; i++) g_gp0_cyc[i] = g_gp0_cnt[i] = 0; }
        { extern uint32_t g_mdec_cyc[4], g_mdec_cnt[4];
          if (g_mdec_cnt[0]) rt_log("prof: mdec blocks/frame %lu x %lu cyc (idct %lu x %lu), macroblocks %lu x colour %lu cyc\n",
              (unsigned long)(g_mdec_cnt[0] / 60), (unsigned long)(g_mdec_cyc[0] / g_mdec_cnt[0]),
              (unsigned long)(g_mdec_cnt[1] / 60), (unsigned long)(g_mdec_cnt[1] ? g_mdec_cyc[1] / g_mdec_cnt[1] : 0),
              (unsigned long)(g_mdec_cnt[2] / 60), (unsigned long)(g_mdec_cnt[2] ? g_mdec_cyc[2] / g_mdec_cnt[2] : 0));
          for (int i = 0; i < 4; i++) g_mdec_cyc[i] = g_mdec_cnt[i] = 0; }
#endif
        rt_log("prof: detail mdec %llu upload %llu gs-build %llu spu %llu gte %llu (ms)\n",
               (unsigned long long)(s_acc[PROF_MDEC] / TICKS_PER_MS), (unsigned long long)(s_acc[PROF_UPLOAD] / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_GSB] / TICKS_PER_MS), (unsigned long long)(s_acc[PROF_SPU] / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_GTE] / TICKS_PER_MS));
        rt_log("prof: 60 frames in %llu ms | game %llu raster %llu present %llu vsync-wait %llu (ms) | per frame: %lu dispatches, %lu edges, %lu gp0 words, %lu idle skips\n",
               (unsigned long long)(s_total / TICKS_PER_MS), (unsigned long long)(other / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_RASTER] / TICKS_PER_MS), (unsigned long long)(s_acc[PROF_PRESENT] / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_VSYNC_WAIT] / TICKS_PER_MS),
               (unsigned long)(g_prof_dispatches / 60), (unsigned long)(g_prof_edges / 60), (unsigned long)(g_prof_gp0 / 60),
               (unsigned long)(g_idle_skips / 60));
#ifdef AC3_TEST_SCRIPT
        {   extern uint32_t g_gs_run_hits __attribute__((weak)), g_gs_run_misses __attribute__((weak));
            if (&g_gs_run_hits && s_frames % 600 == 0) {
                rt_log("prof: state runs %lu of %lu primitives per frame\n", (unsigned long)(g_gs_run_hits / 600),
                       (unsigned long)((g_gs_run_hits + g_gs_run_misses) / 600));
                g_gs_run_hits = g_gs_run_misses = 0;
                extern uint32_t g_gs_clut_loads __attribute__((weak)), g_gs_clut_slow __attribute__((weak));
                rt_log("prof: palettes looked up slowly %lu, loaded %lu per frame\n", (unsigned long)(g_gs_clut_slow / 600),
                       (unsigned long)(g_gs_clut_loads / 600));
                g_gs_clut_loads = g_gs_clut_slow = 0;
                extern uint32_t g_gte_op_count[64] __attribute__((weak));
                if (g_gte_op_count) {
                    char line[400]; int n = 0;
                    for (int op = 0; op < 64; op++)
                        if (g_gte_op_count[op] / 600) n += snprintf(line + n, sizeof line - n, " %02X:%lu", op, (unsigned long)(g_gte_op_count[op] / 600));
                    line[n] = 0;
                    rt_log("prof: GTE ops per frame:%s\n", line);
                    extern uint32_t g_gte_site[512][3] __attribute__((weak));
                    if (g_gte_site) for (int k = 0; k < 512; k++)
                        if (g_gte_site[k][2] / 600) rt_log("prof: GTE site %08lX op %02lX %lu\n", (unsigned long)g_gte_site[k][0], (unsigned long)g_gte_site[k][1], (unsigned long)(g_gte_site[k][2] / 600));
                    if (g_gte_site) memset(g_gte_site, 0, sizeof(uint32_t) * 512 * 3);
                    for (int op = 0; op < 64; op++) g_gte_op_count[op] = 0;
                }
            }
        }
#endif
        if (s_frames % 300 == 0) prof_pc_dump();
        g_prof_dispatches = g_prof_edges = g_prof_gp0 = 0; g_idle_skips = 0;
        s_total = 0;
        for (int i = 0; i < PROF_COUNT; i++) s_acc[i] = 0;
    }
}

/* ---- guest PC sampling (EE, build with PROF_PC=1) ----
 * Generated code notes each block edge's guest PC in g_prof_pc; TIM0 at ~4 kHz
 * samples it into a histogram of 64-byte guest-code buckets, and also samples
 * g_prof_where (non-zero while runtime services run: GTE, SPU, GS build...).
 * prof_pc_dump() prints the hottest buckets. */
#if defined(_EE) && defined(AC3_PROF_PC)
#include <kernel.h>
#include <timer.h>
volatile uint32_t g_prof_pc, g_prof_where;
#define PC_BUCKETS (0x200000u >> 6)
static uint16_t *s_hist;
static uint32_t s_samples, s_where[16];

static int tim0_handler(int cause)
{
    (void)cause;
    uint32_t b = (g_prof_pc & 0x1FFFFFu) >> 6;
    if (s_hist[b] != 0xFFFF) s_hist[b]++;
    s_where[g_prof_where & 15]++;
    s_samples++;
    *T0_MODE |= (1 << 10);                       /* clear the compare flag */
    ExitHandler();
    return 0;
}

void prof_pc_init(void)
{
    s_hist = (uint16_t *)calloc(PC_BUCKETS, 2);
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
    rt_log("pcprof: %lu samples; where: guest %lu gte %lu spu %lu gsb %lu gp0 %lu irq %lu cd %lu audio-out %lu idct %lu mdec-color %lu mdec-other %lu isr %lu\n", (unsigned long)s_samples,
           (unsigned long)s_where[0], (unsigned long)s_where[1], (unsigned long)s_where[2], (unsigned long)s_where[3],
           (unsigned long)s_where[4], (unsigned long)s_where[5], (unsigned long)s_where[6], (unsigned long)s_where[7], (unsigned long)s_where[8], (unsigned long)s_where[9], (unsigned long)s_where[10], (unsigned long)s_where[11]);
    for (int k = 0; k < 40; k++) {
        uint32_t best = 0, bi = 0;
        for (uint32_t i = 0; i < PC_BUCKETS; i++) if (s_hist[i] > best) { best = s_hist[i]; bi = i; }
        if (!best) break;
        rt_log("pcprof %08lX %lu\n", (unsigned long)(0x80000000u + bi * 64), (unsigned long)best);
        s_hist[bi] = 0;
    }
    for (uint32_t i = 0; i < PC_BUCKETS; i++) s_hist[i] = 0;
    for (int i = 0; i < 16; i++) s_where[i] = 0;
    s_samples = 0;
}
#else
void prof_pc_init(void) {}
void prof_pc_dump(void) {}
#endif
