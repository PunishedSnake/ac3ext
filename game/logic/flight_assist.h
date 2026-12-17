#ifndef AC3_FLIGHT_ASSIST_H
#define AC3_FLIGHT_ASSIST_H

static inline unsigned rudder_autopilot(unsigned bits, int enabled)
{
    if (enabled && (bits & 0x60000000u) == 0x60000000u)
        return (bits & ~0x60000000u) | 0x80000000u;
    return bits;
}

/* Original layouts map physical buttons to actions 27/28. Modern
 * supplies pressure directly because it bypasses the button table. */
static inline int throttle_chord(unsigned accel, unsigned brake)
{
    return accel >= 128 && brake >= 128;
}

static inline int mapped_throttle_chord(unsigned bits)
{
    return (bits & 0x18000000u) == 0x18000000u;
}

/* Return zero outside a burst, otherwise pitch authority in Q12. */
enum { HG_PEAK = 9216, HG_FULL = 45, HG_TAPER = 15, HG_TOTAL = HG_FULL + HG_TAPER };
static inline int highg_step(unsigned *ticks, int mode, int chord, int pull, int stall)
{
    if (!mode || !chord || pull < 1024) { *ticks = 0; return 0; }
    if (stall || (mode != 2 && *ticks >= HG_TOTAL)) return 0;
    /* Exactly 45 ticks at peak and 15 strictly lower positive samples. */
    const unsigned left = mode == 2 || *ticks < HG_FULL ? HG_TAPER + 1 : HG_TOTAL - *ticks;
    if (*ticks < HG_TOTAL) ++*ticks;
    return 4096 + ((HG_PEAK - 4096) * left + 8) / (HG_TAPER + 1);
}
/* Boost only the delivered nose-up rate. The response accumulator keeps
 * the ordinary rate so release and the timed taper have no stored boost. */
static inline int highg_pitch_rate(int rate, int gain)
{
    if (rate <= 0) return rate;
    if (rate >= 32767) return 32767;
    const int boosted = (rate * gain + 2048) >> 12;
    return boosted > 32767 ? 32767 : boosted;
}
#endif
