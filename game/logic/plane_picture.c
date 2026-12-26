/*
 * logic/plane_picture.c - see plane_picture.h. Drawn by the processor, as the
 * Mission Builder's small pictures are (editor_pictures.c), but with the light
 * the model's own corners have, which is what paint.c gives its colours to.
 */
#include "logic/plane_picture.h"
#include "logic/own_mission.h"
#include "logic/port.h"
#include "logic/wing_planes.h"

#include <malloc.h>
#include <math.h>
#include <stdlib.h>

static struct { const UnitModel *is; u8 *model, *texels; u32 row; u8 colours[256]; } s_kept;

void plane_picture_close(void)
{
    free(s_kept.model); free(s_kept.texels);
    s_kept.is = NULL; s_kept.model = s_kept.texels = NULL;
}
bool plane_picture_open(u32 id, const Paint *paint)
{
    plane_picture_close();
    const s32 lib = wing_plane_lib(id);
    const UnitModel *const m = lib < 0 ? NULL : unit_model((u32)lib);
    if (!m) return false;
    const u32 size = 8192u * m->squares, many = AC3_MIN(m->palettes, 8u);
    s_kept.model = unit_picture((u32)lib);
    s_kept.texels = memalign(64, size);
    if (!s_kept.model || !s_kept.texels || !unit_from_disc(s_kept.texels, m->texture_at, size) || !unit_from_disc(s_kept.colours, m->palettes_at, 32 * many)) {
        plane_picture_close();
        return false;
    }
    s_kept.row = m->squares == 4 ? 128 : 64;
    u8 *const page = paint ? memalign(64, PAINTED_PAGE) : NULL;
    u16 painted[PAINTED_PALETTES][16];
    if (page && paint_model(paint, m->type, s_kept.model, m->details, m->detail_at, s_kept.texels, s_kept.row, s_kept.colours, many, page, painted)) {
        free(s_kept.texels);
        s_kept.texels = page; s_kept.row = 128;
        memcpy(s_kept.colours, painted, sizeof painted);
    } else free(page);
    s_kept.is = m;
    return true;
}

typedef struct { float x, y, z, u, v, c[3]; } Corner;

static void three(u16 *to, float *deep, s32 w, s32 h, const Corner *a, const Corner *b, const Corner *c, const u8 *texels, u32 row, const u16 *palette)
{
    const float whole = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (whole <= 0.02f) return;                             /* (it looks away) */
    const float by = 1 / whole;
    const s32 x0 = AC3_MAX(0, (s32)floorf(fminf(a->x, fminf(b->x, c->x)))), x1 = AC3_MIN(w - 1, (s32)ceilf(fmaxf(a->x, fmaxf(b->x, c->x))));
    const s32 y0 = AC3_MAX(0, (s32)floorf(fminf(a->y, fminf(b->y, c->y)))), y1 = AC3_MIN(h - 1, (s32)ceilf(fmaxf(a->y, fmaxf(b->y, c->y))));
    for (s32 y = y0; y <= y1; ++y) for (s32 x = x0; x <= x1; ++x) {
        const float px = (float)x + 0.5f, py = (float)y + 0.5f;
        const float j = ((px - a->x) * (c->y - a->y) - (c->x - a->x) * (py - a->y)) * by, k = ((b->x - a->x) * (py - a->y) - (px - a->x) * (b->y - a->y)) * by, i = 1 - j - k;
        if (i < -0.001f || j < -0.001f || k < -0.001f) continue;
        const float z = i * a->z + j * b->z + k * c->z;
        if (z >= deep[w * y + x]) continue;
        const u32 u = (u32)(i * a->u + j * b->u + k * c->u) & 255u, v = (u32)(i * a->v + j * b->v + k * c->v) & 255u;
        const u32 colour = palette[texels[(row * v + u / 2) % (2 * row * row)] >> 4 * (u & 1) & 15];
        if (!colour) continue;
        deep[w * y + x] = z;
        u32 out = 0x8000u;
        for (u32 m = 0; m < 3; ++m) {
            const float lit = i * a->c[m] + j * b->c[m] + k * c->c[m];
            const s32 value = (s32)((float)(colour >> 5 * m & 31u) * lit * (1 / 122.0f) + 0.4f);         /* (a little brighter than in the flight) */
            out |= (u32)AC3_MIN(value, 31) << 5 * m;
        }
        to[w * y + x] = (u16)out;
    }
}

void plane_picture(u16 *to, u32 w, u32 h, float turn, float tilt, float wide)
{
    memset(to, 0, 2 * w * h);
    const UnitModel *const m = s_kept.is;
    if (!m) return;
    const u8 *const own = s_kept.model + m->detail_at[0];
    const u32 *const head = (const u32 *)(const void *)own;
    const u8 *const points = own + head[3];
    const u32 count = *(const u32 *)(const void *)points;
    float (*const at)[3] = malloc(AC3_MAX(count, 1u) * sizeof *at), *const deep = malloc(w * h * sizeof *deep);
    if (at && deep) {
        const float sn = sinf(turn), cs = cosf(turn), st = sinf(tilt), ct = cosf(tilt);
        float lo[3] = { 1e9f, 1e9f, 1e9f }, hi[3] = { -1e9f, -1e9f, -1e9f }, own_at[3], most = 1;
        for (u32 i = 0; i < w * h; ++i) deep[i] = 1e9f;
        for (u32 i = 0; i < count; ++i) {
            const s16 *const g = (const s16 *)(const void *)(points + 4 + 20 * (i / 3));
            const float p[3] = { g[2 * (i % 3)], g[2 * (i % 3) + 1], g[6 + i % 3] };
            for (u32 k = 0; k < 3; ++k) { at[i][k] = p[k]; lo[k] = fminf(lo[k], p[k]); hi[k] = fmaxf(hi[k], p[k]); }
        }
        for (u32 k = 0; k < 3; ++k) own_at[k] = (lo[k] + hi[k]) / 2;
        for (u32 i = 0; i < count; ++i) {
            const float x = at[i][0] - own_at[0], y = at[i][1] - own_at[1], z = at[i][2] - own_at[2], away = z * cs - x * sn;
            most = fmaxf(most, x * x + z * z);              /* (as large from every side: it turns) */
            at[i][0] = x * cs + z * sn; at[i][1] = y * ct - away * st; at[i][2] = away * ct + y * st;
        }
        const float scale = fminf((float)w * wide, (float)h * 2) * 0.58f / sqrtf(most);
        for (u32 four = 0; four < 2; ++four) {
            const u32 list = head[5 + four], corners = 3 + four;
            if (!list) continue;
            const u8 *q = own + list + 4;
            for (u32 n = *(const u32 *)(const void *)(own + list); n; --n, q += four ? 36 : 32) {
                const u32 *const t = (const u32 *)(const void *)(q + (four ? 24 : 20));
                const u32 texel[4] = { t[0] & 0xFFFF, t[1] & 0xFFFF, t[2] & 0xFFFF, t[2] >> 16 };
                Corner d[4];
                bool fine = true;
                for (u32 k = 0; k < corners; ++k) fine &= q[4 + k] < count;
                for (u32 k = 0; fine && k < corners; ++k) {
                    const float *const p = at[q[4 + k]];
                    const u8 *const lit = q + 8 + 4 * k;
                    d[k] = (Corner){ (float)w / 2 + p[0] * scale / wide, (float)h / 2 + p[1] * scale, p[2], (float)(texel[k] & 255), (float)(texel[k] >> 8), { lit[0], lit[1], lit[2] } };
                }
                if (!fine) continue;
                const u16 *const palette = (const u16 *)(const void *)(s_kept.colours + 32 * (t[0] >> 16 & 7));
                const u32 row = s_kept.row;
                three(to, deep, (s32)w, (s32)h, &d[0], &d[1], &d[2], s_kept.texels, row, palette);
                if (four) three(to, deep, (s32)w, (s32)h, &d[1], &d[3], &d[2], s_kept.texels, row, palette);
            }
        }
    }
    free(at); free(deep);
}
