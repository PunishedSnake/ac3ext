/*
 * ports/exe_c/model_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/model_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

s32 g_model_haze;       /* how far the hull's own colours fade (model_native.c) */

void model_draw_callback(u32 callback, u32 work)
{
    if (callback == 0x8008D4E8u) projected_glow(work);
    else call_by_address(callback, "model draw callback (exe_e)", work, 0, 0, 0);
}

static int model_count(u32 stream)
{
    const s32 count = mem_r32s(stream);
    return count > 0 && count <= 165 ? count : 0;     /* (the work area has room for 165) */
}

/* a part's vertices to the work area: their places, their depths; their
 * fractions beside it */
static void project_part(u32 stream, u32 work, int count)
{
    const u32 *const src = (const u32 *)mem_ptr(stream + 4, 20u * (((u32)count + 2) / 3));
    u8 *const dst = mem_ptr(work + 16, 660 + 2 * 165);
    if (src && dst) points_project(src, (u32)count, (u32 *)(void *)dst, (u16 *)(void *)(dst + 660), g_model_frac);
}

/* 80062BD4 */
u32 draw_submeshes(u32 entries, u32 work)
{
    
    GUEST_FRAME(frame, 0x20);
    for (u32 entry = entries;; entry += 56) {
        const u32 part = mem_r32(entry + 8);
        if (((s32)(part)) < 0) return part;
        mem_w32(work + 12, part);
        geom_view_at(entry + 20);
        const u32 callback = mem_r32(entry + 52);
        if (callback) model_draw_callback(callback, work);
        const u32 stream = mem_r32(entry + 12);
        const int count = model_count(stream);
        if (!count) continue;
        project_part(stream, work, count);
        mem_w32(work + 8, mem_r32(mem_r32(entry + 16) + 20)); model_stored_triangles(work);
        mem_w32(work + 8, mem_r32(mem_r32(entry + 16) + 24)); model_stored_quads(work);
    }
}

/* 800637B0 */
u32 draw_aircraft_models(u32 entries, u32 work)
{
    
    GUEST_FRAME(frame, 0x38);
    for (u32 entry = entries;; entry += 160) {
        const u32 scale = mem_r32(entry);
        if (((s32)(scale)) < 0) return scale;
        const u32 localTable = mem_r32(work + 4);
        mem_w32(work + 4, localTable + 156);
        draw_table_open(localTable, 39);
        const u32 depth = mem_r32(entry + 84);
        mem_w16(work + 1014, depth);
        if (depth - 31u < 0x77D9u) {
            display_link_table(mem_r32(work) + 4 * (depth >> 3), localTable);
        }
        mem_w32(work + 1016, localTable + 76);
        mem_w32(work + 12, mem_r32(entry));
        geom_view_at(entry + 88);
        matrix_at(geom.light, entry + 120);
        const u32 state = mem_r32(entry + 152);
        mem_w32(work + 1020, state);
        if (state) {
            const u32 callback = mem_r32(entry + 156);
            if (callback) model_draw_callback(callback, work);
        }
        for (u32 part = 0; part < 5; ++part) {
            const u32 model = mem_r32(entry + 24 + 4 * part);
            const u32 stream = mem_r32(entry + 4 + 4 * part);
            const int count = model_count(stream);
            if (!count) continue;
            project_part(stream, work, count);
            if (part) {
                mem_w32(work + 1008, mem_r32(model + 16));
                mem_w32(work + 8, mem_r32(model + 20)); model_lit_triangles(work);
                mem_w32(work + 8, mem_r32(model + 24)); model_lit_quads(work);
            } else {
                geom_far(geom.back[0] >> 2, geom.back[1] >> 2, geom.back[2] >> 2);
                s32 fog = 3584;
                const u32 thrustState = mem_r32(work + 1020);
                if (thrustState) {
                    const s32 thrust = mem_r16s(thrustState + 6);
                    if (thrust < 2048) fog = 4096 - (thrust >> 2);
                    else {
                        const s32 extra = thrust - 2048;
                        fog = 3584 - (2 * extra - (extra >> 2));
                    }
                    if (mem_r16(work + 1012) & 1u) fog += 8 + (fog >> 5);
                }
                g_model_haze = (s16)fog;
                mem_w32(work + 8, mem_r32(model + 20)); model_fog_triangles(work);
                mem_w32(work + 8, mem_r32(model + 24)); model_fog_quads(work);
            }
        }
        model_native_flush(mem_r32(work), (s32)(depth >> 3), depth - 31u < 0x77D9u, localTable);
    }
}
