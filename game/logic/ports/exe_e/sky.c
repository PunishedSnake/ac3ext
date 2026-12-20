/*
 * ports/exe_e/sky.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/sky.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SKY_STATE (0x800BCF90u)

#define K_SCRATCH (0x1F800000u)
#define K_SKY_WORK (K_SCRATCH + 28)

#define K_CIRCLE (0x800B7104u)

#define K_MASK_OFF (0xE6000000u)
#define K_MASK_ON (0xE6000001u)

#define K_DRAW_MODE (0xE1000220u)

#include "ac3/gs_rec.h"
/* The sky as draw records (ac3/gs_rec.h) instead of packets: g_sky_records
 * (the switch; 0 the packets, linked in guest RAM's place as before).
 * g_sky_emit is how the functions below emit on this call: the one
 * geometry, two ways out (records, or the packets the test builds compare
 * them with: gr_check_packets). horizon.c's bands follow it too. */
int g_sky_records = 0;
int g_sky_emit;
static void rec_state(GsDrawRegister reg, u32 value)
{
    GsRec *r = gr_add();
    r->kind = GR_STATE;
    r->state = (GsDrawState){reg, value};
}
u32 gr_link(u32 ot, u32 start, u32 cursor);
int gr_check_packets(const char *who, u32 first, u32 last, u32 start);

/* 80095CB8 */
u32 sky_points(u32 context, u32 work, s32 count)
{
    
    GUEST_FRAME(frame, 8);
    if (count <= 0) return 0;
    count = AC3_MIN(count, 256);
    const u32 world = mem_r32(G_WORLD);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(world + 44 + 4 * i));
    gte_mtc2(0, 0);
    gte_mtc2(1, 8192);
    const u32 start = mem_r32(context + 4);
    u32 packet = start + 8;
    gte_op(0x486012);
    if (g_sky_emit) rec_state(GS_DRAW_PAGE, K_DRAW_MODE & 0x3fffu);
    else {
        mem_w32(start, (packet & 0xFFFFFFu) | 0x01000000u);
        mem_w32(start + 4, K_DRAW_MODE);
    }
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
    u32 points = 0;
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
        const u32 point = packet + 4 + 8 * points;
        gte_op(0x780010);
        if (g_sky_emit) {   /* a dot (1x1 rectangle: its op from the colour's code) */
            u32 c = gte_mfc2(22);
            if (!(i & 15)) c = (c & ~0xFFu) | ((colour >> 8) & 0xFFu);
            GsRec *r = gr_add();
            r->kind = GR_RECT; r->rect.op = (u8)(c >> 24); r->rect.pad = 0; r->rect.clut = 0;
            r->rect.rgb = c & 0xFFFFFFu; r->rect.xy = screen; r->rect.uv = r->rect.w = r->rect.h = 0;
            drawn++;
            continue;
        }
        mem_w32(point + 4, screen);
        if (++points == 7) {
            mem_w32(packet, ((packet + 60) & 0xFFFFFFu) | 0x0E000000u);
            packet += 60;
            points = 0;
        }
        mem_w32(point, gte_mfc2(22));
        if (!(i & 15)) mem_w8(point, colour >> 8);
    }
    if (g_sky_emit) return drawn;   /* (no caller reads it) */
    if (points) {
        const u32 end = packet + 4 + 8 * points;
        mem_w32(context + 4, end);
        mem_w32(packet, (points << 25) | (end & 0xFFFFFFu));
        return end & 0xFFFFFFu;
    }
    if (packet != start + 8) mem_w32(context + 4, packet);
    return start + 8;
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
    const u32 start = mem_r32(context + 4);
    u32 packet = start;
    gte_op(0x280030);
    s32 remaining = (half_view >> 6) + 2;
    u32 texture = (angle >> 7) - 1u;
    mem_w32(work + 284, gte_mfc2(12));
    mem_w32(work + 288, gte_mfc2(13));
    bool previous_visible = false;
    u32 drawn = 0;   /* (records: quads made; the packets' way compares the cursor) */
    while (remaining-- > 0) {
        angle = (angle + 128) & 0xFFFu;
        project(angle);
        texture = (texture + 1) & 15u;
        gte_op(0x280030);
        const u32 top0 = mem_r32(work + 284), bottom0 = mem_r32(work + 288);
        const u32 u = (texture & 3u) << 6;
        const u32 v = tall ? ((texture << 4) & 64u) : ((texture << 3) & 96u);
        const u32 v1 = v + (tall ? 191u : 159u);
        if (!g_sky_emit) {
            mem_w32(packet + 8, top0);
            mem_w32(packet + 24, bottom0);
            mem_w8(packet + 28, u);
            mem_w8(packet + 12, u);
            mem_w8(packet + 36, u + 63);
            mem_w8(packet + 20, u + 63);
            mem_w8(packet + 21, v + 128);
            mem_w8(packet + 13, v + 128);
            mem_w8(packet + 37, v1);
            mem_w8(packet + 29, v1);
        }
        mem_w32(work + 284, gte_mfc2(12));
        mem_w32(work + 288, gte_mfc2(13));
        const bool visible = AC3_ABS(((s32)(mem_r16s(work + 284)))) + AC3_ABS(((s32)(mem_r16s(work + 288)))) < 361 &&
                             AC3_ABS(((s32)(mem_r16s(work + 286)))) + AC3_ABS(((s32)(mem_r16s(work + 290)))) < 281;
        if (!visible && !previous_visible) {
            if (g_sky_emit ? drawn != 0 : packet != mem_r32(context + 4)) break;
            continue;
        }
        previous_visible = visible;
        if (g_sky_emit) {   /* the band's quad: top and bottom of this column and the next */
            GsRec *r = gr_add();
            GsPoly *q = &r->poly;
            r->kind = GR_POLY; q->op = (u8)(colour >> 24); q->n = 4; q->clut = 0x4ED6; q->tpage = (u16)page;
            q->rgb[0] = q->rgb[1] = q->rgb[2] = q->rgb[3] = colour & 0xFFFFFFu;
            q->xy[0] = top0; q->xy[1] = mem_r32(work + 284); q->xy[2] = bottom0; q->xy[3] = mem_r32(work + 288);
            q->uv[0] = (u16)(u | (v + 128) << 8); q->uv[1] = (u16)((u + 63) | (v + 128) << 8);
            q->uv[2] = (u16)(u | v1 << 8); q->uv[3] = (u16)((u + 63) | v1 << 8);
            drawn++;
            continue;
        }
        mem_w32(packet, ((packet + 40) & 0xFFFFFFu) | 0x09000000u);
        mem_w32(packet + 4, colour);
        mem_w16(packet + 14, 0x4ED6);
        mem_w16(packet + 22, page);
        mem_w32(packet + 16, mem_r32(work + 284));
        mem_w32(packet + 32, mem_r32(work + 288));
        packet += 40;
    }
    if (g_sky_emit) {
        if (drawn && page == 89) rec_state(GS_DRAW_PAGE, K_DRAW_MODE & 0x3fffu);
        return drawn;   /* (draw_sky does not read it) */
    }
    u32 result = 89;
    if (packet != mem_r32(context + 4)) {
        if (page == 89) {
            const u32 mode = packet;
            packet += 8;
            result = (packet & 0xFFFFFFu) | 0x01000000u;
            mem_w32(mode, result);
            mem_w32(mode + 4, K_DRAW_MODE);
        }
        mem_w32(context + 4, packet);
    }
    return result;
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
    if (colour >= 0 && g_sky_emit) {   /* the whole screen in one colour */
        const u32 c = ((u32)(colour)) | 0x60000000u;
        GsRec *r = gr_add();
        r->kind = GR_RECT; r->rect.op = (u8)(c >> 24); r->rect.pad = 0; r->rect.clut = 0; r->rect.rgb = c & 0xFFFFFFu;
        r->rect.xy = mem_r32(work + 232); r->rect.uv = 0; r->rect.w = 0x140; r->rect.h = 0xF0;
    } else if (colour >= 0) {
        const u32 packet = mem_r32(context + 4);
        mem_w32(packet, ((packet + 16) & 0xFFFFFFu) | 0x03000000u);
        mem_w32(packet + 4, ((u32)(colour)) | 0x60000000u);
        mem_w32(packet + 12, 0x00F00140u);
        mem_w32(packet + 8, mem_r32(work + 232));
        mem_w32(context + 4, packet + 16);
    }
    if (stars) sky_points(context, work, stars);
}

/* the sky's geometry and colours (both ways out) */
static void sky_prepare(void)
{
    horizon_view_setup(K_SCRATCH, K_SKY_WORK);
    mem_w32(K_SKY_WORK + 368, mem_r16s(mem_r32(G_SCENE) + 908) == 6 ? 1 : 0);
    horizon_colours(K_SCRATCH, K_SKY_WORK);
    horizon_project(K_SKY_WORK, ((s32)(horizon_boundaries(K_SCRATCH, K_SKY_WORK))));
    horizon_clip_codes(K_SKY_WORK);
}
static void sky_shapes(void)
{
    horizon_draw(K_SCRATCH, K_SKY_WORK);
    if (mem_r16(mem_r32(mem_r32(G_WORLD) + 580) + 2) & 0x200u) sky_cylinder(K_SCRATCH, K_SKY_WORK);
}
/* the packets from packet (not linked): the chain's last packet */
static u32 sky_packets(u32 ot, u32 packet)
{
    mem_w32(K_SCRATCH, ot);
    mem_w32(K_SCRATCH + 4, packet + 8);
    sky_shapes();
    const u32 mask = (mem_r32(K_SKY_WORK + 360) & 4u) ? K_MASK_ON : K_MASK_OFF;
    u32 tail = packet;
    if (mem_r32(K_SCRATCH + 4) == packet + 8) {
        mem_w32(packet, 0x01000000u);
        mem_w32(packet + 4, mask);
    } else {
        mem_w32(packet, ((packet + 8) & 0xFFFFFFu) | 0x01000000u);
        mem_w32(packet + 4, K_MASK_ON);
        tail = mem_r32(K_SCRATCH + 4);
        mem_w32(tail, 0x01000000u);
        mem_w32(tail + 4, mask);
    }
    return tail;
}

/* 800957A4 */
u32 draw_sky(u32 ot, u32 packet)
{
    GUEST_FRAME(frame, 40);
    mem_w32(K_SCRATCH, ot);
    mem_w32(K_SCRATCH + 4, packet + 8);
    sky_prepare();
    if (g_sky_records) {
        /* the same as the packets: the mask on, the shapes, the mask as the
         * sky asks (only the mask word when nothing is drawn) */
        const u32 start = gr_pos();
        g_sky_emit = 1;
        const u32 mask = !!(mem_r32(K_SKY_WORK + 360) & 4u);
        const u32 first = gr_pos();
        rec_state(GS_DRAW_MASK, 1);
        sky_shapes();
        if (gr_pos() == first + 1) { GsRec *r = gr_at(first); r->state.value = mask; }
        else rec_state(GS_DRAW_MASK, mask);
        g_sky_emit = 0;
#ifdef AC3_TEST_SCRIPT
        /* the packets' way from the same geometry, built where the records
         * leave the packet area unused and not linked: the same records? */
        {
            const u32 keep = mem_r32(K_SCRATCH + 4);
            const u32 tail = sky_packets(ot, packet);
            gr_check_packets("sky", packet, tail, start);
            mem_w32(K_SCRATCH + 4, keep);
        }
#endif
        const u32 end = gr_link(ot, start, packet);
        mem_w32(K_SCRATCH + 4, end);
        mem_w32(mem_r32(K_SKY_STATE) + 1480, 0);
        return end;
    }
    const u32 tail = sky_packets(ot, packet);
    ot_link_chain(ot, packet, tail);
    mem_w32(K_SCRATCH + 4, tail + 8);
    mem_w32(mem_r32(K_SKY_STATE) + 1480, 0);
    return mem_r32(K_SCRATCH + 4);
}
