/* Independent comparisons in AC3EXT.CFG. No change to saved game or asset fields. */
#ifndef AC3_LAYERS_H
#define AC3_LAYERS_H
enum {
    LAYER_CLIP = 1, LAYER_INTERVALS = 2, LAYER_QUADS = 4, LAYER_PARTICLES = 8,
    LAYER_LEGACY_TRAILS = 16, /* comparison only, preserve projected trail Z by default */
    LAYER_DEFAULT = LAYER_CLIP | LAYER_INTERVALS | LAYER_QUADS
};
/* Transient draw properties. The producer supplies depth and dependencies
 * from the live list. Never infer opacity or ownership from image pixels.
 * A masked texel (alpha test) is distinct from a framebuffer mask operation. */
enum {
    MAT_DEPTH = 1, MAT_APPROX = 2, MAT_FB_MASK = 4, MAT_SAMPLE = 8,
    MAT_PALETTE_CHANGE = 16, MAT_FADE = 32, MAT_ORDERED = 64,
    MAT_CUTOUT = 128, MAT_BLEND = 256, MAT_ADDITIVE = 512,
    MAT_WRITE = 1024, MAT_BATCH = 2048
};
static inline unsigned layer_material(unsigned op, unsigned page, unsigned flags)
{
    if (op & 4) {
        flags |= MAT_CUTOUT;
        if (page & 0x100) flags |= MAT_SAMPLE;  /* potential direct-colour target */
    }
    if (op & 2) {
        flags |= MAT_BLEND;
        if (page & 0x20) flags |= MAT_ADDITIVE; /* full or quarter addition */
    }
    /* Vertex fade on solid terrain retains that surface's Z write. Its
     * blend still depends on the previous colour, so keep its order. */
    if ((flags & (MAT_DEPTH | MAT_APPROX | MAT_BLEND)) == MAT_DEPTH)
        flags |= MAT_WRITE;
    if (!(flags & MAT_WRITE) || (flags & (MAT_FB_MASK | MAT_SAMPLE | MAT_PALETTE_CHANGE | MAT_FADE | MAT_ORDERED)))
        return flags | MAT_ORDERED;
    return flags | MAT_BATCH;
}
/* 0 ordered overlay, 1 world surface, 2 depth-tested effect. */
static inline int layer_depth_mode(unsigned mat)
{
    return mat & MAT_WRITE ? 1 : mat & MAT_DEPTH ? 2 : 0;
}
static inline int layer_zmode(int world, int semi)
{
    return layer_depth_mode(layer_material(semi ? 2 : 0, 0, world ? MAT_DEPTH : 0));
}
static inline int layer_ordered(unsigned op, unsigned page)
{
    return (layer_material(op, page, MAT_DEPTH) & MAT_ORDERED) != 0;
}
static inline int layer_has_depth(unsigned op, const unsigned short *z)
{
    return z[0] && z[1] && z[2] && (!(op & 8) || z[3]);
}

/* Only these two transfer shapes can be anticipated from the fog tables. */
static inline int layer_fog_copy(int sx, int sy, int dx, int dy, int w, int h)
{
    if (dx != 320 || w != 16 || dy < 256 || dy + h > 320) return -1;
    if (h == 64 && (sy == 384 || sy == 448) && sx >= 320 && sx < 384 && !(sx & 15))
        return ((sx - 320) >> 3) | ((sy - 384) >> 3);
    if (h == 16 && (sy == 240 || sy == 496) && sx >= 0 && sx < 256 &&
        (sx & 63) == dy - 256 && !(dy & 15))
        return (sx >> 6) * 2 + 1 + (sy == 496 ? 8 : 0);
    return -1;
}
#endif
