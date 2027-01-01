/*
 * ports/exe_a/frame_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/frame_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"
#include "logic/tile_sets.h"
#include "logic/map_editor.h"
#include "logic/seat.h"
#include "logic/split.h"
#include "ac3/zone.h"

#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#define WORLD_MARK(i) (hw_stats.world_mark[i] = prof_now())
#define BUILD_MARK(i) (hw_stats.mark[i] = prof_now())
#else
#define BUILD_MARK(i) ((void)0)
#define WORLD_MARK(i) ((void)0)
#endif

#define K_OFFSET_CODE (0xE5000000u)

#define K_BULLET_OFFSET (0x800B09B4u)

#define K_SKY_SLOT (16380)

static u32 draw_env(void) { return split_env(); }

/* the drawing offset from the entry at on (and a word the PS1's packet
 * carried after it: a no-op) */
static u32 draw_offset(u32 at, s32 x, s32 y, u32 packet)
{
    const u32 run = gr_pos();
    dr_state(((u32)y & 0x7FFu) << 11 | (u32)x | K_OFFSET_CODE);
    return dr_link(at, run, packet);
}

/* 80033324 */
void effects_pass(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = mem_r32(G_WORLD);
    set_rot_matrix(w + 76);
    set_trans_matrix(w + 76);
    set_back_color(mem_r32(w + 172), mem_r32(w + 176), mem_r32(w + 180));
    set_color_matrix(w + 140);
    mem_w32(w + 20, trails_draw(mem_r32(w + 16) + 4, mem_r32(w + 20)));
    set_rot_matrix(w + 76);
    set_trans_matrix(w + 76);
    mem_w32(w + 20, effects_draw(mem_r32(w + 16) + 4, mem_r32(w + 20)));
}

/* 800333D8 */
void segments_pass(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = mem_r32(G_WORLD);
    set_rot_matrix(w + 76);
    set_trans_matrix(K_BULLET_OFFSET);
    mem_w32(w + 20, draw_effect_segments_0(mem_r32(w + 16) + 4, mem_r32(w + 20)));
}

/* 8003342C */
void model_pass(void)
{
    
    GUEST_FRAME(f, 544);
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w + 20,
          draw_model_pass(w + 580, mem_r32(w + 16) + 4, mem_r32(w + 20), FRAME_AT(f, 0x10)));
}

/* 8003346C */
void world_pass(void)
{
    
    GUEST_FRAME(f, 328);
    const u32 tiles = FRAME_AT(f, 0x10), half = FRAME_AT(f, 0x128), from = FRAME_AT(f, 0x130);
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    for (u32 k = 0; k < 3; ++k) mem_w16(half + 2 * k, ((u32)(mem_r16s(view + 20 + 2 * k) >> 2)));
    u32 world(void) { return mem_r32(G_WORLD); }
    int ground = GROUND_ALONE;                          /* (the second view goes as the first did) */
    void terrain(u32 pos, bool main) {
        /* view distance (option): far_terrain draws the tiles past the cut */
        const bool beyond = main && g_view_distance;
        const s32 cut = beyond ? AC3_MIN(28673, g_terrain_far - 2048) : 28673;
        const u32 w = world();
        g_terrain_widen = main && g_view_distance ? TERRAIN_GUARD_SCALE : 1.0f;
        if (main) ground = ground_pair(cut, beyond && g_setting[SET_FAR_DETAIL] && !(mem_r32(w) & 0x200u));
        g_ground = ground;
        /* FRAME RATE 60: the tick's own picture needs its tiles too, and then takes the lists as they are */
        GUEST_FRAME(two, 320);
        if (g_ground == GROUND_TWO) {
            const u32 at = FRAME_AT(two, 0x120), turn = FRAME_AT(two, 0x130);
            for (u32 k = 0; k < 3; ++k) { mem_w32(at + 4 * k, (u32)g_tick_view.pos[k] + mem_r32(pos + 4 * k) - mem_r32(view + 4 + 4 * k)); mem_w16(turn + 2 * k, (u32)(g_tick_view.ang[k] >> 2)); }
            g_other_eye.outline = FRAME_AT(two, 0x8);
            terrain_outline(at, turn, view + 28, g_other_eye.outline);
            g_other_eye.origin_x = mem_r32s(0x800BD068u); g_other_eye.origin_z = mem_r32s(0x800BD06Cu);      /* (terrain_tiles.c) */
        }
        if (g_ground != GROUND_AGAIN) terrain_outline(pos, half, view + 28, tiles);
        geom_view_at(w + 76);
        g_terrain_widen = 1.0f;
        g_terrain_near_cut = cut;
        extern int g_second_view;
        g_second_view = !main;
        { ZONE(Z_TERRAIN); mem_w32(w + 20, terrain_draw(w + 580, tiles, mem_r32(w + 16) + 4, mem_r32(w + 20))); }
        g_second_view = 0;
        g_terrain_near_cut = 28673;
        if (main) WORLD_MARK(0);
        if (beyond) { ZONE(Z_FAR); far_terrain(pos, true, cut); }
        g_ground = GROUND_ALONE;
    }
    fog_table_refresh();   /* (VIEW DISTANCE: the fog bands move out with it) */
    if (!(mem_r32(world()) & 0x100u)) terrain(view + 4, true);
    else WORLD_MARK(0);
    WORLD_MARK(1);
    if (mem_r32(world()) & 8u) {
        mem_w32(from, mem_r32(view + 4) + 0x40000000u);
        mem_w32(from + 4, mem_r32(view + 8) - 0xC00000u);
        mem_w32(from + 8, mem_r32(view + 12));
        terrain(from, false);
    }
    u32 w = world();
    if (mem_r32(w) & 4u) {
        mem_w32(w + 20, terrain_draw_modes(mem_r32(w + 16) + 4, mem_r32(w + 20)));
    }
    w = world();
    const u32 map = mem_r32(w + 580);
    { const u32 n = mem_r32(map + 116); if (g_map.on) map_lights(); else if (n)
        mem_w32(w + 20, palette_animate(mem_r32(w + 16) + 4, mem_r32(w + 20), map + 120, ((s32)(n)))); }
    w = world();
    if (!(mem_r32(w) & 0x200u))
        mem_w32(w + 20, sky_copy_strips(mem_r32(w + 16) + 4, mem_r32(w + 20), draw_env(), w + 664));
    w = world();
    const u32 sky = mem_r32(w + 16) + K_SKY_SLOT, p = mem_r32(w + 20);
    WORLD_MARK(2);
    ZONE(Z_SKY);
    const s32 fog_shift = g_haze_shift;
    g_haze_shift = 0;      /* (the sky keeps the PS1's haze: moved out, it came out dark) */
    switch (mem_r16(mem_r32(w + 580) + 2) & 7u) {
    case 1: mem_w32(w + 20, draw_sky(sky, p)); break;
    case 2:
        mem_w32(w + 20, draw_terrain_and_horizon(tiles, sky, p));
        break;
    case 3: mem_w32(w + 20, draw_night_sky(sky, p)); break;
    case 4: mem_w32(w + 20, draw_warp_sky(sky, p)); break;
    default: break;
    }
    g_haze_shift = fog_shift;
}

/* 800337BC */
u32 messages_pass(void)
{
    
    GUEST_FRAME(f, 24);
    messages_frame();
    return 0;
}

/* 800337DC */
void face_pass(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w + 20, face_draw(mem_r32(w + 16), mem_r32(w + 20)));
}

/* 80033AB8 */
void draw_passes(void)
{
    BUILD_MARK(0);
    const u32 w = mem_r32(G_WORLD);
    const u32 env = draw_env();
    u32 p = mem_r32(w + 20);
    const s32 x = mem_r16s(env + 8), y = mem_r16s(env + 10);
    const s32 width = mem_r16s(env + 4), height = mem_r16s(env + 6);
    /* (a hit jolts the picture; the second player's half is not the first's) */
    const u32 jolt[2] = { mem_r32(w + 652), mem_r32(w + 656) };
    if (g_half == HALF_LOWER) { mem_w32(w + 652, 0); mem_w32(w + 656, 0); }
    mem_w16(w + 660, mem_r16(w + 652) + ((u32)(x)));
    /* (In half of a picture the HUD keeps its place in a whole one and is drawn
     * half as large about the picture's upper or lower line: it comes to lie in
     * the half, and whatever is worked out for it stays inside the picture.) */
    const s32 hud_y = g_half ? 256 * (s32)picture_buffer() : y;
    mem_w16(w + 662, mem_r16(w + 654) + ((u32)(hud_y)));
    mem_w16(w + 666, mem_r16(w + 658) + ((u32)(y + (height >> 1))));
    mem_w16(w + 664, mem_r16(w + 656) + ((u32)(x + (width >> 1))));
    mem_w32(w + 652, jolt[0]); mem_w32(w + 656, jolt[1]);
    void bar(u32 bw, u32 bh) {
        const u32 run = gr_pos();
        dr_rect(0x60000000u, 0, (bw & 0xFFFFu) | (bh << 16));
        p = dr_link(mem_r32(mem_r32(G_WORLD) + 16), run, p);
    }
    /* What the jolted picture leaves free at its edges, in black. (In widescreen
     * and in half a picture the HUD, which these belong to in the original, is
     * narrower than the world: they would be lines through it. There they are
     * the world's last, about its middle and jolted as it is.) */
    const s32 free_x = mem_r16s(w + 656), free_y = mem_r16s(w + 658);
    void edge(s32 at_x, s32 at_y, s32 wide, s32 high) {
        const u32 run = gr_pos();
        dr_rect(0x60000000u, dr_pt(at_x - free_x - (width >> 1), at_y - free_y - (height >> 1)), dr_pt(wide, high));
        p = dr_link(mem_r32(mem_r32(G_WORLD) + 16) + 8, run, p);
    }
    if (!g_half && !g_widescreen) {
        if (free_x) bar((u32)free_x, 240);
        if (free_y) bar(((u32)(width)), (u32)free_y);
    } else if (g_half != HALF_LOWER) {
        if (free_x) edge(0, 0, free_x, height);
        if (free_y) edge(0, 0, width, free_y);
    }
    u32 v = mem_r32(G_WORLD);
    if (g_half == HALF_UPPER) {         /* what comes after the HUD, the pause menu, has all of the picture again */
        const u32 run = gr_pos();
        dr_area(0, 256 * (s32)picture_buffer(), 320, 240);
        p = dr_link(mem_r32(v + 16), run, p);
    }
    p = draw_offset(mem_r32(v + 16), x, hud_y, p);
    if (g_half) {                       /* (and the HUD is cut to the half after it was made smaller) */
        const u32 run = gr_pos();
        dr_area(0, hud_y, 320, 240);
        p = dr_link(mem_r32(v + 16) + 4, run, p);
    }
    p = draw_offset(mem_r32(v + 16) + 4, mem_r16s(v + 660), mem_r16s(v + 662), p);
    mem_w32(v + 20, p);
    if (builder_opening()) { builder_title(mem_r32(v + 16), 255); return; }         /* (the loading screen stays until there is something to build on) */
    set_geom_offset(0, 0);
    /* Widescreen (option): the 3D world is projected with X squeezed to 3/4
     * around the screen centre (16:9 field of view in the 4:3 picture); the
     * HUD after it is projected normally and the renderer squeezes it into
     * the middle of the screen, keeping its 4:3 shape. */
    const s32 saved_squeeze = g_view_squeeze, saved_fog = g_haze_shift;
    g_view_squeeze = g_widescreen ? 0xC000 : 0x10000;
    /* where the HUD starts (the renderer squeezes it in widescreen and ends
     * the 3D world's Z buffer use there); HUD WIDTH (option) squeezes it less
     * than the world, so the 4:3 art is drawn a little wider (the radar round) */
    const s32 hud_sq = g_widescreen ? k_hud_squeeze[g_setting[SET_HUD_WIDTH]] : 0x10000;
    /* HUD SIZE (option): smaller about the middle, both ways */
    const s32 size = g_half ? 0x8000 : k_hud_sizes[g_setting[SET_HUD_SIZE]], hud_h = geom.h;
    display_hud_hint(mem_r32(mem_r32(G_WORLD) + 16) & 0x00FFFFFFu, x, hud_y, width, g_half ? 240 : height, g_half ? 0x8000 : (s32)((s64)hud_sq * size >> 16), size,
                     g_half == HALF_UPPER ? hud_y : g_half == HALF_LOWER ? hud_y + 240 : hud_y + height / 2);
    display_view_h(mem_r16s(mem_r32(mem_r32(G_WORLD) + 40) + 36));   /* (the projection: GROUND DETAIL's mip levels) */

    /* view distance (option): the haze moves out with the drawn distance */
    g_haze_shift = g_view_distance ? 2 : 0;   /* (the haze ends where the far mesh does: VIEW_REACH) */
    { ZONE(Z_EFFECTS); effects_pass(); }
    { ZONE(Z_SEGMENTS); segments_pass(); }
    BUILD_MARK(1);
    { ZONE(Z_MODELS); model_pass(); }
    BUILD_MARK(2);
    { ZONE(Z_WORLD); world_pass(); }
    BUILD_MARK(3);
    g_view_squeeze = 0x10000;
    g_haze_shift = 0;
    v = mem_r32(G_WORLD);
    mem_w32(v + 20, draw_offset(mem_r32(v + 16) + K_SKY_SLOT, mem_r16s(v + 664), mem_r16s(v + 666), mem_r32(v + 20)));
    set_geom_offset(160, 120);
    /* the HUD's markers (lock boxes, arrows) are projected from the world: the
     * renderer squeezes the HUD by hud_sq, so they're pre-squeezed by the rest
     * of the world's 3/4 to land on their targets */
    g_view_squeeze = g_half ? (g_widescreen ? 0xC000 : 0x10000) : !g_widescreen || hud_sq == 0xC000 ? 0x10000 :
                      hud_sq == 0x10000 ? 0xC000 : (s32)(0xC0000000u / (u32)hud_sq);
    if (size != 0x10000) geom.h = (s32)(((s64)hud_h << 16) / size);      /* (and so with its size: farther from the middle first) */
    const bool his = g_half == HALF_LOWER;              /* (the second player's: no messages, no faces) */
    if (!his || seat_taken()) {
        seat_turn(his);
        { ZONE(Z_HUD); hud_update(); }
        if (!his) {
            { ZONE(Z_MESSAGES); messages_pass(); }
            { ZONE(Z_FACE); face_pass(); }
        }
        if (!(mem_r32(mem_r32(G_WORLD)) & 1u)) { ZONE(Z_COCKPIT); hud_cockpit(); }
        seat_turn(0);
    }
    if (size != 0x10000) geom.h = hud_h;
    g_view_squeeze = saved_squeeze;
    g_haze_shift = saved_fog;
    BUILD_MARK(4);
}

/* 800339E0 */
void flight_frame(u32 tick, u32 ra, u32 s4)
{
    
    flight_frame_head(ra);
    g_ac3.saved_s0 = tick;
    g_ac3.saved_ra = 0x80033A8Cu;
    g_ac3.saved_s4 = s4;
    smooth_reset();   /* alternate entry does not capture an endpoint */
    { ZONE(Z_TICK); run_tick(tick); }
    { ZONE(Z_VIEW); flight_frame_view(); }
    { ZONE(Z_DRAW); draw_passes(); }
    g_ac3.sp += 32;
}
