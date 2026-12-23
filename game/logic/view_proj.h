/*
 * logic/view_proj.h - points of an effect to the screen, for drawing only.
 *
 * The view as the game has set it (logic/geom.h) taken once, then points in
 * floating point: what geom_project gives to within a pixel, with the
 * sixteenths, at a tenth of its cost. The game's own arithmetic keeps
 * geom_project.
 */
#ifndef AC3_LOGIC_VIEW_PROJ_H
#define AC3_LOGIC_VIEW_PROJ_H

#include "logic/port.h"

typedef struct { float r[3][3], t[3], h, hx, cx, cy; } ViewProj;
typedef struct { s16 x, y; s32 z; } ViewPoint;       /* 12.4 pixels, SZ (0..65535) */

AC3_INLINE void view_proj(ViewProj *p)
{
    const float k = 1.0f / 4096.0f;
    for (int i = 0; i < 9; ++i) p->r[i / 3][i % 3] = (float)geom.rot[i] * k;
    for (int i = 0; i < 3; ++i) p->t[i] = (float)geom.move[i];
    p->h = (float)(u16)geom.h;
    p->hx = p->h * (float)g_view_squeeze / 65536.0f;  /* (widescreen: about the centre) */
    p->cx = (float)geom.cx / 65536.0f; p->cy = (float)geom.cy / 65536.0f;
}
/* (x, y, z) turned and moved into view space */
AC3_INLINE void view_at(const ViewProj *p, float x, float y, float z, float v[3])
{
    v[0] = p->t[0] + p->r[0][0] * x + p->r[0][1] * y + p->r[0][2] * z;
    v[1] = p->t[1] + p->r[1][0] * x + p->r[1][1] * y + p->r[1][2] * z;
    v[2] = p->t[2] + p->r[2][0] * x + p->r[2][1] * y + p->r[2][2] * z;
}
/* its place on the screen; 0 where geom_project says PAST_BAD (behind the
 * near half of the projection distance, past its ranges) */
AC3_INLINE int view_screen(const ViewProj *p, const float v[3], ViewPoint *s)
{
    if (!(v[2] * 2.0f > p->h && v[2] < 65536.0f && v[0] >= -32768.0f && v[0] < 32768.0f && v[1] >= -32768.0f && v[1] < 32768.0f)) return 0;
    const float iz = 1.0f / v[2];
    const float x = p->cx + v[0] * p->hx * iz, y = p->cy + v[1] * p->h * iz;
    if (!(x >= -1024.0f && x < 1024.0f && y >= -1024.0f && y < 1024.0f)) return 0;
    s->x = (s16)((s32)((x + 2048.0f) * 16.0f) - 32768);
    s->y = (s16)((s32)((y + 2048.0f) * 16.0f) - 32768);
    s->z = (s32)v[2];
    return 1;
}

/* A colour part of the way (0..4096) to another (16 to a step), as
 * hazed() does, for a part that cannot leave the range. */
AC3_INLINE u32 depth_colour(u32 rgb, s32 fr, s32 fg, s32 fb, s32 part)
{
    const s32 far[3] = { fr, fg, fb };
    u32 out = 0;
    for (int i = 0; i < 3; ++i) {
        const s32 c = (s32)((rgb >> (8 * i)) & 255u) << 4;          /* (c << 16 >> 12) */
        const s32 m = c + (((far[i] - c) * part) >> 12);
        const s32 q = m >> 4;
        out |= (u32)(q < 0 ? 0 : q > 255 ? 255 : q) << (8 * i);
    }
    return out;
}
/* ... as a pixel of five bits a channel */
AC3_INLINE u32 depth_colour15(u32 rgb, s32 fr, s32 fg, s32 fb, s32 part)
{
    const s32 far[3] = { fr, fg, fb };
    u32 out = 0;
    for (int i = 0; i < 3; ++i) {
        const s32 c = (s32)((rgb >> (8 * i)) & 255u) << 4;
        const s32 q = (c + (((far[i] - c) * part) >> 12)) >> 7;
        out |= (u32)(q < 0 ? 0 : q > 31 ? 31 : q) << (5 * i);
    }
    return out;
}
#endif
