/*
 * core/mem.c - guest memory accesses outside main RAM.
 */
#include "core/mem.h"

u8 *g_mem_extra;
u32 g_mem_extra_size;

u8 *mem_ptr(u32 addr, u32 size)
{
    if (mem_in_ram(addr, size)) return g_mem_ram + (addr & 0x1FFFFFu);
    if ((addr & ~(MEM_SCRATCH_SIZE - 1u)) == MEM_SCRATCH_BASE && (addr - MEM_SCRATCH_BASE) + size <= MEM_SCRATCH_SIZE)
        return g_mem_scratch + (addr - MEM_SCRATCH_BASE);
    if (mem_in_extra(addr, size)) return g_mem_extra + (addr - MEM_EXTRA_BASE);
    return NULL;
}

u32 mem_read_other(u32 addr, u32 size)
{
    /* the scratchpad first: the game's hot work areas (terrain, models, effects) */
    const u32 o = addr - MEM_SCRATCH_BASE;
    if (__builtin_expect(o <= MEM_SCRATCH_SIZE - size, 1)) {
        const u8 *q = g_mem_scratch + o;
        if (size == 4) return (u32)q[0] | (u32)q[1] << 8 | (u32)q[2] << 16 | (u32)q[3] << 24;
        if (size == 2) return (u32)q[0] | (u32)q[1] << 8;
        return q[0];
    }
#ifdef MEM_STRAYS
    mem_stray(addr, size, __builtin_return_address(0));
#endif
    const u8 *p = mem_ptr(addr, size);
    if (!p) return mem_slow_read(addr, size);
    if (size == 4) { u32 v; memcpy(&v, p, 4); return v; }
    if (size == 2) { u16 v; memcpy(&v, p, 2); return v; }
    return *p;
}

void mem_write_other(u32 addr, u32 value, u32 size)
{
    const u32 o = addr - MEM_SCRATCH_BASE;
    if (__builtin_expect(o <= MEM_SCRATCH_SIZE - size, 1)) {
        u8 *q = g_mem_scratch + o;
        q[0] = (u8)value;
        if (size >= 2) q[1] = (u8)(value >> 8);
        if (size == 4) { q[2] = (u8)(value >> 16); q[3] = (u8)(value >> 24); }
        return;
    }
#ifdef MEM_STRAYS
    mem_stray(addr, size | 0x80u, __builtin_return_address(0));
#endif
    u8 *p = mem_ptr(addr, size);
    if (!p) { mem_slow_write(addr, value, size); return; }
    if (size == 4) memcpy(p, &value, 4);
    else if (size == 2) { const u16 v = (u16)value; memcpy(p, &v, 2); }
    else *p = (u8)value;
}
