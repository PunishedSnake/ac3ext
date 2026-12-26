/*
 * logic/paint.c - an aircraft of the player's disc in other colours: the aces'
 * (aces.c, docs/ACES.md).
 *
 * Nothing of a texture is drawn anew. An aircraft of the game is some 250
 * polygons, each with a piece of a texture, one of up to eight palettes, and a
 * colour at each corner that the texture is multiplied by: the light, which the
 * game's artists have put there. So
 *
 *   the palettes lose their colour and keep their light and dark: the lines of
 *   the panels, the glass, the soot at the engines;
 *   the polygons get it: what a polygon is part of is told from where it lies
 *   and which way it looks, and its corners are multiplied by that part's
 *   colour.
 *
 * It costs nothing in the flight, and a wing can have another colour than the
 * other one, which share their texels.
 */
#include "logic/paint.h"

#include <math.h>
#include <string.h>

typedef struct { float x, y, z; } P3;
enum { TRIANGLE = 32, QUAD = 36, POINTS = 256 };

static u32 word(const u8 *at) { u32 v; memcpy(&v, at, 4); return v; }
static s16 half(const u8 *at) { s16 v; memcpy(&v, at, 2); return v; }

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

static float light_of(u16 c) { return ((c & 31u) * 0.3f + (c >> 5 & 31u) * 0.59f + (c >> 10 & 31u) * 0.11f) / 31.0f; }

typedef struct { P3 low, high; float out[2], glass; } Shape;     /* out: which way a normal looks that is out of it, of triangles and of quads; glass: what is higher on the front is the canopy (y) */

/* what a polygon is part of */
static u16 colour_at(const Paint *p, const Shape *s, P3 c, P3 n)
{
    const float span = s->high.x > -s->low.x ? s->high.x : -s->low.x, along = (s->high.z - c.z) / (s->high.z - s->low.z + 1);
    const float side = fabsf(c.x) / (span + 1), up = -n.y, high = (c.y - s->low.y) / (s->high.y - s->low.y + 1);      /* (y is down, the nose at the high end of z) */
    u16 is = p->colour[PAINT_BASE];
    const float size = 0.04f + p->size / 255.0f, length = s->high.z - s->low.z + 1, u = c.z / length / size, v = c.x / length / size;
    s32 which = 0;
    switch (p->pattern) {
    case PATTERN_CAMOUFLAGE: {
        const float w = sinf(u * 4.1f + v * 2.3f + 0.7f) + sinf(v * 5.3f - u * 1.9f + 2.1f) + 0.6f * sinf(u * 9.7f + v * 7.9f);
        which = w > 0.55f ? 1 : w < -0.75f ? 2 : 0;
        break;
    }
    case PATTERN_STRIPES: which = (s32)floorf(u * 2) & 1; break;
    case PATTERN_CHECKED: which = ((s32)floorf(u * 2) + (s32)floorf(fabsf(v) * 2)) & 1; break;
    case PATTERN_REAR:    which = along > size; break;
    case PATTERN_HALF:    which = c.x > 0; break;
    default: break;
    }
    void over(u32 part) { if (!(p->colour[part] & NO_PAINT)) is = p->colour[part]; }
    if (which) over(which == 1 ? PAINT_SECOND : PAINT_THIRD);
    const bool fin = fabsf(n.x) > 0.72f && along > 0.55f && high < 0.62f;
    if (up < -0.35f) over(PAINT_UNDER);
    if (side > 0.42f && side < 0.68f && !fin) over(PAINT_BAND);
    if (along < 0.17f) over(PAINT_NOSE);
    if (side > 0.74f) over(PAINT_TIPS);
    if (fin) over(PAINT_FINS);
    if (side < 0.14f && up > 0.3f && along > 0.3f) over(PAINT_SPINE);
    if (side > 0.24f && !fin) over(c.x < 0 ? PAINT_LEFT : PAINT_RIGHT);
    return is;
}

/* light and dark of what a polygon shows: 0 to 1. Its middle, and half way to each corner. */
static float seen(const u8 *q, u32 uv, u32 corners, const u8 *texels, u32 row, const u8 *palettes, u32 many)
{
    u32 u[5] = { 0 }, v[5] = { 0 };
    const u32 palette = word(q + uv) >> 16 & 7u;
    float sum = 0;
    if (palette >= many) return 0.5f;
    for (u32 k = 0; k < corners; ++k) {
        const u32 w = k < 3 ? word(q + uv + 4 * k) : word(q + uv + 8) >> 16;
        u[k] = w & 255u; v[k] = w >> 8 & 255u;
        u[4] += u[k]; v[4] += v[k];
    }
    u[4] /= corners; v[4] /= corners;
    for (u32 k = 0; k < 5; ++k) {
        if (k >= corners && k < 4) continue;
        const u32 x = (u[k] + u[4]) / 2, y = (v[k] + v[4]) / 2, texel = texels[y % (2 * row) * row + x / 2 % row] >> (x & 1 ? 4 : 0) & 15u;
        sum += light_of((u16)half(palettes + 32 * palette + 2 * texel));
    }
    return sum / (corners + 1);
}

/* the canopy: the highest thing on the front half's middle */
static bool front(const Shape *s, P3 c)
{
    const float span = s->high.x > -s->low.x ? s->high.x : -s->low.x, along = (s->high.z - c.z) / (s->high.z - s->low.z + 1);
    return fabsf(c.x) < 0.13f * span && along > 0.08f && along < 0.45f;
}
/* what glows stays as it is */
static bool glows(const Shape *s, P3 c, P3 n) { return n.z < -0.8f && (s->high.z - c.z) / (s->high.z - s->low.z + 1) > 0.7f; }

void paint_model(const Paint *paint, u8 *model, u32 details, const u32 detail_at[4], const u8 *texels, u32 row, u8 *palettes, u32 many)
{
    static P3 s_point[POINTS];
    Shape s = { 0 };
    float usual = 0, of = 0, day = 0, days = 0, own_way[8] = { 0 }, painted[8] = { 0 }, middle_y = 0;
    for (u32 pass = 0; pass < 3; ++pass)        /* which way is out; what it looks like, by the nearest detail; the paint, on all of them */
    for (u32 d = 0; d < (pass < 2 ? 1 : details); ++d) {
        u8 *const own = model + detail_at[d];
        const u32 n = points_of(own, s_point);
        if (!pass) for (u32 i = 0; i < n; ++i) {
            const P3 p = s_point[i];
            s.low = (P3){ fminf(s.low.x, p.x), fminf(s.low.y, p.y), fminf(s.low.z, p.z) };
            s.high = (P3){ fmaxf(s.high.x, p.x), fmaxf(s.high.y, p.y), fmaxf(s.high.z, p.z) };
        }
        for (u32 four = 0; four < 2; ++four) {
            const u32 list = word(own + (four ? 24 : 20)), corners = four ? 4 : 3, uv = four ? 24 : 20;
            if (!list) continue;
            u8 *q = own + list + 4;
            for (u32 left = word(own + list); left; --left, q += four ? QUAD : TRIANGLE) {
                P3 at[4], c = { 0, 0, 0 };
                bool there = true;
                for (u32 k = 0; k < corners; ++k) {
                    const u32 i = q[4 + k];
                    if (i >= n) { there = false; break; }
                    at[k] = s_point[i];
                    c.x += at[k].x / corners; c.y += at[k].y / corners; c.z += at[k].z / corners;
                }
                if (!there) continue;
                const P3 a = { at[1].x - at[0].x, at[1].y - at[0].y, at[1].z - at[0].z }, b = { at[2].x - at[0].x, at[2].y - at[0].y, at[2].z - at[0].z };
                P3 m = { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
                const float size = sqrtf(m.x * m.x + m.y * m.y + m.z * m.z) + 1e-6f;
                if (!pass && front(&s, c)) { for (u32 k = 0; k < corners; ++k) s.glass = fminf(s.glass, at[k].y); }
                if (!pass) { s.out[four] += m.x * c.x + m.y * (c.y - (s.low.y + s.high.y) / 2) + m.z * (c.z - (s.low.z + s.high.z) / 2); continue; }
                const float turn = (s.out[four] < 0 ? -1 : 1) / size, shows = seen(q, uv, corners, texels, row, palettes, many);
                m.x *= turn; m.y *= turn; m.z *= turn;
                if (pass == 1) {
                    usual += size * shows; of += size;
                    middle_y += size * c.y;
                    if (m.y < -0.5f) { day += size * (float)(q[8] + q[9] + q[10]) / 3; days += size; }
                    continue;
                }
                const bool as_it_is = glows(&s, c, m), glass = front(&s, c) && m.y < 0.3f && c.y < s.glass;
                if (!d) (as_it_is ? own_way : painted)[word(q + uv) >> 16 & 7u] += size;
                if (as_it_is) continue;
                /* a part that is dark by its texture has its colour all the same */
                const u16 is = glass ? 0x234 : colour_at(paint, &s, c, m);
                const float even = fminf(2.2f, fmaxf(0.8f, usual / (shows + 0.02f))) * day;
                for (u32 k = 0; k < corners; ++k) {
                    u8 *const lit = q + 8 + 4 * k;
                    for (u32 rgb = 0; rgb < 3; ++rgb) lit[rgb] = (u8)(s32)fminf(255, (float)lit[rgb] * even * (float)(6 + (is >> (8 - 4 * rgb) & 15u) * 17) / 200);
                }
            }
        }
        if (pass == 1 && of > 0) {
            usual /= of;
            s.glass += 0.42f * (middle_y / of - s.glass);
            day = days > 0 && day > 0 ? fminf(2.4f, fmaxf(0.8f, 104.0f * days / day)) : 1;
        }
    }
    /* grey, the usual at three quarters of white; what is far darker than that stays dark */
    const float middle = of > 0 ? usual : 0.5f;
    for (u32 k = 0; k < 16 * many; ++k) {
        if (own_way[k / 16 & 7] > 4 * painted[k / 16 & 7]) continue;
        const u16 was = (u16)half(palettes + 2 * k);
        if (!(was & 0x7FFFu)) continue;                         /* (black, and what is clear) */
        const float l = light_of(was) / (middle + 0.01f);
        const float to = l < 0.5f ? l * 0.9f : 0.75f + (l - 1) * (l < 1 ? 0.6f : 0.35f);
        const u32 g = (u32)(s32)fminf(31, fmaxf(1, to * 31));
        const u16 now = (u16)((was & 0x8000u) | g | g << 5 | g << 10);
        memcpy(palettes + 2 * k, &now, 2);
    }
}
