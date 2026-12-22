/*
 * ports/exe_a/frame_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/frame_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
extern int g_far_tiles;
#include "ac3/zone.h"

#define K_PRIMS_PTR (0x800BCE58u)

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

static u32 draw_env(void)
{ return mem_r32(mem_r32(K_PRIMS_PTR) + 4116 * mem_r32(mem_r32(G_SCENE) + 4)); }

static void offset_packet(u32 p, u32 at, s32 x, s32 y)
{
    mem_w32(p + 4, (((u32)(y)) << 11) | ((u32)(x)) | K_OFFSET_CODE);
    mem_w32(p + 8, 0);
    mem_w32(p, 0x02000000u);
    ot_link(at, p);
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
    void terrain(u32 pos, bool main) {
        g_terrain_widen = main && g_view_distance ? TERRAIN_GUARD_SCALE : 1.0f;
        terrain_outline(pos, half, view + 28, tiles);
        const u32 w = world();
        for (u32 k = 0; k < 8; ++k) gte_ctc2(k, mem_r32(w + 76 + 4 * k));
        /* view distance (option): far_terrain draws the tiles past the cut */
        const u32 rings = main ? (u32)g_view_distance : 0u;
        const s32 cut = rings ? AC3_MIN(28673, g_terrain_far - 2048) : 28673;
        g_terrain_widen = 1.0f;
        g_terrain_near_cut = cut;
        /* terrain fade (option): the renderer fades tiles in near the cut */
        if (main) display_terrain_fade(g_terrain_fade ? cut : 0);   /* (into the far tiles or mesh behind) */
        gte_terrain_tag = main;
        extern int g_second_view;
        g_second_view = !main;
        { ZONE(Z_TERRAIN); mem_w32(w + 20, terrain_draw(w + 580, tiles, mem_r32(w + 16) + 4, mem_r32(w + 20))); }
        gte_terrain_tag = 0;
        g_second_view = 0;
        g_terrain_near_cut = 28673;
        if (main) WORLD_MARK(0);
        if (rings) { ZONE(Z_FAR); far_terrain(pos, rings, cut); }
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
        gte_terrain_tag = 1;
        mem_w32(w + 20, terrain_draw_modes(mem_r32(w + 16) + 4, mem_r32(w + 20)));
        gte_terrain_tag = 0;
    }
    w = world();
    const u32 map = mem_r32(w + 580);
    { const u32 n = mem_r32(map + 116); if (n)
        mem_w32(w + 20, palette_animate(mem_r32(w + 16) + 4, mem_r32(w + 20), map + 120, ((s32)(n)))); }
    w = world();
    if (!(mem_r32(w) & 0x200u))
        mem_w32(w + 20, sky_copy_strips(mem_r32(w + 16) + 4, mem_r32(w + 20), draw_env(), w + 664));
    w = world();
    const u32 sky = mem_r32(w + 16) + K_SKY_SLOT, p = mem_r32(w + 20);
    WORLD_MARK(2);
    ZONE(Z_SKY);
    const s32 fog_shift = gte_fog_shift;
    gte_fog_shift = 0;      /* (the sky keeps the PS1's haze: moved out, it came out dark) */
    switch (mem_r16(mem_r32(w + 580) + 2) & 7u) {
    case 1: mem_w32(w + 20, draw_sky(sky, p)); break;
    case 2:
        gte_terrain_tag = 1;
        mem_w32(w + 20, draw_terrain_and_horizon(tiles, sky, p));
        gte_terrain_tag = 0;
        break;
    case 3: mem_w32(w + 20, draw_night_sky(sky, p)); break;
    case 4: mem_w32(w + 20, draw_warp_sky(sky, p)); break;
    default: break;
    }
    gte_fog_shift = fog_shift;
}

/* 800337BC */
u32 messages_pass(void)
{
    
    GUEST_FRAME(f, 24);
    messages_frame();
    return 0;
}

extern int g_fx_records, g_native_links, g_flight_links;
u32 gr_stage_open(void);
void gr_stage_close(u32 cursor);

/* 800337DC */
void face_pass(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w + 20, face_draw(mem_r32(w + 16), mem_r32(w + 20)));
}

/* 1 (native_batch +16384): the flight frame alone built in the stage and
 * drawn from records, native links on while it is built (they are off
 * everywhere else: gpu_hooks.c) */
int g_flight_records;

/* 80033AB8 */
void draw_passes(void)
{
    BUILD_MARK(0);
    const int previous_links = g_flight_links, previous_native = g_native_links;
    g_flight_links = 1;
    if (g_flight_records) g_native_links = 1;
    
    const u32 w = mem_r32(G_WORLD);
    const u32 env = draw_env();
    /* The whole frame's drawing as draw records (g_fx_records): every packet
     * of it is built in the stage (EE memory, logic/draw_records.c) and read
     * as records when it closes, at the end; the frame's packet cursor then
     * goes on where it was. 0: packets in guest RAM, linked as before. */
    const int staged = g_fx_records && g_native_links;
    const u32 guest_cursor = mem_r32(w + 20);
    if (staged) mem_w32(w + 20, gr_stage_open());
    u32 p = mem_r32(w + 20);
    const s32 x = mem_r16s(env + 8), y = mem_r16s(env + 10);
    const s32 width = mem_r16s(env + 4), height = mem_r16s(env + 6);
    mem_w16(w + 660, mem_r16(w + 652) + ((u32)(x)));
    mem_w16(w + 662, mem_r16(w + 654) + ((u32)(y)));
    mem_w16(w + 666, mem_r16(w + 658) + ((u32)(y + (height >> 1))));
    mem_w16(w + 664, mem_r16(w + 656) + ((u32)(x + (width >> 1))));
    void bar(u32 bw, u32 bh) {
        mem_w8(p + 3, 3);
        mem_w8(p + 7, 0x60);
        mem_w8(p + 4, 0);
        mem_w8(p + 5, 0);
        mem_w8(p + 6, 0);
        mem_w16(p + 8, 0);
        mem_w16(p + 10, 0);
        mem_w16(p + 12, bw);
        mem_w16(p + 14, bh);
        const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
        ot_link(ot, p);
        p += 16;
    }
    if (mem_r16s(w + 656)) bar(mem_r16(mem_r32(G_WORLD) + 656), 240);
    if (mem_r16s(mem_r32(G_WORLD) + 658)) bar(((u32)(width)), mem_r16(mem_r32(G_WORLD) + 658));
    u32 v = mem_r32(G_WORLD);
    mem_w32(v + 20, p);
    offset_packet(p, mem_r32(v + 16), x, y);
    v = mem_r32(G_WORLD);
    mem_w32(v + 20, p + 12);
    offset_packet(p + 12, mem_r32(v + 16) + 4, mem_r16s(v + 660), mem_r16s(v + 662));
    mem_w32(v + 20, p + 24);
    set_geom_offset(0, 0);
    /* Widescreen (option): the 3D world is projected with X squeezed to 3/4
     * around the screen centre (16:9 field of view in the 4:3 picture); the
     * HUD after it is projected normally and the renderer squeezes it into
     * the middle of the screen, keeping its 4:3 shape. */
    const s32 saved_squeeze = g_gte_x_squeeze, saved_fog = gte_fog_shift;
    g_gte_x_squeeze = gte_widescreen_on ? 0xC000 : 0x10000;
    /* where the HUD starts (the renderer squeezes it in widescreen and ends
     * the 3D world's Z buffer use there); HUD WIDTH (option) squeezes it less
     * than the world, so the 4:3 art is drawn a little wider (the radar round) */
    const s32 hud_sq = gte_widescreen_on ? k_hud_squeeze[g_setting[SET_HUD_WIDTH]] : 0x10000;
    display_hud_hint(mem_r32(mem_r32(G_WORLD) + 16) & 0x00FFFFFFu, x, y, width, height, hud_sq);
    display_view_h(mem_r16s(mem_r32(mem_r32(G_WORLD) + 40) + 36));   /* (the projection: GROUND DETAIL's mip levels) */

    /* view distance (option): the haze moves out with the drawn distance */
    gte_fog_shift = g_view_distance ? g_view_distance + 1 : 0;   /* (the haze ends where the far mesh does: 4x, 8x, 16x) */
    { ZONE(Z_EFFECTS); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); effects_pass(); ZONE_PACKETS(Z_EFFECTS, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    { ZONE(Z_SEGMENTS); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); segments_pass(); ZONE_PACKETS(Z_SEGMENTS, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    BUILD_MARK(1);
    { ZONE(Z_MODELS); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); model_pass(); ZONE_PACKETS(Z_MODELS, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    BUILD_MARK(2);
    { ZONE(Z_WORLD); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); world_pass(); ZONE_PACKETS(Z_WORLD, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    BUILD_MARK(3);
    g_gte_x_squeeze = 0x10000;
    gte_fog_shift = 0;
    v = mem_r32(G_WORLD);
    const u32 q = mem_r32(v + 20);
    offset_packet(q, mem_r32(v + 16) + K_SKY_SLOT, mem_r16s(v + 664), mem_r16s(v + 666));
    mem_w32(v + 20, q + 12);
    set_geom_offset(160, 120);
    /* the HUD's markers (lock boxes, arrows) are projected from the world: the
     * renderer squeezes the HUD by hud_sq, so they're pre-squeezed by the rest
     * of the world's 3/4 to land on their targets */
    g_gte_x_squeeze = !gte_widescreen_on || hud_sq == 0xC000 ? 0x10000 :
                      hud_sq == 0x10000 ? 0xC000 : (s32)(0xC0000000u / (u32)hud_sq);
    { ZONE(Z_HUD); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); hud_update(); ZONE_PACKETS(Z_HUD, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    { ZONE(Z_MESSAGES); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); messages_pass(); ZONE_PACKETS(Z_MESSAGES, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    { ZONE(Z_FACE); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); face_pass(); ZONE_PACKETS(Z_FACE, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    if (!(mem_r32(mem_r32(G_WORLD)) & 1u)) { ZONE(Z_COCKPIT); const u32 pk0 = mem_r32(mem_r32(G_WORLD) + 20); hud_cockpit(); ZONE_PACKETS(Z_COCKPIT, pk0, mem_r32(mem_r32(G_WORLD) + 20)); }
    g_gte_x_squeeze = saved_squeeze;
    gte_fog_shift = saved_fog;
    BUILD_MARK(4);
    if (staged) {
        gr_stage_close(mem_r32(mem_r32(G_WORLD) + 20));
        mem_w32(mem_r32(G_WORLD) + 20, guest_cursor);
    }
    g_flight_links = previous_links;
    g_native_links = previous_native;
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
