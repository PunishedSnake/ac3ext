/*
 * ports/lib/libgpu_tmd.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libgpu_tmd.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_VERTICES (0x800CBC5Cu)

#define K_NORMALS (0x800CBC60u)

#define K_CURSOR (0x800CBC64u)

#define K_COUNT (0x800CBC68u)

#define K_OBJECTS (12u)
#define K_OBJECT_SIZE (28u)

#define K_OBJ_VERTS (0)
#define K_OBJ_NORMALS (8)
#define K_OBJ_PRIMS (16)
#define K_OBJ_PRIM_COUNT (20)

#define K_PRIM_SIZE (0x78u)

#define K_PRIM_COLOUR (4)

#define K_PRIM_TPAGE (0x14)
#define K_PRIM_CLUT (0x16)
#define K_PRIM_UV (0x18)

#define K_PRIM_VERTEX (0x20)

#define K_PRIM_NORMAL (0x40)

#define K_PRIM_VERTEX_TABLE (0x60)
#define K_PRIM_NORMAL_TABLE (0x64)

#define K_PRIM_VERTEX_INDEX (0x68)

#define K_PRIM_NORMAL_INDEX (0x70)

typedef struct Layout {
    u32 id[2];
    u32 bytes;
    u32 corners;
    bool texture;
    s32 flat;
    s32 gouraud;
    bool colours_last;
    u8 vertex[4];
    bool lit;
    u8 normal[4];
} Layout;

static const Layout K_LAYOUTS[16] = {
    {{0x20000304u, 0x20020304u}, 0x10, 3, false, 4, -1, false, {0x0A, 0x0C, 0x0E, 0}, true, {8, 8, 8, 0}},
    {{0x30000406u, 0x30020406u}, 0x14, 3, false, 4, -1, false, {0x0A, 0x0E, 0x12, 0}, true, {8, 0x0C, 0x10, 0}},
    {{0x24000507u, 0x24020507u}, 0x18, 3, true, -1, -1, false, {0x12, 0x14, 0x16, 0}, true, {0x10, 0x10, 0x10, 0}},
    {{0x34000609u, 0x34020609u}, 0x1C, 3, true, -1, -1, false, {0x12, 0x16, 0x1A, 0}, true, {0x10, 0x14, 0x18, 0}},
    {{0x28000405u, 0x28020405u}, 0x14, 4, false, 4, -1, false, {0x0A, 0x0C, 0x0E, 0x10}, true, {8, 8, 8, 8}},
    {{0x38000508u, 0x38020508u}, 0x18, 4, false, 4, -1, false, {0x0A, 0x0E, 0x12, 0x16}, true, {8, 0x0C, 0x10, 0x14}},
    {{0x2C000709u, 0x2C020709u}, 0x20, 4, true, -1, -1, false, {0x16, 0x18, 0x1A, 0x1C}, true, {0x14, 0x14, 0x14, 0x14}},
    {{0x3C00080Cu, 0x3C02080Cu}, 0x24, 4, true, -1, -1, false, {0x16, 0x1A, 0x1E, 0x22}, true, {0x14, 0x18, 0x1C, 0x20}},
    {{0x21010304u, 0x21030304u}, 0x10, 3, false, 4, -1, false, {8, 0x0A, 0x0C, 0}, false, {}},
    {{0x31010506u, 0x31030506u}, 0x18, 3, false, -1, 4, false, {0x10, 0x12, 0x14, 0}, false, {}},
    {{0x25010607u, 0x25030607u}, 0x1C, 3, true, 0x10, -1, false, {0x14, 0x16, 0x18, 0}, false, {}},
    {{0x35010809u, 0x35030809u}, 0x24, 3, true, -1, 0x10, true, {0x1C, 0x1E, 0x20, 0}, false, {}},
    {{0x29010305u, 0x29030305u}, 0x10, 4, false, 4, -1, false, {8, 0x0A, 0x0C, 0x0E}, false, {}},
    {{0x39010608u, 0x39030608u}, 0x1C, 4, false, -1, 4, false, {0x14, 0x16, 0x18, 0x1A}, false, {}},
    {{0x2D010709u, 0x2D030709u}, 0x20, 4, true, 0x14, -1, false, {0x18, 0x1A, 0x1C, 0x1E}, false, {}},
    {{0x3D010A0Cu, 0x3D030A0Cu}, 0x2C, 4, true, -1, 0x14, true, {0x24, 0x26, 0x28, 0x2A}, false, {}},
};

/* 800AB1BC */
u32 tmd_object(u32 tmd, u32 obj, u32 prims, u32 vertices, u32 normals)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 objects = tmd + K_OBJECTS;
    get_graph_debug();
    get_graph_debug();
    mem_w32(FRAME_AT(f, 0x10), obj);
    get_graph_debug();
    get_graph_debug();
    get_graph_debug();
    const u32 o = objects + K_OBJECT_SIZE * obj;
    mem_w32(vertices, objects + mem_r32(o + K_OBJ_VERTS));
    mem_w32(normals, objects + mem_r32(o + K_OBJ_NORMALS));
    mem_w32(prims, objects + mem_r32(o + K_OBJ_PRIMS));
    return mem_r32(o + K_OBJ_PRIM_COUNT);
}

/* 800AADBC */
u32 tmd_open(u32 tmd, u32 obj)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(FRAME_AT(f, 0x10), K_NORMALS);
    const u32 n = tmd_object(tmd, obj, K_CURSOR, K_VERTICES, K_NORMALS);
    mem_w32(K_COUNT, n);
    return n;
}

/* 800AB330 */
s32 tmd_prim(u32 packet, u32 prim)
{
    
    GUEST_FRAME(f, 0x20);
    memset(prim, 0, ((s32)(K_PRIM_SIZE)));
    const u32 id = mem_r32(packet);
    mem_w32(prim, id);
    const Layout* layout = NULL;
    for (size_t _i1 = 0; _i1 < AC3_COUNT(K_LAYOUTS); ++_i1) { const Layout *l = &(K_LAYOUTS)[_i1]; if ((id & 0xFDFFFFFFu) == l->id[0] || (id & 0xFDFFFFFFu) == l->id[1]) layout = &l; }
    if (!layout) {
        (void)mem_r32(prim);
        return -1;
    }
    get_graph_debug();
    const Layout& l = *layout;
    __auto_type colours = [&] {
        for (u32 k = 0; k < l.corners; ++k) {
            const u32 from = l.flat >= 0 ? ((u32)(l.flat)) : ((u32)(l.gouraud)) + 4 * k;
            for (u32 c = 0; c < 3; ++c) mem_w8(prim + K_PRIM_COLOUR + 4 * k + c, mem_r8(packet + from + c));
        }
    };
    if (l.texture) {
        mem_w16(prim + K_PRIM_TPAGE, mem_r16(packet + 10));
        mem_w16(prim + K_PRIM_CLUT, mem_r16(packet + 6));
        for (u32 k = 0; k < l.corners; ++k) {
            mem_w8(prim + K_PRIM_UV + 2 * k, mem_r8(packet + 4 + 4 * k));
            mem_w8(prim + K_PRIM_UV + 2 * k + 1, mem_r8(packet + 5 + 4 * k));
        }
    }
    const bool has_colours = l.flat >= 0 || l.gouraud >= 0;
    if (has_colours && !l.colours_last) colours();
    for (u32 k = 0; k < l.corners; ++k) mem_w16(prim + K_PRIM_VERTEX_INDEX + 2 * k, mem_r16(packet + l.vertex[k]));
    if (l.lit)
        for (u32 k = 0; k < l.corners; ++k) mem_w16(prim + K_PRIM_NORMAL_INDEX + 2 * k, mem_r16(packet + l.normal[k]));
    if (has_colours && l.colours_last) colours();
    return ((s32)(l.bytes));
}

/* 800AADFC */
u32 tmd_read(u32 prim)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 step = tmd_prim(mem_r32(K_CURSOR), prim);
    if (step < 0) return 0;
    const u32 vertices = mem_r32(K_VERTICES), normals = mem_r32(K_NORMALS);
    mem_w32(prim + K_PRIM_VERTEX_TABLE, vertices);
    mem_w32(prim + K_PRIM_NORMAL_TABLE, normals);
    void fetch(u32 table, u32 index_at, u32 dst) {
        for (u32 c = 0; c < 3; ++c) mem_w16(dst + 2 * c, mem_r16(table + 8 * mem_r16(index_at) + 2 * c));
    }
    for (u32 k = 0; k < 3; ++k) fetch(normals, prim + K_PRIM_NORMAL_INDEX + 2 * k, prim + K_PRIM_NORMAL + 8 * k);
    const u32 fourth = mem_r16(normals + 8 * mem_r16(prim + K_PRIM_NORMAL_INDEX + 6));
    mem_w32(K_CURSOR, mem_r32(K_CURSOR) + ((u32)(step)));
    mem_w16(prim + K_PRIM_NORMAL + 24, fourth);
    for (u32 c = 1; c < 3; ++c)
        mem_w16(prim + K_PRIM_NORMAL + 24 + 2 * c, mem_r16(normals + 8 * mem_r16(prim + K_PRIM_NORMAL_INDEX + 6) + 2 * c));
    for (u32 k = 0; k < 4; ++k) fetch(vertices, prim + K_PRIM_VERTEX_INDEX + 2 * k, prim + K_PRIM_VERTEX + 8 * k);
    return prim;
}
