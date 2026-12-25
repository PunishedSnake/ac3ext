/* tile_pages.h - ground textures of our own maps (docs/MAP_FORMAT.md): pages
 * of 16 colours, their smaller levels and their palettes in the EE's memory,
 * not in the PS1's video memory. A polygon names one where it would name a
 * page of that: TILE_PAGE | the page's number, and for the palette the set's
 * number * 64 + the palette's. */
#ifndef TILE_PAGES_H
#define TILE_PAGES_H
#include <stdint.h>

#define TILE_PAGE       0x2000u          /* (a bit no texture page word of the game has) */
#define TILE_PALETTE    0x10000u         /* display_palette: a palette of such a page */
#define TILE_PAGES      128
#define TILE_SETS       8
#define TILE_BANDS      16               /* the fog's shades of a palette, near to far */
#define TILE_PAGE_BYTES 32768
#define TILE_LEVEL_BYTES (8192 + 2048 + 512)
#define TILE_BANDS_PIXELS (256 * 64)     /* a set's palettes in all shades: 16 a row, four rows a shade */

typedef struct TilePages {
    const uint8_t *page[TILE_PAGES];     /* 256 x 256 texels, 16-byte aligned */
    const uint8_t *levels[TILE_PAGES];   /* 128, 64 and 32 a side */
    const uint16_t *bands[TILE_SETS];
    uint32_t version;                    /* moves with every change */
    uint32_t lights[TILE_SETS];          /* and with every change of that set's shades alone */
} TilePages;
extern TilePages g_tile_pages;

static inline int tile_page_named(uint32_t tpage) { return (tpage & TILE_PAGE) != 0; }
/* a palette's first colour in its set's 256 x 64 picture */
static inline uint32_t tile_band_at(uint32_t band, uint32_t row) { return ((band * 4 + (row >> 4)) * 256) + (row & 15) * 16; }
static inline const uint16_t *tile_palette(uint32_t clut, uint32_t band)
{
    const uint16_t *b = g_tile_pages.bands[(clut >> 6) & (TILE_SETS - 1)];
    return b ? b + tile_band_at(band, clut & 63) : 0;
}
static inline uint32_t tile_texel(uint32_t tpage, uint32_t u, uint32_t v)
{
    const uint8_t *p = g_tile_pages.page[tpage & (TILE_PAGES - 1)];
    return p ? (uint32_t)(p[(v & 255) * 128 + ((u & 255) >> 1)] >> (4 * (u & 1))) & 15u : 0;
}
#endif
