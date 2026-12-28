/*
 * logic/paint.c - an aircraft of the player's disc in another paint: the aces'
 * (aces.c, docs/ACES.md).
 *
 * The game's aircraft have 128 x 128 texels each, and both wings share theirs:
 * nothing can be painted on one of them alone. So the aircraft gets a texture of
 * its own, four times as large, made when it is read:
 *
 *   six pictures of it are taken, from above, below, both sides, ahead and
 *   behind, and laid out on one page as large as they fit;
 *   each polygon goes to the picture that sees it best;
 *   what a texel of a picture shows is a point on the aircraft: the layers of
 *   the paint say what colour is there, and because they are asked in space
 *   and not on the page, a pattern goes on from the wing to the side;
 *   the disc's own texture says how dark: the lines of its panels stay. Glass,
 *   the engines and what glows in them are the disc's too.
 *
 * A picture has a palette of 16: each colour of the paint, and a darker one for lines.
 */
#include "logic/paint.h"
#include "guest_marks.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct { float x, y, z; } P3;
enum { TRIANGLE = 32, QUAD = 36, POINTS = 256, SIDE = 256, PAD = 2 };
enum { TOP, UNDER, LEFT, RIGHT, AHEAD, BEHIND, VIEWS };

static u32 word(const u8 *at) { u32 v; memcpy(&v, at, 4); return v; }
static s16 half(const u8 *at) { s16 v; memcpy(&v, at, 2); return v; }
static float least(float a, float b) { return a < b ? a : b; }
static float most(float a, float b) { return a > b ? a : b; }

/* ---- what the palettes of the disc's textures are for, an aircraft each ---- */

typedef struct { u8 glass, metal, glows, fin, camouflaged; } Parts;     /* a bit a palette; the last: its texture has patches, that are no lines */
static Parts parts_of(u32 type)
{
    static const Parts k_parts[28] = {
        [1]  = { 1 << 1, 1 << 5 | 1 << 4, 1 << 6, 1 << 3 }, [2]  = { 1 << 3, 1 << 6 | 1 << 4, 1 << 5, 1 << 2 },
        [3]  = { 1 << 3, 1 << 5 | 1 << 1, 1 << 6, 1 << 4 }, [4]  = { 1 << 4, 1 << 7 | 1 << 5, 1 << 6, 1 << 1 },
        [5]  = { 1 << 5, 1 << 2, 1 << 4, 1 << 3, 1 },         [6]  = { 1 << 4, 1 << 5 | 1 << 3, 1 << 6, 1 << 1 },
        [7]  = { 0, 1 << 2, 1 << 4, 1 << 3, 1 },              [8]  = { 0, 1 << 2 | 1 << 3, 1 << 4, 0, 1 },
        [9]  = { 0, 1 << 3 | 1 << 2, 1 << 5, 1 << 4 },      [10] = { 1 << 3, 1 << 4 | 1 << 2, 1 << 6, 1 << 5 },
        [12] = { 1 << 1, 1 << 5 | 1 << 4, 1 << 6, 1 << 3 }, [15] = { 1 << 2, 1 << 5, 1 << 4, 0 },
        [16] = { 1 << 3, 1 << 4, 1 << 5, 1 << 2 },          [17] = { 1 << 2, 1 << 5 | 1 << 4, 1 << 6, 1 << 3 },
        [18] = { 0, 1 << 3, 1 << 4, 1 << 2, 1 },              [19] = { 1 << 2, 1 << 5, 1 << 4, 0 },
        [20] = { 0, 1 << 5, 1 << 4, 1 << 3 },               [21] = { 0, 1 << 4, 1 << 5, 1 << 2 },
        [22] = { 0, 1 << 4, 1 << 5, 1 << 2 },               [23] = { 1 << 3, 0, 1 << 4 | 1 << 5, 0 },
        [25] = { 1 << 5, 1 << 4, 1 << 6, 0 },               [26] = { 1 << 5 | 1 << 6, 0, 1 << 4, 0 },
        [27] = { 0, 1 << 3 | 1 << 2, 1 << 5, 1 << 4 },
    };
    return type < 28 ? k_parts[type] : (Parts){ 0, 0, 0, 0, 0 };
}
enum { PAINTED = 1, FIN, KEPT, GLASS };         /* what a texel is on (0: nothing); of the last two the disc has the colours */

/* ---- the layers ---- */

enum { SHAPES = 12, LAYERS = 24, NUMBERS = 6, WAVES = 13, FAMILIES = 3 };
enum { ALL, CLOUDS, TIGER, PIXELS, SPLINTER, STRIPE, RIM, EDGE, NUM, CUTS, MARK, CHECK };
enum { ON_FIN = 1, OFF_FIN = 2, PORT = 4, STARBOARD = 8 };
typedef struct {
    u8  shape, views, on, colour;               /* colour: its place in the list */
    float along[2], span[2], high[2];           /* only there: parts of its length, its half span, its height from below */
    float n[NUMBERS];
    char text[8];
    const Emblem *mark; u8 marks[EMBLEM_COLOURS];
    struct { float x, y, z, by, turn; } wave[WAVES];
    float over;                                 /* the waves' sum has to be */
} Layer;
typedef struct { Layer layer[LAYERS]; u32 layers, colours; u32 colour[32]; } Job;

static u32 next(u32 *seed) { *seed = *seed * 1664525u + 1013904223u; return *seed >> 8; }
static float part(u32 *seed) { return (float)(next(seed) & 0xFFFFu) / 65536.0f; }
static u8 colour_of(Job *job, u32 rgb)
{
    for (u32 k = 0; k < job->colours; ++k) if (job->colour[k] == rgb) return (u8)k;
    if (job->colours == 32) return 0;
    job->colour[job->colours] = rgb;
    return (u8)job->colours++;
}
/* a sum of waves of about one length in all directions is cloudy: above a height
 * lie patches, as large as the waves are long. All of them along the aircraft: a tiger. */
static void waves(Layer *l)
{
    const float size = most(l->n[0], 1) / 100, cover = least(99, most(1, l->n[1])) / 100;
    u32 seed = 977u * (u32)(l->n[2] + 1) + 31;
    float all = 0;
    for (u32 k = 0; k < 8; ++k) next(&seed);
    for (u32 k = 0; k < WAVES; ++k) {
        const bool fine = k >= 8;
        float x = part(&seed) * 2 - 1, y = part(&seed) * 2 - 1, z = part(&seed) * 2 - 1;
        if (l->shape == TIGER) { x *= 0.42f; y *= 0.3f; z = z < 0 ? -1 : 1; }
        const float far = sqrtf(x * x + y * y + z * z) + 1e-3f, by = 256 * (fine ? 2.1f + part(&seed) : 0.75f + 0.5f * part(&seed)) / size / far;
        l->wave[k].x = x * by; l->wave[k].y = y * by; l->wave[k].z = z * by;
        l->wave[k].by = fine ? 0.4f : 1; l->wave[k].turn = part(&seed) * 256;
        all += l->wave[k].by * l->wave[k].by / 2;
    }
    /* the height that this part of a normal distribution is above */
    const float p = cover < 0.5f ? cover : 1 - cover, t = sqrtf(-2 * logf(p));
    const float h = t - (2.30753f + 0.27061f * t) / (1 + t * (0.99229f + 0.04481f * t));
    l->over = (cover < 0.5f ? h : -h) * sqrtf(all);
}
static void families(Layer *l)
{
    const float size = most(l->n[0], 1) / 100;
    u32 seed = 1303u * (u32)(l->n[3] + 1) + 7;
    for (u32 k = 0; k < 8; ++k) next(&seed);
    const float first = part(&seed) * 3.1416f;
    for (u32 k = 0; k < FAMILIES; ++k) {
        const float turn = first + (float)k * 1.0472f + (part(&seed) - 0.5f) * 0.7f, by = 1 / (size * (0.7f + 0.8f * part(&seed)));
        l->wave[k].x = cosf(turn) * by; l->wave[k].z = sinf(turn) * by; l->wave[k].y = (part(&seed) - 0.5f) * 1.6f * by;
        l->wave[k].turn = part(&seed) * 16;
    }
}

static bool is_word(const char *at, u32 n, const char *word_) { return strlen(word_) == n && !memcmp(at, word_, n); }
static void read_layers(Job *job, const char *text)
{
    static const char *const k_shapes[SHAPES] = { "all", "clouds", "tiger", "pixels", "splinter", "stripe", "rim", "edge", "num", "cuts", "mark", "check" };
    job->layers = job->colours = 0;
    while (*text && job->layers < LAYERS) {
        Layer *const l = &job->layer[job->layers];
        memset(l, 0, sizeof *l);
        l->along[0] = l->span[0] = l->high[0] = -1; l->along[1] = l->span[1] = l->high[1] = 2;
        u32 numbers = 0;
        bool shaped = false, coloured = false;
        while (*text && *text != ';') {
            while (*text == ' ') ++text;
            const char *const at = text;
            while (*text && *text != ' ' && *text != ';') ++text;
            const u32 n = (u32)(text - at);
            if (!n) continue;
            if (!shaped) {
                char *after;
                float *const range = *at == 'z' ? l->along : *at == 'x' ? l->span : *at == 'y' ? l->high : NULL;
                if (range && n > 2) { range[0] = strtof(at + 1, &after) / 100; range[1] = strtof(after + 1, &after) / 100; if (range[0] <= 0) range[0] = -1; continue; }
                if (is_word(at, n, "top")) l->views |= 1 << TOP;
                else if (is_word(at, n, "under")) l->views |= 1 << UNDER;
                else if (is_word(at, n, "sides")) l->views |= 1 << LEFT | 1 << RIGHT;
                else if (is_word(at, n, "ends")) l->views |= 1 << AHEAD | 1 << BEHIND;
                else if (is_word(at, n, "fin")) l->on |= ON_FIN;
                else if (is_word(at, n, "body")) l->on |= OFF_FIN;
                else if (is_word(at, n, "port")) l->on |= PORT;
                else if (is_word(at, n, "starboard")) l->on |= STARBOARD;
                else for (u32 k = 0; k < SHAPES; ++k) if (is_word(at, n, k_shapes[k])) { l->shape = (u8)k; shaped = true; }
            } else if (l->shape == MARK && !coloured) { l->mark = emblem(at, n); coloured = true; }
            else if (!coloured) { l->colour = colour_of(job, (u32)strtoul(at, NULL, 16)); coloured = true; }
            else if (l->shape == NUM && !l->text[0]) memcpy(l->text, at, n < 7 ? n : 7);
            else if (numbers < NUMBERS) l->n[numbers++] = strtof(at, NULL);
        }
        if (*text) ++text;
        if (!shaped || (l->shape == MARK && !l->mark)) continue;
        if (!l->views) l->views = (1 << VIEWS) - 1;
        if (l->shape == CLOUDS || l->shape == TIGER || l->shape == PIXELS) waves(l);
        if (l->shape == SPLINTER) families(l);
        if (l->mark) for (u32 k = 0; k < EMBLEM_COLOURS; ++k) l->marks[k] = colour_of(job, l->mark->colour[k]);
        ++job->layers;
    }
}

typedef struct {
    P3 low, high;
    float scale[VIEWS];
    s16 x[VIEWS], y[VIEWS], wide[VIEWS], tall[VIEWS];   /* on the page, without the edge; wide: along a */
    bool turned[VIEWS];
    s32 out_wide[2], out_tall[2];                       /* the outlines seen from above and from the side: */
    u8 *rim[2], *edge[2];                               /* how many texels to its nearest end, and to the end ahead */
} Sheet;

/* The player's own pictures for this one, over everything: on both wings where
 * there is most room, on the fins above the middle, and on the nose's sides. */
static void add_emblems(Job *job, const Sheet *s, const char *whose, P3 fin)
{
    static const char *const k_place[3] = { " WING", " FIN", " NOSE" };
    const float length = s->high.z - s->low.z, tall = s->high.y - s->low.y;
    for (u32 k = 0; whose && k < 3; ++k) {
        char name[24];
        const u32 n = (u32)strlen(whose);
        if (n > 10) return;
        memcpy(name, whose, n); strcpy(name + n, k_place[k]);
        const Emblem *is = emblem(name, (u32)strlen(name));
        if (!is) {
            /* Older EMBLEMS.BIN files used formation positions. */
            const char *old = !strcmp(whose, "ARCHANGE") ? "SOL 1" : !strcmp(whose, "WIT") ? "SOL 2" :
                              !strcmp(whose, "BLAZE") ? "RAZGRIZ 1" : NULL;
            if (old) {
                strcpy(name, old); strcat(name, k_place[k]);
                is = emblem(name, (u32)strlen(name));
            }
        }
        if (!is) continue;
        float at[3] = { 0, 0, 0 };
        if (!k) {                       /* the texel that is farthest from the wing's edges, some way out */
            const s32 w = s->out_wide[0], h = s->out_tall[0], j = (s32)(0.2f * (float)h);
            s32 best = w / 2;
            for (s32 i = 0; i < w; ++i) if (s->rim[0][w * j + i] > s->rim[0][w * j + best]) best = i;
            at[0] = ((float)best + 0.5f) / (float)w * 100; at[1] = 60;
            at[2] = least(9, (float)s->rim[0][w * j + best] / 3 * 1.7f / s->scale[TOP] / length * 100);
        } else if (k == 1) {
            if (fin.x <= 0) continue;
            at[0] = (s->high.z - fin.z) / length * 100; at[1] = ((s->high.y - fin.y) / tall + 0.13f) * 100; at[2] = 6.2f;
        } else {
            const s32 w = s->out_wide[1], h = s->out_tall[1], i = (s32)(0.27f * (float)w);
            s32 up = 0, down = h - 1;
            while (up < h - 1 && !s->rim[1][w * up + i]) ++up;
            while (down > up && !s->rim[1][w * down + i]) --down;
            at[0] = 27; at[1] = (1 - ((float)up * 0.35f + (float)down * 0.65f) / (float)h) * 100; at[2] = 3.6f;
        }
        for (u32 side = 0; side < (k ? 1u : 2u) && job->layers < LAYERS; ++side) {
            Layer *const l = &job->layer[job->layers++];
            memset(l, 0, sizeof *l);
            l->along[0] = l->span[0] = l->high[0] = -1; l->along[1] = l->span[1] = l->high[1] = 2;
            l->shape = MARK; l->mark = is;
            l->views = k ? 1 << LEFT | 1 << RIGHT : 1 << TOP;
            l->on = k == 1 ? ON_FIN : k ? OFF_FIN : 0;
            l->n[0] = at[0]; l->n[1] = side ? -at[1] : at[1]; l->n[2] = at[2];
            for (u32 c = 0; c < EMBLEM_COLOURS; ++c) l->marks[c] = colour_of(job, is->colour[c]);
        }
    }
}

/* digits of four by seven, a row to four bits */
static const u32 k_digit[10] = { 0x6999996u, 0x2622227u, 0x691248Fu, 0x6912196u, 0x999F111u, 0xF8E1196u, 0x68E9996u, 0xF112244u, 0x6969996u, 0x6997116u };
/* the same at three by five */
static const u16 k_small[10] = { 0x7B6F, 0x2C97, 0x73E7, 0x73CF, 0x5BC9, 0x79CF, 0x79EF, 0x7249, 0x7BEF, 0x7BCF };
static bool digit(const char *text, s32 s, s32 t, u32 high)
{
    const u32 many = (u32)strlen(text), by = high >= 14 ? high / 7 : 1, wide = high >= 7 ? 4 : 3, tall = high >= 7 ? 7 : 5;
    s = (s32)floorf((float)s / (float)by) + (s32)(many * (wide + 1) / 2);
    t = (s32)floorf((float)t / (float)by) + (s32)(tall / 2);
    if (s < 0 || t < 0 || t >= (s32)tall || s >= (s32)(many * (wide + 1))) return false;
    const u32 column = (u32)s % (wide + 1), which = (u32)(text[(u32)s / (wide + 1)] - '0');
    if (column == wide || which > 9) return false;
    return wide == 4 ? k_digit[which] >> (4 * (6 - t) + 3 - (s32)column) & 1u : k_small[which] >> (3 * (4 - t) + 2 - (s32)column) & 1u;
}

/* a point as a picture has it: a across, from the nose or from the left, b down or from the left wing's tip; and how near it is */
static void seen(const Sheet *s, u32 view, P3 p, float *a, float *b, float *near)
{
    switch (view) {
    case TOP: case UNDER:  *a = s->high.z - p.z; *b = p.x - s->low.x; *near = view == TOP ? -p.y : p.y; break;
    case LEFT: case RIGHT: *a = s->high.z - p.z; *b = p.y - s->low.y; *near = view == LEFT ? -p.x : p.x; break;
    default:               *a = p.x - s->low.x; *b = p.y - s->low.y; *near = view == AHEAD ? p.z : -p.z; break;
    }
}
static P3 back(const Sheet *s, u32 view, float a, float b, float near)
{
    switch (view) {
    case TOP: case UNDER:  return (P3){ b + s->low.x, view == TOP ? -near : near, s->high.z - a };
    case LEFT: case RIGHT: return (P3){ view == LEFT ? -near : near, b + s->low.y, s->high.z - a };
    default:               return (P3){ a + s->low.x, b + s->low.y, view == AHEAD ? near : -near };
    }
}

static float s_cos[256];
static float sum(const Layer *l, float x, float y, float z)
{
    float all = 0;
    for (u32 k = 0; k < WAVES; ++k) all += l->wave[k].by * s_cos[(u32)(s32)(x * l->wave[k].x + y * l->wave[k].y + z * l->wave[k].z + l->wave[k].turn + 65536.0f) & 255u];
    return all;
}

/* the colour's place in the list */
static u8 paint_at(const Job *job, const Sheet *s, u32 view, float a, float b, P3 p, bool fin)
{
    const float length = s->high.z - s->low.z, span = most(s->high.x, -s->low.x), tall = s->high.y - s->low.y;
    const float along = (s->high.z - p.z) / length, side = fabsf(p.x) / span, high = (s->high.y - p.y) / tall;
    const float x = p.x / length, y = p.y / length, z = along;
    for (u32 k = job->layers; k--;) {
        const Layer *const l = &job->layer[k];
        if (!(l->views >> view & 1) || along < l->along[0] || along >= l->along[1] || side < l->span[0] || side >= l->span[1] || high < l->high[0] || high >= l->high[1]) continue;
        if (((l->on & ON_FIN) && !fin) || ((l->on & OFF_FIN) && fin) || ((l->on & PORT) && p.x >= 0) || ((l->on & STARBOARD) && p.x < 0)) continue;
        bool is = true;
        switch (l->shape) {
        case CLOUDS: case TIGER: is = sum(l, x, y, z) > l->over; break;
        case PIXELS: {
            const float q = l->n[0] / 100 / most(2, l->n[3] ? l->n[3] : 6);
            is = sum(l, floorf(x / q) * q, floorf(y / q) * q, floorf(z / q) * q) > l->over;
            break;
        }
        case SPLINTER: {
            u32 cell = 2166136261u;
            for (u32 f = 0; f < FAMILIES; ++f) cell = (cell ^ (u32)(s32)floorf(x * l->wave[f].x + y * l->wave[f].y + z * l->wave[f].z + l->wave[f].turn)) * 16777619u;
            cell ^= cell >> 15; cell *= 2246822519u; cell ^= cell >> 13;
            const float at = (float)(cell % 1000u) / 10;
            is = at >= l->n[1] && at < l->n[2];
            break;
        }
        case STRIPE: {
            const float turn = l->n[2] * 0.0174533f, at = (z * cosf(turn) + (view == LEFT || view == RIGHT ? -y : x) * sinf(turn)) * 100 / most(0.1f, l->n[0]);
            is = (at - floorf(at)) * 100 < l->n[1];
            break;
        }
        case CHECK: {
            const float by = 100 / most(0.1f, l->n[0]);
            is = ((s32)floorf(z * by) + (s32)floorf((view == LEFT || view == RIGHT ? y : x) * by + 64)) & 1;
            break;
        }
        case RIM: case EDGE: {
            const u32 way = view == LEFT || view == RIGHT;
            const s32 i = (s32)(a * s->scale[way ? LEFT : TOP]), j = (s32)(b * s->scale[way ? LEFT : TOP]);
            if (view >= AHEAD || i < 0 || j < 0 || i >= s->out_wide[way] || j >= s->out_tall[way]) { is = false; break; }
            const float at = (float)(l->shape == RIM ? s->rim : s->edge)[way][s->out_wide[way] * j + i] * 1000 / s->scale[way ? LEFT : TOP] / length / (l->shape == RIM ? 3 : 1);
            is = at >= l->n[0] && at < l->n[1];
            break;
        }
        default: {
            /* as who stands there reads it: s to his right, t down, in texels */
            const float by = s->scale[view];
            if (l->shape == NUM) { a = (floorf(a * by) + 0.5f) / by; b = (floorf(b * by) + 0.5f) / by; }           /* (its strokes are whole texels) */
            float from_a = a - l->n[0] / 100 * length, from_b, s_, t_;
            if (view == LEFT || view == RIGHT) {
                from_b = b - (1 - l->n[1] / 100) * tall;
                s_ = (view == LEFT ? from_a : -from_a) * by; t_ = from_b * by;
            } else if (view < AHEAD && l->shape == NUM && l->n[3] > 0) {      /* along the aircraft, on both sides of it, to be read from there */
                const float out = b + s->low.x;
                s_ = (out < 0 ? from_a : -from_a) * by; t_ = (fabsf(out) - l->n[1] / 100 * span) * by;
            } else if (view < AHEAD) {
                from_b = b + s->low.x - l->n[1] / 100 * span;
                s_ = (view == TOP ? from_b : -from_b) * by; t_ = from_a * by;
            } else { is = false; break; }
            if (l->shape == NUM) is = digit(l->text, (s32)floorf(s_ + 0.5f), (s32)floorf(t_ + 0.5f), (u32)l->n[2]);
            else if (l->shape == CUTS) {            /* many, how long, how far apart and how wide, in hundredths of its length */
                const float lean = (view == RIGHT ? -s_ : s_) + 0.35f * t_, unit = length * by / 100, apart = l->n[4] * unit, at = lean / apart + l->n[2] / 2;
                is = fabsf(t_ + 0.35f * lean) < l->n[3] * unit / 2 && at >= 0 && at < l->n[2] && (at - floorf(at)) * apart < most(1, l->n[5] * unit);
            } else {
                const float whole = l->n[2] / 100 * length * by;
                const s32 i = (s32)floorf((s_ / whole + 0.5f) * EMBLEM_SIDE), j = (s32)floorf((t_ / whole + 0.5f) * EMBLEM_SIDE);
                const u32 which = i < 0 || j < 0 || i >= EMBLEM_SIDE || j >= EMBLEM_SIDE ? 0 : l->mark->texel[EMBLEM_SIDE * j + i];
                if (which && which <= EMBLEM_COLOURS) return l->marks[which - 1];
                is = false;
            }
            break;
        }
        case ALL: break;
        }
        if (is) return l->colour;
    }
    return 0;
}

/* ---- the page ---- */

typedef struct { s16 x, y, w, h; } Box;
static bool lay(const float scale, const float size[VIEWS][2], u32 turns, Box box[VIEWS])
{
    static const u8 k_order[VIEWS] = { TOP, UNDER, LEFT, RIGHT, AHEAD, BEHIND };
    static const float k_part[VIEWS] = { 1, 0.86f, 1, 1, 0.5f, 0.6f };
    for (u32 i = 0; i < VIEWS; ++i) {
        const u32 v = k_order[i];
        const bool turned = turns >> (v < LEFT ? v : v < AHEAD ? 2 : 3) & 1;
        const s16 w = (s16)(ceilf(size[v][0] * scale * k_part[v]) + 1 + 2 * PAD), h = (s16)(ceilf(size[v][1] * scale * k_part[v]) + 1 + 2 * PAD);
        Box b = { 0, 0, turned ? h : w, turned ? w : h }, best = { 0, SIDE, 0, 0 };
        for (u32 c = 0; c <= 2 * i; ++c) {              /* against the ones that lie there */
            const Box *const by = &box[k_order[(c ? c - 1 : 0) / 2]];
            b.x = (s16)(!c ? 0 : c & 1 ? by->x + by->w : by->x); b.y = (s16)(!c ? 0 : c & 1 ? by->y : by->y + by->h);
            bool room = b.x + b.w <= SIDE && b.y + b.h <= SIDE;
            for (u32 j = 0; room && j < i; ++j) {
                const Box *const o = &box[k_order[j]];
                if (b.x < o->x + o->w && o->x < b.x + b.w && b.y < o->y + o->h && o->y < b.y + b.h) room = false;
            }
            if (room && (b.y < best.y || (b.y == best.y && b.x < best.x))) best = b;
        }
        if (best.y == SIDE) return false;
        box[v] = best;
    }
    return true;
}
static P3 s_point[POINTS];
static Sheet s_sheet;

static void lay_out(Sheet *s)
{
    static const float k_part[VIEWS] = { 1, 0.86f, 1, 1, 0.5f, 0.6f };
    const float l = s->high.z - s->low.z, w = s->high.x - s->low.x, t = s->high.y - s->low.y;
    const float size[VIEWS][2] = { { l, w }, { l, w }, { l, t }, { l, t }, { w, t }, { w, t } };
    Box box[VIEWS] = { { 0, 0, 0, 0 } };
    float scale = 1.3f * SIDE / most(l, w);
    u32 turns = 0;
    for (;; scale *= 0.98f) {
        for (turns = 0; turns < 16; ++turns) if (lay(scale, size, turns, box)) break;
        if (turns < 16) break;
    }
    for (u32 v = 0; v < VIEWS; ++v) {
        s->scale[v] = scale * k_part[v];
        s->turned[v] = turns >> (v < LEFT ? v : v < AHEAD ? 2 : 3) & 1;
        s->x[v] = (s16)(box[v].x + PAD); s->y[v] = (s16)(box[v].y + PAD);
        s->wide[v] = (s16)((s->turned[v] ? box[v].h : box[v].w) - 2 * PAD); s->tall[v] = (s16)((s->turned[v] ? box[v].w : box[v].h) - 2 * PAD);
    }
}

/* ---- polygons ---- */

typedef struct { P3 at[4], normal; u32 corners, point[4], uv[4], palette; float size; u8 *q, *words; } Polygon;
enum { PLAYERS = 24, PLAYERS_WORDS = 12 };              /* a polygon of the player's: a word, points, normals, words of its texture */

/* a detail's points: threes of them, x and y of each and then their z */
static u32 points_of(const u8 *own, P3 *to)
{
    const u8 *const from = own + word(own + 12);
    const u32 n = word(from) < POINTS ? word(from) : POINTS;
    for (u32 i = 0; i < n; ++i) {
        const u8 *const g = from + 4 + 20 * (i / 3);
        const u32 k = i % 3;
        to[i] = (P3){ half(g + 4 * k), half(g + 4 * k + 2), half(g + 12 + 2 * k) };
    }
    return n;
}
/* out: which way a normal looks that is out of the aircraft, of triangles and of quads */
static bool polygon_of(u8 *own, bool players, u32 four, u32 i, const P3 *point, u32 points, const float out[2], Polygon *p)
{
    const u32 list = word(own + (four ? 24 : 20));
    p->q = own + list + 4 + (players ? PLAYERS : four ? QUAD : TRIANGLE) * i;
    p->words = p->q + (players ? PLAYERS_WORDS : four ? 24 : 20);
    p->corners = four ? 4 : 3;
    p->palette = word(p->words) >> 16 & 7;
    for (u32 k = 0; k < p->corners; ++k) {
        p->point[k] = p->q[4 + k];
        if (p->point[k] >= points) return false;
        p->at[k] = point[p->point[k]];
        p->uv[k] = (k < 3 ? word(p->words + 4 * k) : word(p->words + 8) >> 16) & 0xFFFFu;
    }
    const P3 a = { p->at[1].x - p->at[0].x, p->at[1].y - p->at[0].y, p->at[1].z - p->at[0].z }, b = { p->at[2].x - p->at[0].x, p->at[2].y - p->at[0].y, p->at[2].z - p->at[0].z };
    P3 m = { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
    p->size = sqrtf(m.x * m.x + m.y * m.y + m.z * m.z) + 1e-6f;
    const float by = (out[four] < 0 ? -1 : 1) / p->size;
    p->normal = (P3){ m.x * by, m.y * by, m.z * by };
    return true;
}
static u32 many_of(const u8 *own, u32 four) { const u32 list = word(own + (four ? 24 : 20)); return list ? word(own + list) : 0; }
static u32 view_of(P3 n)
{
    if (fabsf(n.z) > 0.8f) return n.z > 0 ? AHEAD : BEHIND;
    if (fabsf(n.y) * 1.15f >= fabsf(n.x)) return n.y < 0 ? TOP : UNDER;
    return n.x < 0 ? LEFT : RIGHT;
}

/* what lies in a triangle of a picture: calls with its place and the parts of the corners */
#define EACH_TEXEL(ax, ay, bx, by, cx, cy, wide, tall, ...) do { \
    const float whole_ = ((bx) - (ax)) * ((cy) - (ay)) - ((cx) - (ax)) * ((by) - (ay)); \
    if (fabsf(whole_) < 1e-3f) break; \
    const s32 i0_ = (s32)most(0, floorf(least(ax, least(bx, cx)))), i1_ = (s32)least((float)(wide) - 1, ceilf(most(ax, most(bx, cx)))); \
    const s32 j0_ = (s32)most(0, floorf(least(ay, least(by, cy)))), j1_ = (s32)least((float)(tall) - 1, ceilf(most(ay, most(by, cy)))); \
    for (s32 j = j0_; j <= j1_; ++j) for (s32 i = i0_; i <= i1_; ++i) { \
        const float px_ = (float)i + 0.5f, py_ = (float)j + 0.5f; \
        const float pv = ((px_ - (ax)) * ((cy) - (ay)) - ((cx) - (ax)) * (py_ - (ay))) / whole_, pw = (((bx) - (ax)) * (py_ - (ay)) - (px_ - (ax)) * ((by) - (ay))) / whole_, pu = 1 - pv - pw; \
        if (pu < -0.02f || pv < -0.02f || pw < -0.02f) continue; \
        __VA_ARGS__ \
    } } while (0)

static const u8 k_threes[2][3] = { { 0, 1, 2 }, { 1, 3, 2 } };

typedef struct { const u8 *texels; u32 row; const u8 *palettes; u32 many; } Disc;
static u16 texel_of(const Disc *d, u32 palette, s32 u, s32 v)
{
    const s32 last = (s32)(2 * d->row) - 1;
    u = u < 0 ? 0 : u > last ? last : u; v = v < 0 ? 0 : v > last ? last : v;
    return (u16)half(d->palettes + 32 * (palette < d->many ? palette : 0) + 2 * (d->texels[d->row * (u32)v + (u32)u / 2] >> (u & 1 ? 4 : 0) & 15u));
}
static float light_of(u16 c) { return ((float)(c & 31u) * 0.3f + (float)(c >> 5 & 31u) * 0.59f + (float)(c >> 10 & 31u) * 0.11f) / 31.0f; }
/* A line of a panel is somewhat darker than what lies around it: 1. What is much
 * darker or lighter is a sign or a number of the disc's own paint: gone, 0. */
static u8 shade_of(const Disc *d, u32 palette, s32 u, s32 v)
{
    enum { FAR = 3 };
    const float here = light_of(texel_of(d, palette, u, v));
    float around = 0;
    for (s32 j = -FAR; j <= FAR; j += FAR) for (s32 i = -FAR; i <= FAR; i += FAR) around += light_of(texel_of(d, palette, u + i, v + j));
    const float is = (here + 0.02f) / (around / 9 + 0.02f);
    return is > 0.66f && is < 0.86f;
}

/* ---- all of it ---- */

typedef struct { float near; u16 kept; u8 on, shade; } Texel;

/* the outline from above or from the side: how far each texel in it is from its end */
/* A unit projects its best detail. A player projects four articulated parts
 * together, but each retains its own point numbers and original normals. */
typedef struct {
    u8 *part[4];
    u32 count, page, base;
    bool flight;
} Surface;

typedef struct { u32 part, four, index, points; } Faces;

static bool next_face(const Surface *surface, Faces *f, const float out[2], Polygon *p)
{
    while (f->part < surface->count) {
        u8 *const own = surface->part[f->part];
        if (!f->points) f->points = points_of(own, s_point);
        if (f->index < many_of(own, f->four)) {
            if (!polygon_of(own, surface->flight, f->four, f->index++, s_point, f->points, out, p)) continue;
            if (surface->page) p->palette = word(p->words) >> 22 & 7; /* CLUT row, not a unit index */
            if (p->size >= 0.01f) return true;
            continue;
        }
        f->index = 0;
        if (++f->four == 2) { ++f->part; f->four = f->points = 0; }
    }
    return false;
}

/* Player CLUTs do not identify unit materials. Use the canopy islands on the
 * 256-square player sheets, and leave the aft nozzle faces on the disc page.
 * The selector's reduced UVs are half size. Y increases down. */
static u8 player_material(const Surface *surface, u32 type, const Polygon *p, bool tail_badge)
{
    static const u8 glass[31][4] = {
        [1]={12,30,87,64}, [2]={27,0,85,40}, [3]={26,0,83,39}, [4]={0,66,34,142},
        [6]={0,174,37,255}, [10]={128,0,161,39}, [11]={125,0,153,75},
        [12]={10,25,87,65}, [13]={26,0,85,40}, [16]={99,0,130,68},
        [17]={0,0,30,43}, [19]={43,11,67,177}, [29]={0,0,30,43}
    };
    float y = 0, z = 0;
    u32 u = 0, v = 0;
    for (u32 k = 0; k < p->corners; ++k) {
        y += p->at[k].y; z += p->at[k].z;
        u += p->uv[k] & 255; v += p->uv[k] >> 8;
    }
    const u32 scale = surface->flight ? 1 : 2;
    u = scale * u / p->corners; v = scale * v / p->corners;
    if (type < 31) {
        const u8 *const g = glass[type];
        if (u >= g[0] && v >= g[1] && u < g[2] && v < g[3]) return GLASS;
    }
    const P3 lo = s_sheet.low, hi = s_sheet.high;
    const float aft = (hi.z - z / (float)p->corners) / (hi.z - lo.z);
    const float height = (hi.y - y / (float)p->corners) / (hi.y - lo.y);
    if (aft > 0.72f && p->normal.z < -0.75f && height < 0.64f) return KEPT;
    if (aft > 0.55f && height > 0.52f && fabsf(p->normal.x) > 0.55f) return FIN;
    /* A tall triangle can join the tip of a stabilizer to two roots.
     * Its centroid is then below the fin threshold (notably on Su-37).
     * Keep the whole side panel for paints that need the tail. */
    if (tail_badge && aft > 0.65f && fabsf(p->normal.x) > 0.75f)
        for (u32 k = 0; k < p->corners; ++k)
            if (p->at[k].y < lo.y + 0.32f * (hi.y - lo.y)) return FIN;
    return PAINTED;
}

static bool outline(Sheet *s, u32 way, const Surface *surface, const float out[2])
{
    const u32 view = way ? LEFT : TOP;
    const s32 w = s->out_wide[way] = s->wide[view], h = s->out_tall[way] = s->tall[view];
    u8 *const rim = s->rim[way] = calloc((u32)(w * h), 1), *const edge = s->edge[way] = calloc((u32)(w * h), 1);
    if (!rim || !edge) return false;
    Polygon p;
    for (Faces f = { 0 }; next_face(surface, &f, out, &p); ) {
        for (u32 t = 0; t < p.corners - 2; ++t) {
            float a[3], b[3], near;
            for (u32 c = 0; c < 3; ++c) { seen(s, view, p.at[k_threes[t][c]], &a[c], &b[c], &near); a[c] *= s->scale[view]; b[c] *= s->scale[view]; }
            EACH_TEXEL(a[0], b[0], a[1], b[1], a[2], b[2], w, h, rim[w * j + i] = 255;);
        }
    }
    for (s32 j = 0; j < h; ++j) for (s32 i = 0, run = 0; i < w; ++i) { run = rim[w * j + i] ? run + (run < 255) : 0; edge[w * j + i] = (u8)run; }
    #define RIM_AT(i, j) ((i) < 0 || (j) < 0 || (i) >= w || (j) >= h ? 0 : rim[w * (j) + (i)])
    for (s32 j = 0; j < h; ++j) for (s32 i = 0; i < w; ++i) {
        if (!rim[w * j + i]) continue;
        s32 d = RIM_AT(i - 1, j) + 3; const s32 e = RIM_AT(i, j - 1) + 3, f = RIM_AT(i - 1, j - 1) + 4, g = RIM_AT(i + 1, j - 1) + 4;
        if (e < d) d = e;
        if (f < d) d = f;
        if (g < d) d = g;
        rim[w * j + i] = (u8)(d < 255 ? d : 255);
    }
    for (s32 j = h; j--;) for (s32 i = w; i--;) {
        if (!rim[w * j + i]) continue;
        s32 d = rim[w * j + i]; const s32 c = RIM_AT(i + 1, j) + 3, e = RIM_AT(i, j + 1) + 3, f = RIM_AT(i + 1, j + 1) + 4, g = RIM_AT(i - 1, j + 1) + 4;
        if (c < d) d = c;
        if (e < d) d = e;
        if (f < d) d = f;
        if (g < d) d = g;
        rim[w * j + i] = (u8)d;
    }
    #undef RIM_AT
    return true;
}

/* the nearest of the 15 bits, and of those as near the one that keeps the tint: a grey stays grey */
static u16 to_555(u32 rgb, float by)
{
    float want[3], low[3], best = 1e9f;
    u32 out = 0;
    for (u32 k = 0; k < 3; ++k) { want[k] = least(31, (float)(rgb >> (16 - 8 * k) & 255u) * by * 31 / 255); low[k] = floorf(want[k]); }
    for (u32 up = 0; up < 8; ++up) {
        float off[3];
        u32 is = 0x8000u;
        for (u32 k = 0; k < 3; ++k) { const float v = least(31, low[k] + (float)(up >> k & 1)); off[k] = v - want[k]; is |= (u32)v << 5 * k; }
        const float light = off[0] * 0.3f + off[1] * 0.59f + off[2] * 0.11f, a = off[0] - off[1], b = off[2] - off[1], far = light * light + 1.5f * (a * a + b * b);
        if (far < best) { best = far; out = is; }
    }
    return (u16)out;
}
static void put_texel(u8 *page, s32 x, s32 y, u32 is)
{
    u8 *const at = page + 128 * y + x / 2;
    *at = (u8)(x & 1 ? (*at & 15u) | is << 4 : (*at & 0xF0u) | is);
}

static u16 between(u16 a, u16 b)
{
    u32 out = 0x8000u;
    for (u32 k = 0; k < 15; k += 5) out |= (((u32)a >> k & 31u) + ((u32)b >> k & 31u) + 1) / 2 << k;
    return (u16)out;
}
/* Reference locations on the AC3 stand-ins. Coordinates are percentages in
 * the projected pictures: nose to tail, then top to bottom (port to starboard
 * for TOP). A named blank is deliberate, never a request for a factory mark. */
typedef struct {
    const char *name;
    u8 fin, aft, down, wing, chord, across;
    bool pair;
} GuestLayout;
static const GuestLayout k_guests[] = {
    { "CIPHER",    BADGE_GALM,     90, 25, BADGE_USTIO,   68, 13, true },
    { "GRABACR 1", BADGE_GRABACR,  83, 24 },
    { "ZOE",       BADGE_NONE },
    { "PIXY",      BADGE_GALM,     90, 25, BADGE_USTIO,   68, 13, true },
    { "ARCHANGE",  BADGE_SOL,      80, 36, BADGE_ERUSEA,  71, 10, true },
    { "YELLOW 13", BADGE_YELLOW,   80, 37 },
    { "MOBIUS 1",  BADGE_MOBIUS,   79, 27, BADGE_ISAF,    67, 17 },
    { "OFNIR 1",   BADGE_OFNIR,    80, 35 },
    /* No upright fin on the XFA-36A. Use the stock GR port panel. */
    { "PASTERNAK", BADGE_NONE,      0,  0, BADGE_STRIGON, 71, 24 },
    { "HUGIN",     BADGE_NONE },
    { "ARES",      BADGE_LUX22,    79, 37 },
    { "SELENE",    BADGE_NONE },
    { "WIT",       BADGE_SOL,      80, 36, BADGE_ERUSEA,  71, 10, true },
    { "TRIGGER",   BADGE_STRIKES,  79, 36 },
    { "BLAZE",     BADGE_RAZGRIZ,  90, 34 },
};

typedef struct { const GuestLayout *guest; const WingMark *local; } Markings;

static Markings markings_for(const char *name, u32 type)
{
    if (!name) return (Markings){ 0 };
    for (u32 k = 0; k < sizeof k_guests / sizeof *k_guests; ++k)
        if (!strcmp(k_guests[k].name, name)) return (Markings){ .guest = &k_guests[k] };
    if (!type || type > 30) return (Markings){ 0 };
    return (Markings){ .local = &k_factory_marks[type <= 9 ? 0 : type <= 17 ? 1 : type <= 25 ? 2 : 3] };
}

static bool custom_mark(const Job *job, u32 view)
{
    for (u32 k = 0; k < job->layers; ++k) {
        const Layer *l = &job->layer[k];
        if (l->shape != MARK || !(l->views & (1u << view))) continue;
        if (view == TOP || !(l->on & OFF_FIN)) return true;
    }
    return false;
}

typedef struct { s32 along, across, size; } WingPlace;

/* Find the largest common square of uninterrupted wing skin. run[i+1] is the
 * side of the largest such square ending at (i,j), in both halves at once.
 * Prefer a margin of one texel, then the spot 60% of the way out. */
static WingPlace wing_place(const Texel *texel, s32 w, s32 h)
{
    u8 run[SIDE + 1] = { 0 };
    WingPlace best = { 0 };
    s32 score = -1;
    for (s32 j = 0; j < h / 2; ++j) {
        s32 diag = 0;
        for (s32 i = 0; i < w; ++i) {
            const s32 up = run[i + 1];
            s32 n = diag < up ? diag : up;
            if (n > run[i]) n = run[i];
            diag = up;
            if (texel[w * j + i].on != PAINTED || texel[w * (h - 1 - j) + i].on != PAINTED) n = 0;
            else ++n;
            run[i + 1] = (u8)n;
            if (n < 7) continue;
            const s32 side = n >= 23 ? 23 : n >= 17 ? 17 : n >= 11 ? 11 : 7, pad = n >= side + 2;
            const s32 a = i - side / 2 - pad, b = j - side / 2 - pad;
            if (100 * a < 35 * w || 100 * a > 83 * w || 100 * b < 10 * h || 100 * b > 30 * h) continue;
            const s32 rank = (side + pad) * SIDE - abs(a - w * 63 / 100) - abs(b - h / 5);
            if (rank > score) {
                best = (WingPlace){ a - side / 2, b - side / 2, side };
                score = rank;
            }
        }
    }
    return best;
}

static u8 wing_pixel(const WingMark *mark, s32 side, s32 x, s32 y)
{
    const s32 start = side == 23 ? 0 : side == 17 ? 529 : side == 11 ? 818 : 939;
    const s32 at = start + y * side + x;
    return (mark->pixels[at / 4] >> (2 * (at & 3))) & 3;
}

/* Stamp after edge mixing, before making the CLUT. One pixel is one texel.
 * Read both upright with the nose up, including on a turned atlas patch. */
static void stamp_wings(Job *job, const WingMark *mark, const Texel *texel, s32 w, s32 h, u8 *is, u32 *area)
{
    const WingPlace p = wing_place(texel, w, h);
    if (!p.size || job->colours > 32 - 3) return;
    u8 ink[3];
    for (u32 k = 0; k < 3; ++k) ink[k] = colour_of(job, mark->ink[k]);
    for (s32 y = 0; y < p.size; ++y) for (s32 x = 0; x < p.size; ++x) {
        const u8 c = wing_pixel(mark, p.size, x, y);
        if (!c) continue;
        for (s32 wing = 0; wing < 2; ++wing) {
            const s32 j = (wing ? h - p.across - p.size : p.across) + x;
            u8 *const pixel = &is[w * j + p.along + y];
            --area[*pixel];
            *pixel = ink[c - 1];
            ++area[*pixel];
        }
    }
}

static u8 badge_pixel(const Insignia *badge, s32 n, s32 x, s32 y)
{
    const s32 at = (n == 15 ? 0 : n == 9 ? 225 : n == 7 ? 306 : 355) + y * n + x;
    return (badge->pixels[at / 4] >> (2 * (at & 3))) & 3;
}

/* Seek only in the nominated panel. Test ink, not transparent corners.
 * Left and right side projections both start at the nose. */
static WingPlace badge_place(const GuestLayout *g, u32 view, const Texel *texel, s32 w, s32 h)
{
    const bool top = view == TOP;
    const u32 id = top ? g->wing : g->fin;
    if (!id) return (WingPlace){ 0 };
    const s32 ax = w * (top ? g->chord : g->aft) / 100;
    const s32 ay = h * (top ? g->across : g->down) / 100;
    const s32 limit = top ? (id == BADGE_ERUSEA ? 5 : 7) : id == BADGE_STRIKES ? 15 : 9;
    const s32 dx = w / 25, dy = h / (top ? 20 : 8);
    WingPlace best = { 0 };
    for (s32 n = limit; n >= 5; n = n == 15 ? 9 : n - 2) {
        s32 distance = 1 << 30;
        for (s32 b = ay - dy; b <= ay + dy; ++b) for (s32 a = ax - dx; a <= ax + dx; ++a) {
            const s32 d = (a - ax) * (a - ax) + (b - ay) * (b - ay);
            const s32 i = a - n / 2, j = b - n / 2;
            if (d >= distance || i < 0 || j < 0 || i + n > w || j + n > h) continue;
            bool fits = true;
            for (s32 y = 0; fits && y < n; ++y) for (s32 x = 0; x < n; ++x) {
                if (!badge_pixel(&k_badges[id], n, x, y)) continue;
                if (top) {
                    fits = texel[(j + x) * w + i + y].on == PAINTED &&
                        (!g->pair || texel[(h - j - n + x) * w + i + y].on == PAINTED);
                } else fits = texel[(j + y) * w + i + (view == RIGHT ? n - 1 - x : x)].on == FIN;
                if (!fits) break;
            }
            if (fits) {
                best = (WingPlace){ i, j, n };
                distance = d;
            }
        }
        if (best.size) break;
    }
    return best;
}

static void stamp_guest(Job *job, const GuestLayout *g, u32 view, const Texel *texel, s32 w, s32 h, u8 *is, u32 *area)
{
    if (view != TOP && view != LEFT && view != RIGHT) return;
    if (job->colours > 32 - 3 || custom_mark(job, view)) return;
    const WingPlace p = badge_place(g, view, texel, w, h);
    const s32 n = p.size;
    if (!n) return;
    const bool top = view == TOP;
    const Insignia *badge = &k_badges[top ? g->wing : g->fin];
    u8 ink[3];
    for (u32 k = 0; k < 3; ++k) ink[k] = colour_of(job, badge->ink[k]);
    for (s32 y = 0; y < n; ++y) for (s32 x = 0; x < n; ++x) {
        const u8 c = badge_pixel(badge, n, x, y);
        if (!c) continue;
        for (s32 wing = 0; wing <= (top && g->pair); ++wing) {
            const s32 i = p.along + (top ? y : view == RIGHT ? n - 1 - x : x);
            const s32 j = (wing ? h - p.across - n : p.across) + (top ? x : y);
            u8 *pixel = &is[w * j + i];
            --area[*pixel];
            *pixel = ink[c - 1];
            ++area[*pixel];
        }
    }
}

static void picture(Job *job, Markings mark, const Sheet *s, u32 view, Texel *texel, u8 *is, u8 *page, u16 colours[16])
{
    enum { COLOURS = 32, HALVES = 64, NONE = 255 };         /* what a texel is: one of the colours; one of these + that, its darker one; or half of two */
    const s32 w = s->wide[view], h = s->tall[view];
    const float texels = s->scale[view];
    u32 area[2 * COLOURS + HALVES] = { 0 }, kept[2] = { 0, 0 }, halves = 0;
    struct { u8 a, b; } half_of[HALVES];
    static u32 s_light[2][64];
    memset(s_light, 0, sizeof s_light);
    /* the paint, a colour each; what is the disc's own, counted by how light it is */
    for (s32 j = 0; j < h; ++j) for (s32 i = 0; i < w; ++i) {
        Texel *const t = &texel[w * j + i];
        is[w * j + i] = NONE;
        if (!t->on) continue;
        if (t->on >= KEPT) { ++kept[t->on - KEPT]; ++s_light[t->on - KEPT][(u32)(light_of(t->kept) * 63)]; continue; }
        const float a = ((float)i + 0.5f) / texels, b = ((float)j + 0.5f) / texels;
        is[w * j + i] = paint_at(job, s, view, a, b, back(s, view, a, b, t->near), t->on == FIN);
    }
    /* where two colours meet, a texel can be half of each; it is asked at four places. (What has been changed here is over COLOURS.) */
    for (s32 j = 0; j < h; ++j) for (s32 i = 0; i < w; ++i) {
        const Texel *const t = &texel[w * j + i];
        u8 *const here = &is[w * j + i];
        if (*here == NONE) continue;
        const u8 own = *here;
        #define OTHER(at) ((at) < COLOURS && (at) != own)
        const bool edge = (i && OTHER(here[-1])) || (i < w - 1 && OTHER(here[1])) || (j && OTHER(here[-w])) || (j < h - 1 && OTHER(here[w]));
        #undef OTHER
        u32 others = 0;
        u8 other = own;
        for (u32 k = 0; edge && k < 4; ++k) {
            const float a = ((float)i + (k & 1 ? 0.75f : 0.25f)) / texels, b = ((float)j + (k & 2 ? 0.75f : 0.25f)) / texels;
            const u8 c = paint_at(job, s, view, a, b, back(s, view, a, b, t->near), t->on == FIN);
            if (c != own) { other = c; ++others; }
        }
        if (others == 2) {
            const u8 a = own < other ? own : other, b = own < other ? other : own;
            u32 k = 0;
            while (k < halves && (half_of[k].a != a || half_of[k].b != b)) ++k;
            if (k == halves && halves < HALVES) { half_of[k].a = a; half_of[k].b = b; ++halves; }
            if (k < HALVES) *here = (u8)(2 * COLOURS + k);
        } else if (t->shade) *here = (u8)(COLOURS + own);
        ++area[*here];
    }
    if (mark.guest) stamp_guest(job, mark.guest, view, texel, w, h, is, area);
    else if (view == TOP && mark.local && !custom_mark(job, view)) stamp_wings(job, mark.local, texel, w, h, is, area);
    /* the palette, 1 to 15: the colours, the largest first; the disc's own; then the darker ones and the halves, as many as there is room for */
    u32 used = 1, many = 0, own_first[2], own_many[2];
    u8 order[COLOURS], at[2 * COLOURS + HALVES] = { 0 };
    u32 all_of[COLOURS] = { 0 };
    for (u32 k = 0; k < halves; ++k) { all_of[half_of[k].a] += area[2 * COLOURS + k]; all_of[half_of[k].b] += area[2 * COLOURS + k]; }
    for (u32 c = 0; c < job->colours; ++c) {
        all_of[c] += area[c] + area[COLOURS + c];
        if (!all_of[c]) continue;
        u32 k = many++;
        while (k && all_of[order[k - 1]] < all_of[c]) { order[k] = order[k - 1]; --k; }
        order[k] = (u8)c;
    }
    own_many[0] = !kept[0] ? 0 : view >= AHEAD ? 6 : 3;
    own_many[1] = !kept[1] ? 0 : 2;
    if (many > 11) many = 11;
    if (own_many[0] + own_many[1] + many > 15) own_many[0] = 15 - many - own_many[1];
    for (u32 k = 0; k < many; ++k) { at[order[k]] = (u8)used; colours[used++] = to_555(job->colour[order[k]], 1); }
    for (u32 k = 0; k < 2; ++k) { own_first[k] = used; used += own_many[k]; }
    for (u32 c = 0; c < job->colours; ++c) {                /* (one there was no room for: as the nearest) */
        s32 far = 1 << 30;
        const bool without = all_of[c] && !at[c];
        for (u32 k = 0; without && k < many; ++k) {
            s32 is_far = 0;
            for (u32 m = 0; m < 24; m += 8) { const s32 d = (s32)(job->colour[c] >> m & 255u) - (s32)(job->colour[order[k]] >> m & 255u); is_far += d * d; }
            if (is_far < far) { far = is_far; at[c] = at[order[k]]; }
        }
    }
    for (u32 c = 0; c < COLOURS; ++c) at[COLOURS + c] = at[c];
    for (u32 k = 0; k < halves; ++k) at[2 * COLOURS + k] = at[half_of[k].a];
    while (used < 16) {
        u32 best = 0;
        for (u32 k = COLOURS; k < 2 * COLOURS + halves; ++k) if (area[k] > area[best] || !best) best = k;
        if (area[best] < 12) break;
        area[best] = 0;
        at[best] = (u8)used;
        colours[used++] = best < 2 * COLOURS ? to_555(job->colour[best - COLOURS], 0.89f)
                                             : between(to_555(job->colour[half_of[best - 2 * COLOURS].a], 1), to_555(job->colour[half_of[best - 2 * COLOURS].b], 1));
    }
    /* the disc's own, in as many parts of light as there is room for */
    u8 own_at[2][64] = { { 0 } };
    for (u32 o = 0; o < 2; ++o) {
        if (!own_many[o]) continue;
        u32 so_far = 0;
        float mean[8][4] = { { 0 } };
        for (u32 k = 0; k < 64; ++k) { own_at[o][k] = (u8)least((float)(own_many[o] - 1), (float)so_far * (float)own_many[o] / (float)kept[o]); so_far += s_light[o][k]; }
        for (s32 k = 0; k < w * h; ++k) if (texel[k].on == KEPT + o) {
            const u32 c = own_at[o][(u32)(light_of(texel[k].kept) * 63)];
            for (u32 m = 0; m < 3; ++m) mean[c][m] += (float)(texel[k].kept >> 5 * m & 31u);
            ++mean[c][3];
        }
        for (u32 k = 0; k < own_many[o]; ++k) {
            const float n = most(mean[k][3], 1);
            colours[own_first[o] + k] = (u16)(0x8000u | (u32)(mean[k][0] / n + 0.5f) | (u32)(mean[k][1] / n + 0.5f) << 5 | (u32)(mean[k][2] / n + 0.5f) << 10);
        }
    }
    for (s32 k = 0; k < w * h; ++k) {
        const Texel *const t = &texel[k];
        is[k] = !t->on ? 0 : t->on >= KEPT ? (u8)(own_first[t->on - KEPT] + own_at[t->on - KEPT][(u32)(light_of(t->kept) * 63)]) : at[is[k]];
    }
    /* around it, for polygons of the lesser details and between two texels */
    for (u32 round = 0; round < 4; ++round) {
        for (s32 j = 0; j < h; ++j) for (s32 i = 0; i < w; ++i) {
            u8 *const here = &is[w * j + i];
            if (*here) continue;
            const u8 n = i ? here[-1] : 0, e = i < w - 1 ? here[1] : 0, u = j ? here[-w] : 0, d = j < h - 1 ? here[w] : 0;
            const u8 from = n && n < 128 ? n : e && e < 128 ? e : u && u < 128 ? u : d && d < 128 ? d : 0;
            if (from) *here = (u8)(from | 128);
        }
        for (s32 k = 0; k < w * h; ++k) is[k] &= 127;
    }
    const u8 rest = many ? at[order[0]] : 1;
    for (s32 j = -PAD; j < h + PAD; ++j) for (s32 i = -PAD; i < w + PAD; ++i) {
        const s32 ci = i < 0 ? 0 : i >= w ? w - 1 : i, cj = j < 0 ? 0 : j >= h ? h - 1 : j;
        const u8 c = is[w * cj + ci] ? is[w * cj + ci] : rest;
        const s32 x = s->x[view] + (s->turned[view] ? j : i), y = s->y[view] + (s->turned[view] ? i : j);
        put_texel(page, x, y, c);
    }
}

static bool project(const Paint *paint, u32 type, const Surface *surface, u32 details,
                    const Disc disc, u8 *page, u16 colours[PAINTED_PALETTES][16])
{
    const Parts parts = parts_of(type);
    const Markings mark = markings_for(paint->whose, type);
    const bool tail_badge = mark.guest && mark.guest->fin;
    const bool player = surface->page != 0;
    float out[2] = { 0, 0 };
    memset(&s_sheet, 0, sizeof s_sheet);
    for (u32 k = 0; k < 256; ++k) s_cos[k] = cosf((float)k * 6.2831853f / 256);
    s_sheet.low = (P3){ 1e9f, 1e9f, 1e9f };
    s_sheet.high = (P3){ -1e9f, -1e9f, -1e9f };
    for (u32 d = 0; d < surface->count; ++d) {
        const u32 n = points_of(surface->part[d], s_point);
        for (u32 i = 0; i < n; ++i) {
            const P3 p = s_point[i];
            s_sheet.low = (P3){ least(s_sheet.low.x, p.x), least(s_sheet.low.y, p.y), least(s_sheet.low.z, p.z) };
            s_sheet.high = (P3){ most(s_sheet.high.x, p.x), most(s_sheet.high.y, p.y), most(s_sheet.high.z, p.z) };
        }
    }
    if (s_sheet.low.x >= s_sheet.high.x || s_sheet.low.y >= s_sheet.high.y || s_sheet.low.z >= s_sheet.high.z) return false;
    static const float as_is[2] = { 1, 1 };
    Polygon face;
    for (Faces f = { 0 }; next_face(surface, &f, as_is, &face); ) {
        const Polygon p = face;
        P3 c = { 0, 0, 0 };
        for (u32 i = 0; i < p.corners; ++i) { c.x += p.at[i].x / (float)p.corners; c.y += p.at[i].y / (float)p.corners; c.z += p.at[i].z / (float)p.corners; }
        out[f.four] += p.size * (p.normal.x * c.x + p.normal.y * (c.y - (s_sheet.low.y + s_sheet.high.y) / 2) + p.normal.z * (c.z - (s_sheet.low.z + s_sheet.high.z) / 2));
    }
    P3 fin = { 0, 0, 0 };
    for (Faces f = { 0 }; next_face(surface, &f, out, &face); ) {
        const Polygon p = face;
        if (player ? player_material(surface, type, &p, tail_badge) != FIN : !(parts.fin >> p.palette & 1)) continue;
        for (u32 i = 0; i < p.corners; ++i) { fin.x += p.size; fin.y += p.size * p.at[i].y; fin.z += p.size * p.at[i].z; }
    }
    if (fin.x > 0) { fin.y /= fin.x; fin.z /= fin.x; }
    lay_out(&s_sheet);
    u32 largest = 0;
    for (u32 v = 0; v < VIEWS; ++v) if ((u32)(s_sheet.wide[v] * s_sheet.tall[v]) > largest) largest = (u32)(s_sheet.wide[v] * s_sheet.tall[v]);
    Job *const job = malloc(sizeof *job);
    Texel *const texel = malloc(largest * sizeof *texel);
    u8 *const is = malloc(largest);
    const bool fine = job && texel && is && outline(&s_sheet, 0, surface, out) && outline(&s_sheet, 1, surface, out);
    if (fine) {
        read_layers(job, paint->layers);
        add_emblems(job, &s_sheet, paint->whose, fin);
        memset(page, 0, PAINTED_PAGE);
        memset(colours, 0, 32 * PAINTED_PALETTES);
        for (u32 v = 0; v < VIEWS; ++v) {
            const s32 w = s_sheet.wide[v], h = s_sheet.tall[v];
            memset(texel, 0, (u32)(w * h) * sizeof *texel);
            memset(is, 0, (u32)(w * h));
            for (Faces f = { 0 }; next_face(surface, &f, out, &face); ) {
                const Polygon p = face;
                if (view_of(p.normal) != v) continue;
                const u32 bit = 1u << p.palette;
                const u8 on = player ? player_material(surface, type, &p, tail_badge) : parts.glass & bit ? GLASS : (parts.metal | parts.glows) & bit ? KEPT : parts.fin & bit ? FIN : PAINTED;
                const float lit = player || (parts.glows & bit) ? 1 : least(parts.glass & bit ? 1 : 1.6f, (float)(p.q[8] + p.q[9] + p.q[10] + p.q[12] + p.q[13] + p.q[14] + p.q[16] + p.q[17] + p.q[18]) / 9 / 90);
                for (u32 t = 0; t < p.corners - 2; ++t) {
                    float a[3], b[3], near[3], tu[3], tv[3];
                    for (u32 c = 0; c < 3; ++c) {
                        const u32 i = k_threes[t][c];
                        seen(&s_sheet, v, p.at[i], &a[c], &b[c], &near[c]);
                        a[c] *= s_sheet.scale[v]; b[c] *= s_sheet.scale[v];
                        tu[c] = (float)(p.uv[i] & 255u); tv[c] = (float)(p.uv[i] >> 8);
                    }
                    EACH_TEXEL(a[0], b[0], a[1], b[1], a[2], b[2], w, h,
                        Texel *const to = &texel[w * j + i];
                        const float at = pu * near[0] + pv * near[1] + pw * near[2];
                        if (to->on && to->near >= at) continue;
                        const s32 x = (s32)(pu * tu[0] + pv * tu[1] + pw * tu[2] + 0.5f); const s32 y = (s32)(pu * tv[0] + pv * tv[1] + pw * tv[2] + 0.5f);
                        to->near = at; to->on = on;
                        to->shade = on == PAINTED && !parts.camouflaged && shade_of(&disc, p.palette, x, y);
                        if (on >= KEPT) {
                            const u16 c = texel_of(&disc, p.palette, x, y);
                            to->kept = 0x8000u;
                            const bool glass = on == GLASS;           /* (it is green on one and brown on the other) */
                            const float grey = light_of(c) * 31;
                            for (u32 m = 0; m < 3; ++m) {
                                const float own = glass ? grey * 0.42f * lit + (m == 2 ? 2 : 1) : (float)(c >> 5 * m & 31u) * lit;
                                to->kept |= (u16)((u32)(s32)least(31, own) << 5 * m);
                            }
                        });
                }
            }
            picture(job, mark, &s_sheet, v, texel, is, page, colours[v]);
        }
        /* the polygons, of all details: where they lie in the pictures, and their light */
        for (u32 d = 0; d < details; ++d) {
            static float s_lit[POINTS][2];
            u8 *const own = surface->part[d];
            const u32 points = points_of(own, s_point);
            memset(s_lit, 0, sizeof s_lit);
            for (u32 pass = player ? 1 : 0; pass < 2; ++pass) for (u32 four = 0; four < 2; ++four) for (u32 k = 0; k < many_of(own, four); ++k) {
                Polygon p;
                if (!polygon_of(own, surface->flight, four, k, s_point, points, out, &p)) continue;
                if (player && (p.size < 0.01f || player_material(surface, type, &p, tail_badge) >= KEPT)) continue;
                const float up = -p.normal.y, lit = up > 0 ? 0.82f + 0.18f * up : 0.82f + 0.30f * up;
                if (!pass) { for (u32 c = 0; c < p.corners; ++c) { s_lit[p.point[c]][0] += lit * p.size; s_lit[p.point[c]][1] += p.size; } continue; }
                const u32 v = view_of(p.normal);
                u32 uv[4];
                for (u32 c = 0; c < p.corners; ++c) {
                    float a, b, near;
                    seen(&s_sheet, v, p.at[c], &a, &b, &near);
                    const s32 i = (s32)most(0, least((float)s_sheet.wide[v] - 1, floorf(a * s_sheet.scale[v]))), j = (s32)most(0, least((float)s_sheet.tall[v] - 1, floorf(b * s_sheet.scale[v])));
                    uv[c] = (u32)(s_sheet.x[v] + (s_sheet.turned[v] ? j : i)) | (u32)(s_sheet.y[v] + (s_sheet.turned[v] ? i : j)) << 8;
                    if (player || (parts.glows >> p.palette & 1)) continue;
                    const u8 is_lit = (u8)(s32)(128 * (0.5f * lit + 0.5f * s_lit[p.point[c]][0] / s_lit[p.point[c]][1]));
                    memset(p.q + 8 + 4 * c, is_lit, 3);
                }
                const u32 pg = player ? surface->page : word(p.words + 4) >> 16;
                const u32 to[3] = { uv[0] | (surface->base + v) << 16, uv[1] | pg << 16, uv[2] | (four ? uv[3] << 16 : word(p.words + 8) & 0xFFFF0000u) };
                memcpy(p.words, to, 12);
            }
        }
    }
    free(job); free(texel); free(is);
    for (u32 k = 0; k < 2; ++k) { free(s_sheet.rim[k]); free(s_sheet.edge[k]); }
    return fine;
}

bool paint_model(const Paint *paint, u32 type, u8 *model, u32 details, const u32 detail_at[4],
                 const u8 *texels, u32 row, const u8 *palettes, u32 many, u8 *page, u16 colours[PAINTED_PALETTES][16])
{
    if (!details || details > 4) return false;
    Surface s = { .count = 1 };
    for (u32 k = 0; k < details; ++k) s.part[k] = model + detail_at[k];
    return project(paint, type, &s, details, (Disc){ texels, row, palettes, many }, page, colours);
}

/* Check all offsets while they are still relative. No UV is touched until
 * every part validates and all allocations for the projection succeed. */
static bool valid_part(const u8 *own, u32 bytes, bool flight)
{
    if (bytes < 28) return false;
    const u32 at = word(own + 12);
    if (at < 28 || at > bytes - 4) return false;
    const u32 n = word(own + at);
    if (!n || n > POINTS || (n + 2) / 3 > (bytes - at - 4) / 20) return false;
    for (u32 four = 0; four < 2; ++four) {
        const u32 list = word(own + 20 + 4 * four);
        if (!list) continue;
        const u32 stride = flight ? PLAYERS : four ? QUAD : TRIANGLE;
        if (list < 28 || list > bytes - 4 || word(own + list) > (bytes - list - 4) / stride) return false;
        for (u32 i = 0; i < word(own + list); ++i)
            for (u32 c = 0; c < 3 + four; ++c)
                if (own[list + 8 + i * stride + c] >= n) return false;
    }
    return true;
}

bool paint_player(const Paint *paint, u32 type, u8 *pack, u32 bytes, bool flight,
                  const u8 *texels, const u8 *palettes, u32 target, u32 base,
                  u8 *page, u16 colours[PAINTED_PALETTES][16])
{
    Surface s = { .flight = flight, .page = target, .base = base };
    if (!target || !texels || !palettes) return false;
    if (flight) {
        /* Glow and the secondary poses have no skin of their own. */
        static const u8 first[4] = { 1, 2, 7, 9 };
        if (bytes < 52 || word(pack) != 12) return false;
        for (u32 i = 0; i < 4; ++i) {
            const u32 at = word(pack + 4 + 4 * first[i]), end = word(pack + 8 + 4 * first[i]);
            if (at < 52 || at >= end || end > bytes || !valid_part(pack + at, end - at, true)) return false;
            if (!i || word(pack + at + word(pack + at + 12)) > 3) s.part[s.count++] = pack + at;
        }
    } else {
        if (!valid_part(pack, bytes, false)) return false;
        s.part[s.count++] = pack;
    }
    return project(paint, type, &s, s.count, (Disc){ texels, flight ? 128u : 64u, palettes, 8 }, page, colours);
}

__attribute__((weak)) const Emblem *emblem(const char *name, u32 length) { (void)name; (void)length; return NULL; }
