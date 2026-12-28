/* Independent comparisons in AC3EXT.CFG. No change to saved game or asset fields. */
#ifndef AC3_LAYERS_H
#define AC3_LAYERS_H
enum {
    LAYER_CLIP = 1, LAYER_INTERVALS = 2, LAYER_QUADS = 4, LAYER_PARTICLES = 8,
    LAYER_DEFAULT = LAYER_CLIP | LAYER_INTERVALS | LAYER_QUADS
};
/* 0 ordered overlay, 1 world surface, 2 depth-tested effect. */
static inline int layer_zmode(int world, int semi) { return world ? (semi ? 2 : 1) : 0; }
#endif
