#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "ac3rt.h"
#include "ac3_fast.h"
void old_gte_execute(CPUState *cpu, uint32_t cmd);
static uint64_t st = 1234567ull;
static uint32_t rnd(void) { st ^= st << 13; st ^= st >> 7; st ^= st << 17; return (uint32_t)st; }
int main(void) {
    static CPUState a, b, c; long bad = 0;
    for (long it = 0; it < 3000000; it++) {
        for (int i = 0; i < 32; i++) { uint32_t r = rnd(); a.gte_data[i] = (it & 1) ? r : (r & 0x0FFF0FFF); a.gte_ctrl[i] = rnd(); }
        static const uint32_t cmds[] = {0x1400006, 0x158002D, 0x168002E, 0x0080001, 0x0080030, 0x0180001, 0x0280030};
        uint32_t cmd = cmds[it % 7];
        b = a; c = a; old_gte_execute(&b, cmd); ac3_gte_execute(&c, cmd);
        if (memcmp(b.gte_data, c.gte_data, sizeof b.gte_data) || memcmp(b.gte_ctrl, c.gte_ctrl, sizeof b.gte_ctrl))
            if (bad++ < 5) printf("mismatch %08X\n", cmd);
    }
    printf("inline paths: %ld mismatches\n", bad); return 0;
}
