#ifndef AC3_POSE_PAIR_H
#define AC3_POSE_PAIR_H
#include "ac3/types.h"

/* Flight positions are Q12. Angles wrap at one 0x4000 revolution. */
typedef struct {
    s32 xyz[3];
    s16 rot[3];
    u32 identity, model;
} RenderPose;

static inline s16 pose_half_angle(s32 a, s32 b)
{
    const s32 delta = ((b - a + 8192) & 16383) - 8192;
    return (s16)(((a + delta / 2 + 8192) & 16383) - 8192);
}

static inline int pose_midpoint(RenderPose *out, const RenderPose *a, const RenderPose *b)
{
    if (!a->identity || a->identity != b->identity || a->model != b->model) return 0;
    for (int i = 0; i < 3; ++i) {
        const s64 d = (s64)b->xyz[i] - a->xyz[i];
        if (d < -(768 << 12) || d > (768 << 12)) return 0;
    }
    out->identity = a->identity;
    out->model = a->model;
    for (int i = 0; i < 3; ++i) {
        out->xyz[i] = (s32)(((s64)a->xyz[i] + b->xyz[i]) / 2);
        out->rot[i] = pose_half_angle(a->rot[i], b->rot[i]);
    }
    return 1;
}
#endif
