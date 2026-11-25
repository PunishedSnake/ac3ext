#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "ac3rt.h"
void old_gte_execute(CPUState *cpu, uint32_t cmd);
void gte_execute(CPUState *cpu, uint32_t cmd);
void gte_rtps_s1(CPUState *cpu);
void gte_rtpt_s1(CPUState *cpu);
static uint64_t st = 88172645463325252ull;
static uint32_t rnd(void) { st ^= st << 13; st ^= st >> 7; st ^= st << 17; return (uint32_t)st; }
static uint32_t val(void) {
    switch (rnd() % 6) {
    case 0: return rnd();
    case 1: return rnd() & 0xFFFF;
    case 2: return (uint32_t)(int32_t)(int16_t)rnd();
    case 3: return rnd() & 0x0FFF0FFF;
    case 4: return (rnd() & 1) ? 0x7FFF7FFF : 0x80008000;
    default: return (uint32_t)((int32_t)(rnd() & 0x3FF) - 0x200) & 0xFFFF | ((uint32_t)((int32_t)(rnd() & 0x3FF) - 0x200) << 16);
    }
}
int main(void) {
    static CPUState a, b, c;
    long bad = 0, n = 0;
    for (long it = 0; it < 4000000; it++) {
        memset(&a, 0, sizeof a);
        for (int i = 0; i < 32; i++) { a.gte_data[i] = val(); a.gte_ctrl[i] = val(); }
        uint32_t op = rnd() & 63, cmd = op | (rnd() & 0x1FFFC0);
        if (it & 1) { static const uint8_t ops[] = {0x01,0x30,0x06,0x0C,0x10,0x11,0x12,0x13,0x14,0x16,0x1B,0x1C,0x1E,0x20,0x28,0x29,0x2A,0x2D,0x2E,0x3D,0x3E,0x3F};
                      cmd = ops[rnd() % sizeof ops] | (rnd() & 0x1FFFC0); }
        b = a; c = a;
        old_gte_execute(&b, cmd); gte_execute(&c, cmd); n++;
        if (memcmp(b.gte_data, c.gte_data, sizeof b.gte_data) || memcmp(b.gte_ctrl, c.gte_ctrl, sizeof b.gte_ctrl)) {
            if (bad++ < 5) printf("mismatch cmd %08X\n", cmd);
        }
        if ((cmd & 63) == 0x01 || (cmd & 63) == 0x30) {
            uint32_t sc = (cmd & 63) | (1u << 19);
            b = a; c = a; old_gte_execute(&b, sc);
            if ((cmd & 63) == 0x01) gte_rtps_s1(&c); else gte_rtpt_s1(&c);
            n++;
            if (memcmp(b.gte_data, c.gte_data, sizeof b.gte_data) || memcmp(b.gte_ctrl, c.gte_ctrl, sizeof b.gte_ctrl))
                if (bad++ < 10) printf("direct mismatch cmd %08X\n", sc);
        }
    }
    printf("%ld cases, %ld mismatches\n", n, bad);
    return bad != 0;
}
