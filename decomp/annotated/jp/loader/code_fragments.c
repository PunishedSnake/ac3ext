/* Hand-lifted basic blocks. These describe guest register effects and the
 * next PC. Entry and exit can be inside a larger original function. */
#include <stdint.h>

struct fragment_state {
    uint32_t a0, a1, v0, v1, t0, gp, ra, pc;
};
extern uint32_t guest_read32(uint32_t address);
extern void guest_write32(uint32_t address, uint32_t value);
extern void guest_call(struct fragment_state *state);

/* 8012e730 */
/* unresolved. Purpose unresolved */

void fragment_8012e730(struct fragment_state *s)
{
    /* SLL/SRA sign-extend a0 from 16 bits. The next SLL shifts a1 only. */
    s->a0 &= 0xffff;
    if (s->a0 & 0x8000)
        s->a0 |= 0xffff0000;
    s->a1 <<= 16;
    s->pc = 0x8012e73c;
}

