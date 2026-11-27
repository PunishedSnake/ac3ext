/*
 * ports/exe_a/far_terrain.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/far_terrain.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_REGION (0x80000000u | Memory::kExtBase)

#define K_REGION_BYTES (Memory::kExtSize / 2)

#define K_OT_ENTRIES (4096)
#define K_OT_BYTES (4 * K_OT_ENTRIES)

#define K_RINGS (3)

#define K_CUT (28673)

#define K_WORLD_SLOT (4093)

#define K_WORLD_DEPTH (4093 * 8)

#define K_TILE (2048)

#define K_TILE_REACH (2200.0)

#define K_TILE_MIDDLE (1500)

#define K_GROUND_SLOTS (0x800BCE4Cu)

#define K_MODEL_REACH (139288)

#define K_FAR_COLOUR (2096)

static s32 border(s32 index)
{
    if (((s16)(index)) < 0) index &= 7;
    if (((s16)(index)) >= 256) index = (index & 7) | 248;
    return ((s16)(index));
}

static s32 floor_div(s32 a, s32 b)
{ return a >= 0 ? a / b : -((-a + b - 1) / b); }

typedef struct FarMesh {
    std::vector<std::array<s16, 3>> vertices;
    struct Polygon;
    std::vector<Polygon> polygons;
} FarMesh;

typedef struct FarMeshes {
    u32 key[3];
    std::unordered_map<u32, FarMesh> by_model;
} FarMeshes;

/* AC3_TODO: declaration g_meshes; */

static const FarMesh& mesh_of(u32 model)
{
    __auto_type it = g_meshes.by_model.find(model);
    if (it != g_meshes.by_model.end()) return it->second;
    FarMesh mesh;
    const u32 stream = mem_r32(model + 4);
    const s32 count = AC3_CLAMP(mem_r32s(stream), 1, 255);
    for (s32 g = 0; 3 * g < count; ++g) {
        const u32 at = stream + 4 + 20 * ((u32)(g));
        const u32 w0 = mem_r32(at), w1 = mem_r32(at + 4), w2 = mem_r32(at + 8), w3 = mem_r32(at + 12), w4 = mem_r32(at + 16);
        mesh.vertices.push_back({((s16)(w0)), ((s16)(w0 >> 16)), ((s16)(w3))});
        mesh.vertices.push_back({((s16)(w1)), ((s16)(w1 >> 16)), ((s16)(w3 >> 16))});
        mesh.vertices.push_back({((s16)(w2)), ((s16)(w2 >> 16)), ((s16)(w4))});
    }
    for (size_t _i1 = 0; _i1 < 2; ++_i1) { const bool gouraud = ((const bool[]){true, false})[_i1]; 
        const u32 list = mem_r32(model + (gouraud ? 16 : 12)), stride = gouraud ? 48u : 36u;
        const s32 n = mem_r32s(list);
        for (s32 i = 0; i < n && i < 4096; ++i) {
            const u32 p = list + 4 + stride * ((u32)(i));
            FarMesh::Polygon poly{};
            const u32 indices = mem_r32(p + 16);
            for (u32 k = 0; k < 4; ++k) poly.index[k] = ((u8)(indices >> (8 * k)));
            poly.gouraud = gouraud;
            poly.uv0 = mem_r32(p + 20);
            poly.uv1 = mem_r32(p + 24);
            poly.uv23 = mem_r32(p + 28);
            poly.rgbc = mem_r32(p + 32);
            poly.kind = ((u8)(mem_r32(p) & 15u));
            if (gouraud)
                for (u32 k = 0; k < 3; ++k) poly.colour[k] = mem_r32(p + 36 + 4 * k);
            mesh.polygons.push_back(poly);
        }
     }
    return g_meshes.by_model.emplace(model,  AC3_TODO(std::move) (mesh)).first->second;
}

static void sync_meshes(const u32 key[3])
{
    if ( AC3_TODO(std::equal) (key, key + 3, g_meshes.key)) return;
    g_meshes.by_model.clear();
     AC3_TODO(std::copy) (key, key + 3, g_meshes.key);
}

typedef struct FarUnit {
    u32 model, to;
    s32 blend;
    double view[3];
} FarUnit;

typedef struct FarTile {
    double depth;
    s32 tx, tz;
} FarTile;

double far_tile_depth(u32 position)
{
    const u32 world = mem_r32(G_WORLD), view = mem_r32(world + 40);
    const s32 camX = mem_r32s(view + 4) >> 12, camY = mem_r32s(view + 8) >> 12, camZ = mem_r32s(view + 12) >> 12;
    const s32 tx = floor_div(mem_r32s(position) >> 12, K_TILE), tz = floor_div(mem_r32s(position + 8) >> 12, K_TILE);
    const double rel[3] = {((double)(tx * K_TILE + K_TILE / 2 - camX)), ((double)(mem_r32s(world + 100) - camY)),
                           ((double)(tz * K_TILE + K_TILE / 2 - camZ))};
    double z = 0;
    for (u32 j = 0; j < 3; ++j) z += ((double)(mem_r16s(world + 76 + 2 * (6 + j)))) * rel[j];
    return z / 4096.0;
}

void water_shore(void)
{
    if (!g_gte_precise) return;
    PreciseCache::Shore& shore = g_gte_precise->shore;
    const u32 world = mem_r32(G_WORLD), map = world + 580;
    const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
    if (!grid || !models) return;
    const u32 key[3] = {grid, models, mem_r32(world + 600)};
    if (shore.generation &&  AC3_TODO(std::equal) (key, key + 3, shore.key)) return;
     AC3_TODO(std::copy) (key, key + 3, shore.key);
    sync_meshes(key);

    const u32 C = PreciseCache::Shore::kCells, side = PreciseCache::Shore::kSide;
    const double cell = ((double)(K_TILE)) / C;
     AC3_TODO(std::unordered_map) <u32, u64> masks;
    unsigned long mask_of(u32 model) {
        const __auto_type found = masks.find(model);
        if (found != masks.end()) return found->second;
        const FarMesh& mesh = mesh_of(model);
        u64 bits = 0;
        for (u32 cz = 0; cz < C; ++cz)
            for (u32 cx = 0; cx < C; ++cx) {
                const double px = -K_TILE / 2 + (cx + 0.5) * cell, pz = -K_TILE / 2 + (cz + 0.5) * cell;
                bool water = false, land = false;
                for (size_t _i2 = 0; _i2 < AC3_COUNT(mesh.polygons); ++_i2) { const FarMesh::Polygon *poly = &(mesh.polygons)[_i2]; 
                    double x[4], z[4];
                    bool ok = true;
                    for (u32 k = 0; k < 4 && ok; ++k) {
                        ok = poly->index[k] < mesh.vertices.size();
                        if (ok) {
                            x[k] = mesh.vertices[poly->index[k]][0];
                            z[k] = mesh.vertices[poly->index[k]][2];
                        }
                    }
                    if (!ok) continue;
    bool inside(u32 a, u32 b, u32 c) {
                        const double d0 = (x[b] - x[a]) * (pz - z[a]) - (z[b] - z[a]) * (px - x[a]);
                        const double d1 = (x[c] - x[b]) * (pz - z[b]) - (z[c] - z[b]) * (px - x[b]);
                        const double d2 = (x[a] - x[c]) * (pz - z[c]) - (z[a] - z[c]) * (px - x[c]);
                        return (d0 >= 0 && d1 >= 0 && d2 >= 0) || (d0 <= 0 && d1 <= 0 && d2 <= 0);
                    }
                    if (!inside(0, 1, 2) && !inside(1, 2, 3)) continue;
                    (poly->kind == 1 ? water : land) = true;
                 }
                if (water && !land) bits |= 1ull << (cz * C + cx);
            }
        masks.emplace(model, bits);
        return bits;
    }
     AC3_TODO(std::vector) <u16> far(((size_t)(side)) * side);
    for (u32 tz = 0; tz < 256; ++tz)
        for (u32 tx = 0; tx < 256; ++tx) {
            const u32 index = ((u32)(mem_r16s(grid + 512 * tz + 2 * tx))) & 511u;
            u32 model = index ? mem_r32(models + 4 * index) : 0;
            if ((model >> 24) != 0x80u || (model & 0xFFFFFFu) >= 0x200000u) model = 0;
            const u64 bits = model ? mask_of(model) : ~0ull;
            for (u32 cz = 0; cz < C; ++cz)
                for (u32 cx = 0; cx < C; ++cx)
                    far[((size_t)(tz * C + cz)) * side + tx * C + cx] = (bits >> (cz * C + cx)) & 1u ? 0xFFFFu : 0u;
        }
    void relax(size_t at, s32 x, s32 z, s32 dx, s32 dz, u32 cost) {
        if (x + dx < 0 || z + dz < 0 || x + dx >= ((s32)(side)) || z + dz >= ((s32)(side))) return;
        const u32 d = far[((size_t)(z + dz)) * side + ((size_t)(x + dx))] + cost;
        if (d < far[at]) far[at] = ((u16)(d));
    }
    for (s32 z = 0; z < ((s32)(side)); ++z)
        for (s32 x = 0; x < ((s32)(side)); ++x) {
            const size_t at = ((size_t)(z)) * side + ((size_t)(x));
            if (!far[at]) continue;
            relax(at, x, z, -1, 0, 3);
            relax(at, x, z, 0, -1, 3);
            relax(at, x, z, -1, -1, 4);
            relax(at, x, z, 1, -1, 4);
        }
    for (s32 z = ((s32)(side)) - 1; z >= 0; --z)
        for (s32 x = ((s32)(side)) - 1; x >= 0; --x) {
            const size_t at = ((size_t)(z)) * side + ((size_t)(x));
            if (!far[at]) continue;
            relax(at, x, z, 1, 0, 3);
            relax(at, x, z, 0, 1, 3);
            relax(at, x, z, 1, 1, 4);
            relax(at, x, z, -1, 1, 4);
        }
    shore.cells.resize(far.size());
    for (size_t i = 0; i < far.size(); ++i) shore.cells[i] = ((u8)(AC3_MIN(((u32)(255)), ((u32)(far[i] * 16u / 3u)))));
    ++shore.generation;
    if (!shore.generation) ++shore.generation;
}

void far_terrain(u32 position, u32 rings, s32 nearCut)
{
    rings = AC3_MIN(rings, K_RINGS);
    if (!rings) return;
    const u32 world = mem_r32(G_WORLD);
    const u32 map = world + 580;
    const u32 grid = mem_r32(map + 4), models = mem_r32(map + 8);
    mem_extend();
    const u32 region = K_REGION + (mem_r32(mem_r32(G_SCENE) + 4) & 1u) * K_REGION_BYTES;
    const u32 limit = region + K_REGION_BYTES;
    {
        const u32 key[3] = {grid, models, mem_r32(world + 600)};
        sync_meshes(key);
    }

    s32 r[3][3];
    for (u32 i = 0; i < 3; ++i)
        for (u32 j = 0; j < 3; ++j) r[i][j] = mem_r16s(world + 76 + 2 * (3 * i + j));
    const s32 camX = mem_r32s(position) >> 12, camY = mem_r32s(position + 4) >> 12, camZ = mem_r32s(position + 8) >> 12;
    const s32 lift = mem_r32s(world + 100);
    const u32 view = mem_r32(world + 40);
    const double h = AC3_MAX(1.0, ((double)(((s32)(read_geom_screen())))));
    double halfWidth = ((double)(mem_r16s(view + 32) >> 1)), halfHeight = ((double)(mem_r16s(view + 34) >> 1));
    if (g_gte_x_squeeze > 0) halfWidth = halfWidth * 65536.0 / ((double)(g_gte_x_squeeze));
    const double tanX = 1.1 * halfWidth / h, tanY = 1.1 * halfHeight / h;
    const double secX = sqrt(1.0 + tanX * tanX), secY = sqrt(1.0 + tanY * tanY);
    double rotate(u32 row, double x, double y, double z) {
        return (r[row][0] * x + r[row][1] * y + r[row][2] * z) / 4096.0;
    }

    const double nearest = ((double)(nearCut)) - 64.0;
    const double farthest = ((double)(K_CUT << rings)) - 128.0;
    const double reach = farthest + K_TILE_REACH;

     AC3_TODO(std::vector) <FarTile> tiles;
    const s32 centreX = floor_div(camX, K_TILE) + 128, centreZ = floor_div(camZ, K_TILE) + 128;
    const s32 span = ((s32)(reach)) / K_TILE + 2;
    for (s32 tz = centreZ - span; tz <= centreZ + span; ++tz) {
        const double relZ = ((double)((tz - 128) * K_TILE + K_TILE / 2 - camZ));
        for (s32 tx = centreX - span; tx <= centreX + span; ++tx) {
            const double relX = ((double)((tx - 128) * K_TILE + K_TILE / 2 - camX));
            if (relX * relX + relZ * relZ > reach * reach) continue;
            const double relY = ((double)(lift - camY));
            const double depth = rotate(2, relX, relY, relZ);
            if (depth < nearest || depth >= farthest) continue;
            const double vx = rotate(0, relX, relY - K_TILE_MIDDLE, relZ);
            const double vy = rotate(1, relX, relY - K_TILE_MIDDLE, relZ);
            const double vz = rotate(2, relX, relY - K_TILE_MIDDLE, relZ);
            if (AC3_ABS(vx) > vz * tanX + K_TILE_REACH * secX || AC3_ABS(vy) > vz * tanY + K_TILE_REACH * secY) continue;
            if (!(mem_r16s(grid + ((u32)(512 * border(tz) + 2 * border(tx)))) & 511)) continue;
            tiles.push_back({depth, tx, tz});
        }
    }
     AC3_TODO(std::sort) (tiles.begin(), tiles.end(), [](const FarTile& a, const FarTile& b) { return a.depth < b.depth; });

     AC3_TODO(std::vector) <FarUnit> statics;
    {
    void add(u32 at, u32 modelRef, u32 flags, u32 pose) {
            if (far_tile_depth(at) >= farthest) return;
            u32 model = mem_r32(modelRef), to = 0;
            s32 blend = 0;
            if (flags & 4u) {
                const u32 frame = ((u32)(AC3_CLAMP(((s32)(((s16)(pose)))) >> 12, 0, 4)));
                model = mem_r32(modelRef + 4 * frame);
                blend = ((s32)(pose & 0xFFFu));
                if (blend) to = mem_r32(modelRef + 4 * AC3_MIN(frame + 1, 4u));
            }
            double rel[3];
            for (u32 i = 0; i < 3; ++i)
                rel[i] = ((double)(((s32)(mem_r32(at + 4 * i) - mem_r32(view + 4 + 4 * i))))) / 4096.0;
            FarUnit f{model, to, blend, {}};
            for (u32 i = 0; i < 3; ++i) f.view[i] = rotate(i, rel[0], rel[1], rel[2]) + g_far_statics_tr[i];
            const double radius = ((double)(AC3_MAX(((s32)(mem_r16s(model + 2))), ((s32)(1)))));
            if (f.view[2] < -radius) return;
            if (AC3_ABS(f.view[0]) > f.view[2] * tanX + radius * secX || AC3_ABS(f.view[1]) > f.view[2] * tanY + radius * secY) return;
            statics.push_back(f);
        }
        for (size_t _i3 = 0; _i3 < AC3_COUNT(g_far_statics); ++_i3) { __auto_type u = (g_far_statics)[_i3]; add(u.position, u.model_ref, u.flags, u.pose); }
        const u32 hidden = mem_r32(view + 196) - 32, table = mem_r32(world + 600);
        for (u32 i = 0; i < 32; ++i) {
            const u32 entity = mem_r32(mem_r32(K_GROUND_SLOTS) + 4 * i);
            if ((mem_r32(entity) & 0x14000u) != 0x14000u || hidden == i || (mem_r8(entity + 5) & 2u)) continue;
            const s32 dx = ((s32)(mem_r32(entity + 8) - mem_r32(view + 4)));
            const s32 dy = ((s32)(mem_r32(entity + 12) - mem_r32(view + 8)));
            const s32 dz = ((s32)(mem_r32(entity + 16) - mem_r32(view + 12)));
            if (AC3_ABS(dx >> 10) + AC3_ABS(dy >> 10) + AC3_ABS(dz >> 10) <= K_MODEL_REACH) continue;
            add(entity + 8, table + 4 * mem_r8(entity + 4), mem_r8(entity + 5), mem_r16(entity + 6));
        }
    }

    const u32 worldOt = mem_r32(world + 16) + 4, far = region;
    {
        const u32 slot = worldOt + 4 * K_WORLD_SLOT;
        mem_w32(far, mem_r32(slot) & 0x00FFFFFFu);
        for (u32 i = 1; i < K_OT_ENTRIES; ++i) mem_w32(far + 4 * i, (far + 4 * (i - 1)) & 0x00FFFFFFu);
        mem_w32(slot, (mem_r32(slot) & 0xFF000000u) | ((far + 4 * (K_OT_ENTRIES - 1)) & 0x00FFFFFFu));
    }
    const double perEntry = AC3_MAX(1.0, (reach + 4096.0 - K_WORLD_DEPTH) / K_OT_ENTRIES);

    const double dqa = ((double)(((s16)(gte_cfc2(27))))), dqb = ((double)(((s32)(gte_cfc2(28)))));
    s32 cue_of(double z) {
        const double q = AC3_MIN(131071.0, h * 65536.0 / AC3_MAX(z, 1.0));
        return ((s32)(AC3_CLAMP(floor((dqb + dqa * q) / 4096.0), 0.0, 4096.0)));
    }
    u32 cue(u32 colour, s32 ir0) {
        u32 out = colour & 0xFF000000u;
        for (u32 c = 0; c < 3; ++c) {
            const s32 v = ((s32)((colour >> (8 * c)) & 0xFFu)) * 16;
            out |= ((u32)(AC3_CLAMP((v + ir0 * (K_FAR_COLOUR - v) / 4096) / 16, 0, 255))) << (8 * c);
        }
        return out;
    }

    u32 cursor = region + K_OT_BYTES;
    bool full = false;
    struct Corner {
        PreciseVertex p;
        bool ok;
        double z;
        u32 word;
    };
     AC3_TODO(std::vector) <Corner> corners;
    void draw(const FarMesh* mesh, const double origin[3], const FarMesh* to, s32 blend, bool tile) {
        if (cursor + 52 * mesh.polygons.size() + 16 > limit) {
            full = true;
            return;
        }
        corners.resize(mesh.vertices.size());
        for (size_t i = 0; i < mesh.vertices.size(); ++i) {
            s16 v[3] = mesh.vertices[i];
            if (to && i < to->vertices.size())
                for (u32 k = 0; k < 3; ++k) {
                    const s32 a = v[k], b = to->vertices[i][k];
                    v[k] = ((s16)(AC3_CLAMP(((a << 12) + blend * (b - a)) >> 12, -32768, 32767)));
                }
            double at[3];
            for (u32 k = 0; k < 3; ++k) at[k] = origin[k] + rotate(k, v[0], v[1], v[2]);
            Corner& c = corners[i];
            c.z = at[2];
            c.ok = gte_project_exact(at, c.p);
            const s32 sx = c.ok ? AC3_CLAMP(((s32)(floor(c.p.sx))), -1024, 1023) : 0;
            const s32 sy = c.ok ? AC3_CLAMP(((s32)(floor(c.p.sy))), -1024, 1023) : 0;
            c.word = (((u32)(sx)) & 0xFFFFu) | (((u32)(sy)) << 16);
        }
        for (size_t _i4 = 0; _i4 < AC3_COUNT(mesh.polygons); ++_i4) { const FarMesh::Polygon *poly = &(mesh.polygons)[_i4]; 
            const Corner* k[4];
            bool ok = true;
            double depth = 0;
            for (u32 j = 0; j < 4; ++j) {
                if (poly->index[j] >= corners.size()) { ok = false; break; }
                k[j] = &corners[poly->index[j]];
                ok = ok && k[j]->ok;
                depth = AC3_MAX(depth, k[j]->z);
            }
            if (!ok || depth < 121.0) continue;
    double turn(const PreciseVertex* a, const PreciseVertex* b, const PreciseVertex* c) {
                return (((double)(b.sx)) - a.sx) * (((double)(c.sy)) - a.sy) -
                       (((double)(b.sy)) - a.sy) * (((double)(c.sx)) - a.sx);
            }
            if (!(turn(k[0]->p, k[1]->p, k[2]->p) > 0.0 || turn(k[3]->p, k[1]->p, k[2]->p) < 0.0)) continue;
            const u32 truth = ((u32)(depth));
            u32 table = worldOt, entry = truth >> 3;
            if (truth >= K_WORLD_DEPTH) {
                table = far;
                entry = AC3_MIN(((u32)(K_OT_ENTRIES - 1)), ((u32)(((u32)((depth - K_WORLD_DEPTH) / perEntry)))));
            }
            const u32 g = poly->index[0] / 3u;
            const u32 last = AC3_MIN(((u32)(3 * g + 2)), ((u32)(((u32)(corners.size())) - 1)));
            const s32 ir0 = cue_of(corners[last].z);
            const u32 code = poly->rgbc & 0xFF000000u;
            const u32 p = cursor;
            if (poly->gouraud) {
                mem_w32(p + 4, cue(poly->rgbc, ir0));
                mem_w32(p + 8, k[0]->word);
                mem_w32(p + 12, poly->uv0);
                mem_w32(p + 16, (cue(poly->colour[0], ir0) & 0xFFFFFFu) | code);
                mem_w32(p + 20, k[1]->word);
                mem_w32(p + 24, poly->uv1);
                mem_w32(p + 28, (cue(poly->colour[1], ir0) & 0xFFFFFFu) | code);
                mem_w32(p + 32, k[2]->word);
                mem_w32(p + 36, poly->uv23);
                mem_w32(p + 40, (cue(poly->colour[2], ir0) & 0xFFFFFFu) | code);
                mem_w32(p + 44, k[3]->word);
                mem_w32(p + 48, poly->uv23 >> 16);
            } else {
                mem_w32(p + 4, cue(poly->rgbc, ir0));
                mem_w32(p + 8, k[0]->word);
                mem_w32(p + 12, poly->uv0);
                mem_w32(p + 16, k[1]->word);
                mem_w32(p + 20, poly->uv1);
                mem_w32(p + 24, k[2]->word);
                mem_w32(p + 28, poly->uv23);
                mem_w32(p + 32, k[3]->word);
                mem_w32(p + 36, poly->uv23 >> 16);
            }
            mem_w32(p, mem_r32(table + 4 * entry) | (poly->gouraud ? 0x0C000000u : 0x09000000u));
            mem_w32(table + 4 * entry, p & 0x00FFFFFFu);
            if (g_gte_precise) {
                PreciseCache::Packet kept;
                for (u32 j = 0; j < 4; ++j) kept.v[j] = k[j]->p;
                kept.ok = 15;
                kept.fx = tile && poly->kind == 1 ? 6 : 2;
                g_gte_precise->record_packet(p, kept);
            }
            cursor += poly->gouraud ? 52u : 40u;
         }
    }

    for (size_t _i5 = 0; _i5 < AC3_COUNT(tiles); ++_i5) { const FarTile *t = &(tiles)[_i5]; 
        if (full) break;
        const u32 index = ((u32)(mem_r16s(grid + ((u32)(512 * border(t->tz) + 2 * border(t->tx)))))) & 511u;
        const double rel[3] = {((double)((t->tx - 128) * K_TILE + K_TILE / 2 - camX)), ((double)(lift - camY)),
                               ((double)((t->tz - 128) * K_TILE + K_TILE / 2 - camZ))};
        const double origin[3] = {rotate(0, rel[0], rel[1], rel[2]), rotate(1, rel[0], rel[1], rel[2]), rotate(2, rel[0], rel[1], rel[2])};
        draw(mesh_of(mem_r32(models + 4 * index)), origin, NULL, 0, true);
     }
    for (size_t _i6 = 0; _i6 < AC3_COUNT(statics); ++_i6) { const FarUnit *f = &(statics)[_i6]; 
        if (full) break;
        const FarMesh& mesh = mesh_of(f->model);
        draw(mesh, f->view, f->to ? &mesh_of(f->to) : NULL, f->blend, false);
     }

    if (cursor + 8 <= limit) {
        mem_w32(cursor, 0x01000000u | (mem_r32(far) & 0x00FFFFFFu));
        mem_w32(cursor + 4, 0xE1000228u);
        mem_w32(far, cursor & 0x00FFFFFFu);
    }
}
