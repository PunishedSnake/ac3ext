/*
 * ports/exe_c/hud_markers.c - what the HUD draws on the world: the horizon,
 * the pitch ladder and the compass, the view's marker and brackets, the
 * arrow to the target, the gun's ring, where a bomb would fall.
 * 80063E4C..80066A74 of the original.
 *
 * The parts go into one layer (hud_markers.h) in the order they are worked
 * out and are drawn kind by kind, each kind from its last to its first.
 */
#include "logic/ports/exe_c/hud_markers.h"

#define K_VIEW_SCREEN (0x800C6D74u)
#define K_VIEW_DEPTH (0x800C6D78u)

HudMarkers g_markers;

/* 80063FCC */
static void markers_draw(void)
{
    HudMarkers *const m = &g_markers;
    const u32 run = gr_pos();
    hud_page(0x236);
    if (m->ring) hud_sprite(hud_rgb_at(HUD_COLOR + 3), m->ring_at & 0xFFFFu, m->ring_at >> 16, 0xEC, 0x8C, 0x14, 0x14, m->ring);
    while (m->digits) *gr_add() = m->digit[--m->digits];
    if (m->arrow) {
        const u32 bright = hud_rgb_at(HUD_COLOR), dim = hud_dim(bright, 2), *p = m->arrow_at;
        dr_line(0x52000000u | dim, p[1], bright, p[0]);
        dr_line(0x52000000u | bright, p[0], dim, p[2]);
        dr_line(0x52000000u | dim, p[2], dim, p[1]);
    }
    while (m->edges) { const HudEdge *e = &m->edge[--m->edges]; dr_line(0x52000000u | e->rgb[0], e->at[0], e->rgb[1], e->at[1]); }
    while (m->lines) { const HudEdge *e = &m->line[--m->lines]; hud_line(e->rgb[0], e->at[0], e->at[1]); }
    while (m->letters) *gr_add() = m->letter[--m->letters];
    while (m->faces) {
        const HudFace *f = &m->face[--m->faces];
        GsPoly *q = dr_poly(0x32000000u | f->rgb[0]);
        dr_rgb3(q, f->rgb[1], f->rgb[2]);
        dr_at3(q, NOTE_FRACTIONS, f->at[0], f->at[1], f->at[2]);
    }
    hud_put(run);
}

/* 8006447C */
static void hud_view_marker(u32 hud)
{
    
    GUEST_FRAME(frame, 0x78);
    const u32 matrix = FRAME_AT(frame, 0x10), controlMatrix = FRAME_AT(frame, 0x30);
    const u32 angles = FRAME_AT(frame, 0x50), forward = FRAME_AT(frame, 0x58), screen = FRAME_AT(frame, 0x60);
    const u32 fog = FRAME_AT(frame, 0x68), flag = FRAME_AT(frame, 0x6C);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    set_trans_matrix(matrix);
    mem_w16(forward, 0); mem_w16(forward + 2, 0); mem_w16(forward + 4, 256);
    rot_matrix_yxz_t(mem_r32(hud + 16), matrix);
    set_rot_matrix(matrix);
    const s32 depth = rot_trans_pers(forward, screen, fog, flag);
    mem_w32(K_VIEW_SCREEN, mem_r32(screen)); mem_w32(K_VIEW_DEPTH, ((u32)(depth)));
    mem_w16(angles, 0u - mem_r16(mem_r32(hud + 12)));
    mem_w16(angles + 4, 0);
    mem_w16(angles + 2, 0u - mem_r16(mem_r32(hud + 12) + 2));
    if (!mem_r16(angles) && !mem_r16(angles + 2)) return;
    rot_matrix_yxz_t(angles, controlMatrix);
    mul_matrix2(controlMatrix, matrix);
    set_rot_matrix(matrix);
    if (rot_trans_pers(forward, screen, fog, flag) <= 0) return;
    const u32 x = mem_r16(screen), y = mem_r16(screen + 2), rgb = hud_rgb_at(HUD_COLOR);
    marker_line(rgb, dr_pt(x - 2, y), dr_pt(x + 2, y));
    marker_line(rgb, dr_pt(x, y - 3), dr_pt(x, y));
}

/* 800660F8: four corners around the middle, as far apart as the view is wide */
static void hud_view_brackets(u32 hud)
{
    if (mem_r32s(K_VIEW_DEPTH) <= 0) return;
    const u32 angle = mem_r32(hud + 32) & 0x3FFFu;
    const s32 numerator = wrap_mul((s16)geom.h, mem_r16s(G_SIN_COS + 2 * angle));
    const s32 denominator = mem_r16s(G_SIN_COS + 2 * (angle + 0x1000));
    if (!denominator) unported(0x80066170u, "view bracket tangent division by zero");
    const s32 spread = wrap_mul(((s32)(wrap_div(numerator, denominator).lo)), 3) >> 2;
    const s32 x = mem_r16s(K_VIEW_SCREEN), y = mem_r16s(K_VIEW_SCREEN + 2);
    const u32 run = gr_pos();
    for (u32 i = 0; i < 4; ++i) {
        const s32 sx = (i & 1) ? 1 : -1, sy = (i & 2) ? 1 : -1, cx = x + sx * spread, cy = y + sy * spread;
        GsPoly *q = dr_poly(0x26001343u);
        dr_tex(q, hud_uv(0x8A, 0x21) | HUD_CLUT << 16, hud_uv(0x9D, 0x21) | 0x36u << 16, hud_uv(0x9D, 0x35), 0);
        dr_xy3(q, dr_pt((u32)(cx - 19 * sx), (u32)cy), dr_pt((u32)cx, (u32)cy), dr_pt((u32)cx, (u32)(cy - 20 * sy)));
    }
    hud_put(run);
}

/* 80065D8C */
static void hud_target_arrow(void)
{
    
    GUEST_FRAME(frame, 0x30);
    const u32 target = mem_r8(G_CURRENT_TARGET);
    if (target == 255) return;
    const u32 relation = mem_r32(0x800C6ED0u + 4 * target);
    if (!relation || !(mem_r32(relation) & 1)) return;
    const bool hasScreenPosition = (mem_r32(relation + 32) & 0x20000u) != 0;
    if (mem_r16s(relation + 24) < 1024 && !hasScreenPosition) return;
    if (hasScreenPosition) {
        const u32 mark = mem_r32(0x800C67A0u + 4 * target);
        if (!mark) return;
        const s32 x = mem_r16s(mark + 8) - 160, y = mem_r16s(mark + 10) - 120;
        if (square_root0(wrap_add(wrap_mul(x, x), wrap_mul(y, y))) < 64) return;
    }
    const u32 local = FRAME_AT(frame, 0x18), points = FRAME_AT(frame, 0x10);
    to_local(mem_r32(mem_r32(G_WORLD) + 40) + 4, slot(target) + 8, local);
    const s32 bearing = ratan2(mem_r32s(local), mem_r32s(local + 4));
    const s32 x = mem_r32s(local), y = mem_r32s(local + 4);
    const s32 radius = square_root0(wrap_add(wrap_mul(x, x), wrap_mul(y, y)));
    const u32 elevation = ((u32)(ratan2(radius, mem_r32s(local + 8))));
    const s32 height = mem_r16s(G_SIN_COS + (elevation & 0x7FFEu)) >> 9;
    mem_w16(points, 0); mem_w16(points + 2, ((u32)(height)));
    if (height < 6) mem_w16(points + 2, 6);
    const s32 halfWidth = AC3_MAX(3, 11 - (height >> 1));
    mem_w16(points + 4, ((u32)(halfWidth)));
    mem_w16(points + 8, ((u32)(-halfWidth)));
    const u32 angle = ((u32)(bearing)) & 0x3FFFu;
    const s32 sine = mem_r16s(G_SIN_COS + 2 * angle);
    const s32 cosine = mem_r16s(G_SIN_COS + 2 * (angle + 0x1000));
    mem_w16(points + 6, 0); mem_w16(points + 10, 0);
    const s32 originX = (wrap_mul(sine, 3) >> 10) + 160;
    const s32 originY = (wrap_mul(cosine, 3) >> 10) + 120;
    for (u32 i = 0; i < 3; ++i) {
        const u32 point = points + 4 * i;
        const s32 px = mem_r16s(point), py = mem_r16s(point + 2);
        const s32 rotatedX = wrap_add(wrap_mul(cosine, px), wrap_mul(sine, py)) >> 14;
        const s32 rotatedY = wrap_add(wrap_mul(-sine, px), wrap_mul(cosine, py)) >> 14;
        mem_w16(point, ((u32)(wrap_add(rotatedX, originX))));
        mem_w16(point + 2, ((u32)(wrap_add(rotatedY, originY))));
    }
    /* a triangle, its foot towards the target bright */
    HudMarkers *const m = &g_markers;
    m->arrow = 1;
    for (u32 i = 0; i < 3; ++i) m->arrow_at[i] = mem_r32(points + 4 * i);
}

/* 800662B4 */
static void gun_ring_update(void)
{
    
    GUEST_FRAME(frame, 0x80);
    const u32 ring = 0x800C79C8u, headAddress = 0x800BD070u, tailAddress = 0x800BD071u;
    const u32 player = slot(0), matrix = FRAME_AT(frame, 0x10), forward = FRAME_AT(frame, 0x30), rotated = FRAME_AT(frame, 0x40);
    rot_matrix_yxz(player + 24, matrix);
    set_rot_matrix(matrix);
    mem_w32(forward, 0); mem_w32(forward + 4, 0); mem_w32(forward + 8, 22544384);
    apply_rot_matrix_lv(forward, rotated);
    if (!(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) mem_w8(headAddress, mem_r8(headAddress) + 1u);
    if (mem_r8(headAddress) >= 32) mem_w8(headAddress, 0);
    const u32 head = mem_r8(headAddress), position = ring + 16 * head;
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(position + 4 * axis, mem_r32(player + 8 + 4 * axis) + mem_r32(rotated + 4 * axis) + 32u * mem_r32(player + 56 + 4 * axis));
    const u32 relation = mem_r32(0x800C6ED0u + 4 * mem_r8(G_CURRENT_TARGET));
    if (!relation) return;
    const s32 numerator = ((s32)(mem_r32(relation + 4) << 5)), denominator = mem_r32s(G_FAR_DIST);
    if (!denominator) unported(0x800663FCu, "gun ring range division by zero");
    if (denominator == -1 && numerator == ((s32)(0x80000000u)))
        unported(0x80066414u, "gun ring range division overflow");
    const s32 delay = AC3_MIN(31, ((s32)(wrap_div(numerator, denominator).lo)));
    const u32 halfDelay = ((u32)(delay >> 1));
    const u32 textureOffset = (halfDelay & 3) + ((halfDelay & 12) << 4);
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    mem_w8(tailAddress, (head - ((u32)(delay))) & 31);
    rot_matrix_yxz_t(view + 20, matrix);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    const u32 delayedPosition = ring + 16 * mem_r8(tailAddress), point = FRAME_AT(frame, 0x50), screen = FRAME_AT(frame, 0x58);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(point + 2 * axis, ((u32)(wrap_sub(mem_r32s(delayedPosition + 4 * axis), mem_r32s(view + 4 + 4 * axis)) >> 12)));
    set_rot_matrix(matrix); set_trans_matrix(matrix);
    rot_trans_pers(point, screen, FRAME_AT(frame, 0x60), FRAME_AT(frame, 0x64));
    if (mem_r32s(FRAME_AT(frame, 0x64)) < 0 || !(mem_r32(relation) & 0x20)) return;
    g_markers.ring = textureOffset + 0x7E18;
    g_markers.ring_at = dr_pt(mem_r16(screen) - 10u, mem_r16(screen + 2) - 10u);
}

/* 80066A74 */
static u32 hud_ballistic_ticks(s32 height, s32 velocity)
{
    
    s32 travelled = 0;
    u32 ticks = 0;
    while (travelled < height) {
        velocity = wrap_add(velocity, 669);
        travelled = wrap_add(travelled, velocity);
        ++ticks;
    }
    return ticks;
}

/* 80066590 */
static void hud_impact_cue(u32 hud)
{
    
    GUEST_FRAME(frame, 0x70);
    const u32 player = slot(0), target = mem_r8(G_CURRENT_TARGET), scene = mem_r32(G_SCENE);
    s32 height = mem_r32s(hud + 44);
    if (target != 255 && (mem_r16s(scene + 908) == 13 || !(mem_r32(G_SLOT_FLAGS + 4 * target) & 0x400u))) {
        const s32 targetHeight = mem_r32s(slot(target) + 12);
        if (targetHeight >= mem_r32s(player + 12)) height = targetHeight;
    }
    const s32 playerHeight = mem_r32s(player + 12), verticalVelocity = mem_r32s(player + 60);
    const u32 ticks = hud_ballistic_ticks(playerHeight < height ? wrap_sub(height, playerHeight) : 0, wrap_add(verticalVelocity, verticalVelocity >> 1));
    const bool straightVelocity = mem_r8(scene + 938) == 9 || (target_is_lockable() && mem_r8(mem_r32(G_SCENE) + 939) == 9);
    const s32 vx = mem_r32s(player + 56), vz = mem_r32s(player + 64);
    const s32 dx = wrap_mul(straightVelocity ? vx : wrap_add(vx, vx >> 1), ((s32)(ticks)));
    mem_w32(FRAME_AT(frame, 0x40), ((u32)(dx)));
    const s32 dz = wrap_mul(straightVelocity ? vz : wrap_add(vz, vz >> 1), ((s32)(ticks)));
    mem_w32(FRAME_AT(frame, 0x48), ((u32)(dz)));
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40), point = FRAME_AT(frame, 0x10), screen = FRAME_AT(frame, 0x18), matrix = FRAME_AT(frame, 0x20);
    mem_w16(point, ((u32)(wrap_sub(wrap_add(mem_r32s(player + 8), dx), mem_r32s(view + 4)) >> 12)));
    mem_w16(point + 2, ((u32)(wrap_sub(height, mem_r32s(view + 8)) >> 12)));
    mem_w16(point + 4, ((u32)(wrap_sub(wrap_add(mem_r32s(player + 16), dz), mem_r32s(view + 12)) >> 12)));
    rot_matrix_yxz_t(view + 20, matrix);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    set_rot_matrix(matrix); set_trans_matrix(matrix);
    rot_trans_pers(point, screen, FRAME_AT(frame, 0x50), FRAME_AT(frame, 0x54));
    /* the marker: an X and a diamond, as line offsets x0, y0, x1, y1 */
    static const s32 lines[6][4] = { {-10, -10, 10, 10}, {-10, 10, 10, -10},
        {0, -6, 6, 0}, {6, 0, 0, 6}, {0, 6, -6, 0}, {-6, 0, 0, -6} };
    const u32 x = mem_r16(screen), y = mem_r16(screen + 2), rgb = hud_rgb_at(HUD_COLOR);
    for (u32 i = 0; i < 6; ++i) marker_line(rgb, dr_pt(x + (u32)lines[i][0], y + (u32)lines[i][1]), dr_pt(x + (u32)lines[i][2], y + (u32)lines[i][3]));
}

/* 80063E4C */
void hud_markers(u32 hud)
{
    HudMarkers *const m = &g_markers;
    m->lines = m->edges = m->faces = m->letters = m->digits = m->ring = m->arrow = 0;
    if (mem_r32(mem_r32(hud + 52) + 80) & 0x401u) {
        hud_attitude_if_tilted(hud); hud_horizontal_marks();
        const u32 projectionDistance = read_geom_screen();
        hud_view_marker(hud); hud_pitch_ladder(hud);
        set_geom_screen(120); hud_compass(hud); set_geom_screen(((s32)(projectionDistance)));
        hud_view_brackets(hud);
    }
    if (mem_r32(mem_r32(G_WORLD) + 4) & 4u) {
        const u32 target = mem_r8(G_CURRENT_TARGET);
        hud_target_arrow();
        if (target != 255 && !(mem_r32(slot(target)) & 0x40u)) gun_ring_update();
        if (mem_r8(0x800C6D70u) == 1) hud_impact_cue(hud);
    }
    markers_draw();
}
