/* AC3ext fast paths, force-included into the generated code (-include ac3_fast.h).
 * It pulls in the headers the generated files include, then replaces the hot
 * paths used on every block and memory access:
 *
 *  - PSX_BLOCK_EDGE: an inline countdown. The common edge is a decrement and a
 *    branch; psx_check_interrupts_at() (irq.c) runs only when the budget is
 *    spent, i.e. when guest time reaches the next device event, or when
 *    something zeroed the budget (an interrupt was raised, I_MASK written).
 *  - guest loads/stores: inline RAM and scratchpad fast paths; I/O and
 *    anything unusual still goes through memory.c.
 *
 * The generated code names these through psx_cyc.h's inline functions and the
 * PSX_STORE_* macros; the headers are include-guarded, so after this file the
 * generated code's own includes are no-ops and the macros below stay in force.
 */
#ifndef AC3_FAST_PATHS_H
#include "psx_runtime.h"
#include "psx_native_span.h"
#include "psx_static_calls.h"
#define AC3_FAST_PATHS_H

#ifndef AC3_FAST_ALWAYS_INLINE
#define AC3_FAST_ALWAYS_INLINE static inline __attribute__((always_inline))
#endif

#ifdef __cplusplus
extern "C" {
#endif
#ifdef _EE
/* The edge budget lives in s7 for the whole program (all EE code is built with
 * -ffixed-s7): the per-block countdown is then a register decrement and branch.
 * Library code saves s7 as a callee-saved register. */
register int32_t g_edge_budget asm("$23");
#else
extern int32_t  g_edge_budget;
#endif
extern uint8_t  g_ram[0x00200000];
extern uint8_t  g_psx_scratch[0x400];
extern uint8_t  g_code_watch[0x00200000 >> 6];   /* PSX_PAGE_SHIFT (ac3rt.h): 64-byte lines */
#ifdef _EE
/* Guest RAM and the code-watch table are addressed through s6 / s5 for the
 * whole program (-ffixed-s5 -ffixed-s6, set by ac3_regs_init() before guest code
 * runs): no address materialisation on every guest load and store. */
register uint8_t *ac3_ram   asm("$22");
register uint8_t *ac3_watch asm("$21");
#define AC3_RAM   ac3_ram
#define AC3_WATCH ac3_watch
#else
#define AC3_RAM   g_ram
#define AC3_WATCH g_code_watch
#endif
extern uint32_t g_guest_writes;
void     ac3_code_touch(uint32_t ram_off);
uint32_t psx_read_word(uint32_t a);
uint16_t psx_read_half(uint32_t a);
uint8_t  psx_read_byte(uint32_t a);
void     psx_write_word(uint32_t a, uint32_t v);
void     psx_write_half(uint32_t a, uint16_t v);
void     psx_write_byte(uint32_t a, uint8_t v);
void     ac3_dispatch_note(uint32_t addr, void (*fn)(CPUState *));   /* main.c front cache */
#ifdef __cplusplus
}
#endif

typedef uint32_t __attribute__((may_alias)) ac3_u32a;
typedef uint16_t __attribute__((may_alias)) ac3_u16a;

#undef PSX_BLOCK_EDGE
#ifdef AC3_PROF_PC
extern volatile uint32_t g_prof_pc;                /* last block edge, for the EE PC sampler */
#define AC3_PROF_NOTE(pc) (g_prof_pc = (uint32_t)(pc))
#else
#define AC3_PROF_NOTE(pc) ((void)0)
#endif
/* Host check builds (AC3_NATIVE_CHECK) record block edges while a native
 * function is compared against its recompiled original (native_check.c). */
#ifdef AC3_NATIVE_CHECK
extern int g_edge_log_on;
void ac3_edge_log(uint32_t pc);
#define AC3_EDGE_LOG(pc) do { if (g_edge_log_on) ac3_edge_log((uint32_t)(pc)); } while (0)
#else
#define AC3_EDGE_LOG(pc) ((void)0)
#endif
#define PSX_BLOCK_EDGE(cpu, pc) do { AC3_PROF_NOTE(pc); AC3_EDGE_LOG(pc); \
    if (__builtin_expect(--g_edge_budget < 0, 0)) psx_check_interrupts_at((cpu), (pc)); } while (0)

/* RAM is 2 MB mirrored to 8 MB in every segment; the scratchpad sits at 1F800000. */
#define AC3_PHYS(a) ((a) & 0x1FFFFFFFu)

AC3_FAST_ALWAYS_INLINE uint32_t ac3_load_word(uint32_t a)
{
    uint32_t p = AC3_PHYS(a);
    if (__builtin_expect(p < 0x00800000u, 1)) return *(const ac3_u32a *)(AC3_RAM + (p & 0x1FFFFCu));
    if (p - 0x1F800000u < 0x400u) return *(const ac3_u32a *)(g_psx_scratch + (p & 0x3FCu));
    return psx_read_word(a);
}
AC3_FAST_ALWAYS_INLINE uint16_t ac3_load_half(uint32_t a)
{
    uint32_t p = AC3_PHYS(a);
    if (__builtin_expect(p < 0x00800000u, 1)) return *(const ac3_u16a *)(AC3_RAM + (p & 0x1FFFFEu));
    if (p - 0x1F800000u < 0x400u) return *(const ac3_u16a *)(g_psx_scratch + (p & 0x3FEu));
    return psx_read_half(a);
}
AC3_FAST_ALWAYS_INLINE uint8_t ac3_load_byte(uint32_t a)
{
    uint32_t p = AC3_PHYS(a);
    if (__builtin_expect(p < 0x00800000u, 1)) return AC3_RAM[p & 0x1FFFFFu];
    if (p - 0x1F800000u < 0x400u) return g_psx_scratch[p & 0x3FFu];
    return psx_read_byte(a);
}

/* Writes outside the current stack frame count as "work" for idle detection. */
#define AC3_NOTE_WRITE(cpu, a) do { \
    if ((uint32_t)((a) - ((cpu)->gpr[29] - 0x400u)) >= 0x800u) g_guest_writes++; } while (0)

#define AC3_STORE(cpu, a, v, T, mask, slow) do { \
    uint32_t _a = (a), _p = AC3_PHYS(_a); \
    AC3_NOTE_WRITE(cpu, _a); \
    if (__builtin_expect(_p < 0x00800000u, 1)) { \
        uint32_t _o = _p & (mask); \
        if (__builtin_expect(AC3_WATCH[_o >> 6], 0)) ac3_code_touch(_o); \
        *(T *)(AC3_RAM + _o) = (v); \
    } else if (_p - 0x1F800000u < 0x400u) { \
        *(T *)(g_psx_scratch + (_p & 0x3FFu & (mask))) = (v); \
    } else slow(_a, (v)); } while (0)

#undef PSX_STORE_WORD
#undef PSX_STORE_HALF
#undef PSX_STORE_BYTE
#define PSX_STORE_WORD(cpu, addr, value) AC3_STORE(cpu, addr, (uint32_t)(value), ac3_u32a, 0x1FFFFCu, psx_write_word)
#define PSX_STORE_HALF(cpu, addr, value) AC3_STORE(cpu, addr, (uint16_t)(value), ac3_u16a, 0x1FFFFEu, psx_write_half)
#define PSX_STORE_BYTE(cpu, addr, value) AC3_STORE(cpu, addr, (uint8_t)(value), uint8_t, 0x1FFFFFu, psx_write_byte)

#define psx_cyc_load_word(cpu, addr, rt, mask) ac3_load_word(addr)
#define psx_cyc_load_half(cpu, addr, rt, mask) ac3_load_half(addr)
#define psx_cyc_load_byte(cpu, addr, rt, mask) ac3_load_byte(addr)
#define psx_cyc_lwc2_read(cpu, addr) ac3_load_word(addr)

/* Per-function / per-block bookkeeping psxrecomp uses for its debugger, precise
 * time slicing and cycle batching; AC3ext uses none of them. */
static inline void ac3_noop_cleanup(int *guard) { (void)guard; }
#undef psx_slice_block
#define psx_slice_block(cpu, addr, bcyc, side) 0
#define psx_cyc_bb_defer_begin() ((void)0)
#define psx_cyc_bb_defer_cleanup ac3_noop_cleanup
#define debug_server_log_call_entry(addr) ((void)0)
static uint32_t ac3_store_pc_sink __attribute__((unused));   /* write-only: the stores are dropped */
#define g_debug_last_store_pc ac3_store_pc_sink

/* GTE register moves (MTC2/MFC2/CTC2/CFC2/LWC2/SWC2): the register number is a
 * constant at every site, so inlining reduces each to a load or store plus the
 * register's quirk. Must match gte.c. */
AC3_FAST_ALWAYS_INLINE void ac3_gte_write_data(CPUState *cpu, uint8_t reg, uint32_t v)
{
    reg &= 31;
    if (reg == 15) { cpu->gte_data[12] = cpu->gte_data[13]; cpu->gte_data[13] = cpu->gte_data[14]; cpu->gte_data[14] = v; return; }
    if (reg == 28) {
        cpu->gte_data[28] = v & 0x7FFF;
        cpu->gte_data[9] = (v & 0x1F) << 7; cpu->gte_data[10] = ((v >> 5) & 0x1F) << 7; cpu->gte_data[11] = ((v >> 10) & 0x1F) << 7;
        return;
    }
    if (reg == 29 || reg == 31) return;
    cpu->gte_data[reg] = v;
}
AC3_FAST_ALWAYS_INLINE uint32_t ac3_gte_read_data(CPUState *cpu, uint8_t reg)
{
    reg &= 31;
    switch (reg) {
    case 1: case 3: case 5: case 8: case 9: case 10: case 11:
        return (uint32_t)(int32_t)(int16_t)cpu->gte_data[reg];
    case 7: case 16: case 17: case 18: case 19:
        return cpu->gte_data[reg] & 0xFFFF;
    case 15: return cpu->gte_data[14];
    case 28: case 29: case 31: return gte_read_data(cpu, reg);    /* rare: out of line */
    }
    return cpu->gte_data[reg];
}
AC3_FAST_ALWAYS_INLINE void ac3_gte_write_ctrl(CPUState *cpu, uint8_t reg, uint32_t v)
{
    reg &= 31;
    if (reg == 31) { v &= 0x7FFFF000u; if (v & 0x7F87E000u) v |= 0x80000000u; }
    cpu->gte_ctrl[reg] = v;
}
AC3_FAST_ALWAYS_INLINE uint32_t ac3_gte_read_ctrl(CPUState *cpu, uint8_t reg)
{
    reg &= 31;
    switch (reg) {
    case 4: case 12: case 20: case 26: case 27: case 29: case 30:
        return (uint32_t)(int32_t)(int16_t)cpu->gte_ctrl[reg];
    }
    return cpu->gte_ctrl[reg];
}
#define gte_write_data(cpu, reg, v) ac3_gte_write_data(cpu, reg, v)
#define gte_read_data(cpu, reg)     ac3_gte_read_data(cpu, reg)
#define gte_write_ctrl(cpu, reg, v) ac3_gte_write_ctrl(cpu, reg, v)
#define gte_read_ctrl(cpu, reg)     ac3_gte_read_ctrl(cpu, reg)
#define gte_precision_store_word(addr, reg) ((void)0)

/* GTE commands with a constant opcode at every site: the cheap ones run inline,
 * the perspective transforms in their common form (sf=1, lm=0) skip the
 * command dispatch. Must match gte.c (host builds check it bit for bit). */
void gte_rtps_s1(CPUState *cpu);
void gte_rtpt_s1(CPUState *cpu);
AC3_FAST_ALWAYS_INLINE void ac3_gte_nclip(CPUState *cpu)
{
    uint32_t a = cpu->gte_data[12], b = cpu->gte_data[13], c = cpu->gte_data[14];
    int32_t x0 = (int16_t)a, y0 = (int16_t)(a >> 16), x1 = (int16_t)b, y1 = (int16_t)(b >> 16);
    int32_t x2 = (int16_t)c, y2 = (int16_t)(c >> 16);
    int64_t v = (int64_t)(x0 * y1) + (x1 * y2) + (x2 * y0) - (int64_t)(x0 * y2) - (x1 * y0) - (x2 * y1);
    cpu->gte_data[24] = (uint32_t)v;
    cpu->gte_ctrl[31] = v > 0x7FFFFFFFLL ? 0x80010000u : v < -0x80000000LL ? 0x80008000u : 0;
}
AC3_FAST_ALWAYS_INLINE void ac3_gte_avsz(CPUState *cpu, int four)
{
    uint32_t zs = cpu->gte_data[17] + cpu->gte_data[18] + cpu->gte_data[19] + (four ? cpu->gte_data[16] : 0);
    int32_t k = (int16_t)cpu->gte_ctrl[four ? 30 : 29];
    int64_t sum;
#ifdef _EE
    { uint32_t lo, hi;
      __asm__("mult %0, %2, %3\n\tmfhi %1" : "=r"(lo), "=r"(hi) : "r"(k), "r"(zs) : "lo", "hi");
      sum = (int64_t)(((uint64_t)hi << 32) | lo); }
#else
    sum = (int64_t)k * (int32_t)zs;
#endif
    uint32_t f = sum > 0x7FFFFFFFLL ? 0x10000u : sum < -0x80000000LL ? 0x8000u : 0;
    int64_t otz = sum >> 12;
    if (otz < 0) { f |= 1u << 18; otz = 0; } else if (otz > 0xFFFF) { f |= 1u << 18; otz = 0xFFFF; }
    cpu->gte_data[24] = (uint32_t)sum;
    cpu->gte_data[7] = (uint32_t)otz;
    cpu->gte_ctrl[31] = f ? f | 0x80000000u : 0;
}
AC3_FAST_ALWAYS_INLINE void ac3_gte_execute(CPUState *cpu, uint32_t cmd)
{
    int sf = (cmd >> 19) & 1, lm = (cmd >> 10) & 1;
    switch (cmd & 0x3F) {
    case 0x06: ac3_gte_nclip(cpu); return;
    case 0x2D: ac3_gte_avsz(cpu, 0); return;
    case 0x2E: ac3_gte_avsz(cpu, 1); return;
    case 0x01: if (sf && !lm) { gte_rtps_s1(cpu); return; } break;
    case 0x30: if (sf && !lm) { gte_rtpt_s1(cpu); return; } break;
    }
    gte_execute(cpu, cmd);
}
#define gte_execute(cpu, cmd) ac3_gte_execute(cpu, cmd)

/* Guest MULT / MULTU (the gensrc sed rewrites the generated expressions). */
#ifdef _EE
AC3_FAST_ALWAYS_INLINE int64_t AC3_MULT(uint32_t a, uint32_t b)
{
    uint32_t lo, hi;
    __asm__("mult %0, %2, %3\n\tmfhi %1" : "=r"(lo), "=r"(hi) : "r"(a), "r"(b) : "lo", "hi");
    return (int64_t)(((uint64_t)hi << 32) | lo);
}
AC3_FAST_ALWAYS_INLINE uint64_t AC3_MULTU(uint32_t a, uint32_t b)
{
    uint32_t lo, hi;
    __asm__("multu %0, %2, %3\n\tmfhi %1" : "=r"(lo), "=r"(hi) : "r"(a), "r"(b) : "lo", "hi");
    return ((uint64_t)hi << 32) | lo;
}
#else
#define AC3_MULT(a, b)  ((int64_t)(int32_t)(a) * (int64_t)(int32_t)(b))
#define AC3_MULTU(a, b) ((uint64_t)(a) * (uint64_t)(b))
#endif

#endif
