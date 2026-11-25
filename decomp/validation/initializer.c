/* Compile alongside startup.c with unused sections discarded. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
uint32_t ac3_initialize_subsystems(void);
static uint32_t state, flags[2], seed;
uint32_t read_word(uint32_t addr) {
    if (addr == 0x800bce60) return state;
    assert(addr == 0x80140120 || addr == 0x80141120);
    return flags[addr == 0x80141120];
}
void write_word(uint32_t addr, uint32_t value) {
    assert(addr == 0x80140120 || addr == 0x80141120);
    flags[addr == 0x80141120] = value;
}
static void trace(unsigned pc, unsigned arg) {
    printf("%08x %08x %08x %08x\n", pc, arg, flags[0], flags[1]);
}
void sub_800257e8(void) { trace(0x800257e8, 0); state = 0x80140000; }
void sub_80028bc0(uint32_t a) { trace(0x80028bc0, a); if (seed & 1) state += 4096; }
#define HELPER(id) void sub_##id(void) { trace(0x##id, 0); }
HELPER(80025b00)
HELPER(80025ddc)
HELPER(80025e38)
HELPER(8002bcd8)
HELPER(80025ea0)
HELPER(8002d75c)
HELPER(8002cbcc)
uint32_t sub_8002d880(uint32_t a) { trace(0x8002d880,a); return seed ^ 0xa5a50000; }
int main(void) {
    for (seed=0; seed<64; ++seed) {
        state=0; flags[0]=seed*0x1020408u; flags[1]=~flags[0];
        trace(0xffffffff,ac3_initialize_subsystems());
    }
}
