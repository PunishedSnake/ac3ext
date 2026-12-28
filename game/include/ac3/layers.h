/* Independent comparisons in AC3EXT.CFG. No change to saved game or asset fields. */
#ifndef AC3_LAYERS_H
#define AC3_LAYERS_H
enum {
    LAYER_CLIP = 1, LAYER_INTERVALS = 2, LAYER_QUADS = 4, LAYER_PARTICLES = 8,
    LAYER_DEFAULT = LAYER_CLIP | LAYER_INTERVALS | LAYER_QUADS
};
/* 0 ordered overlay, 1 world surface, 2 depth-tested effect. */
static inline int layer_zmode(int world, int semi) { return world ? (semi ? 2 : 1) : 0; }
/* Treat all direct-colour pages as potential render targets. */
static inline int layer_ordered(unsigned op, unsigned page)
{
    return (op & 2) || ((op & 4) && (page & 0x100));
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
