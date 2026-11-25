/* Hand-lifted basic blocks. These describe guest register effects and the
 * next PC. Entry and exit can be inside a larger original function. */
#include <stdint.h>

struct fragment_state {
    uint32_t a0, a1, v0, v1, t0, gp, ra, pc;
};
extern uint32_t guest_read32(uint32_t address);
extern void guest_write32(uint32_t address, uint32_t value);
extern void guest_call(struct fragment_state *state);

/* 80057b90 */
/* unresolved. invokes guest_read32, guest_write32 */

void fragment_80057b90(struct fragment_state *s)
{
    s->v1 = guest_read32(s->gp + 0x4d0);
    s->v0 = 4;
    guest_write32(s->v1, s->v0);  /* store in the jump delay slot */
    s->pc = 0x80057ba8;
}

/* 80057ba0 */
/* unresolved. body: s->v0 = 1; s->pc = 0x80057bac; */

void fragment_80057ba0(struct fragment_state *s)
{
    s->v0 = 1;  /* jump delay slot */
    s->pc = 0x80057bac;
}

/* 800ad62c */
/* unresolved. invokes guest_call */

void fragment_800ad62c(struct fragment_state *s)
{
    /* Leading NOP, then LUI/ADDIU and JALR with a NOP delay slot. */
    s->t0 = 0xa000df80;
    s->ra = 0x800ad640;
    s->pc = s->t0;
    guest_call(s);  /* the target controls whether execution returns */
    if (s->pc == 0x800ad640)
        s->pc = 0x800ad644;  /* NOP at the return address */
}

