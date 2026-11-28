/* AC3ext entry point: load the resident program and run the dispatch loop.
 *
 * Boot model: the PS1 loader (SLPS_020.20) and BIOS are not executed. The
 * runtime loads ACE3.BIN itself (PS-X EXE, found by storage.c) and enters it, and BIOS calls are
 * served by HLE (cpu.c). Whether the loader does anything ACE3.BIN depends on
 * is an open M1 question.
 */
#include <stdlib.h>
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

#define PSX_STACK    0x801FFF00u     /* SYSTEM.CNF: STACK = 801FFF00 */

static CPUState g_cpu;

int exe_load(CPUState *cpu, const char *path, uint32_t sp)
{
    FILE *f = storage_open(path);
    if (!f) { rt_log("cannot open %s\n", path); return -1; }
    uint8_t hdr[0x800];
    if (fread(hdr, 1, sizeof hdr, f) != sizeof hdr || memcmp(hdr, "PS-X EXE", 8) != 0) {
        fclose(f); rt_log("%s: not a PS-X EXE\n", path); return -1;
    }
    uint32_t pc0, gp0, t_addr, t_size, b_addr, b_size;
    memcpy(&pc0, hdr + 0x10, 4); memcpy(&gp0, hdr + 0x14, 4);
    memcpy(&t_addr, hdr + 0x18, 4); memcpy(&t_size, hdr + 0x1C, 4);
    memcpy(&b_addr, hdr + 0x28, 4); memcpy(&b_size, hdr + 0x2C, 4);
    uint32_t off = psx_phys(t_addr) & (PSX_RAM_SIZE - 1);
    if (off + t_size > PSX_RAM_SIZE) { fclose(f); rt_log("%s: text outside RAM\n", path); return -1; }
    size_t got = fread(g_ram + off, 1, t_size, f);
    fclose(f);
    if (got != t_size) { rt_log("%s: short read %u/%" PRIu32 "\n", path, (unsigned)got, t_size); return -1; }
    if (b_size) memset(g_ram + (psx_phys(b_addr) & (PSX_RAM_SIZE - 1)), 0, b_size);
    cpu->pc = pc0;
    cpu->gpr[28] = gp0;
    cpu->gpr[29] = cpu->gpr[30] = sp;
    rt_log("loaded %s: text %08" PRIX32 "+%" PRIX32 ", entry %08" PRIX32 "\n", path, t_addr, t_size, pc0);
    return 0;
}

static uint64_t s_steps;

/* Dispatch front cache: a PC whose variant passed the CRC gate stays valid
 * until a watched code line is written (g_code_gen_any changes); hits skip the
 * variant search and gate. Filled by the generated dispatcher through
 * ac3_dispatch_note() (hooked in at build time, see Makefile). */
typedef void (*ac3_fn)(CPUState *);
#define FC_SIZE 8192u
static struct { uint32_t pc, gen; ac3_fn fn; } s_fc[FC_SIZE];

void ac3_dispatch_note(uint32_t addr, ac3_fn fn)
{
    uint32_t i = (addr >> 2) & (FC_SIZE - 1);
    s_fc[i].pc = addr; s_fc[i].fn = fn; s_fc[i].gen = g_code_gen_any;
}
#ifdef AC3_TRACE
static uint32_t s_ring[16][2], s_ring_i;
#endif
#ifndef _EE
static uint64_t s_max_steps;
static uint32_t s_watch;                 /* host: AC3_WATCH=addr prints that word in trace lines */
#endif

/* Dispatch loop; nested for exceptions, guest calls made by the HLE BIOS and
 * calls from native code into recompiled code (stop_pc/stop_sp: the return
 * address and stack pointer of the caller; stop_pc 1 never matches). */
static inline __attribute__((always_inline)) void run_loop(CPUState *cpu, volatile int *stop, uint32_t stop_pc, uint32_t stop_sp)
{
    while (!*stop) {
        if (cpu->pc == RT_RETURN_MAGIC) return;
        if (cpu->pc == stop_pc && cpu->gpr[29] == stop_sp) return;
        if ((cpu->pc & 0x1FFFFF00u) == 0 && bios_hle_dispatch(cpu))   /* A0/B0/C0 vectors only */
            continue;
        uint32_t pc = cpu->pc;
        g_psx_last_fn_entry = pc;
#ifdef AC3_TRACE
        if ((s_steps & 0xFFFFFu) == 0)
            rt_log("[trace] %llu dispatches, pc %08" PRIX32 " ra %08" PRIX32 " | sr %08" PRIX32
                   " istat %03" PRIX32 " imask %03" PRIX32 " irqs %" PRIu32 " t %llu ms\n",
                   (unsigned long long)s_steps, pc, cpu->gpr[31], cpu->cop0[12], g_istat, g_imask, g_irq_taken, (unsigned long long)(rt_time_us() / 1000));
#ifndef _EE
        if ((s_steps & 0xFFFFFu) == 0 && s_watch)
            rt_log("[watch] %08" PRIX32 " = %08" PRIX32 "\n", s_watch, psx_read_word(s_watch));
#endif
#endif
#ifndef _EE
        if (s_max_steps && s_steps >= s_max_steps) {
            rt_log("stopping after %llu dispatches at pc %08" PRIX32 "\n", (unsigned long long)s_steps, pc);
            exit(0);
        }
#endif
#ifdef AC3_TRACE
        { s_ring[s_ring_i & 15][0] = pc; s_ring[s_ring_i & 15][1] = cpu->gpr[31]; s_ring_i++; }
#endif
        s_steps++;
        { extern uint32_t g_prof_dispatches; g_prof_dispatches++; }
        {   uint32_t fi = (pc >> 2) & (FC_SIZE - 1);
            if (s_fc[fi].pc == pc && s_fc[fi].gen == g_code_gen_any) { s_fc[fi].fn(cpu); continue; }
        }
        if (!psx_overlay_dispatch(cpu, pc)) {
#ifdef AC3_TRACE
            for (uint32_t k = 0; k < 16; k++) { uint32_t j = (s_ring_i + k) & 15;
                rt_log("  recent dispatch %08" PRIX32 " ra %08" PRIX32 "\n", s_ring[j][0], s_ring[j][1]); }
            rt_log("  irq depth %d hook %08" PRIX32 " epc %08" PRIX32 "\n", irq_in_exception(), irq_hook_get(), cpu->cop0[14]);
#endif
            rt_fatal("no native code for pc %08" PRIX32 " (ra %08" PRIX32 ") after %llu dispatches\n",
                     pc, cpu->gpr[31], (unsigned long long)s_steps);
        }
    }
}

void rt_run(CPUState *cpu, volatile int *stop) { run_loop(cpu, stop, 1u, 0u); }

void rt_run_until(CPUState *cpu, uint32_t stop_pc, uint32_t stop_sp)
{
    static volatile int never;
    run_loop(cpu, &never, stop_pc, stop_sp);
}

uint32_t rt_call_guest(CPUState *cpu, uint32_t addr, uint32_t a0, uint32_t a1)
{
    uint32_t save_pc = cpu->pc, save_ra = cpu->gpr[31];
    static volatile int never;
    cpu->gpr[4] = a0; cpu->gpr[5] = a1;
    cpu->gpr[31] = RT_RETURN_MAGIC;
    cpu->pc = addr;
    rt_run(cpu, &never);
    cpu->pc = save_pc; cpu->gpr[31] = save_ra;
    return cpu->gpr[2];
}

int main(int argc, char **argv)
{
    rt_log("AC3ext runtime\n");
    { extern void iop_init(void); iop_init(); }
    const char *base = storage_init(argc > 1 ? argv[1] : NULL, argc > 0 ? argv[0] : NULL);
    if (!base)
        rt_fatal("game files not found (need ACE3.BIN, ACE.BPB, ... in host: or mass:/AC3EXT/)\n");
    rt_log("game files: %s\n", base);
    cdrom_open("DISC1.BIN");
    display_init();
    prof_pc_init();
    input_init();
    audio_out_init();
    memcard_init();
    memset(&g_cpu, 0, sizeof g_cpu);
    g_rt_cpu = &g_cpu;
    g_cpu.read_word  = psx_read_word;   g_cpu.write_word = psx_write_word;
    g_cpu.read_half  = psx_read_half;   g_cpu.write_half = psx_write_half;
    g_cpu.read_byte  = psx_read_byte;   g_cpu.write_byte = psx_write_byte;
    g_cpu.read_fudge = 0x20; g_cpu.ld_which_t = 0x20;   /* no pending load */
    g_cpu.cop0[12] = 0x00000401u;                        /* SR: IEc + IM2, as the BIOS leaves it */
    if (exe_load(&g_cpu, "ACE3.BIN", PSX_STACK) != 0)
        rt_fatal("could not load ACE3.BIN\n");
#ifndef _EE
    const char *lim = getenv("AC3_MAX_DISPATCH");
    s_max_steps = lim ? strtoull(lim, NULL, 0) : 0;
    const char *w = getenv("AC3_WATCH");
    s_watch = w ? (uint32_t)strtoul(w, NULL, 0) : 0;
#endif
    static volatile int forever;
    { extern void irq_time_init(void); irq_time_init(); }
    { extern void ac3_regs_init(void); ac3_regs_init(); }
    rt_run(&g_cpu, &forever);
    return 0;
}
