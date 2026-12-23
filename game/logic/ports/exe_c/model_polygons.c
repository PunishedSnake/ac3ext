/*
 * ports/exe_c/model_polygons.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/model_polygons.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "model_polygons.h"
#include "logic/terrain_variety.h"
extern int g_tv_tile;   /* (terrain_tiles.c) */

/* ---- model polygons ----
 * Made by model_native.c and handed to the renderer with each vertex's
 * sub-pixel fraction and depth (display_native_poly). Stored
 * models (ground objects) go straight into their world ordering-table
 * entry; aircraft are sorted into a 39-entry table of their own linked at
 * their centre's entry, so their polygons are kept here until the model is
 * done and then handed over in the order the game's table would draw them. */
#define MODEL_POLYS_MAX 2048
static ModelPoly s_model_polys[MODEL_POLYS_MAX];
static u32 s_model_count;
ModelPoly *model_poly_next(void) { return s_model_count < MODEL_POLYS_MAX ? &s_model_polys[s_model_count++] : NULL; }

/* The aircraft model's polygons (local entries 0..38 of its own table at
 * local_table, linked into world entry `slot` of `ot`): each drawn when the
 * walk reaches its local entry, between what else is there (the
 * heat haze behind the engines copies the screen as it was then; with all
 * of the model drawn at the world entry, the copy had the flames and the
 * nozzles in it). Within an entry the newest first, as the game's. */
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
    model_lights_forget();
}

/* Five words of packed vertex coordinates: three SVECTORs for one RTPT. */
static void read_vertex_group(u32 address, u32 group[5])
{
    for (u32 k = 0; k < 5; ++k) group[k] = mem_r32(address + 4 * k);
}

u32 model_polygon_list(u32 work, bool quad, u32 colourPath)
{
    const u32 list = mem_r32(work + 8);
    model_native_list(work, quad, colourPath);   /* (model_native.c) */
    return mem_r32s(list) > 0 ? 0u : list;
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
