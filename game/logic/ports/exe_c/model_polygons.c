/*
 * ports/exe_c/model_polygons.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/model_polygons.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/terrain_variety.h"
extern int g_tv_tile;   /* (terrain_tiles.c) */

#define K_SCREENS (16)

#define K_DEPTHS (676)

#define K_NORMALS (1008)

#define K_CENTER_DEPTH (1014)

#define K_LOCAL_ORDER_TABLE (1016)

enum ColourPath { Stored, DepthCued, Lit };

/* ---- native build: model polygons as native polygons ----
 * With the native GTE path on, a polygon's command words are built here
 * instead of in a guest packet, and handed to the renderer with each
 * vertex's sub-pixel fraction and depth (display_native_poly). Stored
 * models (ground objects) go straight into their world ordering-table
 * entry; aircraft are sorted into a 39-entry table of their own linked at
 * their centre's entry, so their polygons are kept here until the model is
 * done and then handed over in the order the game's table would draw them. */
typedef struct { u32 w[12]; u16 f[4], vz[4]; s32 depth; u8 local, n; } ModelPoly;
#define MODEL_POLYS_MAX 2048
static ModelPoly s_model_polys[MODEL_POLYS_MAX];
static u32 s_model_count;

/* The aircraft model's polygons (local entries 0..38 of its own table at
 * local_table, linked into world entry `slot` of `ot`): each drawn when the
 * walk reaches its local entry, between the game's own packets there (the
 * heat haze behind the engines copies the screen as it was then; with all
 * of the model drawn at the world entry, the copy had the flames and the
 * nozzles in it). Within an entry the newest packet first, as the game's. */
void model_native_flush(u32 ot, s32 slot, bool visible, u32 local_table)
{
    if (visible && s_model_count) {
        for (u32 i = 0; i < s_model_count; ++i) {
            const ModelPoly *m = &s_model_polys[i];
            if (m->local < 39)
                display_native_local(ot, (u32)slot, local_table + 4u * m->local, m->w, m->n, m->f, m->depth, m->vz);
        }
    }
    s_model_count = 0;
}

/* Five words of packed vertex coordinates: three SVECTORs for one RTPT. */
static void read_vertex_group(u32 address, u32 group[5])
{
    for (u32 k = 0; k < 5; ++k) group[k] = mem_r32(address + 4 * k);
}

/* Use the same signed 11-bit screens and paired 4-bit fractions as
 * gs_native.c. Differences fit 15 magnitude bits, so both products and
 * their difference fit s32. The GTE still sees the integer area. */
int g_model_subpixel_cull = 1;
static inline s32 model_integer_area(u32 a, u32 b, u32 c)
{
    const s32 x = (s16)a, y = (s16)(a >> 16);
    return ((s16)b - x) * ((s16)(c >> 16) - y) - ((s16)(b >> 16) - y) * ((s16)c - x);
}

static inline s32 model_area(u32 a, u32 b, u32 c, u16 fa, u16 fb, u16 fc)
{
    if (!(fa & 256)) fa = 0;
    if (!(fb & 256)) fb = 0;
    if (!(fc & 256)) fc = 0;
    const s32 x = (s16)a * 16 + (fa & 15), y = (s16)(a >> 16) * 16 + ((fa >> 4) & 15);
    const s32 bx = (s16)b * 16 + (fb & 15), by = (s16)(b >> 16) * 16 + ((fb >> 4) & 15);
    const s32 cx = (s16)c * 16 + (fc & 15), cy = (s16)(c >> 16) * 16 + ((fc >> 4) & 15);
    return (bx - x) * (cy - y) - (by - y) * (cx - x);
}

u32 model_polygon_list(u32 work, bool quad, u32 colourPath)
{
    const u32 list = mem_r32(work + 8);
    u32 packet = mem_r32(work + 4);
    const u32 orderTable = mem_r32(work + (colourPath == Stored ? 0u : K_LOCAL_ORDER_TABLE));
    const s32 count = mem_r32s(list);
    if (colourPath == Lit) gte_mtc2(6, quad ? 0x3C808080u : 0x34808080u);
    const u32 normals = colourPath == Lit ? mem_r32(work + K_NORMALS) : 0u;
    const bool native = g_native_polys && gte_fast_on;
    /* Resolve the scratch buffers once for native streams. An unusually
     * large index or a split page still uses the original memory accessor. */
    const u8 *scratch = native && !(work & 3) ? mem_ptr(work, 1008) : NULL;
    const u32 *xy = scratch ? (const u32 *)(scratch + K_SCREENS) : NULL;
    const u16 *sz = scratch ? (const u16 *)(scratch + K_DEPTHS) : NULL;
    u32 pk[12];
    /* a command word at packet offset off (4..48): the guest packet, or pk */
    void pw(u32 off, u32 v) { if (native) pk[(off - 4) >> 2] = v; else mem_w32(packet + off, v); }
    /* Lit lists never modify the light or colour matrices or background.
     * Scope reuse to this loop, including culled faces and local flushes. */
    const bool light_list = native && colourPath == Lit && count > 1;
    if (light_list) gte_light_list(1);
    const u32 stride = colourPath == Lit ? 24u : quad ? 36u : 32u;
    for (s32 i = 0; i < count; ++i) {
        const u32 polygon = list + 4 + ((u32)(i)) * stride;
        const u32 indices = mem_r32(polygon + 4);
        const u32 vertex[4] = {indices & 255u, (indices >> 8) & 255u,
            quad ? (indices >> 16) & 255u : indices >> 16, indices >> 24};
        u32 firstScreen = 0;
        u16 f[4];
        const bool fine = native && g_model_subpixel_cull && vertex[2] < 256;
        const bool direct = scratch && vertex[0] < 165 && vertex[1] < 165 &&
                            vertex[2] < 165 && (!quad || vertex[3] < 165);
        if (fine) {
            for (u32 k = 0; k < 4; ++k) f[k] = g_model_frac[vertex[k]];
            u32 screens[4];
            for (u32 k = 0; k < (quad ? 4u : 3u); ++k)
                screens[k] = direct ? xy[vertex[k]] : mem_r32(work + K_SCREENS + 4*vertex[k]);
            firstScreen = screens[0];
            const u32 b = screens[1], c = screens[2], d = quad ? screens[3] : firstScreen;
            gte_mtc2(12, d); gte_mtc2(13, b); gte_mtc2(14, c);
            /* Match the last integer NCLIP, including the second half of a strip. */
            s32 mac = model_integer_area(firstScreen, b, c);
            if (quad && mac <= 0) mac = model_integer_area(d, b, c);
            gte_mtc2(24, (u32)mac);
            g_gte_file[63] = 0;  /* projected coordinates cannot overflow MAC0 */
            if (model_area(firstScreen, b, c, f[0], f[1], f[2]) <= 0 &&
                (!quad || model_area(d, b, c, f[3], f[1], f[2]) >= 0)) continue;
        } else if (quad) {
            firstScreen = mem_r32(work + K_SCREENS + 4 * vertex[0]);
            gte_mtc2(13, mem_r32(work + K_SCREENS + 4 * vertex[1]));
            gte_mtc2(14, mem_r32(work + K_SCREENS + 4 * vertex[2]));
            gte_mtc2(12, firstScreen);
            const u32 fourthScreen = mem_r32(work + K_SCREENS + 4 * vertex[3]);
            gte_op(0x1400006);
            const s32 firstArea = ((s32)(gte_mfc2(24)));
            gte_mtc2(12, fourthScreen);
            if (firstArea <= 0) {
                gte_op(0x1400006);
                if (((s32)(gte_mfc2(24))) >= 0) continue;
            }
        } else {
            for (u32 corner = 0; corner < 3; ++corner)
                gte_mtc2(12 + corner, mem_r32(work + K_SCREENS + 4 * vertex[corner]));
            gte_op(0x1400006);
            if (((s32)(gte_mfc2(24))) <= 0) continue;
        }
        /* Keep unsigned SZ for GS depth and signed SZ for the game's
         * ordering rules. Both uses share a single gather. */
        u16 raw_z[4];
        for (u32 k = 0; k < (quad ? 4u : 3u); ++k)
            raw_z[k] = direct ? sz[vertex[k]] : mem_r16(work + K_DEPTHS + 2*vertex[k]);
        const u32 shift = mem_r32(work + 12);
        s32 depth;
        if (quad) {
            const s32 total = (s16)raw_z[0]+(s16)raw_z[1]+(s16)raw_z[2]+(s16)raw_z[3];
            depth = (total >> 2) >> (shift & 31u);
        } else {
            for (u32 corner = 0; corner < 3; ++corner)
                gte_mtc2(17 + corner, (u32)(s32)(s16)raw_z[corner]);
            gte_op(0x158002D);
            depth = ((s32)(gte_mfc2(24))) >> ((shift + 10u) & 31u);
        }
        s32 slot;
        if (colourPath == Stored) {
            if (((u32)(depth)) - 31u >= 0x77D9u) continue;
            slot = depth >> 3;
        } else {
            const s32 relativeDepth = wrap_sub(wrap_add(depth, colourPath == DepthCued ? 4 : 0), mem_r16s(work + K_CENTER_DEPTH));
            if (((u32)(relativeDepth)) + 75u >= 152u) continue;
            slot = relativeDepth >> 2;
        }
    void loadNormal(u32 normalSlot, u32 corner) {
            const u32 normal = normals + 8u * mem_r8(polygon + 8 + corner);
            gte_mtc2(2 * normalSlot, mem_r32(normal));
            gte_mtc2(2 * normalSlot + 1, mem_r32(normal + 4));
        }
        if (colourPath == Lit) {
            if (quad) {
                loadNormal(0, 0);
                gte_op(0xC8041E);
                loadNormal(2, 3);
                loadNormal(1, 2);
                pw(4, gte_mfc2(22));
                loadNormal(0, 1);
            } else {
                for (u32 corner = 0; corner < 3; ++corner) loadNormal(corner, corner);
            }
            gte_op(0xD80420);
        }
        if (!fine)
            for (u32 k = 0; k < 4; ++k) f[k] = vertex[k] < 256 ? g_model_frac[vertex[k]] : 0;
        if (!native) {
            const u32 entry = orderTable + 4u * ((u32)(slot));
            mem_w32(packet, mem_r32(entry) | (quad ? 0x0C000000u : 0x09000000u));
            ot_link(entry, packet);
            if (gte_fast_on) gte_packet_note(packet + 4, f, quad ? 4 : 3);   /* the fractions travel with the packet */
        }

        if (colourPath == Stored) {
            if (quad) {
                const u32 colour0 = mem_r32(polygon + 8), uv0 = mem_r32(polygon + 24);
                pw(8, firstScreen); pw(4, colour0); pw(12, uv0);
                const u32 colour1 = mem_r32(polygon + 12), uv1 = mem_r32(polygon + 28), colour2 = mem_r32(polygon + 16);
                pw(16, colour1); pw(20, gte_mfc2(13));
                pw(24, uv1); pw(28, colour2); pw(32, gte_mfc2(14));
                const u32 uv2 = mem_r32(polygon + 32), colour3 = mem_r32(polygon + 20);
                pw(36, uv2); pw(40, colour3);
                pw(44, gte_mfc2(12)); pw(48, uv2 >> 16);
            } else {
                const u32 colour0 = mem_r32(polygon + 8), uv0 = mem_r32(polygon + 20), colour1 = mem_r32(polygon + 12);
                pw(4, colour0); pw(8, gte_mfc2(12));
                pw(12, uv0); pw(16, colour1);
                const u32 uv1 = mem_r32(polygon + 24), colour2 = mem_r32(polygon + 16), uv2 = mem_r32(polygon + 28);
                pw(20, gte_mfc2(13)); pw(24, uv1); pw(28, colour2);
                pw(32, gte_mfc2(14)); pw(36, uv2);
            }
        } else if (colourPath == DepthCued) {
            pw(8, quad ? firstScreen : gte_mfc2(12));
            pw(20, gte_mfc2(13)); pw(32, gte_mfc2(14));
            if (quad) {
                pw(44, gte_mfc2(12));
                gte_mtc2(6, mem_r32(polygon + 8));
                gte_op(0x780010);
                pw(12, mem_r32(polygon + 24));
                pw(24, mem_r32(polygon + 28));
                pw(4, gte_mfc2(22));
                for (u32 corner = 0; corner < 3; ++corner) gte_mtc2(20 + corner, mem_r32(polygon + 12 + 4 * corner));
                gte_op(0xF8002A);
                const u32 uv = mem_r32(polygon + 32);
                pw(36, uv); pw(48, uv >> 16);
                for (u32 corner = 0; corner < 3; ++corner) pw(16 + 12 * corner, gte_mfc2(20 + corner));
            } else {
                const u32 colour = mem_r32(polygon + 8);
                gte_mtc2(6, colour); gte_mtc2(20, colour);
                gte_mtc2(21, mem_r32(polygon + 12)); gte_mtc2(22, mem_r32(polygon + 16));
                gte_op(0xF8002A);
                for (u32 corner = 0; corner < 3; ++corner) pw(12 + 12 * corner, mem_r32(polygon + 20 + 4 * corner));
                for (u32 corner = 0; corner < 3; ++corner) pw(4 + 12 * corner, gte_mfc2(20 + corner));
            }
        } else {
            if (quad) {
                const u32 uv0 = mem_r32(polygon + 12);
                pw(8, firstScreen); pw(12, uv0);
                const u32 uv2 = mem_r32(polygon + 20), uv1 = mem_r32(polygon + 16);
                pw(36, uv2); pw(24, uv1); pw(48, uv2 >> 16);
                pw(20, gte_mfc2(13)); pw(32, gte_mfc2(14)); pw(44, gte_mfc2(12));
                for (u32 corner = 0; corner < 3; ++corner) pw(16 + 12 * corner, gte_mfc2(20 + corner));
            } else {
                const u32 uv[3] = {mem_r32(polygon + 12), mem_r32(polygon + 16), mem_r32(polygon + 20)};
                for (u32 corner = 0; corner < 3; ++corner) pw(12 + 12 * corner, uv[corner]);
                for (u32 corner = 0; corner < 3; ++corner) pw(8 + 12 * corner, gte_mfc2(12 + corner));
                for (u32 corner = 0; corner < 3; ++corner) pw(4 + 12 * corner, gte_mfc2(20 + corner));
            }
        }
        if (native) {
            const u32 n = quad ? 12u : 9u;
            /* each vertex's depth in the world's units (the terrain's: the
             * GTE's SZ). A model's depths are kept scaled up by its depth
             * shift (work + 12, the same one its table entry is found with:
             * planes far out are drawn at a finer scale), so they come down
             * by it here; unscaled, a plane's Z was 2^shift times too far
             * and the terrain and clouds behind it showed through. SZ is
             * unsigned: 32768 and beyond are not near. */
            u16 vz[4] = { 0, 0, 0, 0 };
            s32 deepest = 0;
            const u32 zshift = shift & 31u;
            for (u32 k = 0; k < (quad ? 4u : 3u); ++k) {
                const u32 raw = raw_z[k];
                s32 z = (s32)(raw >> zshift);
                if (raw && !z) z = 1;            /* (a depth, however near: 0 reads as no depth) */
                vz[k] = (u16)z;
                if (z > deepest) deepest = z;
            }
            if (colourPath == Stored) display_native_poly(orderTable, (u32)slot, pk, n, f, deepest, 0, vz, 0);
            else if (s_model_count < MODEL_POLYS_MAX) {
                ModelPoly *m = &s_model_polys[s_model_count++];
                for (u32 k = 0; k < n; ++k) m->w[k] = pk[k];
                for (u32 k = 0; k < 4; ++k) { m->f[k] = f[k]; m->vz[k] = vz[k]; }
                m->depth = deepest; m->n = (u8)n;
                m->local = (u8)(19 + slot);          /* (the local table's centre is entry 19) */
            }
            continue;
        }
        packet += quad ? 52u : 40u;
    }
    if (light_list) gte_light_list(0);
    mem_w32(work + 4, packet);
    return count > 0 ? 0u : list;
}

/* 80062D68 */
u32 model_stored_triangles(u32 work)
{
    
    return model_polygon_list(work, false, Stored);
}

/* 80062EC8 */
u32 model_stored_quads(u32 work)
{
    
    return model_polygon_list(work, true, Stored);
}

/* 8006305C */
u32 model_fog_triangles(u32 work)
{
    
    return model_polygon_list(work, false, DepthCued);
}

/* 800631F8 */
u32 model_fog_quads(u32 work)
{
    
    GUEST_FRAME(frame, 8);
    return model_polygon_list(work, true, DepthCued);
}

/* 800633D8 */
u32 model_lit_triangles(u32 work)
{
    
    return model_polygon_list(work, false, Lit);
}

/* 8006358C */
u32 model_lit_quads(u32 work)
{
    
    GUEST_FRAME(frame, 8);
    return model_polygon_list(work, true, Lit);
}

/* 800626E0 */
u32 terrain_models(u32 entries, u32 work)
{
    
    GUEST_FRAME(frame, 0x20);
    for (u32 channel = 21; channel <= 23; ++channel) gte_ctc2(channel, 2096);
    u32 result = entries;
    for (u32 entry = entries; mem_r32(entry + 16); entry += 20) {
        const u32 model = mem_r32(entry + 16);
        g_tv_tile = tv_object((entry - entries) / 20);   /* TERRAIN VARIETY: the object's tint (terrain_variety.c) */
        for (u32 axis = 0; axis < 2; ++axis) gte_ctc2(5 + axis, (u32)mem_r16s(entry + 8 + 2 * axis));
        gte_ctc2(7, mem_r32(entry + 12));
        terrain_project_vertices(mem_r32(model + 4), work);
        mem_w32(work + 560, mem_r32(model + 4) + 4);
        mem_w32(work + 8, mem_r32(model + 16));
        terrain_gouraud_polygons(work);
        mem_w32(work + 8, mem_r32(model + 12));
        result = terrain_flat_polygons(work);
    }
    g_tv_tile = 0;
    return result;
}

void terrain_project_vertices(u32 vertices, u32 work)
{
    s32 remaining = mem_r32s(vertices);
    if (gte_fast_on) {   /* native: the whole stream on VU0, straight from and to memory */
        const s32 groups = (remaining > 0 ? remaining + 2 : 3) / 3;
        u32 *src = (u32 *)mem_ptr(vertices + 4, 20u * (u32)groups);
        u32 *dst = (u32 *)mem_ptr(work + 32, 48u * (u32)groups);
        if (src && dst && groups <= 85) {
            gte_project_stream_fast(src, remaining, dst, g_proj_frac, 256);
            return;
        }
    }
    u32 source = vertices + 4, projected = work + 32;
    u32 group[5];
    read_vertex_group(source, group);
    u32 slot = 0;
    do {
        u32 out[7];
        if (gte_fast_on && slot + 3 <= 256) {   /* native: VU0, with sub-pixel fractions */
            gte_rtpt_group_fast(group, out, &g_proj_frac[slot]);
        } else {
            gte_rtpt_group(group, out);          /* (MTC2 x6, RTPT, MFC2 x9 in one call) */
            if (slot + 3 <= 256) g_proj_frac[slot] = g_proj_frac[slot + 1] = g_proj_frac[slot + 2] = 0;
        }
        slot += 3;
        source += 20;
        read_vertex_group(source, group);   /* the next three vertices, read ahead as the original does */
        for (u32 corner = 0; corner < 3; ++corner) {
            mem_w32(projected + 16 * corner, out[corner]);
            mem_w32(projected + 16 * corner + 4, out[3 + corner]);
            mem_w32(projected + 16 * corner + 8, out[6]);
        }
        projected += 48; remaining = wrap_sub(remaining, 3);
    } while (remaining > 0);
}
