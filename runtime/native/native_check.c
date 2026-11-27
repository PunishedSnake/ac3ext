/* Host check mode for native replacements (built with AC3_NATIVE_CHECK).
 *
 * AC3_NATIVE=0  run the recompiled code only (native functions disabled)
 * AC3_NATIVE=1  run the native functions (default)
 * AC3_NATIVE=2  compare every native call against the recompiled function
 * AC3_NATIVE=N  (N > 2) compare every Nth call
 *
 * A compared call snapshots the CPU, RAM and scratchpad, runs the recompiled
 * function (nested dispatch with native overrides off), records its state and
 * block-edge sequence, rewinds, runs the native function and checks that RAM,
 * scratchpad, registers, GTE state and the edge sequence are identical.
 * Interrupts are held off during both runs (the budget is parked high) and
 * guest time is charged afterwards from the native run's edge count. Calls that
 * touch I/O cannot be rewound exactly and are reported as unverifiable.
 */
#ifdef AC3_NATIVE_CHECK
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "native.h"
#include "ac3rt.h"
#include "devices.h"

int g_edge_log_on, g_native_ref;
uint32_t g_io_count;

static uint32_t *s_log, s_n, s_cap;
void ac3_edge_log(uint32_t pc)
{
    if (s_n == s_cap) { s_cap = s_cap ? s_cap * 2 : 65536; s_log = realloc(s_log, s_cap * 4u); }
    s_log[s_n++] = pc;
}

static int s_mode = -1;
static uint8_t *s_ram0, *s_ramR;
static uint8_t s_scr0[0x400], s_scrR[0x400];
static uint32_t *s_logR, s_nR, s_capR;
static uint64_t s_calls, s_checked, s_bad, s_unverif;

static void init(void)
{
    const char *e = getenv("AC3_NATIVE");
    s_mode = e ? atoi(e) : 1;
    if (s_mode == 0) g_native_ref = 1;          /* wrappers fall through to the recompiled bodies */
    if (s_mode >= 2) { s_ram0 = malloc(PSX_RAM_SIZE); s_ramR = malloc(PSX_RAM_SIZE); }
    rt_log("native: mode %d\n", s_mode);
}

static int diff_regs(uint32_t entry, const CPUState *r, const CPUState *n)
{
    int bad = 0;
    for (int i = 1; i < 32; i++)
        if (r->gpr[i] != n->gpr[i] && bad++ < 8)
            rt_log("  gpr[%d] recomp %08X native %08X\n", i, r->gpr[i], n->gpr[i]);
    if ((r->hi != n->hi || r->lo != n->lo) && bad++ < 8) rt_log("  hi/lo differ\n");
    if (r->pc != n->pc && bad++ < 8) rt_log("  pc recomp %08X native %08X\n", r->pc, n->pc);
    for (int i = 0; i < 32; i++) {
        if (r->gte_data[i] != n->gte_data[i] && bad++ < 8)
            rt_log("  gte_data[%d] recomp %08X native %08X\n", i, r->gte_data[i], n->gte_data[i]);
        if (r->gte_ctrl[i] != n->gte_ctrl[i] && bad++ < 8)
            rt_log("  gte_ctrl[%d] recomp %08X native %08X\n", i, r->gte_ctrl[i], n->gte_ctrl[i]);
    }
    (void)entry;
    return bad;
}

static int diff_mem(const char *what, uint32_t base, const uint8_t *r, const uint8_t *n, uint32_t size)
{
    int bad = 0;
    for (uint32_t o = 0; o < size; o += 4)
        if (memcmp(r + o, n + o, 4)) {
            if (bad++ < 8) {
                uint32_t a, b; memcpy(&a, r + o, 4); memcpy(&b, n + o, 4);
                rt_log("  %s %08X recomp %08X native %08X\n", what, base + o, a, b);
            }
        }
    return bad;
}

void ac3_native_check(CPUState *cpu, uint32_t entry, void (*nat)(CPUState *))
{
    if (s_mode < 0) init();
    s_calls++;
    if (s_mode == 1 || (s_mode > 2 && s_calls % (uint64_t)s_mode)) { nat(cpu); return; }

    const CPUState c0 = *cpu;
    memcpy(s_ram0, g_ram, PSX_RAM_SIZE);
    memcpy(s_scr0, g_psx_scratch, 0x400);
    const int32_t b0 = g_edge_budget;
    const uint32_t io0 = g_io_count, ra = cpu->gpr[31], sp = cpu->gpr[29];
    const int32_t PARK = 0x40000000;

    /* reference: the recompiled function, through the dispatcher */
    g_native_ref = 1; g_edge_log_on = 1; s_n = 0; g_edge_budget = PARK;
    cpu->pc = entry;
    rt_run_until(cpu, ra, sp);
    g_native_ref = 0; g_edge_log_on = 0;
    const CPUState cR = *cpu;
    memcpy(s_ramR, g_ram, PSX_RAM_SIZE);
    memcpy(s_scrR, g_psx_scratch, 0x400);
    if (s_n > s_capR) { s_capR = s_n; s_logR = realloc(s_logR, s_capR * 4u); }
    memcpy(s_logR, s_log, s_n * 4u); s_nR = s_n;
    const uint32_t ioR = g_io_count - io0;

    /* native, from the same state */
    *cpu = c0;
    memcpy(g_ram, s_ram0, PSX_RAM_SIZE);
    memcpy(g_psx_scratch, s_scr0, 0x400);
    g_io_count = io0;
    g_edge_log_on = 1; s_n = 0; g_edge_budget = PARK;
    cpu->pc = entry;
    nat(cpu);
    g_edge_log_on = 0;
    const int32_t used = PARK - g_edge_budget;

    s_checked++;
    int bad = diff_regs(entry, &cR, cpu);
    bad += diff_mem("ram", 0x80000000u, s_ramR, g_ram, PSX_RAM_SIZE);
    bad += diff_mem("scratch", 0x1F800000u, s_scrR, g_psx_scratch, 0x400);
    if (s_nR != s_n) { bad++; rt_log("  edges: recomp %u native %u\n", s_nR, s_n); }
    for (uint32_t i = 0; i < s_n && i < s_nR; i++)
        if (s_logR[i] != s_log[i]) {
            bad++;
            rt_log("  edge #%u: recomp %08X native %08X (prev %08X)\n", i, s_logR[i], s_log[i], i ? s_log[i - 1] : 0);
            break;
        }
    if (ioR) s_unverif++;
    if (bad) {
        rt_log("native %08X: MISMATCH on call %llu (%d differences%s)\n", entry,
               (unsigned long long)s_calls, bad, ioR ? ", call did I/O" : "");
        if (++s_bad >= 5) rt_fatal("native: too many mismatches\n");
    }
    if ((s_checked & 1023u) == 0)
        rt_log("native: %llu calls checked, %llu mismatches, %llu with I/O\n",
               (unsigned long long)s_checked, (unsigned long long)s_bad, (unsigned long long)s_unverif);

    /* charge the native run's guest time; deliver anything that came due */
    g_edge_budget = b0 - used;
    if (g_edge_budget < 0) psx_check_interrupts_at(cpu, ra);
}
#endif
