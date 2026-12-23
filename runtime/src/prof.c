/* Lightweight frame profiler: time in the draw list's walk, present and VSync
 * wait; the rest is the game's code. Printed every 60 frames. */
#include "ac3rt.h"
#include "devices.h"

#ifdef _EE
uint32_t prof_now(void) { uint32_t c; __asm__ volatile("mfc0 %0, $9" : "=r"(c)); return c; }
#define TICKS_PER_MS 294912u
#else
#include <time.h>
uint32_t prof_now(void) { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint32_t)(ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec); }
#define TICKS_PER_MS 1000000u
#endif

static uint64_t s_acc[PROF_COUNT];
uint32_t g_prof_gp0, g_gs_readbacks;
static uint32_t s_frame_start, s_frames;
static uint64_t s_total;

void prof_add(int bucket, uint32_t start) { s_acc[bucket] += (uint32_t)(prof_now() - start); }

void prof_frame(void)
{
    const uint32_t now = prof_now();
    if (s_frames) s_total += (uint32_t)(now - s_frame_start);
    s_frame_start = now;
    if (++s_frames % 60 || !s_total) return;
    const uint64_t other = s_total - s_acc[PROF_RASTER] - s_acc[PROF_PRESENT] - s_acc[PROF_VSYNC_WAIT]
                         - s_acc[PROF_MDEC] - s_acc[PROF_UPLOAD] - s_acc[PROF_GSB] - s_acc[PROF_SPU];
    #define MS(i) ((unsigned)(s_acc[i] / TICKS_PER_MS))
    rt_log("prof: 60 frames in %u ms | game %u raster %u present %u vsync-wait %u mdec %u upload %u gs-build %u spu %u (ms) | per frame: %lu gp0 words, %lu GS tile readbacks\n",
           (unsigned)(s_total / TICKS_PER_MS), (unsigned)(other / TICKS_PER_MS), MS(PROF_RASTER), MS(PROF_PRESENT), MS(PROF_VSYNC_WAIT),
           MS(PROF_MDEC), MS(PROF_UPLOAD), MS(PROF_GSB), MS(PROF_SPU), (unsigned long)(g_prof_gp0 / 60), (unsigned long)(g_gs_readbacks / 60));
    #undef MS
#ifdef AC3_TEST_SCRIPT
    extern uint32_t g_gs_run_hits __attribute__((weak)), g_gs_run_misses __attribute__((weak));
    extern uint32_t g_gs_clut_loads __attribute__((weak)), g_gs_clut_slow __attribute__((weak));
    if (&g_gs_run_hits && s_frames % 600 == 0) {
        rt_log("prof: state runs %lu of %lu primitives per frame; palettes looked up slowly %lu, loaded %lu\n", (unsigned long)(g_gs_run_hits / 600),
               (unsigned long)((g_gs_run_hits + g_gs_run_misses) / 600), (unsigned long)(g_gs_clut_slow / 600), (unsigned long)(g_gs_clut_loads / 600));
        g_gs_run_hits = g_gs_run_misses = g_gs_clut_loads = g_gs_clut_slow = 0;
    }
#endif
    g_prof_gp0 = g_gs_readbacks = 0;
    s_total = 0;
    for (int i = 0; i < PROF_COUNT; i++) s_acc[i] = 0;
}
