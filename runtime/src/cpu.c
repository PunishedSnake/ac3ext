/* CPU-level services: syscall, interrupts, BIOS HLE, bad-entry handling. */
#include <stdarg.h>
#include <stdlib.h>
#include "ac3rt.h"
#if defined(_EE) && defined(AC3_SIO_LOG)
#include <sio.h>
#endif

/* Logging: with AC3_SIO_LOG on the EE, the serial port (PCSX2 EE console,
 * SIO cable on hardware); otherwise stdout. */
static void emit(const char *prefix, const char *fmt, va_list ap)
{
    char buf[512];
    int n = prefix ? snprintf(buf, sizeof buf, "%s", prefix) : 0;
    vsnprintf(buf + n, sizeof buf - (size_t)n, fmt, ap);
#if defined(_EE) && defined(AC3_SIO_LOG)
    sio_putsn(buf);          /* PCSX2 EE console / SIO cable; stdout would duplicate it */
#else
    fputs(buf, stdout);
    fflush(stdout);
#endif
}

void rt_log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    emit(NULL, fmt, ap);
    va_end(ap);
}

void rt_fatal(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    emit("FATAL: ", fmt, ap);
    va_end(ap);
#ifdef _EE
    for (;;) { }
#else
    exit(1);
#endif
}

/* R3000 'syscall' instruction. libapi uses a0 = 1 (EnterCriticalSection) and
 * a0 = 2 (ExitCriticalSection). Returns 1 if it redirected control (pc set). */
int psx_syscall(CPUState *cpu, uint32_t code)
{
    (void)code;
    uint32_t a0 = cpu->gpr[4];
    uint32_t *sr = &cpu->cop0[12];
    switch (a0) {
    case 1: cpu->gpr[2] = (*sr & 0x404u) == 0x404u; *sr &= ~0x404u; return 0;   /* Enter: v0 = were enabled */
    case 2: *sr |= 0x404u; return 0;                                          /* Exit */
    default:
        rt_log("syscall a0=%" PRIu32 " not handled (pc %08" PRIX32 ")\n", a0, cpu->pc);
        return 0;
    }
}

/* Interrupt delivery. M1 status: not wired; the interrupt controller and the
 * exception path through the HLE BIOS come with VSync bring-up. */
void psx_check_interrupts_at(CPUState *cpu, uint32_t pc) { (void)cpu; (void)pc; }

void psx_native_bad_entry(CPUState *cpu, uint32_t owner, uint32_t pc)
{
    rt_fatal("native code entered at %08" PRIX32 " (owner %08" PRIX32 ") with stale bytes; ra=%08" PRIX32 "\n",
             pc, owner, cpu->gpr[31]);
}

void psx_restore_state_escape(void) { }

/* PS1 BIOS calls jump to 0xA0 / 0xB0 / 0xC0 with the function number in t1.
 * M1 status: logs the call and returns 0 in v0; real HLE functions are added
 * as boot reaches them. */
int bios_hle_dispatch(CPUState *cpu)
{
    uint32_t pc = cpu->pc & 0x1FFFFFFFu;
    if (pc != 0xA0 && pc != 0xB0 && pc != 0xC0)
        return 0;
    uint32_t fn = cpu->gpr[9] & 0xFF;
    static uint8_t seen[3][256];
    int t = (int)((pc - 0xA0) >> 4);
    if (!seen[t][fn]++)
        rt_log("BIOS %c0:%02" PRIX32 " not implemented (ra %08" PRIX32 " a0 %08" PRIX32 ")\n", 'A' + t, fn, cpu->gpr[31], cpu->gpr[4]);
    cpu->gpr[2] = 0;
    cpu->pc = cpu->gpr[31];
    return 1;
}
