/* PS1 I/O register space. M1 status: plain register file with first-touch logging.
 * Devices get real handlers as they are brought up: interrupt controller
 * (0x1F801070), DMA (0x1F801080), timers (0x1F801100), CD-ROM (0x1F801800),
 * GPU (0x1F801810), MDEC (0x1F801820), SPU (0x1F801C00). */
#include <string.h>
#include "ac3rt.h"

static uint8_t s_io[PSX_IO_SIZE];
static uint8_t s_seen[PSX_IO_SIZE / 4];

static void note(const char *what, uint32_t phys, uint32_t value, int width)
{
    uint32_t idx = (phys - PSX_IO_BASE) >> 2;
    if (idx < sizeof s_seen && !s_seen[idx]) {
        s_seen[idx] = 1;
        rt_log("IO %s%d %08" PRIX32 " = %08" PRIX32 " (first access)\n", what, width * 8, phys, value);
    }
}

uint32_t io_read(uint32_t phys, int width)
{
    uint32_t v = 0;
    if (phys - PSX_IO_BASE < PSX_IO_SIZE) {
        memcpy(&v, s_io + (phys - PSX_IO_BASE), (size_t)width);
        note("R", phys, v, width);
        return v;
    }
    if (phys >= 0x1FC00000u) return 0;          /* BIOS ROM: not mapped (HLE BIOS) */
    rt_log("read%d from unmapped %08" PRIX32 "\n", width * 8, phys);
    return 0;
}

void io_write(uint32_t phys, uint32_t value, int width)
{
    if (phys - PSX_IO_BASE < PSX_IO_SIZE) {
        memcpy(s_io + (phys - PSX_IO_BASE), &value, (size_t)width);
        note("W", phys, value, width);
        return;
    }
    rt_log("write%d %08" PRIX32 " to unmapped %08" PRIX32 "\n", width * 8, value, phys);
}
