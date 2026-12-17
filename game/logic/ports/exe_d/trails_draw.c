/*
 * ports/exe_d/trails_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/trails_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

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
typedef struct TrailVector { s32 x, y, z; } TrailVector;

/* A world point relative to the camera, scaled down by `shift`. */
static TrailVector trail_relative(const TrailView *view, u32 point, u32 shift)
{
    return (TrailVector){ wrap_sar((s32)(mem_r32(point) - view->x), shift),
                          wrap_sar((s32)(mem_r32(point + 4) - view->y), shift),
                          wrap_sar((s32)(mem_r32(point + 8) - view->z), shift) };
}

/* Cheap distance estimate: a quarter of the sum of the absolute components. */
static s32 trail_distance(TrailVector v) { return (magnitude(v.x) + magnitude(v.y) + magnitude(v.z)) >> 2; }

/* Level of detail shift for a distance: 0 near, 1 mid, 2 far. */
static u32 trail_scale(s32 distance, s32 threshold)
{
    return distance > threshold ? 2 : distance > (threshold >> 1) ? 1 : 0;
}

/* GTE vector register `vertex` (V0..V2) from v. */
static void trail_load(u32 vertex, TrailVector v)
{
    gte_mtc2(vertex * 2, ((u32)v.x & 0xFFFFu) | ((u32)v.y << 16));
    gte_mtc2(vertex * 2 + 1, (u32)v.z);
}

/* GTE INTPL: from + (to - from) * t / 4096 (IR0 = t). */
static TrailVector trail_interpolate(TrailVector from, TrailVector to, u32 t)
{
    gte_mtc2(8, t);
    gte_mtc2(9, (u32)from.x);
    gte_mtc2(10, (u32)from.y);
    gte_mtc2(11, (u32)from.z);
    gte_ctc2(21, (u32)to.x);
    gte_ctc2(22, (u32)to.y);
    gte_ctc2(23, (u32)to.z);
    gte_op(0x980011u);
    return (TrailVector){ (s32)gte_mfc2(9), (s32)gte_mfc2(10), (s32)gte_mfc2(11) };
}

/* Link a primitive of `words` words into ordering table entry `ot`. */
static void trail_link(u32 ot, u32 packet, u32 words)
{
    mem_w32(packet, mem_r32(ot) | (words << 24));
    mem_w32(ot, packet & 0xFFFFFFu);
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
    const s32 range = ((s32)(gte_cfc2(26) << 2));
    const s32 detailedRange = range * 3, nearRange = range * 4;
    gte_mtc2(6, 0);
    /* The last iteration restores the environment colour even if slot
     * 31 is empty. Preserve that observable GTE state. */
    for (u32 bits = mask | 0x80000000u; bits; bits &= bits - 1) {
        const u32 ringIndex = __builtin_ctz(bits);
        const u32 environment = mem_r32(mem_r32(G_WORLD) + 616);
        for (u32 axis = 0; axis < 3; ++axis) gte_ctc2(21 + axis, mem_r8(environment + 32 + axis) << 4);
        if (!(mask & (1u << ringIndex))) continue;
        const u32 ring = pool + 4 + ringIndex * 2312;
        u32 count = 0, visible = 0, near = 0, clipped = 0, newest = 0;
        for (s32 sampleIndex = mem_r32s(ring + 4); sampleIndex < mem_r32s(ring); ++sampleIndex) {
            const u32 index = ((u32)(sampleIndex)) & 31u;
            const u32 sample = ring + K_SAMPLES + 64 * index;
            const __auto_type center = trail_relative(&projection, sample, 10);
            const s32 distance = trail_distance(center);
            if (distance > K_MAX_DISTANCE) continue;
            const u32 shift = trail_scale(distance, detailedRange);
            trail_load(0, (TrailVector){center.x >> shift, center.y >> shift, center.z >> shift});
            gte_op(0x180001u);
            const u32 entry = K_SCRATCH + 28 * count, bit = 1u << count;
            mem_w16(entry + 26, shift);
            mem_w32(entry, sample);
            if (distance < nearRange) near |= bit;
            if (sampleIndex == mem_r32s(ring) - 1) newest = bit;
            const s32 age = mem_r32s(ring + 8 + index * 4), life = mem_r32s(ring + 136 + index * 4);
            const u32 luminance = ((u32)((age * 16 < life ? age * 4 : life) << 5));
            const s32 depth = ((s32)(gte_mfc2(11))) >> (2 - shift);
            const u32 flags = gte_cfc2(31);
            gte_mtc2(8, luminance);
            gte_op(0x780010u);
            u32 candidate = bit;
            if (flags & 0x20000u) { clipped |= bit; candidate = 0; }
            const u32 xy = gte_mfc2(14);
            if (magnitude(((s32)(((s16)(xy))))) > width ||
                magnitude(((s32)(xy)) >> 16) > height) candidate = 0;
            visible |= candidate;
            mem_w32(entry + 8, xy);
            mem_w16(entry + 24, ((u32)(depth)));
            mem_w32(entry + 4, gte_mfc2(22));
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
            if (clipped & bit) {
                const u32 neighbour = i < count - 1 ? entry + 28 : entry - 28;
                const s32 neighbourDepth = mem_r16s(neighbour + 24);
                const s32 numerator = (depth - (((s32)(gte_cfc2(26))) >> 3)) << 12;
                const u32 fraction = wrap_div(numerator, depth - neighbourDepth).lo;
                const u32 neighbourSample = mem_r32(neighbour);
                trail_load(0, trail_interpolate(trail_relative(&projection, sample, shift),
                    trail_relative(&projection, neighbourSample, shift), fraction));
                gte_op(0x180001u);
                mem_w32(entry + 8, gte_mfc2(14));
                for (u32 point = 1; point < 4; ++point) {
                    trail_load(point - 1, trail_interpolate(trail_relative(&projection, sample + point * 16, shift),
                        trail_relative(&projection, neighbourSample + point * 16, shift), fraction));
                }
                mem_w32(entry + 4, 0);
            } else {
                for (u32 point = 1; point < 4; ++point) trail_load(point - 1, trail_relative(&projection, sample + point * 16, shift));
            }
            gte_op(0x280030u);
            if (depth < 0) mem_w16(entry + 24, 0);
            for (u32 point = 0; point < 3; ++point)
                mem_w32(entry + 12 + point * 4, newest & bit ? mem_r32(entry + 8) : gte_mfc2(12 + point));
            if (newest & bit) (void)gte_mfc2(27);
        }
        for (u32 i = 1; i < count; ++i) {
            const u32 previous = K_SCRATCH + (i - 1) * 28, next = previous + 28;
            const u32 pair = 3u << (i - 1);
            const s32 depth = mem_r16s(previous + 24);
            if ((visible & pair) != pair || depth >= K_LAST_BUCKET) continue;
            const u32 bucket = ot + ((u32)(depth >> 3)) * 4;
            if ((near & pair) != pair) {
                mem_w32(packets + 4, mem_r32(previous + 4) | 0x52000000u);
                mem_w32(packets + 8, mem_r32(previous + 8));
                mem_w32(packets + 12, mem_r32(next + 4));
                mem_w32(packets + 16, mem_r32(next + 8));
                trail_link(bucket, packets, 4);
                packets += 20;
            } else {
                for (u32 side = 0; side < 3; ++side) {
                    mem_w32(packets + 4, mem_r32(previous + 4) | 0x3A000000u);
                    mem_w32(packets + 8, mem_r32(previous + 8));
                    mem_w32(packets + 12, 0);
                    mem_w32(packets + 16, mem_r32(previous + 12 + side * 4));
                    mem_w32(packets + 20, mem_r32(next + 4));
                    mem_w32(packets + 24, mem_r32(next + 8));
                    mem_w32(packets + 28, 0);
                    mem_w32(packets + 32, mem_r32(next + 12 + side * 4));
                    trail_link(bucket, packets, 8);
                    packets += 36;
                }
            }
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
        const u32 ringIndex = __builtin_ctz(bits);
        const u32 ring = pool + K_POOL_B + 4 + ringIndex * 1288;
        u32 count = 0, visible = 0xFFFFFFFFu, near = 0xFFFFFFFFu;
        for (s32 sampleIndex = mem_r32s(ring + 4); sampleIndex < mem_r32s(ring); ++sampleIndex) {
            const u32 index = ((u32)(sampleIndex)) & 31u;
            const u32 sample = ring + K_SAMPLES + 32 * index;
            TrailVector center = {
                wrap_sar(((u32)(wrap_sar(mem_r32(sample) + mem_r32(sample + 16), 1))) - projection.x, 10),
                wrap_sar(((u32)(wrap_sar(mem_r32(sample + 4) + mem_r32(sample + 20), 1))) - projection.y, 10),
                wrap_sar(((u32)(wrap_sar(mem_r32(sample + 8) + mem_r32(sample + 24), 1))) - projection.z, 10)};
            const s32 distance = trail_distance(center);
            if (distance > K_MAX_DISTANCE) continue;
            const u32 shift = trail_scale(distance, detailedRange);
            trail_load(0, (TrailVector){center.x >> shift, center.y >> shift, center.z >> shift});
            gte_op(0x180001u);
            const u32 entry = K_SCRATCH + 24 * count, bit = 1u << count;
            mem_w32(entry + 20, shift);
            mem_w32(entry, sample);
            s32 intensity = mem_r32s(ring + 136 + 4 * index);
            if (distance > nearRange) { near &= ~bit; intensity >>= 1; }
            if (intensity > 32) intensity = 32;
            const s32 depth = ((s32)(gte_mfc2(19))) >> (2 - shift);
            const u32 xy = gte_mfc2(14);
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
            trail_load(0, trail_relative(&projection, sample, shift));
            trail_load(1, trail_relative(&projection, sample + 16, shift));
            gte_op(0x280030u);
            mem_w32(entry + 4, gte_mfc2(12));
            mem_w32(entry + 8, gte_mfc2(13));
        }
        for (u32 i = 1; i < count; ++i) {
            const u32 previous = K_SCRATCH + (i - 1) * 24, next = previous + 24;
            const u32 pair = 3u << (i - 1);
            const s32 depth = mem_r32s(previous + 12);
            if ((visible & pair) != pair || depth >= K_LAST_BUCKET) continue;
            const u32 bucket = ot + ((u32)(depth >> 3)) * 4;
            const u32 previousColor = mem_r32(previous + 16), nextColor = mem_r32(next + 16);
            if ((near & pair) != pair) {
                for (u32 side = 0; side < 2; ++side) {
                    mem_w32(packets + 4, previousColor | 0x52000000u);
                    mem_w32(packets + 8, mem_r32(previous + 4 + side * 4));
                    mem_w32(packets + 12, nextColor);
                    mem_w32(packets + 16, mem_r32(next + 4 + side * 4));
                    trail_link(bucket, packets, 4);
                    packets += 20;
                }
                continue;
            }
            const TrailVector previousLeft = {mem_r16s(previous + 4), mem_r16s(previous + 6), 0};
            const TrailVector previousRight = {mem_r16s(previous + 8), mem_r16s(previous + 10), 0};
            const TrailVector nextLeft = {mem_r16s(next + 4), mem_r16s(next + 6), 0};
            const TrailVector nextRight = {mem_r16s(next + 8), mem_r16s(next + 10), 0};
    void feather(TrailVector left, u32 t, u32 output) {
                gte_mtc2(8, t);
                gte_mtc2(9, ((u32)(left.x)));
                gte_mtc2(10, ((u32)(left.y)));
                gte_op(0x980011u);
                mem_w16(output, gte_mfc2(9));
                mem_w16(output + 2, gte_mfc2(10));
            }
    void edge(TrailVector left, TrailVector right, u32 offset) {
                gte_ctc2(21, ((u32)(right.x)));
                gte_ctc2(22, ((u32)(right.y)));
                feather(left, ((u32)(-192)), packets + offset);
                mem_w16(packets + offset + 8, ((u32)(left.x)));
                mem_w16(packets + offset + 10, ((u32)(left.y)));
                mem_w16(packets + offset + 36, ((u32)(left.x)));
                mem_w16(packets + offset + 38, ((u32)(left.y)));
                feather(left, 192, packets + offset + 44);
                feather(left, 3904, packets + offset + 72);
                mem_w16(packets + offset + 80, ((u32)(right.x)));
                mem_w16(packets + offset + 82, ((u32)(right.y)));
                mem_w16(packets + offset + 108, ((u32)(right.x)));
                mem_w16(packets + offset + 110, ((u32)(right.y)));
                feather(left, 4288, packets + offset + 116);
            }
            edge(previousLeft, previousRight, 8);
            edge(nextLeft, nextRight, 24);
            for (u32 ribbon = 0; ribbon < 4; ++ribbon) {
                const u32 packet = packets + 36 * ribbon;
                const bool outerFirst = !(ribbon & 1u);
                mem_w32(packet + 4, 0x3A000000u | (outerFirst ? 0 : previousColor));
                mem_w32(packet + 12, outerFirst ? previousColor : 0);
                mem_w32(packet + 20, outerFirst ? 0 : nextColor);
                mem_w32(packet + 28, outerFirst ? nextColor : 0);
                trail_link(bucket, packet, 8);
            }
            packets += 144;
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
