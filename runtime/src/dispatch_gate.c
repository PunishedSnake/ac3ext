/* Content gate for the static dispatcher.
 *
 * The generated dispatcher only runs a native function when the guest code
 * bytes it was compiled from are actually in RAM (overlays share one slot).
 * Each variant carries {lo, len} ranges + a CRC32 of those bytes. We cache the
 * result per variant and invalidate it when any watched page changes, using
 * per-page write generations maintained by memory.c.
 */
#include <string.h>
#include "ac3rt.h"

#define CACHE_SETS 4096u                 /* 16K variants: the per-frame working set exceeds 4K (evictions forced CRCs) */
#define CACHE_WAYS 4u

typedef struct {
    const uint32_t *ranges;
    uint32_t count, crc, gen_sum, gen_any;
    int matches;
} GateEntry;

static GateEntry s_cache[CACHE_SETS * CACHE_WAYS];
static uint8_t   s_victim[CACHE_SETS];
static uint32_t  s_crc_table[256];

static void crc_init(void)
{
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++)
            c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        s_crc_table[i] = c;
    }
}

static int resolve(uint32_t lo, uint32_t len, uint32_t *off)
{
    uint32_t p = psx_phys(lo);
    if (len == 0 || p >= PSX_RAM_MIRROR_END) return 0;
    p &= PSX_RAM_SIZE - 1;
    if (p + len > PSX_RAM_SIZE) return 0;
    *off = p;
    return 1;
}

static uint32_t gen_sum_range(uint32_t off, uint32_t len)
{
    uint32_t s = 0;
    for (uint32_t pg = off >> PSX_PAGE_SHIFT; pg <= (off + len - 1) >> PSX_PAGE_SHIFT; pg++)
        s += g_code_gen[pg] * (pg + 1);
    return s;
}

uint32_t g_gate_slow, g_gate_crc_bytes;

int psx_overlay_static_code_matches(const uint32_t *pairs, uint32_t count, uint32_t expected_crc)
{
    if (!s_crc_table[1]) crc_init();
    if (!pairs || count == 0 || count > 4096) return 0;

    uintptr_t raw = (uintptr_t)pairs;
    uint32_t set = (uint32_t)(((raw >> 4) ^ (raw >> 19) ^ expected_crc ^ (count * 0x9E3779B9u)) & (CACHE_SETS - 1));

    /* Fast path: no watched code page written since this variant was last checked. */
    for (uint32_t w = 0; w < CACHE_WAYS; w++) {
        GateEntry *c = &s_cache[set * CACHE_WAYS + w];
        if (c->ranges == pairs && c->count == count && c->crc == expected_crc && c->gen_any == g_code_gen_any)
            return c->matches;
    }

    uint32_t gen = 0, off;
    g_gate_slow++;
    for (uint32_t i = 0; i < count; i++) {
        if (!resolve(pairs[2 * i], pairs[2 * i + 1], &off)) return 0;
        gen += gen_sum_range(off, pairs[2 * i + 1]);
    }

    GateEntry *e = NULL, *empty = NULL;
    for (uint32_t w = 0; w < CACHE_WAYS; w++) {
        GateEntry *c = &s_cache[set * CACHE_WAYS + w];
        if (!c->ranges) { if (!empty) empty = c; }
        else if (c->ranges == pairs && c->count == count && c->crc == expected_crc) { e = c; break; }
    }
    if (e && e->gen_sum == gen) { e->gen_any = g_code_gen_any; return e->matches; }
#ifdef AC3_TRACE
    { static uint32_t n; if (n++ % 997 == 0)
        rt_log("gate: crc %08X lo %08X len %u reason %s\n", expected_crc, pairs[0], pairs[1], e ? "gen-changed" : empty ? "new" : "evicted"); }
#endif
    if (!e) e = empty ? empty : &s_cache[set * CACHE_WAYS + (s_victim[set]++ & (CACHE_WAYS - 1))];

    uint32_t crc = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t len = pairs[2 * i + 1];
        resolve(pairs[2 * i], len, &off);
        for (uint32_t pg = off >> PSX_PAGE_SHIFT; pg <= (off + len - 1) >> PSX_PAGE_SHIFT; pg++)
            g_code_watch[pg] = 1;      /* arm: later writes bump this page's generation */
        const uint8_t *b = g_ram + off;
        g_gate_crc_bytes += len;
        for (uint32_t k = 0; k < len; k++)
            crc = s_crc_table[(crc ^ b[k]) & 0xFF] ^ (crc >> 8);
    }
    crc ^= 0xFFFFFFFFu;

    e->ranges = pairs; e->count = count; e->crc = expected_crc;
    e->gen_sum = gen; e->gen_any = g_code_gen_any; e->matches = (crc == expected_crc);
    return e->matches;
}
