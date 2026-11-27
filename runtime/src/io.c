/* PS1 I/O register space router (0x1F801000-0x1F802FFF). Unmodelled
 * registers are kept in a plain register file with first-touch logging. */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

static uint8_t s_io[PSX_IO_SIZE];
static uint8_t s_seen[PSX_IO_SIZE / 4];

static void note(const char *what, uint32_t phys, uint32_t value, int width)
{
    uint32_t idx = (phys - PSX_IO_BASE) >> 2;
    if (idx < sizeof s_seen && !s_seen[idx]) {
        s_seen[idx] = 1;
        rt_log("IO %s%d %08" PRIX32 " = %08" PRIX32 " (first access, unmodelled)\n", what, width * 8, phys, value);
    }
}

uint32_t io_read(uint32_t phys, int width)
{
#ifdef AC3_NATIVE_CHECK
    { extern uint32_t g_io_count; g_io_count++; }
#endif
    uint32_t off = phys - PSX_IO_BASE;
    if (off < PSX_IO_SIZE) {
        if (off == 0x070) { sio0_deliver_ack(); return g_istat; }
        if (off == 0x074) return g_imask;
        if (off >= 0x080 && off < 0x100) return dma_read(off - 0x080);
        if (off >= 0x100 && off < 0x130) return timers_read(off - 0x100, width);
        if (off >= 0x040 && off < 0x050) return sio0_read(off - 0x040, width);
        if (off >= 0x800 && off < 0x804) {
            uint32_t v = 0;
            for (int i = 0; i < width && off + (uint32_t)i < 0x804; i++)
                v |= (uint32_t)cdrom_read(off - 0x800 + (uint32_t)i) << (8 * i);
            return v;
        }
        if (off == 0x810 || off == 0x814) return gpu_read(off - 0x810);
        if (off == 0x820 || off == 0x824) return mdec_read(off - 0x820);
        if (off >= 0xC00 && off < 0xE60) return spu_read(off, width);
        uint32_t v = 0;
        memcpy(&v, s_io + off, (size_t)width);
        note("R", phys, v, width);
        return v;
    }
    if (phys >= 0x1FC00000u) return 0;          /* BIOS ROM: not mapped (HLE BIOS) */
    rt_log("read%d from unmapped %08" PRIX32 "\n", width * 8, phys);
    return 0;
}

void io_write(uint32_t phys, uint32_t value, int width)
{
#ifdef AC3_NATIVE_CHECK
    { extern uint32_t g_io_count; g_io_count++; }
#endif
    uint32_t off = phys - PSX_IO_BASE;
    if (off < PSX_IO_SIZE) {
        if (off == 0x070) { g_istat &= value; return; }          /* acknowledge */
        if (off == 0x074) { g_imask = value & 0x7FF; rt_edge_poke(); return; }
        if (off >= 0x080 && off < 0x100) { dma_write(off - 0x080, value); return; }
        if (off >= 0x100 && off < 0x130) { timers_write(off - 0x100, value, width); return; }
        if (off >= 0x040 && off < 0x050) { sio0_write(off - 0x040, value, width); return; }
        if (off >= 0x800 && off < 0x804) {
            for (int i = 0; i < width && off + (uint32_t)i < 0x804; i++)
                cdrom_write(off - 0x800 + (uint32_t)i, (uint8_t)(value >> (8 * i)));
            return;
        }
        if (off == 0x810 || off == 0x814) { gpu_write(off - 0x810, value); return; }
        if (off == 0x820 || off == 0x824) { mdec_write(off - 0x820, value); return; }
        if (off >= 0xC00 && off < 0xE60) { spu_write(off, value, width); return; }
        memcpy(s_io + off, &value, (size_t)width);
        note("W", phys, value, width);
        return;
    }
    rt_log("write%d %08" PRIX32 " to unmapped %08" PRIX32 "\n", width * 8, value, phys);
}
