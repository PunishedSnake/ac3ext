#ifndef AC3_CLOCK_H
#define AC3_CLOCK_H
/* AA. Interrupts only timestamp. A polled retirement can precede its
 * interrupt, or the next chain can finish first. Never impute either time. */
static volatile struct { uint32_t done, seq, serial, release, flips; } s_clock;

static void clock_wait(uint32_t seq, int pending, uint32_t serial, uint32_t flips,
                       uint32_t start, uint32_t ticks)
{
    ++ep_stats.waits;
    uint32_t gate = 0;
    if (pending) {
        ++ep_stats.gated;
        gate = s_clock.release - start;
        if (s_clock.flips != flips + 1 || gate > ticks) return;
        ++ep_stats.released;
        if (gate > ep_stats.gate_peak) ep_stats.gate_peak = gate;
        /* One hypothetical 50 us slice and 100 us reserve. No job dispatch. */
        if (gate >= 44237u) ++ep_stats.gate_slices;
    }
    const uint32_t before = s_clock.serial, dma = s_clock.done - start;
    if (before == serial || s_clock.seq != seq || before != s_clock.serial ||
        dma < gate || dma > ticks) return;
    ++ep_stats.dma_stamps;
    if (dma - gate > ep_stats.dma_peak) ep_stats.dma_peak = dma - gate;
    if (ticks - dma > ep_stats.resume_peak) ep_stats.resume_peak = ticks - dma;
}
#endif
