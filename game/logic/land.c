/*
 * logic/land.c - which tile goes beside which (land.h).
 *
 * The game's maps are laid by a rule that can be read off them
 * (tools/ac3lib/tile_guide.py): a tile has a kind of ground at each of its
 * four corners, and twelve tiles take one kind into another. So the map of a
 * coast is no more than what each corner of the squares is, and the tiles
 * follow: one of the game's that has these four corners, or one turned, or
 * for two grounds that never met on the disc a border made of both
 * (tile_sets.c, map_made).
 *
 * Where a kind cannot lie beside another, what does lie between them comes
 * between: a hill rises from the shore by the steps the game has for it.
 *
 * A city's squares are all of one kind, and streets and motorways run across
 * them: there the game's own map says which tile was seen beside which
 * (city_learn), and each square takes one that goes with what lies about it.
 */
#include "logic/land.h"
#include "logic/port.h"

#include <malloc.h>
#include <stdlib.h>

enum { IDS = 128, MADE_COST = 6 };
typedef struct { u16 key, tile; u8 often; } Fit;    /* key: the kinds of its set at its corners, four bits each */
enum { CITY_MOST = 250, CITY_WORDS = 8 };
typedef struct {
    u8  n, at[512];                                 /* its tiles; of a tile of the set, its place among them + 1 */
    u16 tile[CITY_MOST], weight[CITY_MOST];
    u8  part[CITY_MOST];                            /* 1: high-rises, 2: what has open ground beside it on the map, else 0 */
    u32 right[CITY_MOST][CITY_WORDS], below[CITY_MOST][CITY_WORDS];     /* a bit for each that may lie to the right of it (x + 1), below it (z + 1) */
} City;
static struct {
    City *city[TILE_SETS];
    Fit *fit[TILE_SETS];
    u16 fits[TILE_SETS];
    u8  next[IDS][IDS];                             /* from one kind to another: the first on the way */
    u8  native[IDS][IDS];                           /* 7: the game has tiles (turned ones too) for it */
    u8  kind[IDS];
    u32 kinds;
} *s_l;

static int by_key(const void *a, const void *b)
{
    const Fit *const x = a, *const y = b;
    return x->key != y->key ? (int)x->key - y->key : (int)x->tile - y->tile;
}
void land_forget(void)
{
    if (!s_l) return;
    for (u32 i = 0; i < TILE_SETS; ++i) { free(s_l->fit[i]); free(s_l->city[i]); }
    free(s_l);
    s_l = NULL;
}
const TileKind *land_kind(u8 kind)
{
    const u32 set = kind >> 4;
    const TileGuide *const g = kind < IDS && set < g_map.nsets ? g_map.set[set].guide : NULL;
    return g && (kind & 15u) < g->kinds ? &g->kind[kind & 15u] : NULL;
}
u8 land_sea(void)
{
    for (u32 set = 0; set < g_map.nsets; ++set)
        for (u32 k = 0; k < g_map.set[set].guide->kinds; ++k) if (g_map.set[set].guide->kind[k].group == TG_SEA) return (u8)(16 * set + k);
    return NO_KIND;
}
static s32 height_of(u8 kind)                       /* above the map's sea */
{
    const TileKind *const k = land_kind(kind);
    return k ? tile_set_record((u32)g_map.set[kind >> 4].record)->level - k->high : 0;
}
static bool wet(u8 kind) { const TileKind *const k = land_kind(kind); return k && k->group == TG_SEA; }

/* Which of a set's city tiles lie beside which on the game's map. Of a small
 * city that is not all that would go: where one was seen beside another, and
 * others were seen with both, those go together too. */
static void city_learn(u32 set)
{
    const MapSet *const m = &g_map.set[set];
    const TileGuide *const g = m->guide;
    u32 kind = 0;
    while (kind < g->kinds && g->kind[kind].group != TG_CITY) ++kind;
    if (kind == g->kinds) return;
    City *const c = calloc(1, sizeof *c);
    u16 *const grid = malloc(2 * 65536);
    for (u32 t = 0; c && t < m->count && c->n < CITY_MOST; ++t) {
        const TileNote *const o = &g->note[t];
        const bool built = o->group == TG_CITY || o->group == TG_TOWERS || o->group == TG_INDUSTRY || o->group == TG_ROADS;
        if (!built || !o->often || o->corner[0] != kind || o->corner[1] != kind || o->corner[2] != kind || o->corner[3] != kind) continue;
        c->tile[c->n] = (u16)(m->first + t);
        c->at[t] = ++c->n;
    }
    if (!c || !grid || c->n < 8 || !map_read_grid((u32)m->record, set, grid)) { free(c); free(grid); return; }
    u32 (*const met)[2] = calloc(c->n, sizeof *met);            /* neighbours, and those of them that are the city's */
    for (u32 i = 0; i < 65536; ++i) {
        const u32 a = grid[i] ? c->at[(grid[i] - m->first) & 511] : 0;
        for (u32 way = 0; way < 2; ++way) {
            if (way ? i >= 65280 : (i & 255) == 255) continue;
            const u32 o = grid[i + (way ? 256 : 1)], b = o ? c->at[(o - m->first) & 511] : 0;
            if (met && a) { ++met[a - 1][0]; met[a - 1][1] += b != 0; }
            if (met && b) { ++met[b - 1][0]; met[b - 1][1] += a != 0; }
            if (a && b) (way ? c->below : c->right)[a - 1][(b - 1) >> 5] |= 1u << ((b - 1) & 31);
        }
    }
    for (u32 way = 0; way < 2 && c->n <= 64; ++way) {
        u32 (*const p)[CITY_WORDS] = way ? c->below : c->right, more[64][2] = { { 0 } };
        for (u32 a = 0; a < c->n; ++a) {
            u16 ways[64] = { 0 };
            for (u32 d = 0; d < c->n; ++d) {
                const u32 both = (u32)__builtin_popcount(p[a][0] & p[d][0]) + (u32)__builtin_popcount(p[a][1] & p[d][1]);
                for (u32 b = 0; both && b < c->n; ++b) if (p[d][b >> 5] >> (b & 31) & 1u) ways[b] += (u16)both;
            }
            for (u32 b = 0; b < c->n; ++b) if (ways[b] >= 4) more[a][b >> 5] |= 1u << (b & 31);
        }
        for (u32 a = 0; a < c->n; ++a) { p[a][0] |= more[a][0]; p[a][1] |= more[a][1]; }
    }
    /* what is seldom there, or stands at the city's edge, comes seldom */
    for (u32 a = 0; a < c->n; ++a) {
        const float in = met && met[a][0] ? (float)met[a][1] / (float)met[a][0] : 1.0f;
        const TileNote *const o = &g->note[c->tile[a] - m->first];
        c->weight[a] = (u16)(24 + 60 * sqrtf((float)o->often) * in * in);
        c->part[a] = in < 0.86f ? 2 : o->group == TG_TOWERS;
        if (o->group == TG_ROADS) c->weight[a] /= 4;                    /* (one that has begun goes on by itself) */
    }
    free(met); free(grid);
    s_l->city[set] = c;
}

bool land_learn(void)
{
    land_forget();
    s_l = calloc(1, sizeof *s_l);
    if (!s_l) return false;
    for (u32 set = 0; set < g_map.nsets; ++set) {
        const TileGuide *const g = g_map.set[set].guide;
        Fit *const f = s_l->fit[set] = malloc(g_map.set[set].count * sizeof *f);
        if (!f) { land_forget(); return false; }
        u32 n = 0;
        for (u32 t = 0; t < g_map.set[set].count; ++t) {
            const u8 *const c = g->note[t].corner;
            if (!g->note[t].often || c[0] == NO_KIND || c[1] == NO_KIND || c[2] == NO_KIND || c[3] == NO_KIND) continue;
            f[n++] = (Fit){ (u16)(c[0] | c[1] << 4 | c[2] << 8 | c[3] << 12), (u16)(g_map.set[set].first + t), g->note[t].often };
            for (u32 i = 0; i < 4; ++i) for (u32 j = 0; j < 4; ++j) {
                if (c[i] == c[j]) continue;
                u32 a = 0, b = 0;
                for (u32 k = 0; k < 4; ++k) { a += c[k] == c[i]; b += c[k] == c[j]; }
                if (a + b == 4 && !(a == 2 && (c[0] == c[3]))) s_l->native[16 * set + c[i]][16 * set + c[j]] |= (u8)(1u << (b - 1));
            }
        }
        qsort(f, n, sizeof *f, by_key);
        s_l->fits[set] = (u16)n;
        for (u32 k = 0; k < g->kinds; ++k) s_l->kind[s_l->kinds++] = (u8)(16 * set + k);
    }
    for (u32 i = 1; i < s_l->kinds; ++i)            /* the seas, then by height */
        for (u32 j = i; j; --j) {
            u8 *const a = &s_l->kind[j - 1], *const b = &s_l->kind[j];
            if (wet(*a) == wet(*b) ? height_of(*a) <= height_of(*b) : wet(*a)) break;
            const u8 was = *a; *a = *b; *b = was;
        }
    /* the ways: over the game's own borders where there are any, at most a few of them before one is made */
    u8 (*const far)[IDS] = malloc(IDS * IDS);
    if (!far) { land_forget(); return false; }
    for (u32 a = 0; a < IDS; ++a) for (u32 b = 0; b < IDS; ++b) {
        far[a][b] = a == b ? 0 : s_l->native[a][b] == 7 && s_l->native[b][a] == 7 ? 1 : (wet((u8)a) && wet((u8)b)) ? 1 : MADE_COST;
        s_l->next[a][b] = (u8)b;
    }
    for (u32 k = 0; k < s_l->kinds; ++k) for (u32 i = 0; i < s_l->kinds; ++i) {
        const u8 m = s_l->kind[k], a = s_l->kind[i];
        if (far[a][m] >= MADE_COST) continue;
        for (u32 j = 0; j < s_l->kinds; ++j) {
            const u8 b = s_l->kind[j];
            if (far[a][m] + far[m][b] < far[a][b]) { far[a][b] = (u8)(far[a][m] + far[m][b]); s_l->next[a][b] = s_l->next[a][m]; }
        }
    }
    free(far);
    for (u32 set = 0; set < g_map.nsets; ++set) city_learn(set);
    return true;
}
u32 land_kinds(u8 *kinds, u32 most)
{
    const u32 n = s_l ? AC3_MIN(most, s_l->kinds) : 0;
    if (n) memcpy(kinds, s_l->kind, n);
    return n;
}
bool land_has_rule(u32 set)
{
    if (!s_l || set >= g_map.nsets) return false;
    for (u32 a = 16 * set; a < 16 * set + 16; ++a) for (u32 b = 16 * set; b < a; ++b) if (s_l->native[a][b] == 7 && s_l->native[b][a] == 7) return true;
    return false;
}

/* ---- one square ---- */

static u32 mix(u32 h) { h ^= h >> 16; h *= 0x7FEB352Du; h ^= h >> 15; h *= 0x846CA68Bu; return h ^ h >> 16; }
static u32 chance(s32 x, s32 z, u32 seed) { return mix((u32)x * 0x9E3779B1u ^ (u32)z * 0x85EBCA77u ^ seed); }

static const u16 *s_lay;                            /* the map the tiles go to: what lies there already */
static u32 city_there(const City *c, u32 first, s32 x, s32 z)
{
    const u32 t = s_lay && (u32)x < 256 && (u32)z < 256 ? s_lay[256 * z + x] : 0;
    return t >= first && t < first + 512 ? c->at[t - first] : 0;
}
#define CAN(p, a, b) ((p)[(a) - 1][((b) - 1) >> 5] >> (((b) - 1) & 31) & 1u)
static float waves(float x, float z, u32 seed, float size, u32 octaves);
static u16 city_tile(const City *c, u32 set, s32 x, s32 z, u32 at, u32 seed)
{
    const u32 first = g_map.set[set].first;
    const u32 left = city_there(c, first, x - 1, z), right = city_there(c, first, x + 1, z), over = city_there(c, first, x, z - 1),
              under = city_there(c, first, x, z + 1), next = right ? 0 : city_there(c, first, x + 1, z - 1);
    u8 near[CITY_MOST] = { 0 }, good[CITY_MOST];
    for (s32 dz = -3; dz <= 3; ++dz) for (s32 dx = -3; dx <= 3; ++dx) {
        const u32 t = AC3_ABS(dx) + AC3_ABS(dz) < 5 ? city_there(c, first, x + dx, z + dz) : 0;
        if (t) near[t - 1] = 1;
    }
    u32 best = 0, all = 0;
    for (u32 t = 1; t <= c->n; ++t) {
        u32 fits = (!left || CAN(c->right, left, t)) + (!right || CAN(c->right, t, right)) + (!over || CAN(c->below, over, t)) + (!under || CAN(c->below, t, under));
        fits *= 2;
        if (next) for (u32 k = 0; k < CITY_WORDS; ++k) if (c->right[t - 1][k] & c->below[next - 1][k]) { ++fits; break; }  /* (and leaves something for the square after it) */
        good[t - 1] = (u8)fits;
        best = AC3_MAX(best, fits);
    }
    /* it has parts: here the high-rises, there none; open ground in few places */
    const float high = waves((float)x, (float)z, seed ^ 0xD157u, 28, 2), open = waves((float)x, (float)z + 300, seed ^ 0x09E4u, 24, 2);
    const u32 some[3] = { high > 0.60f ? 10 : 32, high > 0.60f ? 80 : high > 0.46f ? 24 : 5, open > 0.68f ? 32 : 1 };
    u32 share[CITY_MOST];
    for (u32 t = 0; t < c->n; ++t) {
        share[t] = good[t] == best ? c->weight[t] * some[c->part[t]] : 0;
        if (near[t]) share[t] = (share[t] + 23) / 24;                   /* (not again so soon) */
        all += share[t];
    }
    at %= all;
    for (u32 t = 0; t < c->n; ++t) { if (at < share[t]) return c->tile[t]; at -= share[t]; }
    return c->tile[0];
}

u16 land_city(u16 tile, const u16 *grid, s32 x, s32 z, u32 seed)
{
    for (u32 set = 0; s_l && set < g_map.nsets; ++set) {
        const u32 first = g_map.set[set].first;
        const City *const c = s_l->city[set];
        if (!c || tile < first || tile >= first + g_map.set[set].count) continue;
        const u8 group = g_map.set[set].guide->note[tile - first].group;
        s16 mine[4], its[4];
        map_corners(tile, mine); map_corners(c->tile[0], its);          /* (one its map does without will do, or one of its edge) */
        bool level = false;
        for (u32 k = 0; k < 4; ++k) level |= mine[k] == its[k];
        if ((group != TG_CITY && group != TG_TOWERS && group != TG_INDUSTRY) || !level) return 0;
        s_lay = grid;
        return city_tile(c, set, x, z, chance(x, z, seed), seed);
    }
    return 0;
}

static u16 level_tile(u8 kind, s32 x, s32 z, u32 seed)
{
    const u32 set = kind >> 4;
    const TileKind *const k = land_kind(kind);
    if (!k) return 0;
    const u16 first = g_map.set[set].first;
    u16 sea[4];
    if (k->group == TG_SEA && map_sea(set, sea)) return sea[(z & 1) * 2 + (x & 1)];
    const u32 at = chance(x, z, seed);
    if (k->group == TG_CITY && s_l->city[set]) return city_tile(s_l->city[set], set, x, z, at, seed);
    if (k->swatch) {                                /* as the game lays it, square by square */
        const u32 n = k->swatch & 255u;
        const u16 *const lies = g_map.set[set].guide->swatch[kind & 15u];
        u16 t = lies[n * ((u32)z % n) + (u32)x % n];
        /* (what is not its usual tile there is a pool or a clearing: not in every piece of it) */
        if (n == SWATCH && !(k->swatch & SWATCH_UNEVEN) && (chance(x >> 4, z >> 4, seed ^ 0x1A6Eu) & 3u)) {
            u32 many = 0;
            const u32 px = (u32)x & 3u, pz = (u32)z & 3u;
            u16 usual = t;
            for (u32 a = 0; a < 16; ++a) {
                const u16 one = lies[n * (pz + (a & 12u)) + px + 4 * (a & 3u)];
                u32 same = 0;
                for (u32 b = 0; b < 16; ++b) same += lies[n * (pz + (b & 12u)) + px + 4 * (b & 3u)] == one;
                if (same > many) { many = same; usual = one; }
            }
            t = usual;
        }
        if (t) return (u16)(first + t - 1);
    }
    return k->count ? (u16)(first + k->tile[at % k->count] - 1) : 0;
}
static u16 pick(u32 set, u32 key, u32 at)
{
    const Fit *const f = s_l->fit[set];
    s32 lo = 0, hi = s_l->fits[set];
    while (lo < hi) { const s32 mid = (lo + hi) >> 1; if (f[mid].key < key) lo = mid + 1; else hi = mid; }
    u32 all = 0;
    s32 end = lo;
    while (end < s_l->fits[set] && f[end].key == key) all += f[end++].often;
    if (!all) return 0;
    for (at %= all; at >= f[lo].often; ++lo) at -= f[lo].often;
    return f[lo].tile;
}
/* the tile that is all of a kind with the fewest polygons: what a border is cut from */
static u16 plain_tile(u8 kind)
{
    const TileKind *const k = land_kind(kind);
    u16 best = 0;
    for (u32 i = 0; k && i < k->count; ++i) {
        const u16 t = (u16)(g_map.set[kind >> 4].first + k->tile[i] - 1);
        if (!best || map_tile(t)->quads < map_tile(best)->quads) best = t;
    }
    return best;
}
static u16 border_tile(u8 kind, s32 x, s32 z, u32 seed)
{
    const TileKind *const k = land_kind(kind);
    return k && (k->swatch & SWATCH_UNEVEN) ? level_tile(kind, x, z, seed) : plain_tile(kind);   /* (uneven: it has to be what lies there) */
}
/* A tile with these kinds at its corners (x + 2 z); 0: there is none and none can be made. */
static u16 fitting(const u8 c[4], s32 x, s32 z, u32 seed)
{
    if (c[0] == c[1] && c[0] == c[2] && c[0] == c[3]) return level_tile(c[0], x, z, seed);
    const u32 at = chance(x, z, seed ^ 0x55u), set = c[0] >> 4;
    if (set == c[1] >> 4 && set == c[2] >> 4 && set == c[3] >> 4 && set < g_map.nsets) {
        const u16 own = pick(set, (c[0] & 15u) | (c[1] & 15u) << 4 | (c[2] & 15u) << 8 | (u32)(c[3] & 15u) << 12, at);
        if (own) return own;
        /* turned: its corner c comes to lie at (z, -x) */
        for (u32 how = 1; how < 8; ++how) {
            u32 key = 0;
            for (u32 k = 0; k < 4; ++k) {
                s32 px = k & 1 ? 1 : -1, pz = k & 2 ? 1 : -1;
                if (how & TURN_MIRROR) px = -px;
                for (u32 t = how & 3u; t; --t) { const s32 was = px; px = pz; pz = -was; }
                key |= (u32)(c[(px > 0) + 2 * (pz > 0)] & 15u) << 4 * k;
            }
            const u16 t = pick(set, key, at);
            const u32 made = t ? map_made((MadeTile){ MADE_TURNED, (u8)how, t, 0 }) : 0;
            if (made) return (u16)made;
        }
    }
    u8 a = c[0], b = NO_KIND;                       /* two grounds: a border of our own */
    for (u32 k = 1; k < 4; ++k) if (c[k] != a) { b = c[k]; break; }
    if (wet(a) && wet(b)) return level_tile(a, x, z, seed);
    if (a > b) { const u8 was = a; a = b; b = was; }
    u32 which = 0;
    for (u32 k = 0; k < 4; ++k) which |= (u32)(c[k] == b) << k;
    const u16 one = border_tile(a, x, z, seed), two = border_tile(b, x, z, seed);
    return one && two ? (u16)map_made((MadeTile){ MADE_BORDER, (u8)which, one, two }) : 0;
}

/* ---- corners ---- */

/* A piece of the map as its corners: w x h of them from (x, z) on */
typedef struct { s32 x, z, w, h; u8 *kind, *set; } Field;          /* set: 0 as it was, 1 made to fit, 2 wanted */
#define AT(f, i, j) ((f)->w * (j) + (i))

static u8 corner_there(const u16 *grid, s32 x, s32 z)
{
    for (u32 k = 0; k < 4; ++k) {                   /* the four squares that meet here: the corner nearest to it of each */
        const s32 tx = x - (s32)(k & 1), tz = z - (s32)(k >> 1);
        u8 c[4];
        if ((u32)tx > 255 || (u32)tz > 255 || !grid[256 * tz + tx]) continue;
        map_note(grid[256 * tz + tx], c);
        if (c[k] != NO_KIND) return c[k];
    }
    return NO_KIND;
}
static bool field_make(Field *f, const u16 *grid, s32 x0, s32 z0, s32 x1, s32 z1)
{
    f->x = AC3_MAX(x0, 0); f->z = AC3_MAX(z0, 0); f->w = AC3_MIN(x1, 256) - f->x + 1; f->h = AC3_MIN(z1, 256) - f->z + 1;
    if (f->w < 2 || f->h < 2 || !(f->kind = malloc((u32)(2 * f->w * f->h)))) return false;
    f->set = f->kind + f->w * f->h;
    memset(f->set, 0, (u32)(f->w * f->h));
    for (s32 j = 0; j < f->h; ++j) for (s32 i = 0; i < f->w; ++i) f->kind[AT(f, i, j)] = corner_there(grid, f->x + i, f->z + j);
    return true;
}
static bool direct(u8 a, u8 b) { return a == b || s_l->next[a][b] == b; }

/* From the wanted corners outward: what cannot lie beside them gives way. */
static void settle(Field *f)
{
    const u32 n = (u32)(f->w * f->h);
    u16 *const queue = malloc(2 * n * sizeof *queue);
    if (!queue) return;
    u32 from = 0, to = 0;
    for (u32 i = 0; i < n; ++i) if (f->set[i] == 2) queue[to++] = (u16)i;
    while (from < to) {
        const s32 at = queue[from++], i = at % f->w, j = at / f->w;
        for (s32 dj = -1; dj <= 1; ++dj) for (s32 di = -1; di <= 1; ++di) {
            const s32 x = i + di, z = j + dj;
            if ((!di && !dj) || x < 0 || z < 0 || x >= f->w || z >= f->h) continue;
            const s32 o = AT(f, x, z);
            const u8 mine = f->kind[at], other = f->kind[o];
            if (other == NO_KIND || f->set[o] == 2 || direct(mine, other)) continue;
            if (to >= 2 * n) continue;
            f->kind[o] = s_l->next[mine][other];
            f->set[o] = 1;
            queue[to++] = (u16)o;
        }
    }
    /* Squares of three grounds, or of two that lie across: the odd corner gives way. */
    for (u32 turn = 0; turn < 6; ++turn) {
        bool any = false;
        for (s32 j = 0; j + 1 < f->h; ++j) for (s32 i = 0; i + 1 < f->w; ++i) {
            const s32 at[4] = { AT(f, i, j), AT(f, i + 1, j), AT(f, i, j + 1), AT(f, i + 1, j + 1) };
            u8 c[4];
            bool known = true;
            for (u32 k = 0; k < 4; ++k) known &= (c[k] = f->kind[at[k]]) != NO_KIND;
            if (!known) continue;
            const bool across = c[0] == c[3] && c[1] == c[2] && c[0] != c[1];
            u32 kinds = 1;
            for (u32 k = 1; k < 4; ++k) { bool seen = false; for (u32 m = 0; m < k; ++m) seen |= c[m] == c[k]; kinds += !seen; }
            if (kinds < 3 && !across) continue;
            /* the corner least wanted takes the kind of the most wanted beside it */
            u32 weak = 0, strong = 0;
            for (u32 k = 1; k < 4; ++k) {
                if (f->set[at[k]] < f->set[at[weak]]) weak = k;
                if (f->set[at[k]] > f->set[at[strong]]) strong = k;
            }
            if (f->set[at[weak]] == 2) {            /* (all wanted: whatever is lower) */
                for (u32 k = 0; k < 4; ++k) if (height_of(c[k]) > height_of(c[weak])) weak = k;
                for (u32 k = 0; k < 4; ++k) if (height_of(c[k]) < height_of(c[strong])) strong = k;
            }
            if (c[weak] == c[strong]) for (u32 k = 0; k < 4; ++k) if (c[k] != c[strong] && f->set[at[k]] < 2) weak = k;
            if (c[weak] == c[strong]) continue;
            {                                       /* (or another that goes better with what is about it) */
                const s32 wx = at[weak] % f->w, wz = at[weak] / f->w;
                u8 best = c[strong];
                u32 least = ~0u;
                for (u32 m = 0; m < 4; ++m) {
                    const u8 k = c[(strong + m) & 3];
                    if (k == c[weak]) continue;
                    u32 cost = 0;
                    for (s32 dz = -1; dz <= 1; ++dz) for (s32 dx = -1; dx <= 1; ++dx) {
                        if (wx + dx < 0 || wz + dz < 0 || wx + dx >= f->w || wz + dz >= f->h || (!dx && !dz)) continue;
                        const u8 o = f->kind[AT(f, wx + dx, wz + dz)];
                        cost += o == NO_KIND || o == k ? 0 : direct(k, o) && s_l->native[k][o] == 7 ? 1 : 6;
                    }
                    if (cost < least) { least = cost; best = k; }
                }
                f->kind[at[weak]] = best;
            }
            if (!f->set[at[weak]]) f->set[at[weak]] = 1;
            any = true;
        }
        if (!any) break;
    }
    free(queue);
}
/* the squares a changed corner touches */
static void relay(const Field *f, const u16 *grid, u32 seed, LandPut put, bool whole)
{
    s_lay = grid;
    for (s32 j = 0; j + 1 < f->h; ++j) for (s32 i = 0; i + 1 < f->w; ++i) {
        const s32 at[4] = { AT(f, i, j), AT(f, i + 1, j), AT(f, i, j + 1), AT(f, i + 1, j + 1) };
        u8 c[4], there[4];
        bool touched = whole;
        u8 some = NO_KIND;
        for (u32 k = 0; k < 4; ++k) { c[k] = f->kind[at[k]]; touched |= f->set[at[k]] != 0; if (c[k] != NO_KIND && (some == NO_KIND || f->set[at[k]] == 2)) some = c[k]; }
        const s32 x = f->x + i, z = f->z + j;
        if (!touched || some == NO_KIND) continue;
        const u16 was = grid[256 * z + x];
        map_note(was, there);
        if (was && !memcmp(there, c, 4)) continue;  /* (it fits already) */
        for (u32 k = 0; k < 4; ++k) if (c[k] == NO_KIND) c[k] = some;
        const u16 tile = fitting(c, x, z, seed);
        if (tile && tile != was) put((u32)(256 * z + x), tile);
    }
}

void land_paint(const u16 *grid, s32 cx, s32 cz, float radius, u8 kind, u32 seed, LandPut put)
{
    const s32 r = (s32)radius + 1, margin = 9;
    Field f;
    if (!s_l || !land_kind(kind) || !field_make(&f, grid, cx - r - margin, cz - r - margin, cx + r + margin, cz + r + margin)) return;
    for (s32 j = 0; j < f.h; ++j) for (s32 i = 0; i < f.w; ++i) {
        const s32 dx = f.x + i - cx, dz = f.z + j - cz;
        if ((float)(dx * dx + dz * dz) > radius * radius + 0.3f) continue;
        f.kind[AT(&f, i, j)] = kind;
        f.set[AT(&f, i, j)] = 2;
    }
    settle(&f);
    relay(&f, grid, seed, put, false);
    free(f.kind);
}

/* A tile with things on it (a base, a runway) says of no corner what it is. It
 * stands on the land of its place that is as high as its foot; one with water in
 * it stays as it is, a quay needs no shore. */
static u8 ground_under(u32 tile)
{
    const MadeTile made = map_recipe(tile);
    if (made.what == MADE_TURNED) tile = made.a;
    const TileRecord *const t = map_tile(tile);
    u8 best = NO_KIND;
    s32 least = 400;
    if (!t || t->water > 12) return best;
    for (u32 set = 0; set < g_map.nsets; ++set) {
        const u32 first = g_map.set[set].first;
        if (tile < first || tile >= first + g_map.set[set].count) continue;
        for (u32 k = 0; k < 16; ++k) {
            const TileKind *const kind = land_kind((u8)(16 * set + k));
            const TileRecord *const r = kind && kind->group != TG_SEA ? map_tile(first + kind->tile[0] - 1u) : NULL;
            const s32 away = r ? abs(r->foot - t->foot) : least;
            if (away < least) { least = away; best = (u8)(16 * set + k); }
        }
    }
    return best;
}
void land_edges(const u16 *grid, s32 x, s32 z, s32 w, s32 h, u32 seed, LandPut put)
{
    const s32 margin = 9;
    Field f;
    if (!s_l || !field_make(&f, grid, x - margin, z - margin, x + w + margin, z + h + margin)) return;
    for (s32 j = 0; j <= h; ++j) for (s32 i = 0; i <= w; ++i) {
        if (i && j && i < w && j < h) continue;
        const s32 gx = AC3_MIN(x + i, x + w - 1), gz = AC3_MIN(z + j, z + h - 1), fx = x + i - f.x, fz = z + j - f.z;
        u8 c[4];
        if ((u32)gx > 255 || (u32)gz > 255 || fx < 0 || fz < 0 || fx >= f.w || fz >= f.h) continue;
        map_note(grid[256 * gz + gx], c);
        u8 k = c[(x + i > gx) + 2 * (z + j > gz)];
        if (k == NO_KIND) k = ground_under(grid[256 * gz + gx]);
        if (k == NO_KIND) continue;
        f.kind[AT(&f, fx, fz)] = k;
        f.set[AT(&f, fx, fz)] = 2;
    }
    settle(&f);
    s_lay = grid;
    for (s32 j = 0; j <= h; ++j) for (s32 i = 0; i <= w; ++i) {     /* (what was put down stays as it is) */
        const s32 fx = x + i - f.x, fz = z + j - f.z;
        if (i && j && i < w && j < h && fx >= 0 && fz >= 0 && fx < f.w && fz < f.h) f.kind[AT(&f, fx, fz)] = NO_KIND;
    }
    for (s32 j = 0; j + 1 < f.h; ++j) for (s32 i = 0; i + 1 < f.w; ++i) {
        const s32 gx = f.x + i, gz = f.z + j;
        if (gx >= x && gx < x + w && gz >= z && gz < z + h) continue;
        const s32 at[4] = { AT(&f, i, j), AT(&f, i + 1, j), AT(&f, i, j + 1), AT(&f, i + 1, j + 1) };
        u8 c[4], there[4], some = NO_KIND;
        bool touched = false;
        for (u32 k = 0; k < 4; ++k) { c[k] = f.kind[at[k]]; touched |= f.set[at[k]] != 0; if (c[k] != NO_KIND) some = c[k]; }
        const u16 was = grid[256 * gz + gx];
        map_note(was, there);
        if (!touched || some == NO_KIND || (was && !memcmp(c, there, 4))) continue;
        for (u32 k = 0; k < 4; ++k) if (c[k] == NO_KIND) c[k] = some;
        const u16 tile = fitting(c, gx, gz, seed);
        if (tile && tile != was) put((u32)(256 * gz + gx), tile);
    }
    free(f.kind);
}

/* ---- a whole map ---- */

static float smooth(float t) { return t * t * (3 - 2 * t); }
static float noise(float x, float z, u32 seed)
{
    const s32 ix = (s32)floorf(x), iz = (s32)floorf(z);
    const float fx = smooth(x - (float)ix), fz = smooth(z - (float)iz);
    float v[4];
    for (s32 k = 0; k < 4; ++k) v[k] = (float)(chance(ix + (k & 1), iz + (k >> 1), seed) & 0xFFFFu) / 65535;
    return (v[0] * (1 - fx) + v[1] * fx) * (1 - fz) + (v[2] * (1 - fx) + v[3] * fx) * fz;
}
static float waves(float x, float z, u32 seed, float size, u32 octaves)
{
    float sum = 0, much = 0.5f, whole = 0;
    for (u32 k = 0; k < octaves; ++k, size *= 0.5f, much *= 0.5f) { sum += much * noise(x / size, z / size, seed + 77 * k); whole += much; }
    return sum / whole;
}
static int up_float(const void *a, const void *b) { const float d = *(const float *)a - *(const float *)b; return d < 0 ? -1 : d > 0; }

static u16 *s_random_grid;
static void random_put(u32 at, u16 tile) { s_random_grid[at] = tile; }

/* what of the plan's form is land, from how high the ground would be there: the more the higher */
static float form_of(const LandPlan *p, float x, float z)
{
    const float u = x / 128 - 1, v = z / 128 - 1, r = sqrtf(u * u + v * v);
    const float turn = (float)(mix(p->seed ^ 0xC0A57u) & 0xFFFFu) / 65536 * 6.2832f, side = u * cosf(turn) + v * sinf(turn), along = v * cosf(turn) - u * sinf(turn);
    switch (p->form) {
    case FORM_ISLAND: return 0.55f - 0.95f * r;
    case FORM_COAST:  return 0.75f * side;
    case FORM_BAY:    return 0.75f * (side + 0.55f * along * along - 0.25f) + 0.25f * (r - 0.6f);
    case FORM_LAKES:  return 0.1f;
    default:          return r > 0.86f ? -(r - 0.86f) * 2.5f : 0;
    }
}

/* The land of a set without a rule, as its mission has it, but not where: its
 * own map, on which piece after piece is laid over with another one of it that
 * is as high all along the rim. So what borders on what is always as on the
 * disc, and rivers and ridges go on. */
static bool as_flown(const LandPlan *p, u16 *grid)
{
    const u32 set = (u32)p->set, first = g_map.set[set].first;
    u16 *const own = malloc(2 * 65536), *const out = malloc(2 * 65536);
    s16 (*const high)[4] = malloc(512 * sizeof *high);
    const bool ok = own && out && high && map_read_grid((u32)g_map.set[set].record, set, own);
    if (ok) {
        const TileNote *const note = g_map.set[set].guide->note;
        for (u32 i = 0; i < 65536; ++i) own[i] = (u16)(own[i] >= first && own[i] < first + 512 ? own[i] - first + 1 : 0);
        memcpy(out, own, 2 * 65536);
        for (u32 k = 0; k < 4; ++k) high[0][k] = NO_CORNER;
        for (u32 t = 1; t <= g_map.set[set].count; ++t) map_corners(first + t - 1, high[t]);
        u32 laid = 0;
        for (u32 k = 0; k < 9000 && laid < 220; ++k) {
            const u32 r = chance((s32)k, 3, p->seed), r2 = mix(r + 1), r3 = mix(r + 2);
            const s32 w = (s32)(6 + r % (k < 3000 ? 50u : 22u)), h = (s32)(6 + (r >> 8) % (k < 3000 ? 50u : 22u));
            const s32 sx = (s32)(1 + r2 % (254u - (u32)w)), sz = (s32)(1 + (r2 >> 16) % (254u - (u32)h));
            const s32 dx = 1 + ((sx - 1) & 3) + 4 * (s32)(r3 % ((250u - (u32)w) / 4)), dz = 1 + ((sz - 1) & 3) + 4 * (s32)((r3 >> 16) % ((250u - (u32)h) / 4));
            if (AC3_ABS(sx - dx) + AC3_ABS(sz - dz) < 16) continue;
            u32 other = 0;
            bool meets = true;
            for (s32 i = 0; i < w && meets; ++i) for (u32 up = 0; up < 2 && meets; ++up) {
                const u32 mine = own[256 * (sz + (up ? h - 1 : 0)) + sx + i], there = out[256 * (dz + (up ? h : -1)) + dx + i];
                const s16 *const a = high[mine], *const b = high[there];
                meets = up ? a[2] == b[0] && a[3] == b[1] : a[0] == b[2] && a[1] == b[3];
                other += note[mine ? mine - 1 : 0].group != note[there ? there - 1 : 0].group;
            }
            for (s32 j = 0; j < h && meets; ++j) for (u32 on = 0; on < 2 && meets; ++on) {
                const u32 mine = own[256 * (sz + j) + sx + (on ? w - 1 : 0)], there = out[256 * (dz + j) + dx + (on ? w : -1)];
                const s16 *const a = high[mine], *const b = high[there];
                meets = on ? a[1] == b[0] && a[3] == b[2] : a[0] == b[1] && a[2] == b[3];
                other += note[mine ? mine - 1 : 0].group != note[there ? there - 1 : 0].group;
            }
            if (!meets || other * 5 > (u32)(w + h) * 2) continue;
            for (s32 j = 0; j < h; ++j) memcpy(&out[256 * (dz + j) + dx], &own[256 * (sz + j) + sx], 2u * (u32)w);
            ++laid;
        }
        for (u32 i = 0; i < 65536; ++i) grid[i] = out[i] ? (u16)(first + out[i] - 1) : 0;
#ifdef LAND_BENCH
        printf("%u pieces ", (unsigned)laid);
#endif
    }
    free(own); free(out); free(high);
    return ok;
}

/* The land as flown goes up and down where the borders cut from level tiles
 * do not: from them inward, what does not meet becomes level ground, up to
 * where a mountain's foot is level by itself. */
static void meet(u16 *grid, const u8 *mask, const Field *f, u32 seed)
{
    s16 (*const high)[4] = malloc(MAP_TILES * sizeof *high);
    u16 *const queue = malloc(2 * 65536);
    u8 *const in = calloc(1, 65536), *const known = calloc(1, MAP_TILES);
    u32 from = 0, waiting = 0;
    if (high && queue && in && known) {
        const s16 *corners(u32 n) { if (!known[n]) { map_corners(n, high[n]); known[n] = 1; } return high[n]; }
        for (u32 i = 0; i < 65536; ++i) if (!mask[i]) { queue[(from + waiting++) & 65535u] = (u16)i; in[i] = 1; }
        while (waiting) {
            const s32 at = queue[from], x = at & 255, z = at >> 8;
            from = (from + 1) & 65535u; --waiting;
            for (u32 way = 0; way < 4; ++way) {
                static const s8 k_x[4] = { 1, -1, 0, 0 }, k_z[4] = { 0, 0, 1, -1 };
                static const u8 k_mine[4][2] = { { 1, 3 }, { 0, 2 }, { 2, 3 }, { 0, 1 } }, k_theirs[4][2] = { { 0, 2 }, { 1, 3 }, { 0, 1 }, { 2, 3 } };
                const s32 nx = x + k_x[way], nz = z + k_z[way], o = 256 * nz + nx;
                if ((u32)nx > 255 || (u32)nz > 255 || in[o]) continue;
                const s16 *const a = corners(grid[at]), *const b = corners(grid[o]);
                bool meets = true;
                for (u32 k = 0; k < 2; ++k) meets &= AC3_ABS(a[k_mine[way][k]] - b[k_theirs[way][k]]) < 40;
                if (meets) continue;
                const u16 level = level_tile(f->kind[257 * nz + nx], nx, nz, seed);
                if (!level) continue;
                grid[o] = level;
                in[o] = 1;
                queue[(from + waiting++) & 65535u] = (u16)o;
            }
        }
    }
    free(high); free(queue); free(in); free(known);
}

/* The set's structures on ground of their kind: all of them once, in any order,
 * before one comes again, that far from the first and turned another way; none
 * more than three times. */
static void build(const LandPlan *p, u16 *grid, const Field *f)
{
    const TileGuide *const g = g_map.set[p->set].guide;
    if (!g->stamps || !p->buildings) return;
    u16 *const own = malloc(2 * 65536);
    u8 *const taken = calloc(1, 65536);
    if (own && taken && map_read_grid((u32)g_map.set[p->set].record, (u32)p->set, own)) {
        const u32 want = p->buildings * 3u;
        u32 done = 0;
        struct { u8 x, z; } at[3][GUIDE_STAMPS];
        u8 order[GUIDE_STAMPS], placed[GUIDE_STAMPS] = { 0 };
        for (u32 k = 0; k < g->stamps; ++k) order[k] = (u8)k;
        for (u32 k = g->stamps; k > 1; --k) { const u32 o = chance((s32)k, 5, p->seed) % k; const u8 was = order[k - 1]; order[k - 1] = order[o]; order[o] = was; }
        for (u32 round = 0; round < 3; ++round) for (u32 n = 0; n < g->stamps && done < want; ++n) {
            const u32 which = order[n];
            const TileStamp *const s = &g->stamp[which];
            if (s->w > 250 || s->h > 250 || s->w * s->h < 2 || (round && s->w * s->h > 400)) continue;
            /* (a turned tile takes a number and some memory: large ones stay as they are) */
            const u32 turns = s->w * s->h <= 100 && g_map.nmade + s->w * s->h < MADE_MOST / 2 ? chance((s32)which, (s32)round, p->seed ^ 0x7A1Bu) & 3u : 0;
            const s32 w = turns & 1 ? s->h : s->w, h = turns & 1 ? s->w : s->h;
            const u8 kind = (u8)(16 * p->set + s->kind);
            for (u32 k = 0; k < 160; ++k) {
                const u32 r = chance((s32)(k + 1000 * round), (s32)which, p->seed ^ 0xB17Du);
                const s32 x = 8 + (s32)((r & 0xFFFFu) % (u32)(240 - w)), z = 8 + (s32)((r >> 16) % (u32)(240 - h));
                bool fits = true;
                for (u32 o = 0; o < placed[which] && fits; ++o) fits = AC3_ABS(x - at[o][which].x) + AC3_ABS(z - at[o][which].z) > 56;
                for (s32 j = -1; j <= h + 1 && fits; ++j) for (s32 i = -1; i <= w + 1 && fits; ++i)
                    fits = f->kind[AT(f, x + i, z + j)] == kind && !taken[256 * (z + j) + x + i];
                if (!fits) continue;
                for (s32 j = 0; j < s->h; ++j) for (s32 i = 0; i < s->w; ++i) {
                    s32 tx = i, tz = j, across = s->w, down = s->h;
                    for (u32 t = turns; t; --t) { const s32 was = tx; tx = tz; tz = across - 1 - was; const s32 other = across; across = down; down = other; }
                    const u32 there = (u32)(256 * (z + tz) + x + tx);
                    const u16 t = own[256 * (s->z + j) + s->x + i];
                    taken[there] = 1;
                    const u32 turned = t ? turns ? map_turned(t, turns, false) : t : 0;
                    if (turned) grid[there] = (u16)turned;
                }
                at[placed[which]][which].x = (u8)x; at[placed[which]][which].z = (u8)z;
                ++placed[which];
                ++done;
                break;
            }
        }
    }
    free(own); free(taken);
}

bool land_random(const LandPlan *p, u16 *grid)
{
    if (!s_l || p->set < 0 || p->set >= g_map.nsets) return false;
    const TileGuide *const g = g_map.set[p->set].guide;
    const u32 base = 16u * (u32)p->set;
    Field f = { 0, 0, 257, 257, malloc(2 * 257 * 257), NULL };
    float *const high = malloc(257 * 257 * sizeof *high + 4096 * sizeof *high), *const some = high ? high + 257 * 257 : NULL;
    u8 *const mask = malloc(65536);
    bool ok = f.kind && high && mask;
    if (ok) {
        f.set = f.kind + 257 * 257;
        /* the kinds from the sea up, by the ways the set has; the city's lies aside */
        u8 sea = NO_KIND, city = NO_KIND, step[GUIDE_KINDS + 1];
        u32 steps = 0;
        for (u32 k = 0; k < g->kinds; ++k) if (g->kind[k].group == TG_SEA && sea == NO_KIND) sea = (u8)(base + k);
        if (sea == NO_KIND && p->sea >= 0) for (u32 k = 0; k < s_l->kinds; ++k) if (s_l->kind[k] >> 4 == p->sea && wet(s_l->kind[k])) sea = s_l->kind[k];
        for (u32 k = 0; k < g->kinds; ++k) if (g->kind[k].group == TG_CITY && city == NO_KIND) city = (u8)(base + k);
        if (sea != NO_KIND) step[steps++] = sea;
        for (u32 k = 0; k < s_l->kinds; ++k) {
            const u8 kind = s_l->kind[k];
            if (kind >> 4 != p->set || wet(kind) || (kind == city && g->kinds > 3)) continue;
            if (p->form != FORM_INLAND || steps || true) step[steps++] = kind;
        }
        const bool dry = p->form == FORM_INLAND || sea == NO_KIND;
        if (dry && sea != NO_KIND && steps > 1) { --steps; memmove(step, step + 1, steps); }
        for (s32 z = 0; z < 257; ++z) for (s32 x = 0; x < 257; ++x)
            high[257 * z + x] = waves((float)x, (float)z, p->seed, p->form == FORM_ISLANDS ? 26 : 60, 5) + form_of(p, (float)x, (float)z);
        /* so much of the map is land: the height that leaves it above the sea */
        u32 n = 0;
        for (u32 i = 0; i < 257 * 257 && n < 4096; i += 16) some[n++] = high[i];
        qsort(some, n, sizeof *some, up_float);
        const float shore = dry ? some[0] - 0.01f : some[AC3_MIN(n - 1, n * (10u - AC3_MIN(p->land, 10u)) / 10)];
        const float top = some[n - 1] + 0.01f, rise = (float)p->height / 10;
        const u32 lands = steps - (dry ? 0u : 1u);
        bool open = false;                          /* there is land among its kinds */
        for (u32 k = 0; k < steps; ++k) open |= !wet(step[k]);
        for (s32 z = 0; z < 257; ++z) for (s32 x = 0; x < 257; ++x) {
            const u32 i = 257 * (u32)z + (u32)x;
            float t = (high[i] - shore) / (top - shore);
            u32 s = 0;
            if (dry || t > 0) {                     /* the higher steps the rarer: height says how much */
                t = t < 0 ? 0 : t;
                const float hills = waves((float)x + 900, (float)z, p->seed ^ 0x4111u, 26, 3);
                t = t * (0.55f + hills);
                const float up = lands > 1 ? powf(t > 0.999f ? 0.999f : t, 2.2f - 1.8f * rise) * (float)lands : 0;
                s = (dry ? 0u : 1u) + AC3_MIN(lands - 1u, rise > 0 ? (u32)up : 0u);
            }
            f.kind[i] = steps ? step[AC3_MIN(s, steps - 1)] : NO_KIND;
            /* a city on the low land */
            if (city != NO_KIND && g->kinds > 3 && s == (dry ? 0u : 1u) && p->city && waves((float)x, (float)z + 500, p->seed ^ 0xC17Fu, 40, 3) > 0.72f - 0.035f * p->city) f.kind[i] = city;
            f.set[i] = 2;
            if (x < 256 && z < 256) mask[256 * z + x] = 1;
        }
        /* What a square cannot have side by side becomes a step between: the lower
         * one stays, and the higher comes down to it; twice over is enough for all. */
        for (u32 turn = 0; turn < 12; ++turn) {
            bool any = false;
            for (s32 z = 0; z < 257; ++z) for (s32 x = 0; x < 257; ++x) {
                u8 *const mine = &f.kind[257 * z + x];
                for (s32 dz = -1; dz <= 1; ++dz) for (s32 dx = -1; dx <= 1; ++dx) {
                    if ((u32)(x + dx) > 256 || (u32)(z + dz) > 256) continue;
                    const u8 other = f.kind[257 * (z + dz) + x + dx];
                    if (*mine == NO_KIND || other == NO_KIND || direct(other, *mine)) continue;
                    if (height_of(*mine) < height_of(other) || (height_of(*mine) == height_of(other) && *mine != city)) continue;
                    *mine = s_l->next[other][*mine];
                    any = true;
                }
            }
            if (!any) break;
        }
        for (u32 i = 0; i < 257 * 257; ++i) f.set[i] = 2;
        settle(&f);
        memset(grid, 0, 2 * 65536);
        s_lay = s_random_grid = grid;
        const bool flown = (p->as_flown || !open) && !land_has_rule((u32)p->set);
        if (flown) {
            /* its own land where all four corners are land; the borders are cut from its pattern */
            for (s32 z = 0; z < 256; ++z) for (s32 x = 0; x < 256; ++x) {
                bool land = true;
                for (u32 k = 0; k < 4; ++k) land &= !open || !wet(f.kind[257 * (z + (s32)(k >> 1)) + x + (s32)(k & 1)]);
                mask[256 * z + x] = land;
            }
            u16 *const there = malloc(2 * 65536);
            ok = there && as_flown(p, there);
            for (u32 i = 0; ok && i < 65536; ++i) if (mask[i]) grid[i] = there[i];
            for (u32 z = 0; ok && z < 256; ++z) for (u32 x = 0; x < 256; ++x) {
                const u32 i = 257 * z + x;
                if (mask[256 * z + x]) continue;
                const u8 c[4] = { f.kind[i], f.kind[i + 1], f.kind[i + 257], f.kind[i + 258] };
                if (c[0] == NO_KIND) continue;
                u32 wets = 0;
                for (u32 k = 0; k < 4; ++k) wets += wet(c[k]);
                grid[256 * z + x] = fitting(c, (s32)x, (s32)z, p->seed);
                if (wets == 4) mask[256 * z + x] = 2;
            }
            meet(grid, mask, &f, p->seed);
            free(there);
        } else {
            relay(&f, grid, p->seed, random_put, true);
            build(p, grid, &f);
        }
    }
    free(f.kind); free(high); free(mask);
    return ok;
}
