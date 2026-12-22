/*
 * ports/exe_c/model_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/model_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

void model_draw_callback(u32 callback, u32 work)
{
    if (callback == 0x8008D4E8u) projected_glow(work);
    else call_by_address(callback, "model draw callback (exe_e)", work, 0, 0, 0);
}

int g_model_stream = 1;

static int model_count(u32 stream)
{
    const s32 count = mem_r32s(stream);
    return count > 0 && count <= (676 - 16) / 4 ? count : 0;
}

static inline int model_fits(u32 stream) { return model_count(stream) != 0; }

static void project_checked(u32 stream, u32 work, bool prefetch, s32 remaining)
{
    u32 source = stream + 4, screens = work + 16, depths = work + 676;
    /* The scratch area has room for 165 screens before the first depth.
     * Only batch independent ranges. The old loop handles aliases, guest
     * I/O, unaligned data and unusual counts with its original read order. */
    if (gte_fast_on && g_model_stream && remaining > 0 && remaining <= 165 && !((work | source) & 3)) {
        const u32 groups = ((u32)remaining + 2) / 3;
        const u8 *src = mem_ptr(source, 20 * groups);
        u8 *dst = mem_ptr(screens, 660 + 6 * groups);
        if (src && dst && ((uintptr_t)src + 20 * groups <= (uintptr_t)dst ||
                           (uintptr_t)dst + 660 + 6 * groups <= (uintptr_t)src)) {
            gte_project_model_fast((const uint32_t *)src, groups, (uint32_t *)dst, (u16 *)(dst + 660), g_model_frac);
            return;
        }
    }
    u32 vertex = 0;
    u32 group[5];
    /* five words of packed coordinates: three SVECTORs for one RTPT */
    void read_group(u32 address) { for (u32 k = 0; k < 5; ++k) group[k] = mem_r32(address + 4 * k); }
    read_group(source);
    if (gte_fast_on) {   /* native: VU0, keeping each vertex's sub-pixel fraction */
        do {
            u32 out[7];
            if (vertex + 3 <= 256) gte_rtpt_group_fast(group, out, &g_model_frac[vertex]);
            else gte_rtpt_group(group, out);
            source += 20;
            remaining = wrap_sub(remaining, 3);
            if (remaining > 0) read_group(source);
            for (u32 corner = 0; corner < 3; ++corner) mem_w32(screens + 4 * corner, out[corner]);
            for (u32 corner = 0; corner < 3; ++corner) mem_w16(depths + 2 * corner, out[3 + corner]);
            screens += 12; depths += 6; vertex += 3;
        } while (remaining > 0);
        return;
    }
    do {
        gte_mtc2(0, group[0]); gte_mtc2(2, group[1]); gte_mtc2(4, group[2]);
        if (prefetch) {
            gte_mtc2(1, group[3]); gte_mtc2(3, group[3] >> 16); gte_mtc2(5, group[4]);
        } else {
            gte_mtc2(5, group[4]); gte_mtc2(1, group[3]);
            gte_mtc2(3, ((u32)(((s32)(group[3])) >> 16)));
        }
        gte_op(0x280030);
        source += 20;
        remaining = wrap_sub(remaining, 3);
        if (prefetch && remaining > 0) read_group(source);
        for (u32 corner = 0; corner < 3; ++corner) mem_w32(screens + 4 * corner, gte_mfc2(12 + corner));
        for (u32 corner = 0; corner < 3; ++corner) mem_w16(depths + 2 * corner, gte_mfc2(17 + corner));
        
        screens += 12; depths += 6; vertex += 3;
        if (!prefetch && remaining > 0) read_group(source);
    } while (remaining > 0);
}

void model_project_vertices(u32 stream, u32 work, bool prefetch)
{
    const int count = model_count(stream);
    if (count) project_checked(stream, work, prefetch, count);
}

/* 80062BD4 */
u32 draw_submeshes(u32 entries, u32 work)
{
    
    GUEST_FRAME(frame, 0x20);
    for (u32 entry = entries;; entry += 56) {
        const u32 part = mem_r32(entry + 8);
        if (((s32)(part)) < 0) return part;
        mem_w32(work + 12, part);
        for (u32 control = 0; control < 8; ++control) gte_ctc2(control, mem_r32(entry + 20 + 4 * control));
        const u32 callback = mem_r32(entry + 52);
        if (callback) model_draw_callback(callback, work);
        const u32 stream = mem_r32(entry + 12);
        const int count = model_count(stream);
        if (!count) continue;
        project_checked(stream, work, true, count);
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
        const int listed = display_table_open(localTable);   /* (gpu/draw_list.c) */
        if (!listed) gpu_clear_otag_r(localTable, 39);
        const u32 depth = mem_r32(entry + 84);
        mem_w16(work + 1014, depth);
        if (depth - 31u < 0x77D9u) {
            const u32 worldEntry = mem_r32(work) + 4 * (depth >> 3);
            if (!listed) ot_link_chain(worldEntry, localTable + 152, localTable);
            else display_table_link(worldEntry, localTable);
        }
        mem_w32(work + 1016, localTable + 76);
        mem_w32(work + 12, mem_r32(entry));
        for (u32 control = 0; control < 8; ++control) gte_ctc2(control, mem_r32(entry + 88 + 4 * control));
        for (u32 control = 0; control < 5; ++control) gte_ctc2(8 + control, mem_r32(entry + 120 + 4 * control));
        const u32 state = mem_r32(entry + 152);
        mem_w32(work + 1020, state);
        if (state) {
            const u32 callback = mem_r32(entry + 156);
            if (callback) model_draw_callback(callback, work);
        }
        g_model_depth = true;
        for (u32 part = 0; part < 5; ++part) {
            const u32 model = mem_r32(entry + 24 + 4 * part);
            const u32 stream = mem_r32(entry + 4 + 4 * part);
            const int count = model_count(stream);
            if (!count) continue;
            project_checked(stream, work, false, count);
            if (part) {
                mem_w32(work + 1008, mem_r32(model + 16));
                mem_w32(work + 8, mem_r32(model + 20)); model_lit_triangles(work);
                mem_w32(work + 8, mem_r32(model + 24)); model_lit_quads(work);
            } else {
                for (u32 colour = 0; colour < 3; ++colour)
                    gte_ctc2(21 + colour, ((u32)(((s32)(gte_cfc2(13 + colour))) >> 2)));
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
                gte_mtc2(8, ((u32)(fog)));
                g_model_fx = true;
                mem_w32(work + 8, mem_r32(model + 20)); model_fog_triangles(work);
                mem_w32(work + 8, mem_r32(model + 24)); model_fog_quads(work);
                g_model_fx = false;
            }
        }
        g_model_depth = false;
        model_native_flush(mem_r32(work), (s32)(depth >> 3), depth - 31u < 0x77D9u, localTable);
    }
}
