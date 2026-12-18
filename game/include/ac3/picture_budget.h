#ifndef AC3_PICTURE_BUDGET_H
#define AC3_PICTURE_BUDGET_H
#include <stdint.h>

/* Keep this across profiling windows. The real endpoint always wins.
 * Reject a late pair immediately, then require a clean second after
 * repeated misses. The estimate excludes deliberate VSync idle. */
typedef struct {
    uint32_t submit, misses, clean, blocked, eligible;
    uint32_t tick, draw, continuous, late, pending;
} PictureBudget;

static inline uint32_t picture_active_ticks(uint32_t elapsed, uint32_t idle)
{
    return idle <= elapsed ? elapsed - idle : elapsed;
}

static inline void picture_budget_sample(PictureBudget *p, int continuous,
                                         uint32_t tick, uint32_t draw, int late)
{
    p->eligible = 0;
    if (!continuous) {
        p->clean = p->misses = 0;
        return;
    }
    /* At 294.912 MHz reserve the rest of each NTSC field for display,
     * devices and work outside the measured sections. */
    const uint32_t limit = 4423680u;
    if (late || tick >= limit || draw >= limit - tick || p->submit >= limit - tick - draw) {
        p->clean = 0;
        if (p->misses < 3) ++p->misses;
        if (p->misses == 3) p->blocked = 1;
        return;
    }
    if (p->clean < 30) ++p->clean;
    if (p->clean == 30) p->blocked = p->misses = 0;
    p->eligible = !p->blocked;
}
#endif
