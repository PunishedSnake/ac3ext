/*
 * ports/exe_c/hud_attitude.c - the attitude indicator, a tetrahedron that
 * points where the aircraft does. 80064400..80064CB4 of the original.
 */
#include "logic/ports/exe_c/hud_markers.h"

#define K_ATTITUDE_VERTICES (0x800B2C18u)

#define K_ENTITY_SLOTS (0x800BCE5Cu)

/* 80064400 */
static void hud_attitude_shape(s32 x, s32 y);
static void hud_attitude_matrix(void);
void hud_attitude_if_tilted(u32 hud)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 angles = mem_r32(hud + 16);
    for (u32 axis = 0; axis < 3; ++axis)
        if (((mem_r16(angles + 2 * axis) + 2u) & 0xFFFFu) >= 5u) { hud_attitude_matrix(); return; }
}

/* 8006466C */
static void hud_attitude_matrix(void)
{
    
    GUEST_FRAME(frame, 0x88);
    const u32 angles = FRAME_AT(frame, 0x70), viewMatrix = FRAME_AT(frame, 0x50);
    const u32 aircraftMatrix = FRAME_AT(frame, 0x30), withoutYaw = FRAME_AT(frame, 0x10);
    const u32 world = mem_r32(G_WORLD);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(angles + 2 * axis, mem_r16(mem_r32(world + 40) + 20 + 2 * axis));
    rot_matrix_yxz_t(angles, viewMatrix);
    const u32 slots = mem_r32(K_ENTITY_SLOTS);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(angles + 2 * axis, mem_r16(mem_r32(slots) + 24 + 2 * axis));
    rot_matrix_yxz(angles, aircraftMatrix);
    mem_w16(angles + 2, 0);
    rot_matrix_yxz(angles, withoutYaw);
    for (u32 axis = 0; axis < 3; ++axis) {
        const u32 value = axis == 2 ? 1024u : 0u;
        mem_w32(viewMatrix + 20 + 4 * axis, value);
        mem_w32(withoutYaw + 20 + 4 * axis, value);
        mem_w32(aircraftMatrix + 20 + 4 * axis, value);
    }
    set_mul_matrix(viewMatrix, aircraftMatrix);
    set_trans_matrix(aircraftMatrix);
    hud_attitude_shape(160, 200);
}

/* 8006477C */
static void hud_attitude_shape(s32 x, s32 y)
{
    
    GUEST_FRAME(frame, 0x50);
    const u32 screens = FRAME_AT(frame, 0x10), areas = FRAME_AT(frame, 0x28);
    set_geom_offset(x, y);
    for (u32 vertex = 0; vertex < 4; ++vertex)
        rot_trans_pers(K_ATTITUDE_VERTICES + 8 * vertex, screens + 4 * vertex, FRAME_AT(frame, 0x38), FRAME_AT(frame, 0x3C));
    set_geom_offset(160, 120);
    static const u32 faces[4][3] = { {0, 2, 1}, {0, 1, 3}, {0, 3, 2}, {1, 2, 3} };   /* the four faces of the tetrahedron */
    for (u32 face = 0; face < 4; ++face) {
        const u32 *v = faces[face];
        gte_mtc2(12, mem_r32(screens + 4 * v[0]));
        gte_mtc2(14, mem_r32(screens + 4 * v[2]));
        gte_mtc2(13, mem_r32(screens + 4 * v[1]));
        gte_op(0x1400006);
        mem_w32(areas + 4 * face, gte_mfc2(24));
    }
    HudMarkers *const m = &g_markers;
    for (u32 face = 0; face < 4; ++face) {
        if (mem_r32s(areas + 4 * face) <= 0) continue;
        HudFace *f = &m->face[m->faces++];
        for (u32 i = 0; i < 3; ++i) {
            f->rgb[i] = hud_rgb(0, faces[face][i] == 1 ? 64 : 16, 0);
            f->at[i] = mem_r32(screens + 4 * faces[face][i]);
        }
    }
    /* edges: two vertices and the two faces that share them */
    static const u32 edges[6][4] = { {0, 1, 0, 1}, {0, 2, 0, 2}, {0, 3, 1, 2}, {1, 2, 0, 3}, {1, 3, 1, 3}, {2, 3, 2, 3} };
    for (u32 edge = 0; edge < AC3_COUNT(edges); ++edge) {
        const u32 *e = edges[edge];
        if (mem_r32s(areas + 4 * e[2]) < 0 && mem_r32s(areas + 4 * e[3]) < 0) continue;
        HudEdge *l = &m->edge[m->edges++];
        for (u32 i = 0; i < 2; ++i) {
            l->rgb[i] = hud_rgb(0, e[i] == 1 ? 64 : 24, 0);
            l->at[i] = mem_r32(screens + 4 * e[i]);
        }
    }
}

/* 80064CB4: the horizon's pieces at the picture's edges */
void hud_horizontal_marks(void)
{
    const u32 rgb = hud_dim(hud_rgb_at(HUD_COLOR), 1);
    marker_line(rgb, dr_pt(0, 120), dr_pt(60, 120));
    marker_line(rgb, dr_pt(260, 120), dr_pt(290, 120));
    marker_line(rgb, dr_pt(314, 120), dr_pt(320, 120));
}
