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
extern int32_t  g_edge_budget;
extern uint8_t  g_ram[0x00200000];
extern uint8_t  g_psx_scratch[0x400];
extern uint8_t  g_code_watch[0x00200000 >> 6];   /* PSX_PAGE_SHIFT (ac3rt.h): 64-byte lines */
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
#define PSX_BLOCK_EDGE(cpu, pc) do { \
    if (__builtin_expect(--g_edge_budget < 0, 0)) psx_check_interrupts_at((cpu), (pc)); } while (0)

/* RAM is 2 MB mirrored to 8 MB in every segment; the scratchpad sits at 1F800000. */
#define AC3_PHYS(a) ((a) & 0x1FFFFFFFu)

AC3_FAST_ALWAYS_INLINE uint32_t ac3_load_word(uint32_t a)
{
    uint32_t p = AC3_PHYS(a);
    if (__builtin_expect(p < 0x00800000u, 1)) return *(const ac3_u32a *)(g_ram + (p & 0x1FFFFCu));
    if (p - 0x1F800000u < 0x400u) return *(const ac3_u32a *)(g_psx_scratch + (p & 0x3FCu));
    return psx_read_word(a);
}
AC3_FAST_ALWAYS_INLINE uint16_t ac3_load_half(uint32_t a)
{
    uint32_t p = AC3_PHYS(a);
    if (__builtin_expect(p < 0x00800000u, 1)) return *(const ac3_u16a *)(g_ram + (p & 0x1FFFFEu));
    if (p - 0x1F800000u < 0x400u) return *(const ac3_u16a *)(g_psx_scratch + (p & 0x3FEu));
    return psx_read_half(a);
}
AC3_FAST_ALWAYS_INLINE uint8_t ac3_load_byte(uint32_t a)
{
    uint32_t p = AC3_PHYS(a);
    if (__builtin_expect(p < 0x00800000u, 1)) return g_ram[p & 0x1FFFFFu];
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
        if (__builtin_expect(g_code_watch[_o >> 6], 0)) ac3_code_touch(_o); \
        *(T *)(g_ram + _o) = (v); \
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

#endif
