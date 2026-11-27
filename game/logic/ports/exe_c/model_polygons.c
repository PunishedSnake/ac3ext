/*
 * ports/exe_c/model_polygons.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/model_polygons.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCREENS (16)

#define K_DEPTHS (676)

#define K_NORMALS (1008)

#define K_CENTER_DEPTH (1014)

#define K_LOCAL_ORDER_TABLE (1016)

enum ColourPath { Stored, DepthCued, Lit };

static void gte_matrix(const Gte* gte, u32 first, double out[3][3] )
{
    s16 e[9];
    for (u32 i = 0; i < 4; ++i) {
        const u32 w = gte_cfc2(first + i);
        e[2 * i] = ((s16)(w & 0xFFFFu));
        e[2 * i + 1] = ((s16)(w >> 16));
    }
    e[8] = ((s16)(gte_cfc2(first + 4) & 0xFFFFu));
    for (u32 i = 0; i < 9; ++i) out[i / 3][i % 3] = e[i] / 4096.0;
}

u32 model_polygon_list(u32 work, bool quad, u32 colourPath)
{
    const u32 list = mem_r32(work + 8);
    u32 packet = mem_r32(work + 4);
    const u32 orderTable = mem_r32(work + (colourPath == Stored ? 0u : K_LOCAL_ORDER_TABLE));
    const u32 normals = colourPath == Lit ? mem_r32(work + K_NORMALS) : 0u;
    const s32 count = mem_r32s(list);
    if (colourPath == Lit) gte_mtc2(6, quad ? 0x3C808080u : 0x34808080u);
    const u32 stride = colourPath == Lit ? 24u : quad ? 36u : 32u;
    int light = -1;
    double rotation[3][3] = {};
    if (colourPath == Lit && g_model_exact_on) {
        double rt[3][3], llm[3][3], lcm[3][3];
        gte_matrix(&(g_gte), 0, rt);
        gte_matrix(&(g_gte), 8, llm);
        gte_matrix(&(g_gte), 16, lcm);
        double scale = 0;
        for (u32 c = 0; c < 3; ++c) scale += sqrt(rt[0][c] * rt[0][c] + rt[1][c] * rt[1][c] + rt[2][c] * rt[2][c]);
        scale /= 3;
        if (scale > 1e-6) {
            PreciseCache::Light l{};
            for (u32 r = 0; r < 3; ++r)
                for (u32 c = 0; c < 3; ++c) rotation[r][c] = rt[r][c] / scale;
            for (u32 k = 0; k < 3; ++k)
                for (u32 r = 0; r < 3; ++r) {
                    double d = 0;
                    for (u32 j = 0; j < 3; ++j) d += llm[k][j] * rotation[r][j];
                    l.dir[k][r] = ((float)(d));
                }
            const u32 world = mem_r32(G_WORLD);
            for (u32 r = 0; r < 3; ++r) {
                for (u32 k = 0; k < 3; ++k) l.colour[r][k] = ((float)(2.0 * lcm[r][k]));
                l.back[r] = ((float)(((s32)(gte_cfc2(13 + r))) / 2048.0));
                const double base = 2.0 * mem_r16s(world + 140 + 2 * (3 * r + 2)) / 4096.0;
                l.colour[r][2] = ((float)(base + 0.5 * (l.colour[r][2] - base)));
            }
            double up[3], upLength = 0;
            for (u32 r = 0; r < 3; ++r) {
                up[r] = -mem_r16s(world + 76 + 2 * (3 * r + 1)) / 4096.0;
                upLength += up[r] * up[r];
            }
            upLength = upLength > 0 ? 1.0 / sqrt(upLength) : 0.0;
            const u32 haze = mem_r32(world + 580);
            for (u32 r = 0; r < 3; ++r) {
                l.up[r] = ((float)(up[r] * upLength));
                l.horizon[r] = haze ? ((float)(mem_r8(haze + 8 + r) / 255.0)) : 0.0f;
            }
            light = g_gte_precise->add_light(l);
            for (u32 k = 0; k < 3; ++k)
                for (u32 r = 0; r < 3; ++r) l.dir[k][r] = -l.dir[k][r];
            if (light >= 0 && g_gte_precise->add_light(l) < 0) light = -1;
        }
    }
    for (s32 i = 0; i < count; ++i) {
        const u32 polygon = list + 4 + ((u32)(i)) * stride;
        const u32 indices = mem_r32(polygon + 4);
        const u32 vertex[4] = {indices & 255u, (indices >> 8) & 255u,
            quad ? (indices >> 16) & 255u : indices >> 16, indices >> 24};
        int exactFacing = -1;
        if (g_model_exact_on && vertex[0] < 256 && vertex[1] < 256 && vertex[2] < 256 && (!quad || vertex[3] < 256) &&
            g_model_exact[vertex[0]].ok && g_model_exact[vertex[1]].ok && g_model_exact[vertex[2]].ok &&
            (!quad || g_model_exact[vertex[3]].ok)) {
    double nclip(u32 a, u32 b, u32 c) {
                const Gte::Exact &p = g_model_exact[a], &q = g_model_exact[b], &r = g_model_exact[c];
                return ((double)(p.sx)) * (q.sy - r.sy) + ((double)(q.sx)) * (r.sy - p.sy) +
                       ((double)(r.sx)) * (p.sy - q.sy);
            }
            const bool facing = nclip(vertex[0], vertex[1], vertex[2]) > 0.0 ||
                                (quad && nclip(vertex[3], vertex[1], vertex[2]) < 0.0);
            exactFacing = facing ? 1 : 0;
        }
        u32 firstScreen = 0;
        if (quad) {
            firstScreen = mem_r32(work + K_SCREENS + 4 * vertex[0]);
            gte_mtc2(13, mem_r32(work + K_SCREENS + 4 * vertex[1]));
            gte_mtc2(14, mem_r32(work + K_SCREENS + 4 * vertex[2]));
            gte_mtc2(12, firstScreen);
            const u32 fourthScreen = mem_r32(work + K_SCREENS + 4 * vertex[3]);
            gte_op(0x1400006);
            const s32 firstArea = ((s32)(gte_mfc2(24)));
            gte_mtc2(12, fourthScreen);
            if (exactFacing != 1 && firstArea <= 0) {
                gte_op(0x1400006);
                if (((s32)(gte_mfc2(24))) >= 0) continue;
            }
        } else {
            for (u32 corner = 0; corner < 3; ++corner)
                gte_mtc2(12 + corner, mem_r32(work + K_SCREENS + 4 * vertex[corner]));
            gte_op(0x1400006);
            if (exactFacing != 1 && ((s32)(gte_mfc2(24))) <= 0) continue;
        }
        s32 depth;
        if (quad) {
            s32 total = 0;
            for (u32 corner = 0; corner < 4; ++corner) total += mem_r16s(work + K_DEPTHS + 2 * vertex[corner]);
            depth = (total >> 2) >> (mem_r32(work + 12) & 31u);
        } else {
            for (u32 corner = 0; corner < 3; ++corner)
                gte_mtc2(17 + corner, ((u32)(mem_r16s(work + K_DEPTHS + 2 * vertex[corner]))));
            gte_op(0x158002D);
            depth = ((s32)(gte_mfc2(24))) >> ((mem_r32(work + 12) + 10u) & 31u);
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
                mem_w32(packet + 4, gte_mfc2(22));
                loadNormal(0, 1);
            } else {
                for (u32 corner = 0; corner < 3; ++corner) loadNormal(corner, corner);
            }
            gte_op(0xD80420);
        }
        const u32 entry = orderTable + 4u * ((u32)(slot));
        mem_w32(packet, mem_r32(entry) | (quad ? 0x0C000000u : 0x09000000u));
        mem_w32(entry, packet & 0xFFFFFFu);

        if (colourPath == Stored) {
            if (quad) {
                const u32 colour0 = mem_r32(polygon + 8), uv0 = mem_r32(polygon + 24);
                mem_w32(packet + 8, firstScreen); mem_w32(packet + 4, colour0); mem_w32(packet + 12, uv0);
                const u32 colour1 = mem_r32(polygon + 12), uv1 = mem_r32(polygon + 28), colour2 = mem_r32(polygon + 16);
                mem_w32(packet + 16, colour1); mem_w32(packet + 20, gte_mfc2(13));
                mem_w32(packet + 24, uv1); mem_w32(packet + 28, colour2); mem_w32(packet + 32, gte_mfc2(14));
                const u32 uv2 = mem_r32(polygon + 32), colour3 = mem_r32(polygon + 20);
                mem_w32(packet + 36, uv2); mem_w32(packet + 40, colour3);
                mem_w32(packet + 44, gte_mfc2(12)); mem_w32(packet + 48, uv2 >> 16);
            } else {
                const u32 colour0 = mem_r32(polygon + 8), uv0 = mem_r32(polygon + 20), colour1 = mem_r32(polygon + 12);
                mem_w32(packet + 4, colour0); mem_w32(packet + 8, gte_mfc2(12));
                mem_w32(packet + 12, uv0); mem_w32(packet + 16, colour1);
                const u32 uv1 = mem_r32(polygon + 24), colour2 = mem_r32(polygon + 16), uv2 = mem_r32(polygon + 28);
                mem_w32(packet + 20, gte_mfc2(13)); mem_w32(packet + 24, uv1); mem_w32(packet + 28, colour2);
                mem_w32(packet + 32, gte_mfc2(14)); mem_w32(packet + 36, uv2);
            }
        } else if (colourPath == DepthCued) {
            mem_w32(packet + 8, quad ? firstScreen : gte_mfc2(12));
            mem_w32(packet + 20, gte_mfc2(13)); mem_w32(packet + 32, gte_mfc2(14));
            if (quad) {
                mem_w32(packet + 44, gte_mfc2(12));
                gte_mtc2(6, mem_r32(polygon + 8));
                gte_op(0x780010);
                mem_w32(packet + 12, mem_r32(polygon + 24));
                mem_w32(packet + 24, mem_r32(polygon + 28));
                mem_w32(packet + 4, gte_mfc2(22));
                for (u32 corner = 0; corner < 3; ++corner) gte_mtc2(20 + corner, mem_r32(polygon + 12 + 4 * corner));
                gte_op(0xF8002A);
                const u32 uv = mem_r32(polygon + 32);
                mem_w32(packet + 36, uv); mem_w32(packet + 48, uv >> 16);
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 16 + 12 * corner, gte_mfc2(20 + corner));
            } else {
                const u32 colour = mem_r32(polygon + 8);
                gte_mtc2(6, colour); gte_mtc2(20, colour);
                gte_mtc2(21, mem_r32(polygon + 12)); gte_mtc2(22, mem_r32(polygon + 16));
                gte_op(0xF8002A);
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 12 + 12 * corner, mem_r32(polygon + 20 + 4 * corner));
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 4 + 12 * corner, gte_mfc2(20 + corner));
            }
        } else {
            if (quad) {
                const u32 uv0 = mem_r32(polygon + 12);
                mem_w32(packet + 8, firstScreen); mem_w32(packet + 12, uv0);
                const u32 uv2 = mem_r32(polygon + 20), uv1 = mem_r32(polygon + 16);
                mem_w32(packet + 36, uv2); mem_w32(packet + 24, uv1); mem_w32(packet + 48, uv2 >> 16);
                mem_w32(packet + 20, gte_mfc2(13)); mem_w32(packet + 32, gte_mfc2(14)); mem_w32(packet + 44, gte_mfc2(12));
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 16 + 12 * corner, gte_mfc2(20 + corner));
            } else {
                const u32 uv[3] = {mem_r32(polygon + 12), mem_r32(polygon + 16), mem_r32(polygon + 20)};
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 12 + 12 * corner, uv[corner]);
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 8 + 12 * corner, gte_mfc2(12 + corner));
                for (u32 corner = 0; corner < 3; ++corner) mem_w32(packet + 4 + 12 * corner, gte_mfc2(20 + corner));
            }
        }
        if (exactFacing >= 0) {
            PreciseCache::Packet kept;
            for (u32 corner = 0; corner < (quad ? 4u : 3u); ++corner) {
                const Gte::Exact& e = g_model_exact[vertex[corner]];
                kept.v[corner] = PreciseVertex{e.sx, e.sy, e.vx, e.vy, e.vz};
            }
            kept.ok = quad ? 15 : 7;
            kept.fx = ((u8)((g_model_fx ? 1 : 0) | (g_model_depth ? 8 : 0)));
            kept.depth_shift = ((u8)(mem_r32(work + 12) & 31u));
            if (light >= 0) {
                PreciseCache::Lit lit;
                double sum[3] = {};
                for (u32 corner = 0; corner < (quad ? 4u : 3u); ++corner) {
                    const u32 normal = normals + 8u * mem_r8(polygon + 8 + corner);
                    const double n[3] = {((double)(mem_r16s(normal))), ((double)(mem_r16s(normal + 2))),
                        ((double)(mem_r16s(normal + 4)))};
                    double v[3], len = 0;
                    for (u32 r = 0; r < 3; ++r) {
                        v[r] = rotation[r][0] * n[0] + rotation[r][1] * n[1] + rotation[r][2] * n[2];
                        len += v[r] * v[r];
                    }
                    len = len > 0 ? 1.0 / sqrt(len) : 0.0;
                    for (u32 r = 0; r < 3; ++r) {
                        lit.n[corner][r] = ((float)(v[r] * len));
                        sum[r] += v[r] * len;
                    }
                }
                const PreciseVertex &p0 = kept.v[0], &p1 = kept.v[1], &p2 = kept.v[2];
                const double e1[3] = {p1.vx - p0.vx, p1.vy - p0.vy, p1.vz - p0.vz};
                const double e2[3] = {p2.vx - p0.vx, p2.vy - p0.vy, p2.vz - p0.vz};
                double face[3] = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0]};
                if (face[0] * p0.vx + face[1] * p0.vy + face[2] * p0.vz > 0)
                    for (size_t _i1 = 0; _i1 < AC3_COUNT(face); ++_i1) { double *f = &(face)[_i1]; f = -f; }
                const bool inward = sum[0] * face[0] + sum[1] * face[1] + sum[2] * face[2] < 0;
                lit.light = ((u16)(light + (inward ? 1 : 0)));
                if (inward)
                    for (size_t _i2 = 0; _i2 < AC3_COUNT(lit.n); ++_i2) { __auto_type n = (lit.n)[_i2]; for (size_t _i3 = 0; _i3 < AC3_COUNT(n); ++_i3) { float *c = &(n)[_i3]; c = -c; } }
                g_gte_precise->record_packet(packet, kept, &lit);
            } else {
                g_gte_precise->record_packet(packet, kept);
            }
        }
        packet += quad ? 52u : 40u;
    }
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
    for (size_t _i4 = 0; _i4 < AC3_COUNT(g_terrain_delta); ++_i4) { double *d = &(g_terrain_delta)[_i4]; d = 0.0; }
    u32 result = entries;
    for (u32 entry = entries; mem_r32(entry + 16); entry += 20) {
        const u32 model = mem_r32(entry + 16);
        for (u32 axis = 0; axis < 3; ++axis) gte_ctc2(5 + axis, ((u32)(mem_r16s(entry + 8 + 2 * axis))));
        terrain_project_vertices(mem_r32(model + 4), work);
        mem_w32(work + 560, mem_r32(model + 4) + 4);
        mem_w32(work + 8, mem_r32(model + 16));
        terrain_gouraud_polygons(work);
        mem_w32(work + 8, mem_r32(model + 12));
        result = terrain_flat_polygons(work);
    }
    return result;
}

void terrain_project_vertices(u32 vertices, u32 work)
{
    s32 remaining = mem_r32s(vertices);
    u32 source = vertices + 4, projected = work + 32;
    g_terrain_exact_on = g_gte_precise && NULL;
    u32 index = 0;
    std::array<u32, 5> readGroup(u32 address) {
        return  AC3_TODO(std::array) <u32, 5>{mem_r32(address), mem_r32(address + 4), mem_r32(address + 8),
            mem_r32(address + 12), mem_r32(address + 16)};
    }
    __auto_type group = readGroup(source);
    do {
        gte_mtc2(0, group[0]); gte_mtc2(2, group[1]); gte_mtc2(4, group[2]);
        gte_mtc2(1, group[3]); gte_mtc2(3, group[3] >> 16); gte_mtc2(5, group[4]);
        gte_op(0x280030);
        source += 20;
        group = readGroup(source);
        for (u32 corner = 0; corner < 3; ++corner) {
            mem_w32(projected + 16 * corner, gte_mfc2(12 + corner));
            mem_w32(projected + 16 * corner + 4, gte_mfc2(17 + corner));
            mem_w32(projected + 16 * corner + 8, gte_mfc2(8));
        }
        if (g_terrain_exact_on)
            for (u32 corner = 0; corner < 3; ++corner)
                if (index + corner < 64) g_terrain_exact[index + corner] = terrain_exact(&(g_gte_exact_fifo[corner]));
        index += 3;
        projected += 48; remaining = wrap_sub(remaining, 3);
    } while (remaining > 0);
}
