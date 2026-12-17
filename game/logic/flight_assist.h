#ifndef AC3_FLIGHT_ASSIST_H
#define AC3_FLIGHT_ASSIST_H

static inline unsigned rudder_autopilot(unsigned bits, int enabled)
{
    if (enabled && (bits & 0x60000000u) == 0x60000000u)
        return (bits & ~0x60000000u) | 0x80000000u;
    return bits;
}

/* Return zero outside a burst, otherwise pitch authority in Q12. */
static inline int highg_step(unsigned *fields, int mode, int chord, int pull, int stall)
{
    if (!mode || !chord || pull < 1024) { *fields = 0; return 0; }
    if (stall || (mode != 2 && *fields >= 120)) return 0;
    const unsigned left = mode == 2 || *fields < 90 ? 30 : 120 - *fields;
    if (*fields < 120) ++*fields;
    return 4096 + (1843 * left + 15) / 30;
}
#endif
