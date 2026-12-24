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
/* A piece of trail from a, b to c, d. The PS1 drew nothing that was more than
 * 1023 pixels wide or 511 high, and the renderer keeps to that. So where a
 * trail went close by the camera a piece of it was gone for a picture and
 * back in the next: such a piece is put down as four. */
static void trail_piece(const u32 rgb[4], Corner a, Corner b, Corner c, Corner d)
{
    const Corner at[4] = { a, b, c, d };
    s32 low[2] = { 0x7FFF, 0x7FFF }, high[2] = { -0x7FFF, -0x7FFF };
    for (u32 k = 0; k < 4; ++k) {
        const s32 xy[2] = { (s16)at[k].xy, (s32)at[k].xy >> 16 };
        for (u32 n = 0; n < 2; ++n) { low[n] = AC3_MIN(low[n], xy[n]); high[n] = AC3_MAX(high[n], xy[n]); }
    }
    const s32 pieces = high[0] - low[0] > 1023 || high[1] - low[1] > 511 ? 4 : 1;
    for (s32 n = 0; n < pieces; ++n) {
        const s32 k0 = 4096 * n / pieces, k1 = 4096 * (n + 1) / pieces;
        GsPoly *q = dr_poly(0x3A000000u | rgb_between(rgb[0], rgb[2], k0));
        dr_rgb4(q, rgb_between(rgb[1], rgb[3], k0), rgb_between(rgb[0], rgb[2], k1), rgb_between(rgb[1], rgb[3], k1));
        dr_at4(q, NOTE_FRACTIONS | NOTE_DEPTHS, n ? corner_between(a, c, k0) : a, n ? corner_between(b, d, k0) : b,
               n + 1 < pieces ? corner_between(a, c, k1) : c, n + 1 < pieces ? corner_between(b, d, k1) : d);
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
        Corner middle[32], sheet[32][3];        /* each sample's place, and the three points around it */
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
            middle[count] = corner_at(&at, 2 - shift);
            mem_w16(entry + 24, ((u32)(depth)));
            mem_w32(entry + 4, hazed(0, (s16)luminance));
            ++count;
        }
        near |= neighbours(near) & ~visible;
        visible = neighbours(visible);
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
                middle[i] = corner_at(at, 12 - shift);
                for (u32 point = 1; point < 4; ++point)
                    around[point - 1] = trail_between(trail_relative(&projection, sample + point * 16, shift),
                                                      trail_relative(&projection, neighbourSample + point * 16, shift), (s16)fraction);
                mem_w32(entry + 4, 0);
            } else {
                for (u32 point = 1; point < 4; ++point) around[point - 1] = halfwords(trail_relative(&projection, sample + point * 16, shift));
            }
            geom_project3(at, around);
            if (depth < 0) mem_w16(entry + 24, 0);
            for (u32 point = 0; point < 3; ++point) sheet[i][point] = newest & bit ? middle[i] : corner_at(&at[point], 12 - shift);
        }
        for (u32 i = 1; i < count; ++i) {
            const u32 previous = K_SCRATCH + (i - 1) * 28, next = previous + 28;
            const u32 pair = 3u << (i - 1);
            const s32 depth = mem_r16s(previous + 24);
            if ((visible & pair) != pair || depth >= K_LAST_BUCKET) continue;
            const u32 run = gr_pos();
            if ((near & pair) != pair) {
                dr_line(mem_r32(previous + 4) | 0x52000000u, mem_r32(previous + 8), mem_r32(next + 4), mem_r32(next + 8));
            } else {   /* three sheets around the middle line (the last first, as the PS1's links drew them) */
                const u32 rgb[4] = { mem_r32(previous + 4) & 0xFFFFFFu, 0, mem_r32(next + 4) & 0xFFFFFFu, 0 };
                for (s32 side = 2; side >= 0; --side) trail_piece(rgb, middle[i - 1], sheet[i - 1][side], middle[i], sheet[i][side]);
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
        Corner tip[32][2];                      /* the two wingtips' trails */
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
            ++count;
        }
        near = neighbours(near);
        visible = neighbours(visible);
        for (u32 i = 0; i < count; ++i) {
            if (!(visible & (1u << i))) continue;
            const u32 entry = K_SCRATCH + i * 24, sample = mem_r32(entry);
            const u32 shift = mem_r32(entry + 20) + 10;
            Spot at;
            geom_project(&at, halfwords(trail_relative(&projection, sample, shift)));
            tip[i][0] = corner_at(&at, 12 - shift);
            geom_project(&at, halfwords(trail_relative(&projection, sample + 16, shift)));
            tip[i][1] = corner_at(&at, 12 - shift);
        }
        for (u32 i = 1; i < count; ++i) {
            const u32 previous = K_SCRATCH + (i - 1) * 24, next = previous + 24;
            const u32 pair = 3u << (i - 1);
            const s32 depth = mem_r32s(previous + 12);
            if ((visible & pair) != pair || depth >= K_LAST_BUCKET) continue;
            const u32 bucket = ot + ((u32)(depth >> 3)) * 4, run = gr_pos();
            const u32 previousColor = mem_r32(previous + 16), nextColor = mem_r32(next + 16);
            if ((near & pair) != pair) {
                for (s32 side = 1; side >= 0; --side)
                    dr_line(previousColor | 0x52000000u, tip[i - 1][side].xy, nextColor, tip[i][side].xy);
                packets = dr_link(bucket, run, packets);
                continue;
            }
            /* The trail's two edges, each a ribbon with feathered sides:
             * across a sample from its left point to its right one, six
             * points, the second and the fifth the points themselves. */
            typedef struct { Corner at[6]; } Across;
            Across across(const Corner point[2]) {
                static const s32 t[6] = { -192, 0, 192, 3904, 0, 4288 };
                Across a;
                a.at[1] = point[0]; a.at[4] = point[1];
                for (u32 k = 0; k < 6; ++k) if (k != 1 && k != 4) a.at[k] = corner_between(point[0], point[1], t[k]);
                return a;
            }
            const Across a = across(tip[i - 1]), b = across(tip[i]);
            static const u8 from[4] = { 0, 1, 3, 4 };
            for (s32 ribbon = 3; ribbon >= 0; --ribbon) {
                const u32 k = from[ribbon], outer = !(ribbon & 1);
                const u32 rgb[4] = { outer ? 0 : previousColor, outer ? previousColor : 0, outer ? 0 : nextColor, outer ? nextColor : 0 };
                trail_piece(rgb, a.at[k], a.at[k + 1], b.at[k], b.at[k + 1]);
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
