/*
 * logic/tile_sets.c - the ground of maps of our own (docs/MAP_FORMAT.md).
 *
 * A mission's pack has one set of tiles, with ten places for texture pages in
 * the PS1's video memory and 64 palettes. A map of our own takes tiles from up
 * to eight sets. Their models lie in the extra memory (core/mem.h) as the
 * game's own readers know them (drawing, collision, the far land), numbered
 * through; their pages and palettes in the EE's memory (tile_pages.h). So
 * whatever reads a map reads this one, and nothing here runs in flight.
 *
 * The extra memory: the grid, a second one (the editor's: map_show), the
 * models' table, the planes' normals, then the models, set after set.
 */
#include "logic/tile_sets.h"
#include "logic/port.h"
#include "ac3/tile_model.h"
#include "logic/view_proj.h"

#include <malloc.h>
#include <stdlib.h>

enum { GRID_BYTES = 256 * 256 * 2, SECOND_AT = GRID_BYTES, TABLE_AT = 2 * GRID_BYTES, TABLE_BYTES = 4 * MAP_TILES,
       NORMALS_AT = TABLE_AT + TABLE_BYTES, NORMALS = 16384, MODELS_AT = NORMALS_AT + 8 * NORMALS };
enum { FILE_VERSION = 1, MAX_SETS = 128, QUAD_BYTES = 36, VERTEX_BYTES = 8 };
enum { KIND_CORNERS = 4, SURFACE_TRIANGLE = 0x10, SURFACE_TWO = 0x20 };

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);
void guest_map_extra(u8 *at, u32 size);
extern u32 g_map_generation;

/* ---- the library ---- */

static struct { char magic[4]; u32 version, sets, pages, levels, sets_at, pages_at, levels_at, size, spare[7]; } s_head;
_Static_assert(sizeof s_head == 64 && sizeof(TileSetRecord) == 128 && sizeof(TileRecord) == 16, "TILES.BIN");
static TileSetRecord *s_records;
static int s_library;                               /* 0 not looked for, 1 there, -1 not */

static bool file_part(FILE *f, u32 at, void *to, u32 size)
{
    return !fseek(f, (long)at, SEEK_SET) && fread(to, 1, size, f) == size;
}

u32 tile_library(void)
{
    if (s_library) return s_library > 0 ? s_head.sets : 0;
    s_library = -1;
    FILE *f = storage_open_mode("TILES.BIN", "rb");
    if (!f) return 0;
    if (file_part(f, 0, &s_head, sizeof s_head) && !memcmp(s_head.magic, "AC3G", 4) && s_head.version == FILE_VERSION &&
        s_head.sets && s_head.sets <= MAX_SETS) {
        s_records = malloc(s_head.sets * sizeof *s_records);
        if (s_records && file_part(f, s_head.sets_at, s_records, s_head.sets * sizeof *s_records)) s_library = 1;
        else { free(s_records); s_records = NULL; }
    }
    fclose(f);
    rt_log("tiles: %s, %u sets, %u pages\n", s_library > 0 ? "TILES.BIN" : "a TILES.BIN of another version", (unsigned)s_head.sets, (unsigned)s_head.pages);
    return s_library > 0 ? s_head.sets : 0;
}

const TileSetRecord *tile_set_record(u32 k) { return k < tile_library() ? &s_records[k] : NULL; }

s32 tile_set_of_mission(u32 mission)
{
    for (u32 k = 0; k < tile_library(); ++k)
        for (u32 i = 0; i < 8; ++i) if (s_records[k].missions[i] == mission && mission < 255) return (s32)k;
    return -1;
}

s32 tile_set_by_id(u32 id)
{
    for (u32 k = 0; k < tile_library(); ++k) if (s_records[k].id == id) return (s32)k;
    return -1;
}

/* ---- the map ---- */

OwnMap g_map;
static u8 *s_extra;                                 /* the extra memory */
static u8 *s_pages[TILE_PAGES];                     /* a page and its levels, one block each */
static u16 *s_bands[TILE_SETS];
static u8 s_haze[3];
typedef struct { u16 place; s16 speed, at; u16 from; u8 to[4]; } Light;
static Light s_light[TILE_SETS][16];
_Static_assert(sizeof(Light) == 12, "TILES.BIN");

static void forget_pages(void)
{
    display_retire_geometry();
    for (u32 i = 0; i < TILE_PAGES; ++i) { free(s_pages[i]); s_pages[i] = NULL; g_tile_pages.page[i] = g_tile_pages.levels[i] = NULL; }
    for (u32 i = 0; i < TILE_SETS; ++i) { free(s_bands[i]); s_bands[i] = NULL; g_tile_pages.bands[i] = NULL; }
    ++g_tile_pages.version;
}

void map_end(void)
{
    if (!s_extra && !g_map.npages) return;
    forget_pages();
    for (u32 i = 0; i < TILE_SETS; ++i) free(g_map.set[i].tiles);
    memset(&g_map, 0, sizeof g_map);
    g_tile_mask = 511u;
    guest_map_extra(NULL, 0);
    free(s_extra);
    s_extra = NULL;
    ++g_map_generation;
}

enum MapTrouble map_begin(s16 level)
{
    map_end();
    if (!tile_library()) return MAP_NO_LIBRARY;
    s_extra = memalign(0x100000, MEM_EXTRA_SIZE);
    if (!s_extra) return MAP_NO_MEMORY;
    memset(s_extra, 0, MODELS_AT);
    guest_map_extra(s_extra, MEM_EXTRA_SIZE);
    g_map.ntiles = 1;
    g_map.level = level;
    g_map.used = MODELS_AT;
    return MAP_FINE;
}

u16 *map_grid(void) { return s_extra ? (u16 *)(void *)s_extra : NULL; }
u16 *map_second_grid(void) { return s_extra ? (u16 *)(void *)(s_extra + SECOND_AT) : NULL; }
void map_show(bool second)
{
    if (!g_map.on) return;
    mem_w32(mem_r32(G_WORLD) + 584, MEM_EXTRA_BASE + (second ? SECOND_AT : 0));
    ++g_map_generation;
}

/* A palette in the 16 shades of the fog, as palette_fades has them from the
 * pack's (mission_load.c). */
static void make_bands(u32 set, const u16 *base)
{
    geom_far((s32)s_haze[0] << 4, (s32)s_haze[1] << 4, (s32)s_haze[2] << 4);
    for (u32 band = 0; band < TILE_BANDS; ++band) {
        const s32 part = (s16)rsin((s32)(band << 6));
        for (u32 row = 0; row < 64; ++row) {
            u16 *to = s_bands[set] + tile_band_at(band, row);
            for (u32 i = 0; i < 16; ++i) {
                const u32 c = base[16 * row + i];
                to[i] = (u16)(c ? hazed15(c, part) | (c & 0x8000u) : 0);
            }
        }
    }
}

/* the base palettes stand beside the shades: the haze can change */
#define BASE_BYTES (64 * 16 * 2)
static u16 *base_of(u32 set) { return s_bands[set] + TILE_BANDS_PIXELS; }

void map_haze(const u8 rgb[3])
{
    memcpy(s_haze, rgb, 3);
    display_retire_geometry();
    for (u32 i = 0; i < g_map.nsets; ++i) make_bands(i, base_of(i));
    ++g_tile_pages.version;
}

/* What palette_animate does to the mission's palettes: a city's red lamps. */
void map_lights(void)
{
    for (u32 set = 0; set < g_map.nsets; ++set) {
        const u32 n = AC3_MIN(16u, s_records[g_map.set[set].record].lights);
        for (u32 i = 0; i < n; ++i) {
            const Light *const l = &s_light[set][i];
            u16 px[TILE_BANDS];
            palette_light(l->from, l->to, l->speed, l->at, px);
            for (u32 band = 0; band < TILE_BANDS; ++band) s_bands[set][tile_band_at(band, l->place >> 4 & 63u) + (l->place & 15u)] = px[band];
        }
        g_tile_pages.lights[set] += n != 0;
    }
}

/* One tile from the file into the extra memory: a header of 24 bytes, its
 * vertices in groups of three, its quads with one colour, then those with a
 * colour for each corner (the layout: far_terrain.c). 0: no room. down: what
 * takes its set's sea to the map's level. */
static u32 put_model(const TileRecord *t, const u8 *data, u32 normal0, u32 page0, u32 set, s32 down)
{
    const u8 *const vertex = data, *const quad = data + VERTEX_BYTES * t->vertices;
    u32 corners = 0;
    for (u32 q = 0; q < t->quads; ++q) corners += (quad[QUAD_BYTES * q + 14] & KIND_CORNERS) != 0;
    const u32 flat = t->quads - corners, groups = (t->vertices + 2u) / 3;
    const u32 at = g_map.used, vertices_at = 24, flat_at = vertices_at + 4 + 20 * groups, corners_at = flat_at + 4 + 36 * flat;
    const u32 size = corners_at + 4 + 48 * corners;
    if (at + size > MEM_EXTRA_SIZE) return 0;
    u32 *const w = (u32 *)(void *)(s_extra + at);
    const u32 guest = MEM_EXTRA_BASE + at;
    w[0] = 0x11230000u;
    w[1] = guest + vertices_at; w[2] = guest; w[3] = guest + flat_at; w[4] = guest + corners_at;
    w[5] = (u32)(u16)t->top * 0x10001u;
    u32 *g = &w[vertices_at / 4];
    *g++ = t->vertices;
    for (u32 k = 0; k < groups; ++k, g += 5) {
        s16 v[3][4] = { { 0 } };
        for (u32 j = 0; j < 3 && 3 * k + j < t->vertices; ++j) memcpy(v[j], vertex + VERTEX_BYTES * (3 * k + j), VERTEX_BYTES);
        for (u32 j = 0; j < 3; ++j) g[j] = (u16)v[j][0] | (u32)(u16)(v[j][1] + down) << 16;
        g[3] = (u16)v[0][2] | (u32)(u16)v[1][2] << 16; g[4] = (u16)v[2][2];
    }
    u32 *to[2] = { &w[flat_at / 4], &w[corners_at / 4] };
    *to[0]++ = flat; *to[1]++ = corners;
    for (u32 k = 0; k < t->quads; ++k) {
        const u8 *q = quad + QUAD_BYTES * k;
        const u32 many = (q[14] & KIND_CORNERS) != 0, surface = q[15];
        u16 n[2], uv[4];
        u32 colour[4], *p = to[many];
        memcpy(uv, q + 4, 8); memcpy(n, q + 16, 4); memcpy(colour, q + 20, 16);
        p[0] = (surface & 15u) | (surface & SURFACE_TRIANGLE ? 0x100u : 0) | (surface & SURFACE_TWO ? 0x200u : 0);
        p[1] = (normal0 + n[0]) | (normal0 + n[1]) << 16;
        p[2] = p[3] = 0;
        memcpy(&p[4], q, 4);
        p[5] = uv[0] | (set * 64u + q[13]) << 16;
        p[6] = uv[1] | (TILE_PAGE | (page0 + q[12])) << 16;
        p[7] = uv[2] | (u32)uv[3] << 16;
        p[8] = (colour[0] & 0xFFFFFFu) | (many ? 0x3C000000u : 0x2C000000u) | (u32)(q[14] & 3u) << 24;
        if (many) for (u32 c = 1; c < 4; ++c) p[8 + c] = colour[c] & 0xFFFFFFu;
        to[many] += many ? 12 : 9;
    }
    g_map.used = (at + size + 15u) & ~15u;
    return guest;
}

/* The rest of the game has to have its memory too: a photo, a file, the far land. */
static bool room_left(void)
{
    void *const p = malloc(0xC0000);
    free(p);
    return p != NULL;
}

enum MapTrouble map_add_set(u32 record)
{
    const TileSetRecord *const r = tile_set_record(record);
    if (!r || !s_extra) return MAP_NO_LIBRARY;
    if (g_map.nsets == TILE_SETS || g_map.npages + r->pages > TILE_PAGES) return MAP_TOO_MANY_SETS;
    if (g_map.ntiles + r->tiles > MAP_TILES || g_map.nnormals + r->normals > NORMALS) return MAP_TOO_MANY_TILES;
    FILE *f = storage_open_mode("TILES.BIN", "rb");
    u8 *const blob = f ? memalign(64, r->tiles_size) : NULL;
    const u32 set = g_map.nsets, page0 = g_map.npages, normal0 = g_map.nnormals, used = g_map.used;
    TileRecord *const tiles = malloc(r->tiles * sizeof *tiles);
    enum MapTrouble trouble = !f ? MAP_READ_ERROR : !blob || !tiles ? MAP_NO_MEMORY : MAP_FINE;
    if (!trouble && !file_part(f, r->tiles_at, blob, r->tiles_size)) trouble = MAP_READ_ERROR;
    if (!trouble && !file_part(f, r->normals_at, s_extra + NORMALS_AT + 8 * normal0, 8u * r->normals)) trouble = MAP_READ_ERROR;
    for (u32 i = 0; !trouble && i < r->pages; ++i) {
        u8 *p = memalign(64, TILE_PAGE_BYTES + TILE_LEVEL_BYTES);
        s_pages[page0 + i] = p;
        if (!p) trouble = MAP_NO_MEMORY;
        else if (!file_part(f, s_head.pages_at + TILE_PAGE_BYTES * r->page[i], p, TILE_PAGE_BYTES) ||
                 !file_part(f, s_head.levels_at + TILE_LEVEL_BYTES * r->levels[i], p + TILE_PAGE_BYTES, TILE_LEVEL_BYTES)) trouble = MAP_READ_ERROR;
        else { g_tile_pages.page[page0 + i] = p; g_tile_pages.levels[page0 + i] = p + TILE_PAGE_BYTES; }
    }
    if (!trouble) {
        s_bands[set] = memalign(64, 2 * TILE_BANDS_PIXELS + BASE_BYTES);
        if (!s_bands[set]) trouble = MAP_NO_MEMORY;
        else if (!file_part(f, r->palettes_at, base_of(set), BASE_BYTES) || fread(s_light[set], sizeof(Light), 16, f) != 16) trouble = MAP_READ_ERROR;
    }
    if (!trouble && !room_left()) trouble = MAP_NO_MEMORY;
    u32 *const table = (u32 *)(void *)(s_extra + TABLE_AT);
    if (g_map.level == MAP_LEVEL_OF_SET) g_map.level = r->level;
    const s32 down = g_map.level - r->level;
    if (!trouble) memcpy(tiles, blob, r->tiles * sizeof *tiles);
    for (u32 i = 0; !trouble && i < r->tiles; ++i) {
        TileRecord *const t = &tiles[i];
        t->top = (s16)(t->top + down); t->foot = (s16)(t->foot + down);
        if (t->at + VERTEX_BYTES * t->vertices + QUAD_BYTES * t->quads > r->tiles_size) { trouble = MAP_READ_ERROR; break; }
        table[g_map.ntiles + i] = put_model(t, blob + t->at, normal0, page0, set, down);
        if (!table[g_map.ntiles + i]) trouble = MAP_TOO_MANY_TILES;
    }
    if (f) fclose(f);
    free(blob);
    if (trouble) {                                  /* (as it was: what was read is nobody's) */
        for (u32 i = 0; i < r->tiles; ++i) table[g_map.ntiles + i] = 0;
        for (u32 i = 0; i < r->pages; ++i) {
            g_tile_pages.page[page0 + i] = g_tile_pages.levels[page0 + i] = NULL;
            free(s_pages[page0 + i]); s_pages[page0 + i] = NULL;
        }
        free(s_bands[set]); s_bands[set] = NULL;
        free(tiles);
        g_map.used = used;
        return trouble;
    }
    for (u32 i = 0; i < 16; ++i) s_light[set][i].from = base_of(set)[s_light[set][i].place & 1023u];         /* (as palette_fades does) */
    make_bands(set, base_of(set));
    g_tile_pages.bands[set] = s_bands[set];
    g_map.set[set] = (MapSet){ (s16)record, g_map.ntiles, r->tiles, (u8)page0, (u8)r->pages, tiles };
    g_map.nsets = (u8)(set + 1); g_map.npages = (u8)(page0 + r->pages);
    g_map.ntiles = (u16)(g_map.ntiles + r->tiles); g_map.nnormals = (u16)(normal0 + r->normals);
    ++g_tile_pages.version;
    ++g_map_generation;                             /* (whoever keeps something of the models looks again) */
    rt_log("tiles: set %u: %u tiles from %u on, %u pages, %u normals; %u KB of %u\n", (unsigned)record, (unsigned)r->tiles,
           (unsigned)g_map.set[set].first, (unsigned)r->pages, (unsigned)r->normals, (unsigned)(g_map.used >> 10), (unsigned)(MEM_EXTRA_SIZE >> 10));
    return MAP_FINE;
}

s32 map_tile_set(u32 number)
{
    for (u32 i = 0; i < g_map.nsets; ++i) if (number - g_map.set[i].first < g_map.set[i].count) return (s32)i;
    return -1;
}
const TileRecord *map_tile(u32 number)
{
    const s32 set = map_tile_set(number);
    return set < 0 ? NULL : &g_map.set[set].tiles[number - g_map.set[set].first];
}

bool map_sea(u32 set, u16 sea[4])
{
    const TileSetRecord *const r = set < g_map.nsets ? tile_set_record((u32)g_map.set[set].record) : NULL;
    for (u32 i = 0; i < 4; ++i) sea[i] = r && r->sea[i] ? (u16)(g_map.set[set].first + r->sea[i] - 1) : 0;
    return sea[0] != 0;
}

bool map_read_grid(u32 record, u32 set, u16 *grid)
{
    const TileSetRecord *const r = tile_set_record(record);
    FILE *f = r && set < g_map.nsets ? storage_open_mode("TILES.BIN", "rb") : NULL;
    const bool ok = f && file_part(f, r->grid_at, grid, GRID_BYTES);
    if (f) fclose(f);
    if (ok) for (u32 i = 0; i < 256 * 256; ++i) {
        const u32 n = grid[i] & 511u;
        grid[i] = (u16)(n && n <= r->tiles ? g_map.set[set].first + n - 1 : 0);
    }
    return ok;
}

/* ---- hooks ---- */

static bool (*s_make)(void);
static bool s_new;                                  /* asked for, and not made yet */
void map_ask(bool (*make)(void)) { s_make = make; s_new = make != NULL; }

void map_unpacked(u32 v)
{
    if (!s_make) { map_end(); return; }
    if (s_new || !g_map.on || g_map.as_mission) {   /* (else the mission starts again: over what has become of the map) */
        map_end();
        const u32 colours = mem_r32(v) + 8;
        for (u32 i = 0; i < 3; ++i) s_haze[i] = (u8)mem_r8(colours + i);
        if (!s_make()) { map_end(); return; }
        s_new = false;
    }
    mem_w32(v + 4, MEM_EXTRA_BASE);
    mem_w32(v + 8, MEM_EXTRA_BASE + TABLE_AT);
    g_tile_mask = MAP_TILES - 1u;
    g_map.on = true;
    ++g_map_generation;
}
u32 map_normals(void) { return MEM_EXTRA_BASE + NORMALS_AT; }
