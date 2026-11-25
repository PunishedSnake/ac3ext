/* Semantic reconstruction for the JP Rev 1 resident. Addresses are guest
 * addresses. The hooks describe machine operations and unresolved callees;
 * this translation unit is for research, outside the PS2 runtime build. */
#include <stdint.h>

extern uint32_t read_word(uint32_t address);
extern void write_word(uint32_t address, uint32_t value);
extern void bios_a0_39(uint32_t base, uint32_t size);
extern void sub_800261a8(void);
extern void guest_break_1(void);

struct startup_registers {
    uint32_t sp, fp, gp, ra;
};

/* 800af2c8. A0 vector with t1 = 39h in the jump delay slot. */
void ac3_init_heap(uint32_t base, uint32_t size)
{
    bios_a0_39(base, size);
}

/* 8002572c. Models persistent startup state and call arguments. Scratch
 * registers and the call mechanism itself are implicit in this C model. */
void ac3_resident_start(struct startup_registers *regs)
{
    const uint32_t bss_start = 0x800bce40;
    const uint32_t bss_end = 0x800cbfe8;
    const uint32_t physical_end = bss_end & 0x1fffffff;
    for (uint32_t dst = bss_start; dst < bss_end; dst += 4)
        write_word(dst, 0);

    uint32_t ram_top = read_word(0x800257dc);
    regs->sp = ram_top | 0x80000000;
    uint32_t reservation = read_word(0x800b473c);
    write_word(bss_start, regs->ra);
    regs->gp = 0x800bcb74;
    regs->fp = regs->sp;
    ac3_init_heap(bss_end + 4, ram_top - reservation - physical_end);
    regs->ra = read_word(bss_start);
    regs->ra = 0x800257d4;  /* link written by the following JAL */
    sub_800261a8();
    guest_break_1();
}

/* Prototypes describe arguments explicitly set at each call site. The
 * original signatures and the purpose of several callees remain open. */
extern void sub_800257e8(void);
extern void sub_80028bc0(uint32_t address);
extern void sub_80025b00(void);
extern void sub_80025ddc(void);
extern void sub_80025e38(void);
extern void sub_8002bcd8(void);
extern void sub_80025ea0(void);
extern void sub_8002d75c(void);
extern void sub_8002cbcc(void);
extern uint32_t sub_8002d880(uint32_t argument);

/* 80025f68. The final callee's v0 reaches the caller unchanged. */
uint32_t ac3_initialize_subsystems(void)
{
    const uint32_t state_pointer = 0x800bcb74 + 0x2ec;
    sub_800257e8();
    sub_80028bc0(read_word(state_pointer) + 0x15c);
    uint32_t flags = read_word(state_pointer) + 0x120;
    write_word(flags, read_word(flags) | 1);
    sub_80025b00();
    sub_80025ddc();
    sub_80025e38();
    sub_8002bcd8();
    sub_80025ea0();
    sub_8002d75c();
    sub_8002cbcc();
    return sub_8002d880(1);
}

/* 80025724. Returns immediately, preserving the incoming v0. */
void ac3_startup_noop(void) {}
