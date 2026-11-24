/* Lightweight frame profiler: time in rasterisation, present and VSync wait,
 * the rest is game code (recompiled guest + devices). Printed every 60 frames. */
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
uint32_t g_prof_dispatches, g_prof_edges, g_prof_gp0;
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
        uint64_t other = s_total - s_acc[PROF_RASTER] - s_acc[PROF_PRESENT] - s_acc[PROF_VSYNC_WAIT];
        rt_log("prof: 60 frames in %llu ms | game %llu raster %llu present %llu vsync-wait %llu (ms) | per frame: %lu dispatches, %lu edges, %lu gp0 words, %lu idle skips\n",
               (unsigned long long)(s_total / TICKS_PER_MS), (unsigned long long)(other / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_RASTER] / TICKS_PER_MS), (unsigned long long)(s_acc[PROF_PRESENT] / TICKS_PER_MS),
               (unsigned long long)(s_acc[PROF_VSYNC_WAIT] / TICKS_PER_MS),
               (unsigned long)(g_prof_dispatches / 60), (unsigned long)(g_prof_edges / 60), (unsigned long)(g_prof_gp0 / 60),
               (unsigned long)(g_idle_skips / 60));
        g_prof_dispatches = g_prof_edges = g_prof_gp0 = 0; g_idle_skips = 0;
        s_total = 0;
        for (int i = 0; i < PROF_COUNT; i++) s_acc[i] = 0;
    }
}
