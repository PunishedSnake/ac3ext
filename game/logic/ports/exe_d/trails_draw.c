/*
 * ports/exe_d/trails_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/trails_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_TRAILS (0x800BD0B0u)

#define K_SCRATCH (0x1F800000u)

#define K_POOL_B (74020)

#define K_SAMPLES (264)

#define K_MAX_DISTANCE (0xB000)

#define K_LAST_BUCKET (22528)

static u32 neighbours(u32 mask)
{
    return mask | ((u32)(((s32)(mask)) >> 1)) | (mask << 1);
}

static s32 magnitude(s32 value)
{ return value < 0 ? wrap_neg(value) : value; }

/* Camera position the trail samples are taken relative to. */
typedef struct TrailView { u32 x, y, z; } TrailView;

/* A world point relative to the camera, scaled down by `shift`. */
static V3 trail_relative(const TrailView *view, u32 point, u32 shift)
{
    return v3(wrap_sar((s32)(mem_r32(point) - view->x), shift), wrap_sar((s32)(mem_r32(point + 4) - view->y), shift),
              wrap_sar((s32)(mem_r32(point + 8) - view->z), shift));
}

/* Cheap distance estimate: a quarter of the sum of the absolute components. */
static s32 trail_distance(V3 v) { return (magnitude(v.x) + magnitude(v.y) + magnitude(v.z)) >> 2; }

/* Level of detail shift for a distance: 0 near, 1 mid, 2 far. */
static u32 trail_scale(s32 distance, s32 threshold)
{
    return distance > threshold ? 2 : distance > (threshold >> 1) ? 1 : 0;
}

/* a model's or a trail's coordinates are halfwords: what is past them wraps */
static V3 halfwords(V3 v) { return v3((s16)v.x, (s16)v.y, (s16)v.z); }

/* t / 4096 of the way */
static V3 trail_between(V3 from, V3 to, s32 t)
{
    from = halfwords(from);
    return v3_short(v3(faded(from.x, to.x, t), faded(from.y, to.y, t), faded(from.z, to.z, t)));
}

static u32 rgb_between(u32 a, u32 b, s32 k)
{
    u32 out = 0;
    for (u32 at = 0; at < 24; at += 8) {
        const s32 from = (s32)(a >> at & 255u), to = (s32)(b >> at & 255u);
        out |= (u32)(from + ((to - from) * k >> 12)) << at;
    }
    return out;
}
/* A point of a trail: its corner, and where it is on the screen in sixteenths
 * of a pixel from the middle, however far out (a corner ends at 1024 pixels). */
typedef struct { Corner at; s32 x, y; } Point;
static Point point_at(const Spot *p, u32 shift) { return (Point){ corner_at(p, shift), p->ex >> 8, p->ey >> 8 }; }
static Point point_beside(Point a, Point b, s32 k)     /* k / 4096 of the way, or past either end */
{
    Point p = { corner_between(a.at, b.at, k), a.x + (s32)((s64)(b.x - a.x) * k >> 12), a.y + (s32)((s64)(b.y - a.y) * k >> 12) };
    const s32 x = AC3_MAX(-0x4000, AC3_MIN(0x3FFF, p.x)), y = AC3_MAX(-0x4000, AC3_MIN(0x3FFF, p.y));
    p.at.xy = dr_pt((u32)(x >> 4), (u32)(y >> 4));
    p.at.frac = (u8)((x & 15) | (y & 15) << 4);
    return p;
}
static Point point_between(Point a, Point b, s32 k) { return k <= 0 ? a : k >= 4096 ? b : point_beside(a, b, k); }

/* Trails and the picture. The original draws a piece between two samples when
 * one of the two, or the next one to them, is in the picture; and the PS1 drew
 * nothing more than 1023 pixels wide or 511 high, which the renderer keeps to.
 * So a piece that went close by the camera, from one side of the picture to
 * the other, was gone for a picture and back in the next. Here such a piece is
 * drawn as well (crosses), cut to what lies about the picture (trail_piece). */
enum { SIDE_LEFT = 1, SIDE_RIGHT = 2, SIDE_ABOVE = 4, SIDE_BELOW = 8, SIDE_BEHIND = 16 };
static u32 side_of(const Spot *at, s32 width, s32 height)
{
    const s32 x = at->ex >> 12, y = at->ey >> 12;
    if (at->past & PAST_NEAR) return SIDE_BEHIND;
    return (x < -width ? SIDE_LEFT : x > width ? SIDE_RIGHT : 0) | (y < -height ? SIDE_ABOVE : y > height ? SIDE_BELOW : 0);
}
/* the pairs of samples, of those in among, that lie on different sides */
static u32 crosses(const u8 *side, u32 count, u32 among)
{
    u32 out = 0;
    for (u32 i = 1; i < count; ++i) {
        const u32 pair = 3u << (i - 1);
        if ((among & pair) == pair && !(side[i - 1] & side[i])) out |= pair;
    }
    return out;
}

/* a, b to c, d: from one sample to the next */
static void trail_piece(const u32 rgb[4], const Point *a, const Point *b, const Point *c, const Point *d)
{
    enum { ABOUT_X = 480 * 16, ABOUT_Y = 250 * 16 };
    const Point *const at[4] = { a, b, c, d };
    s32 low[2] = { 0x7FFFFFFF, 0x7FFFFFFF }, high[2] = { -0x7FFFFFFF, -0x7FFFFFFF }, from = 0, to = 4096, pieces = 1;
    for (u32 k = 0; k < 4; ++k) {
        low[0] = AC3_MIN(low[0], at[k]->x); high[0] = AC3_MAX(high[0], at[k]->x);
        low[1] = AC3_MIN(low[1], at[k]->y); high[1] = AC3_MAX(high[1], at[k]->y);
    }
    if (high[0] - low[0] > 1023 * 16 || high[1] - low[1] > 511 * 16 || low[0] < -0x4000 || high[0] > 0x3FFF || low[1] < -0x4000 || high[1] > 0x3FFF) {
        /* what is past an edge on both its long sides goes */
        for (u32 edge = 0; edge < 4; ++edge) {
            s32 in[4];                  /* how far inside */
            for (u32 k = 0; k < 4; ++k) in[k] = edge < 2 ? ABOUT_X + (edge ? at[k]->x : -at[k]->x) : ABOUT_Y + (edge & 1 ? at[k]->y : -at[k]->y);
            if (in[0] < 0 && in[1] < 0) {
                s32 first = 4097;
                for (u32 k = 0; k < 2; ++k) if (in[k + 2] >= 0) first = AC3_MIN(first, (s32)(-(s64)in[k] * 4096 / ((s64)in[k + 2] - in[k])));
                from = AC3_MAX(from, first);
            }
            if (in[2] < 0 && in[3] < 0) {
                s32 last = -1;
                for (u32 k = 0; k < 2; ++k) if (in[k] >= 0) last = AC3_MAX(last, 4096 - (s32)(-(s64)in[k + 2] * 4096 / ((s64)in[k] - in[k + 2])));
                to = AC3_MIN(to, last);
            }
        }
        if (from >= to) return;
        pieces = 4;                     /* (it may be as wide as it is long) */
    }
    for (s32 n = 0; n < pieces; ++n) {
        const s32 k0 = from + (to - from) * n / pieces, k1 = from + (to - from) * (n + 1) / pieces;
        GsPoly *q = dr_poly(0x3A000000u | rgb_between(rgb[0], rgb[2], k0));
        dr_rgb4(q, rgb_between(rgb[1], rgb[3], k0), rgb_between(rgb[0], rgb[2], k1), rgb_between(rgb[1], rgb[3], k1));
        dr_at4(q, NOTE_FRACTIONS | NOTE_DEPTHS, point_between(*a, *c, k0).at, point_between(*b, *d, k0).at, point_between(*a, *c, k1).at, point_between(*b, *d, k1).at);
    }
}

/* 8007C00C */
u32 trails_draw_weapons(u32 ot, u32 packets)
{
    
    GUEST_FRAME(frame, 88);
    const u32 pool = mem_r32(K_TRAILS), mask = mem_r32(pool);
    if (!mask) return packets;
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    const s32 width = (mem_r16s(view + 32) >> 1) + 56;
    const s32 height = (mem_r16s(view + 34) >> 1) + 56;
    const TrailView projection = { mem_r32(view + 4), mem_r32(view + 8), mem_r32(view + 12) };
    const s32 range = (s16)geom.h * 4;
    const s32 detailedRange = range * 3, nearRange = range * 4;
    const u32 environment = mem_r32(mem_r32(G_WORLD) + 616);
    geom_far(mem_r8(environment + 32) << 4, mem_r8(environment + 33) << 4, mem_r8(environment + 34) << 4);
    for (u32 bits = mask; bits; bits &= bits - 1) {
        const u32 ringIndex = ac3_low_bit(bits);
        const u32 ring = pool + 4 + ringIndex * 2312;
        u32 count = 0, visible = 0, near = 0, clipped = 0, newest = 0;
        Point middle[32], sheet[32][3];         /* each sample's place, and the three points around it */
        u8 side[32];
        for (s32 sampleIndex = mem_r32s(ring + 4); sampleIndex < mem_r32s(ring); ++sampleIndex) {
            const u32 index = ((u32)(sampleIndex)) & 31u;
            const u32 sample = ring + K_SAMPLES + 64 * index;
            const V3 center = trail_relative(&projection, sample, 10);
            const s32 distance = trail_distance(center);
            if (distance > K_MAX_DISTANCE) continue;
            const u32 shift = trail_scale(distance, detailedRange);
            Spot at;
            geom_project(&at, halfwords(v3(center.x >> shift, center.y >> shift, center.z >> shift)));
            const u32 entry = K_SCRATCH + 28 * count, bit = 1u << count;
            mem_w16(entry + 26, shift);
            mem_w32(entry, sample);
            if (distance < nearRange) near |= bit;
            if (sampleIndex == mem_r32s(ring) - 1) newest = bit;
            const s32 age = mem_r32s(ring + 8 + index * 4), life = mem_r32s(ring + 136 + index * 4);
            const u32 luminance = ((u32)((age * 16 < life ? age * 4 : life) << 5));
            const s32 depth = short_of(at.view.z) >> (2 - shift);
            u32 candidate = bit;
            if (at.past & PAST_NEAR) { clipped |= bit; candidate = 0; }
            const u32 xy = at.xy;
            if (magnitude(((s32)(((s16)(xy))))) > width ||
                magnitude(((s32)(xy)) >> 16) > height) candidate = 0;
            visible |= candidate;
            mem_w32(entry + 8, xy);
            middle[count] = point_at(&at, 2 - shift);
            side[count] = (u8)side_of(&at, width, height);
            mem_w16(entry + 24, ((u32)(depth)));
            mem_w32(entry + 4, hazed(0, (s16)luminance));
            ++count;
        }
        near |= neighbours(near) & ~visible;
        visible = neighbours(visible);
        visible |= crosses(side, count, near);
        for (u32 i = 0; i < count; ++i) {
            const u32 entry = K_SCRATCH + i * 28, bit = 1u << i;
            const s32 depth = mem_r16s(entry + 24);
            if (!(visible & bit)) continue;
            if (!(near & bit)) {
                if (depth < 0) mem_w16(entry + 24, 0);
                continue;
            }
            const u32 sample = mem_r32(entry), shift = ((u32)(mem_r16s(entry + 26) + 10));
            V3 around[3];
            Spot at[3];
            if (clipped & bit) {
                const u32 neighbour = i < count - 1 ? entry + 28 : entry - 28;
                const s32 neighbourDepth = mem_r16s(neighbour + 24);
                const s32 numerator = (depth - ((s16)geom.h >> 3)) << 12;
                const u32 fraction = wrap_div(numerator, depth - neighbourDepth).lo;
                const u32 neighbourSample = mem_r32(neighbour);
                geom_project(at, trail_between(trail_relative(&projection, sample, shift), trail_relative(&projection, neighbourSample, shift), (s16)fraction));
                mem_w32(entry + 8, at->xy);
                middle[i] = point_at(at, 12 - shift);
                for (u32 point = 1; point < 4; ++point)
                    around[point - 1] = trail_between(trail_relative(&projection, sample + point * 16, shift),
                                                      trail_relative(&projection, neighbourSample + point * 16, shift), (s16)fraction);
                mem_w32(entry + 4, 0);
            } else {
                for (u32 point = 1; point < 4; ++point) around[point - 1] = halfwords(trail_relative(&projection, sample + point * 16, shift));
            }
            geom_project3(at, around);
            if (depth < 0) mem_w16(entry + 24, 0);
            for (u32 point = 0; point < 3; ++point) sheet[i][point] = newest & bit ? middle[i] : point_at(&at[point], 12 - shift);
        }
        for (u32 i = 1; i < count; ++i) {
            const u32 previous = K_SCRATCH + (i - 1) * 28, next = previous + 28;
            const u32 pair = 3u << (i - 1);
            const s32 depth = mem_r16s(previous + 24);
            if ((visible & pair) != pair || depth >= K_LAST_BUCKET) continue;
            const u32 run = gr_pos();
            dr_additive();
            if ((near & pair) != pair) {
                dr_line(mem_r32(previous + 4) | 0x52000000u, mem_r32(previous + 8), mem_r32(next + 4), mem_r32(next + 8));
            } else {   /* three sheets around the middle line (the last first, as the PS1's links drew them) */
                const u32 rgb[4] = { mem_r32(previous + 4) & 0xFFFFFFu, 0, mem_r32(next + 4) & 0xFFFFFFu, 0 };
                for (s32 k = 2; k >= 0; --k) trail_piece(rgb, &middle[i - 1], &sheet[i - 1][k], &middle[i], &sheet[i][k]);
            }
            packets = dr_link(ot + ((u32)(depth >> 3)) * 4, run, packets);
        }
    }
    return packets;
}

/* 8007CFA4 */
u32 trails_draw_aircraft(u32 ot, u32 packets)
{
    
    GUEST_FRAME(frame, 96);
    const u32 pool = mem_r32(K_TRAILS), mask = mem_r32(pool + K_POOL_B);
    if (!mask) return packets;
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    const s32 width = mem_r16s(view + 32) >> 1, height = mem_r16s(view + 34) >> 1;
    const s32 detailedRange = mem_r16s(view + 36) * 12, nearRange = mem_r16s(view + 36) * 8;
    const TrailView projection = { mem_r32(view + 4), mem_r32(view + 8), mem_r32(view + 12) };
    for (u32 bits = mask; bits; bits &= bits - 1) {
        const u32 ringIndex = ac3_low_bit(bits);
        const u32 ring = pool + K_POOL_B + 4 + ringIndex * 1288;
        u32 count = 0, visible = 0xFFFFFFFFu, near = 0xFFFFFFFFu;
        Point tip[32][2];                       /* the two wingtips' trails */
        u8 side[32];
        for (s32 sampleIndex = mem_r32s(ring + 4); sampleIndex < mem_r32s(ring); ++sampleIndex) {
            const u32 index = ((u32)(sampleIndex)) & 31u;
            const u32 sample = ring + K_SAMPLES + 32 * index;
            const V3 center = {
                wrap_sar(((u32)(wrap_sar(mem_r32(sample) + mem_r32(sample + 16), 1))) - projection.x, 10),
                wrap_sar(((u32)(wrap_sar(mem_r32(sample + 4) + mem_r32(sample + 20), 1))) - projection.y, 10),
                wrap_sar(((u32)(wrap_sar(mem_r32(sample + 8) + mem_r32(sample + 24), 1))) - projection.z, 10)};
            const s32 distance = trail_distance(center);
            if (distance > K_MAX_DISTANCE) continue;
            const u32 shift = trail_scale(distance, detailedRange);
            Spot at;
            geom_project(&at, halfwords(v3(center.x >> shift, center.y >> shift, center.z >> shift)));
            const u32 entry = K_SCRATCH + 24 * count, bit = 1u << count;
            mem_w32(entry + 20, shift);
            mem_w32(entry, sample);
            s32 intensity = mem_r32s(ring + 136 + 4 * index);
            if (distance > nearRange) { near &= ~bit; intensity >>= 1; }
            if (intensity > 32) intensity = 32;
            const s32 depth = at.z >> (2 - shift);
            const u32 xy = at.xy;
            if (depth < (detailedRange >> 3)) intensity >>= 1;
            if (depth < (detailedRange >> 4)) intensity >>= 1;
            if (depth < (detailedRange >> 5)) intensity = 0;
            const u32 rgb = ((u32)(intensity)) | (((u32)(intensity)) << 8) | (((u32)(intensity)) << 16);
            mem_w32(entry + 16, rgb);
            if (magnitude(((s32)(((s16)(xy))))) > width ||
                magnitude(((s32)(xy)) >> 16) > height || !magnitude(depth)) visible &= ~bit;
            mem_w32(entry + 12, ((u32)(depth)));
            side[count] = (u8)(magnitude(depth) ? side_of(&at, width, height) : SIDE_BEHIND);
            if (side[count] == SIDE_BEHIND) side[count] = 31;               /* (nothing cuts these at the camera) */
            ++count;
        }
        near = neighbours(near);
        visible = neighbours(visible);
        visible |= crosses(side, count, near);
        for (u32 i = 0; i < count; ++i) {
            if (!(visible & (1u << i))) continue;
            const u32 entry = K_SCRATCH + i * 24, sample = mem_r32(entry);
            const u32 shift = mem_r32(entry + 20) + 10;
            Spot at;
            geom_project(&at, halfwords(trail_relative(&projection, sample, shift)));
            tip[i][0] = point_at(&at, 12 - shift);
            geom_project(&at, halfwords(trail_relative(&projection, sample + 16, shift)));
            tip[i][1] = point_at(&at, 12 - shift);
        }
        for (u32 i = 1; i < count; ++i) {
            const u32 previous = K_SCRATCH + (i - 1) * 24, next = previous + 24;
            const u32 pair = 3u << (i - 1);
            const s32 depth = mem_r32s(previous + 12);
            if ((visible & pair) != pair || depth >= K_LAST_BUCKET) continue;
            const u32 bucket = ot + ((u32)(depth >> 3)) * 4, run = gr_pos();
            const u32 previousColor = mem_r32(previous + 16), nextColor = mem_r32(next + 16);
            dr_additive();
            if ((near & pair) != pair) {
                for (s32 k = 1; k >= 0; --k)
                    dr_line(previousColor | 0x52000000u, tip[i - 1][k].at.xy, nextColor, tip[i][k].at.xy);
                packets = dr_link(bucket, run, packets);
                continue;
            }
            /* The trail's two edges, each a ribbon with feathered sides:
             * across a sample from its left point to its right one, six
             * points, the second and the fifth the points themselves. */
            typedef struct { Point at[6]; } Across;
            Across across(const Point point[2]) {
                static const s32 t[6] = { -192, 0, 192, 3904, 0, 4288 };
                Across a;
                a.at[1] = point[0]; a.at[4] = point[1];
                for (u32 k = 0; k < 6; ++k) if (k != 1 && k != 4) a.at[k] = point_beside(point[0], point[1], t[k]);
                return a;
            }
            const Across a = across(tip[i - 1]), b = across(tip[i]);
            static const u8 from[4] = { 0, 1, 3, 4 };
            for (s32 ribbon = 3; ribbon >= 0; --ribbon) {
                const u32 k = from[ribbon], outer = !(ribbon & 1);
                const u32 rgb[4] = { outer ? 0 : previousColor, outer ? previousColor : 0, outer ? 0 : nextColor, outer ? nextColor : 0 };
                trail_piece(rgb, &a.at[k], &a.at[k + 1], &b.at[k], &b.at[k + 1]);
            }
            packets = dr_link(bucket, run, packets);
        }
    }
    return packets;
}

/* 8007DB00 */
u32 trails_draw(u32 ot, u32 packets)
{
    
    GUEST_FRAME(frame, 24);
    packets = trails_draw_weapons(ot, packets);
    return trails_draw_aircraft(ot, packets);
}
