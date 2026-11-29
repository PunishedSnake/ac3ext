/*
 * platform/ps2/glue.c - what the runtime's GPU, GS and storage code expect
 * from their host, provided for the native game.
 *
 * The runtime files the native build reuses (runtime/src: gpu, gpu_raster,
 * gs_backend, display, audio_out, storage, iop) were written for the
 * recompiler; here the guest RAM they read display lists from is the native
 * game's RAM (g_ram, which g_mem_ram points at), and there is no guest CPU.
 */
#include "core/mem.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <kernel.h>
#include <sio.h>

#define PSX_RAM_SIZE 0x200000u

uint8_t g_ram[PSX_RAM_SIZE] __attribute__((aligned(64)));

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

/* Precise-projection side channel of the PC build; unused here. */
struct gte_exact { float sx, sy, vz, vx, vy; _Bool ok; } g_gte_exact_fifo[3];

/* Log lines go to the EE serial port (PCSX2's EE console, or an SIO cable). */
static void log_line(const char *prefix, const char *fmt, va_list ap)
{
    char buf[512];
    int n = prefix ? snprintf(buf, sizeof buf, "%s", prefix) : 0;
    vsnprintf(buf + n, sizeof buf - (size_t)n, fmt, ap);
    sio_putsn(buf);
}

void rt_log(const char *fmt, ...)
{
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
uint32_t g_idle_skips, g_gate_slow, g_gate_crc_bytes, g_mdec_decodes;
int g_behind;
