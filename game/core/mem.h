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

/* What the inline accessors below do not take: RAM's mirrors, unaligned
 * addresses, then the platform's slow path (core/mem.c). Rare: `cold` keeps
 * the calls out of the way of the code around them. */
u32  mem_read_other(u32 addr, u32 size) __attribute__((cold));
void mem_write_other(u32 addr, u32 value, u32 size) __attribute__((cold));

/* Is [addr, addr + size) inside main RAM, through any of its mirrors? */
AC3_INLINE bool mem_in_ram(u32 addr, u32 size)
{
    const u32 top = addr >> 24;
    return (top == 0x80u || top == 0x00u || top == 0xA0u) && (addr & 0x00E00000u) == 0 &&
           size <= MEM_RAM_SIZE - (addr & 0x1FFFFFu);
}

/* A whole range inside RAM as the game names it (KSEG0). */
AC3_INLINE bool mem_in_kseg0_ram(u32 addr, u32 size)
{
    return addr - 0x80000000u <= MEM_RAM_SIZE - size;
}

/* The inline accessors: one test for the common case (KSEG0 RAM, where the
 * game keeps its data, at an address aligned as its instructions needed it),
 * then one load or store. The scratchpad, the game's hot work area for
 * terrain, models and effects, is the second case; everything else, unaligned
 * addresses too, goes out of line (core/mem.c).
 *
 * The access itself is an aligned word or halfword. A memcpy of 4 bytes from
 * an address the compiler knows nothing about became, on the EE, four byte
 * loads, four byte stores to the stack and a word load, at each of some
 * 28,000 places. The EE's RAM image and scratchpad are at fixed addresses,
 * so their pointers are constants there and need not be loaded again after
 * every store. */
typedef u32 __attribute__((may_alias)) MemWord;
typedef u16 __attribute__((may_alias)) MemHalf;

#if defined(_EE) || defined(AC3_FIXED_RAM)            /* (the latter: tools/tests/flight_cost.py) */
extern u8 g_ram[];                                  /* (platform/ps2/glue.c) */
#define MEM_RAM_IMAGE     g_ram
#define MEM_SCRATCH_IMAGE ((u8 *)0x70000000)        /* the EE's own scratchpad (platform/ps2/main.c) */
#else
#define MEM_RAM_IMAGE     g_mem_ram
#define MEM_SCRATCH_IMAGE g_mem_scratch
#endif

AC3_INLINE bool mem_is_ram(u32 addr, u32 size)
{
    return (addr & (0xFFFFFFFFu - (MEM_RAM_SIZE - 1u) + (size - 1u))) == 0x80000000u;
}
AC3_INLINE bool mem_is_scratch(u32 addr, u32 size)
{
    return (addr & (0xFFFFFFFFu - (MEM_SCRATCH_SIZE - 1u) + (size - 1u))) == MEM_SCRATCH_BASE;
}
AC3_INLINE u8 *mem_ram_at(u32 addr) { return MEM_RAM_IMAGE + (addr - 0x80000000u); }
AC3_INLINE u8 *mem_scratch_at(u32 addr) { return MEM_SCRATCH_IMAGE + (addr - MEM_SCRATCH_BASE); }

AC3_INLINE u32 mem_r32(u32 addr)
{
    if (mem_is_ram(addr, 4)) return *(const MemWord *)(const void *)mem_ram_at(addr);
    if (mem_is_scratch(addr, 4)) return *(const MemWord *)(const void *)mem_scratch_at(addr);
    return mem_read_other(addr, 4);
}

AC3_INLINE u32 mem_r16(u32 addr)
{
    if (mem_is_ram(addr, 2)) return *(const MemHalf *)(const void *)mem_ram_at(addr);
    if (mem_is_scratch(addr, 2)) return *(const MemHalf *)(const void *)mem_scratch_at(addr);
    return mem_read_other(addr, 2);
}

AC3_INLINE u32 mem_r8(u32 addr)
{
    if (mem_is_ram(addr, 1)) return *mem_ram_at(addr);
    if (mem_is_scratch(addr, 1)) return *mem_scratch_at(addr);
    return mem_read_other(addr, 1);
}

/* Signed loads: the value sign-extended to 32 bits. */
AC3_INLINE s32 mem_r32s(u32 addr) { return (s32)mem_r32(addr); }
AC3_INLINE s32 mem_r16s(u32 addr) { return sext16(mem_r16(addr)); }
AC3_INLINE s32 mem_r8s(u32 addr)  { return sext8(mem_r8(addr)); }

#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)
/* (test builds: writes into the ordering table a draw list stands for are
 * lost; the writer's address is kept, gpu/draw_list.c) */
extern int g_ot_watch;
void ot_watch_write(u32 addr, u32 value);
#endif
AC3_INLINE void mem_w32(u32 addr, u32 value)
{
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)
    if (g_ot_watch) ot_watch_write(addr, value);
#endif
    if (mem_is_ram(addr, 4)) *(MemWord *)(void *)mem_ram_at(addr) = value;
    else if (mem_is_scratch(addr, 4)) *(MemWord *)(void *)mem_scratch_at(addr) = value;
    else mem_write_other(addr, value, 4);
}

AC3_INLINE void mem_w16(u32 addr, u32 value)
{
    if (mem_is_ram(addr, 2)) *(MemHalf *)(void *)mem_ram_at(addr) = (u16)value;
    else if (mem_is_scratch(addr, 2)) *(MemHalf *)(void *)mem_scratch_at(addr) = (u16)value;
    else mem_write_other(addr, value & 0xFFFFu, 2);
}

AC3_INLINE void mem_w8(u32 addr, u32 value)
{
    if (mem_is_ram(addr, 1)) *mem_ram_at(addr) = (u8)value;
    else if (mem_is_scratch(addr, 1)) *mem_scratch_at(addr) = (u8)value;
    else mem_write_other(addr, value & 0xFFu, 1);
}

#endif
