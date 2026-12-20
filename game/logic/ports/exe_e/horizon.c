/*
 * ports/exe_e/horizon.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/horizon.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CLIP_CODES (124)
#define K_INTERSECTIONS (76)
#define K_SCREEN_CORNERS (232)

#define K_BAND_COLOURS (248)
#define K_POLYGON_POINTS (276)

#define K_POLYGON_COLOURS (308)
#define K_SKY_STATE (0x800BCF90u)

#include "ac3/gs_rec.h"
extern int g_sky_emit;   /* (sky.c: records instead of packets on this call) */
/* a band polygon's record: corners a, b, c (and d) of the polygon points,
 * with their colours (Gouraud) or the first's; op from the first word as
 * the packet would carry it */
static void band_rec(u32 work, u32 first_word, int n, const u32 *corner, int shaded)
{
    GsRec *r = gr_add();
    GsPoly *q = &r->poly;
    r->kind = GR_POLY; q->op = (u8)(first_word >> 24); q->n = (u8)n; q->clut = q->tpage = 0;
    for (int i = 0; i < 4; i++) { q->uv[i] = 0; q->rgb[i] = q->xy[i] = 0; }
    for (int i = 0; i < n; i++) {
        q->xy[i] = mem_r32(work + K_POLYGON_POINTS + 4 * corner[i]);
        q->rgb[i] = (i == 0 ? first_word : shaded ? mem_r32(work + K_POLYGON_COLOURS + 4 * corner[i]) : first_word) & 0xFFFFFFu;
    }
}

/* 80095298 */
u32 horizon_flat_band(u32 context, u32 work, u32 band)
{
    
    s32 lower = mem_r32s(work + K_CLIP_CODES + 4 * band);
    s32 upper = mem_r32s(work + K_CLIP_CODES + 4 * (band + 1));
    u32 count = 0;
    void append(u32 from) {
        mem_w32(work + K_POLYGON_POINTS + 4 * count++, mem_r32(from));
    }
    for (u32 corner = 0; corner < 4; ++corner, lower >>= 2, upper >>= 2) {
        if (((lower | upper) & 3) == 3) append(work + K_SCREEN_CORNERS + 4 * corner);
        if ((lower & 15) == 9) append(work + K_INTERSECTIONS + 8 * band + 4);
        if ((upper & 15) == 9) append(work + K_INTERSECTIONS + 8 * band + 12);
        if ((upper & 15) == 6) append(work + K_INTERSECTIONS + 8 * band + 8);
        if ((lower & 15) == 6) append(work + K_INTERSECTIONS + 8 * band);
    }
    if (count < 3) return 4 * band;
    const u32 colour = mem_r32(work + K_BAND_COLOURS + 4 * band);
    if (g_sky_emit) {
        for (; count >= 4; count -= 2) { const u32 c[4] = { 0, count - 3, count - 1, count - 2 }; band_rec(work, colour | 0x28000000u, 4, c, 0); }
        if (count == 3) { const u32 c[3] = { 0, 1, 2 }; band_rec(work, colour | 0x20000000u, 3, c, 0); return mem_r32(work + K_POLYGON_POINTS + 8); }
        return 1;
    }
    while (count >= 4) {
        const u32 packet = mem_r32(context + 4);
        mem_w32(context + 4, packet + 24);
        mem_w32(packet, ((packet + 24) & 0xFFFFFFu) | 0x05000000u);
        mem_w32(packet + 4, colour | 0x28000000u);
        mem_w32(packet + 8, mem_r32(work + K_POLYGON_POINTS));
        mem_w32(packet + 12, mem_r32(work + K_POLYGON_POINTS + 4 * (count - 3)));
        mem_w32(packet + 16, mem_r32(work + K_POLYGON_POINTS + 4 * (count - 1)));
        mem_w32(packet + 20, mem_r32(work + K_POLYGON_POINTS + 4 * (count - 2)));
        count -= 2;
    }
    if (count == 3) {
        const u32 packet = mem_r32(context + 4);
        mem_w32(context + 4, packet + 20);
        mem_w32(packet, ((packet + 20) & 0xFFFFFFu) | 0x04000000u);
        mem_w32(packet + 4, colour | 0x20000000u);
        mem_w32(packet + 8, mem_r32(work + K_POLYGON_POINTS));
        mem_w32(packet + 12, mem_r32(work + K_POLYGON_POINTS + 4));
        const u32 last = mem_r32(work + K_POLYGON_POINTS + 8);
        mem_w32(packet + 16, last);
        return last;
    }
    return 1;
}

/* 8009546C */
u32 horizon_shaded_band(u32 context, u32 work, u32 band)
{
    
    GUEST_FRAME(frame, 16);
    const u32 upper_colour = mem_r32(work + K_BAND_COLOURS + 4 * band);
    const u32 lower_colour = mem_r32(work + K_BAND_COLOURS + 4 * (band - 1));
    gte_ctc2(21, (upper_colour & 255u) << 4);
    gte_ctc2(22, (upper_colour >> 4) & 0xFF0u);
    gte_ctc2(23, (upper_colour >> 12) & 0xFF0u);
    gte_mtc2(6, lower_colour);
    for (u32 i = 0; i < 3; ++i) gte_mtc2(12 + i, mem_r32(work + 36 + 8 * band + 4 * i));
    s32 lower = mem_r32s(work + K_CLIP_CODES + 4 * band);
    s32 upper = mem_r32s(work + K_CLIP_CODES + 4 * (band + 1));
    gte_op(0x1400006);
    const s32 area = ((s32)(gte_mfc2(24))) >> 4;
    u32 count = 0;
    void append(u32 point, u32 colour) {
        mem_w32(work + K_POLYGON_COLOURS + 4 * count, colour);
        mem_w32(work + K_POLYGON_POINTS + 4 * count++, mem_r32(point));
    }
    for (u32 corner = 0; corner < 4; ++corner, lower >>= 2, upper >>= 2) {
        if (((lower | upper) & 3) == 3) {
            mem_w32(work + K_POLYGON_POINTS + 4 * count, mem_r32(work + K_SCREEN_CORNERS + 4 * corner));
            const s32 corner_area = mem_r32s(work + 152 + 16 * (band - 1) + 4 * corner);
            u32 colour = lower_colour;
            if (area && corner_area > 0) {
                const s32 scaled = ((s32)(((u32)(corner_area)) << 8));
                if (area == -1 && scaled == (-2147483647 - 1))
                    unported(0x80095580u, "horizon colour division overflows (original BREAK)");
                gte_mtc2(8, wrap_div(scaled, area).lo);
                gte_op(0x780010);
                colour = gte_mfc2(22);
            }
            mem_w32(work + K_POLYGON_COLOURS + 4 * count++, colour);
        }
        if ((lower & 15) == 9) append(work + K_INTERSECTIONS + 8 * band + 4, lower_colour);
        if ((upper & 15) == 9) append(work + K_INTERSECTIONS + 8 * band + 12, upper_colour);
        if ((upper & 15) == 6) append(work + K_INTERSECTIONS + 8 * band + 8, upper_colour);
        if ((lower & 15) == 6) append(work + K_INTERSECTIONS + 8 * band, lower_colour);
    }
    if (g_sky_emit) {
        for (; count >= 4; count -= 2) {
            const u32 c[4] = { 0, count - 3, count - 1, count - 2 };
            band_rec(work, mem_r32(work + K_POLYGON_COLOURS) | 0x38000000u, 4, c, 1);
        }
        if (count == 3) {
            const u32 c[3] = { 0, 1, 2 };
            band_rec(work, mem_r32(work + K_POLYGON_COLOURS) | 0x30000000u, 3, c, 1);
            return mem_r32(work + K_POLYGON_POINTS + 8);
        }
        return 1;
    }
    while (count >= 4) {
        const u32 packet = mem_r32(context + 4);
        mem_w32(context + 4, packet + 36);
        mem_w32(packet, ((packet + 36) & 0xFFFFFFu) | 0x08000000u);
        mem_w32(packet + 4, mem_r32(work + K_POLYGON_COLOURS) | 0x38000000u);
        mem_w32(packet + 8, mem_r32(work + K_POLYGON_POINTS));
        mem_w32(packet + 12, mem_r32(work + K_POLYGON_COLOURS + 4 * (count - 3)));
        mem_w32(packet + 16, mem_r32(work + K_POLYGON_POINTS + 4 * (count - 3)));
        mem_w32(packet + 20, mem_r32(work + K_POLYGON_COLOURS + 4 * (count - 1)));
        mem_w32(packet + 24, mem_r32(work + K_POLYGON_POINTS + 4 * (count - 1)));
        mem_w32(packet + 28, mem_r32(work + K_POLYGON_COLOURS + 4 * (count - 2)));
        mem_w32(packet + 32, mem_r32(work + K_POLYGON_POINTS + 4 * (count - 2)));
        count -= 2;
    }
    if (count == 3) {
        const u32 packet = mem_r32(context + 4);
        mem_w32(context + 4, packet + 28);
        mem_w32(packet, ((packet + 28) & 0xFFFFFFu) | 0x06000000u);
        mem_w32(packet + 4, mem_r32(work + K_POLYGON_COLOURS) | 0x30000000u);
        mem_w32(packet + 8, mem_r32(work + K_POLYGON_POINTS));
        mem_w32(packet + 12, mem_r32(work + K_POLYGON_COLOURS + 4));
        mem_w32(packet + 16, mem_r32(work + K_POLYGON_POINTS + 4));
        mem_w32(packet + 20, mem_r32(work + K_POLYGON_COLOURS + 8));
        const u32 last = mem_r32(work + K_POLYGON_POINTS + 8);
        mem_w32(packet + 24, last);
        return last;
    }
    return 1;
}

/* 80094F50 */
u32 sky_altitude_colour(u32 colour, s32 camera_y)
{
    
    s32 level;
    if (camera_y > -41192) {
        gte_mtc2(6, mem_r32(colour));
        level = wrap_sub(-33000, camera_y) >> 1;
    } else {
        gte_mtc2(6, 0);
        level = wrap_sub(4096, wrap_sub(-41192, camera_y) >> 3);
    }
    gte_mtc2(8, ((u32)(level)));
    gte_ctc2(21, ((u32)(AC3_MAX(0, ((s32)(mem_r8(colour))) - 96))) << 4);
    gte_ctc2(22, ((u32)(AC3_MAX(0, ((s32)(mem_r8(colour + 1))) - 96))) << 4);
    const s32 blue = ((s32)(mem_r8(colour + 2))) - 32;
    gte_ctc2(23, ((u32)(AC3_MAX(0, blue))) << 4);
    gte_op(0x780010);
    mem_w32(colour, gte_mfc2(22));
    return ((u32)(blue)) << 4;
}

/* 80094D10 */
u32 horizon_colours(u32 context, u32 work)
{
    
    GUEST_FRAME(frame, 48);
    u32 environment(void) { return mem_r32(mem_r32(G_WORLD) + 580); }
    mem_w32(work + 248, mem_r32(environment() + 28) | 0x030303u);
    if (mem_r32s(context + 12) < -33000) sky_altitude_colour(work + 248, mem_r32s(context + 12));
    s32 blend = (2 * mem_r16s(environment() + 62) - (mem_r16s(context + 22) >> 1)) & 0x1FFF;
    if (blend > 4096) blend = 8192 - blend;
    mem_w32(work + 252, mem_r32(environment() + 20));
    mem_w32(work + 256, mem_r32(environment() + 36));
    mem_w32(work + 260, mem_r32(environment() + 24));
    mem_w32(work + 264, mem_r32(environment() + 40));
    if (blend >= 4096) {
        mem_w32(work + 252, mem_r32(work + 260));
        mem_w32(work + 256, mem_r32(work + 264));
    } else if (blend) {
        for (u32 i = 0; i < 2; ++i) {
            const u32 target = mem_r32(work + 260 + 4 * i);
            if (mem_r32(work + 252 + 4 * i) != target) packet_fade(work + 252 + 4 * i, target, blend);
        }
    }
    const u32 ground_colour = mem_r32(environment() + 8);
    mem_w32(work + 264, ground_colour);
    mem_w32(work + 260, ground_colour);
    mem_w32(work + 268, mem_r32(environment() + 4));
    if (!(mem_r32(work + 360) & 2u)) return 0;
    const u32 sky = mem_r32(K_SKY_STATE), flash = mem_r32(sky + 1484);
    if (!flash) return sky;
    gte_mtc2(6, 0);
    gte_mtc2(8, flash);
    for (u32 i = 0; i < 3; ++i) {
        const u32 colour = mem_r32(work + 248 + 4 * i);
        for (u32 ir = 9; ir <= 11; ++ir) gte_mtc2(ir, 1456);
        gte_mtc2(25, (colour & 255u) << 4);
        gte_mtc2(26, ((colour >> 8) & 255u) << 4);
        gte_mtc2(27, (colour >> 12) & 0xFF0u);
        gte_op(0x1A8003E);
        mem_w32(work + 248 + 4 * i, gte_mfc2(22));
    }
    return 0;
}

/* Dark skies can spend the entire colour change in a few scanlines.
 * Spread narrow ramps towards the zenith in camera-independent sky space.
 * Keep the lower horizon, stars, mission colours and bright skies intact.
 * The first two lines share a depth, the third is at 30720/32767 of it. */
static void dark_sky_ramp(u32 work, s32 focal, u32 shift)
{
    if (focal <= 0 || !g_view_distance) return;
    /* Fade the correction out over 32 colour levels so crossing 63/64
     * during a flash cannot switch the entire sky geometry in one field. */
    s32 peak = 0;
    for (u32 i = 0; i < 3; ++i)
        for (u32 ch = 0; ch < 3; ++ch) {
            const s32 v = mem_r8(work + 248 + 4 * i + ch);
            if (v > peak) peak = v;
        }
    if (peak >= 80) return;
    const s32 weight = AC3_MIN(32, 80 - peak);
    const s32 step = (24 * (32767 >> (shift - 1))) / focal;
    s32 below = mem_r16s(work + 62) * 32767 / 30720;
    const s32 horizon = below;
    for (s32 i = 1; i >= 0; --i) {
        const u32 at = work + 46 + 8 * i;
        s32 y = mem_r16s(at);
        if ((mem_r32(work + 248 + 4 * i) ^ mem_r32(work + 252 + 4 * i)) & 0xffffffu) {
            const s32 target = AC3_MAX(-32768, AC3_MIN(y, below - step));
            y += (target - y) * weight / 32;
            mem_w16(at, (u16)y);
        }
        below = y;
    }
    if (g_setting[SET_SMOOTH_SKY]) {
        /* One dark ramp can span most of the picture while the next
         * changes by as much in 24 lines. Move only their shared edge.
         * Use sky coordinates to avoid following screen clipping on rolls.
         * Fade the adjustment away for nearly flat colours and flashes. */
        const s32 top = mem_r16s(work + 46), mid = mem_r16s(work + 54);
        if (top >= mid || mid >= horizon) return;
        const int perceptual = g_setting[SET_RENDER_RECOVERY] & 32;
        s32 amount = weight, span[2];
        for (u32 band = 0; band < 2; ++band) {
            s32 delta = 0;
            for (u32 ch = 0; ch < 3; ++ch) {
                const u32 at = work + K_BAND_COLOURS + 4 * band + ch;
                const s32 d = AC3_ABS((s32)mem_r8(at) - (s32)mem_r8(at + 4));
                /* Approximate relative luma weights, retaining chromatic
                 * differences even when they cancel in signed luma. */
                delta += perceptual ? d * (ch == 1 ? 6 : ch == 0 ? 3 : 1) : d;
            }
            span[band] = delta;
            if (!perceptual) amount = AC3_MIN(amount, delta * 2);
        }
        /* With one nearly flat band, the other can still have a large
         * visible step. Fade the correction on total contrast instead. */
        if (perceptual) amount = AC3_MIN(amount, (span[0] + span[1]) / 5);
        /* Give steeper RGB changes more room. Leave at least a quarter
         * of the sky and the minimum angular width for each ramp. */
        if (!amount) return;
        const s32 height = horizon - top;
        const s32 guard = AC3_MAX(step, height / 4);
        if (height < 2 * guard) return;
        const s32 split = height * span[0] / (span[0] + span[1]);
        const s32 target = top + AC3_MAX(guard, AC3_MIN(height - guard, split));
        mem_w16(work + 54, (u16)(mid + (target - mid) * (3 * amount) / 128));
    }
}

/* 80094AC8 */
u32 horizon_boundaries(u32 context, u32 work)
{
    
    GUEST_FRAME(frame, 32);
    const s32 altitude = wrap_neg(mem_r32s(context + 12));
    const u32 shift = altitude > 36862 ? 3 : 2;
    const u32 world = mem_r32(G_WORLD);
    u32 environment(void) { return mem_r32(world + 580); }
    mem_w16(work + 46, ((u32)(wrap_add(altitude, 2 * mem_r16s(environment() + 34)) >> shift)));
    mem_w16(work + 54, ((u32)(wrap_add(altitude, 2 * mem_r16s(environment() + 32)) >> shift)));
    mem_w16(work + 62, ((u32)(wrap_add(altitude, 2 * mem_r16s(environment() + 16)) >> shift)));
    mem_w16(work + 78, ((u32)(altitude >> shift)));
    mem_w16(work + 70, ((u32)(wrap_add(altitude, mem_r16s(environment() + 16) >> 1) >> shift)));
    const s32 h = mem_r16s(context + 26);
    if (!h) unported(0x80094BA8u, "horizon span divides by zero (original BREAK)");
    dark_sky_ramp(work, h, shift);
    s32 span = ((s32)(wrap_div(3932040, h).lo));
    for (u32 i = 0; i < 5; ++i) {
        const u32 line = work + 44 + 8 * i;
        const u32 y = mem_r16(line + 2);
        mem_w16(line, ((u32)(-span)));
        mem_w16(line + 4, ((u32)(span)));
        mem_w16(line + 6, y);
        if (i == 2) span >>= 1;
    }
    mem_w32(work + 128, 32767u >> (shift - 1));
    mem_w32(work + 124, 32767u >> (shift - 1));
    mem_w32(work + 132, 30720u >> (shift - 1));
    mem_w32(work + 136, 30720u >> shift);
    if (mem_r32(work + 368)) {
        mem_w32(work + 272, 26624);
        const u32 y = mem_r16(work + 78) + 3072;
        mem_w16(work + 82, y);
        mem_w16(work + 78, y);
    } else if (mem_r32(work + 364)) {
        const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
        const s32 radius = (mem_r16s(view + 40) + mem_r16s(view + 42)) >> 1;
        mem_w32(work + 272, ((u32)(radius)));
        if (radius < 13312) {
            const s32 left = mem_r16s(work + 76) >> 1, right = mem_r16s(work + 80) >> 1;
            mem_w16(work + 76, ((u32)(left)));
            mem_w16(work + 80, ((u32)(right)));
        }
    } else mem_w32(work + 272, 26624);
    if (altitude >= mem_r32s(work + 272)) return 4;
    gte_mtc2(9, mem_r32(work + 272));
    gte_mtc2(10, ((u32)(altitude)));
    gte_op(0xA00428);
    const s32 squared = ((s32)(gte_mfc2(25) - gte_mfc2(26)));
    mem_w32(work + 140, ((u32)(isqrt(squared) >> shift)));
    return 5;
}

/* 800948A0 */
u32 horizon_project(u32 work, s32 count)
{
    
    GUEST_FRAME(frame, 48);
    gte_mtc2(4, 0);
    gte_mtc2(5, 0);
    bool previous_valid = false;
    u32 result = 0;
    s32 i = 0;
    u32 clip(s32 index) {
        const u32 line = work + 84 + 8u * ((u32)(index));
        return clip_screen_line(line, line + 4, 160, 120);
    }
    for (; i < count; ++i) {
        const u32 source = work + 44 + 8u * ((u32)(i));
        const u32 depth = mem_r32(work + 124 + 4u * ((u32)(i)));
        gte_mtc2(0, mem_r32(source));
        gte_mtc2(2, mem_r32(source + 4));
        gte_mtc2(1, depth);
        gte_mtc2(3, depth);
        gte_op(0x280030);
        if (previous_valid) clip(i - 1);
        previous_valid = !(gte_cfc2(31) & 0x6000u);
        if (previous_valid) {
            u32 a = gte_mfc2(12), b = gte_mfc2(13);
            if (g_gte_x_squeeze != 0x10000 && g_gte_x_squeeze > 0) {
    s32 at(u32 xy, u32 axis) { return ((s32)(((s16)(xy >> (16 * axis))))); }
    u32 out(u32 from, u32 other) {
                    u32 xy = 0;
                    for (u32 axis = 0; axis < 2; ++axis) {
                        const s32 mid = (at(from, axis) + at(other, axis)) / 2;
                        const s64 far = mid + ((s64)(at(from, axis) - mid)) * 0x10000 / g_gte_x_squeeze + (at(from, axis) > mid ? 1 : at(from, axis) < mid ? -1 : 0);
                        xy |= (((u32)(AC3_CLAMP(((s64)(far)), ((s64)(-32768)), ((s64)(32767))))) & 0xFFFFu) << (16 * axis);
                    }
                    return xy;
                }
                const u32 wa = out(a, b), wb = out(b, a);
                a = wa;
                b = wb;
            }
            mem_w32(source, a);
            mem_w32(source + 4, b);
            mem_w32(work + 84 + 8u * ((u32)(i)), a);
            mem_w32(work + 88 + 8u * ((u32)(i)), b);
            mem_w16(work + 40, mem_r16(work + 40) | (1u << (((u32)(i)) & 31u)));
        }
        result = 0;
    }
    if (previous_valid) result = clip(i - 1);
    return result;
}
