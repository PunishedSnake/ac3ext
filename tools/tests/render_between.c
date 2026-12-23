/* render_between.c - runtime/src/gs/between_view.h (FRAME RATE 60) against
 * points projected from both cameras.
 *   cc -std=gnu11 -O2 -o rb tools/tests/render_between.c -lm && ./rb */
#include <stdio.h>
#include <stdlib.h>
#include "../../runtime/src/gs/between_view.h"

static float rnd(float a, float b) { return a + (b - a) * (float)rand() / (float)RAND_MAX; }
static void euler(float p, float y, float r, float m[9])
{
    const float a[9] = { 1, 0, 0, 0, cosf(p), -sinf(p), 0, sinf(p), cosf(p) }, b[9] = { cosf(y), 0, sinf(y), 0, 1, 0, -sinf(y), 0, cosf(y) },
                c[9] = { cosf(r), -sinf(r), 0, sinf(r), cosf(r), 0, 0, 0, 1 };
    float t[9];
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) t[3 * i + j] = a[3 * i] * b[j] + a[3 * i + 1] * b[3 + j] + a[3 * i + 2] * b[6 + j];
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) m[3 * i + j] = c[3 * i] * t[j] + c[3 * i + 1] * t[3 + j] + c[3 * i + 2] * t[6 + j];
}
/* a world point on the screen, in pixels; 0: behind */
static int project(const BetweenView *v, const double p[3], double sx, double sy, double out[2])
{
    double q[3], d[3] = { p[0] - v->eye[0], p[1] - v->eye[1], p[2] - v->eye[2] };
    for (int i = 0; i < 3; ++i) q[i] = v->r[3 * i] * d[0] + v->r[3 * i + 1] * d[1] + v->r[3 * i + 2] * d[2];
    if (q[2] <= 1.0) return 0;
    out[0] = (v->cx + v->h * v->squeeze * q[0] / q[2]) * sx; out[1] = (v->cy + v->h * q[1] / q[2]) * sy;
    return 1;
}
int main(void)
{
    double worst_far = 0, worst_ground = 0, worst_half = 0;
    int n_far = 0, n_ground = 0, wrong_side = 0;
    for (int k = 0; k < 4000; ++k) {
        BetweenView last = { .h = rnd(160, 400), .cx = rnd(150, 170), .cy = rnd(110, 130), .squeeze = k & 1 ? 0.75f : 1.0f }, now, ahead, twice;
        const float p = rnd(-1.4f, 1.4f), y = rnd(-3, 3), r = rnd(-3, 3), st = 0.1f;
        euler(p, y, r, last.r);
        for (int i = 0; i < 3; ++i) last.eye[i] = rnd(-20000, 20000);
        now = last;
        euler(p + rnd(-st, st), y + rnd(-st, st), r + rnd(-st, st), now.r);
        for (int i = 0; i < 3; ++i) now.eye[i] += rnd(-60, 60);
        now.ground = now.eye[1] + rnd(200, 6000);
        between_ahead(&now, &last, 0, &ahead);
        /* half a step twice is the step: ahead2 = ahead of (now -> ahead at half) */
        float d1[9], d2[9];
        for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) {
            d1[3 * i + j] = d2[3 * i + j] = 0;
            for (int c = 0; c < 3; ++c) { d1[3 * i + j] += now.r[3 * i + c] * last.r[3 * j + c]; d2[3 * i + j] += ahead.r[3 * i + c] * now.r[3 * j + c]; }
        }
        for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) {
            float s = 0; for (int c = 0; c < 3; ++c) s += d2[3 * i + c] * d2[3 * c + j];
            const double e = fabs(s - d1[3 * i + j]); if (e > worst_half) worst_half = e;
        }
        BetweenMaps m;
        between_maps(&now, &ahead, 2, 2, 1024, 1024, &m);
        for (int t = 0; t < 40; ++t) {
            /* a pixel of the picture between, its point in the world */
            const float px = rnd(0, 640), py = rnd(0, 480);
            const double v[3] = { (px / 2 - ahead.cx) / (ahead.h * ahead.squeeze), (py / 2 - ahead.cy) / ahead.h, 1 };
            double w[3], P[3], a[2];
            for (int i = 0; i < 3; ++i) w[i] = ahead.r[i] * v[0] + ahead.r[3 + i] * v[1] + ahead.r[6 + i] * v[2];
            const int below = m.horizon[0] * px + m.horizon[1] * py + m.horizon[2] > 0;
            if (below != (w[1] > 0) && fabs(w[1]) > 1e-4) ++wrong_side;
            const double far = below ? (now.ground - ahead.eye[1]) / w[1] : 3e9;
            for (int i = 0; i < 3; ++i) P[i] = ahead.eye[i] + far * w[i];
            if (!project(&now, P, 2, 2, a) || a[0] < -200 || a[0] > 840 || a[1] < -200 || a[1] > 680) continue;
            const float *g = below ? m.ground : m.sky, q = g[6] * px + g[7] * py + g[8];
            const double e = hypot((g[0] * px + g[1] * py + g[2]) / q * 1024 - 0.5 - a[0], (g[3] * px + g[4] * py + g[5]) / q * 1024 - 0.5 - a[1]);
            if (below) { ++n_ground; if (e > worst_ground) worst_ground = e; } else { ++n_far; if (e > worst_far) worst_far = e; }
        }
        /* a cut: no step */
        euler(p + 1.0f, y, r, twice.r); memcpy(twice.eye, now.eye, sizeof twice.eye);
        between_ahead(&now, &twice, 0, &ahead);
        if (memcmp(&ahead, &now, sizeof now)) { puts("a cut moved the camera"); return 1; }
    }
    printf("half turn twice: off by %.2e; far %d points, worst %.3f px; ground %d points, worst %.3f px; wrong side of the horizon %d\n",
           worst_half, n_far, worst_far, n_ground, worst_ground, wrong_side);
    return worst_half > 1e-5 || worst_far > 0.05 || worst_ground > 0.05 || wrong_side || n_far < 1000 || n_ground < 1000;
}
