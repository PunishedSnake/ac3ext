/*
 * ports/exe_c/terrain_polygons.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/terrain_polygons.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "ac3/zone.h"
#include "logic/terrain_variety.h"
extern int g_tv_tile;   /* (terrain_tiles.c) */
int vu_terrain_quad_g(const u32 *polygon, const u32 *verts, u32 slot, int gouraud);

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
/* The subdivided ground near the camera straight to the renderer, as the
 * rest of the terrain (display_native_poly): it was the last of it still
 * built as PS1 packets, in the stage's memory (every word through the
 * out-of-line access path), linked, walked and read back into a record.
 * g_native_patches 0 (native_batch +1024): that way. */
int g_native_patches = 1;
u32 g_patch_polys;            /* (cumulative) */
static inline bool patch_native(void) { return g_native_patches && g_native_polys && gte_fast_on; }
/* a textured Gouraud quad (n 12) or triangle (n 9) of it: words as a PS1
 * command, with its corners' own fractions and depths. Too near for the
 * fade at the terrain's cut: band 0 */
void terrain_patch_poly(u32 work, const u32 *w, u32 n, const u16 *f, const u16 *z)
{
    s32 depth = 0;
    for (u32 i = 0; i < n / 3; ++i) depth = AC3_MAX(depth, (s32)z[i]);
    ++g_patch_polys;
    display_native_poly(mem_r32(work), mem_r32(work + K_ORDER_DEPTH), w, n, f, depth, 0, z, 0);
}
static void patch_note(u32 packet, u32 patch, const u32 *order, u32 level)
{
    u16 f[4], z[4];
    for (u32 i = 0; i < 4; ++i) { f[i] = s_patch_frac[level][order[i]]; z[i] = mem_r16(patch + K_DEPTHS + 2 * order[i]); }
    gte_packet_note_depth(packet + 4, f, z, 4, NOTE_DEPTH_OWN);
}
/* 80061FA8 */
u32 terrain_patch_0(u32 patch, u32 work, s32 levels, u32 orientation)
{
    
    GUEST_FRAME(f, 0x38);
    for (u32 i = 0; i < 3; ++i) {
        gte_mtc2(2 * i, mem_r32(patch + K_VERTEX_BYTES * i));
        gte_mtc2(2 * i + 1, mem_r32(patch + K_VERTEX_BYTES * i + 4));
    }
    gte_op(0x280030);
    const u32 level = AC3_MIN(((u32)((patch - (work + K_PATCH)) / K_PATCH_BYTES)), ((u32)(7u)));
    
    const u32 packet = mem_r32(work + 4), depthSlot = mem_r32(work + K_ORDER_DEPTH);
    const bool native = patch_native();
    if (!native) {
        mem_w16(packet + 26, mem_r16(work + K_TEXTURE_PAGE));
        mem_w16(packet + 14, mem_r16(work + K_PALETTE));
    }
    for (u32 i = 0; i < 3; ++i) mem_w32(patch + K_SCREENS + 4 * i, gte_mfc2(12 + i));
    if (gte_fast_on) for (u32 i = 0; i < 3; ++i) s_patch_frac[level][i] = (u16)gte_value_frac(gte_mfc2(12 + i));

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
    for (u32 i = 0; i < 3; ++i) mem_w16(patch + K_DEPTHS + 2 * i, gte_mfc2(17 + i));
    gte_op(0x1400006);
    s32 farthest = mem_r16s(patch + K_DEPTHS);
    for (u32 i = 1; i < 4; ++i) farthest = AC3_MAX(farthest, ((s32)(mem_r16s(patch + K_DEPTHS + 2 * i))));
    if (farthest < 31) return 0;
    s32 firstArea = ((s32)(gte_mfc2(24)));
    gte_mtc2(15, mem_r32(patch + K_SCREENS + 12));
    if (firstArea < 0) firstArea = wrap_neg(firstArea);
    gte_op(0x1400006);
    s32 secondArea = ((s32)(gte_mfc2(24)));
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
        if (native) {
            const u32 where[4] = { (u32)mem_r16(work + K_PALETTE) << 16, (u32)mem_r16(work + K_TEXTURE_PAGE) << 16, 0, 0 };
            u32 w[12];
            u16 f[4], z[4];
            for (u32 i = 0; i < 4; ++i) {
                w[3 * i] = colours[i]; w[3 * i + 1] = screens[i]; w[3 * i + 2] = uv[i] | where[i];
                f[i] = s_patch_frac[level][order[i]]; z[i] = mem_r16(patch + K_DEPTHS + 2 * order[i]);
            }
            terrain_patch_poly(work, w, 12, f, z);
            return 1;
        }
        for (u32 i = 0; i < 4; ++i) mem_w32(packet + 4 + 12 * i, colours[i]);
        for (u32 i = 0; i < 4; ++i) mem_w16(packet + 12 + 12 * i, uv[i]);
        for (u32 i = 0; i < 4; ++i) mem_w32(packet + 8 + 12 * i, screens[i]);
        mem_w32(packet, mem_r32(mem_r32(work) + 4 * depthSlot) | 0x0C000000u);
        ot_link(mem_r32(work) + 4 * depthSlot, packet);
        if (gte_fast_on) patch_note(packet, patch, order, level);
        mem_w32(work + 4, mem_r32(work + 4) + 52);
        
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
    gte_mtc2(6, mem_r32(polygon + 32));
    for (u32 i = 0; i < 3; ++i) gte_mtc2(20 + i, mem_r32(polygon + 36 + 4 * i));
    const u32 vertices = mem_r32(work + K_SOURCE_VERTICES), patch = work + K_PATCH;
    const u32 lastPair = mem_r32(polygon + 12);
    const u32 xy2 = mem_r32(vertices + (lastPair & 255u));
    const u32 z2 = mem_r16(vertices + ((lastPair >> 8) & 255u));
    mem_w16(patch + 28, z2);
    mem_w32(patch + 24, xy2);
    const u32 xy3 = mem_r32(vertices + ((lastPair >> 16) & 255u));
    const u32 z3 = mem_r16(vertices + (lastPair >> 24));
    const u32 firstPair = mem_r32(polygon + 8);
    gte_mtc2(0, xy3); gte_mtc2(1, z3);
    mem_w32(patch + 36, xy3); mem_w16(patch + 40, z3);
    gte_op(0x180001);
    
    const u32 xy0 = mem_r32(vertices + (firstPair & 255u));
    const u32 z0 = mem_r16(vertices + ((firstPair >> 8) & 255u));
    mem_w32(patch, xy0); mem_w16(patch + 4, z0);
    gte_op(0xF8002A);
    const u32 xy1 = mem_r32(vertices + ((firstPair >> 16) & 255u));
    const u32 z1 = mem_r16(vertices + (firstPair >> 24));
    for (u32 i = 0; i < 3; ++i) mem_w32(patch + 20 + 12 * i, gte_mfc2(20 + i));
    mem_w32(patch + 12, xy1); mem_w16(patch + 16, z1);
    gte_op(0x780010);
    const u32 lastUv = mem_r32(polygon + 28), uv0 = mem_r16(polygon + 20), uv1 = mem_r16(polygon + 24);
    mem_w16(patch + 30, lastUv);
    mem_w16(patch + 6, uv0); mem_w16(patch + 18, uv1); mem_w16(patch + 42, lastUv >> 16);
    mem_w32(patch + 8, gte_mfc2(22));
    mem_w32(patch + 60, gte_mfc2(14));
    mem_w16(patch + 70, gte_mfc2(19));
    if (gte_fast_on) s_patch_frac[0][3] = (u16)gte_value_frac(gte_mfc2(14));
    { ZONE(Z_T_PATCH); terrain_patch_0(patch, work, 4, 0); }
    return mem_r32(work + 4);
}

/* Native build helpers: NCLIP and the depth cue towards the far colour (fc,
 * GTE units: 16 per colour step), as the GTE computes them for DPCS. */
static inline s32 nclip_c(u32 a, u32 b, u32 c)
{
    const s32 x0 = (s16)a, y0 = (s16)(a >> 16), x1 = (s16)b, y1 = (s16)(b >> 16), x2 = (s16)c, y2 = (s16)(c >> 16);
    return x0 * y1 + x1 * y2 + x2 * y0 - x0 * y2 - x1 * y0 - x2 * y1;
}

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
    const bool native = g_native_polys && gte_fast_on;
    /* Animated scenery shares the polygon format, but the distant ground
     * only replaces tiles. Keep scenery through the last world slot. */
    const u32 depth_span = native && !g_terrain_tiles && g_view_distance
        ? 65535u - 121u : 0x777Fu;
    s32 fc[3] = { 0, 0, 0 };
    if (native) for (u32 c = 0; c < 3; ++c) fc[c] = (s32)gte_cfc2(21 + c);
    const s32 count = mem_r32s(list);
    u32 cursor = mem_r32(work + 4);
    /* native: the tile's far quads go to VU1 (drawn during the list walk) */
    int vu = 0;
    if (native && g_terrain_tiles && count > 0) {
        const s32 nverts = mem_r32s(mem_r32(work + 560) - 4);
        vu = vu_terrain_begin(ot, work + K_PROJECTED_VERTICES, nverts > 256 ? 256u : (u32)(nverts < 0 ? 0 : nverts), gouraud, fc);
    }
    const u32 stride = gouraud ? 48u : 36u;
    /* native: the projected vertices (scratchpad) and the polygons (RAM)
     * read in place, through host pointers (the words are little-endian) */
    const u32 *pv = native ? (const u32 *)mem_ptr(work + K_PROJECTED_VERTICES, 16) : NULL;
    const u32 *pl = native && count > 0 ? (const u32 *)mem_ptr(list + 4, stride * (u32)count) : NULL;
    /* TERRAIN VARIETY: the tile model's vertices and the scratch copy, as host pointers */
    const u32 *tv_stream = NULL;
    u32 *tv_scratch = NULL;
    if (g_tv_tile && native && pv && pl) {
        const s32 nv = mem_r32s(mem_r32(work + K_SOURCE_VERTICES) - 4);
        tv_stream = (const u32 *)mem_ptr(mem_r32(work + K_SOURCE_VERTICES), 20u * (u32)((nv > 0 ? nv + 2 : 3) / 3));
        tv_scratch = (u32 *)mem_ptr(work + K_FLAT_AS_GOURAUD, 48);
        if (!tv_scratch) tv_stream = NULL;
    }
    for (s32 i = 0; i < count; ++i) {
        u32 polygon = list + 4 + stride * ((u32)(i));
        bool gq = gouraud;
        const u32 *pw = pl ? pl + (stride / 4) * (u32)i : NULL;
        u32 tvw[12];
        if (pv && pw) {
            const u32 indices = pw[4];
            g_terrain_kind = g_terrain_tiles ? (pw[0] & 15u) : 0u;
            const u32 *v[4];
            for (u32 k = 0; k < 4; ++k) v[k] = pv + 4 * ((indices >> (8 * k)) & 255u);
            s32 depth = (s32)v[0][1];
            for (u32 k = 1; k < 4; ++k) depth = AC3_MAX(depth, (s32)v[k][1]);
            /* Saturated projection can reverse both triangles at touchdown.
             * Let subdivision test the child patches in that case. */
            if (nclip_c(v[0][0], v[1][0], v[2][0]) <= 0 && nclip_c(v[3][0], v[1][0], v[2][0]) >= 0 &&
                !(g_terrain_tiles && depth < 8 * K_SUBDIVIDE_DEPTH &&
                  ((s32)v[0][1] < 121 || (s32)v[1][1] < 121 ||
                   (s32)v[2][1] < 121 || (s32)v[3][1] < 121))) continue;
            if (((u32)(depth)) - 121u >= depth_span) continue;
            const s32 nslot = depth >> 3;
            if (tv_stream) {   /* (native only: the GTE path below keeps the packet sizes it had) */
                /* TERRAIN VARIETY (terrain_variety.c), for what is left after
                 * the culling: a Gouraud copy with the corners' colours and
                 * the texture mirrored; everything below reads it */
                for (u32 k = 0; k < stride / 4; ++k) tvw[k] = pw[k];
                if (!gouraud) {
                    tvw[8] |= 0x10000000u;                       /* (Gouraud) */
                    tvw[9] = tvw[10] = tvw[11] = tvw[8];
                }
                tv_quad_stream(tv_stream, tvw);
                pw = tvw; gq = true;
            }
            if (nslot >= K_SUBDIVIDE_DEPTH && vu && vu_terrain_quad_g(pw, pv, (u32)nslot, gq)) continue;
            /* everything else: the general path below */
        }
        if (tv_stream) {   /* (the general path reads the guest copy) */
            for (u32 k = 0; k < 12; ++k) tv_scratch[k] = tvw[k];
            polygon = work + K_FLAT_AS_GOURAUD;
        }
        const u32 indices = mem_r32(polygon + 16);
        g_terrain_kind = g_terrain_tiles ? (mem_r32(polygon) & 15u) : 0u;
        u32 points[4];
        for (u32 k = 0; k < 4; ++k) points[k] = work + K_PROJECTED_VERTICES + 16 * ((indices >> (8 * k)) & 255u);
        bool facing = pv && pw;  /* already tested above, including near-plane crossings */
        
        const u32 screen0 = mem_r32(points[0]), screen3 = mem_r32(points[3]);
        const u32 screen1 = mem_r32(points[1]), screen2 = mem_r32(points[2]);
        s32 depth = mem_r32s(points[0] + 4);
        for (u32 k = 1; k < 4; ++k) depth = AC3_MAX(depth, mem_r32s(points[k] + 4));
        if (!facing && native && g_terrain_tiles && depth < 8 * K_SUBDIVIDE_DEPTH)
            for (u32 k = 0; k < 4; ++k) facing |= mem_r32s(points[k] + 4) < 121;
        if (native) {
            /* native: the same tests in C, and the polygon handed over directly */
            if (!facing && nclip_c(screen0, screen1, screen2) <= 0 && nclip_c(screen3, screen1, screen2) >= 0) continue;
            if (((u32)(depth)) - 121u >= depth_span) continue;
            const s32 nslot = depth >> 3;
            if (nslot >= K_SUBDIVIDE_DEPTH) {
                if (vu && !tv_stream && vu_terrain_quad(polygon, (u32)nslot)) continue;
                const s32 ir0 = mem_r32s(points[0] + 8);
                const u32 rgbc = mem_r32(polygon + 32), code = rgbc & 0xFF000000u;
                const u32 lastUv = mem_r32(polygon + 28), firstUv = mem_r32(polygon + 20), secondUv = mem_r32(polygon + 24);
                u32 w[12];
                w[0] = cue_c(rgbc, ir0, fc) | code;
                if (gq) {
                    w[3] = cue_c(mem_r32(polygon + 36), ir0, fc) | code;
                    w[6] = cue_c(mem_r32(polygon + 40), ir0, fc) | code;
                    w[9] = cue_c(mem_r32(polygon + 44), ir0, fc) | code;
                    w[1] = screen0; w[2] = firstUv; w[4] = screen1; w[5] = secondUv;
                    w[7] = screen2; w[8] = lastUv; w[10] = screen3; w[11] = lastUv >> 16;
                } else {
                    w[1] = screen0; w[2] = firstUv; w[3] = screen1; w[4] = secondUv;
                    w[5] = screen2; w[6] = lastUv; w[7] = screen3; w[8] = lastUv >> 16;
                }
                u16 f[4];
                for (u32 k = 0; k < 4; ++k) f[k] = g_proj_frac[(indices >> (8 * k)) & 255u];
                u16 vz[4];
                for (u32 k = 0; k < 4; ++k) vz[k] = (u16)mem_r32(points[k] + 4);
                display_native_poly(ot, scenery_slot((u32)depth), w, gq ? 12 : 9, f, depth, 0, vz, terrain_fade_band(g_terrain_tiles));
                continue;
            }
            /* near polygons are subdivided: the original path below */
        }
        const s32 area = gte_nclip3(screen0, screen1, screen2);
        gte_mtc2(12, screen3);
        if (!facing && area <= 0) { if (gte_nclip3(screen3, screen1, screen2) >= 0) continue; }
        if (((u32)(depth)) - 121u >= depth_span) continue;
        const s32 slot = depth >> 3;
        if (slot < K_SUBDIVIDE_DEPTH) {
            mem_w32(work + K_ORDER_DEPTH, ((u32)(slot)));
            u32 source = polygon;
            if (!gq) {
                source = work + K_FLAT_AS_GOURAUD;
                mem_w32(source, mem_r32(polygon));
                const u32 xy = mem_r32(polygon + 8), z = mem_r32(polygon + 12);
                mem_w32(source + 8, xy); mem_w32(source + 12, z);
                const u32 uv0 = mem_r32(polygon + 20), uv1 = mem_r32(polygon + 24), uv2 = mem_r32(polygon + 28);
                mem_w32(source + 28, uv2); mem_w32(source + 20, uv0); mem_w32(source + 24, uv1);
                const u32 colour = (mem_r32(polygon + 32) & 0x03FFFFFFu) | 0x3C000000u;
                for (u32 k = 0; k < 4; ++k) mem_w32(source + 32 + 4 * k, colour);
            }
            mem_w32(work + 4, cursor);
            cursor = terrain_polygon_patch(source, work);
            continue;
        }
        gte_mtc2(8, mem_r32(points[0] + 8));
        gte_mtc2(6, mem_r32(polygon + 32));
        if (gq) for (u32 k = 0; k < 3; ++k) gte_mtc2(20 + k, mem_r32(polygon + 36 + 4 * k));
        mem_w32(cursor + 8, screen0);
        if (gq) gte_op(0xF8002A);
        mem_w32(cursor, mem_r32(ot + 4 * ((u32)(slot))) | (gq ? 0x0C000000u : 0x09000000u));
        ot_link(ot + 4 * ((u32)(slot)), cursor);
        if (!gq) gte_op(0x780010);
        const u32 lastUv = mem_r32(polygon + 28), firstUv = mem_r32(polygon + 20), secondUv = mem_r32(polygon + 24);
        if (gq) {
            for (u32 k = 0; k < 3; ++k) mem_w32(cursor + 16 + 12 * k, gte_mfc2(20 + k));
            mem_w32(cursor + 12, firstUv); mem_w32(cursor + 24, secondUv);
            gte_op(0x780010);
            mem_w32(cursor + 36, lastUv); mem_w32(cursor + 48, lastUv >> 16);
        } else {
            mem_w32(cursor + 28, lastUv); mem_w32(cursor + 12, firstUv);
            mem_w32(cursor + 20, secondUv); mem_w32(cursor + 36, lastUv >> 16);
        }
        if (gte_fast_on) {   /* the vertices' sub-pixel fractions travel with the packet */
            u16 f[4];
            u16 z[4];
            for (u32 k = 0; k < 4; ++k) { f[k] = g_proj_frac[(indices >> (8 * k)) & 255u]; z[k] = (u16)mem_r32(points[k] + 4); }
            gte_packet_note_depth(cursor + 4, f, z, 4, NOTE_DEPTH_OWN);
        }
        mem_w32(cursor + 4, gte_mfc2(22));
        mem_w32(cursor + (gq ? 20u : 16u), gte_mfc2(13));
        mem_w32(cursor + (gq ? 32u : 24u), gte_mfc2(14));
        mem_w32(cursor + (gq ? 44u : 32u), gte_mfc2(12));
        
        cursor += gq ? 52u : 40u;
    }
    mem_w32(work + 4, cursor);
    return count > 0 ? 0u : list;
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
