/* Guest memory: PS1 RAM, scratchpad and I/O, with code-page write tracking. */
#include <string.h>
#include "ac3rt.h"

#ifdef _EE
register uint8_t *ac3_ram   asm("$22");            /* see ac3_fast.h */
register uint8_t *ac3_watch asm("$21");
#endif

/* The fast-path macros from psx_block_edge.h would rewrite the definitions below. */
#undef psx_cyc_load_word
#undef psx_cyc_load_half
#undef psx_cyc_load_byte
#undef psx_cyc_lwc2_read

uint8_t  g_ram[PSX_RAM_SIZE] __attribute__((aligned(64)));
uint8_t *g_psx_ram = g_ram;
uint32_t g_psx_ram_mask = PSX_RAM_SIZE - 1;
uint8_t  g_psx_scratch[PSX_SCRATCH_SIZE] __attribute__((aligned(64)));
uint8_t  g_code_watch[PSX_PAGES];
uint32_t g_code_gen[PSX_PAGES];
uint32_t g_code_gen_any;
uint32_t g_guest_writes;                 /* guest stores outside the current stack frame (idle detection) */
CPUState *g_rt_cpu;                       /* the guest CPU (main.c) */

/* Stores into the current stack frame (loop counters of a poll loop) don't count as work. */
static inline void note_write(uint32_t addr)
{
    uint32_t sp = g_rt_cpu ? g_rt_cpu->gpr[29] : 0;
    if ((uint32_t)(addr - (sp - 0x400u)) >= 0x800u) g_guest_writes++;
}

/* Symbols the generated code references for diagnostics. */
uint32_t g_debug_last_store_pc;
volatile uint32_t g_psx_last_fn_entry;
uint64_t psx_hr_bus_callbacks[2][3];

#ifdef AC3_TRACE
uint32_t g_touch_hist[PSX_PAGES];
#endif
void ac3_code_touch(uint32_t off)
{
    uint32_t page = off >> PSX_PAGE_SHIFT;
#ifdef AC3_TRACE
    g_touch_hist[page]++;
#endif
    g_code_gen[page]++;
    g_code_gen_any++;
}

static inline void touch(uint32_t off)
{
    uint32_t page = off >> PSX_PAGE_SHIFT;
    if (g_code_watch[page]) {
        g_code_gen[page]++;
        g_code_gen_any++;
    }
}

uint32_t psx_read_word(uint32_t addr)
{
    uint32_t p = psx_phys(addr), v;
    if (p < PSX_RAM_MIRROR_END) { memcpy(&v, g_ram + (p & (PSX_RAM_SIZE - 1)), 4); return v; }
    if (p - PSX_SCRATCH_BASE < PSX_SCRATCH_SIZE) { memcpy(&v, g_psx_scratch + (p - PSX_SCRATCH_BASE), 4); return v; }
    return io_read(p, 4);
}

uint16_t psx_read_half(uint32_t addr)
{
    uint32_t p = psx_phys(addr);
    uint16_t v;
    if (p < PSX_RAM_MIRROR_END) { memcpy(&v, g_ram + (p & (PSX_RAM_SIZE - 1)), 2); return v; }
    if (p - PSX_SCRATCH_BASE < PSX_SCRATCH_SIZE) { memcpy(&v, g_psx_scratch + (p - PSX_SCRATCH_BASE), 2); return v; }
    return (uint16_t)io_read(p, 2);
}

uint8_t psx_read_byte(uint32_t addr)
{
    uint32_t p = psx_phys(addr);
    if (p < PSX_RAM_MIRROR_END) return g_ram[p & (PSX_RAM_SIZE - 1)];
    if (p - PSX_SCRATCH_BASE < PSX_SCRATCH_SIZE) return g_psx_scratch[p - PSX_SCRATCH_BASE];
    return (uint8_t)io_read(p, 1);
}

void psx_write_word(uint32_t addr, uint32_t value)
{
    note_write(addr);
    uint32_t p = psx_phys(addr);
    if (p < PSX_RAM_MIRROR_END) { uint32_t o = p & (PSX_RAM_SIZE - 1); touch(o); memcpy(g_ram + o, &value, 4); return; }
    if (p - PSX_SCRATCH_BASE < PSX_SCRATCH_SIZE) { memcpy(g_psx_scratch + (p - PSX_SCRATCH_BASE), &value, 4); return; }
    if (addr == 0xFFFE0130u) return;   /* cache control (KSEG2) */
    io_write(p, value, 4);
}

void psx_write_half(uint32_t addr, uint16_t value)
{
    note_write(addr);
    uint32_t p = psx_phys(addr);
    if (p < PSX_RAM_MIRROR_END) { uint32_t o = p & (PSX_RAM_SIZE - 1); touch(o); memcpy(g_ram + o, &value, 2); return; }
    if (p - PSX_SCRATCH_BASE < PSX_SCRATCH_SIZE) { memcpy(g_psx_scratch + (p - PSX_SCRATCH_BASE), &value, 2); return; }
    io_write(p, value, 2);
}

void psx_write_byte(uint32_t addr, uint8_t value)
{
    note_write(addr);
    uint32_t p = psx_phys(addr);
    if (p < PSX_RAM_MIRROR_END) { uint32_t o = p & (PSX_RAM_SIZE - 1); touch(o); g_ram[o] = value; return; }
    if (p - PSX_SCRATCH_BASE < PSX_SCRATCH_SIZE) { g_psx_scratch[p - PSX_SCRATCH_BASE] = value; return; }
    io_write(p, value, 1);
}

/* Cycle-model entry points used by the generated code when cycle accuracy is off. */
uint8_t psx_cyc_load_byte(CPUState *cpu, uint32_t addr, uint32_t rt, uint32_t reg_mask)
{
    (void)cpu; (void)rt; (void)reg_mask;
    return psx_read_byte(addr);
}

uint32_t psx_cyc_lwc2_read(CPUState *cpu, uint32_t addr)
{
    (void)cpu;
    return psx_read_word(addr);
}

/* Block copies between guest RAM and the host (DMA fast paths). addr is a
 * guest address; RAM wraps at 2 MB like the DMA address counter. */
void ram_write_block(uint32_t addr, const uint32_t *src, uint32_t words)
{
    uint32_t o = addr & 0x1FFFFC;
    while (words) {
        uint32_t run = (PSX_RAM_SIZE - o) / 4;
        if (run > words) run = words;
        for (uint32_t pg = o >> PSX_PAGE_SHIFT; pg <= (o + run * 4 - 1) >> PSX_PAGE_SHIFT; pg++)
            if (g_code_watch[pg]) { g_code_gen[pg]++; g_code_gen_any++; }
        memcpy(g_ram + o, src, run * 4);
        g_guest_writes++;
        src += run; words -= run; o = 0;
    }
}

void ram_read_block(uint32_t addr, uint32_t *dst, uint32_t words)
{
    uint32_t o = addr & 0x1FFFFC;
    while (words) {
        uint32_t run = (PSX_RAM_SIZE - o) / 4;
        if (run > words) run = words;
        memcpy(dst, g_ram + o, run * 4);
        dst += run; words -= run; o = 0;
    }
}

/* Fixed registers the generated code addresses guest RAM through (EE). */
void ac3_regs_init(void)
{
#ifdef _EE
    ac3_ram = g_ram;
    ac3_watch = g_code_watch;
#endif
}
