/*
 * gs/between_view.h - the world of a picture seen from half a step further
 * on (gs_between.c, FRAME RATE 60). Plain arithmetic: tools/tests/
 * render_between.c holds it against points projected both ways.
 *
 * Two maps from the screen of the picture between to the screen of the
 * picture drawn, as (S, T, Q) = map * (x, y, 1): what is far only turns with
 * the camera; the ground is a plane at the height of the land under the
 * camera and slides too. The line between them is the horizon.
 */
#ifndef AC3_BETWEEN_VIEW_H
#define AC3_BETWEEN_VIEW_H
#include <math.h>
#include <string.h>

typedef struct {
    float r[9];                 /* the rotation, world to view, by rows */
    float eye[3];               /* whole units, Y down */
    float h, cx, cy, squeeze;   /* the projection: distance, centre and widescreen's X, on the game's screen */
    float ground;               /* the land's Y under the camera */
} BetweenView;
typedef struct {
    float sky[9], ground[9];
    float horizon[3];           /* horizon * (x, y, 1) > 0: below it */
} BetweenMaps;

/* The view half of the last step on from v (the step: from `last`); still:
 * no step. */
static void between_ahead(const BetweenView *v, const BetweenView *last, int still, BetweenView *out)
{
    float d[9], far_off = 0.0f;
    const float *r = v->r, *q0 = last->r;
    *out = *v;
    if (still) return;
    for (int i = 0; i < 3; ++i) {
        const float s = v->eye[i] - last->eye[i];
        far_off += s * s;
        for (int j = 0; j < 3; ++j)     /* the turn, in the view's axes: r * last^T */
            d[3 * i + j] = r[3 * i] * q0[3 * j] + r[3 * i + 1] * q0[3 * j + 1] + r[3 * i + 2] * q0[3 * j + 2];
    }
    const float trace = d[0] + d[4] + d[8];
    if (trace < 1.0f + 2.0f * 0.94f || far_off > 3000.0f * 3000.0f) return;    /* (20 degrees in a picture: a cut) */
    /* half of the turn: its quaternion half way to none */
    float w = 1.0f + trace, x = d[7] - d[5], y = d[2] - d[6], z = d[3] - d[1];
    const float k = 1.0f / sqrtf(w * w + x * x + y * y + z * z);
    w = w * k + 1.0f; x *= k; y *= k; z *= k;
    const float n = 2.0f / (w * w + x * x + y * y + z * z);
    const float half[9] = { 1.0f - n * (y * y + z * z), n * (x * y - w * z), n * (x * z + w * y),
                            n * (x * y + w * z), 1.0f - n * (x * x + z * z), n * (y * z - w * x),
                            n * (x * z - w * y), n * (y * z + w * x), 1.0f - n * (x * x + y * y) };
    for (int i = 0; i < 3; ++i) {
        out->eye[i] = v->eye[i] + 0.5f * (v->eye[i] - last->eye[i]);
        for (int j = 0; j < 3; ++j)
            out->r[3 * i + j] = half[3 * i] * r[j] + half[3 * i + 1] * r[3 + j] + half[3 * i + 2] * r[6 + j];
    }
}

/* from: the picture drawn, to: the one wanted. (sx, sy): pixels to a unit
 * of the game's screen; (tw, th): the texture's size the maps are for. A
 * pixel shows what is at its corner (where the GS samples a primitive) and
 * a texel is itself at its middle: hence the half. */
static void between_maps(const BetweenView *from, const BetweenView *to, float sx, float sy, float tw, float th, BetweenMaps *out)
{
    const float *r = from->r, *m = to->r;
    const float fx = to->h * to->squeeze, a[9] = { 1.0f / (sx * fx), 0.0f, -to->cx / fx, 0.0f, 1.0f / (sy * to->h), -to->cy / to->h, 0.0f, 0.0f, 1.0f };
    float dir[9], step[3], ahead[3];    /* dir * (x, y, 1): a pixel's direction in the world */
    for (int i = 0; i < 3; ++i) {
        step[i] = to->eye[i] - from->eye[i];
        for (int j = 0; j < 3; ++j) dir[3 * i + j] = m[i] * a[j] + m[3 + i] * a[3 + j] + m[6 + i] * a[6 + j];
    }
    for (int i = 0; i < 3; ++i) ahead[i] = r[3 * i] * step[0] + r[3 * i + 1] * step[1] + r[3 * i + 2] * step[2];
    const float height = from->ground - to->eye[1], near = 1.0f / (height > 32.0f ? height : 32.0f);
    memcpy(out->horizon, &dir[3], sizeof out->horizon);         /* (looking down: Y grows) */
    if (fabsf(out->horizon[1]) < 1e-7f) out->horizon[1] = 1e-7f;
    for (int below = 0; below < 2; ++below) {
        float v[9], *o = below ? out->ground : out->sky;
        for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) {
            v[3 * i + j] = r[3 * i] * dir[j] + r[3 * i + 1] * dir[3 + j] + r[3 * i + 2] * dir[6 + j];
            if (below) v[3 * i + j] += ahead[i] * dir[3 + j] * near;
        }
        const float kx = sx / tw, ky = sy / th;
        for (int j = 0; j < 3; ++j) {
            o[j] = (from->h * from->squeeze * v[j] + from->cx * v[6 + j]) * kx + 0.5f / tw * v[6 + j];
            o[3 + j] = (from->h * v[3 + j] + from->cy * v[6 + j]) * ky + 0.5f / th * v[6 + j];
            o[6 + j] = v[6 + j];
        }
    }
}
#endif
