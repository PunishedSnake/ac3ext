/*
 * ac3/far_vu.h - the far terrain rings (view distance option) for VU1.
 *
 * game/logic/ports/exe_a/far_terrain.c picks the tiles past the game's
 * terrain cut and hands them over as they are: each tile's model (float or signed 16-bit
 * vertices, quads as words) and its origin in view space. The renderer
 * (runtime/src/gs/gs_vu1_far.c, runtime/src/vu/vu1_far.vsm) projects,
 * culls, depth-cues and fades them on VU1. Shared by both sides.
 */
#ifndef AC3_FAR_VU_H
#define AC3_FAR_VU_H

#include <stdint.h>

#define FAR_VU_AROUND 1536.0f       /* (a tile's corner is 1448 from its middle) */
#define FAR_VU_MATS 16             /* materials per batch */

/* The map's materials in tables of FAR_VU_MATS: each tile model that has no
 * more of them names those of one table (far_terrain.c, plan_tables) */
typedef struct { uint32_t key[FAR_VU_MATS]; uint8_t op[FAR_VU_MATS]; } FarVuTable;
/* A model's heights in the tile's two bytes, or 0, 0: too wide or too high for them.
 * around: how far it reaches from its middle, squared. */
static inline void far_vu_heights(float around, float top, float foot, int8_t *t, int8_t *f)
{
    const int known = around <= FAR_VU_AROUND * FAR_VU_AROUND && top > -127.0f * 64.0f && foot < 126.0f * 64.0f;
    *t = *f = 0;
    if (!known) return;
    if (top > 0.0f) top = 0.0f;
    if (foot < 0.0f) foot = 0.0f;
    *t = (int8_t)(-(int)(-top / 64.0f) - 1); *f = (int8_t)((int)(foot / 64.0f) + 1);
}
#define GROUND_ARENA 4u                /* FarVuFrame.arena_bit of the ground's first arena; the second's is twice that */

/* Called before model quads acquire indices. Both keys and operations
 * must agree. Each table contains distinct pairs, so a resolved slot
 * cannot be displaced by a later match. */
static inline unsigned far_align_table(const FarVuTable *prev, unsigned np, FarVuTable *cur, unsigned nc)
{
    unsigned moves=0;
    for (unsigned i=0; i<np && i<nc; ++i) {
        for (unsigned j=0; j<nc; ++j) {
            if (prev->key[i]!=cur->key[j] || prev->op[i]!=cur->op[j]) continue;
            if (i==j) break;
            cur->key[j]=cur->key[i]; cur->op[j]=cur->op[i];
            cur->key[i]=prev->key[i]; cur->op[i]=prev->op[i];
            ++moves;
            break;
        }
    }
    return moves;
}

typedef struct {
    float r[3][3];                 /* view rotation (geom.rot / 4096) */
    float h, squeeze, ofx, ofy;    /* projection plane distance, widescreen X squeeze, screen offset */
    float A, qmax, K1, K0;         /* depth cue: ir0 = K0 + K1 min(A / vz, qmax), 0..4096 */
    int32_t fc[3];                 /* geom.far */
    float fade_from, farthest;     /* the last stretch fades out (view depth) */
    uint32_t mat_key[FAR_VU_MATS]; /* the materials the quads name: texture page | palette << 16 */
    uint8_t mat_op[FAR_VU_MATS];   /* (op & 3: semi-transparent, raw) */
    uint32_t nmat;
    uint32_t fog;                  /* 1: GS fog (XYZF2, F = clamp((K0 + K1 * vz) / 16, 0, 255), colours left as they are) */
    uint32_t fogcol;               /* its colour (FOGCOL: r | g << 8 | b << 16) */
    uint32_t arena_bit;            /* EE source arena (GROUND_ARENA << 0 or 1) */
    const FarVuTable *tables;      /* the map's, by FarVuTile.table - 1 */
} FarVuFrame;

/* A quad: indices (one byte each), uv0 (with the palette), uv1 (with the
 * texture page), uv2 | uv3 << 16, colours c0..c3 (code byte in c0), then
 * the vertex whose depth sets the cue << 8 | its material (FarVuFrame). */
#define FAR_VU_QUAD_WORDS 9

/* Immutable REF + signed UNPACK for an even vertex count. Only the VU
 * destination changes in grouped submissions. No live DMA links here. */
typedef struct { uint32_t tag, address, nop, unpack; } FarVertexRef;
static inline FarVertexRef far_vertex_ref(uintptr_t data, uint32_t nv)
{
    FarVertexRef ref = {0x30000000u | (nv / 2), (uint32_t)data & 0x7ffffff0u,
                        0, 0x6d000000u | ((nv & 255u) << 16)};
    return ref;
}

typedef struct {
    float o[3];                    /* the tile's origin in view space */
    uint16_t material_mask;        /* live global IDs, zero for local/unspecified */
    uint8_t local_mats : 1;       /* map overflow: use material ids local to each run */
    uint8_t packed : 1;           /* verts points at a FarVertexRef followed by signed V4-16 */
    uint8_t fade : 3;             /* it reaches into the fading stretch (far_vu_fade), 0: not */
    uint8_t radius;                /* the model's, outward, in 256ths; zero if unknown */
    const void *verts;            /* nv x (x, y, z, 1), 16-byte aligned */
    uint16_t nv;
    uint8_t table;                 /* its quads' ids are of FarVuFrame.tables[table - 1] (0: of the frame's materials) */
    uint8_t clip;                  /* it reaches behind the camera or past the GS's range: runtime/src/vu/vu1_clip.vsm */
    const uint32_t *quads;         /* nq x FAR_VU_QUAD_WORDS */
    uint16_t nq;                   /* at most the model pool (16384 quads) */
    int8_t top, foot;              /* its heights, outward, in 64ths (y down), no wider than FAR_VU_AROUND; 0, 0: unknown */
} FarVuTile;

/* Where a tile lies in the stretch it fades out over: 1 (the farthest) to 4,
 * a tile's size each. z: its centre's view depth */
static inline uint8_t far_vu_fade(float z, float farthest)
{
    const float d = (farthest - z) * (1.0f / 2048.0f);
    return d < 1.0f ? 1 : d < 2.0f ? 2 : d < 3.0f ? 3 : 4;
}

/* The order tiles of one place in the walk are drawn in, the Z buffer on:
 * table by table, since every change of table is a call to VU1, and last the
 * tiles with materials of their own (or all of them, on a map of one table)
 * in the order they came. Within a table those that fade out come first, a
 * tile's size of depth at a time, then the rest.
 *
 * The fading tiles of different tables are not in order of depth. What a
 * tile fades into is drawn before any of them: the near ground's twin in the
 * far rings, the far rings' coarse land. Only where one fading tile hides
 * another does the hidden one's share, a quarter at most, come from that
 * twin instead. */
#define FAR_VU_TABLES 62
#define FAR_VU_ORDERS (5 * (FAR_VU_TABLES + 1))
static inline uint32_t far_vu_place(uint32_t fade, uint32_t of_table)
{
    const uint32_t level = fade ? fade - 1u : 4u, table = of_table ? of_table - 1u : (uint32_t)FAR_VU_TABLES;
    return 5u * table + level;
}
static inline uint32_t far_vu_order(const FarVuTile *t) { return far_vu_place(t->fade, t->table); }

/* Build one contiguous run, preserving overlay order. The producer assigns
 * ids once at decode. The GS side replays the same partition read-only,
 * since the DMA chain can still reference the shared model. */
static inline uint32_t far_material_run(FarVuFrame *f, const uint32_t *src,
                                        uint32_t *out, uint32_t n)
{
    f->nmat = 0;
    for (uint32_t i = 0; i < n; ++i, src += FAR_VU_QUAD_WORDS) {
        const uint32_t key = (src[1] & 0xffff0000u) | (src[2] >> 16);
        const uint32_t op = (src[4] >> 24) & 3u;
        uint32_t m = 0;
        while (m < f->nmat && (f->mat_key[m] != key || f->mat_op[m] != op)) ++m;
        if (m == FAR_VU_MATS) return i;
        if (m == f->nmat) {
            f->mat_key[m] = key;
            f->mat_op[m] = (uint8_t)op;
            ++f->nmat;
        }
        if (out) out[i * FAR_VU_QUAD_WORDS + 8] = (src[8] & ~255u) | m;
    }
    return n;
}

#endif
