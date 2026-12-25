/*
 * logic/world_sprite.h - a square picture at a place in the world, facing the
 * camera, from the explosions' page (17h): their puffs, the round glow. Added
 * to what is there. For effects_draw's work: the eye at scratch + 8, places
 * relative to it.
 */
#ifndef AC3_LOGIC_WORLD_SPRITE_H
#define AC3_LOGIC_WORLD_SPRITE_H

#include "logic/draw.h"
#include "logic/view_proj.h"

/* Drawn so many times larger and further off, which is the same picture: the
 * projection has a nearest distance. */
enum { NEAR = 8, NEAR_BITS = 3 };
enum { PUFF_FIRE = 0x4016, PUFF_GREY = 0x40D6 };        /* palettes */

/* at: relative to the eye; across: units; turn: 4096 a turn; u, v, wide: its
 * part of the page */
static void world_sprite(const ViewProj *p, const float at[3], float across, u32 turn, u32 rgb, u32 clut, u32 u, u32 v, u32 wide)
{
    float view[3];
    ViewPoint c;
    view_at(p, at[0] * NEAR, at[1] * NEAR, at[2] * NEAR, view);
    if (!rgb || !view_screen(p, view, &c)) return;
    const float half = 0.5f * across * NEAR * 16.0f / view[2];
    const float w = AC3_MIN(half * p->hx, 6000.0f), h = AC3_MIN(half * p->h, 6000.0f);
    if (AC3_ABS(c.x) - w > 170 * 16 || AC3_ABS(c.y) - h > 130 * 16) return;
    const u32 depth = (u32)c.z / NEAR, run = gr_pos();
    GsWorldQuad *const q = dr_world_quad(0x2E000000u | rgb, 0x37u, clut);
    const float sn = (float)rsin((s32)turn) / 4096.0f, cs = (float)rcos((s32)turn) / 4096.0f;
    static const s8 k_x[4] = { -1, 1, -1, 1 }, k_y[4] = { -1, -1, 1, 1 };
    for (u32 k = 0; k < 4; ++k) {
        const float x = (float)k_x[k], y = (float)k_y[k];
        q->x[k] = (s16)(c.x + (s32)((x * cs - y * sn) * w));
        q->y[k] = (s16)(c.y + (s32)((x * sn + y * cs) * h));
        q->z[k] = (u16)AC3_MAX(depth, 1u);
    }
    q->uv[0] = (u16)dr_uv(u, v); q->uv[1] = (u16)dr_uv(u + wide - 1, v);
    q->uv[2] = (u16)dr_uv(u, v + wide - 1); q->uv[3] = (u16)dr_uv(u + wide - 1, v + wide - 1);
    const u32 entry = AC3_MIN(depth >> 3, 4094u);
    mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + 4 * (entry > 12 ? entry - 12 : 0), run, mem_r32(G_SCRATCH + 4)));
}
#endif
