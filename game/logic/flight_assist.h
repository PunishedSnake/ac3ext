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
enum { PEDAL_BRAKE = 1, PEDAL_THROTTLE = 2 };
static inline int throttle_pedals(unsigned accel, unsigned brake)
{
    return (brake >= 128 ? PEDAL_BRAKE : 0) | (accel >= 128 ? PEDAL_THROTTLE : 0);
}

static inline int mapped_throttle_pedals(unsigned bits)
{
    return (bits & 0x10000000u ? PEDAL_BRAKE : 0) | (bits & 0x08000000u ? PEDAL_THROTTLE : 0);
}

/* The High-G turn as Ace Combat 7 and 8 have it: held for as long as the
 * pilot likes and speed lasts. The nose comes round about a third faster
 * (gain, Q12: flight.c), the brakes are out, and it ends at the speed the
 * aircraft stalls at; then the buttons have to be let go once. It comes on
 * over HG_DELAY ticks (0.05 to 0.3 seconds in Ace Combat 7).
 * TYPE A is accelerate and brake together, TYPE B the brake alone, both with
 * the nose pulled up. Returns 0 while there is none, else its gain. */
enum { HIGH_G_OFF, HIGH_G_TYPE_A, HIGH_G_TYPE_B };
enum { HG_DELAY = 3, HG_SPENT = 0x10000 };
static inline int highg_step(unsigned *ticks, int mode, int pedals, int pull, int stall, int gain)
{
    const int held = mode == HIGH_G_TYPE_A ? pedals == (PEDAL_BRAKE | PEDAL_THROTTLE) : mode == HIGH_G_TYPE_B && (pedals & PEDAL_BRAKE);
    if (!held) { *ticks = 0; return 0; }
    if (*ticks == HG_SPENT) return 0;
    if (stall) { *ticks = *ticks ? HG_SPENT : 0; return 0; }
    if (pull < 1024) { *ticks = 0; return 0; }
    if (*ticks < HG_SPENT - 1) ++*ticks;
    return *ticks < HG_DELAY ? 4096 + (gain - 4096) * (int)*ticks / HG_DELAY : gain;
}
/* Boost only the delivered nose-up rate. The response accumulator keeps
 * the ordinary rate, so that nothing of it is left when it ends. */
static inline int highg_pitch_rate(int rate, int gain)
{
    if (rate <= 0) return rate;
    if (rate >= 32767) return 32767;
    const int boosted = (rate * gain + 2048) >> 12;
    return boosted > 32767 ? 32767 : boosted;
}
#endif
