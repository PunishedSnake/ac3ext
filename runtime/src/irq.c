/* Interrupt controller, VBlank tick and exception delivery through the HLE BIOS.
 *
 * Delivery model (same as psxrecomp's runtime): generated code calls
 * psx_check_interrupts_at() at block edges. When an enabled interrupt is
 * pending we run the whole exception synchronously, as nested guest
 * execution, and return once the handler has executed ReturnFromException.
 * The generated code then continues with its own continuation.
 *
 * Kernel behaviour emulated (psx-spx "Kernel: exception handling"):
 *   1. save the interrupted context (the TCB), EPC = resume pc, push SR bits
 *   2. call the SysEnqIntRP priority chains (priority 0 first)
 *   3. if HookEntryInt set an exit hook: longjmp(hook, 1); the game's handler
 *      ends in ReturnFromException. Otherwise return from the exception.
 */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

uint32_t g_istat, g_imask;

static CPUState s_saved;
static int      s_in_exception;
static volatile int s_exception_done;
static uint32_t s_hook;                    /* jmp_buf address, 0 = none */
uint32_t g_irq_taken;                      /* exceptions delivered (diagnostics) */
uint32_t irq_hook_get(void) { return s_hook; }
static uint32_t s_chain[4][8];
static int      s_chain_n[4];


/* ---- time ----
 * Guest time: a cycle counter advanced at every block edge. All device timing
 * (VBlank, root counters, CD sectors) runs on guest time, so the game's
 * poll-count timeouts see PS1-speed time no matter how fast native code runs,
 * and execution is deterministic. Real time only paces output: at each VBlank
 * we wait until real time has caught up with guest time (AC3_NO_PACING=1 on
 * the host harness disables this for fast-forward runs). */
#define PSX_CLOCK_HZ        33868800u
#define CYCLES_PER_EDGE     12u           /* R3000 block incl. load delays; libetc's VSync wait needs > 9 */
#define CYCLES_PER_VBLANK   (PSX_CLOCK_HZ / 60u)          /* 564480; NTSC is 59.94 Hz, see pacing */

static uint64_t s_cycles;
static int      s_pacing = 1;

uint64_t rt_time_us(void) { return s_cycles * 1000000u / PSX_CLOCK_HZ; }

#ifdef _EE
static uint64_t real_us(void)
{
    static uint32_t last;
    static uint64_t acc;                   /* EE COP0 Count runs at 294.912 MHz */
    uint32_t now;
    __asm__ volatile("mfc0 %0, $9" : "=r"(now));
    acc += (uint32_t)(now - last);
    last = now;
    return acc / 295u;
}
#else
#include <stdlib.h>
#include <time.h>
static uint64_t real_us(void)
{
    static uint64_t base;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint64_t t = (uint64_t)ts.tv_sec * 1000000u + (uint64_t)ts.tv_nsec / 1000u;
    if (!base) base = t;
    return t - base;
}
#endif

static void pace(void)
{
    static uint64_t real0, guest0;
    static int init;
    if (!init) {
        init = 1;
#ifndef _EE
        const char *e = getenv("AC3_NO_PACING");
        s_pacing = !(e && *e == '1');
#endif
        real0 = real_us(); guest0 = rt_time_us();
    }
    if (!s_pacing || display_paces()) return;   /* the display's VSync wait paces the PS2 build */
    uint64_t target = rt_time_us() - guest0;
    uint64_t now = real_us() - real0;
    if (now > target + 100000u) { real0 = real_us() - target; return; }   /* far behind: don't try to catch up */
    while (real_us() - real0 < target) { }
}

void irq_raise(int line) { g_istat |= 1u << line; }
int  irq_in_exception(void) { return s_in_exception; }
void irq_hook_set(uint32_t jmpbuf) { s_hook = jmpbuf; }

void irq_enqueue_handler(int prio, uint32_t entry)
{
    prio &= 3;
    if (s_chain_n[prio] < 8) s_chain[prio][s_chain_n[prio]++] = entry;
}

void irq_dequeue_handler(int prio, uint32_t entry)
{
    prio &= 3;
    for (int i = 0; i < s_chain_n[prio]; i++)
        if (s_chain[prio][i] == entry) {
            memmove(&s_chain[prio][i], &s_chain[prio][i + 1], (size_t)(s_chain_n[prio] - i - 1) * 4);
            s_chain_n[prio]--;
            return;
        }
}

static uint64_t s_next_vblank = CYCLES_PER_VBLANK;
static uint64_t s_next_service;
#define SERVICE_CYCLES 2048u                       /* devices serviced every ~60 us of guest time */

/* Idle-loop skipping: when execution keeps cycling through the same one or two
 * block edges without a single guest store, the game is polling (VSync, CD,
 * GPU status). Guest time then jumps to the next device event instead of
 * re-running the poll natively for a whole frame. Loops that store (copies,
 * decompression) never qualify, so real work keeps its timing. */
#define IDLE_EDGES 64u
uint32_t g_idle_skips;

static void idle_check(uint32_t pc)
{
    static uint32_t last0, last1, spin, writes;
    if ((pc == last0 || pc == last1) && g_guest_writes == writes) {
        if (++spin >= IDLE_EDGES) {
            uint64_t next = s_next_vblank < s_next_service ? s_next_vblank : s_next_service;
            if (next > s_cycles) { s_cycles = next - CYCLES_PER_EDGE; g_idle_skips++; }
            spin = 0;
        }
    } else {
        spin = 0;
        writes = g_guest_writes;
    }
    last1 = last0; last0 = pc;
}

static void tick(void)
{
    s_cycles += CYCLES_PER_EDGE;
    if (s_cycles < s_next_service && s_cycles < s_next_vblank) return;   /* fast path: one add, two compares */
    if (s_cycles >= s_next_vblank) {
        s_next_vblank += CYCLES_PER_VBLANK;
        irq_raise(RT_IRQ_VBLANK);
        gpu_vblank();
        input_vblank();
        pace();
    }
    if (s_cycles >= s_next_service) {
        s_next_service = s_cycles + SERVICE_CYCLES;
        uint64_t now = rt_time_us();
        timers_tick(now);
        cdrom_tick(now);
    }
}

static void take_exception(CPUState *cpu, uint32_t resume_pc)
{
    if (g_irq_taken++ < 5)
        rt_log("irq: exception #%" PRIu32 " at %08" PRIX32 " istat %03" PRIX32 " imask %03" PRIX32 " hook %08" PRIX32 "\n",
               g_irq_taken, resume_pc, g_istat, g_imask, s_hook);
    s_saved = *cpu;
    s_saved.pc = resume_pc;
    s_in_exception = 1;
    s_exception_done = 0;
    uint32_t sr = cpu->cop0[12];
    cpu->cop0[14] = resume_pc;                              /* EPC */
    cpu->cop0[13] = 0x400u;                                 /* Cause: IP2, ExcCode 0 (Int) */
    cpu->cop0[12] = (sr & ~0x3Fu) | ((sr << 2) & 0x3Cu);    /* push KU/IE stack: interrupts off */
    s_saved.cop0[13] = cpu->cop0[13];
    s_saved.cop0[14] = cpu->cop0[14];

    /* 2. SysEnqIntRP chains: entry = {next, func2, func1, pad}. The kernel calls
     * func1 (verifier); if it returns nonzero, func2 is called with that value. */
    for (int p = 0; p < 4; p++)
        for (int i = 0; i < s_chain_n[p]; i++) {
            uint32_t e = s_chain[p][i];
            uint32_t func2 = psx_read_word(e + 4), func1 = psx_read_word(e + 8);
            uint32_t v = func1 ? rt_call_guest(cpu, func1, 0, 0) : 0;
            if (v && func2) rt_call_guest(cpu, func2, v, 0);
        }

    if (s_hook) {
        /* 3. longjmp(hook, 1): jmp_buf = ra, sp, fp, s0..s7, gp */
        cpu->pc = psx_read_word(s_hook + 0);
        cpu->gpr[31] = cpu->pc;
        cpu->gpr[29] = psx_read_word(s_hook + 4);
        cpu->gpr[30] = psx_read_word(s_hook + 8);
        for (int i = 0; i < 8; i++) cpu->gpr[16 + i] = psx_read_word(s_hook + 12 + 4 * i);
        cpu->gpr[28] = psx_read_word(s_hook + 44);
        cpu->gpr[2] = 1;
        rt_run(cpu, &s_exception_done);
    } else {
        irq_return_from_exception(cpu);
    }
    s_in_exception = 0;
}

/* BIOS B0:17 ReturnFromException: restore the interrupted context, pop SR. */
void irq_return_from_exception(CPUState *cpu)
{
    uint32_t sr = cpu->cop0[12];
    *cpu = s_saved;
    cpu->cop0[12] = (sr & ~0xFu) | ((sr >> 2) & 0xFu);
    s_exception_done = 1;
}

extern uint32_t g_prof_edges;
void psx_check_interrupts_at(CPUState *cpu, uint32_t resume_pc)
{
    g_prof_edges++;
    idle_check(resume_pc);
    tick();
    if (s_in_exception) return;
    if (!(g_istat & g_imask)) return;
    uint32_t sr = cpu->cop0[12];
    if ((sr & 0x401u) != 0x401u) return;        /* IEc and IM2 (hardware interrupts) */
    take_exception(cpu, resume_pc);
}
