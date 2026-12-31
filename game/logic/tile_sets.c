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
#include "platform/disc.h"

#include <malloc.h>
#include <stdlib.h>

enum { GRID_BYTES = 256 * 256 * 2, SECOND_AT = GRID_BYTES, TABLE_AT = 2 * GRID_BYTES, TABLE_BYTES = 4 * MAP_TILES,
       NORMALS_AT = TABLE_AT + TABLE_BYTES, NORMALS = 16384,
       RECORDS_AT = NORMALS_AT + 8 * NORMALS, MODELS_AT = RECORDS_AT + MAP_RECORDS };
enum { FILE_VERSION = 2, MAX_SETS = 128, QUAD_BYTES = 36, VERTEX_BYTES = 8 };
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

static bool inside_file(u32 at, u32 count, u32 stride)
{
    return at <= s_head.size && count <= (s_head.size - at) / stride;
}

u32 tile_library(void)
{
    if (s_library) return s_library > 0 ? s_head.sets : 0;
    s_library = -1;
    FILE *f = storage_open_mode("TILES.BIN", "rb");
    if (!f) return 0;
    if (file_part(f, 0, &s_head, sizeof s_head) && !memcmp(s_head.magic, "AC3G", 4) && s_head.version == FILE_VERSION &&
        s_head.sets && s_head.sets <= MAX_SETS && s_head.size <= 0x7fffffffu &&
        inside_file(s_head.sets_at, s_head.sets, sizeof *s_records) &&
        inside_file(s_head.pages_at, s_head.pages, TILE_PAGE_BYTES) &&
        inside_file(s_head.levels_at, s_head.levels, TILE_LEVEL_BYTES)) {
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
static u16 s_tint[TILE_SETS][3];                    /* 256: as it is (own_sky.c) */
typedef struct { u16 place; s16 speed, at; u16 from; u8 to[4]; } Light;
static Light s_light[TILE_SETS][16];
_Static_assert(sizeof(Light) == 12 && sizeof(TileKind) == 32 && sizeof(TileStamp) == 8 && sizeof(TileNote) == 6 && sizeof(TileGuide) == 1084 + 7168, "TILES.BIN");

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
    for (u32 i = 0; i < TILE_SETS; ++i) { free(g_map.set[i].tiles); free(g_map.set[i].guide); }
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
    disc_shelf_room(~0u);               /* (a map can need all there is) */
    s_extra = memalign(0x100000, MEM_EXTRA_SIZE);
    if (!s_extra) return MAP_NO_MEMORY;
    memset(s_extra, 0, MODELS_AT);
    guest_map_extra(s_extra, MEM_EXTRA_SIZE);
    g_map.ntiles = 1;
    g_map.level = level;
    for (u32 k = 0; k < TILE_SETS; ++k) s_tint[k][0] = s_tint[k][1] = s_tint[k][2] = 256;
    static u32 s_maps;
    g_map.born = ++s_maps;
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
/* a set's colour in another light; bright ones in the dark are lamps and windows, and stay so for the greater part */
static u32 tinted(u32 set, u32 c)
{
    const u16 *const t = s_tint[set];
    if (!c || (t[0] == 256 && t[1] == 256 && t[2] == 256)) return c;
    const u32 bright = AC3_MAX(AC3_MAX(c & 31u, c >> 5 & 31u), c >> 10 & 31u);
    const bool dark = t[0] + t[1] + t[2] < 560;
    const u32 stays = dark && bright > 21 ? AC3_MIN(200u, (bright - 21) * 26) : 0;
    u32 out = c & 0x8000u;
    for (u32 k = 0; k < 3; ++k) {
        const u32 v = c >> 5 * k & 31u, much = (t[k] * (256 - stays) + 256 * stays) >> 8;
        out |= AC3_MIN(31u, (v * much + 128) >> 8) << 5 * k;
    }
    return out & 0x7FFFu ? out : out | 0x421u;      /* (black is nothing at all) */
}
void map_tint(u32 set, const float rgb[3]) { for (u32 k = 0; k < 3; ++k) s_tint[set][k] = (u16)lrintf(rgb[k] * 256); }

/* Every place has its own shade of sea, so that a piece of one in the other's
 * would lie in a square of its own: the water takes the colour of the sea of
 * the map's first place that has one. Which colours are water, their hue says:
 * the land's and the foam's stay as they are. */
typedef struct { s32 from[3], to[3], whole; } Water;
static bool sea_colour(u32 set, s32 rgb[3])
{
    u16 sea[4];
    if (!map_sea(set, sea)) return false;
    rgb[0] = rgb[1] = rgb[2] = 1;
    for (u32 i = 0; i < 4; ++i) {
        const TileRecord *const t = map_tile(sea[i] ? sea[i] : sea[0]);
        if (!t) return false;
        for (u32 k = 0; k < 3; ++k) rgb[k] += t->rgb[k] * s_tint[set][k] >> 8;
    }
    return true;
}
static bool water_of(u32 set, Water *w)
{
    u32 first = 0;
    while (first < set && !sea_colour(first, w->to)) ++first;
    if (first >= set || !sea_colour(set, w->from)) return false;
    w->whole = w->from[0] + w->from[1] + w->from[2];
    return true;
}
static u32 watered(const Water *w, u32 c)
{
    const s32 v[3] = { (s32)(c & 31u), (s32)(c >> 5 & 31u), (s32)(c >> 10 & 31u) }, all = v[0] + v[1] + v[2];
    if (!all) return c;
    s32 away = 0;
    for (u32 k = 0; k < 3; ++k) away += abs(v[k] * 1024 / all - w->from[k] * 1024 / w->whole);
    /* (much brighter than the sea it is snow or foam, whatever its hue: whole is four tiles') */
    const s32 bright = all * 8 * 4 * 256 / w->whole;
    const s32 much = AC3_CLAMP((190 - away) * 256 / 100, 0, 256) * AC3_CLAMP(640 - bright, 0, 192) / 192;
    if (!much) return c;
    u32 out = c & 0x8000u;
    for (u32 k = 0; k < 3; ++k) {
        const s32 by = AC3_CLAMP(w->to[k] * 256 / w->from[k], 64, 1024);
        out |= (u32)AC3_CLAMP((v[k] * (256 + (by - 256) * much / 256) + 128) >> 8, 0, 31) << 5 * k;
    }
    return out & 0x7FFFu ? out : out | 0x421u;
}

static void make_bands(u32 set, const u16 *base)
{
    Water water;
    const bool other = water_of(set, &water);
    geom_far((s32)s_haze[0] << 4, (s32)s_haze[1] << 4, (s32)s_haze[2] << 4);
    for (u32 band = 0; band < TILE_BANDS; ++band) {
        const s32 part = (s16)rsin((s32)(band << 6));
        for (u32 row = 0; row < 64; ++row) {
            u16 *to = s_bands[set] + tile_band_at(band, row);
            for (u32 i = 0; i < 16; ++i) {
                u32 c = tinted(set, base[16 * row + i]);
                if (other && c) c = watered(&water, c);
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
            u8 to[3];
            for (u32 k = 0; k < 3; ++k) to[k] = (u8)((l->to[k] * (256u + s_tint[set][k])) >> 9 > 255 ? 255 : (l->to[k] * (256u + s_tint[set][k])) >> 9);
            palette_light(tinted(set, l->from), to, l->speed, l->at, px);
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

/* ---- tiles made here ---- */

enum { DRAFT_QUADS = 240, DRAFT_VERTICES = 255 };
typedef struct { u32 surface; u16 normal[2]; u8 corner[4]; u16 uv[4]; u16 clut, page; u8 code; u32 colour[4]; } DraftQuad;
typedef struct { u32 vertices, quads; s16 v[DRAFT_VERTICES][3]; DraftQuad q[DRAFT_QUADS]; } Draft;
static TileRecord s_made[MADE_MOST];

static bool read_model(u32 number, Draft *d)
{
    const u32 guest = ((const u32 *)(const void *)(s_extra + TABLE_AT))[number];
    if (!guest) return false;
    const u32 *const w = (const u32 *)(const void *)(s_extra + (guest - MEM_EXTRA_BASE));
    const u32 *g = w + 6;
    d->vertices = *g++;
    d->quads = 0;
    if (d->vertices > DRAFT_VERTICES) return false;
    for (u32 i = 0; i < d->vertices; ++i) {
        const u32 *const three = g + 5 * (i / 3), j = i % 3;
        d->v[i][0] = (s16)three[j]; d->v[i][1] = (s16)(three[j] >> 16);
        d->v[i][2] = (s16)(j == 0 ? three[3] : j == 1 ? three[3] >> 16 : three[4]);
    }
    for (u32 many = 0; many < 2; ++many) {
        const u32 *p = w + (w[3 + many] - w[2]) / 4;
        for (u32 n = *p++; n; --n, p += many ? 12 : 9) {
            if (d->quads == DRAFT_QUADS) return false;
            DraftQuad *const q = &d->q[d->quads++];
            *q = (DraftQuad){ p[0], { (u16)p[1], (u16)(p[1] >> 16) }, { 0 }, { (u16)p[5], (u16)p[6], (u16)p[7], (u16)(p[7] >> 16) },
                              (u16)(p[5] >> 16), (u16)(p[6] >> 16), (u8)(p[8] >> 24 & 3u), { 0 } };
            memcpy(q->corner, &p[4], 4);
            for (u32 c = 0; c < 4; ++c) if (q->corner[c] >= d->vertices) return false;
            for (u32 c = 0; c < 4; ++c) q->colour[c] = p[8 + (many ? c : 0)] & 0xFFFFFFu;
        }
    }
    return true;
}
static u32 write_model(const Draft *d, s32 top)
{
    u32 corners = 0;
    for (u32 q = 0; q < d->quads; ++q) corners += d->q[q].colour[1] != d->q[q].colour[0] || d->q[q].colour[2] != d->q[q].colour[0] || d->q[q].colour[3] != d->q[q].colour[0];
    const u32 flat = d->quads - corners, groups = (d->vertices + 2u) / 3;
    const u32 at = g_map.used, vertices_at = 24, flat_at = vertices_at + 4 + 20 * groups, corners_at = flat_at + 4 + 36 * flat;
    const u32 size = corners_at + 4 + 48 * corners;
    if (at + size > MEM_EXTRA_SIZE) return 0;
    u32 *const w = (u32 *)(void *)(s_extra + at);
    const u32 guest = MEM_EXTRA_BASE + at;
    w[0] = 0x11230000u;
    w[1] = guest + vertices_at; w[2] = guest; w[3] = guest + flat_at; w[4] = guest + corners_at;
    w[5] = (u32)(u16)top * 0x10001u;
    u32 *g = &w[vertices_at / 4];
    *g++ = d->vertices;
    for (u32 k = 0; k < groups; ++k, g += 5) {
        s16 v[3][3] = { { 0 } };
        for (u32 j = 0; j < 3 && 3 * k + j < d->vertices; ++j) memcpy(v[j], d->v[3 * k + j], 6);
        for (u32 j = 0; j < 3; ++j) g[j] = (u16)v[j][0] | (u32)(u16)v[j][1] << 16;
        g[3] = (u16)v[0][2] | (u32)(u16)v[1][2] << 16; g[4] = (u16)v[2][2];
    }
    u32 *to[2] = { &w[flat_at / 4], &w[corners_at / 4] };
    *to[0]++ = flat; *to[1]++ = corners;
    for (u32 k = 0; k < d->quads; ++k) {
        const DraftQuad *const q = &d->q[k];
        const u32 many = q->colour[1] != q->colour[0] || q->colour[2] != q->colour[0] || q->colour[3] != q->colour[0];
        u32 *const p = to[many];
        p[0] = q->surface;
        p[1] = q->normal[0] | (u32)q->normal[1] << 16;
        p[2] = p[3] = 0;
        memcpy(&p[4], q->corner, 4);
        p[5] = q->uv[0] | (u32)q->clut << 16;
        p[6] = q->uv[1] | (u32)q->page << 16;
        p[7] = q->uv[2] | (u32)q->uv[3] << 16;
        p[8] = q->colour[0] | (many ? 0x3C000000u : 0x2C000000u) | (u32)q->code << 24;
        if (many) for (u32 c = 1; c < 4; ++c) p[8 + c] = q->colour[c];
        to[many] += many ? 12 : 9;
    }
    g_map.used = (at + size + 15u) & ~15u;
    return guest;
}

/* a plane's normal: one that is there already, or a new one */
static u32 s_normals_from;                          /* (of the tile being made) */
static u32 normal_of(const s16 n[3])
{
    s16 (*const all)[4] = (s16 (*)[4])(void *)(s_extra + NORMALS_AT);
    for (u32 i = s_normals_from; i < g_map.nnormals; ++i) if (all[i][0] == n[0] && all[i][1] == n[1] && all[i][2] == n[2]) return i;
    if (g_map.nnormals == NORMALS) return 0;
    memcpy(all[g_map.nnormals], n, 6); all[g_map.nnormals][3] = 0;
    return g_map.nnormals++;
}

static void turn_point(s16 *x, s16 *z, u32 how)
{
    if (how & TURN_MIRROR) *x = (s16)-*x;
    for (u32 k = how & 3u; k; --k) { const s16 was = *x; *x = *z; *z = (s16)-was; }
}
static bool make_turned(Draft *d, u32 how)
{
    const s16 (*const all)[4] = (const s16 (*)[4])(const void *)(s_extra + NORMALS_AT);
    for (u32 i = 0; i < d->vertices; ++i) turn_point(&d->v[i][0], &d->v[i][2], how);
    for (u32 k = 0; k < d->quads; ++k) {
        DraftQuad *const q = &d->q[k];
        for (u32 j = 0; j < 2; ++j) {
            s16 n[3] = { all[q->normal[j]][0], all[q->normal[j]][1], all[q->normal[j]][2] };
            turn_point(&n[0], &n[2], how);
            q->normal[j] = (u16)normal_of(n);
        }
        if (!(how & TURN_MIRROR)) continue;         /* (seen from above again: the other way round) */
        const u8 corner = q->corner[1]; const u16 uv = q->uv[1]; const u32 colour = q->colour[1];
        q->corner[1] = q->corner[2]; q->uv[1] = q->uv[2]; q->colour[1] = q->colour[2];
        q->corner[2] = corner; q->uv[2] = uv; q->colour[2] = colour;
        if (q->surface & 0x100u) { q->corner[3] = q->corner[2]; q->uv[3] = q->uv[2]; q->colour[3] = q->colour[2]; }
    }
    return true;
}

/* The border of two level tiles: both cut along a line from the middle of one
 * side to that of another, the higher one going down to the lower at it. */
typedef struct { float x, y, z, u, v, c[3]; } Cut;
typedef struct { float x, z; bool on; } Shore;      /* on: a point of the line */
static float *cut_field(Cut *c, u32 k) { return &c->x + k; }
enum { CUT_FIELDS = 8 };

static u32 clip(const Cut *in, u32 n, Cut *out, const Shore *a, const Shore *b)       /* what lies on the right of a - b, seen from above with z up */
{
    u32 m = 0;
    for (u32 i = 0; i < n; ++i) {
        const Cut *const p = &in[i], *const q = &in[(i + 1) % n];
        const float dp = (b->z - a->z) * (p->x - a->x) - (b->x - a->x) * (p->z - a->z), dq = (b->z - a->z) * (q->x - a->x) - (b->x - a->x) * (q->z - a->z);
        if (dp >= 0) out[m++] = *p;
        if ((dp > 0 && dq < 0) || (dp < 0 && dq > 0)) {
            const float k = dp / (dp - dq);
            Cut c;
            for (u32 f = 0; f < CUT_FIELDS; ++f) *cut_field(&c, f) = *cut_field((Cut *)(uintptr_t)p, f) + (*cut_field((Cut *)(uintptr_t)q, f) - *cut_field((Cut *)(uintptr_t)p, f)) * k;
            out[m++] = c;
        }
    }
    return m;
}
static s32 add_vertex(Draft *d, const Cut *c)
{
    const s16 v[3] = { (s16)lrintf(c->x), (s16)lrintf(c->y), (s16)lrintf(c->z) };
    for (u32 i = 0; i < d->vertices; ++i) if (!memcmp(d->v[i], v, 6)) return (s32)i;
    if (d->vertices == DRAFT_VERTICES) return -1;
    memcpy(d->v[d->vertices], v, 6);
    return (s32)d->vertices++;
}
/* the part of a tile in one triangle of its side of the border */
/* its normal in steps of half a degree, so that a coast needs a few hundred */
static u16 s_slope[2048];
static u16 slope_of(const float m[3])
{
    const s32 x = (s32)lrintf(m[0] / 32) * 32, z = (s32)lrintf(m[2] / 32) * 32;
    const float rest = 4096.0f * 4096 - (float)(x * x + z * z);
    const s16 n[3] = { (s16)x, (s16)-sqrtf(rest > 1 ? rest : 1), (s16)z };
    u16 *const at = &s_slope[((u32)(x >> 5) * 41u + (u32)(z >> 5) * 773u) & 2047u];
    const s16 (*const all)[4] = (const s16 (*)[4])(const void *)(s_extra + NORMALS_AT);
    if (*at < g_map.nnormals && !memcmp(all[*at], n, 6)) return *at;
    s_normals_from = g_map.nnormals;
    return *at = (u16)normal_of(n);
}
static bool cut_part(Draft *to, const Draft *from, const Shore part[3], float low, bool shore)
{
    const float area = (part[1].z - part[0].z) * (part[2].x - part[0].x) - (part[1].x - part[0].x) * (part[2].z - part[0].z);
    const Shore *const p[3] = { &part[0], &part[area > 0 ? 1 : 2], &part[area > 0 ? 2 : 1] };
    const float whole = fabsf(area);
    if (whole < 1) return true;
    for (u32 k = 0; k < from->quads; ++k) {
        const DraftQuad *const q = &from->q[k];
        /* (four corners in a plane, their texels too: cut as one) */
        const s16 *const v0 = from->v[q->corner[0]], *const v1 = from->v[q->corner[1]], *const v2 = from->v[q->corner[2]], *const v3 = from->v[q->corner[3]];
        bool whole_quad = !(q->surface & 0x100u);
        for (u32 i = 0; i < 3 && whole_quad; ++i) whole_quad = AC3_ABS(v0[i] + v3[i] - v1[i] - v2[i]) <= 2;
        whole_quad = whole_quad && AC3_ABS((q->uv[0] & 255) + (q->uv[3] & 255) - (q->uv[1] & 255) - (q->uv[2] & 255)) <= 2 && AC3_ABS((q->uv[0] >> 8) + (q->uv[3] >> 8) - (q->uv[1] >> 8) - (q->uv[2] >> 8)) <= 2;
        for (u32 half = 0; half < ((q->surface & 0x100u) || whole_quad ? 1u : 2u); ++half) {
            static const u8 k_three[2][3] = { { 0, 1, 2 }, { 1, 3, 2 } }, k_four[4] = { 0, 1, 3, 2 };
            const u32 corners_in = whole_quad ? 4 : 3;
            Cut a[14], b[14];
            for (u32 i = 0; i < corners_in; ++i) {
                const u32 c = whole_quad ? k_four[i] : k_three[half][i];
                const s16 *const v = from->v[q->corner[c]];
                a[i] = (Cut){ v[0], v[1], v[2], q->uv[c] & 255u, q->uv[c] >> 8, { q->colour[c] & 255u, q->colour[c] >> 8 & 255u, q->colour[c] >> 16 & 255u } };
            }
            u32 n = clip(a, corners_in, b, p[0], p[1]);
            n = n < 3 ? 0 : clip(b, n, a, p[1], p[2]);
            n = n < 3 ? 0 : clip(a, n, b, p[2], p[0]);
            if (n < 3) continue;
            for (u32 i = 0; i < n; ++i) {           /* how far from the line: 0 on it */
                float share = 0;
                for (u32 j = 0; j < 3; ++j) {
                    const Shore *const e = p[(j + 1) % 3], *const g = p[(j + 2) % 3];
                    if (!p[j]->on) share += fabsf((g->z - e->z) * (b[i].x - e->x) - (g->x - e->x) * (b[i].z - e->z)) / whole;
                }
                share = share > 1 ? 1 : share;
                b[i].y = low + (b[i].y - low) * share;
                if (shore) for (u32 j = 0; j < 3; ++j) { const float light = b[i].c[j] * (1 + 0.35f * (1 - share)); b[i].c[j] = light > 255 ? 255 : light; }
            }
            u8 at[14];                              /* (corners that fall together are one) */
            u32 kept = 0;
            for (u32 i = 0; i < n; ++i) {
                const s32 v = add_vertex(to, &b[i]);
                if (v < 0) return false;
                if (kept && at[kept - 1] == v) continue;
                at[kept] = (u8)v; b[kept++] = b[i];
            }
            while (kept > 1 && at[kept - 1] == at[0]) --kept;
            n = kept;
            for (u32 i = 1; i + 1 < n; i += 2) {
                const bool four = i + 2 < n;
                const u8 corners[4] = { at[0], at[i], four ? at[i + 2] : at[i + 1], at[i + 1] };
                const Cut *const c[4] = { &b[0], &b[i], four ? &b[i + 2] : &b[i + 1], &b[i + 1] };
                /* (a quad's corners go 0 1 3 2: b[0] b[i] b[i+1] b[i+2]) */
                if (to->quads == DRAFT_QUADS) return false;
                DraftQuad *const o = &to->q[to->quads];
                *o = (DraftQuad){ (q->surface & 15u) | (four ? 0x200u : 0x100u), { 0 }, { 0 }, { 0 }, q->clut, q->page, q->code, { 0 } };
                float plane[2][3];
                for (u32 t = 0; t < (four ? 2u : 1u); ++t) {
                    const Cut *const x = c[k_three[t][0]], *const y = c[k_three[t][1]], *const z = c[k_three[t][2]];
                    const float e[3] = { y->x - x->x, y->y - x->y, y->z - x->z }, f[3] = { z->x - x->x, z->y - x->y, z->z - x->z };
                    float m[3] = { e[1] * f[2] - e[2] * f[1], e[2] * f[0] - e[0] * f[2], e[0] * f[1] - e[1] * f[0] };
                    const float length = sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]), scale = length < 1 ? 0 : (m[1] > 0 ? -4096 : 4096) / length;
                    for (u32 j = 0; j < 3; ++j) plane[t][j] = m[j] * scale;
                    o->normal[t] = slope_of(plane[t]);
                }
                if (!four) o->normal[1] = o->normal[0];
                for (u32 j = 0; j < 4; ++j) {
                    o->corner[j] = corners[j];
                    o->uv[j] = (u16)((u32)lrintf(c[j]->u) | (u32)lrintf(c[j]->v) << 8);
                    o->colour[j] = (u32)c[j]->c[0] | (u32)c[j]->c[1] << 8 | (u32)c[j]->c[2] << 16;
                }
                ++to->quads;
            }
        }
    }
    return true;
}
/* the fan of what lies about p between the points of a line and of the tile's edge */
static bool cut_fan(Draft *to, const Draft *from, Shore p, const Shore *rim, u32 n, float low, bool shore)
{
    for (u32 i = 0; i + 1 < n; ++i) if (!cut_part(to, from, (Shore[3]){ p, rim[i], rim[i + 1] }, low, shore)) return false;
    return true;
}
static bool make_border(Draft *to, const Draft *a, const Draft *b, u32 which, float low, bool shore_a, bool shore_b, u32 seed)
{
    /* the tile's rim, clockwise from its south-west corner: corners and the middles of its sides */
    static const s16 k_rim[8][2] = { { -1024, -1024 }, { -1024, 0 }, { -1024, 1024 }, { 0, 1024 }, { 1024, 1024 }, { 1024, 0 }, { 1024, -1024 }, { 0, -1024 } };
    static const u8 k_corner[4] = { 0, 2, 3, 1 };   /* (x + 2 z of the rim's corners) */
    bool is_b[4];
    u32 changes = 0, first = 0;
    for (u32 i = 0; i < 4; ++i) is_b[i] = which >> k_corner[i] & 1u;
    for (u32 i = 0; i < 4; ++i) if (is_b[i] != is_b[(i + 3) & 3]) { ++changes; first = i; }
    if (!changes) return false;
    /* runs of corners of one side; between two of them the line leaves the rim */
    Shore line[4][5];
    u32 lines = 0;
    struct { u32 from, n; bool b; } run[4];
    for (u32 i = 0; i < 4;) {
        u32 n = 1;
        const u32 at = (first + i) & 3;
        while (i + n < 4 && is_b[(at + n) & 3] == is_b[at]) ++n;
        run[lines].from = at; run[lines].n = n; run[lines].b = is_b[at];
        /* round this run: from the middle before it to the middle after it */
        const s16 *const s = k_rim[(2 * at + 7) & 7], *const e = k_rim[(2 * (at + n - 1) + 1) & 7];
        for (u32 k = 0; k < 5; ++k) {
            const float t = (float)k / 4, off = k == 0 || k == 4 ? 0 : (float)((s32)((seed >> (5 * k)) % 23u) - 11) * 22;
            const float dx = (float)(e[0] - s[0]), dz = (float)(e[1] - s[1]), len = sqrtf(dx * dx + dz * dz);
            line[lines][k] = (Shore){ s[0] + dx * t + dz / len * off, s[1] + dz * t - dx / len * off, true };
        }
        ++lines;
        i += n;
    }
    /* Two corners each way: one line, seen from both. Four runs (corners across): each has its own, a's middle between. */
    const bool across = lines == 4;
    for (u32 r = 0; r < lines; ++r) {
        const Draft *const from = run[r].b ? b : a;
        const bool shore = run[r].b ? shore_b : shore_a;
        Shore rim[12];
        u32 n = 0;
        const Shore *const mine = line[across ? r : 0];
        const bool own = across || r == 0;
        if (across && !run[r].b) continue;          /* (all of a's in one, below) */
        /* from the middle after the run, along the line, back to the middle before it */
        for (u32 k = 0; k < 5; ++k) rim[n++] = mine[own ? 4 - k : k];
        if (run[r].n == 1) { const s16 *const c = k_rim[2 * run[r].from]; if (!cut_fan(to, from, (Shore){ c[0], c[1], false }, rim, n, low, shore)) return false; continue; }
        for (u32 k = 0; k < run[r].n; ++k) { const s16 *const c = k_rim[2 * ((run[r].from + k) & 3)]; rim[n++] = (Shore){ c[0], c[1], false }; }
        if (run[r].n == 3) {                        /* about its middle corner */
            const s16 *const c = k_rim[2 * ((run[r].from + 1) & 3)];
            const Shore p = { c[0], c[1], false }, last = { k_rim[2 * ((run[r].from + 2) & 3)][0], k_rim[2 * ((run[r].from + 2) & 3)][1], false },
                        begin = { k_rim[2 * run[r].from][0], k_rim[2 * run[r].from][1], false };
            if (!cut_fan(to, from, p, rim, 5, low, shore) || !cut_part(to, from, (Shore[3]){ p, last, rim[0] }, low, shore) || !cut_part(to, from, (Shore[3]){ p, rim[4], begin }, low, shore)) return false;
        } else {                                    /* about the middle of its side */
            const s16 *const c = k_rim[(2 * run[r].from + 1) & 7];
            rim[n++] = rim[0];
            if (!cut_fan(to, from, (Shore){ c[0], c[1], false }, rim, n, low, shore)) return false;
        }
    }
    if (across) {                                   /* what is left: about the tile's middle */
        for (u32 r = 0; r < 4; ++r) {
            const Shore p = { 0, 0, false };
            if (run[r].b) { if (!cut_fan(to, a, p, line[r], 5, low, shore_a)) return false; }
            else {
                const s16 *const c = k_rim[2 * run[r].from];
                const Shore corner = { c[0], c[1], false };
                if (!cut_part(to, a, (Shore[3]){ p, line[r][0], corner }, low, shore_a) || !cut_part(to, a, (Shore[3]){ p, corner, line[r][4] }, low, shore_a)) return false;
            }
        }
    }
    return true;
}

u8 *map_records(u32 *guest)
{
    *guest = MEM_EXTRA_BASE + RECORDS_AT;
    return s_extra ? s_extra + RECORDS_AT : NULL;
}
/* the newest piece is not needed after all */
void map_room_back(u32 guest) { if (guest >= MEM_EXTRA_BASE && guest - MEM_EXTRA_BASE < g_map.used) g_map.used = guest - MEM_EXTRA_BASE; }
u8 *map_room(u32 size, u32 *guest)
{
    const u32 at = (g_map.used + 63u) & ~63u;
    if (!s_extra || at + size > MEM_EXTRA_SIZE) return NULL;
    *guest = MEM_EXTRA_BASE + at;
    g_map.used = at + size;
    return s_extra + at;
}

MadeTile map_recipe(u32 number)
{
    const u32 k = MAP_TILES - 1u - number;
    return k < g_map.nmade ? g_map.made[k] : (MadeTile){ 0, 0, 0, 0 };
}
u32 map_made(MadeTile m)
{
    for (u32 k = 0; k < g_map.nmade; ++k)
        if (g_map.made[k].what == m.what && g_map.made[k].how == m.how && g_map.made[k].a == m.a && g_map.made[k].b == m.b) return MAP_TILES - 1u - k;
    const TileRecord *const a = map_tile(m.a), *const b = m.what == MADE_BORDER ? map_tile(m.b) : a;
    if (!a || !b || g_map.nmade == MADE_MOST || g_map.ntiles + g_map.nmade + 1u >= MAP_TILES) return 0;
    Draft *const one = malloc(3 * sizeof(Draft)), *const two = one + 1, *const out = one + 2;
    if (!one) return 0;
    s_normals_from = g_map.nnormals;
    TileRecord r = *a;
    bool ok = read_model(m.a, one);
    if (ok && m.what == MADE_TURNED) { ok = make_turned(one, m.how); *out = *one; }
    else if (ok) {
        const bool wet_a = a->water > 127, wet_b = b->water > 127;
        out->vertices = out->quads = 0;
        ok = read_model(m.b, two);
        const float low = (float)AC3_MAX(a->top, b->top);
        ok = ok && make_border(out, one, two, m.how, low, wet_b && !wet_a, wet_a && !wet_b, (u32)(m.how * 40503u) ^ (u32)(m.a * 7919u + m.b) * 2654435761u);
        r.quads = (u16)out->quads; r.vertices = (u8)out->vertices;
        r.top = AC3_MIN(a->top, b->top); r.foot = AC3_MAX(a->foot, b->foot);
        r.water = (u8)((a->water + b->water) / 2);
        for (u32 i = 0; i < 3; ++i) r.rgb[i] = (u8)((a->rgb[i] + b->rgb[i]) / 2);
    }
    const u32 guest = ok ? write_model(out, r.top) : 0, k = g_map.nmade;
    free(one);
    if (!guest) return 0;
    ((u32 *)(void *)(s_extra + TABLE_AT))[MAP_TILES - 1u - k] = guest;
    s_made[k] = r;
    g_map.made[k] = m;
    g_map.nmade = (u16)(k + 1);
    return MAP_TILES - 1u - k;
}
u32 map_turned(u32 number, u32 turns, bool mirror)
{
    const MadeTile was = map_recipe(number);
    if (was.what == MADE_BORDER) {                  /* its corners turn; its two grounds stay as they are */
        u32 how = 0;
        for (u32 c = 0; c < 4; ++c) if (was.how >> c & 1u) {
            s16 x = c & 1 ? 1 : -1, z = c & 2 ? 1 : -1;
            turn_point(&x, &z, (turns & 3u) | (mirror ? TURN_MIRROR : 0u));
            how |= 1u << ((x > 0) + 2 * (z > 0));
        }
        return map_made((MadeTile){ MADE_BORDER, (u8)how, was.a, was.b });
    }
    const u32 from = was.what ? was.a : number;
    u32 how = was.what ? was.how : 0;
    if (mirror) how = (how & TURN_MIRROR ^ TURN_MIRROR) | (-(how & 3u) & 3u);                          /* (turned, then mirrored: mirrored, then turned back) */
    how = (how & TURN_MIRROR) | ((how + turns) & 3u);
    return how ? map_made((MadeTile){ MADE_TURNED, (u8)how, (u16)from, 0 }) : from;
}

u32 map_polygons(u32 number, TilePolygon *to, u32 most)
{
    Draft *const d = malloc(sizeof *d);
    u32 n = 0;
    if (d && number && number < MAP_TILES && read_model(number, d))
        for (; n < d->quads && n < most; ++n) {
            const DraftQuad *const q = &d->q[n];
            to[n].page = q->page; to[n].clut = q->clut; to[n].corners = q->surface & 0x100u ? 3 : 4; to[n].raw = q->code & 1u;
            for (u32 c = 0; c < 4; ++c) {
                memcpy(to[n].at[c], d->v[q->corner[c]], 6);
                to[n].uv[c][0] = (u8)q->uv[c]; to[n].uv[c][1] = (u8)(q->uv[c] >> 8);
                for (u32 k = 0; k < 3; ++k) to[n].rgb[c][k] = (u8)(q->colour[c] >> 8 * k);
            }
        }
    free(d);
    return n;
}

void map_corners(u32 number, s16 high[4])
{
    for (u32 c = 0; c < 4; ++c) high[c] = NO_CORNER;
    const u32 guest = number && number < MAP_TILES ? ((const u32 *)(const void *)(s_extra + TABLE_AT))[number] : 0;
    if (!guest) return;
    const u32 *const w = (const u32 *)(const void *)(s_extra + (guest - MEM_EXTRA_BASE));
    const s16 *g = (const s16 *)(const void *)(w + 7);
    for (u32 i = 0; i < w[6]; ++i) {
        const s16 *const three = g + 10 * (i / 3), *const xy = three + 2 * (i % 3);
        const s32 z = three[6 + i % 3];
        if (AC3_ABS(xy[0]) != 1024 || AC3_ABS(z) != 1024) continue;
        s16 *const h = &high[(xy[0] > 0) + 2 * (z > 0)];
        if (*h == NO_CORNER || xy[1] > *h) *h = xy[1];
    }
}

u32 map_note(u32 number, u8 corner[4])
{
    const MadeTile m = map_recipe(number);
    if (m.what == MADE_BORDER) {
        u8 a[4], b[4];
        const u32 group = map_note(m.a, a), other = map_note(m.b, b);
        for (u32 c = 0; c < 4; ++c) corner[c] = (m.how >> c & 1u) ? b[c] : a[c];
        return group == TG_SEA || other == TG_SEA ? TG_COAST : other;
    }
    const u32 base = m.what ? m.a : number;
    const s32 set = map_tile_set(base);
    if (set < 0) { memset(corner, NO_KIND, 4); return TILE_GROUPS; }
    const TileNote *const n = &g_map.set[set].guide->note[base - g_map.set[set].first];
    for (u32 c = 0; c < 4; ++c) {
        s16 x = c & 1 ? 1 : -1, z = c & 2 ? 1 : -1;
        if (m.what) turn_point(&x, &z, m.how);
        corner[(x > 0) + 2 * (z > 0)] = n->corner[c] == NO_KIND ? NO_KIND : (u8)(16 * set + n->corner[c]);
    }
    return n->group;
}

/* The rest of the game has to have its memory too: a photo, a file, the far land. */
bool map_memory_left(void)
{
    void *volatile p = malloc(0xC0000);             /* (volatile: a malloc whose block is only freed again is left out) */
    free(p);
    return p != NULL;
}

/* Each source set uses nine-bit tile numbers, with zero reserved for empty.
 * Mixing sets increases the map limit but leaves the source format unchanged. */
static bool valid_set(const TileSetRecord *r)
{
    if (!r->tiles || r->tiles > 511 || r->pages > AC3_COUNT(r->page) ||
        r->tiles_size < r->tiles * sizeof(TileRecord) ||
        !inside_file(r->tiles_at, r->tiles_size, 1) || !inside_file(r->grid_at, GRID_BYTES, 1) ||
        !inside_file(r->normals_at, r->normals, 8) ||
        !inside_file(r->palettes_at, BASE_BYTES + 16 * sizeof(Light) + sizeof(TileGuide) + r->tiles * sizeof(TileNote), 1)) return false;
    for (u32 i = 0; i < r->pages; ++i)
        if (r->page[i] >= s_head.pages || r->levels[i] >= s_head.levels) return false;
    return true;
}

static bool valid_tile(const TileSetRecord *r, const TileRecord *t, const u8 *blob)
{
    const u32 vertices = VERTEX_BYTES * t->vertices;
    if (t->at < r->tiles * sizeof *t || t->at > r->tiles_size ||
        vertices + QUAD_BYTES * t->quads > r->tiles_size - t->at) return false;
    const u8 *q = blob + t->at + vertices;
    for (u32 k = 0; k < t->quads; ++k, q += QUAD_BYTES) {
        if (q[12] >= r->pages || q[13] >= 64) return false;
        for (u32 c = 0; c < 4; ++c) if (q[c] >= t->vertices) return false;
    }
    return true;
}

enum MapTrouble map_add_set(u32 record)
{
    const TileSetRecord *const r = tile_set_record(record);
    if (!r || !s_extra) return MAP_NO_LIBRARY;
    if (!valid_set(r)) return MAP_READ_ERROR;
    if (g_map.nsets == TILE_SETS || g_map.npages + r->pages > TILE_PAGES) return MAP_TOO_MANY_SETS;
    if (g_map.ntiles + r->tiles + g_map.nmade > MAP_TILES || g_map.nnormals + r->normals > NORMALS) return MAP_TOO_MANY_TILES;
    FILE *f = storage_open_mode("TILES.BIN", "rb");
    u8 *const blob = f ? memalign(64, r->tiles_size) : NULL;
    const u32 set = g_map.nsets, page0 = g_map.npages, normal0 = g_map.nnormals, used = g_map.used;
    TileRecord *const tiles = malloc(r->tiles * sizeof *tiles);
    const u32 guide_size = sizeof(TileGuide) + sizeof(TileNote) * r->tiles;
    TileGuide *const guide = malloc(guide_size);
    enum MapTrouble trouble = !f ? MAP_READ_ERROR : !blob || !tiles || !guide ? MAP_NO_MEMORY : MAP_FINE;
    if (!trouble && !file_part(f, r->tiles_at, blob, r->tiles_size)) trouble = MAP_READ_ERROR;
    if (!trouble && !file_part(f, r->normals_at, s_extra + NORMALS_AT + 8 * normal0, 8u * r->normals)) trouble = MAP_READ_ERROR;
    /* (all the pages, then all their levels: they are far apart, and a disc's
     * head would go to and fro between them) */
    for (u32 i = 0; !trouble && i < r->pages; ++i) {
        u8 *const p = s_pages[page0 + i] = memalign(64, TILE_PAGE_BYTES + TILE_LEVEL_BYTES);
        if (!p) trouble = MAP_NO_MEMORY;
        else if (!file_part(f, s_head.pages_at + TILE_PAGE_BYTES * r->page[i], p, TILE_PAGE_BYTES)) trouble = MAP_READ_ERROR;
    }
    for (u32 i = 0; !trouble && i < r->pages; ++i) {
        u8 *const p = s_pages[page0 + i];
        if (!file_part(f, s_head.levels_at + TILE_LEVEL_BYTES * r->levels[i], p + TILE_PAGE_BYTES, TILE_LEVEL_BYTES)) trouble = MAP_READ_ERROR;
        else { g_tile_pages.page[page0 + i] = p; g_tile_pages.levels[page0 + i] = p + TILE_PAGE_BYTES; }
    }
    if (!trouble) {
        s_bands[set] = memalign(64, 2 * TILE_BANDS_PIXELS + BASE_BYTES);
        if (!s_bands[set]) trouble = MAP_NO_MEMORY;
        else if (!file_part(f, r->palettes_at, base_of(set), BASE_BYTES) || fread(s_light[set], sizeof(Light), 16, f) != 16 ||
                 fread(guide, 1, guide_size, f) != guide_size) trouble = MAP_READ_ERROR;
    }
    if (!trouble && (guide->kinds > GUIDE_KINDS || guide->stamps > GUIDE_STAMPS)) trouble = MAP_READ_ERROR;
    for (u32 i = 0; !trouble && i < guide->kinds; ++i)
        if (guide->kind[i].count > KIND_TILES || (guide->kind[i].swatch & 255) > SWATCH) trouble = MAP_READ_ERROR;
    if (!trouble && !map_memory_left()) trouble = MAP_NO_MEMORY;
    u32 *const table = (u32 *)(void *)(s_extra + TABLE_AT);
    if (g_map.level == MAP_LEVEL_OF_SET) g_map.level = r->level;
    const s32 down = g_map.level - r->level;
    if (!trouble) memcpy(tiles, blob, r->tiles * sizeof *tiles);
    for (u32 i = 0; !trouble && i < r->tiles; ++i) {
        TileRecord *const t = &tiles[i];
        t->top = (s16)(t->top + down); t->foot = (s16)(t->foot + down);
        if (!valid_tile(r, t, blob)) { trouble = MAP_READ_ERROR; break; }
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
        free(guide);
        g_map.used = used;
        return trouble;
    }
    for (u32 i = 0; i < 16; ++i) s_light[set][i].from = base_of(set)[s_light[set][i].place & 1023u];         /* (as palette_fades does) */
    make_bands(set, base_of(set));
    g_tile_pages.bands[set] = s_bands[set];
    g_map.set[set] = (MapSet){ (s16)record, g_map.ntiles, r->tiles, (u8)page0, (u8)r->pages, tiles, guide };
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
    const MadeTile m = map_recipe(number);
    if (m.what) number = m.a;
    for (u32 i = 0; i < g_map.nsets; ++i) if (number - g_map.set[i].first < g_map.set[i].count) return (s32)i;
    return -1;
}
const TileRecord *map_tile(u32 number)
{
    const u32 k = MAP_TILES - 1u - number;
    if (k < g_map.nmade) return &s_made[k];
    const s32 set = map_tile_set(number);
    return set < 0 ? NULL : &g_map.set[set].tiles[number - g_map.set[set].first];
}

bool map_sea(u32 set, u16 sea[4])
{
    const TileSetRecord *const r = set < g_map.nsets ? tile_set_record((u32)g_map.set[set].record) : NULL;
    for (u32 i = 0; i < 4; ++i) sea[i] = r && r->sea[i] ? (u16)(g_map.set[set].first + r->sea[i] - 1) : 0;
    return sea[0] != 0;
}

bool map_sky(u32 record, u8 sky[SKY_BYTES])
{
    const TileSetRecord *const r = tile_set_record(record);
    FILE *f = r ? storage_open_mode("TILES.BIN", "rb") : NULL;
    const bool ok = f && file_part(f, r->palettes_at + BASE_BYTES + 16 * sizeof(Light) + 4, sky, SKY_BYTES);
    if (f) fclose(f);
    return ok;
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

/* the map is there to be drawn, in the flight that already looks for it at
 * MEM_EXTRA_BASE */
void map_again(void)
{
    g_tile_mask = MAP_TILES - 1u;
    g_map.on = true;
    ++g_map_generation;
}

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
    map_again();
}
u32 map_normals(void) { return MEM_EXTRA_BASE + NORMALS_AT; }
