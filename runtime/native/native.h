/* Native replacements for recompiled game functions.
 *
 * A native function stands in for one recompiled guest function (one code
 * variant, see overrides.txt). It must leave the machine exactly as the
 * recompiled code would:
 *
 *  - the same guest RAM / scratchpad stores (stack saves included),
 *  - the same GTE state and final guest registers,
 *  - the same block edges in the same order (every executed branch, jump,
 *    call and return), so guest time and interrupt delivery are unchanged.
 *
 * Guest registers live in C locals named after the MIPS registers; sp stays
 * in cpu->gpr[29] at all times (interrupt handlers and the idle detector read
 * it). The locals are written back to the CPU state before anything that can
 * look at it: a slow block edge (interrupt delivery), a call into guest code,
 * and the return. Host builds with AC3_NATIVE_CHECK verify every native call
 * against the recompiled function (native_check.c).
 */
#ifndef AC3_NATIVE_H
#define AC3_NATIVE_H
#include "ac3_fast.h"

void rt_run_until(CPUState *cpu, uint32_t stop_pc, uint32_t stop_sp);

#define NAT_REGS_DECL \
    uint32_t at = cpu->gpr[1],  v0 = cpu->gpr[2],  v1 = cpu->gpr[3],  a0 = cpu->gpr[4], \
             a1 = cpu->gpr[5],  a2 = cpu->gpr[6],  a3 = cpu->gpr[7],  t0 = cpu->gpr[8], \
             t1 = cpu->gpr[9],  t2 = cpu->gpr[10], t3 = cpu->gpr[11], t4 = cpu->gpr[12], \
             t5 = cpu->gpr[13], t6 = cpu->gpr[14], t7 = cpu->gpr[15], s0 = cpu->gpr[16], \
             s1 = cpu->gpr[17], s2 = cpu->gpr[18], s3 = cpu->gpr[19], s4 = cpu->gpr[20], \
             s5 = cpu->gpr[21], s6 = cpu->gpr[22], s7 = cpu->gpr[23], t8 = cpu->gpr[24], \
             t9 = cpu->gpr[25], ra = cpu->gpr[31]; \
    (void)at; (void)t9

#define NAT_REGS_IN do { \
    at = cpu->gpr[1];  v0 = cpu->gpr[2];  v1 = cpu->gpr[3];  a0 = cpu->gpr[4]; \
    a1 = cpu->gpr[5];  a2 = cpu->gpr[6];  a3 = cpu->gpr[7];  t0 = cpu->gpr[8]; \
    t1 = cpu->gpr[9];  t2 = cpu->gpr[10]; t3 = cpu->gpr[11]; t4 = cpu->gpr[12]; \
    t5 = cpu->gpr[13]; t6 = cpu->gpr[14]; t7 = cpu->gpr[15]; s0 = cpu->gpr[16]; \
    s1 = cpu->gpr[17]; s2 = cpu->gpr[18]; s3 = cpu->gpr[19]; s4 = cpu->gpr[20]; \
    s5 = cpu->gpr[21]; s6 = cpu->gpr[22]; s7 = cpu->gpr[23]; t8 = cpu->gpr[24]; \
    t9 = cpu->gpr[25]; ra = cpu->gpr[31]; } while (0)

#define NAT_REGS_OUT do { \
    cpu->gpr[1] = at;  cpu->gpr[2] = v0;  cpu->gpr[3] = v1;  cpu->gpr[4] = a0; \
    cpu->gpr[5] = a1;  cpu->gpr[6] = a2;  cpu->gpr[7] = a3;  cpu->gpr[8] = t0; \
    cpu->gpr[9] = t1;  cpu->gpr[10] = t2; cpu->gpr[11] = t3; cpu->gpr[12] = t4; \
    cpu->gpr[13] = t5; cpu->gpr[14] = t6; cpu->gpr[15] = t7; cpu->gpr[16] = s0; \
    cpu->gpr[17] = s1; cpu->gpr[18] = s2; cpu->gpr[19] = s3; cpu->gpr[20] = s4; \
    cpu->gpr[21] = s5; cpu->gpr[22] = s6; cpu->gpr[23] = s7; cpu->gpr[24] = t8; \
    cpu->gpr[25] = t9; cpu->gpr[31] = ra; } while (0)

#define SP (cpu->gpr[29])

/* A block edge towards guest PC `pc`. The slow path may deliver an interrupt,
 * which snapshots and restores the CPU state: publish the locals first. */
#define E(pc) do { AC3_PROF_NOTE(pc); AC3_EDGE_LOG(pc); \
    if (__builtin_expect(--g_edge_budget < 0, 0)) { NAT_REGS_OUT; psx_check_interrupts_at(cpu, (pc)); } } while (0)

#define LW(a)      ac3_load_word(a)
#define LH(a)      ac3_load_half(a)
#define LHU(a)     ((uint32_t)ac3_load_half(a))
#define LB(a)      ac3_load_byte(a)
#define SW(a, v)   PSX_STORE_WORD(cpu, (a), (v))
#define SH(a, v)   PSX_STORE_HALF(cpu, (a), (v))
#define SB(a, v)   PSX_STORE_BYTE(cpu, (a), (v))

#define MTC2(r, v) gte_write_data(cpu, (r), (v))
#define MFC2(r)    gte_read_data(cpu, (r))
#define CTC2(r, v) gte_write_ctrl(cpu, (r), (v))
#define CFC2(r)    gte_read_ctrl(cpu, (r))
#define COP2(cmd)  gte_execute(cpu, (cmd))

/* Function entry / return in the recompiler's continuation-passing style. */
#define NAT_ENTER()  do { cpu->pc = 0; } while (0)
#define NAT_RETURN() do { E(ra); NAT_REGS_OUT; cpu->pc = ra; return; } while (0)

/* jal into guest (recompiled) code: the callee runs in a nested dispatch loop
 * until it returns to `ret` with our stack pointer. */
#define NAT_CALL_GUEST(target, ret) do { \
    ra = (ret); E(target); NAT_REGS_OUT; cpu->pc = (target); \
    rt_run_until(cpu, (ret), SP); NAT_REGS_IN; } while (0)

/* jal into another native function: it reads and writes the CPU state. */
#define NAT_CALL_NATIVE(fn, target, ret) do { \
    ra = (ret); E(target); NAT_REGS_OUT; cpu->pc = (target); \
    fn(cpu); NAT_REGS_IN; } while (0)

#endif
