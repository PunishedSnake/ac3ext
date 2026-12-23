/*
 * ports/o2_b/save_spinner.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/save_spinner.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

/* 800E6DFC */
u32 o2_save_spinner(u32 x, u32 y, u32 ot, u32 angle, u32 packet)
{
    for (u32 layer = 0; layer < 2; ++layer) {
        const u32 u = layer ? 0u : 16u, width = layer ? 13u : 7u, v = layer ? 228u : 240u;
        const s32 rotation = ((s32)(layer ? 0u - angle : angle)), radius = layer ? 15 : 8;
        const s32 cx = rcos(rotation) * radius / 4096, sy = rsin(rotation) * radius / 4096;
        u32 at(s32 dx, s32 dy) { return dr_pt(x + (u32)dx, y + (u32)dy); }
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(0x2C808080u);
        dr_xy4(q, at((-cx - sy) / 2, sy - cx), at((cx - sy) / 2, -sy - cx), at((-cx + sy) / 2, sy + cx), at((cx + sy) / 2, -sy + cx));
        dr_image(q, u, v, u + width, 255, 0x298, 31);
        dr_put(ot, run);
    }
    return packet;
}
