/* CPU-level services: syscall, interrupts, BIOS HLE, bad-entry handling. */
#include <stdarg.h>
#include <stdlib.h>
#include "ac3rt.h"
#include "devices.h"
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
    /* The kernel edits the saved SR's IEp/IM2 (0x404) and returns with rfe, which
     * moves IEp into IEc: the net effect on the current SR is on 0x401. */
    case 1: cpu->gpr[2] = (*sr & 0x401u) == 0x401u; *sr &= ~0x401u; return 0;   /* EnterCriticalSection */
    case 2: *sr |= 0x401u; rt_edge_poke(); return 0;                                            /* ExitCriticalSection */
    default:
        rt_log("syscall a0=%" PRIu32 " not handled (pc %08" PRIX32 ")\n", a0, cpu->pc);
        return 0;
    }
}

void psx_native_bad_entry(CPUState *cpu, uint32_t owner, uint32_t pc)
{
    rt_fatal("native code entered at %08" PRIX32 " (owner %08" PRIX32 ") with stale bytes; ra=%08" PRIX32 "\n",
             pc, owner, cpu->gpr[31]);
}

void psx_restore_state_escape(void) { }

/* ---- BIOS HLE ------------------------------------------------------------
 * PS1 BIOS calls jump to 0xA0 / 0xB0 / 0xC0 with the function number in t1,
 * arguments in a0-a3 and the return address in ra. Unimplemented calls are
 * logged once and return 0. */

#define A0 (cpu->gpr[4])
#define A1 (cpu->gpr[5])
#define A2 (cpu->gpr[6])

static uint32_t s_clear_rcnt[4] = { 1, 1, 1, 1 }, s_clear_pad = 1;

/* Kernel events: {class, spec, mode, func, status}. Event ids are F1000000h|index.
 * Modes: 1000h = call func on delivery (EvMdINTR), 2000h = mark ready (EvMdNOINTR). */
#define MAX_EVENTS 32
typedef struct { uint32_t cls, spec, mode, func, status; } KEvent;
static KEvent s_events[MAX_EVENTS];
#define EV_FREE 0
#define EV_DISABLED 0x1000
#define EV_ENABLED 0x2000
#define EV_READY 0x4000

static void deliver_event(CPUState *cpu, uint32_t cls, uint32_t spec)
{
    for (int i = 0; i < MAX_EVENTS; i++) {
        KEvent *e = &s_events[i];
        if (e->status != EV_ENABLED || e->cls != cls || e->spec != spec) continue;
        if (e->mode == 0x2000) e->status = EV_READY;
        else if (e->mode == 0x1000 && e->func) rt_call_guest(cpu, e->func, 0, 0);
    }
}

/* Memory cards: none inserted yet (M2). The libcard calls finish "later": the
 * result events are delivered on the game's next TestEvent/WaitEvent, after
 * it has had the chance to clear stale ones. A missing card reports timeout. */
#define EV_HWCARD 0xF4000001u
#define EV_SWCARD 0xF0000011u
#define EV_SP_TIMEOUT 0x0100u
#define EV_SP_IOE     0x0004u
static uint32_t s_card_pending;            /* 0 = nothing, else the EvSp code to deliver */

static void card_finish(CPUState *cpu)
{
    if (!s_card_pending) return;
    uint32_t spec = s_card_pending;
    s_card_pending = 0;
    deliver_event(cpu, EV_SWCARD, spec);
    deliver_event(cpu, EV_HWCARD, spec);
}

/* slot from a libcard port number (00h = slot 1, 10h = slot 2) */
static int card_port(uint32_t a0) { return (a0 >> 4) & 1; }

static void guest_str(uint32_t addr, char *dst, size_t n)
{
    size_t i = 0;
    for (; i + 1 < n; i++) { dst[i] = (char)psx_read_byte(addr + (uint32_t)i); if (!dst[i]) break; }
    dst[i] = 0;
}

static void guest_write(uint32_t addr, uint32_t len)
{
    char buf[256];
    while (len) {
        uint32_t n = len < sizeof buf - 1 ? len : (uint32_t)sizeof buf - 1;
        for (uint32_t i = 0; i < n; i++) buf[i] = (char)psx_read_byte(addr + i);
        buf[n] = 0;
        rt_log("[game] %s", buf);
        addr += n; len -= n;
    }
}

static int bios_a0(CPUState *cpu, uint32_t fn, uint32_t *ret)
{
    switch (fn) {
    case 0x39: return 1;                                         /* InitHeap: game manages its heap */
    case 0x3C: rt_log("%c", (char)A0); return 1;                 /* putchar */
    case 0x44: return 1;                                         /* FlushCache */
    case 0x72: return 1;                                         /* CdRemove */
    case 0x49: gpu_write(0, A0); return 1;                       /* GPU_cw: one GP0 word */
    case 0x70: return 1;                                         /* _bu_init */
    case 0xAC:                                                   /* _card_load(port): read the directory */
        s_card_pending = memcard_present(card_port(A0)) ? EV_SP_IOE : EV_SP_TIMEOUT; *ret = 1; return 1;
    case 0xAB:                                                   /* _card_info(port) */
        s_card_pending = memcard_present(card_port(A0)) ? EV_SP_IOE : EV_SP_TIMEOUT; *ret = 1; return 1;
    }
    (void)ret;
    return 0;
}

static int bios_b0(CPUState *cpu, uint32_t fn, uint32_t *ret)
{
    switch (fn) {
    case 0x08:                                                   /* OpenEvent(class, spec, mode, func) */
        for (int i = 0; i < MAX_EVENTS; i++)
            if (s_events[i].status == EV_FREE) {
                s_events[i] = (KEvent){ A0, A1, A2, cpu->gpr[7], EV_DISABLED };
                *ret = 0xF1000000u | (uint32_t)i; return 1;
            }
        *ret = 0xFFFFFFFFu; return 1;
    case 0x07: deliver_event(cpu, A0, A1); return 1;                                          /* DeliverEvent */
    case 0x09: s_events[A0 & 31].status = EV_FREE; *ret = 1; return 1;                      /* CloseEvent */
    case 0x0A: {                                                                              /* WaitEvent */
        card_finish(cpu);
        KEvent *e = &s_events[A0 & 31];
        if (e->status == EV_READY) { e->status = EV_ENABLED; *ret = 1; return 1; }
        if (e->status != EV_ENABLED) { *ret = 0; return 1; }
        return 3;                                 /* not ready: stay in the call, keep time moving */
    }
    case 0x0B:                                                                                /* TestEvent */
        card_finish(cpu);
        if (s_events[A0 & 31].status == EV_READY) { s_events[A0 & 31].status = EV_ENABLED; *ret = 1; }
        return 1;
    case 0x0C: s_events[A0 & 31].status = EV_ENABLED; *ret = 1; return 1;                   /* EnableEvent */
    case 0x0D: s_events[A0 & 31].status = EV_DISABLED; *ret = 1; return 1;                  /* DisableEvent */
    case 0x17: return 2;                                         /* ReturnFromException: handled by caller */
    case 0x18: irq_hook_set(0); return 1;                        /* ResetEntryInt */
    case 0x19: irq_hook_set(A0); return 1;                       /* HookEntryInt */
    case 0x35:                                                   /* write(fd, src, len) */
        if (A0 == 1) { guest_write(A1, A2); *ret = A2; return 1; }
        if (mc_is_fd((int)A0)) { *ret = (uint32_t)mc_rw((int)A0, A1, A2, 1); s_card_pending = EV_SP_IOE; return 1; }
        *ret = (uint32_t)-1; return 1;
    case 0x32: {                                                 /* open(name, mode) */
        char name[64]; guest_str(A0, name, sizeof name);
        int fd = mc_open(name, A1);
        if (fd < 0) rt_log("bios: open(\"%s\", %04" PRIX32 ") failed\n", name, A1);
        *ret = (uint32_t)fd;
        if (fd >= 0) s_card_pending = EV_SP_IOE;
        return 1;
    }
    case 0x33: *ret = mc_is_fd((int)A0) ? (uint32_t)mc_lseek((int)A0, (int32_t)A1, (int)A2) : (uint32_t)-1; return 1;   /* lseek */
    case 0x34:                                                   /* read(fd, dst, len) */
        if (mc_is_fd((int)A0)) { *ret = (uint32_t)mc_rw((int)A0, A1, A2, 0); s_card_pending = EV_SP_IOE; return 1; }
        *ret = (uint32_t)-1; return 1;
    case 0x36: mc_close((int)A0); *ret = 0; return 1;           /* close */
    case 0x42: { char name[64]; guest_str(A0, name, sizeof name);   /* firstfile(name, direntry) */
        *ret = mc_firstfile(name, A1) ? A1 : 0; return 1; }
    case 0x43: *ret = mc_nextfile(A0) ? A0 : 0; return 1;       /* nextfile(direntry) */
    case 0x44: { char a[64], b[64]; guest_str(A0, a, sizeof a); guest_str(A1, b, sizeof b);   /* rename */
        *ret = (uint32_t)mc_rename(a, b); return 1; }
    case 0x45: { char name[64]; guest_str(A0, name, sizeof name);   /* erase */
        *ret = (uint32_t)mc_erase(name); return 1; }
    case 0x3D: rt_log("%c", (char)A0); return 1;                 /* putchar */
    case 0x3F: {                                                 /* puts */
        uint32_t n = 0; while (n < 1024 && psx_read_byte(A0 + n)) n++;
        guest_write(A0, n); rt_log("\n"); return 1;
    }
    case 0x4A: case 0x4B: case 0x4C: return 1;                  /* InitCard / StartCard / StopCard */
    case 0x4E: case 0x4F: {                                      /* _card_write / _card_read(port, sector, buf) */
        uint8_t buf[128];
        int port = card_port(A0), ok;
        if (fn == 0x4E) {
            for (int i = 0; i < 128; i++) buf[i] = psx_read_byte(A2 + (uint32_t)i);
            ok = memcard_write(port, A1, buf);
        } else {
            ok = memcard_read(port, A1, buf);
            if (ok) for (int i = 0; i < 128; i++) psx_write_byte(A2 + (uint32_t)i, buf[i]);
        }
        s_card_pending = ok ? EV_SP_IOE : EV_SP_TIMEOUT;
        *ret = 1;
        return 1;
    }
    case 0x50: *ret = 1; return 1;                               /* _new_card */
    case 0x56: *ret = 0x674; return 1;                           /* GetC0Table (kernel RAM; patches land harmlessly) */
    case 0x57: *ret = 0x874; return 1;                           /* GetB0Table */
    case 0x5B: *ret = s_clear_pad; s_clear_pad = A0; return 1;  /* ChangeClearPad */
    }
    return 0;
}

static int bios_c0(CPUState *cpu, uint32_t fn, uint32_t *ret)
{
    switch (fn) {
    case 0x02: irq_enqueue_handler((int)A0, A1); return 1;       /* SysEnqIntRP(prio, entry) */
    case 0x03: irq_dequeue_handler((int)A0, A1); return 1;       /* SysDeqIntRP */
    case 0x0A: *ret = s_clear_rcnt[A0 & 3]; s_clear_rcnt[A0 & 3] = A1; return 1;   /* ChangeClearRCnt */
    }
    return 0;
}

int bios_hle_dispatch(CPUState *cpu)
{
    uint32_t pc = cpu->pc & 0x1FFFFFFFu;
    if (pc != 0xA0 && pc != 0xB0 && pc != 0xC0)
        return 0;
    uint32_t fn = cpu->gpr[9] & 0xFF, ret = 0;
    int t = (int)((pc - 0xA0) >> 4), done;
    done = t == 0 ? bios_a0(cpu, fn, &ret) : t == 1 ? bios_b0(cpu, fn, &ret) : bios_c0(cpu, fn, &ret);
    if (done == 2) {                                             /* ReturnFromException */
        irq_return_from_exception(cpu);
        return 1;
    }
    if (done == 3) {                                             /* blocking call: retry after time passes */
        psx_check_interrupts_at(cpu, cpu->pc);
        return 1;
    }
    if (!done) {
        static uint8_t seen[3][256];
        if (!seen[t][fn]++)
            rt_log("BIOS %c0:%02" PRIX32 " not implemented (ra %08" PRIX32 " a0 %08" PRIX32 " a1 %08" PRIX32 ")\n",
                   'A' + t, fn, cpu->gpr[31], cpu->gpr[4], cpu->gpr[5]);
    }
    cpu->gpr[2] = ret;
    cpu->pc = cpu->gpr[31];
    return 1;
}
