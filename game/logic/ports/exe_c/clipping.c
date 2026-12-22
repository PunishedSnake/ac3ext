/*
 * ports/exe_c/clipping.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/clipping.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8005F2B4 */
u32 clip_screen_line(u32 a, u32 b, s32 halfWidth, s32 halfHeight)
{
    u32 outside(u32 point) {
        const s32 x = mem_r16s(point), y = mem_r16s(point + 2);
        const u32 horizontal = x < wrap_neg(halfWidth) ? 1u : x > halfWidth ? 2u : 0u;
        return horizontal | (y < wrap_neg(halfHeight) ? 4u : y > halfHeight ? 8u : 0u);
    }
    u32 codeA = outside(a), codeB = outside(b);
    for (u32 attempt = 0; attempt < 8; ++attempt) {
        if (codeA & codeB) return 0;
        if (!(codeA | codeB)) return 1;
        if (!codeA) {
            AC3_SWAP(a, b);
            codeB = 0;
        } else {
            const bool horizontal = (codeA & 3u) != 0;
            const u32 along = horizontal ? 0u : 2u, across = horizontal ? 2u : 0u;
            const s32 extent = horizontal ? halfWidth : halfHeight;
            const s32 edge = (codeA & (horizontal ? 1u : 4u)) ? wrap_neg(extent) : extent;
            const s32 origin = mem_r16s(a + along);
            const s32 denominator = mem_r16s(b + along) - origin;
            const s32 numerator = wrap_mul(mem_r16s(b + across) - mem_r16s(a + across), wrap_sub(edge, origin));
            if (!denominator) unported(horizontal ? 0x8005F3F4u : 0x8005F474u, "line clipping division by zero");
            if (denominator == -1 && ((u32)(numerator)) == 0x80000000u)
                unported(horizontal ? 0x8005F40Cu : 0x8005F48Cu, "line clipping division overflow");
            const u32 value = mem_r16(a + across) + wrap_div(numerator, denominator).lo;
            mem_w16(a + along, ((u32)(edge)));
            mem_w16(a + across, value);
        }
        codeA = outside(a);
    }
    return 1;
}

/* 8005F510 */
u32 clip_segment_height(u32 start, u32 delta, s32 height, u32 out)
{
    
    const s32 startY = mem_r32s(start + 4), dy = mem_r32s(delta + 4);
    const s32 distance = wrap_sub(height, startY);
    if ((dy > 0 && height < startY) || (dy < 0 && startY < height) || (!dy && height != startY)) return 0;
    s32 z;
    if (dy) {
    s32 quotient(s32 value, s32 divisor, bool last) {
            const s32 product = wrap_mul(value, distance);
            if (!divisor) unported(dy > 0 ? 0x8005F5A0u : 0x8005F64Cu, "height clipping division by zero");
            if (divisor == -1 && ((u32)(product)) == 0x80000000u)
                unported(dy > 0 ? (last ? 0x8005F5B8u : 0x8005F56Cu) : (last ? 0x8005F664u : 0x8005F618u), "height clipping division overflow");
            return ((s32)(wrap_div(product, divisor).lo));
        }
        mem_w32(out, ((u32)(quotient(mem_r32s(delta), dy, false))));
        z = quotient(mem_r32s(delta + 8), mem_r32s(delta + 4), true);
    } else {
        mem_w32(out, mem_r32(delta));
        z = mem_r32s(delta + 8);
    }
    mem_w32(out + 4, ((u32)(distance)));
    mem_w32(out + 8, ((u32)(z)));
    for (size_t _i1 = 0; _i1 < 2; ++_i1) { const u32 axis = ((const u32[]){0u, 8u})[_i1]; 
        const s32 endpoint = mem_r32s(delta + axis), clipped = mem_r32s(out + axis);
        if (endpoint < 0 ? clipped < endpoint : endpoint < clipped) {
            mem_w32(out + axis, ((u32)(endpoint)));
            mem_w32(out + 4, mem_r32(delta + 4));
        }
     }
    return mem_r32(out + 4) != mem_r32(delta + 4);
}

/* 80061ED4 */
u32 terrain_triangle(u32 a, u32 b, u32 c, u32 work)
{
    
    u32 vertex = 0;
    for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 point = ((const u32[]){a, b, c})[_i2]; 
        gte_mtc2(2 * vertex, mem_r32(point));
        gte_mtc2(2 * vertex + 1, mem_r32(point + 4));
        ++vertex;
     }
    const u32 colourA = mem_r32(a + 8);
    const u32 packet = mem_r32(work + 4);
    gte_op(0x280030);
    extern int g_native_patches;
    void terrain_patch_poly(u32 work, const u32 *w, u32 n, const u16 *f, const u16 *z);   /* (terrain_polygons.c) */
    if (g_native_patches && g_native_polys && gte_fast_on) {
        const u32 bad = gte_cfc2(31);
        if (((s32)(bad)) < 0) return bad;
        const u32 from[3] = {a, b, c}, where[3] = { (u32)mem_r16(work + 618) << 16, (u32)mem_r16(work + 616) << 16, 0 };
        u32 w[9];
        u16 fr[4] = {0}, z[4] = {0};
        for (u32 i = 0; i < 3; ++i) {
            w[3 * i] = mem_r32(from[i] + 8); w[3 * i + 1] = gte_mfc2(12 + i); w[3 * i + 2] = mem_r16(from[i] + 6) | where[i];
            fr[i] = (u16)gte_value_frac(gte_mfc2(12 + i)); z[i] = (u16)gte_mfc2(17 + i);
        }
        w[0] = (w[0] & 0x00FFFFFFu) | 0x34000000u;
        terrain_patch_poly(work, w, 9, fr, z);
        return 0;
    }
    Exact exact[3];
    
    const u32 colourB = mem_r32(b + 8);
    mem_w32(packet + 4, colourA);
    mem_w32(packet + 16, colourB);
    const u32 uvC = mem_r16(c + 6), colourC = mem_r32(c + 8);
    mem_w16(packet + 36, uvC);
    mem_w32(packet + 28, colourC);
    const u32 uvA = mem_r16(a + 6), uvB = mem_r16(b + 6);
    mem_w16(packet + 12, uvA);
    mem_w16(packet + 24, uvB);
    const u32 palette = mem_r16(work + 618), page = mem_r16(work + 616);
    mem_w8(packet + 7, 0x34);
    mem_w16(packet + 14, palette);
    mem_w16(packet + 26, page);
    const u32 depth = mem_r32(work + 612);
    const u32 flags = gte_cfc2(31);
    if (((s32)(flags)) < 0) return flags;
    mem_w32(work + 4, mem_r32(work + 4) + 40);
    mem_w32(packet, mem_r32(mem_r32(work) + 4 * depth) | 0x09000000u);
    ot_link(mem_r32(work) + 4 * depth, packet);
    for (u32 i = 0; i < 3; ++i) mem_w32(packet + 8 + 12 * i, gte_mfc2(12 + i));
    if (gte_fast_on) {   /* its corners' own fractions and depths (terrain_polygons.c) */
        u16 fr[3], z[3];
        for (u32 i = 0; i < 3; ++i) { fr[i] = (u16)gte_value_frac(gte_mfc2(12 + i)); z[i] = (u16)gte_mfc2(17 + i); }
        gte_packet_note_depth(packet + 4, fr, z, 3, NOTE_DEPTH_OWN);
    }
    return packet & 0xFFFFFFu;
}
