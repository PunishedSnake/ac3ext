/*
 * ports/exe_d/effects_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/effects_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCRATCH (0x1F800000u)

#define K_OT (K_SCRATCH + 0x00)

#define K_PACKETS (K_SCRATCH + 0x04)

#define K_EYE (K_SCRATCH + 0x08)

#define K_EYE_ANGLES (K_SCRATCH + 0x14)

#define K_EYE_H (K_SCRATCH + 0x1A)

#define K_WORK (K_SCRATCH + 0x1C)

static const u32 wColour = 0x00;

static const u32 wRadius = 0x04;

static const u32 wInner = 0x06;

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

static u32 tag(u32 next, u32 words)
{ return (next & 0xFFFFFFu) | (words << 24); }

static u32 depth_entry(s32 sz)
{
    s32 d = (sz >> 3) - 12;
    if (d >= 4095) d = 4094;
    else if (d < 0) d = 0;
    return mem_r32(K_OT) + 4 * ((u32)(d));
}

static void splice(u32 entry, u32 first, u32 last)
{
    mem_w32(last, (mem_r32(last) & 0xFF000000u) | (mem_r32(entry) & 0xFFFFFFu));
    mem_w32(entry, (mem_r32(entry) & 0xFF000000u) | (first & 0xFFFFFFu));
}

static void link(u32 entry, u32 packet, u32 words)
{
    mem_w32(packet, mem_r32(entry) | (words << 24));
    mem_w32(entry, packet & 0xFFFFFFu);
}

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
        const u32 light = bank + 4 + 24u * __builtin_ctz(live);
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
    const u32 p = mem_r32(K_PACKETS);
    if (size < 2) {
        link(mem_r32(work + wEntry), p, 2);
        mem_w32(p + 4, mem_r32(work + wColour) | 0x6A000000u);
        const u32 xy = mem_r32(work + wScreen);
        mem_w32(p + 8, xy);
        mem_w32(K_PACKETS, p + 12);
        return xy;
    }
    mem_w32(p, tag(p + 8, 1));
    mem_w32(p + 4, 0xE6000001u);
    const u32 shift = disc_shift(mem_r16s(work + wRadius));
    const s32 n = 32 >> shift;
    const u32 cx = mem_r16(work + wScreen), cy = mem_r16(work + wScreen + 2);
    s32 sine(u32 k) { return ((s32)(mem_r16s(work + wCircle + 2 * k))); }
    u32 at(u32 base, u32 k, u32 radius_at) {
        return base + ((u32)(trunc12(sine(k) * mem_r16s(work + radius_at))));
    }
    const u32 first = p + 8;
    u32 q = first;
    if (mem_r16s(work + wRadius) < 25) {
        const u32 last = first + 28 * ((u32)(n - 1));
        mem_w16(last + 0x18, cx);
        mem_w16(first + 0x10, cx);
        const u32 bottom = cy + mem_r16(work + wRadius);
        mem_w16(last + 0x1A, bottom);
        mem_w16(first + 0x12, bottom);
        for (s32 k = 1;; ++k) {
            mem_w32(q, tag(q + 28, 6));
            mem_w32(q + 4, 0x32000000u);
            mem_w32(q + 0x14, mem_r32(work + wColour));
            mem_w32(q + 0xC, mem_r32(work + wColour));
            mem_w32(q + 8, mem_r32(work + wScreen));
            if (k >= n) break;
            const u32 i = ((u32)(k)) << shift;
            const u32 x = at(cx, i, wRadius), y = at(cy, i + 8, wRadius);
            mem_w16(q + 28 + 0x10, x);
            mem_w16(q + 0x18, x);
            mem_w16(q + 28 + 0x12, y);
            mem_w16(q + 0x1A, y);
            q += 28;
        }
        q += 28;
    } else {
        mem_w16(work + wInner, mem_r16(work + wRadius) - 24u);
        const u32 last = first + 36 * ((u32)(n - 1));
        mem_w16(last + 0x20, cx);
        mem_w16(last + 0x18, cx);
        mem_w16(first + 0x10, cx);
        mem_w16(first + 0x08, cx);
        const u32 inner = cy + mem_r16(work + wInner);
        mem_w16(last + 0x1A, inner);
        mem_w16(first + 0x0A, inner);
        const u32 outer = cy + mem_r16(work + wRadius);
        mem_w16(last + 0x22, outer);
        mem_w16(first + 0x12, outer);
        for (s32 k = 1;; ++k) {
            mem_w32(q, tag(q + 36, 8));
            mem_w32(q + 4, 0x3A000000u);
            mem_w32(q + 0x14, 0);
            mem_w32(q + 0x1C, mem_r32(work + wColour));
            mem_w32(q + 0xC, mem_r32(work + wColour));
            if (k >= n) break;
            const u32 i = ((u32)(k)) << shift, next = q + 36;
            const u32 xi = at(cx, i, wInner);
            mem_w16(next + 0x08, xi);
            mem_w16(q + 0x18, xi);
            const u32 yi = at(cy, i + 8, wInner);
            mem_w16(next + 0x0A, yi);
            mem_w16(q + 0x1A, yi);
            const u32 xo = at(cx, i, wRadius);
            mem_w16(next + 0x10, xo);
            mem_w16(q + 0x20, xo);
            const u32 yo = at(cy, i + 8, wRadius);
            mem_w16(next + 0x12, yo);
            mem_w16(q + 0x22, yo);
            q = next;
        }
        q += 36;
    }
    mem_w32(q, 0x01000000u);
    mem_w32(q + 4, mem_r32(work + wMaskOff));
    if (centre.ok && centre.vz > 0 && size > 0) {
        const float exact = rsin(phase) * (mem_r16s(light + lSize) * mem_r16s(K_EYE_H) / ((float)(centre.vz))) / 4096.0f;
        fx_begin(mem_r32(work + wScreen), &(centre), exact / size);
        fx_record(first, q);
        fx_end();
    }
    splice(mem_r32(work + wEntry), mem_r32(K_PACKETS), q);
    mem_w32(K_PACKETS, q + 8);
    return q + 8;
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
    u32 q = mem_r32(K_PACKETS);
    gte_op(K_RTPT);
    mem_w32(work + wColour, ((u32)(age_level(age, life))));
    mem_w32(work + wFlag, gte_cfc2(31));
    void edge(void) {
        mem_w32(work + wInnerXY, gte_mfc2(13));
        mem_w32(work + wOuterXY, gte_mfc2(14));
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
        if (last_on_screen) {
            mem_w32(q + 0x08, 0x3A000000u);
            mem_w32(q + 0x18, 0);
            mem_w32(q + 0x0C, mem_r32(work + wInnerXY));
            mem_w32(q + 0x04, 0xE6000001u);
            mem_w32(q + 0x28, 0xE6000000u);
            mem_w32(q + 0x14, mem_r32(work + wOuterXY));
        }
        mem_w32(work + wFlag, gte_cfc2(31));
        if (mem_r32s(work + wFlag) < 0) continue;
        if (last_on_screen) {
            mem_w32(q + 0x10, mem_r32(work + wColour));
            mem_w32(q + 0x20, mem_r32(work + wColour));
            edge();
            mem_w32(q + 0x1C, mem_r32(work + wInnerXY));
            mem_w32(q + 0x24, mem_r32(work + wOuterXY));
            link(mem_r32(work + wEntry), q, 10);
            q += 0x2C;
        } else {
            edge();
        }
        mem_w32(work + wEntry, depth_entry(((s32)(gte_mfc2(19)))));
    }
    if (mem_r32s(work + wFlag) >= 0 && mem_r32s(work + wFirstFlag) >= 0) {
        mem_w32(q + 0x08, 0x3A000000u);
        mem_w32(q + 0x18, 0);
        mem_w32(q + 0x04, 0xE6000001u);
        mem_w32(q + 0x20, mem_r32(work + wColour));
        mem_w32(q + 0x10, mem_r32(work + wColour));
        mem_w32(q + 0x28, mem_r32(work + wMaskOff));
        mem_w32(q + 0x0C, mem_r32(work + wInnerXY));
        mem_w32(q + 0x14, mem_r32(work + wOuterXY));
        mem_w32(q + 0x1C, mem_r32(work + wFirstInner));
        mem_w32(q + 0x24, mem_r32(work + wFirstOuter));
        link(mem_r32(work + wEntry), q, 10);
        q += 0x2C;
    }
    load_rotation(work + wViewRotation);
    gte_ctc2(5, 0);
    gte_ctc2(6, 0);
    gte_ctc2(7, 0);
    mem_w32(K_PACKETS, q);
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
    const u32 p = mem_r32(K_PACKETS);
    mem_w32(p, tag(p + 8, 1));
    mem_w32(p + 8, tag(p + 16, 1));
    mem_w32(p + 4, 0xE6000001u);
    mem_w32(p + 8 + 4, 0xE1000240u);
    const u32 first = p + 16, last = first + 28 * ((u32)(n - 1));
    const u32 cx = mem_r16(work + wScreen), cy = mem_r16(work + wScreen + 2);
    mem_w16(last + 0x18, cx);
    mem_w16(first + 0x10, cx);
    const u32 bottom = cy + mem_r16(work + wRadius);
    mem_w16(last + 0x1A, bottom);
    mem_w16(first + 0x12, bottom);
    u32 q = first;
    for (s32 k = 1;; ++k) {
        mem_w32(q, tag(q + 28, 6));
        mem_w32(q + 4, colour);
        mem_w32(q + 0x14, 0x030303u);
        mem_w32(q + 0xC, 0x030303u);
        mem_w32(q + 8, xy);
        if (k >= n) break;
        const u32 i = ((u32)(k)) << shift;
        const u32 x = cx + ((u32)(trunc12(mem_r16s(work + wCircle + 2 * i) * mem_r16s(work + wRadius))));
        mem_w16(q + 28 + 0x10, x);
        mem_w16(q + 0x18, x);
        const u32 y = cy + ((u32)(trunc12(mem_r16s(work + wCircle + 2 * (i + 8)) * mem_r16s(work + wRadius))));
        mem_w16(q + 28 + 0x12, y);
        mem_w16(q + 0x1A, y);
        q += 28;
    }
    if (exact > 0) {
        fx_begin(xy, &(centre), exact / mem_r16s(work + wRadius));
        fx_record(first, q + 28);
        fx_end();
    }
    const u32 page = q + 0x1C, mask = q + 0x24;
    mem_w32(page, tag(mask, 1));
    mem_w32(page + 4, 0xE1000220u);
    mem_w32(mask, 0x01000000u);
    mem_w32(mask + 4, mem_r32(work + wMaskOff));
    splice(mem_r32(work + wEntry), mem_r32(K_PACKETS), mask);
    mem_w32(K_PACKETS, q + 0x2C);
    return q + 0x2C;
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
    const u32 p = mem_r32(K_PACKETS);
    gte_op(K_DPCS);
    mem_w32(p, tag(p + 8, 1));
    mem_w32(p + 4, 0xE6000002u);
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
    u32 q = p + 8;
    for (u32 k = 0; k < 16; k += 2) {
        mem_w32(q, tag(q + 0x24, 8));
        mem_w32(q + 0x04, 0x3A030303u);
        mem_w32(q + 0x0C, tint);
        mem_w32(q + 0x14, 0x030303u);
        mem_w32(q + 0x1C, 0x030303u);
        mem_w32(q + 0x08, mem_r32(w + 0x3C + 4 * k));
        mem_w32(q + 0x10, mem_r32(w + 8));
        mem_w32(q + 0x18, mem_r32(w + 0x3C + 4 * (k + 1)));
        mem_w32(q + 0x20, mem_r32(w + 0x3C + 4 * (k + 2)));
        q += 0x24;
    }
    mem_w32(q, 0x01000000u);
    mem_w32(q + 4, 0xE6000000u);
    splice(mem_r32(K_OT) + 4 * 30, mem_r32(K_PACKETS), q);
    const u32 world = mem_r32(G_WORLD);
    mem_w32(K_PACKETS, q + 8);
    load_rotation_translation(world + 76);
    return world + 76;
}

u32 sun_flare(u32 rec, s32 kind, s32 floor)
{
    g_sun_on_screen = false;
    const u32 result = sun_flare_original(rec, kind, floor);
    if (g_sun_on_screen && (0 /* PC setting */ || 0 /* PC setting */)) sun_enhance(kind);
    return result;
}

/* 8008BA8C */
u32 sun_flare_original(u32 rec, s32 kind, s32 floor)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 w = K_WORK;
    mem_w32(w + 0, mem_r32(rec + 8));
    mem_w32(w + 4, mem_r32(rec + 12));
    gte_mtc2(0, mem_r32(w + 0));
    gte_mtc2(1, mem_r32(w + 4));
    gte_op(K_RTPS);
    const u32 p = mem_r32(K_PACKETS);
    mem_w32(p + 0x14, 0x0039209Fu);
    mem_w16(p + 0x1C, 0x3F80u);
    mem_w32(p + 0x04, 0x2E808080u);
    mem_w32(p + 0x0C, 0x4F162080u);
    mem_w16(p + 0x24, 0x3F9Fu);
    if (((s32)(gte_cfc2(31))) < 0) return 0x3F9Fu;
    mem_w32(w + 8, gte_mfc2(14));
    const s32 ax = iabs(mem_r16s(w + 8));
    if (ax >= 177) return 0;
    const s32 ay = iabs(mem_r16s(w + 0xA));
    if (ay >= 137) return ((u32)(kind)) & 0xFF00u;
    g_sun_on_screen = true;
    /* (Re-Sublimation: LIGHT SHAFTS radiate from here, hidden or not) */
    display_sun(mem_r32(mem_r32(G_WORLD) + 16) & 0x00FFFFFFu, mem_r16s(w + 8), mem_r16s(w + 0xA), 1);
    void brightness(void) { mem_w32(w + 0xC, ((u32)(((312 - (ax + ay)) << 12) / 312))); }
    u32 left;
    if (kind & 0xFF00) {
        for (u32 k = 0; k < 6; ++k) gte_mtc2(k, mem_r32(rec + 0x10 + 4 * k));
        gte_op(K_RTPT);
        brightness();
        mem_w32(p + 0x08, gte_mfc2(12));
        mem_w32(p + 0x10, gte_mfc2(13));
        mem_w32(p + 0x18, gte_mfc2(14));
        gte_mtc2(0, mem_r32(rec + 0x28));
        gte_mtc2(1, mem_r32(rec + 0x2C));
        gte_op(K_RTPS);
        u32 q = p + 0x28;
        mem_w32(p, tag(q, 9));
        const s32 centred = 0xD0 - (iabs(mem_r16s(w + 8)) + iabs(mem_r16s(w + 0xA)));
        mem_w32(p + 0x20, gte_mfc2(14));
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
            for (u32 k = 0; k < 4; ++k, q += 0x28) {
                if (k) particle_compose_rotation(kQuarter);
                mem_w32(q + 0x20, mem_r32(w + 8));
                gte_op(K_RTPT);
                mem_w32(q, tag(q + 0x28, 9));
                mem_w16(q + 0x1C, 0x3FA0u);
                mem_w32(q + 0x0C, 0x4F5620A0u);
                mem_w32(q + 0x14, 0x003920BFu);
                mem_w16(q + 0x24, 0x3FBFu);
                mem_w32(q + 0x04, mem_r32(w + 0x10));
                mem_w32(q + 0x08, gte_mfc2(12));
                mem_w32(q + 0x10, gte_mfc2((k & 1) ? 14 : 13));
                mem_w32(q + 0x18, gte_mfc2((k & 1) ? 13 : 14));
            }
            load_rotation_translation(mem_r32(G_WORLD) + 0x4C);
        }
        splice(mem_r32(K_OT) + 4 * 4094, mem_r32(K_PACKETS), q - 0x28);
        left = mem_r32(K_PACKETS) << 8;
        mem_w32(K_PACKETS, q);
    } else {
        if (!(kind & 0xFF)) return 0;
        brightness();
        left = 0;
    }
    const u32 flare = ((u32)(kind)) & 0xFFu;
    if (!flare) return left;
    /* (Re-Sublimation) no flare while the land hides the sun (far_mesh.c);
     * the disc itself is drawn behind everything and covered anyway */
    if (far_land_hides_sun(mem_r32s(K_EYE) >> 12, mem_r32s(K_EYE + 4) >> 12, mem_r32s(K_EYE + 8) >> 12,
                           mem_r16s(rec + 8), mem_r16s(rec + 10), mem_r16s(rec + 12))) {
#ifdef AC3_TEST_SCRIPT
        { extern void rt_log(const char *fmt, ...); static int n; if (n++ < 20) rt_log("sun: hidden by the land (dir %d,%d,%d)\n", mem_r16s(rec + 8), mem_r16s(rec + 10), mem_r16s(rec + 12)); }
#endif
        g_sun_on_screen = false;
        return left;
    }
    if (mem_r32s(w + 0xC) >= 2049) {
        if (flare == 1) {
            mem_w32(rec, mem_r32(rec) | 1u);
            const s32 v = (mem_r32s(w + 0xC) - 0x800) * 80;
            const u32 level = ((u32)((v < 0 ? v + 0x7FF : v) >> 11));
            const u32 t = mem_r32(K_PACKETS);
            link(mem_r32(K_OT), t, 3);
            mem_w16(t + 8, 0xFF60u);
            mem_w32(t + 4, grey(level) | 0x62000000u);
            mem_w16(t + 0xA, 0xFF88u);
            mem_w32(t + 0xC, 0x00F00140u);
            mem_w32(K_PACKETS, t + 0x10);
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
    u32 q = mem_r32(scratch + 4);
    for (u32 i = 0; i < 10; ++i) {
        const u32 e = K_FLARE_TABLE + 8 * i;
        const s32 level = mem_r32s(work + 0x10) - mem_r8(e + 1);
        if (level <= 0) continue;
        const s32 along = mem_r16s(e + 6);
        mem_w16(work + 0x1C, ((u32)(trunc12(mem_r16s(work + 8) * along))));
        mem_w16(work + 0x1E, ((u32)(trunc12(mem_r16s(work + 0xA) * along))));
        const u32 colour = grey(((u32)(level))) | 0x2E000000u;
        const u32 texture = mem_r8(e);
        if (texture < 2) {
            const u32 u = texture << 5;
            mem_w16(work + 0x2C, (u + 0xC0) | 0x3F00u);
            mem_w32(work + 0x28, (u + 0xDF) | 0x00382000u);
            mem_w16(work + 0x2E, (u + 0xDF) | 0x3F00u);
            mem_w32(work + 0x24, (mem_r16(e + 2) << 16) | ((u + 0xC0) | 0x2000u));
            const s32 half = mem_r16s(e + 4);
            for (u32 j = 0; j < 4; ++j, q += 0x28) {
                mem_w32(q, tag(q + 0x28, 9));
                mem_w32(q + 0x04, colour);
                mem_w32(q + 0x0C, mem_r32(work + 0x24));
                mem_w32(q + 0x14, mem_r32(work + 0x28));
                mem_w16(q + 0x1C, mem_r16(work + 0x2C));
                mem_w16(q + 0x24, mem_r16(work + 0x2E));
                mem_w32(q + 0x20, mem_r32(work + 0x1C));
                const s32 x = mem_r16s(work + 0x1C);
                mem_w16(q + 0x18, ((u32)((j & 1) ? x + half : x - half)));
                mem_w16(q + 0x08, mem_r16(q + 0x18));
                mem_w16(q + 0x10, mem_r16(work + 0x1C));
                const s32 y = mem_r16s(work + 0x1E);
                mem_w16(q + 0x12, ((u32)((j >> 1) ? y + half : y - half)));
                mem_w16(q + 0x0A, mem_r16(q + 0x12));
                mem_w16(q + 0x1A, mem_r16(work + 0x1E));
            }
        } else {
            const u32 u = (texture & 1u) << 4;
            mem_w32(q, tag(q + 0x28, 9));
            mem_w32(q + 0x04, colour);
            mem_w32(q + 0x14, (u + 0xEF) | 0x380000u);
            mem_w16(q + 0x1C, (u + 0xE0) | 0xF00u);
            mem_w16(q + 0x24, (u + 0xEF) | 0xF00u);
            mem_w32(q + 0x0C, (mem_r16(e + 2) << 16) | (u + 0xE0));
            const u32 half = ((u32)(((s32)(mem_r16s(e + 4)))));
            const u32 x = mem_r16(work + 0x1C), y = mem_r16(work + 0x1E);
            mem_w16(q + 0x08, x - half);
            mem_w16(q + 0x0A, y - half);
            mem_w16(q + 0x10, x + half);
            mem_w16(q + 0x12, y - half);
            mem_w16(q + 0x18, x - half);
            mem_w16(q + 0x1A, y + half);
            mem_w16(q + 0x20, x + half);
            mem_w16(q + 0x22, y + half);
            q += 0x28;
        }
    }
    const u32 start = mem_r32(scratch + 4);
    splice(mem_r32(scratch + 0), start, q - 0x28);
    mem_w32(scratch + 4, q);
    return start << 8;
}

#define K_HALO_CLUT (0x4F56u)
#define K_HALO_PAGE (0x39u)
#define K_FLARE_PAGE (0x38u)

static u32 rgb_scaled(s32 r, s32 g, s32 b, s32 scale)
{
    u32 c(s32 v) { return ((u32)(AC3_CLAMP(v * scale / 4096, 0, 255))); }
    return c(r) | (c(g) << 8) | (c(b) << 16);
}

typedef struct Ghost {
    float along;
    s32 size;
    u32 texture;
    s32 r, g, b;
} Ghost;

static const Ghost K_GHOSTS[] = {
    {1.35f, 26, 1, 0x30, 0x40, 0x58}, {0.62f, 9, 2, 0x40, 0x68, 0x90}, {0.30f, 20, 0, 0x30, 0x78, 0x48},
    {-0.12f, 7, 3, 0x90, 0x58, 0x20}, {-0.38f, 32, 1, 0x20, 0x34, 0x68}, {-0.66f, 14, 2, 0x78, 0x30, 0x78},
    {-0.95f, 44, 0, 0x40, 0x40, 0x58}, {-1.30f, 11, 3, 0x88, 0x64, 0x30},
};

void sun_enhance(s32 kind)
{
    const u32 w = K_WORK;
    const s32 sx = mem_r16s(w + 8), sy = mem_r16s(w + 0xA);
    const s32 bright = AC3_CLAMP((312 - (iabs(sx) + iabs(sy))) * 4096 / 312, 0, 4096);
    const float across = ((float)(g_gte_x_squeeze)) / 65536.0f;
    s32 wide(s32 r) { return AC3_MAX(1, ((s32)(((float)(r)) * across))); }
    u32 q = mem_r32(K_PACKETS), last = 0;
    void quad(s32 x0, s32 y0, s32 x1, s32 y1, u32 u0, u32 v0, u32 u1, u32 v1, u32 clut, u32 page, u32 colour) {
        last = q;
        mem_w32(q, tag(q + 0x28, 9));
        mem_w32(q + 0x04, colour | 0x2E000000u);
        mem_w16(q + 0x08, ((u32)(x0)));
        mem_w16(q + 0x0A, ((u32)(y0)));
        mem_w32(q + 0x0C, u0 | (v0 << 8) | (clut << 16));
        mem_w16(q + 0x10, ((u32)(x1)));
        mem_w16(q + 0x12, ((u32)(y0)));
        mem_w32(q + 0x14, u1 | (v0 << 8) | (page << 16));
        mem_w16(q + 0x18, ((u32)(x0)));
        mem_w16(q + 0x1A, ((u32)(y1)));
        mem_w16(q + 0x1C, u0 | (v1 << 8));
        mem_w16(q + 0x20, ((u32)(x1)));
        mem_w16(q + 0x22, ((u32)(y1)));
        mem_w16(q + 0x24, u1 | (v1 << 8));
        q += 0x28;
    }
    void disc(s32 cx, s32 cy, s32 rx, s32 ry, u32 u0, u32 clut, u32 page, u32 colour) {
        for (u32 j = 0; j < 4; ++j) {
            const s32 ex = (j & 1) ? cx + rx : cx - rx, ey = (j & 2) ? cy + ry : cy - ry;
            quad(ex, ey, cx, cy, u0, 0x20, u0 + 0x1F, 0x3F, clut, page, colour);
        }
    }
    void halo(s32 cx, s32 cy, s32 r, u32 colour) { disc(cx, cy, wide(r), r, 0xA0, K_HALO_CLUT, K_HALO_PAGE, colour); }

    if (0 /* PC setting */ && (kind & 0xFF00)) {
        const u32 first = q;
        const s32 lift = 2048 + bright / 2;
        halo(sx, sy, 92, rgb_scaled(0x2C, 0x22, 0x16, bright));
        halo(sx, sy, 50, rgb_scaled(0xA0, 0x80, 0x50, lift));
        halo(sx, sy, 20, rgb_scaled(0xFF, 0xF4, 0xDC, 4096));
        splice(mem_r32(K_OT) + 4 * 4094, first, last);
        last = 0;
    }
    const u32 front = q;
    if (0 /* PC setting */ && (kind & 0xFF)) {
    u32 clut_of(u32 texture) {
            for (u32 i = 0; i < 10; ++i)
                if (mem_r8(K_FLARE_TABLE + 8 * i) == texture) return ((u32)(mem_r16(K_FLARE_TABLE + 8 * i + 2)));
            return ((u32)(mem_r16(K_FLARE_TABLE + 2)));
        }
        const s32 spread = AC3_CLAMP((iabs(sx) + iabs(sy)) * 4096 / 80, 1024, 4096);
        for (size_t _i1 = 0; _i1 < AC3_COUNT(K_GHOSTS); ++_i1) { const Ghost *g = &(K_GHOSTS)[_i1]; 
            const s32 x = ((s32)(((float)(sx)) * g->along));
            const s32 y = ((s32)(((float)(sy)) * g->along));
            const u32 colour = rgb_scaled(g->r, g->g, g->b, bright * spread / 4096);
            if (g->texture < 2) {
                disc(x, y, wide(g->size), g->size, (g->texture << 5) + 0xC0, clut_of(g->texture), K_FLARE_PAGE, colour);
            } else {
                const u32 u = ((g->texture & 1u) << 4) + 0xE0;
                const s32 hx = wide(g->size), hy = g->size;
                quad(x - hx, y - hy, x + hx, y + hy, u, 0, u + 0xF, 0xF, clut_of(g->texture), K_FLARE_PAGE, colour);
            }
         }
        disc(sx, sy, wide(150), 3, 0xA0, K_HALO_CLUT, K_HALO_PAGE, rgb_scaled(0x58, 0x68, 0x90, 2048 + bright / 2));
    }
    if (0 /* PC setting */ && (kind & 0xFF00) && bright > 2048) {
        const s32 v = (bright - 2048) * 16 / 2048;
        mem_w32(q, tag(q + 0x08, 1));
        mem_w32(q + 4, 0xE1000000u | K_FLARE_PAGE);
        q += 0x08;
        last = q;
        mem_w32(q, tag(q + 0x10, 3));
        mem_w32(q + 4, rgb_scaled(v, v * 7 / 8, v * 5 / 8, 4096) | 0x62000000u);
        mem_w32(q + 8, 0xFF88FF60u);
        mem_w32(q + 0xC, 0x00F00140u);
        q += 0x10;
    }
    if (last) splice(mem_r32(K_OT), front, last);
    mem_w32(K_PACKETS, q);
}
