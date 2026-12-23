/*
 * ports/exe_c/terrain_polygons.c - the objects on the ground whose models
 * have the ground tiles' format (terrain_models): their polygons, straight
 * to the renderer; a near one is cut into patches. 800619E0..80062A8C of
 * the original, which drew the ground itself with them too (that is VU1's
 * now: terrain_tiles.c).
 */
#include "logic/port.h"
#include "ac3/zone.h"
#include "logic/terrain_variety.h"
extern int g_tv_tile;   /* (terrain_tiles.c) */

#define K_PROJECTED_VERTICES (32)

#define K_SOURCE_VERTICES (560)

#define K_FLAT_AS_GOURAUD (564)

#define K_ORDER_DEPTH (612)

#define K_TEXTURE_PAGE (616)

#define K_PALETTE (618)

#define K_PATCH (624)

#define K_PATCH_BYTES (72)

#define K_VERTEX_BYTES (12)

#define K_SCREENS (48)

#define K_DEPTHS (64)

#define K_SUBDIVIDE_DEPTH (911)
/* The subdivided corners' own sub-pixel fractions, beside the patch stack
 * (its records have no room): with the depths the stack keeps, they go with
 * the packet. By position a corner on the same whole pixel as another
 * object's vertex took that object's depth: a hole in the ground beside the
 * camera, or a wall drawn through the player's aircraft, for one picture. */
static u16 s_patch_frac[8][4];
u32 g_patch_polys;            /* (cumulative) */
/* a patch: a textured Gouraud quad (n 12) or triangle (n 9), with its
 * corners' own fractions and depths */
void terrain_patch_poly(u32 work, const u32 *w, u32 n, const u16 *f, const u16 *z)
{
    ++g_patch_polys;
    display_native_poly(mem_r32(work), mem_r32(work + K_ORDER_DEPTH), w, n, f, z, 0);
}
/* 80061FA8 */
u32 terrain_patch_0(u32 patch, u32 work, s32 levels, u32 orientation)
{
    
    GUEST_FRAME(f, 0x38);
    const V3 corner[3] = { v3_at(patch), v3_at(patch + K_VERTEX_BYTES), v3_at(patch + 2 * K_VERTEX_BYTES) };
    Spot at[3];
    geom_project3(at, corner);
    const u32 level = AC3_MIN(((u32)((patch - (work + K_PATCH)) / K_PATCH_BYTES)), ((u32)(7u)));
    
    for (u32 i = 0; i < 3; ++i) { mem_w32(patch + K_SCREENS + 4 * i, at[i].xy); s_patch_frac[level][i] = spot_frac(&at[i]); }

    u32 outside = 0;
    bool inside = false;
    for (u32 i = 0; i < 4; ++i) {
        const s32 x = mem_r16s(patch + K_SCREENS + 4 * i), y = mem_r16s(patch + K_SCREENS + 4 * i + 2);
        u32 code = x < -160 ? 1u : x > 160 ? 16u : 0u;
        code |= y < -120 ? 256u : y > 120 ? 4096u : 0u;
        outside |= code << i;
        if (!code) { inside = true; break; }
    }
    if (!inside) {
        for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 shift = ((const u32[]){0u, 4u, 8u, 12u})[_i1]; if (((outside >> shift) & 15u) == 15u) return 0; }
    }
    for (u32 i = 0; i < 3; ++i) mem_w16(patch + K_DEPTHS + 2 * i, (u32)at[i].z);
    s32 farthest = mem_r16s(patch + K_DEPTHS);
    for (u32 i = 1; i < 4; ++i) farthest = AC3_MAX(farthest, ((s32)(mem_r16s(patch + K_DEPTHS + 2 * i))));
    if (farthest < 31) return 0;
    s32 firstArea = screen_area(at[0].xy, at[1].xy, at[2].xy);
    if (firstArea < 0) firstArea = wrap_neg(firstArea);
    s32 secondArea = screen_area(at[1].xy, at[2].xy, mem_r32(patch + K_SCREENS + 12));
    if (secondArea < 0) secondArea = wrap_neg(secondArea);
    const s32 area = wrap_add(firstArea, secondArea);
    if (area <= 81918 && levels >= 4) levels = 3;
    if (area < 28735 && levels >= 3) levels = 2;
    if (area < 12415 && levels >= 2) levels = 1;
    if (area < 5375 && levels > 0) levels = 0;
    const s32 nextLevel = wrap_sub(levels, 1);
    if (nextLevel < 0) {
        static const u32 order_turned[4] = { 1, 3, 0, 2 }, order_plain[4] = { 0, 1, 2, 3 };
        const u32 *order = (orientation & 1u) ? order_turned : order_plain;
        u32 colours[4], uv[4], screens[4];
        for (u32 i = 0; i < 4; ++i) {
            colours[i] = mem_r32(patch + K_VERTEX_BYTES * order[i] + 8);
            uv[i] = mem_r16(patch + K_VERTEX_BYTES * order[i] + 6);
            screens[i] = mem_r32(patch + K_SCREENS + 4 * order[i]);
        }
        const u32 where[4] = { (u32)mem_r16(work + K_PALETTE) << 16, (u32)mem_r16(work + K_TEXTURE_PAGE) << 16, 0, 0 };
        u32 w[12];
        u16 frac[4], z[4];
        for (u32 i = 0; i < 4; ++i) {
            w[3 * i] = colours[i]; w[3 * i + 1] = screens[i]; w[3 * i + 2] = uv[i] | where[i];
            frac[i] = s_patch_frac[level][order[i]]; z[i] = mem_r16(patch + K_DEPTHS + 2 * order[i]);
        }
        terrain_patch_poly(work, w, 12, frac, z);
        return 1;
    }

    const u32 child = patch + K_PATCH_BYTES;
    vertex_midpoint(child, patch + ((orientation & 1u) ? 0u : 12u), patch + ((orientation & 1u) ? 36u : 24u));
    vertex_midpoint(child + 12, patch, patch + 24);
    vertex_midpoint(child + 24, patch, patch + 12);
    const u32 corners[4] = {0, 1, 3, 2};
    const u32 turns[4] = {2, 3, 0, 1};
    for (u32 i = 0; i < 4; ++i) {
        if (i) {
            const u32 x = mem_r32(child + 24), y = mem_r32(child + 28), z = mem_r32(child + 32);
            mem_w32(child + 12, x); mem_w32(child + 16, y); mem_w32(child + 20, z);
            const u32 a = patch + K_VERTEX_BYTES * corners[i], b = patch + K_VERTEX_BYTES * corners[(i + 1) & 3u];
            vertex_midpoint(child + 24, i == 3 ? b : a, i == 3 ? a : b);
        }
        const u32 corner = corners[i];
        for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 offset = ((const u32[]){0u, 4u, 8u})[_i2]; mem_w32(child + 36 + offset, mem_r32(patch + K_VERTEX_BYTES * corner + offset)); }
        mem_w32(child + 60, mem_r32(patch + K_SCREENS + 4 * corner));
        mem_w16(child + 70, mem_r16(patch + K_DEPTHS + 2 * corner));
        s_patch_frac[AC3_MIN(level + 1, 7u)][3] = s_patch_frac[level][corner];
        
        if (terrain_patch_0(child, work, nextLevel, orientation + turns[i])) {
            const u32 a = patch + K_VERTEX_BYTES * corners[i], b = patch + K_VERTEX_BYTES * corners[(i + 1) & 3u];
            terrain_triangle(a, b, child + 24, work);
        }
    }
    return 1;
}

/* 8006258C */
u32 terrain_polygon_patch(u32 polygon, u32 work)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w16(work + K_TEXTURE_PAGE, mem_r16(polygon + 26));
    mem_w16(work + K_PALETTE, mem_r16(polygon + 22));
    const u32 vertices = mem_r32(work + K_SOURCE_VERTICES), patch = work + K_PATCH;
    const u32 lastPair = mem_r32(polygon + 12);
    const u32 xy2 = mem_r32(vertices + (lastPair & 255u));
    const u32 z2 = mem_r16(vertices + ((lastPair >> 8) & 255u));
    mem_w16(patch + 28, z2);
    mem_w32(patch + 24, xy2);
    const u32 xy3 = mem_r32(vertices + ((lastPair >> 16) & 255u));
    const u32 z3 = mem_r16(vertices + (lastPair >> 24));
    const u32 firstPair = mem_r32(polygon + 8);
    mem_w32(patch + 36, xy3); mem_w16(patch + 40, z3);
    Spot last;
    geom_project(&last, v3((s16)xy3, (s32)xy3 >> 16, (s16)z3));
    const u32 xy0 = mem_r32(vertices + (firstPair & 255u));
    const u32 z0 = mem_r16(vertices + ((firstPair >> 8) & 255u));
    mem_w32(patch, xy0); mem_w16(patch + 4, z0);
    const u32 xy1 = mem_r32(vertices + ((firstPair >> 16) & 255u));
    const u32 z1 = mem_r16(vertices + (firstPair >> 24));
    const u32 first = mem_r32(polygon + 32), code = first & 0xFF000000u;       /* (its command is all four's) */
    for (u32 i = 0; i < 3; ++i) mem_w32(patch + 20 + 12 * i, hazed((mem_r32(polygon + 36 + 4 * i) & 0xFFFFFFu) | code, last.fog));
    mem_w32(patch + 12, xy1); mem_w16(patch + 16, z1);
    const u32 lastUv = mem_r32(polygon + 28), uv0 = mem_r16(polygon + 20), uv1 = mem_r16(polygon + 24);
    mem_w16(patch + 30, lastUv);
    mem_w16(patch + 6, uv0); mem_w16(patch + 18, uv1); mem_w16(patch + 42, lastUv >> 16);
    mem_w32(patch + 8, hazed(first, last.fog));
    mem_w32(patch + 60, last.xy);
    mem_w16(patch + 70, (u32)last.z);
    s_patch_frac[0][3] = spot_frac(&last);
    { ZONE(Z_T_PATCH); terrain_patch_0(patch, work, 4, 0); }
    return mem_r32(work + 4);
}

/* a colour part of the way into the haze (fc, 16 to a step) */
static inline u32 cue_c(u32 rgb, s32 ir0, const s32 fc[3])
{
    u32 out = 0;
    for (u32 c = 0; c < 3; ++c) {
        const s32 v = (s32)((rgb >> (8 * c)) & 0xFFu);
        s32 o = ((v << 16) + ir0 * (fc[c] - (v << 4))) >> 16;
        o = o < 0 ? 0 : o > 255 ? 255 : o;
        out |= (u32)o << (8 * c);
    }
    return out;
}

u32 terrain_polygon_list(u32 work, bool gouraud)
{
    const u32 list = mem_r32(work + 8), ot = mem_r32(work);
    /* (with VIEW DISTANCE an object is drawn as far as its depth counts) */
    const u32 depth_span = g_view_distance ? 65535u - 121u : 0x777Fu;
    const s32 *const fc = geom.far;
    const s32 count = mem_r32s(list);
    if (count <= 0) return list;
    const u32 words = gouraud ? 12 : 9;
    /* the projected vertices (scratchpad: xy, z, haze, unused) and the
     * polygons (RAM), in place */
    const u32 *const pv = (const u32 *)mem_ptr(work + K_PROJECTED_VERTICES, 16);
    const u32 *pw = (const u32 *)mem_ptr(list + 4, 4 * words * (u32)count);
    if (!pv || !pw) return 0;
    /* TERRAIN VARIETY: the model's vertices, and where a changed polygon goes to be cut up */
    const u32 *tv_stream = NULL;
    if (g_tv_tile) {
        const s32 nv = mem_r32s(mem_r32(work + K_SOURCE_VERTICES) - 4);
        tv_stream = (const u32 *)mem_ptr(mem_r32(work + K_SOURCE_VERTICES), 20u * (u32)((nv > 0 ? nv + 2 : 3) / 3));
    }
    for (s32 i = 0; i < count; ++i, pw += words) {
        const u32 *v[4];
        s32 depth = 0;
        for (u32 k = 0; k < 4; ++k) { v[k] = pv + 4 * (pw[4] >> (8 * k) & 255u); depth = AC3_MAX(depth, (s32)v[k][1]); }
        if (screen_area(v[0][0], v[1][0], v[2][0]) <= 0 && screen_area(v[3][0], v[1][0], v[2][0]) >= 0) continue;
        if ((u32)depth - 121u >= depth_span) continue;
        const u32 *p = pw;
        u32 own[12];
        bool gq = gouraud;
        if (tv_stream) {       /* a Gouraud copy with the corners' colours and the texture mirrored (terrain_variety.c) */
            for (u32 k = 0; k < words; ++k) own[k] = pw[k];
            if (!gouraud) { own[8] |= 0x10000000u; own[9] = own[10] = own[11] = own[8]; }
            tv_quad_stream(tv_stream, own);
            p = own; gq = true;
        }
        if (depth >> 3 < K_SUBDIVIDE_DEPTH) {                    /* a near one is cut up, as a Gouraud one */
            const u32 source = work + K_FLAT_AS_GOURAUD;
            for (u32 k = 0; k < 8; ++k) mem_w32(source + 4 * k, p[k]);
            for (u32 k = 0; k < 4; ++k) mem_w32(source + 32 + 4 * k, gq ? p[8 + k] : (p[8] & 0x03FFFFFFu) | 0x3C000000u);
            mem_w32(work + K_ORDER_DEPTH, (u32)depth >> 3);
            terrain_polygon_patch(source, work);
            continue;
        }
        const s32 ir0 = (s32)v[0][2];
        const u32 code = p[8] & 0xFF000000u, uv[4] = { p[5], p[6], p[7], p[7] >> 16 };
        u32 w[12], n = 0;
        u16 f[4], z[4];
        for (u32 k = 0; k < 4; ++k) {
            if (!k || gq) w[n++] = cue_c(p[8 + k], ir0, fc) | code;
            w[n++] = v[k][0]; w[n++] = uv[k];
            f[k] = g_proj_frac[p[4] >> (8 * k) & 255u]; z[k] = (u16)v[k][1];
        }
        display_native_poly(ot, scenery_slot((u32)depth), w, n, f, z, 0);
    }
    return 0;
}

/* 800619E0 */
u32 terrain_flat_polygons(u32 work)
{
    
    GUEST_FRAME(f, 0x38);
    return terrain_polygon_list(work, false);
}

/* 80061C3C */
u32 terrain_gouraud_polygons(u32 work)
{
    
    GUEST_FRAME(f, 0x30);
    return terrain_polygon_list(work, true);
}
