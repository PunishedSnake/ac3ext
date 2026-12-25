/* game_types.h - types nested in upstream's Game class (generated) */
#ifndef AC3_GAME_TYPES_H
#define AC3_GAME_TYPES_H

typedef struct PortRegs {
    u32 mask;
    u32 value[32];
    /* AC3_TODO: member function void set(u32 n, u32 v) */
} PortRegs;

typedef struct FarStatic {
    u32 position, model_ref, flags, pose;
} FarStatic;

typedef struct RayState {
    u32 verts, normals;
    s32 max, best;
    u32 normal, flags;
    u32 s1;
    u32 step;                      /* a polygon names its normal in units of 1 << step bytes (tile_sets.c: 8) */
} RayState;

#endif
