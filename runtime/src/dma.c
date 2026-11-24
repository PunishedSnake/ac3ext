/* DMA controller: channels at 1F801080 + 0x10*ch (MADR, BCR, CHCR), DPCR 1F8010F0,
 * DICR 1F8010F4. Transfers complete immediately when started.
 *   ch0/1 MDEC in/out, ch2 GPU (block / linked list), ch3 CD-ROM, ch4 SPU (accepted, not played yet),
 *   ch6 OTC (ordering-table clear). */
#include "ac3rt.h"
#include "devices.h"

static uint32_t s_madr[7], s_bcr[7], s_chcr[7];
static uint32_t s_dpcr = 0x07654321u, s_dicr;

static void update_irq_master(void)
{
    uint32_t flags = (s_dicr >> 24) & 0x7F, enables = (s_dicr >> 16) & 0x7F;
    int force = (s_dicr >> 15) & 1, master = (s_dicr >> 23) & 1;
    int on = force || (master && (flags & enables));
    int was = (s_dicr >> 31) & 1;
    s_dicr = (s_dicr & 0x7FFFFFFFu) | ((uint32_t)on << 31);
    if (on && !was) irq_raise(RT_IRQ_DMA);
}

static void finish(int ch)
{
    s_chcr[ch] &= ~((1u << 24) | (1u << 28));
    if (s_dicr & (1u << (16 + ch))) s_dicr |= 1u << (24 + ch);
    update_irq_master();
}

static uint32_t words_of(int ch)
{
    uint32_t bcr = s_bcr[ch];
    uint32_t sync = (s_chcr[ch] >> 9) & 3;
    if (sync == 0) return (bcr & 0xFFFF) ? (bcr & 0xFFFF) : 0x10000;
    return (bcr & 0xFFFF) * (bcr >> 16);                     /* sync 1: blocks */
}

static void run(int ch)
{
    uint32_t chcr = s_chcr[ch], addr = s_madr[ch] & 0x1FFFFC;
    int to_device = chcr & 1, sync = (chcr >> 9) & 3;
    switch (ch) {
    case 0: {                                                /* MDEC in */
        uint32_t n = words_of(ch);
        static uint32_t chunk[256];
        for (uint32_t i = 0; i < n; ) {
            uint32_t k = n - i < 256 ? n - i : 256;
            ram_read_block(addr + 4 * i, chunk, k);
            for (uint32_t j = 0; j < k; j++) mdec_write(0, chunk[j]);
            i += k;
        }
        break;
    }
    case 1: {                                                /* MDEC out */
        uint32_t n = words_of(ch);
        static uint32_t chunk[256];
        uint32_t i = 0;
        while (i < n) {                                      /* queued output in bulk, zeros past the end */
            uint32_t k = n - i < 256 ? n - i : 256;
            uint32_t got = mdec_read_bulk(chunk, k);
            for (uint32_t j = got; j < k; j++) chunk[j] = 0;
            ram_write_block(addr + 4 * i, chunk, k);
            i += k;
        }
        break;
    }
    case 2:
        if (sync == 2) gpu_dma_linked_list(addr);
        else gpu_dma_block(addr, words_of(ch), to_device);
        break;
    case 3: {
        uint32_t n = words_of(ch);
        for (uint32_t i = 0; i < n; i++) psx_write_word(0x80000000u | (addr + 4 * i), cdrom_dma_read_word());
        break;
    }
    case 4:
        spu_dma(addr, words_of(ch), to_device);
        break;
    case 6: {
        /* ordering-table clear: entry i (counting down from addr) links to the one
         * below it; the last holds the end marker. Built in chunks, written in bulk. */
        uint32_t n = words_of(ch);
        static uint32_t chunk[256];
        uint32_t i = 0;
        while (i < n) {
            uint32_t k = n - i < 256 ? n - i : 256;              /* entries i .. i+k-1, ascending addresses */
            uint32_t lo = (addr - 4 * (i + k - 1)) & 0x1FFFFC;
            for (uint32_t j = 0; j < k; j++) {
                uint32_t e = i + k - 1 - j;                       /* entry at lo + 4j */
                uint32_t a = (lo + 4 * j) & 0x1FFFFC;
                chunk[j] = e == n - 1 ? 0x00FFFFFFu : ((a - 4) & 0x1FFFFC);
            }
            if (lo + 4 * k <= 0x200000u) ram_write_block(lo, chunk, k);
            else for (uint32_t j = 0; j < k; j++) psx_write_word(0x80000000u | ((lo + 4 * j) & 0x1FFFFC), chunk[j]);
            i += k;
        }
        break;
    }
    default:
        rt_log("DMA%d start CHCR %08" PRIX32 " not handled\n", ch, chcr);
    }
    finish(ch);
}

uint32_t dma_read(uint32_t off)
{
    if (off == 0x70) return s_dpcr;
    if (off == 0x74) return s_dicr;
    int ch = (int)(off >> 4);
    if (ch > 6) return 0;
    switch (off & 0xF) {
    case 0: return s_madr[ch];
    case 4: return s_bcr[ch];
    case 8: return s_chcr[ch];
    }
    return 0;
}

void dma_write(uint32_t off, uint32_t v)
{
    if (off == 0x70) { s_dpcr = v; return; }
    if (off == 0x74) {
        uint32_t ack = v & 0x7F000000u;                       /* write 1 to clear flags */
        s_dicr = (s_dicr & 0x7F000000u & ~ack) | (v & 0x00FF803Fu);
        update_irq_master();
        return;
    }
    int ch = (int)(off >> 4);
    if (ch > 6) return;
    switch (off & 0xF) {
    case 0: s_madr[ch] = v & 0xFFFFFF; break;
    case 4: s_bcr[ch] = v; break;
    case 8:
        s_chcr[ch] = v;
        if (v & (1u << 24)) run(ch);
        break;
    }
}
