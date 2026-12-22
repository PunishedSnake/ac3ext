/*
 * ports/exe_d/effects_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/effects_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_SCRATCH (0x1F800000u)

#define K_OT (K_SCRATCH + 0x00)

#define K_PACKETS (K_SCRATCH + 0x04)

#define K_EYE (K_SCRATCH + 0x08)

#define K_EYE_ANGLES (K_SCRATCH + 0x14)

#define K_EYE_H (K_SCRATCH + 0x1A)

#define K_WORK (K_SCRATCH + 0x1C)

static const u32 wColour = 0x00;

static const u32 wRadius = 0x04;

static const u32 wFlag = 0x08;

static const u32 wEntry = 0x0C;

static const u32 wRelative = 0x10;

static const u32 wScreen = 0x18;

static const u32 wInnerXY = 0x1C;

static const u32 wOuterXY = 0x20;

static const u32 wCircle = 0x24;

static const u32 wMaskOff = 0x78;

static const u32 wFirstInner = 0x7C;

static const u32 wFirstOuter = 0x80;

static const u32 wFirstFlag = 0x84;

static const u32 wViewRotation = 0x88;

static const u32 wMatrix = 0xA8;

static const u32 wAngles = 0xC8;

static const u32 wScale = 0xD0;

static const u32 lAge = 0x00, lLife = 0x02, lPosition = 0x04, lAngles = 0x10, lType = 0x14, lSize = 0x16;

#define K_FX (0x800BCF90u)

#define K_FX_FLAGS (1480)

#define K_AREA (0x800BCEB0u)

#define K_TRIG (0x800B7104u)

#define K_WEATHER (0x800B4388u)

#define K_LIGHT_DRAWERS (0x800B4400u)

#define K_FLARE_TABLE (0x800B440Cu)

#define K_RTPS (0x180001u)
#define K_RTPT (0x280030u)
#define K_DPCS (0x780010u)

#define K_ROTATE (0x486012u)

#define K_ROTATE_MOVE (0x480012u)

static s32 iabs(s32 v)
{ return v < 0 ? -v : v; }

static s32 trunc12(s32 v)
{ return (v < 0 ? v + 0xFFF : v) >> 12; }

static s32 trunc13(s32 v)
{ return (v < 0 ? v + 0x1FFF : v) >> 13; }

static s32 trunc2(s32 v)
{ return (v < 0 ? v + 3 : v) >> 2; }

static u32 grey(u32 level)
{ return level | (level << 8) | (level << 16); }

static u32 depth_entry(s32 sz)
{
    s32 d = (sz >> 3) - 12;
    if (d >= 4095) d = 4094;
    else if (d < 0) d = 0;
    return mem_r32(K_OT) + 4 * ((u32)(d));
}

/* the records from run on at entry */
static void link_run(u32 entry, u32 run)
{ mem_w32(K_PACKETS, dr_link(entry, run, mem_r32(K_PACKETS))); }

static bool relative_position(u32 light, u32 work)
{
    for (u32 k = 0; k < 3; ++k) {
        const s32 d = (mem_r32s(light + lPosition + 4 * k) - mem_r32s(K_EYE + 4 * k)) >> 12;
        mem_w16(work + wRelative + 2 * k, ((u32)(d)));
        if (iabs(d) > 0x7FFF) return false;
    }
    return true;
}

static s32 age_level(s32 age, s32 life)
{ return (life >> 1) < age ? 72 * (life - age) / life : 36; }

static u32 disc_shift(s32 radius)
{ return radius < 5 ? 3u : radius < 10 ? 2u : radius < 44 ? 1u : 0u; }

static void load_rotation(u32 src)
{
    for (u32 k = 0; k < 5; ++k) gte_ctc2(k, mem_r32(src + 4 * k));
}

static void load_rotation_translation(u32 src)
{
    for (u32 k = 0; k < 8; ++k) gte_ctc2(k, mem_r32(src + 4 * k));
}

/* 80085204 */
u32 effects_draw(u32 ot, u32 packets)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_OT, ot);
    mem_w32(K_PACKETS, packets);
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    mem_w32(K_EYE + 0, mem_r32(view + 4));
    mem_w32(K_EYE + 4, mem_r32(view + 8));
    mem_w32(K_EYE + 8, mem_r32(view + 12));
    mem_w16(K_EYE_ANGLES + 0, mem_r16(view + 20));
    mem_w16(K_EYE_ANGLES + 2, mem_r16(view + 22));
    mem_w16(K_EYE_ANGLES + 4, mem_r16(view + 24));
    mem_w16(K_EYE_H, mem_r16(view + 36));
    if ((mem_r32(view + 80) & 0x870u) || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {
        const u32 fx = mem_r32(K_FX);
        mem_w32(fx + K_FX_FLAGS, mem_r32(fx + K_FX_FLAGS) | 1u);
    }
    const s32 sun = mem_r16s(mem_r32(mem_r32(G_WORLD) + 580) + 108);
    {   /* (Re-Sublimation: the far land's haze toward the sun, far_mesh.c) */
        const u32 rec = mem_r32(K_FX) + K_FX_FLAGS;
        far_mesh_sun(mem_r16s(rec + 8), mem_r16s(rec + 10), mem_r16s(rec + 12), mem_r32(mem_r32(mem_r32(G_WORLD) + 580) + 112), sun != 0);
        display_sun(mem_r32(mem_r32(G_WORLD) + 16) & 0x00FFFFFFu, 0, 0, 0);   /* (LIGHT SHAFTS: none until sun_flare finds it) */
    }
    if (sun) {
        const u32 rec = mem_r32(K_FX) + K_FX_FLAGS;
        sun_flare(rec, sun, -mem_r32s(mem_r32(K_AREA) + 4));
        const u32 world = mem_r32(G_WORLD);
        { const u32 colour = mem_r32(mem_r32(world + 580) + 112); if (colour) {
            if (mem_r16s(mem_r32(G_SCENE) + 910) == 25 && mem_r32(mem_r32(world + 40) + 80) == 2)
                mem_w32(rec, mem_r32(rec) | 4u);
            else
                sun_disc(rec, colour);
        } }
    }
    if (mem_r8(mem_r32(mem_r32(G_WORLD) + 580) + 110)) draw_cloud_layers();
    const u32 weather = mem_r8(mem_r32(mem_r32(G_WORLD) + 580) + 111);
    if (weather > 0 && weather < 6)
        call_by_address(mem_r32(K_WEATHER + 4 * (weather - 1)), "a weather effect", 0, weather, 0, 0);
    particle_spray_draw(mem_r32(K_FX) + 0x600);
    const u32 left = particle_meshes_draw(mem_r32(K_FX) + 0x1098);
    lights_draw(mem_r32(K_FX) + 0x33C0, left);
    draw_muzzle(mem_r32(K_FX) + 0x3948);
    draw_effect_segments_1(mem_r32(K_FX) + 0x3964);
    if (mem_r8(mem_r32(G_SCENE) + 933) || (mem_r32(mem_r32(mem_r32(G_WORLD) + 40) + 80) & 0x200u))
        draw_view_filters(K_SCRATCH);
    return mem_r32(K_PACKETS);
}

/* 8008B048 */
u32 lights_draw(u32 bank, u32 v0)
{
    
    GUEST_FRAME(f, 0x28);
    u32 live = mem_r32(bank);
    if (!live) return v0;
    for (u32 k = 0; k < 32; ++k) {
        const u32 s = mem_r16(K_TRIG + 0x200 * k);
        mem_w16(K_WORK + wCircle + 2 * k, s);
        if (k < 9) mem_w16(K_WORK + wCircle + 2 * (32 + k), s);
    }
    mem_w32(K_WORK + wMaskOff, (mem_r32(mem_r32(K_FX) + K_FX_FLAGS) & 4u) ? 0xE6000001u : 0xE6000000u);
    for (u32 k = 0; k < 5; ++k) mem_w32(K_WORK + wViewRotation + 4 * k, gte_cfc2(k));
    u32 result = 0;
    for (; live; live &= live - 1) {
        const u32 light = bank + 4 + 24u * ac3_low_bit(live);
        const u32 type = ((u32)(((s32)(mem_r16s(light + lType)))));
        if (type >= 3) {
            result = type << 2;
            continue;
        }
        const u32 fn = mem_r32(K_LIGHT_DRAWERS + 4 * type);
        switch (fn) {
        case 0x80089F44u: result = light_glow(light, K_WORK); break;
        case 0x8008A61Cu: result = light_ring(light, K_WORK); break;
        case 0x8008ABF0u: result = light_flash(light, K_WORK); break;
        default: result = call_by_address(fn, "a light's drawer", light, K_WORK, 0, 0); break;
        }
    }
    return result;
}

/* 80089F44 */
u32 light_glow(u32 light, u32 work)
{
    
    GUEST_FRAME(f, 0x28);
    if (!relative_position(light, work)) return 1;
    gte_mtc2(0, mem_r32(work + wRelative));
    gte_mtc2(1, mem_r32(work + wRelative + 4));
    gte_op(K_RTPS);
    s32 life = mem_r16s(light + lLife);
    const s32 age = mem_r16s(light + lAge);
    if (life <= 0) life = 1;
    mem_w32(work + wColour, ((u32)(age_level(age, life))));
    const u32 flag = gte_cfc2(31);
    if (((s32)(flag)) < 0) return flag;
    s32 sz = ((s32)(gte_mfc2(19)));
    mem_w32(work + wScreen, gte_mfc2(14));
    const Exact centre = g_gte_exact_fifo[2];
    if (sz == 0) sz = 1;
    const s32 phase = ((s32)(((u32)(age)) << 10)) / life;
    const s32 scale = mem_r16s(light + lSize) * mem_r16s(K_EYE_H) / sz;
    const s32 radius = trunc12(rsin(phase) * scale);
    if (radius + 160 < iabs(mem_r16s(work + wScreen))) return ((u32)(radius + 120));
    if (radius + 120 < iabs(mem_r16s(work + wScreen + 2))) return ((u32)(sz >> 3));
    mem_w16(work + wRadius, ((u32)(radius)));
    const u32 entry = depth_entry(sz);
    mem_w32(work + wEntry, entry);
    u32 level = mem_r32(work + wColour);
    if (sz >= 10001) level = ((u8)(((s32)(level)) * (46000 - sz) / 46000));
    const u32 colour = grey(level);
    mem_w32(work + wColour, colour);
    const s32 size = mem_r16s(work + wRadius);
    const u32 run = gr_pos(), xy = mem_r32(work + wScreen);
    if (size < 2) {
        dr_rect(colour | 0x6A000000u, xy, 0);
        link_run(entry, run);
        return xy;
    }
    dr_state(0xE6000001u);
    const u32 shift = disc_shift(size), n = 32u >> shift;
    /* one of the disc's n edge points, from straight below and back to it */
    u32 edge(u32 k, s32 r) {
        const u32 i = (k == n ? 0 : k) << shift;
        if (!i) return dr_pt(xy, (xy >> 16) + (u32)r);
        return dr_pt(xy + (u32)trunc12(mem_r16s(work + wCircle + 2 * i) * r), (xy >> 16) + (u32)trunc12(mem_r16s(work + wCircle + 2 * (i + 8)) * r));
    }
    if (size < 25) {
        for (u32 k = 0; k < n; ++k) {
            GsPoly *q = dr_poly(0x32000000u);
            dr_rgb3(q, colour, colour);
            dr_xy3(q, xy, edge(k, size), edge(k + 1, size));
        }
    } else {   /* a rim 24 pixels wide */
        for (u32 k = 0; k < n; ++k) {
            GsPoly *q = dr_poly(0x3A000000u);
            dr_rgb4(q, colour, 0, colour);
            dr_xy4(q, edge(k, size - 24), edge(k, size), edge(k + 1, size - 24), edge(k + 1, size));
        }
    }
    dr_state(mem_r32(work + wMaskOff));
    if (centre.ok && centre.vz > 0 && size > 0) {
        const float exact = rsin(phase) * (mem_r16s(light + lSize) * mem_r16s(K_EYE_H) / ((float)(centre.vz))) / 4096.0f;
        fx_begin(xy, &(centre), exact / size);
        fx_records(run);
        fx_end();
    }
    link_run(entry, run);
    return mem_r32(K_PACKETS);
}

/* 8008A61C */
u32 light_ring(u32 light, u32 work)
{
    
    GUEST_FRAME(f, 0x30);
    if (!relative_position(light, work)) return 1;
    gte_mtc2(0, mem_r32(work + wRelative));
    gte_mtc2(1, mem_r32(work + wRelative + 4));
    gte_op(K_ROTATE);
    s32 life = mem_r16s(light + lLife);
    const s32 age = mem_r16s(light + lAge);
    if (life <= 0) life = 1;
    gte_ctc2(5, gte_mfc2(25));
    gte_ctc2(6, gte_mfc2(26));
    gte_ctc2(7, gte_mfc2(27));
    mem_w16(work + wAngles + 0, mem_r16(light + lAngles));
    mem_w16(work + wAngles + 4, ((u32)(age)) << 7);
    mem_w16(work + wAngles + 2, mem_r16(light + lAngles + 2));
    rot_matrix_yxz_gte(work + wAngles, work + wMatrix);
    const s32 scale = trunc12(rsin(((s32)(((u32)(age)) << 10)) / life) * mem_r16s(light + lSize));
    mem_w32(work + wScale + 8, ((u32)(scale)));
    mem_w32(work + wScale + 4, ((u32)(scale)));
    mem_w32(work + wScale + 0, ((u32)(scale)));
    scale_matrix(work + wMatrix, work + wScale);
    set_mul_matrix(work + wViewRotation, work + wMatrix);
    gte_mtc2(0, 0);
    gte_mtc2(1, 0);
    gte_mtc2(2, 0x0C000000u);
    gte_mtc2(3, 0);
    gte_mtc2(4, 0x10000000u);
    gte_mtc2(5, 0);
    gte_op(K_RTPT);
    mem_w32(work + wColour, ((u32)(age_level(age, life))));
    mem_w32(work + wFlag, gte_cfc2(31));
    void edge(void) {
        mem_w32(work + wInnerXY, gte_mfc2(13));
        mem_w32(work + wOuterXY, gte_mfc2(14));
    }
    /* the piece of the band between two spokes */
    void piece(u32 inner, u32 outer, u32 mask) {
        const u32 run = gr_pos(), rim = mem_r32(work + wColour);
        dr_state(0xE6000001u);
        GsPoly *q = dr_poly(0x3A000000u);
        dr_rgb4(q, rim, 0, rim);
        dr_xy4(q, inner, outer, mem_r32(work + wInnerXY), mem_r32(work + wOuterXY));
        dr_state(mask);
        link_run(mem_r32(work + wEntry), run);
    }
    if (mem_r32s(work + wFlag) >= 0) {
        edge();
        mem_w32(work + wFirstInner, mem_r32(work + wInnerXY));
        mem_w32(work + wFirstOuter, mem_r32(work + wOuterXY));
        const s32 sz = ((s32)(gte_mfc2(19)));
        s32 d = (sz >> 3) - 12;
        if (d >= 4095) d = 4094;
        else if (d < 0) d = 0;
        mem_w32(work + wEntry, mem_r32(K_OT) + 4 * ((u32)(d)));
        if (d >= 10001) mem_w32(work + wColour, ((u32)(mem_r32s(work + wColour) * (46000 - sz))) / 46000u & 0xFFu);
    }
    mem_w32(work + wFirstFlag, mem_r32(work + wFlag));
    mem_w32(work + wColour, grey(mem_r32(work + wColour)));
    for (u32 k = 1; k < 16; ++k) {
        const s32 s = mem_r16s(work + wCircle + 4 * k), c = mem_r16s(work + wCircle + 4 * k + 16);
        gte_mtc2(2, (((u32)(trunc2(3 * s))) & 0xFFFFu) | (((u32)(trunc2(3 * c))) << 16));
        gte_mtc2(4, (((u32)(s)) & 0xFFFFu) | (((u32)(c)) << 16));
        gte_op(K_RTPT);
        const bool last_on_screen = mem_r32s(work + wFlag) >= 0;
        const u32 inner = mem_r32(work + wInnerXY), outer = mem_r32(work + wOuterXY);
        mem_w32(work + wFlag, gte_cfc2(31));
        if (mem_r32s(work + wFlag) < 0) continue;
        edge();
        if (last_on_screen) piece(inner, outer, 0xE6000000u);
        mem_w32(work + wEntry, depth_entry(((s32)(gte_mfc2(19)))));
    }
    if (mem_r32s(work + wFlag) >= 0 && mem_r32s(work + wFirstFlag) >= 0) {
        const u32 inner = mem_r32(work + wInnerXY), outer = mem_r32(work + wOuterXY);
        mem_w32(work + wInnerXY, mem_r32(work + wFirstInner));
        mem_w32(work + wOuterXY, mem_r32(work + wFirstOuter));
        piece(inner, outer, mem_r32(work + wMaskOff));
    }
    load_rotation(work + wViewRotation);
    gte_ctc2(5, 0);
    gte_ctc2(6, 0);
    gte_ctc2(7, 0);
    return work + wViewRotation;
}

/* 8008ABF0 */
u32 light_flash(u32 light, u32 work)
{
    
    GUEST_FRAME(f, 0x28);
    const s32 dx = (mem_r32s(light + lPosition + 0) - mem_r32s(K_EYE + 0)) >> 12;
    if (((u32)(dx)) + 0x8000u > 0xFFFFu) return 1;
    const s32 dy = (mem_r32s(light + lPosition + 4) - mem_r32s(K_EYE + 4)) >> 12;
    if (((u32)(dy)) + 0x8000u > 0xFFFFu) return 1;
    const s32 dz = (mem_r32s(light + lPosition + 8) - mem_r32s(K_EYE + 8)) >> 12;
    if (((u32)(dz)) + 0x8000u > 0xFFFFu) return ((u32)(dx)) & 0xFFFFu;
    gte_mtc2(0, (((u32)(dx)) & 0xFFFFu) | (((u32)(dy)) << 16));
    gte_mtc2(1, ((u32)(dz)));
    const s32 age = mem_r16s(light + lAge);
    s32 life = mem_r16s(light + lLife);
    gte_op(K_RTPS);
    if (life <= 0) life = 1;
    const s32 phase = ((s32)(((u32)(age)) << 12)) / life;
    const s32 span = mem_r16s(light + lSize) * mem_r16s(K_EYE_H);
    s32 radius = trunc12(span * rsin(trunc2(phase)));
    const u32 flag = gte_cfc2(31);
    if (((s32)(flag)) < 0) return flag;
    s32 sz = ((s32)(gte_mfc2(19)));
    const u32 xy = gte_mfc2(14);
    const Exact centre = g_gte_exact_fifo[2];
    const float exact = centre.ok && centre.vz > 0 ? AC3_MIN(180.0f, radius / ((float)(centre.vz))) : 0.0f;
    if (sz == 0) sz = 1;
    radius /= sz;
    if (radius <= 0) return 1;
    if (radius >= 181) radius = 180;
    if (iabs(((s32)(xy)) >> 16) - radius >= 121) return xy << 16;
    if (iabs(((s16)(xy))) - radius >= 161) return 0;
    gte_ctc2(21, 0x30);
    gte_ctc2(22, 0x30);
    gte_ctc2(23, 0x30);
    gte_mtc2(6, 0x326F2FAFu);
    gte_op(K_DPCS);
    s32 d = (((sz >> 3) - 12) >> 3) - 12;
    if (d >= 4095) d = 4094;
    else if (d < 0) d = 0;
    mem_w32(work + wEntry, mem_r32(K_OT) + 4 * ((u32)(d)));
    const u32 tinted = gte_mfc2(22);
    gte_mtc2(8, ((u32)(phase)));
    gte_mtc2(6, tinted);
    mem_w32(work + wScreen, xy);
    mem_w16(work + wRadius, ((u32)(radius)));
    gte_op(K_DPCS);
    const u32 shift = disc_shift(radius);
    const s32 n = 32 >> shift;
    const u32 colour = gte_mfc2(22);
    const u32 run = gr_pos();
    dr_state(0xE6000001u);
    dr_state(0xE1000240u);
    u32 edge(u32 k) {
        const u32 i = (k == (u32)n ? 0 : k) << shift;
        if (!i) return dr_pt(xy, (xy >> 16) + (u32)radius);
        return dr_pt(xy + (u32)trunc12(mem_r16s(work + wCircle + 2 * i) * radius),
                     (xy >> 16) + (u32)trunc12(mem_r16s(work + wCircle + 2 * (i + 8)) * radius));
    }
    for (u32 k = 0; k < (u32)n; ++k) {
        GsPoly *q = dr_poly(colour);
        dr_rgb3(q, 0x030303u, 0x030303u);
        dr_xy3(q, xy, edge(k), edge(k + 1));
    }
    if (exact > 0) {
        fx_begin(xy, &(centre), exact / radius);
        fx_records(run);
        fx_end();
    }
    dr_state(0xE1000220u);
    dr_state(mem_r32(work + wMaskOff));
    link_run(mem_r32(work + wEntry), run);
    return mem_r32(K_PACKETS);
}

/* 8008B310 */
u32 sun_disc(u32 rec, u32 colour)
{
    
    GUEST_FRAME(f, 0x28);
    const s32 eye_y = mem_r32s(K_EYE + 4);
    if (eye_y < ((s32)(0xF8800000u))) return 1;
    const u32 w = K_WORK;
    mem_w32(w + 0, mem_r32(rec + 8));
    mem_w32(w + 4, mem_r32(rec + 12));
    s32 height = -(eye_y >> 12) - mem_r16s(w + 2);
    if (height > 0x7FFF) {
        mem_w16(w + 2, ((u32)(height >> 1)));
        mem_w16(w + 0, ((u32)(mem_r16s(w + 0) >> 1)));
        mem_w16(w + 4, ((u32)(mem_r16s(w + 4) >> 1)));
    } else {
        mem_w16(w + 2, ((u32)(height)));
    }
    gte_mtc2(0, mem_r32(w + 0));
    gte_mtc2(1, mem_r32(w + 4));
    gte_op(K_RTPS);
    const s32 wide = 1200 * mem_r16s(K_EYE_H);
    const s32 radius = trunc12(wide);
    mem_w32(w + 0x10, ((u32)(radius)));
    if (height < 8193) {
        const s32 third = ((s32)((((s64)(radius)) * 0x55555556LL) >> 32)) - (wide >> 31);
        mem_w32(w + 0xC, ((u32)(trunc13((radius - third) * height) + third)));
    } else {
        mem_w32(w + 0xC, ((u32)(radius)));
        if (height >= 16385) height = 0x4000;
    }
    if (((s32)(gte_cfc2(31))) < 0) return w + 8;
    mem_w32(w + 8, gte_mfc2(14));
    const s32 size = mem_r32s(w + 0x10);
    if (size + 0xA0 < iabs(mem_r16s(w + 8))) return ((u32)(size + 0x78));
    if (size + 0x78 < iabs(mem_r16s(w + 0xA))) return 1;
    gte_ctc2(21, 0);
    gte_ctc2(22, 0);
    gte_ctc2(23, 0);
    gte_mtc2(6, colour);
    gte_mtc2(8, ((u32)(height >> 3)));
    gte_op(K_DPCS);
    const u32 tint = gte_mfc2(22);
    mem_w32(w + 0, 0);
    mem_w16(w + 4, 0u - mem_r16(K_EYE_ANGLES + 4));
    rot_matrix_yxz(w, w + 0x1C);
    mem_w32(w + 0x14, 0);
    scale_matrix(w + 0x1C, w + 0xC);
    load_rotation(w + 0x1C);
    mem_w32(w + 0x38, 0);
    mem_w32(w + 0x30, ((u32)(((s32)(mem_r16s(w + 8))))));
    mem_w32(w + 0x34, ((u32)(((s32)(mem_r16s(w + 0xA))))));
    gte_ctc2(5, mem_r32(w + 0x30));
    gte_ctc2(6, mem_r32(w + 0x34));
    gte_ctc2(7, mem_r32(w + 0x38));
    const u32 a = (mem_r32(mem_r32(G_SCENE) + 0x24) << 6) & 0xFFFu;
    u32 angle = (a << 1) & 0xFFFu;
    mem_w16(w + 8, mem_r16(w + 8) + ((u32)(mem_r16s(K_TRIG + 2 + 4 * a) >> 9)));
    const s32 spin = mem_r16s(K_TRIG + 4 * angle);
    mem_w16(w + 2, 0x1000);
    mem_w16(w + 4, 0);
    mem_w16(w + 0, ((u32)(spin >> 4)));
    for (u32 k = 0; k < 16; ++k) {
        gte_mtc2(0, mem_r32(w + 0));
        gte_mtc2(1, mem_r32(w + 4));
        gte_op(K_ROTATE_MOVE);
        angle = (angle + 0x555u) & 0xFFFu;
        mem_w32(w + 0, mem_r32(K_TRIG + ((k + 1) << 10)));
        mem_w16(w + 0, mem_r16(w + 0) + ((u32)(mem_r16s(K_TRIG + 4 * angle) >> 3)));
        const u32 point = w + 0x3C + 4 * k;
        mem_w16(point + 0, gte_mfc2(9));
        mem_w16(point + 2, gte_mfc2(10));
        mem_w16(point + 4, gte_mfc2(11));
    }
    mem_w32(w + 0x7C, mem_r32(w + 0x3C));
    const u32 run = gr_pos();
    dr_state(0xE6000002u);
    for (u32 k = 0; k < 16; k += 2) {
        const u32 rim = w + 0x3C + 4 * k;
        GsPoly *q = dr_poly(0x3A030303u);
        dr_rgb4(q, tint, 0x030303u, 0x030303u);
        dr_xy4(q, mem_r32(rim), mem_r32(w + 8), mem_r32(rim + 4), mem_r32(rim + 8));
    }
    dr_state(0xE6000000u);
    link_run(mem_r32(K_OT) + 4 * 30, run);
    const u32 world = mem_r32(G_WORLD);
    load_rotation_translation(world + 76);
    return world + 76;
}

/* 8008BA8C */
u32 sun_flare(u32 rec, s32 kind, s32 floor)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 w = K_WORK;
    mem_w32(w + 0, mem_r32(rec + 8));
    mem_w32(w + 4, mem_r32(rec + 12));
    gte_mtc2(0, mem_r32(w + 0));
    gte_mtc2(1, mem_r32(w + 4));
    gte_op(K_RTPS);
    if (((s32)(gte_cfc2(31))) < 0) return 0x3F9Fu;
    mem_w32(w + 8, gte_mfc2(14));
    const s32 ax = iabs(mem_r16s(w + 8));
    if (ax >= 177) return 0;
    const s32 ay = iabs(mem_r16s(w + 0xA));
    if (ay >= 137) return ((u32)(kind)) & 0xFF00u;
    /* (Re-Sublimation: LIGHT SHAFTS radiate from here, hidden or not) */
    display_sun(mem_r32(mem_r32(G_WORLD) + 16) & 0x00FFFFFFu, mem_r16s(w + 8), mem_r16s(w + 0xA), 1);
    void brightness(void) { mem_w32(w + 0xC, ((u32)(((312 - (ax + ay)) << 12) / 312))); }
    if (kind & 0xFF00) {
        for (u32 k = 0; k < 6; ++k) gte_mtc2(k, mem_r32(rec + 0x10 + 4 * k));
        gte_op(K_RTPT);
        brightness();
        const u32 run = gr_pos();
        GsPoly *disc = dr_poly(0x2E808080u);
        dr_xy4(disc, gte_mfc2(12), gte_mfc2(13), gte_mfc2(14), 0);
        dr_tex(disc, 0x4F162080u, 0x0039209Fu, 0x3F80, 0x3F9F);
        gte_mtc2(0, mem_r32(rec + 0x28));
        gte_mtc2(1, mem_r32(rec + 0x2C));
        gte_op(K_RTPS);
        const s32 centred = 0xD0 - (iabs(mem_r16s(w + 8)) + iabs(mem_r16s(w + 0xA)));
        disc->xy[3] = gte_mfc2(14);
        if (centred > 0) {
            const u32 kAngles = K_SCRATCH + 0x4C, kTurn = K_SCRATCH + 0x64, kQuarter = K_SCRATCH + 0x84;
            mem_w32(kAngles, 0);
            mem_w16(kAngles + 4, (mem_r16(w + 8) << 2) + (mem_r16(w + 0xA) << 3));
            rot_matrix(kAngles, kTurn);
            load_rotation(kTurn);
            const s32 level = (centred >> 2) + 23, reach = (centred >> 2) + 14;
            mem_w32(w + 0x10, grey(((u32)(level))) | 0x2E000000u);
            mem_w16(kAngles + 4, 0x400);
            rot_matrix(kAngles, kQuarter);
            gte_ctc2(5, ((u32)(((s32)(mem_r16s(w + 8))))));
            gte_ctc2(6, ((u32)(((s32)(mem_r16s(w + 0xA))))));
            gte_ctc2(7, mem_r16(K_EYE_H));
            const u32 back = 0u - ((u32)(reach));
            mem_w16(kAngles + 0x0, back);
            mem_w16(kAngles + 0x2, back);
            mem_w16(kAngles + 0x4, 0);
            mem_w16(kAngles + 0x8, 0);
            mem_w16(kAngles + 0xA, back);
            mem_w16(kAngles + 0xC, 0);
            mem_w16(kAngles + 0x10, back);
            mem_w16(kAngles + 0x12, 0);
            mem_w16(kAngles + 0x14, 0);
            for (u32 k = 0; k < 6; ++k) gte_mtc2(k, mem_r32(kAngles + 4 * k));
            for (u32 k = 0; k < 4; ++k) {
                if (k) particle_compose_rotation(kQuarter);
                gte_op(K_RTPT);
                GsPoly *q = dr_poly(mem_r32(w + 0x10));
                dr_xy4(q, gte_mfc2(12), gte_mfc2((k & 1) ? 14 : 13), gte_mfc2((k & 1) ? 13 : 14), mem_r32(w + 8));
                dr_tex(q, 0x4F5620A0u, 0x003920BFu, 0x3FA0, 0x3FBF);
            }
            load_rotation_translation(mem_r32(G_WORLD) + 0x4C);
        }
        link_run(mem_r32(K_OT) + 4 * 4094, run);
    } else {
        if (!(kind & 0xFF)) return 0;
        brightness();
    }
    const u32 flare = ((u32)(kind)) & 0xFFu;
    if (!flare) return 0;
    /* (Re-Sublimation) no flare while the land hides the sun (far_mesh.c);
     * the disc itself is drawn behind everything and covered anyway */
    if (far_land_hides_sun(mem_r32s(K_EYE) >> 12, mem_r32s(K_EYE + 4) >> 12, mem_r32s(K_EYE + 8) >> 12,
                           mem_r16s(rec + 8), mem_r16s(rec + 10), mem_r16s(rec + 12))) {
#ifdef AC3_TEST_SCRIPT
        { extern void rt_log(const char *fmt, ...); static int n; if (n++ < 20) rt_log("sun: hidden by the land (dir %d,%d,%d)\n", mem_r16s(rec + 8), mem_r16s(rec + 10), mem_r16s(rec + 12)); }
#endif
        return 0;
    }
    if (mem_r32s(w + 0xC) >= 2049) {
        if (flare == 1) {
            mem_w32(rec, mem_r32(rec) | 1u);
            const s32 v = (mem_r32s(w + 0xC) - 0x800) * 80;
            const u32 level = ((u32)((v < 0 ? v + 0x7FF : v) >> 11));
            const u32 run = gr_pos();
            dr_rect(grey(level) | 0x62000000u, 0xFF88FF60u, 0x00F00140u);
            link_run(mem_r32(K_OT), run);
        } else {
            mem_w32(rec, mem_r32(rec) | 2u);
            mem_w32(rec + 4, ((u32)(mem_r32s(w + 0xC) - 0x800)) << 1);
        }
        const s32 b = mem_r32s(w + 0xC);
        if (b >= 3073) mem_w32(w + 0xC, ((u32)(0x3000 - 3 * b)));
    }
    s32 size = ((mem_r32s(w + 0xC) - 0x200) >> 5) + 24;
    if (size < 241) size += lib_rand() & 7;
    else size = 240;
    const s32 low = floor - 0x380000;
    const s32 eye_y = mem_r32s(K_EYE + 4);
    u32 below = ((u32)(eye_y - low));
    if (low < eye_y) {
        below = ((u32)((eye_y - low) >> 14));
        size -= ((s32)(below));
    }
    if (size <= 0) return below;
    mem_w32(w + 0x10, ((u32)(size)));
    return flare_sprites(w, K_SCRATCH);
}

/* 8008B7AC */
u32 flare_sprites(u32 work, u32 scratch)
{
    
    GUEST_FRAME(f, 8);
    const u32 run = gr_pos();
    for (u32 i = 0; i < 10; ++i) {
        const u32 e = K_FLARE_TABLE + 8 * i;
        const s32 level = mem_r32s(work + 0x10) - mem_r8(e + 1);
        if (level <= 0) continue;
        const s32 along = mem_r16s(e + 6), half = mem_r16s(e + 4);
        const s32 x = (s16)trunc12(mem_r16s(work + 8) * along), y = (s16)trunc12(mem_r16s(work + 0xA) * along);
        const u32 colour = grey(((u32)(level))) | 0x2E000000u, clut = (u32)mem_r16(e + 2) << 16;
        const u32 texture = mem_r8(e);
        if (texture < 2) {   /* a quarter of a disc, four times */
            const u32 u = (texture << 5) + 0xC0;
            for (u32 j = 0; j < 4; ++j) {
                const s32 ex = (j & 1) ? x + half : x - half, ey = (j >> 1) ? y + half : y - half;
                GsPoly *q = dr_poly(colour);
                dr_xy4(q, dr_pt(ex, ey), dr_pt(x, ey), dr_pt(ex, y), dr_pt(x, y));
                dr_tex(q, clut | 0x2000u | u, 0x00382000u | (u + 0x1F), 0x3F00u | u, 0x3F00u | (u + 0x1F));
            }
        } else {
            const u32 u = ((texture & 1u) << 4) + 0xE0;
            GsPoly *q = dr_poly(colour);
            dr_xy4(q, dr_pt(x - half, y - half), dr_pt(x + half, y - half), dr_pt(x - half, y + half), dr_pt(x + half, y + half));
            dr_tex(q, clut | u, 0x00380000u | (u + 0xF), 0xF00u | u, 0xF00u | (u + 0xF));
        }
    }
    mem_w32(scratch + 4, dr_link(mem_r32(scratch), run, mem_r32(scratch + 4)));
    return 0;
}
