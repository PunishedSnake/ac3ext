/* Root counters 0-2 (1F801100 + 0x10*n: value, mode, target), derived from the
 * runtime clock. Sources: sysclk 33.8688 MHz; counter 0 dotclock (mode bit 8),
 * counter 1 hblank (bit 8, NTSC 15734 Hz), counter 2 sysclk/8 (bit 9).
 * IRQs on target/overflow are raised when enabled (mode bits 4/5). */
#include "ac3rt.h"
#include "devices.h"

#define SYSCLK_HZ  33868800u
#define HBLANK_HZ  15734u
#define DOTCLK_HZ  5369318u              /* 320-wide NTSC dotclock, approximate */

typedef struct {
    uint32_t mode, target;
    uint64_t base_us;                    /* time when value was 0 */
    uint32_t base_val;
    uint32_t last_val;
} Counter;

static Counter s_ctr[3];

static uint32_t rate(int n)
{
    uint32_t m = s_ctr[n].mode;
    switch (n) {
    case 0: return (m & 0x100) ? DOTCLK_HZ : SYSCLK_HZ;
    case 1: return (m & 0x100) ? HBLANK_HZ : SYSCLK_HZ;
    default: return (m & 0x200) ? SYSCLK_HZ / 8 : SYSCLK_HZ;
    }
}

static uint32_t value_at(int n, uint64_t now)
{
    Counter *c = &s_ctr[n];
    uint64_t ticks = (now - c->base_us) * rate(n) / 1000000u + c->base_val;
    uint32_t limit = (c->mode & 0x08) && c->target ? c->target + 1 : 0x10000u;   /* reset at target */
    return (uint32_t)(ticks % limit);
}

uint32_t timers_read(uint32_t off, int width)
{
    (void)width;
    int n = (int)((off >> 4) & 3);
    if (n > 2) return 0;
    Counter *c = &s_ctr[n];
    switch (off & 0xF) {
    case 0: return value_at(n, rt_time_us());
    case 4: { uint32_t m = c->mode; c->mode &= ~0x1800u; return m; }   /* reached bits clear on read */
    case 8: return c->target;
    }
    return 0;
}

void timers_write(uint32_t off, uint32_t value, int width)
{
    (void)width;
    int n = (int)((off >> 4) & 3);
    if (n > 2) return;
    Counter *c = &s_ctr[n];
    uint64_t now = rt_time_us();
    switch (off & 0xF) {
    case 0: c->base_us = now; c->base_val = value & 0xFFFF; break;
    case 4:
        c->mode = (value & 0x3FF) | 0x400;           /* writing mode resets the counter */
        c->base_us = now; c->base_val = 0;
        if (value & 0x30)
            rt_log("timer %d: IRQ mode %04" PRIX32 " target %04" PRIX32 "\n", n, value, c->target);
        break;
    case 8: c->target = value & 0xFFFF; break;
    }
}

void timers_tick(uint64_t now)
{
    for (int n = 0; n < 3; n++) {
        Counter *c = &s_ctr[n];
        if (!(c->mode & 0x30)) continue;
        uint32_t v = value_at(n, now);
        int wrapped = v < c->last_val;
        c->last_val = v;
        if (wrapped && (c->mode & 0x10)) { c->mode |= 0x800; irq_raise(RT_IRQ_TMR0 + n); }
    }
}
