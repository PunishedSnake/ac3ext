/*
 * logic/clouds.c - clouds with a volume (CLOUDS).
 *
 * The original has two layers of flat squares, which are lines from below and
 * from the side. Here the lower one is a field of cumulus: each cloud a dozen
 * lumps (tools/cloud_puffs.py) about a flat base, every lump turned to the
 * eye, bright where it looks up and towards the sun, as dark as the haze
 * below. This is how Microsoft Flight Simulator 2004 made its clouds, on
 * cards not much faster than this one (N. Wang, "Realistic and Fast Cloud
 * Rendering"). The upper layer is the same way a field of flatter, thinner
 * ones close together, as altocumulus is.
 *
 * None goes through a mountain: each asks how high the land is below it
 * (far_land_top) and lies above that, as clouds do on ridges; where the land is
 * much higher than their layer there are fewer.
 *
 * Where they are comes from the place alone: the sky is a grid of cells, and
 * a cell's numbers say whether it has a cloud, where in it, how large and what
 * shape. So nothing is kept, a replay has the same sky, and one that is flown
 * away from is there again on the way back. How high they are and how many
 * comes from the mission's own numbers, their colours from its haze and sun.
 *
 * What it costs is how many pixels are drawn over each other. That is kept
 * within bounds three ways: a cloud has as many lumps as its size on the
 * screen asks for (the last one comes and goes slowly); a lump that is close
 * fades away, and with the eye inside of one the picture whitens instead,
 * which is one rectangle; and when the sum is above what there is for them
 * (k_budget), the largest have fewer until it is not.
 *
 * All of that goes by how far away a thing is, never by its depth in the
 * picture, which changes when the eye only turns: with depths, clouds came and
 * went as one looked about. And a lump stands upright where it is: what is up
 * on the screen is the same direction only in the middle of it, so with one for
 * all, those near the edges turned with the aircraft's roll.
 */
#include "logic/draw.h"
#include "logic/view_proj.h"
#include "logic/settings.h"
#include "logic/map_editor.h"

enum { LUMPS = 14, SHAPES = 6, MOST = 128, CELL = 13000 };        /* of a cloud; kinds of them; in a picture; units (0.2 m) */
static const float k_reach = 90000.0f, k_begin = 0.60f;         /* how far there are any; from which share of it on they fade */
/* Pixels of the original's picture, by how often the world is drawn (EDGE SMOOTHING). */
static const float k_budget[3] = { 4.5f * 76800.0f, 3.6f * 76800.0f, 2.4f * 76800.0f };

typedef struct { float x, y, z, r; u8 kind, turned; } Lump;     /* of a cloud one unit in half width; y up from its base */
typedef struct { float at[3], size, far, lumps; u8 shape; s8 sx, sz; float much, tall, thin; } Cloud;       /* at: relative to the eye; tall: of its width; thin: light comes through */

static Lump s_shape[SHAPES][LUMPS];
static bool s_made;
static float s_share = 1;               /* of the lumps they would like, what there was time for */
static float s_inside;                  /* how white the last picture was */
static float s_over_sun;                /* how much of a cloud was before the sun in the last picture */

static u32 scramble(u32 h) { h ^= h >> 16; h *= 0x7FEB352Du; h ^= h >> 15; h *= 0x846CA68Bu; return h ^ h >> 16; }
static u32 cell_noise(s32 x, s32 z, u32 what) { return scramble((u32)x * 0x9E3779B1u ^ scramble((u32)z * 0x85EBCA77u + what)); }
static float unit(u32 h) { return (float)(h & 0xFFFFu) / 65536.0f; }
static float blend(float a, float b, float t) { return a + (b - a) * t; }
static float smooth(float t) { t = AC3_CLAMP(t, 0.0f, 1.0f); return t * t * (3 - 2 * t); }

/* The first few of a shape make all of it, seen from afar: the middle, both
 * sides, the head; the rest fills in between, smaller. */
static void shapes_make(void)
{
    static const float k_first[5][4] = { { 0, 0.32f, 0, 0.62f }, { -0.58f, 0.20f, 0.08f, 0.48f }, { 0.60f, 0.18f, -0.10f, 0.45f }, { 0.10f, 0.54f, 0.05f, 0.44f }, { 0.05f, 0.18f, 0.50f, 0.46f } };
    s_made = true;
    for (u32 s = 0; s < SHAPES; ++s) for (u32 k = 0; k < LUMPS; ++k) {
        Lump *const l = &s_shape[s][k];
        const u32 h = cell_noise((s32)s, (s32)k, 77), g = scramble(h);
        const float a = unit(h) - 0.5f, b = unit(h >> 8) - 0.5f, c = unit(g) - 0.5f, d = unit(g >> 8) - 0.5f;
        if (k < 5) { l->x = k_first[k][0] + 0.26f * a; l->y = k_first[k][1] + 0.16f * b; l->z = k_first[k][2] + 0.26f * c; l->r = k_first[k][3] * (1 + 0.25f * d); }
        else {
            const s32 turn = (s32)((k - 5) * 4096 / (LUMPS - 5) + (u32)(600 * a));
            const float out = 0.60f + 0.44f * unit(g >> 4);
            l->x = out * (float)rsin(turn) / 4096.0f; l->z = 0.75f * out * (float)rcos(turn) / 4096.0f;
            l->y = 0.11f + (k & 1 ? 0.30f : 0.04f) * (1 - 0.5f * out) + 0.10f * b;
            l->r = 0.25f + 0.15f * (d + 0.5f);
        }
        l->kind = (u8)(g >> 12) % 7u; l->turned = g >> 20 & 1u;
    }
}

typedef struct { ViewProj p; float sun[3], lit[3], shade[3], haze[3]; } Light;

static void light_take(Light *l)
{
    const u32 sky = mem_r32(mem_r32(G_WORLD) + 580);
    view_proj(&l->p);
    l->p.t[0] = l->p.t[1] = l->p.t[2] = 0;
    /* the way to the sun (sun_directions), and its colour */
    const u32 way = mem_r32(0x800BCF90u) + 0x5C8 + 8;
    float long2 = 1;
    for (u32 c = 0; c < 3; ++c) { l->sun[c] = (float)mem_r16s(way + 2 * c); long2 += l->sun[c] * l->sun[c]; }
    for (u32 c = 0; c < 3; ++c) l->sun[c] /= sqrtf(long2);
    float tint[3], most = 1, bright = 0;
    for (u32 c = 0; c < 3; ++c) {
        l->haze[c] = blend((float)mem_r8(sky + 8 + c), (float)mem_r8(sky + 0x14 + c), 0.65f);      /* (the land's, and the sky's low down) */
        tint[c] = (float)mem_r16s(sky + 0x40 + 2 * c) / 16.0f + 1.5f * (float)mem_r16s(sky + 0x46 + 2 * c);
        most = AC3_MAX(most, tint[c]);
        bright += l->haze[c] / 3;
    }
    const float day = AC3_CLAMP(bright / 105.0f, 0.10f, 1.15f);
    for (u32 c = 0; c < 3; ++c) {
        l->lit[c] = AC3_MIN(l->haze[c] * 1.05f + 132.0f * day * tint[c] / most, 255.0f);
        l->shade[c] = l->haze[c] * 0.92f + 16.0f * day;
    }
}
/* The dark and the bright of one cloud, clear: how little of the haze is before
 * it; three colours and nothing, in 256ths. (Its texels go up to two times that.) */
typedef struct { s32 dark[3], more[3]; } Tones;
static void tones(const Light *l, float clear, Tones *t)
{
    for (u32 c = 0; c < 3; ++c) {
        const float dark = blend(l->haze[c] * 0.68f, l->shade[c] * 0.66f, clear), bright = blend(l->haze[c] * 0.68f, l->lit[c] * 0.66f, clear);
        t->dark[c] = (s32)(AC3_MIN(dark, 255.0f) * 256.0f);
        t->more[c] = (s32)(AC3_MIN(bright, 255.0f) * 256.0f) - t->dark[c];
    }
}
static u32 colour(const Tones *t, float up, float much)
{
    const s32 part = (s32)(AC3_CLAMP(up, 0.0f, 1.0f) * 256.0f);
    return ((u32)(t->dark[0] + (t->more[0] * part >> 8)) >> 8 & 255u) | ((u32)(t->dark[1] + (t->more[1] * part >> 8)) & 0xFF00u) |
           ((u32)(t->dark[2] + (t->more[2] * part >> 8)) << 8 & 0xFF0000u) | (u32)(AC3_MIN(much, 1.0f) * 128.0f) << 24;
}

static float wanted(float pixels) { return AC3_CLAMP(1.4f + pixels * 0.085f, 1.6f, (float)LUMPS); }      /* lumps, for so many pixels of half width */

/* Which way is up for something at v (as the eye has it), on the screen: where
 * it would go if it rose. Overhead and below there is no such way, and north
 * takes its place by and by. Back comes how much it is overhead: 1, or below: -1. */
static float upright(const Light *l, const float v[3], float away, float up[2])
{
    const float (*const r)[3] = (const float (*)[3])l->p.r;
    const float high = -(r[0][1] * v[0] + r[1][1] * v[1] + r[2][1] * v[2]) / away;
    const float north = smooth((AC3_ABS(high) - 0.86f) / 0.12f);
    float x = r[2][1] * v[0] - r[0][1] * v[2], y = r[2][1] * v[1] - r[1][1] * v[2];
    if (north > 0) {
        const float nx = r[0][2] * v[2] - r[2][2] * v[0], ny = r[1][2] * v[2] - r[2][2] * v[1];
        const float a = (1 - north) / sqrtf(x * x + y * y + 1), b = north / sqrtf(nx * nx + ny * ny + 1);
        x = x * a + nx * b; y = y * a + ny * b;
    }
    const float n = 1.0f / sqrtf(x * x + y * y + 1e-6f);
    up[0] = x * n; up[1] = y * n;
    return high;
}

/* A lump as one quad. x, y: its middle from the picture's; wide, half: half its
 * size, tall: how much of that along up; up as above; light: its palest and its darkest. A near one has corners
 * further out than the GS can count (docs/RENDER_CONTRACT.md: they came in at
 * the other side, a flicker on the way into a cloud): of that what is in the
 * picture is drawn, an upright rectangle with the same picture on it. */
static void quad(GsPuff *q, const Light *l, float x, float y, float wide, float half, float tall, const float up[2], const u32 light[2], bool turned)
{
    const float across = (AC3_ABS(up[0]) + AC3_ABS(up[1])) * wide, down = (AC3_ABS(up[0]) + AC3_ABS(up[1])) * half;
    const bool large = AC3_ABS(x) + across > 600.0f || AC3_ABS(y) + down > 600.0f;
    const float x0 = AC3_MAX(x - across, -164.0f), x1 = AC3_MIN(x + across, 164.0f), y0 = AC3_MAX(y - down, -124.0f), y1 = AC3_MIN(y + down, 124.0f);
    for (u32 k = 0; k < 4; ++k) {
        float a = k & 1 ? 1.0f : -1.0f, b = k & 2 ? -1.0f : 1.0f, px, py;         /* right, up */
        if (large) {
            px = k & 1 ? x1 : x0; py = k & 2 ? y1 : y0;
            const float dx = (px - x) / wide, dy = (py - y) / half;
            a = -up[1] * dx + up[0] * dy; b = (up[0] * dx + up[1] * dy) / tall;
        } else {
            px = x + (a * -up[1] + b * tall * up[0]) * wide;
            py = y + (a * up[0] + b * tall * up[1]) * half;
        }
        q->x[k] = (s16)((l->p.cx + px) * 16); q->y[k] = (s16)((l->p.cy + py) * 16);
        q->u[k] = (s16)((32.0f + (turned ? -31.5f : 31.5f) * a) * 16); q->v[k] = (s16)((32.0f - 31.5f * b) * 16);
        const s32 part = (s32)((1 - b) * 128.0f);
        u32 word = 0;
        for (u32 c = 0; c < 32; c += 8) {
            const s32 bright = (s32)(light[0] >> c & 255u), dark = (s32)(light[1] >> c & 255u);
            word |= (u32)AC3_CLAMP(bright + ((dark - bright) * part >> 8), 0, 255) << c;
        }
        q->rgba[k] = word;
    }
}

/* One cloud's, from the farthest to the nearest. deep: how much cloud there is about the eye. */
static float cloud_draw(const Light *l, const Cloud *c, float *deep, float *over_sun)
{
    typedef struct { float v[3], r, much, away; const Lump *l; } Seen;
    Seen seen[LUMPS];
    u32 n = 0;
    float pixels = 0;
    const float grown = 1.0f + 0.30f * smooth((6.0f - c->lumps) / 5.0f);        /* (few have to do for all) */
    /* is it near enough to be in it, and can it be before the sun? */
    const float far2 = c->at[0] * c->at[0] + c->at[1] * c->at[1] + c->at[2] * c->at[2], to_sun = c->at[0] * l->sun[0] + c->at[1] * l->sun[1] + c->at[2] * l->sun[2];
    const bool near = far2 < 7 * c->size * c->size, sunny = to_sun > 0 && far2 - to_sun * to_sun < 2 * c->size * c->size;
    for (u32 k = 0; k < LUMPS && (near || (float)k < c->lumps); ++k) {
        const Lump *const m = &s_shape[c->shape][k];
        Seen s = { .l = m, .r = m->r * c->size * grown, .much = AC3_MIN(c->lumps - (float)k, 1.0f) * c->much };
        const float x = c->at[0] + (float)c->sx * m->x * c->size, y = c->at[1] - m->y * c->size * c->tall, z = c->at[2] + (float)c->sz * m->z * c->size;
        s.away = sqrtf(x * x + y * y + z * z) + 1.0f;
        if (near) {                     /* (what is about the eye does not go by how many are drawn) */
            const float level = y / c->tall, inside = sqrtf(x * x + level * level + z * z) + 1.0f;       /* (a flat one ends sooner above and below) */
            *deep += c->much * smooth(1.35f - inside / (m->r * c->size));
            if (s.much <= 0) continue;
            s.much *= smooth((inside / s.r - 0.85f) / 0.80f);
        }
        if (sunny) {
            const float along = x * l->sun[0] + y * l->sun[1] + z * l->sun[2], off = x * x + y * y + z * z - along * along;
            if (along > 0 && off < 0.5f * s.r * s.r) *over_sun += 0.7f * s.much;
        }
        if (s.much < 0.02f) continue;
        view_at(&l->p, x, y, z, s.v);
        if (s.v[2] < 0.12f * s.r) continue;
        const float iz = 1.0f / s.v[2], half = s.r * l->p.h * iz, wide = s.r * l->p.hx * iz, px = AC3_ABS(s.v[0] * l->p.hx * iz), py = AC3_ABS(s.v[1] * l->p.h * iz);
        if (px > 160.0f + 1.42f * wide || py > 120.0f + 1.42f * half) continue;
        /* (what of it is in the picture) */
        pixels += AC3_MAX(AC3_MIN(px + wide, 160.0f) - AC3_MAX(px - wide, -160.0f), 0.0f) * AC3_MAX(AC3_MIN(py + half, 120.0f) - AC3_MAX(py - half, -120.0f), 0.0f);
        u32 at = n++;
        for (; at && seen[at - 1].away < s.away; --at) seen[at] = seen[at - 1];
        seen[at] = s;
    }
    if (!n) return 0;
    const u32 run = gr_pos();
    GsPuff *q = dr_puffs(n);
    if (!q) return 0;
    Tones t;
    tones(l, 1.0f - 0.88f * smooth(c->far * 1.25f - 0.12f), &t);
    for (u32 i = 0; i < n; ++i, ++q) {
        const Seen *const s = &seen[i];
        const Lump *const m = s->l;
        const float iz = 1.0f / s->v[2];
        float up[2];
        const float high = upright(l, s->v, s->away, up);
        /* bright where it is high in its cloud, and towards the sun; from
         * below only its dark side is seen, from above the bright one */
        const float side = (l->sun[0] * (float)c->sx * m->x + l->sun[2] * (float)c->sz * m->z) * 0.30f;
        float top = 0.44f + 0.75f * (m->y + 0.5f * m->r) + side, foot = 1.15f * (m->y - 0.35f * m->r) + side;
        if (high > 0) top = blend(top, foot, high * high); else foot = blend(foot, top, high * high);
        top = blend(top, 0.92f, c->thin); foot = blend(foot, 0.62f, c->thin);
        quad(q, l, s->v[0] * l->p.hx * iz, s->v[1] * l->p.h * iz, s->r * iz * l->p.hx, s->r * iz * l->p.h, blend(c->tall, 1.0f, high * high), up,
             (const u32[2]){ colour(&t, top, s->much), colour(&t, foot, s->much) }, m->turned);
        q->z = s->v[2];
        q->kind = m->kind;
    }
    /* behind and in front of the rest by its middle's depth */
    float middle[3];
    view_at(&l->p, c->at[0], c->at[1] - 0.4f * c->tall * c->size, c->at[2], middle);
    const s32 entry = AC3_CLAMP(((s32)middle[2] >> 3) - 12, 2, 4094);
    mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + 4 * (u32)entry, run, mem_r32(G_SCRATCH + 4)));
    return pixels;
}

/* ---- where they are ---- */

/* the game's two layers: height, how many of 128, how far each is above the last */
static u32 layer_of(u32 layer) { return mem_r32(mem_r32(mem_r32(G_WORLD) + 616) + 8 + 4 * layer); }

static const float k_tall[2] = { 1.0f, 0.34f };         /* how tall theirs are, of their width */

/* (one on the ground is mist: that stays the original's) */
bool clouds_take(u32 layer) { return g_setting[SET_CLOUDS] && (s16)layer_of(layer) < -600; }

/* All the clouds about, from one cell to the next: worked out when the eye comes
 * into another cell. In units of the world. */
typedef struct { float x, y, z, size; u32 g; } Place;
enum { PLACES = 256 };
typedef struct { Place at[PLACES]; u32 n, word, map; s32 x0, z0; bool whole; } Sky;
static Sky s_sky[2];

static const Sky *sky_of(u32 layer, const s32 eye[3])
{
    Sky *const s = &s_sky[layer];
    const u32 word = layer_of(layer);
    const s32 x0 = (eye[0] + (1 << 24)) / CELL, z0 = (eye[2] + (1 << 24)) / CELL;
    if (s->whole && s->word == word && s->map == g_map_generation && s->x0 == x0 && s->z0 == z0) return s;
    s->word = word; s->map = g_map_generation; s->x0 = x0; s->z0 = z0;
    s->n = 0;
    s->whole = true;
    const float base = (float)(s16)word, many = (float)AC3_MIN(word >> 16 & 255u, 128u) / 128.0f, chance = layer ? 0.25f + 0.55f * many : 0.20f + 0.40f * many;
    /* (the layers have a thickness: the game puts each cloud a step above the one before) */
    const float thick = AC3_MIN((float)(word >> 25) * 128.0f * many * (layer ? 4.0f : 1.0f), 18000.0f) + 400.0f;
    const s32 cells = (s32)(k_reach / CELL) + 1;
    for (s32 cz = z0 - cells; cz <= z0 + cells; ++cz) for (s32 cx = x0 - cells; cx <= x0 + cells; ++cx) {
        const float dx = (float)(cx - x0), dz = (float)(cz - z0), far = k_reach / CELL + 1.8f;
        if (dx * dx + dz * dz > far * far) continue;
        const u32 h = cell_noise(cx, cz, 1 + 8 * layer), g = scramble(h), bank = cell_noise(cx >> 2, cz >> 2, 2 + 8 * layer);
        if (unit(h) > chance * (0.45f + 1.1f * unit(bank)) || s->n == PLACES) continue;
        const float big = unit(g >> 4), wide = 2300.0f + 3600.0f * big * big + 900.0f * unit(bank >> 8);
        Place p = { .size = layer ? 1.15f * wide + 600.0f : wide, .g = g };
        p.x = (float)(cx * CELL - (1 << 24)) + CELL * (0.15f + 0.7f * unit(h >> 6));
        p.z = (float)(cz * CELL - (1 << 24)) + CELL * (0.15f + 0.7f * unit(h >> 12));
        p.y = base - thick * unit(g >> 10);
        /* above the land there, where that is as high; of those fewer, the more they had to rise */
        s32 top;
        if (!far_land_top((s32)p.x, (s32)p.z, (s32)(0.8f * p.size), &top)) s->whole = false;        /* (some of it is not known yet: again) */
        const float up = p.y + 0.34f * k_tall[layer] * p.size - ((float)top - 300.0f);
        if (up > 0) {
            if (unit(g >> 14) < AC3_MIN(up / 14000.0f, 0.65f)) continue;
            p.y -= up;
        }
        s->at[s->n++] = p;
    }
    return s;
}

/* Those of one layer that are in the picture into the list, the nearest first. */
static u32 field(const Light *l, u32 layer, Cloud *list, u32 n)
{
    const s32 eye[3] = { mem_r32s(G_SCRATCH + 8) >> 12, mem_r32s(G_SCRATCH + 12) >> 12, mem_r32s(G_SCRATCH + 16) >> 12 };
    const Sky *const sky = sky_of(layer, eye);
    const float sx = 160.0f / l->p.hx, sy = 120.0f / l->p.h, side = sqrtf(1 + sx * sx), over = sqrtf(1 + sy * sy), tall = k_tall[layer];
    for (const Place *p = sky->at; p < sky->at + sky->n; ++p) {
        Cloud c = { .at = { p->x - (float)eye[0], p->y - (float)eye[1], p->z - (float)eye[2] }, .size = p->size, .tall = tall, .thin = layer ? 0.75f : 0.0f };
        const float flat = c.at[0] * c.at[0] + c.at[2] * c.at[2];
        if (flat >= k_reach * k_reach) continue;
        /* outside of the picture? */
        float v[3];
        view_at(&l->p, c.at[0], c.at[1] - 0.4f * tall * c.size, c.at[2], v);
        const float ball = 1.35f * c.size;
        if (v[2] < -ball || AC3_ABS(v[0]) - v[2] * sx > ball * side || AC3_ABS(v[1]) - v[2] * sy > ball * over) continue;
        const u32 g = p->g;
        const float far = sqrtf(flat) / k_reach;
        c.far = far;
        c.much = (layer ? 0.62f : 0.96f) * smooth((1.0f - far) / (1.0f - k_begin));
        c.shape = (u8)((g >> 16) % SHAPES);
        c.sx = g >> 24 & 1u ? 1 : -1; c.sz = g >> 25 & 1u ? 1 : -1;
        const float half = c.size * l->p.h / (sqrtf(flat + c.at[1] * c.at[1]) + 1.0f);
        c.lumps = AC3_MAX((layer ? 0.7f : 1.0f) * wanted(half) * (1 - (1 - s_share) * smooth((half - 30.0f) / 90.0f)), 1.6f);      /* (the large ones are what costs) */
        /* the nearest first: at one entry what is put down later is drawn sooner */
        if (n == MOST) { if (far >= list[n - 1].far) continue; --n; }
        u32 at = n++;
        for (; at && list[at - 1].far > far; --at) list[at] = list[at - 1];
        list[at] = c;
    }
    return n;
}

/* How much cloud there is about a place in the world (three words, 1/4096 units):
 * 0 outside, above 1 well inside, by the same rule that whitens the picture with
 * the eye in one. Of the clouds the last picture had, out to k_reach from it. */
float clouds_about(u32 pos)
{
    float deep = 0;
    if (!s_made) return 0;
    const float at[3] = { (float)(mem_r32s(pos) >> 12), (float)(mem_r32s(pos + 4) >> 12), (float)(mem_r32s(pos + 8) >> 12) };
    for (u32 layer = 0; layer < 2; ++layer) {
        const Sky *const s = &s_sky[layer];
        if (!clouds_take(layer) || s->map != g_map_generation) continue;
        const float tall = k_tall[layer], much = layer ? 0.62f : 0.96f;
        for (const Place *p = s->at; p < s->at + s->n; ++p) {
            const float x = p->x - at[0], y = p->y - at[1], z = p->z - at[2], ball = 1.5f * p->size;
            if (AC3_ABS(x) > ball || AC3_ABS(z) > ball || AC3_ABS(y) > ball) continue;
            const float sx = p->g >> 24 & 1u ? p->size : -p->size, sz = p->g >> 25 & 1u ? p->size : -p->size;
            for (const Lump *m = s_shape[(p->g >> 16) % SHAPES], *const end = m + LUMPS; m < end; ++m) {
                const float dx = x + sx * m->x, level = y / tall - m->y * p->size, dz = z + sz * m->z;
                deep += much * smooth(1.35f - sqrtf(dx * dx + level * level + dz * dz) / (m->r * p->size));
            }
        }
    }
    return deep;
}

bool clouds_hide_sun(void) { return g_setting[SET_CLOUDS] && s_over_sun > 0.55f; }

/* In effects_draw's work: the eye at scratch + 8, the view set. */
void clouds_draw(void)
{
    if (builder_is_open()) return;      /* (they would lie over the map) */
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    u32 t0, t1;
    __asm__ volatile("mfc0 %0, $9" : "=r"(t0));
#endif
    if (!s_made) shapes_make();
    Light l;
    light_take(&l);
    static Cloud s_cloud[MOST];
    u32 n = 0;
    for (u32 layer = 0; layer < 2; ++layer) if (clouds_take(layer)) n = field(&l, layer, s_cloud, n);
    float deep = 0, pixels = 0, over_sun = 0;
    for (u32 k = 0; k < n; ++k) pixels += cloud_draw(&l, &s_cloud[k], &deep, &over_sun);
    /* (it takes some ten pictures from the clear to the white, however fast one flies) */
    const float white = 1.0f - 1.0f / (1.0f + 1.6f * deep + 1.3f * deep * deep);
    s_inside += AC3_CLAMP(white - s_inside, -0.08f, 0.08f);
    const float inside = s_inside;
    s_over_sun = AC3_MAX(over_sun, inside);
    const float budget = k_budget[AC3_MIN((u32)g_setting[SET_EDGE_SMOOTHING], 2u)];
    s_share = AC3_CLAMP(s_share + (pixels > budget ? -0.015f : pixels < 0.85f * budget ? 0.010f : 0.0f), 0.45f, 1.0f);
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    {
        extern void rt_log(const char *fmt, ...);
        extern u32 g_clouds_lost;
        static u32 s_told;
        __asm__ volatile("mfc0 %0, $9" : "=r"(t1));
        if (s_told++ % 60 == 0) rt_log("clouds: %u, %.0f us, %.2f pictures of pixels, share %.2f, inside %.2f, about the eye %.2f, by its place %.2f, missiles lost in them %u\n", (unsigned)n, (double)((t1 - t0) / 294.912f), (double)(pixels / 76800.0f), (double)s_share, (double)inside, (double)deep, (double)clouds_about(G_SCRATCH + 8), (unsigned)g_clouds_lost);
    }
#endif
    if (inside > 0.01f) {               /* in one: white, or whatever they are */
        const u32 run = gr_pos();
        GsPuff *const q = dr_puffs(1);
        if (!q) return;
        Tones t;
        tones(&l, 0.8f, &t);
        const u32 light[2] = { colour(&t, 0.50f, 0.80f * inside), colour(&t, 0.25f, 0.80f * inside) };
        for (u32 k = 0; k < 4; ++k) {
            q->x[k] = (s16)((l.p.cx + (k & 1 ? 170.0f : -170.0f)) * 16); q->y[k] = (s16)((l.p.cy + (k & 2 ? 130.0f : -130.0f)) * 16);
            q->u[k] = 8 * 16; q->v[k] = 6 * 16; q->rgba[k] = light[k >> 1];
        }
        q->z = 1;
        q->kind = 7;                    /* (full, there) */
        mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + 4 * 2, run, mem_r32(G_SCRATCH + 4)));
    }
}
