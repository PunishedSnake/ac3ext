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

int main(int argc, char **argv)
{
    rt_log("AC3ext runtime (M1 bring-up)\n");
    const char *base = storage_init(argc > 1 ? argv[1] : NULL);
    if (!base)
        rt_fatal("game files not found (need ACE3.BIN, ACE.BPB, ... in host: or mass:/AC3EXT/)\n");
    rt_log("game files: %s\n", base);
    memset(&g_cpu, 0, sizeof g_cpu);
    g_cpu.read_word  = psx_read_word;   g_cpu.write_word = psx_write_word;
    g_cpu.read_half  = psx_read_half;   g_cpu.write_half = psx_write_half;
    g_cpu.read_byte  = psx_read_byte;   g_cpu.write_byte = psx_write_byte;
    g_cpu.read_fudge = 0x20; g_cpu.ld_which_t = 0x20;   /* no pending load */
    g_cpu.cop0[12] = 0x00000000u;   /* SR */
    if (exe_load(&g_cpu, "ACE3.BIN", PSX_STACK) != 0)
        rt_fatal("could not load ACE3.BIN\n");

#ifndef _EE
    /* Host harness: AC3_MAX_DISPATCH=N exits cleanly after N dispatches (tests, profiling). */
    const char *lim = getenv("AC3_MAX_DISPATCH");
    uint64_t max_steps = lim ? strtoull(lim, NULL, 0) : 0;
#endif
    for (uint64_t steps = 0;; steps++) {
#ifndef _EE
        if (max_steps && steps >= max_steps) {
            rt_log("stopping after %llu dispatches at pc %08" PRIX32 "\n", (unsigned long long)steps, g_cpu.pc);
            return 0;
        }
#endif
        if (bios_hle_dispatch(&g_cpu))
            continue;
        uint32_t pc = g_cpu.pc;
        g_psx_last_fn_entry = pc;
#ifdef AC3_TRACE
        if ((steps & 0xFFFFFu) == 0)
            rt_log("[trace] %llu dispatches, pc %08" PRIX32 " ra %08" PRIX32 "\n",
                   (unsigned long long)steps, pc, g_cpu.gpr[31]);
#endif
        if (!psx_overlay_dispatch(&g_cpu, pc))
            rt_fatal("no native code for pc %08" PRIX32 " (ra %08" PRIX32 ") after %llu dispatches\n",
                     pc, g_cpu.gpr[31], (unsigned long long)steps);
    }
}
