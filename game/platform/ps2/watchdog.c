/*
 * platform/ps2/watchdog.c - test builds: where the program is when it stops.
 *
 * A game that hangs leaves nothing in the log. The main loop feeds the
 * watchdog once a field; when no field has come for five seconds, a thread
 * above the main one logs the last eight places the vertical blank found the
 * program at (addr2line -fe ac3link.elf names the functions). An address
 * outside the program is the kernel's idle loop: everything waits.
 */
#include "logic/port.h"
#ifdef AC3_TEST_SCRIPT
#include <kernel.h>

void rt_log(const char *fmt, ...);

static volatile u32 s_fed, s_blanks, s_at[8];
static int s_sema;
static u8 s_stack[8192] __attribute__((aligned(16)));

void watchdog_feed(void) { s_fed = s_blanks; }

/* (the kernel hands a handler the interrupted address as its third argument) */
static int blank(int cause, void *arg, void *addr)
{
    (void)cause; (void)arg;
    s_at[++s_blanks & 7] = (u32)addr;
    if (s_blanks - s_fed >= 300 && (s_blanks - s_fed) % 300 == 0) iSignalSema(s_sema);
    ExitHandler();
    return 0;
}

static void watch(void *unused)
{
    (void)unused;
    for (int reports = 0; reports < 4; reports++) {
        WaitSema(s_sema);
        rt_log("watchdog: no field for %u blanks; the program was at", (unsigned)(s_blanks - s_fed));
        for (int i = 0; i < 8; i++) rt_log(" %08X", (unsigned)s_at[i]);
        rt_log("\n");
    }
    ExitDeleteThread();
}

void watchdog_start(void)
{
    extern void *_gp;
    ee_sema_t sema = { .init_count = 0, .max_count = 1 };
    ee_thread_t thread = { .func = watch, .stack = s_stack, .stack_size = sizeof s_stack, .gp_reg = &_gp, .initial_priority = 1 };
    s_sema = CreateSema(&sema);
    ChangeThreadPriority(GetThreadId(), 32);
    const int id = CreateThread(&thread);
    if (s_sema < 0 || id < 0) return;
    StartThread(id, NULL);
    AddIntcHandler2(INTC_VBLANK_S, blank, -1, NULL);
    EnableIntc(INTC_VBLANK_S);
}
#endif
