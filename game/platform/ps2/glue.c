/*
 * platform/ps2/glue.c - what the runtime's GPU, GS and storage code expect
 * from their host, provided for the native game.
 *
 * The renderer and the device files (runtime/src: gpu, gs_backend, storage,
 * iop) know the game's memory as g_ram, which g_mem_ram points at.
 */
#include "core/mem.h"
#include "heartbeat.h"
#include "hardware_stats.h"
#include "ac3/emotion_pool.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <unistd.h>

#include <kernel.h>
#include <sio.h>

#define PSX_RAM_SIZE 0x200000u

/* the guest's 2 MB: at 1 MB of the EE's memory (ac3.ld), and once more at the
 * game's own addresses (guest_map.c) */
extern uint8_t g_ram[];

/* Guest accesses from the runtime's GPU (DMA linked lists, image
 * transfers): main RAM only, as on the PS1's DMA. */
uint32_t psx_read_word(uint32_t addr)
{
    uint32_t v;
    memcpy(&v, g_ram + (addr & 0x1FFFFCu), 4);
    return v;
}

void psx_write_word(uint32_t addr, uint32_t value) { memcpy(g_ram + (addr & 0x1FFFFCu), &value, 4); }

/* The game's slow path: nothing outside RAM and the scratchpad is mapped
 * (hardware registers are reached through the platform services). */
u32 mem_slow_read(u32 addr, u32 size) { (void)addr; (void)size; return 0; }
void mem_slow_write(u32 addr, u32 value, u32 size) { (void)addr; (void)value; (void)size; }
void mem_extend(void) {}

/* Log lines go to the EE serial port (PCSX2's EE console, or an SIO cable)
 * and, on real hardware, to AC3LOG.TXT in the game folder (USB or host:).
 * Close after each append. The manual build spreads long field reports
 * over subsequent fields. Fatal diagnostics always bypass the queue. Lines logged
 * before the game folder is known are kept and written when it is
 * (log_file_start). Discs are read-only: no file there. */
#define LOG_FILE      "AC3LOG.TXT"
#define LOG_FILE_MAX  (512u * 1024u)   /* stop appending past this */
FILE *storage_open_mode(const char *name, const char *mode);
int storage_read_only(void);

static char log_early[4096];
static unsigned log_early_used;
enum { LOG_DISABLED=-2, LOG_SERIAL=-1, LOG_EARLY=0, LOG_ACTIVE=1 };
static int log_file_state;
int rt_logging(void)
{
#ifdef AC3_NO_LOG
    return 0;
#else
    return log_file_state!=LOG_DISABLED;
#endif
}
static unsigned log_file_size;
static int log_busy;                    /* a line is being written (no re-entry) */

static void log_file_write(const char *text, unsigned n)
{
    FILE *f = storage_open_mode(LOG_FILE, "ab");
    if (!f) { log_file_state=LOG_DISABLED; return; }
    /* A buffered stream can report success until close. Always close
     * the descriptor, even after a short write. Never retry a bad sink. */
    const int written=fwrite(text,1,n,f)==n;
    if (fclose(f)!=0 || !written) { log_file_state=LOG_DISABLED; return; }
    log_file_size+=n;
    if (log_file_size>=LOG_FILE_MAX) log_file_state=LOG_SERIAL;
}

void log_file_start(void)
{
    if (log_file_state!=LOG_EARLY) return;
    log_file_state=LOG_DISABLED;
#ifdef AC3_NO_LOG
    return;
#endif
    if (storage_read_only()) return;
    /* An unreadable size is not permission to truncate an existing log. */
    FILE *f=storage_open_mode(LOG_FILE,"rb");
    long old=0;
    if (f) {
        old=fseek(f,0,SEEK_END)==0 ? ftell(f) : -1;
        if (fclose(f)!=0 || old<0) return;
    }
    const int keep=(unsigned long)old<LOG_FILE_MAX/2;
    f=storage_open_mode(LOG_FILE,keep ? "ab" : "wb");
    if (!f) return;
    static const char header[]="\n==== AC3ext boot ====\n";
    const int ok=fwrite(header,1,sizeof header-1,f)==sizeof header-1 &&
        (!log_early_used || fwrite(log_early,1,log_early_used,f)==log_early_used);
    if (fclose(f)!=0 || !ok) return;
    log_file_size=(keep ? (unsigned)old : 0)+sizeof header-1+log_early_used;
    log_file_state=LOG_ACTIVE;
    /* Hold early serial lines until the file sink is known to work. */
    if (log_early_used) sio_putsn(log_early);
}

#ifdef AC3_PACED_LOG
/* The field callback owns this buffer. Format the live counters once, then
 * send one group of lines per subsequent field. Keep unrelated lines in
 * order while draining. No I/O in an interrupt or inside a graphics wait. */
enum { REPORT_CAP = 12288, REPORT_CHUNK = 192 };
static struct {
    char text[REPORT_CAP+1];
    unsigned first, end, collecting, dropped, chunks, bytes;
    uint32_t start, peak, build;
} report;

void heartbeat_begin(void)
{
    if (!rt_logging()) return;
    report.start = prof_now();
    report.collecting = 1;
}

static void heartbeat_append(const char *text, unsigned n)
{
    if (n > REPORT_CAP - report.end && report.first) {
        report.end -= report.first;
        memmove(report.text, report.text + report.first, report.end);
        report.first = 0;
    }
    if (n > REPORT_CAP - report.end) {
        ++report.dropped;
        return;
    }
    memcpy(report.text + report.end, text, n);
    report.end += n;
    report.text[report.end] = 0;
}

void heartbeat_tick(void)
{
    if (!rt_logging()) {
        report.first=report.end=report.collecting=0;
        return;
    }
    if (report.first == report.end || log_busy || report.collecting) return;
    const uint32_t start = prof_now();
    log_busy = 1;
    char *p = report.text + report.first;
    unsigned n = report.end - report.first;
    if (n > REPORT_CHUNK) {
        n = REPORT_CHUNK;
        while (n && p[n-1] != '\n') --n;
        /* One long line may run to the original formatting limit. */
        if (!n) {
            while (n < 511 && report.first+n < report.end && p[n] != '\n') ++n;
            if (n < 511 && p[n] == '\n') ++n;
        }
    }
    const char saved = p[n];
    p[n] = 0;
    sio_putsn(p);
    if (log_file_state > 0) log_file_write(p, n);
    p[n] = saved;
    report.first += n;
    if (report.first == report.end || !rt_logging()) report.first = report.end = 0;
    report.bytes += n;
    ++report.chunks;
    log_busy = 0;
    hw_max(&report.peak, prof_now() - start);
}
#endif

static void log_line(const char *prefix, const char *fmt, va_list ap)
{
    char buf[512];
    int n = prefix ? snprintf(buf, sizeof buf, "%s", prefix) : 0;
    vsnprintf(buf + n, sizeof buf - (size_t)n, fmt, ap);
#ifdef AC3_PACED_LOG
    if (!prefix && !log_busy && (report.collecting || report.first != report.end)) {
        heartbeat_append(buf, (unsigned)strlen(buf));
        return;
    }
#endif
    if (prefix || log_file_state!=LOG_EARLY) sio_putsn(buf);
    if (log_busy || log_file_state < 0) return;
    log_busy = 1;
    unsigned len = (unsigned)strlen(buf);
    if (log_file_state == 0) {
        if (log_early_used + len < sizeof log_early) {
            memcpy(log_early + log_early_used, buf, len);
            log_early_used += len;
            log_early[log_early_used]=0;
        }
    } else {
        log_file_write(buf, len);
    }
    log_busy = 0;
}

void rt_log(const char *fmt, ...)
{
    if (!rt_logging()) return;
    va_list ap;
    va_start(ap, fmt);
    log_line(NULL, fmt, ap);
    va_end(ap);
}

#ifdef AC3_PACED_LOG
void heartbeat_end(void)
{
    if (!rt_logging()) { report.collecting=0; return; }
    /* Costs refer to the preceding heartbeat, drops are cumulative. */
    rt_log("heartbeat previous bytes/chunks %u/%u build/peak send us %u/%u dropped total %u\n",
           report.bytes, report.chunks, report.build/295, report.peak/295, report.dropped);
    report.bytes = report.chunks = report.peak = 0;
    report.build = prof_now() - report.start;
    report.collecting = 0;
}
#endif

void rt_fatal(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_line("FATAL: ", fmt, ap);
    va_end(ap);
    for (;;)
        SleepThread();
}

/* How much memory is left (docs/PS2_FIT.md, "Free memory"): what malloc has
 * never asked for, what it has got back, and the largest single block. The
 * EE has 32 MB; the program and its fixed blocks end at _end, the last 128 KB
 * are the stack. */
static u32 heap_free(u32 *whole)
{
    extern char _end[];
    const struct mallinfo m = mallinfo();
    const u32 end = (u32)EndOfHeap();
    *whole = end - (u32)_end;
    return end - (u32)sbrk(0) + (u32)m.fordblks;
}
uint32_t ep_heap_available(uint32_t *capacity)
{
    u32 whole;
    const u32 available = heap_free(&whole);
    *capacity = whole;
    return available;
}
void memory_note(const char *when)
{
    u32 whole;
    const u32 left = heap_free(&whole);
    u32 low = 0, high = left + 1;
    while (high - low > 4096) {         /* (the largest block it would give) */
        const u32 mid = (low + high) / 2;
        void *volatile p = malloc(mid);
        if (p) low = mid; else high = mid;
        free(p);
    }
    rt_log("memory: %s: %u KB of %u free, %u in one piece\n", when, (unsigned)(left >> 10), (unsigned)(whole >> 10), (unsigned)(low >> 10));
    uint32_t old[EP_OWNERS];
    ep_from_before(old);
    rt_log("memory: %s: pool KB work/mip/land/disc %u/%u/%u/%u, of earlier missions %u/%u/%u/%u\n", when,
           (unsigned)(ep_stats.live[EP_WORK] >> 10), (unsigned)(ep_stats.live[EP_MIP] >> 10), (unsigned)(ep_stats.live[EP_LAND] >> 10), (unsigned)(ep_stats.live[EP_SHELF] >> 10),
           (unsigned)(old[EP_WORK] >> 10), (unsigned)(old[EP_MIP] >> 10), (unsigned)(old[EP_LAND] >> 10), (unsigned)(old[EP_SHELF] >> 10));
}
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
/* How long the player waits for the disc: from the moment the game's loader is
 * at work (a record, a piece of its program, a mission's) to when it is not. */
extern u32 psx_field_count(void);
static void loads_watch(u32 phase)
{
    static u32 since, from, all;
    const u32 scene = mem_r32(0x800BCE60u), screen = mem_r32(0x800BCBE0u), now = psx_field_count();
    const bool busy = (scene && mem_r32(scene + 68)) || mem_r32(0x800BD0C8u) || (screen && mem_r32(screen + 8) == 1);
    if (busy && !since) { since = now; from = phase; }
    if (busy || !since) return;
    all += now - since;
    rt_log("loads: %u fields from field %u, phase %08X; %u in all\n", (unsigned)(now - since), (unsigned)since, (unsigned)from, (unsigned)all);
    since = 0;
}
#endif
/* Once a step of the game: at every change of what it is about, a second in,
 * and the least there was. A mission that ends leaves one line of what it
 * took (tools/mission_memory.py makes a table of them). The largest block is
 * found by asking for it, which the renderer never does; at a change of phase
 * nobody notices, and without a log nobody asks. */
void memory_watch(u32 phase, s32 mission)
{
    static u32 s_phase, s_clock, s_least = ~0u, s_mission_least = ~0u, s_mission_pool, s_mission_pressure, s_mission_trims;
    static s32 s_mission = -1;
    u32 whole;
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    loads_watch(phase);
#else
    if (!rt_logging()) return;
#endif
    const bool changed = phase != s_phase || mission != s_mission;
    if (changed) s_clock = 0;
    if (mission != s_mission) {
        if (s_mission_least != ~0u)
            rt_log("memory: mission %d took: least free %u KB, pool peak %u KB, pressure %u, trims %u\n", (int)s_mission, (unsigned)(s_mission_least >> 10),
                   (unsigned)(s_mission_pool >> 10), (unsigned)s_mission_pressure, (unsigned)(ep_stats.trimmed - s_mission_trims));
        s_mission_least = ~0u; s_mission_pool = s_mission_pressure = 0; s_mission_trims = ep_stats.trimmed;
        ep_next_era();
    }
    s_phase = phase; s_mission = mission;
    if (++s_clock % 60) return;
    const u32 left = heap_free(&whole);
    if (left < s_mission_least) s_mission_least = left;
    if (ep_stats.bytes > s_mission_pool) s_mission_pool = ep_stats.bytes;
    if (ep_stats.pressure > s_mission_pressure) s_mission_pressure = ep_stats.pressure;
    if (s_clock == 60 || left + 0x20000u < s_least) {
        char text[48];
        if (left < s_least) s_least = left;
        snprintf(text, sizeof text, "phase %08X, mission %d", (unsigned)phase, (int)mission);
        memory_note(text);
    }
}

/* Block reads for the GPU's bulk image transfers. */
void ram_read_block(uint32_t addr, uint32_t *dst, uint32_t words)
{
    uint32_t offset = addr & 0x1ffffcu;
    while (words) {
        uint32_t chunk = (0x200000u - offset) / 4;
        if (chunk > words) chunk = words;
        memcpy(dst, g_ram + offset, chunk * 4);
        dst += chunk;
        words -= chunk;
        offset = 0;
    }
}

/* GPU interrupts: the native game is not interrupt driven (libgpu calls
 * complete synchronously), so nothing listens. */
void irq_raise(int line) { (void)line; }

/* Counters the runtime's profiler and GS pacing report. */
uint32_t g_mdec_decodes;
int g_behind;
