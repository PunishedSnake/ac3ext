/*
 * core/mem.c - guest memory accesses outside main RAM.
 */
#include "core/mem.h"
#include "ac3/gs_rec.h"

/* Staged packets (ac3/gs_rec.h, logic/draw_records.c): producers build
 * their packets at GR_STAGE_BASE, EE memory outside the PS1's address
 * space; read as draw records when their stage closes, never linked in
 * guest RAM. */
#if defined(AC3_NATIVE_PS2) && defined(_EE)
_Static_assert(GR_STAGE_BASE == 0x80000000u + MEM_RAM_SIZE && MEM_FAST_SIZE == MEM_RAM_SIZE + GR_STAGE_SIZE, "the stage behind the RAM");
#define STAGE_MEM (g_mem_ram + MEM_RAM_SIZE)
#else
u8 g_gr_stage[GR_STAGE_SIZE] __attribute__((aligned(64)));
#define STAGE_MEM g_gr_stage
#endif
u8 *mem_ptr(u32 addr, u32 size)
{
    if (mem_in_ram(addr, size)) return g_mem_ram + (addr & 0x1FFFFFu);
    if (size <= GR_STAGE_SIZE && addr - GR_STAGE_BASE <= GR_STAGE_SIZE - size) return STAGE_MEM + (addr - GR_STAGE_BASE);
    if ((addr & ~(MEM_SCRATCH_SIZE - 1u)) == MEM_SCRATCH_BASE && (addr - MEM_SCRATCH_BASE) + size <= MEM_SCRATCH_SIZE)
        return g_mem_scratch + (addr - MEM_SCRATCH_BASE);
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
    u8 *p = mem_ptr(addr, size);
    if (!p) { mem_slow_write(addr, value, size); return; }
    if (size == 4) memcpy(p, &value, 4);
    else if (size == 2) { const u16 v = (u16)value; memcpy(p, &v, 2); }
    else *p = (u8)value;
}
