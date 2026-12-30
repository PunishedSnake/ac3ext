/*
 * platform/ps2/glue.c - what the runtime's GPU, GS and storage code expect
 * from their host, provided for the native game.
 *
 * The renderer and the device files (runtime/src: gpu, gs_backend, storage,
 * iop) know the game's memory as g_ram, which g_mem_ram points at.
 */
#include "core/mem.h"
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
 * The file is opened, appended to and closed for every line, so after a
 * hang the last line in it shows where the console stopped. Lines logged
 * before the game folder is known are kept and written when it is
 * (log_file_start). Discs are read-only: no file there. */
#define LOG_FILE      "AC3LOG.TXT"
#define LOG_FILE_MAX  (512u * 1024u)   /* stop appending past this */
FILE *storage_open_mode(const char *name, const char *mode);
int storage_read_only(void);

static char log_early[4096];
static unsigned log_early_used;
static int log_file_state;              /* 0 = buffering, 1 = writing, -1 = off */
static unsigned log_file_size;
static int log_busy;                    /* a line is being written (no re-entry) */

static void log_file_write(const char *text, unsigned n)
{
    FILE *f = storage_open_mode(LOG_FILE, "ab");
    if (!f) { log_file_state = -1; return; }
    fwrite(text, 1, n, f);
    fclose(f);
    log_file_size += n;
    if (log_file_size >= LOG_FILE_MAX) log_file_state = -1;
}

void log_file_start(void)
{
    if (log_file_state != 0) return;
    log_file_state = -1;
    if (storage_read_only()) return;
    /* A log that has grown large starts over; a short one keeps the last
     * run's lines above this one's. */
    FILE *f = storage_open_mode(LOG_FILE, "rb");
    long old = 0;
    if (f) { fseek(f, 0, SEEK_END); old = ftell(f); fclose(f); }
    f = storage_open_mode(LOG_FILE, old > 0 && (unsigned long)old < LOG_FILE_MAX / 2 ? "ab" : "wb");
    if (!f) return;
    static const char header[] = "\n==== AC3ext boot ====\n";
    fwrite(header, 1, sizeof header - 1, f);
    fwrite(log_early, 1, log_early_used, f);
    fclose(f);
    log_file_size = (unsigned)(old > 0 && (unsigned long)old < LOG_FILE_MAX / 2 ? old : 0) + sizeof header - 1 + log_early_used;
    log_file_state = 1;
}

static void log_line(const char *prefix, const char *fmt, va_list ap)
{
    char buf[512];
    int n = prefix ? snprintf(buf, sizeof buf, "%s", prefix) : 0;
    vsnprintf(buf + n, sizeof buf - (size_t)n, fmt, ap);
    sio_putsn(buf);
    if (log_busy || log_file_state < 0) return;
    log_busy = 1;
    unsigned len = (unsigned)strlen(buf);
    if (log_file_state == 0) {
        if (log_early_used + len <= sizeof log_early) {
            memcpy(log_early + log_early_used, buf, len);
            log_early_used += len;
        }
    } else {
        log_file_write(buf, len);
    }
    log_busy = 0;
}

void rt_log(const char *fmt, ...)
{
#ifdef AC3_NO_LOG
    (void)fmt;   /* (CONSOLE=1 builds: no log line formatted, sent or written; rt_fatal still reports) */
    return;
#endif
    va_list ap;
    va_start(ap, fmt);
    log_line(NULL, fmt, ap);
    va_end(ap);
}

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
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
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
}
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
/* once a frame: at every change of what the game is about, and the least there was */
void memory_watch(u32 phase, s32 mission)
{
    loads_watch(phase);
    static u32 s_phase, s_clock, s_least = ~0u;
    static s32 s_mission;
    u32 whole;
    const bool changed = phase != s_phase || mission != s_mission;
    if (changed) s_clock = 0;
    s_phase = phase; s_mission = mission;
    if (++s_clock % 60) return;
    const u32 left = heap_free(&whole);
    if (s_clock == 60 || left + 0x20000u < s_least) {
        char text[48];
        if (left < s_least) s_least = left;
        snprintf(text, sizeof text, "phase %08X, mission %d", (unsigned)phase, (int)mission);
        memory_note(text);
    }
}
#endif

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
