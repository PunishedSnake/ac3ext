/*
 * gs/gs_tile_pages.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * The ground textures of our own maps, and those of aircraft the mission has
 * no pack of (tile_pages.h), in the texture slots
 * (gs_texcache.c). They lie in the EE's memory as the GS takes them. A slot
 * holds a page, or the smaller levels of three pages, or all the palettes of
 * a tile set in all 16 shades of the fog; the last change while a map is flown,
 * where a city's lamps pulse, and go to the same place again. Which shade is due is what the
 * game's own palettes stand at (gs_fogpal.c, s_fp_band).
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
#include "tile_pages.h"
TilePages g_tile_pages;
UnitPages g_unit_pages;

#define TP_DEPTH 4                           /* PrimState.depth: such a page */
#define TP_SLOT (-3)                         /* TexSlot.tpx: one of these, tpy says which */
enum { TP_LEVELS = 256, TP_PALETTES = 512, TP_UNITS = TP_PALETTES + TILE_SETS };     /* ... a page's number, or these and a number */
static int8_t s_tp_at[TP_UNITS + UNIT_PAGES];   /* where each was put last, + 1 (a hint: the slot is asked) */
uint32_t g_tile_page_loads;

static void tp_put(int blk, int width, int x, int y, int w, int h, int psm, const void *src, int bytes)
{
    image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk, width, psm), x, y, w, h, bytes / 16);
    memcpy(&s_pkt[s_cur][s_n], src, (size_t)bytes);
    s_n += bytes / 16;
}

/* the levels of the n-th page of a slot: the large ones in three of its GS
 * pages of 128 x 128 texels, the others in the fourth */
static inline int tp_level_block(int n, int level) { return level == 0 ? 32 * n : level == 1 ? 96 + 8 * n : 120 + 2 * n; }

/* the slot's first block; -1: there is no such thing */
static int tp_slot(int id)
{
    const uint32_t ver = id >= TP_UNITS ? g_unit_pages.version[id - TP_UNITS] : g_tile_pages.version << 20 ^ (id >= TP_PALETTES ? g_tile_pages.lights[id - TP_PALETTES] : 0);
    int i = -1;
    const int hint = s_tp_at[id] - 1;
    if (hint >= 0 && hint < TEXC_SLOTS) {
        TexSlot *s = &s_slots[hint];
        if (s->valid && s->tpx == TP_SLOT && s->tpy == id) {
            if (s->ver == ver) {
                s->used = ++s_use_clock;
                return TEXC_BLOCK0 + hint * TEXC_SLOT_BLKS;
            }
            if (id >= TP_PALETTES && id < TP_UNITS) { world_reuses(s->used, SPOILT_SLOT); i = hint; }
        }
    }
    if (id < TP_LEVELS ? !g_tile_pages.page[id] : id >= TP_UNITS ? !g_unit_pages.page[id - TP_UNITS] : id >= TP_PALETTES ? !g_tile_pages.bands[id - TP_PALETTES] : !g_tile_pages.levels[3 * (id - TP_LEVELS)])
        return -1;
    if (i < 0) i = texture_slot_free(1);
    TexSlot *s = &s_slots[i];
    s->tpx = TP_SLOT; s->tpy = id; s->depth = 0; s->ver = ver; s->valid = 1; s->used = ++s_use_clock; s->head = i;
    memset(s->tver, 0, sizeof s->tver);
    s_tp_at[id] = (int8_t)(i + 1);
    const int blk = TEXC_BLOCK0 + i * TEXC_SLOT_BLKS;
    if (id < TP_LEVELS || id >= TP_UNITS) {
        const uint8_t *const page = id < TP_LEVELS ? g_tile_pages.page[id] : g_unit_pages.page[id - TP_UNITS];
        for (int half = 0; half < 2; half++)
            tp_put(blk, 4, 0, 128 * half, 256, 128, GS_PSM_4, page + 16384 * half, 16384);
    } else if (id >= TP_PALETTES) {
        for (int half = 0; half < 2; half++)
            tp_put(blk, 4, 0, 32 * half, 256, 32, GS_PSM_16, g_tile_pages.bands[id - TP_PALETTES] + 8192 * half, 16384);
    } else {
        for (int n = 0; n < 3 && 3 * (id - TP_LEVELS) + n < TILE_PAGES; n++) {
            const uint8_t *l = g_tile_pages.levels[3 * (id - TP_LEVELS) + n];
            if (!l) continue;
            tp_put(blk + tp_level_block(n, 0), 2, 0, 0, 128, 128, GS_PSM_4, l, 8192);
            tp_put(blk + tp_level_block(n, 1), 2, 0, 0, 64, 64, GS_PSM_4, l + 8192, 2048);
            tp_put(blk + tp_level_block(n, 2), 2, 0, 0, 32, 32, GS_PSM_4, l + 8192 + 2048, 512);
        }
    }
    ad(GS_REG_TEXFLUSH, 0);
    s_tex0 = ~0ull;
    ++g_tile_page_loads;
#ifdef AC3_NATIVE_PS2
    hw_stats.tex_bytes += 32768;
#endif
    return blk;
}
static inline uint64_t tp_pin(int blk) { return 1ull << ((blk - TEXC_BLOCK0) / TEXC_SLOT_BLKS); }

/* A material's palette: its buffer and TEXCLUT, in the shade the fog's bands
 * are at, or in the sky's one colour beyond them */
static int tp_clut(uint32_t clut, uint64_t *texclut)
{
    if (s_fp_band == FP_FLAT) {
        const int at = fogpal_flat_clut(texclut);
        if (at) return at;
    }
    const int band = s_fp_band == FP_FLAT ? TILE_BANDS - 1 : s_fp_band, set = (int)(clut >> 6) & (TILE_SETS - 1), row = (int)clut & 63;
    const int blk = tp_slot(TP_PALETTES + set);
    if (blk < 0) { *texclut = GS_SET_TEXCLUT(4, 0, 0); return CLUT_BLK; }
    pinned_slots |= tp_pin(blk);
    *texclut = GS_SET_TEXCLUT(4, row & 15, band * 4 + (row >> 4));
    return blk;
}

/* A palette of an aircraft's of ours, as clut_ref has it for one of the
 * game's: by its colours, wherever it is in the list. */
static int up_clut(int x, int y, uint64_t *texclut)
{
    const int k = (x >> 4 | y << 6) & (UNIT_PALETTES - 1);
    *texclut = clut_texclut(clut_by_colours(g_unit_pages.colours[k], -16, 0, 0));
    return CLUT_BLK;
}
