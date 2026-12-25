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

/* What no PS1 had: a mixed map's tiles (game/logic/tile_sets.c), behind the
 * 8 MB the PS1's RAM and its mirrors fill. NULL while there is none. */
#define MEM_EXTRA_BASE    0x80800000u
#define MEM_EXTRA_SIZE    0x200000u   /* 2 MB at most */

extern u8 *g_mem_ram;      /* MEM_RAM_SIZE bytes, owned by the platform */
extern u8 *g_mem_extra;    /* g_mem_extra_size bytes, or NULL */
extern u32 g_mem_extra_size;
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
#ifdef MEM_STRAYS
void mem_stray(u32 addr, u32 size, void *from);   /* (one that is not plain RAM or scratchpad, and who asked) */
#endif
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

/* ... or inside the extra part. */
AC3_INLINE bool mem_in_extra(u32 addr, u32 size)
{
    const u32 at = addr - MEM_EXTRA_BASE;
    return at < g_mem_extra_size && size <= g_mem_extra_size - at;
}

/* The inline accessors.
 *
 * On the EE a guest address needs neither a test nor a table. Two entries of
 * the TLB (platform/ps2/guest_map.c) put the RAM image and the scratchpad at
 * the same distance from their guest addresses:
 *
 *   80000000h-801FFFFFh  + EC800000h  ->  6C800000h  the RAM image
 *   1F800000h-1F8003FFh  + EC800000h  ->  0C000000h  the EE's own scratchpad
 *   80800000h-809FFFFFh  + EC800000h  ->  6D000000h  the extra part (a third entry, while there is one)
 *
 * so an access is one addition and one load or store. Everything else (the
 * mirrors at 0 and A0000000h, addresses that are not a multiple of the size,
 * addresses of nothing) is an address without a page: the exception's handler
 * does the access as mem_read_other and mem_write_other would, and counts it.
 * That costs microseconds, so the game's code has none in its regular paths:
 * a build with MEM_STRAYS=1 tests every access instead and logs who strays.
 *
 * On the host, and in that build: one test for the common case (KSEG0 RAM, at
 * an address aligned as the game's instructions needed it), then the
 * scratchpad; the rest goes out of line (core/mem.c).
 *
 * The access itself is an aligned word or halfword, not a memcpy: the
 * compiler made byte loads of those, at some 28,000 places. */
typedef u32 __attribute__((may_alias)) MemWord;
typedef u16 __attribute__((may_alias)) MemHalf;

#define MEM_MAP_OFFSET 0xEC800000u
#if (defined(_EE) && !defined(MEM_STRAYS)) || defined(AC3_FIXED_RAM)   /* (the latter: tools/tests/flight_cost.py) */
#define MEM_MAPPED 1
#endif

#if (defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)) || defined(AC3_WATCH_TABLES)
/* (test builds, and tools/tests/flight_compare.py: what is written where one
 * of the picture's tables is named is lost, gpu/draw_tables.c; who did it is
 * told) */
extern int g_ot_watch;
void ot_watch_write(u32 addr, u32 value);
#define MEM_WATCH(addr, value) do { if (g_ot_watch) ot_watch_write(addr, value); } while (0)
#else
#define MEM_WATCH(addr, value) ((void)0)
#endif

#ifdef AC3_WATCH_TABLES
#define MEM_WATCH_PART(addr, value) MEM_WATCH(addr, value)
#else
#define MEM_WATCH_PART(addr, value) ((void)0)
#endif

#ifdef MEM_MAPPED
#define MEM_AT(type, addr) (*(type *)(uintptr_t)(u32)((addr) + MEM_MAP_OFFSET))
AC3_INLINE u32 mem_r32(u32 addr) { return MEM_AT(const MemWord, addr); }
AC3_INLINE u32 mem_r16(u32 addr) { return MEM_AT(const MemHalf, addr); }
AC3_INLINE u32 mem_r8(u32 addr)  { return MEM_AT(const u8, addr); }
AC3_INLINE void mem_w32(u32 addr, u32 value) { MEM_WATCH(addr, value); MEM_AT(MemWord, addr) = value; }
AC3_INLINE void mem_w16(u32 addr, u32 value) { MEM_WATCH_PART(addr, value); MEM_AT(MemHalf, addr) = (u16)value; }
AC3_INLINE void mem_w8(u32 addr, u32 value)  { MEM_WATCH_PART(addr, value); MEM_AT(u8, addr) = (u8)value; }
#else
AC3_INLINE bool mem_is_ram(u32 addr, u32 size)
{
    return (addr & (0xFFFFFFFFu - (MEM_RAM_SIZE - 1u) + (size - 1u))) == 0x80000000u;
}
AC3_INLINE bool mem_is_scratch(u32 addr, u32 size)
{
    return (addr & (0xFFFFFFFFu - (MEM_SCRATCH_SIZE - 1u) + (size - 1u))) == MEM_SCRATCH_BASE;
}
AC3_INLINE u8 *mem_ram_at(u32 addr) { return g_mem_ram + (addr - 0x80000000u); }
AC3_INLINE u8 *mem_scratch_at(u32 addr) { return g_mem_scratch + (addr - MEM_SCRATCH_BASE); }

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
AC3_INLINE void mem_w32(u32 addr, u32 value)
{
    MEM_WATCH(addr, value);
    if (mem_is_ram(addr, 4)) *(MemWord *)(void *)mem_ram_at(addr) = value;
    else if (mem_is_scratch(addr, 4)) *(MemWord *)(void *)mem_scratch_at(addr) = value;
    else mem_write_other(addr, value, 4);
}
AC3_INLINE void mem_w16(u32 addr, u32 value)
{
    MEM_WATCH_PART(addr, value);
    if (mem_is_ram(addr, 2)) *(MemHalf *)(void *)mem_ram_at(addr) = (u16)value;
    else if (mem_is_scratch(addr, 2)) *(MemHalf *)(void *)mem_scratch_at(addr) = (u16)value;
    else mem_write_other(addr, value & 0xFFFFu, 2);
}
AC3_INLINE void mem_w8(u32 addr, u32 value)
{
    MEM_WATCH_PART(addr, value);
    if (mem_is_ram(addr, 1)) *mem_ram_at(addr) = (u8)value;
    else if (mem_is_scratch(addr, 1)) *mem_scratch_at(addr) = (u8)value;
    else mem_write_other(addr, value & 0xFFu, 1);
}
#endif

/* Signed loads: the value sign-extended to 32 bits. */
AC3_INLINE s32 mem_r32s(u32 addr) { return (s32)mem_r32(addr); }
AC3_INLINE s32 mem_r16s(u32 addr) { return sext16(mem_r16(addr)); }
AC3_INLINE s32 mem_r8s(u32 addr)  { return sext8(mem_r8(addr)); }

#endif
