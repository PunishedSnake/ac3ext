#ifndef AC3_FLIGHT_ASSIST_H
#define AC3_FLIGHT_ASSIST_H

static inline unsigned rudder_autopilot(unsigned bits, int enabled)
{
    if (enabled && (bits & 0x60000000u) == 0x60000000u)
        return (bits & ~0x60000000u) | 0x80000000u;
    return bits;
}

/* Return zero outside a burst, otherwise pitch authority in Q12. */
enum { HG_FULL = 45, HG_TAPER = 15, HG_TOTAL = HG_FULL + HG_TAPER };
static inline int highg_step(unsigned *ticks, int mode, int chord, int pull, int stall)
{
    if (!mode || !chord || pull < 1024) { *ticks = 0; return 0; }
    if (stall || (mode != 2 && *ticks >= HG_TOTAL)) return 0;
    /* Exactly 45 ticks at peak and 15 strictly lower positive samples. */
    const unsigned left = mode == 2 || *ticks < HG_FULL ? HG_TAPER + 1 : HG_TOTAL - *ticks;
    if (*ticks < HG_TOTAL) ++*ticks;
    return 4096 + (1843 * left + 8) / (HG_TAPER + 1);
}
#endif
