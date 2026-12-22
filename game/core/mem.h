/*
 * core/mem.h - access to the game's PS1 address space.
 *
 * The game's data still lives in the layout of the original PS1 program:
 * 2 MB of main RAM at 0x80000000 (mirrored at 0x00000000 and 0xA0000000) and
 * the 1 KB scratchpad at 0x1F800000. Structures are addressed by guest
 * address, so saved games, streamed assets and the original data tables keep
 * working unchanged. Replacing this layout with native C structures is a later
 * step (docs/NATIVE.md, "native data").
 *
 * Accesses that fall outside RAM and the scratchpad go to the platform's slow
 * path (mem_slow_*): the optional extended area used by enhancements, the
 * PS1 I/O range (ignored) and faults (read as 0, logged once).
 *
 * Semantics match upstream AC3-decomp's sim::Memory exactly.
 */
#ifndef AC3_CORE_MEM_H
#define AC3_CORE_MEM_H

#include "ac3/types.h"

#include <string.h>

#define MEM_RAM_SIZE      0x200000u   /* 2 MB main RAM */
#define MEM_SCRATCH_BASE  0x1F800000u /* scratchpad (data cache used as fast RAM) */
#define MEM_SCRATCH_SIZE  0x400u      /* 1 KB */

extern u8 *g_mem_ram;      /* MEM_RAM_SIZE bytes, owned by the platform */
extern u8 *g_mem_scratch;  /* MEM_SCRATCH_SIZE bytes, owned by the platform */

/* Platform slow path for addresses outside RAM and the scratchpad. */
u32  mem_slow_read(u32 addr, u32 size);
void mem_slow_write(u32 addr, u32 value, u32 size);

/* Host pointer for `size` bytes at guest `addr`, or NULL when the range is not
 * plain RAM or scratchpad. RAM is reached through the KUSEG, KSEG0 and KSEG1
 * mirrors (top byte 0x00, 0x80, 0xA0) of the first 2 MB only. */
u8 *mem_ptr(u32 addr, u32 size);

/* Everything that is not main RAM: scratchpad, then the platform slow path
 * (core/mem.c). Kept out of line so that each access inlines only the RAM
 * check. */
u32  mem_read_other(u32 addr, u32 size);
void mem_write_other(u32 addr, u32 value, u32 size);

/* Is [addr, addr + size) inside main RAM, through any of its mirrors? */
AC3_INLINE bool mem_in_ram(u32 addr, u32 size)
{
    const u32 top = addr >> 24;
    return (top == 0x80u || top == 0x00u || top == 0xA0u) && (addr & 0x00E00000u) == 0 &&
           size <= MEM_RAM_SIZE - (addr & 0x1FFFFFu);
}

/* Fast case for the inline accessors: KSEG0 RAM (0x80000000..), where the
 * game keeps all its data, and on the PS2 the stage behind it (ac3/gs_rec.h:
 * the packets of the frame being built; platform/ps2/glue.c). One compare;
 * everything else goes out of line. */
#if defined(AC3_NATIVE_PS2) && defined(_EE)
#define MEM_FAST_SIZE     (MEM_RAM_SIZE + 0x40000u)
#else
#define MEM_FAST_SIZE     MEM_RAM_SIZE
#endif
AC3_INLINE bool mem_in_kseg0_ram(u32 addr, u32 size)
{
    return addr - 0x80000000u <= MEM_FAST_SIZE - size;
}

/* Second fast case: the scratchpad (0x1F800000, 1 KB), the game's hot work
 * area for terrain, models and effects (~3.6% of EE time in flight went
 * through the out-of-line call). On the PS2 it lives in the EE's own
 * scratchpad RAM (platform/ps2/main.c). */
AC3_INLINE u8 *mem_scratch_ptr(u32 addr, u32 size)
{
    const u32 o = addr - MEM_SCRATCH_BASE;
    return o <= MEM_SCRATCH_SIZE - size ? g_mem_scratch + o : 0;
}

AC3_INLINE u32 mem_r32(u32 addr)
{
    u32 v;
    if (!mem_in_kseg0_ram(addr, 4)) {
        const u8 *q = mem_scratch_ptr(addr, 4);
        if (!q) return mem_read_other(addr, 4);
        memcpy(&v, q, 4);
        return v;
    }
    memcpy(&v, g_mem_ram + (addr - 0x80000000u), 4);
    return v;
}

AC3_INLINE u32 mem_r16(u32 addr)
{
    u16 v;
    if (!mem_in_kseg0_ram(addr, 2)) {
        const u8 *q = mem_scratch_ptr(addr, 2);
        if (!q) return mem_read_other(addr, 2);
        memcpy(&v, q, 2);
        return v;
    }
    memcpy(&v, g_mem_ram + (addr - 0x80000000u), 2);
    return v;
}

AC3_INLINE u32 mem_r8(u32 addr)
{
    if (!mem_in_kseg0_ram(addr, 1)) {
        const u8 *q = mem_scratch_ptr(addr, 1);
        return q ? *q : mem_read_other(addr, 1);
    }
    return g_mem_ram[addr - 0x80000000u];
}

/* Signed loads: the value sign-extended to 32 bits. */
AC3_INLINE s32 mem_r32s(u32 addr) { return (s32)mem_r32(addr); }
AC3_INLINE s32 mem_r16s(u32 addr) { return sext16(mem_r16(addr)); }
AC3_INLINE s32 mem_r8s(u32 addr)  { return sext8(mem_r8(addr)); }

#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)
/* (test builds: raw links into ordering tables that also have native links:
 * the writer's address is kept, gpu_hooks.c) */
extern int g_nl_watch;
void nl_watch_write(u32 addr, u32 value);
#endif
AC3_INLINE void mem_w32(u32 addr, u32 value)
{
    u8 *q;
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)
    if (g_nl_watch && !(value & 0xFF000000u)) nl_watch_write(addr, value);
#endif
    if (mem_in_kseg0_ram(addr, 4)) memcpy(g_mem_ram + (addr - 0x80000000u), &value, 4);
    else if ((q = mem_scratch_ptr(addr, 4)) != 0) memcpy(q, &value, 4);
    else mem_write_other(addr, value, 4);
}

AC3_INLINE void mem_w16(u32 addr, u32 value)
{
    const u16 v = (u16)value;
    u8 *q;
    if (mem_in_kseg0_ram(addr, 2)) memcpy(g_mem_ram + (addr - 0x80000000u), &v, 2);
    else if ((q = mem_scratch_ptr(addr, 2)) != 0) memcpy(q, &v, 2);
    else mem_write_other(addr, v, 2);
}

AC3_INLINE void mem_w8(u32 addr, u32 value)
{
    u8 *q;
    if (mem_in_kseg0_ram(addr, 1)) g_mem_ram[addr - 0x80000000u] = (u8)value;
    else if ((q = mem_scratch_ptr(addr, 1)) != 0) *q = (u8)value;
    else mem_write_other(addr, value & 0xFFu, 1);
}

#endif
