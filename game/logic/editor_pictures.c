/*
 * logic/editor_pictures.c - small pictures of tiles, structures and units for
 * the Mission Builder's lists (editor_state.h), drawn from their models by the
 * processor: a tile from the south and above, a unit from its front. 64 x 64
 * each, four in a row to a picture of the canvas. A list asks for them one
 * after another, so that turning its page takes no time.
 */
#include "logic/editor_state.h"
#include "logic/editor_kit.h"
#include "logic/port.h"
#include "tile_pages.h"

#include <malloc.h>
#include <stdlib.h>

enum { SIDE = 64, MAP_PICTURE = SHOTS / 4 };        /* pictures 0 to 7 are the lists', 8 and 9 the map */
FILE *storage_open_mode(const char *name, const char *mode);

typedef struct { float x, y, z, u, v, c[3]; } Dot;
typedef struct { u16 *to; float *deep; } Shot;
typedef struct { const u8 *texels; const u16 *palette; u32 row; bool raw; } Skin;

static bool shot_begin(Shot *s, u32 place)
{
    u16 *const room = ek_picture_room(place / 4);
    s->deep = room ? malloc(SIDE * SIDE * sizeof *s->deep) : NULL;
    if (!s->deep) return false;
    s->to = room + SIDE * (place & 3);
    for (u32 i = 0; i < SIDE * SIDE; ++i) s->deep[i] = 1e9f;
    for (u32 y = 0; y < SIDE; ++y) memset(s->to + 4 * SIDE * y, 0, 2 * SIDE);
    return true;
}
static void shot_end(Shot *s, u32 place) { free(s->deep); ek_picture_done(place / 4); }

static void three(const Shot *s, const Dot *a, const Dot *b, const Dot *c, const Skin *skin)
{
    const float whole = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (fabsf(whole) < 0.02f) return;
    const float by = 1 / whole;
    const s32 x0 = AC3_MAX(0, (s32)floorf(AC3_MIN(a->x, AC3_MIN(b->x, c->x)))), x1 = AC3_MIN(SIDE - 1, (s32)ceilf(AC3_MAX(a->x, AC3_MAX(b->x, c->x))));
    const s32 y0 = AC3_MAX(0, (s32)floorf(AC3_MIN(a->y, AC3_MIN(b->y, c->y)))), y1 = AC3_MIN(SIDE - 1, (s32)ceilf(AC3_MAX(a->y, AC3_MAX(b->y, c->y))));
    for (s32 y = y0; y <= y1; ++y) {
        const float py = (float)y + 0.5f;
        for (s32 x = x0; x <= x1; ++x) {
            const float px = (float)x + 0.5f;
            const float j = ((px - a->x) * (c->y - a->y) - (c->x - a->x) * (py - a->y)) * by, k = ((b->x - a->x) * (py - a->y) - (px - a->x) * (b->y - a->y)) * by, i = 1 - j - k;
            if (i < -0.001f || j < -0.001f || k < -0.001f) continue;
            const float z = i * a->z + j * b->z + k * c->z;
            float *const deep = &s->deep[SIDE * y + x];
            if (z > *deep) continue;
            const u32 u = (u32)(i * a->u + j * b->u + k * c->u) & 255u, v = (u32)(i * a->v + j * b->v + k * c->v) & 255u;
            if (skin->row == 64 && (u >= 128 || v >= 128)) continue;
            const u32 colour = skin->palette[skin->texels[skin->row * v + u / 2] >> 4 * (u & 1) & 15];
            if (!colour) continue;
            *deep = z;
            u32 out = 0x8000u;
            for (u32 m = 0; m < 3; ++m) {
                const float lit = skin->raw ? 160 : (i * a->c[m] + j * b->c[m] + k * c->c[m]) * 1.35f;
                const s32 value = (s32)((float)(colour >> 5 * m & 31u) * lit * (1 / 128.0f) + 0.4f);
                out |= (u32)AC3_MIN(value, 31) << 5 * m;
            }
            s->to[4 * SIDE * y + x] = (u16)out;
        }
    }
}

/* ---- tiles ---- */

/* a tile's place (dx, dz: squares) seen from the south, half as high as wide */
static void tile_onto(const Shot *s, u32 tile, float dx, float dz, float scale, float down, float rise)
{
    enum { MANY = 240 };
    TilePolygon *const p = malloc(MANY * sizeof *p);
    const u32 n = p ? map_polygons(tile, p, MANY) : 0;
    for (u32 k = 0; k < n; ++k) {
        const u32 page = p[k].page & 127u;
        const Skin skin = { g_tile_pages.page[page], tile_palette(p[k].clut, 0), 128, p[k].raw };
        if (!skin.texels || !skin.palette) continue;
        Dot d[4];
        for (u32 c = 0; c < 4; ++c) {
            const float x = p[k].at[c][0] + dx * 2048, y = (float)(g_map.level - p[k].at[c][1]), z = p[k].at[c][2] + dz * 2048;
            d[c] = (Dot){ 32 + x * scale, down - z * scale * 0.62f - y * scale * rise, z - y * 0.8f, p[k].uv[c][0], p[k].uv[c][1], { p[k].rgb[c][0], p[k].rgb[c][1], p[k].rgb[c][2] } };
        }
        three(s, &d[0], &d[1], &d[2], &skin);
        if (p[k].corners == 4) three(s, &d[1], &d[3], &d[2], &skin);
    }
    free(p);
}
void shot_tile(u32 place, u32 tile)
{
    Shot s;
    const TileRecord *const t = map_tile(tile);
    if (!t || !shot_begin(&s, place)) return;
    const float high = (float)(g_map.level - t->top);
    const float scale = high > 1500 ? 0.030f * 1500 / AC3_MIN(high, 2600.0f) : 0.030f;
    tile_onto(&s, tile, 0, 0, scale, 63 - 1024 * scale * 0.62f + (high < 300 ? -10 : 0), high > 2600 ? 0.62f * 2600 / high : 0.62f);
    shot_end(&s, place);
}
void shot_kind(u32 place, u8 kind)
{
    const TileKind *const k = land_kind(kind);
    if (k && k->count) shot_tile(place, g_map.set[kind >> 4].first + k->tile[0] - 1u);
}
void shot_stamp(u32 place, u32 set, u32 stamp)
{
    const TileStamp *const t = &g_map.set[set].guide->stamp[stamp];
    static u16 *s_map;                              /* one set's own map, for a list of its structures */
    static u32 s_of = ~0u;
    Shot s;
    if (!s_map) s_map = malloc(2 * MAP_CELLS);
    if (!s_map) return;
    const s32 record = g_map.set[set].record;
    const u32 of = (g_map.born << 12) + (u32)(record * 16) + set;
    if (s_of != of) { if (!map_read_grid((u32)record, set, s_map)) return; s_of = of; }
    if (!shot_begin(&s, place)) return;
    const u32 w = AC3_MIN(t->w, 24u), h = AC3_MIN(t->h, 24u), n = AC3_MAX(w, h);       /* (as much of it as the hand takes) */
    const u32 dx = (t->w - w) / 2, dz = (t->h - h) / 2;
    const float scale = 0.029f / (float)n;
    for (u32 j = 0; j < h; ++j) for (u32 i = 0; i < w; ++i) {
        const u32 tile = s_map[256 * (t->z + dz + j) + t->x + dx + i];
        if (tile) tile_onto(&s, tile, (float)i - (float)(w - 1) / 2, (float)j - (float)(h - 1) / 2, scale, 36, 0.62f);
    }
    shot_end(&s, place);
}

/* ---- units ---- */

void shot_unit(u32 place, u32 model, u8 side)
{
    const UnitModel *const m = unit_model(model);
    if (!unit_record_valid(m)) return;
    u8 *const file = unit_picture(model);
    const u32 size = 8192u * m->squares;
    u8 *const skin = file ? memalign(64, size + 256) : NULL;
    FILE *const f = skin ? storage_open_mode("UNITS.BIN", "rb") : NULL;
    Shot s;
    const bool ok = f && !fseek(f, (long)m->texture_at, SEEK_SET) && fread(skin, 1, size, f) == size &&
                    !fseek(f, (long)m->palettes_at, SEEK_SET) && fread(skin + size, 32, m->palettes, f) == m->palettes;
    if (f) fclose(f);
    if (ok && shot_begin(&s, place)) {
        const bool flies = m->kind != UNIT_STANDS;
        const u8 *const own = file + m->detail_at[0];
        const u32 *const w = (const u32 *)(const void *)own;
        const u8 *const vertices = own + (flies ? w[3] : w[1]);
        const u32 count = *(const u32 *)(const void *)vertices;
        float (*const at)[3] = malloc(AC3_MAX(count, 1u) * sizeof *at);
        float lo[3] = { 1e9f, 1e9f, 1e9f }, hi[3] = { -1e9f, -1e9f, -1e9f };
        const float turn = 2.55f, tilt = 0.5f, sn = sinf(turn), cs = cosf(turn), st = sinf(tilt), ct = cosf(tilt);
        for (u32 i = 0; at && i < count; ++i) {
            const s16 *const three_of = (const s16 *)(const void *)(vertices + 4 + 20 * (i / 3)), *const xy = three_of + 2 * (i % 3);
            const float x = xy[0], y = xy[1], z = three_of[6 + i % 3];
            at[i][0] = x * cs + z * sn;
            const float away = z * cs - x * sn;
            at[i][1] = y * ct - away * st; at[i][2] = away * ct + y * st;
            for (u32 k = 0; k < 2; ++k) { lo[k] = AC3_MIN(lo[k], at[i][k]); hi[k] = AC3_MAX(hi[k], at[i][k]); }
        }
        const float scale = 58 / AC3_MAX(AC3_MAX(hi[0] - lo[0], hi[1] - lo[1]), 1);
        const u32 lists[2] = { flies ? w[5] : w[3], flies ? w[6] : w[4] };
        const u32 strides[2] = { flies ? 32 : 36, flies ? 36 : 48 }, uv[2] = { 20, flies ? 24 : 20 }, index[2] = { flies ? 4 : 16, flies ? 4 : 16 };
        for (u32 l = 0; at && l < 2; ++l) {
            if (!lists[l]) continue;
            const u8 *q = own + lists[l] + 4;
            for (u32 n = *(const u32 *)(const void *)(own + lists[l]); n; --n, q += strides[l]) {
                const u32 *const t = (const u32 *)(const void *)(q + uv[l]);
                const u32 corners = flies && !l ? 3 : 4;
                const u32 texel[4] = { t[0] & 0xFFFF, t[1] & 0xFFFF, t[2] & 0xFFFF, t[2] >> 16 };
                Dot d[4];
                bool fine = true;
                for (u32 c = 0; c < corners; ++c) fine &= q[index[l] + c] < count;
                if (!fine) continue;
                for (u32 c = 0; c < corners; ++c) {
                    const float *const p = at[q[index[l] + c]];
                    d[c] = (Dot){ 32 + (p[0] - (lo[0] + hi[0]) / 2) * scale, 32 + (p[1] - (lo[1] + hi[1]) / 2) * scale, p[2], (float)(texel[c] & 255), (float)(texel[c] >> 8), { 0 } };
                }
                /* lit from the upper left of whoever looks */
                const float *const a = at[q[index[l]]], *const b = at[q[index[l] + 1]], *const c = at[q[index[l] + 2]];
                const float e[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] }, g[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };
                const float no[3] = { e[1] * g[2] - e[2] * g[1], e[2] * g[0] - e[0] * g[2], e[0] * g[1] - e[1] * g[0] };
                const float length = sqrtf(no[0] * no[0] + no[1] * no[1] + no[2] * no[2]);
                const float lit = 88 + 90 * (length > 0 ? fabsf(no[0] * 0.3f + no[1] * 0.75f + no[2] * 0.6f) / length : 0);
                for (u32 k = 0; k < corners; ++k) d[k].c[0] = d[k].c[1] = d[k].c[2] = lit;
                const Skin look = { skin, (const u16 *)(const void *)(skin + size + 32 * (t[0] >> 16 & 7)), m->squares == 4 ? 128 : 64, false };
                three(&s, &d[0], &d[1], &d[2], &look);
                if (corners == 4) three(&s, &d[1], &d[3], &d[2], &look);
            }
        }
        free(at);
        shot_end(&s, place);
    }
    (void)side;
    free(skin); free(file);
}

void shot_draw(u32 place, s32 x, s32 y, s32 size) { ek_picture(place / 4, (s32)(SIDE * (place & 3)), 0, SIDE, SIDE, x, y, size, size, 128); }

/* ---- the whole map ---- */

static bool s_map_ready;
void shots_clear(void) { s_map_ready = false; }
void shot_map(void)
{
    u16 *const half[2] = { ek_picture_room(MAP_PICTURE), ek_picture_room(MAP_PICTURE + 1) };
    const u16 *const grid = map_grid();
    u16 *const colour = malloc(2 * MAP_TILES);
    if (half[0] && half[1] && grid && colour) {
        /* a night's map is dark and every map's colours are close: brighter and stronger, for a map to read */
        u32 bright = 0;
        for (u32 at = 0; at < 65536; at += 7) {
            const TileRecord *const t = map_tile(grid[at]);
            if (t) bright = AC3_MAX(bright, (u32)t->rgb[0] + t->rgb[1] + t->rgb[2]);
        }
        const s32 gain = AC3_CLAMP(256 * 480 / (s32)(bright + 1), 256, 640);
        for (u32 n = 0; n < MAP_TILES; ++n) {
            const TileRecord *const t = map_tile(n);
            const s32 grey = t ? (t->rgb[0] + t->rgb[1] + t->rgb[2]) / 3 : 0;
            u32 out = 0x8000u;
            for (u32 k = 0; t && k < 3; ++k) {
                const s32 high = AC3_CLAMP((g_map.level - t->top) / 40, 0, 40);
                out |= (u32)AC3_CLAMP(((grey + ((s32)t->rgb[k] - grey) * 7 / 4) * gain / 256 + high) >> 3, 1, 31) << 5 * k;
            }
            colour[n] = t ? (u16)out : 0x8000u;
        }
        for (u32 y = 0; y < 128; ++y) for (u32 x = 0; x < 128; ++x)
            half[y >> 6][256 * (y & 63) + x] = colour[grid[512 * (127 - y) + 2 * x]];
        ek_picture_done(MAP_PICTURE); ek_picture_done(MAP_PICTURE + 1);
        s_map_ready = true;
    }
    free(colour);
}
void shot_map_draw(s32 x, s32 y, s32 size)
{
    if (!s_map_ready) return;
    ek_picture(MAP_PICTURE, 0, 0, 128, 64, x, y, size, size / 2, 128);
    ek_picture(MAP_PICTURE + 1, 0, 0, 128, 64, x, y + size / 2, size, size / 2, 128);
}
