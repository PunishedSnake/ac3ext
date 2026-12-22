/*
 * ports/exe_e/sky.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/sky.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_SKY_STATE (0x800BCF90u)

#define K_SCRATCH (0x1F800000u)
#define K_SKY_WORK (K_SCRATCH + 28)

#define K_CIRCLE (0x800B7104u)

#define K_MASK_OFF (0xE6000000u)
#define K_MASK_ON (0xE6000001u)

#define K_DRAW_MODE (0xE1000220u)

/* 80095CB8: count stars, a dot each. Returns how many are in the picture. */
u32 sky_points(u32 context, u32 work, s32 count)
{
    
    GUEST_FRAME(frame, 8);
    if (count <= 0) return 0;
    count = AC3_MIN(count, 256);
    const u32 world = mem_r32(G_WORLD);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(world + 44 + 4 * i));
    gte_mtc2(0, 0);
    gte_mtc2(1, 8192);
    gte_op(0x486012);
    dr_state(K_DRAW_MODE);
    GsRec *stars = dr_dots();
    u32 drawn = 0;
    const u32 samples = mem_r32(K_SKY_STATE);
    const s32 fade = 32 * (128 - ((s32)(mem_r8(mem_r32(world + 616) + 19))));
    const u32 x = 0u - gte_mfc2(25), y = 0u - gte_mfc2(26), z = 0u - gte_mfc2(27);
    gte_ctc2(21, 96);
    gte_ctc2(22, 112);
    gte_ctc2(23, 128);
    gte_mtc2(6, 0x6A807060u);
    gte_mtc2(8, ((u32)(fade)));
    mem_w32(work + 344, x);
    mem_w32(work + 348, y);
    gte_op(0x780010);
    mem_w32(work + 352, z);
    mem_w16(work, (x & 0x1FFFu) - 4096u);
    mem_w16(work + 2, (y & 0x1FFFu) - 4096u);
    mem_w16(work + 4, (z & 0x1FFFu) - 4096u);
    const u32 colour = gte_mfc2(22);
    gte_mtc2(6, colour);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(world + 76 + 4 * i));
    gte_ctc2(5, 0);
    gte_ctc2(6, 0);
    gte_ctc2(7, 8192);
    for (s32 i = 0; i < count; ++i) {
        gte_mtc2(0, mem_r32(work));
        gte_mtc2(1, mem_r32(work + 4));
        const s32 sample = mem_r32s(samples + 4u * ((u32)(i)));
        gte_op(0x180001);
        mem_w16(work, ((mem_r16(work + 344) + ((u32)(sample))) & 0x1FFFu) - 4096u);
        mem_w16(work + 2, ((mem_r16(work + 348) + ((u32)(sample >> 8))) & 0x1FFFu) - 4096u);
        mem_w16(work + 4, ((mem_r16(work + 352) + ((u32)(sample >> 16))) & 0x1FFFu) - 4096u);
        const u32 screen = gte_mfc2(14);
        const s32 depth = ((s32)(gte_mfc2(19)));
        if (AC3_ABS(((s32)(screen)) >> 16) >= 121 ||
            AC3_ABS(((s32)(((s16)(screen))))) >= 161) continue;
        const s32 distance = AC3_ABS(depth - 8192);
        if (distance > 4096) continue;
        gte_mtc2(8, ((u32)(distance)));
        gte_op(0x780010);
        u32 dot = gte_mfc2(22);   /* (its code: 0x68 to 0x6A, a rectangle of one texel) */
        if (!(i & 15)) dot = (dot & ~0xFFu) | ((colour >> 8) & 0xFFu);
        dr_dot(stars, dot, screen);
        drawn++;
    }
    return drawn;
}

/* 80095930 */
u32 sky_cylinder(u32 context, u32 work)
{
    
    GUEST_FRAME(frame, 40);
    const u32 world = mem_r32(G_WORLD), sky = mem_r32(world + 616);
    const u32 settings = mem_r32(sky + 4), colour_word = mem_r32(sky + 24);
    const bool tall = settings & 1u;
    const s32 height = wrap_sub(((s32)(settings)) >> 16, mem_r32s(context + 12));
    const s32 fade = wrap_sub(height, 4000) >> 3;
    if (fade >= 4096) return 0;
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(world + 76 + 4 * i));
    for (u32 i = 5; i < 8; ++i) gte_ctc2(i, 0);
    const u32 page = colour_word >> 24 ? 89u : 57u;
    gte_mtc2(8, ((u32)(fade)));
    for (u32 i = 21; i <= 23; ++i) gte_ctc2(i, 0);
    gte_mtc2(6, (colour_word & 0xFFFFFFu) | 0x2E000000u);
    gte_op(0x780010);
    s32 half_diagonal = 200;
    if (g_gte_x_squeeze != 0x10000 && g_gte_x_squeeze > 0) half_diagonal = ((s32)(200LL * 0x10000 / g_gte_x_squeeze)) + 1;
    const s32 half_view = ratan2_lib(half_diagonal, mem_r16s(context + 26));
    u32 angle = ((u32)((mem_r16s(context + 22) >> 2) - half_view)) & 0xF80u;
    const u32 colour = gte_mfc2(22);
    const s32 half_height = tall ? 6144 : 3072;
    mem_w16(work + 278, ((u32)(wrap_sub(height, half_height) >> 2)));
    mem_w16(work + 282, ((u32)(wrap_add(height, half_height) >> 2)));
    void project(u32 at_angle) {
        const u32 x = mem_r16(K_CIRCLE + 4 * at_angle) << 2;
        mem_w16(work + 280, x);
        mem_w16(work + 276, x);
        const u32 z = ((u32)(mem_r16s(K_CIRCLE + 4 * at_angle + 2))) << 2;
        gte_mtc2(0, mem_r32(work + 276));
        gte_mtc2(2, mem_r32(work + 280));
        gte_mtc2(1, z);
        gte_mtc2(3, z);
    }
    project(angle);
    gte_mtc2(4, 0);
    gte_mtc2(5, 0);
    gte_op(0x280030);
    s32 remaining = (half_view >> 6) + 2;
    u32 texture = (angle >> 7) - 1u;
    mem_w32(work + 284, gte_mfc2(12));
    mem_w32(work + 288, gte_mfc2(13));
    bool previous_visible = false;
    u32 drawn = 0;
    while (remaining-- > 0) {
        angle = (angle + 128) & 0xFFFu;
        project(angle);
        texture = (texture + 1) & 15u;
        gte_op(0x280030);
        const u32 top0 = mem_r32(work + 284), bottom0 = mem_r32(work + 288);
        const u32 u = (texture & 3u) << 6;
        const u32 v = tall ? ((texture << 4) & 64u) : ((texture << 3) & 96u);
        const u32 v1 = v + (tall ? 191u : 159u);
        mem_w32(work + 284, gte_mfc2(12));
        mem_w32(work + 288, gte_mfc2(13));
        const bool visible = AC3_ABS(((s32)(mem_r16s(work + 284)))) + AC3_ABS(((s32)(mem_r16s(work + 288)))) < 361 &&
                             AC3_ABS(((s32)(mem_r16s(work + 286)))) + AC3_ABS(((s32)(mem_r16s(work + 290)))) < 281;
        if (!visible && !previous_visible) {
            if (drawn) break;
            continue;
        }
        previous_visible = visible;
        /* top and bottom of this column and the next */
        GsPoly *q = dr_poly(colour);
        dr_xy4(q, top0, mem_r32(work + 284), bottom0, mem_r32(work + 288));
        dr_tex(q, u | (v + 128) << 8 | 0x4ED60000u, (u + 63) | (v + 128) << 8 | page << 16, u | v1 << 8, (u + 63) | v1 << 8);
        drawn++;
    }
    if (drawn && page == 89) dr_state(K_DRAW_MODE);
    return drawn;
}

/* 80095074 */
void horizon_draw(u32 context, u32 work)
{
    
    GUEST_FRAME(frame, 40);
    const u32 world = mem_r32(G_WORLD);
    s32 stars = (mem_r16(mem_r32(world + 580) + 2) & 0x100u) ? mem_r8(mem_r32(world + 616) + 28) + 1 : 0;
    const u32 mask = ((u32)(mem_r16s(work + 40)));
    if (mask) {
        if (mask & 1u) horizon_flat_band(context, work, 0);
        if (mask & 3u) horizon_shaded_band(context, work, 1);
        if (mask & 6u) horizon_shaded_band(context, work, 2);
        if (stars) sky_points(context, work, stars);
        if (mask & 12u) horizon_shaded_band(context, work, 3);
        if (mask & 8u) {
            if (mem_r32(work + 368)) {
                mem_w32(work + 264, mem_r32(work + 268));
                horizon_shaded_band(context, work, 4);
            } else horizon_flat_band(context, work, 4);
        }
        if ((mask & 16u) && mem_r32(work + 364)) horizon_flat_band(context, work, 5);
        return;
    }
    s32 colour;
    const s32 angle = ((s32)(((u32)(ratan2_lib(mem_r32s(context + 12), 32767))) << 2));
    if (angle < mem_r16s(context + 20)) colour = mem_r32s(work + 248);
    else {
        stars = 0;
        if (wrap_neg(mem_r32s(context + 12)) < mem_r32s(work + 272))
            colour = mem_r32(work + 364) ? mem_r32s(work + 268) : -1;
        else colour = mem_r32s(work + 264);
    }
    if (colour >= 0) dr_rect((u32)colour | 0x60000000u, mem_r32(work + 232), 0x00F00140u);   /* the whole screen in one */
    if (stars) sky_points(context, work, stars);
}

/* The sky's shapes between the mask bit on and the mask as the sky asks
 * (only that when nothing is drawn): from mask_open to mask_close. */
u32 sky_mask_open(void)
{
    const u32 run = gr_pos();
    dr_state(K_MASK_ON);
    return run;
}
void sky_mask_close(u32 run, u32 set)
{
    const u32 word = set ? K_MASK_ON : K_MASK_OFF;
    if (gr_pos() == run + 1) gr_drop(run);
    dr_state(word);
}

/* 800957A4 */
u32 draw_sky(u32 ot, u32 packet)
{
    GUEST_FRAME(frame, 40);
    mem_w32(K_SCRATCH, ot);
    horizon_view_setup(K_SCRATCH, K_SKY_WORK);
    mem_w32(K_SKY_WORK + 368, mem_r16s(mem_r32(G_SCENE) + 908) == 6 ? 1 : 0);
    horizon_colours(K_SCRATCH, K_SKY_WORK);
    horizon_project(K_SKY_WORK, ((s32)(horizon_boundaries(K_SCRATCH, K_SKY_WORK))));
    horizon_clip_codes(K_SKY_WORK);
    const u32 run = sky_mask_open();
    horizon_draw(K_SCRATCH, K_SKY_WORK);
    if (mem_r16(mem_r32(mem_r32(G_WORLD) + 580) + 2) & 0x200u) sky_cylinder(K_SCRATCH, K_SKY_WORK);
    sky_mask_close(run, mem_r32(K_SKY_WORK + 360) & 4u);
    packet = dr_link(ot, run, packet);
    mem_w32(mem_r32(K_SKY_STATE) + 1480, 0);
    return packet;
}
