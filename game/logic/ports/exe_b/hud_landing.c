/*
 * ports/exe_b/hud_landing.c - the landing aid: the glide path's gates, how
 * far the aircraft is off it, arrows. 80042B20..80043E74 of the original.
 */
#include "logic/ports/exe_b/hud_layer.h"

static struct { HudLayer l; u32 arrows, arrow[4][3]; } s_landing;
typedef struct { s32 x, y; } Point;
static u32 pt(Point p) { return dr_pt((u32)p.x, (u32)p.y); }

static void landing_line(Point a, Point b, u32 rgb) { layer_line(&s_landing.l, rgb, pt(a), pt(b)); }

/* 80042C2C */
static void landing_put(void)
{
    const u32 run = gr_pos();
    while (s_landing.arrows) { const u32 *a = s_landing.arrow[--s_landing.arrows]; dr_xy3(dr_poly(0x2200FF00u), a[0], a[1], a[2]); }
    layer_draw_lines(&s_landing.l);
    layer_draw_strokes(&s_landing.l);
    hud_put(run);
}

/* 80043EFC */
static void landing_draw_arrow(u32 kind, s32 x, s32 y)
{
    const u32 shape = 0x800B14F8u + 8 * kind;
    u32 at(u32 i) { return pt((Point){ x + mem_r8s(shape + i), y + mem_r8s(shape + i + 1) }); }
    if (s_landing.arrows < 4) {
        u32 *a = s_landing.arrow[s_landing.arrows++];
        a[0] = pt((Point){ x, y }); a[1] = at(0); a[2] = at(2);
    }
    layer_line(&s_landing.l, 0x00FF00, at(4), at(6));
}

/* 80043BF8 */
static void landing_draw_attitude(void)
{
    const u32 player = slot(0);
    const s32 roll = mem_r16s(player + 28);
    if (roll >= 456) { landing_draw_arrow(2, 80, 120); landing_draw_arrow(3, 240, 120); }
    if (roll < -455) { landing_draw_arrow(3, 80, 120); landing_draw_arrow(2, 240, 120); }
    const u32 rawPitch = 1820u - mem_r16(player + 24);
    const s32 pitch = ((s16)(rawPitch));
    if (pitch >= 228) landing_draw_arrow(2, 160, 60);
    if (pitch < -227) landing_draw_arrow(3, 160, 180);
    const s32 offset = mem_r16s(0x800104ACu + 2 * ((-pitch) & 0x3FFF)) >> 8;
    const bool level = ((rawPitch + 227u) & 0xFFFFu) < 455;
    landing_line((Point){140, 120 + offset}, (Point){180, 120 + offset}, level ? 0x008000 : 0x000080);
    landing_line((Point){140, 120}, (Point){180, 120}, 0x004000);
    landing_line((Point){140, 115}, (Point){180, 115}, 0x002000);
    landing_line((Point){140, 125}, (Point){180, 125}, 0x002000);
}

/* 8004357C */
static void landing_prompts_carrier(u32 hud)
{
    const u32 guidance = mem_r32(hud + 56), player = slot(0);
    if (player_mode() & 0x80u) return;
    
    u32 tick(void) { return mem_r32(mem_r32(G_WORLD) + 12) & 127u; }
    if (mem_r32s(guidance + 24) >= 8193) {
        const u32 heading = (mem_r16(player + 26) + ((u32)(ratan2(mem_r32s(guidance + 28) >> 12, -mem_r32s(guidance + 36) >> 12)))) & 0x3FFFu;
        const s32 error = ((s16)(heading >= 0x2000 ? heading | 0xC000u : heading));
        if (error >= 257) {
            if (error >= 1025 && tick() == 0) hud_message(13);
            landing_draw_arrow(0, 80, 120);
        } else if (error < -256) {
            if (error < -1024 && tick() == 0) hud_message(12);
            landing_draw_arrow(1, 240, 120);
        }
        if (mem_r32s(guidance + 32) > 0 && mem_r16s(player + 24) < 0) {
            if (mem_r16s(player + 24) < -2048 && tick() == 64) hud_message(10);
            landing_draw_arrow(2, 160, 60);
        }
        if (mem_r32s(guidance + 32) < -1 && mem_r16s(player + 24) > 0) {
            if (mem_r16s(player + 24) >= 2049 && tick() == 64) hud_message(11);
            landing_draw_arrow(3, 160, 180);
        }
    }
    const s32 lateral = AC3_CLAMP(-(mem_r32s(guidance + 28) >> 12) / 50, -64, 64);
    const s32 vertical = AC3_CLAMP(-(mem_r32s(guidance + 32) >> 12) / 80, -64, 64);
    const s32 range = AC3_CLAMP(-(mem_r32s(guidance + 36) >> 12) / 150, -24, 24);
    landing_line((Point){160 + lateral, 156}, (Point){160 + lateral, 204}, lateral ? 0x00FF00 : 0xFF0000);
    landing_line((Point){136, 180 + vertical}, (Point){184, 180 + vertical}, vertical ? 0x00FF00 : 0xFF0000);
    const u32 rangeColor = range ? 0x00FF00 : 0xFF0000;
    const Point diamond[] = {{160, 156 - range}, {184 + range, 180}, {160, 204 + range}, {136 - range, 180}};
    for (u32 i = 0; i < 4; ++i) landing_line(diamond[i], diamond[(i + 1) & 3], rangeColor);
    const Point reference[] = {{160, 156}, {184, 180}, {160, 204}, {136, 180}};
    for (u32 i = 0; i < 4; ++i) landing_line(reference[i], reference[(i + 1) & 3], rangeColor);
}

/* 80042D98 */
static void landing_prompts_runway(u32 hud)
{
    
    GUEST_FRAME(frame, 0xA8);
    mem_w32(FRAME_AT(frame, 0xA8), hud);
    const u32 guidance = mem_r32(hud + 56), player = slot(0);
    const u32 vector = FRAME_AT(frame, 0x48), local = FRAME_AT(frame, 0x58), matrix = FRAME_AT(frame, 0x10);
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(vector + 4 * axis, ((u32)((s32)(mem_r32(guidance + 4 * axis) - mem_r32(view + 4 + 4 * axis)) >> 12)));
    const u32 shift = mem_r16s(mem_r32(G_SCENE) + 908) == 25 ? 3u : 8u;
    mem_w32(vector, mem_r32(vector) + ((u32)(rsin(mem_r16s(guidance + 18)) >> shift)));
    mem_w32(vector + 8, mem_r32(vector + 8) + ((u32)(rcos(mem_r16s(guidance + 18)) >> shift)));
    apply_matrix_lv(mem_r32(G_WORLD) + 76, vector, local);
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(matrix + 20 + 4 * axis, mem_r32(local + 4 * axis));
    rot_matrix_yxz(guidance + 16, matrix);
    set_mul_matrix(mem_r32(G_WORLD) + 76, matrix);
    set_trans_matrix(matrix);
    const u32 vertex = FRAME_AT(frame, 0x30), projected = FRAME_AT(frame, 0x38), depth = FRAME_AT(frame, 0x70), flags = FRAME_AT(frame, 0x74);
    for (u32 side = 0; side < 3; ++side) {
        for (u32 row = 0; row < 16; ++row) {
            bool visible = true;
            const u32 vertices = side == 2 ? 4u : 3u;
            for (u32 corner = 0; corner < vertices; ++corner) {
                const u32 xTable = side == 0 ? 0x800B14C8u : side == 1 ? 0x800B14D0u : 0x800B14E8u;
                const u32 yTable = side == 2 ? 0x800B14F0u : 0x800B14D8u;
                mem_w16(vertex, mem_r16(xTable + 2 * corner));
                mem_w16(vertex + 2, mem_r16(yTable + 2 * corner) - 8 * row * row);
                mem_w16(vertex + 4, (side == 2 ? 0u : mem_r16(0x800B14E0u + 2 * corner)) - 1024 * row);
                rot_trans_pers(vertex, projected + 4 * corner, depth, flags);
                if (mem_r32s(flags) < 0) { visible = false; break; }
            }
            if (!visible) continue;
            const u32 a = mem_r32(projected), b = mem_r32(projected + 4), c = mem_r32(projected + 8), d = mem_r32(projected + 12);
            if (side == 2) {            /* a gate */
                layer_stroke(&s_landing.l, 0x00FF00, a, b, d);
                layer_stroke(&s_landing.l, 0x00FF00, a, c, d);
            } else {                    /* chevrons beside it, a light running along them */
                layer_stroke(&s_landing.l, ((mem_r32(mem_r32(G_WORLD) + 12) + row) & 15u) << 12, a, b, c);
            }
        }
    }
    const u32 angles = FRAME_AT(frame, 0x68);
    mem_w32(angles, mem_r32(guidance + 16)); mem_w32(angles + 4, mem_r32(guidance + 20));
    mem_w16(angles + 2, 0x4000u - mem_r16(angles + 2));
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(vector + 4 * axis, ((u32)((mem_r32s(player + 8 + 4 * axis) - mem_r32s(guidance + 4 * axis)) >> 12)));
    rot_matrix_yxz(angles, matrix);
    apply_matrix_lv(matrix, vector, local);
    
    u32 tick(void) { return mem_r32(mem_r32(G_WORLD) + 12) & 127u; }
    const u32 heading = (2u * ((u32)(ratan2(mem_r32s(guidance + 28) >> 12, -mem_r32s(guidance + 36) >> 12)))
                        + mem_r16(guidance + 46)) & 0x3FFFu;
    if (heading - 513u < 0x1DFFu) {
        if (heading >= 2049 && tick() == 0) hud_message(13);
        landing_draw_arrow(0, 80, 120);
    } else if (heading - 0x2000u < 0x1E00u) {
        if (heading < 14336 && tick() == 0) hud_message(12);
        landing_draw_arrow(1, 240, 120);
    }
    if (mem_r32(guidance + 52) == 1) {
        if (tick() == 0) hud_message(3);
    } else {
        const s32 error = ((s16)(mem_r16(player + 24) - ((u32)(ratan2(mem_r32s(guidance + 32) >> 12, -mem_r32s(guidance + 36) >> 12)))));
        const s32 distance = mem_r32s(guidance + 24);
        if (error >= 513 && distance >= 2049 && distance < 16384) {
            if (mem_r32s(guidance + 36) < 0 && error >= 2049 && tick() == 64) hud_message(11);
            landing_draw_arrow(3, 160, 180);
        } else if (mem_r32s(hud + 48) <= 0xFFFFF || error < -512) {
            if (tick() == 64) hud_message(10);
            landing_draw_arrow(2, 160, 60);
        }
    }
    const s32 lateral = AC3_CLAMP(-mem_r32s(local) / 100, -64, 64);
    const s32 vertical = AC3_CLAMP((-mem_r32s(local + 4) - 70) / 100, -64, 64);
    landing_line((Point){160 + lateral, 100}, (Point){160 + lateral, 140}, 0x00FF00);
    landing_line((Point){140, 120 + vertical}, (Point){180, 120 + vertical}, 0x00FF00);
    landing_line((Point){160, 100}, (Point){160, 140}, 0x004000);
    landing_line((Point){140, 120}, (Point){180, 120}, 0x004000);
}

/* 80042B20 */
u32 landing_guidance(u32 hud)
{
    GUEST_FRAME(frame, 32);
    s_landing.l.lines = s_landing.l.strokes = s_landing.arrows = 0;
    if (!(player_mode() & 0x240u)) {
        const u32 kind = mem_r8(0x800B1FC4u + 4 * mem_r32(0x800BCEA8u));
        if (kind < 2) landing_prompts_runway(hud);
        else if (kind < 4) landing_prompts_carrier(hud);
        else if (kind == 4) landing_draw_attitude();
    }
    landing_put();
    return 0;
}
