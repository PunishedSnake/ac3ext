/*
 * block_copy.c - large blocks of memory copied by the DMA controller, by way of the scratchpad.
 *
 * Copied by the EE, every 64 bytes cost a wait for the line that is read and one for the
 * line that is written, and push out of the 8 KB data cache what the picture works with. The
 * controller moves 16 bytes a bus clock and the cache never sees them: 75 KB, there and back
 * once a tick (logic/smooth.c), in about a seventh of the time.
 *
 * Addresses and sizes are multiples of 64, and the cache must hold nothing of either
 * side: blocks_begin() first, then nobody reads or writes them until the last copy is made.
 * The way goes through the terrain walk's part of the scratchpad, which is free outside the walk.
 */
#include <kernel.h>
#include <stdint.h>
#include "ac3/types.h"
#include "ac3/scratchpad.h"

#define D_REG(at) (*(volatile u32 *)(at))
enum { FROM_SPR = 0x1000D000, TO_SPR = 0x1000D400, CHCR = 0x00, MADR = 0x10, QWC = 0x20, SADR = 0x80, PART = 0x2000 };
_Static_assert(PART <= SPR_TERRAIN_BYTES, "a part lies in the walk's lists");

void blocks_begin(void) { FlushCache(0); }

static inline void move(u32 channel, u32 memory, u32 size)
{
    D_REG(channel + MADR) = memory & 0x1FFFFFFFu;
    D_REG(channel + SADR) = SPR_TERRAIN & 0x3FFFu;
    D_REG(channel + QWC) = size / 16;
    __asm__ volatile("sync.l");
    D_REG(channel + CHCR) = 0x100;
    __asm__ volatile("sync.p");
    while (D_REG(channel + CHCR) & 0x100) { }
}
void block_copy(void *to, const void *from, u32 size)
{
#ifdef AC3_TEST_SCRIPT
    if (((uintptr_t)to | (uintptr_t)from | size) & 63) { extern void rt_fatal(const char *, ...); rt_fatal("block_copy: %p %p %u\n", to, from, (unsigned)size); }
#endif
    for (u32 at = 0; at < size; at += PART) {
        const u32 part = size - at < PART ? size - at : PART;
        move(TO_SPR, (u32)(uintptr_t)from + at, part);
        move(FROM_SPR, (u32)(uintptr_t)to + at, part);
    }
}
