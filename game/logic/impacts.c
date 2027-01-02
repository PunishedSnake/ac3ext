/*
 * impacts.c - translated from upstream AC3-decomp engine/sim/game/impacts.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_FX (0x800BCF90u)

#define K_ATAN_LIB (0x800BB104u)

static u32 flashes(void)
{ return mem_r32(K_FX) + 0x600; }

static u32 lights(void)
{ return mem_r32(K_FX) + 0x33C0; }

static u32 debris(void)
{ return mem_r32(K_FX) + 0x1098; }

static s32 u8of(s32 v)
{ return v & 0xFF; }

/* 800A7BB8 */
s32 ratan2_lib(s32 y, s32 x)
{
    
    const bool neg_x = x < 0, neg_y = y < 0;
    if (neg_x) x = -x;
    if (neg_y) y = -y;
    if (x == 0 && y == 0) return 0;
    s32 v;
    if (y < x) {
        const s32 q = (y & 0x7FE00000) ? ((s32)(wrap_div(y, x >> 10).lo))
                                       : ((s32)(wrap_div(y << 10, x).lo));
        v = mem_r16s(K_ATAN_LIB + 2u * ((u32)(q)));
    } else {
        const s32 q = (x & 0x7FE00000) ? ((s32)(wrap_div(x, y >> 10).lo))
                                       : ((s32)(wrap_div(x << 10, y).lo));
        v = 0x400 - mem_r16s(K_ATAN_LIB + 2u * ((u32)(q)));
    }
    if (neg_x) v = 0x800 - v;
    if (neg_y) v = -v;
    return v;
}

/* 80089E48 */
u32 surface_angles(u32 normal)
{
    
    GUEST_FRAME(f, 32);
    const s32 x = mem_r16s(normal), z = mem_r16s(normal + 4), y = mem_r16s(normal + 2);
    s32 heading = 0, pitch;
    if (x == 0 && z == 0) {
        pitch = y <= 0 ? 0x400 : -0x400;
    } else {
        heading = ratan2_lib(x, z);
        const s32 flat = isqrt((s32)((u32)(x * x) + (u32)(z * z)));
        pitch = ratan2_lib(-y, flat);
    }
    return (((u32)(heading)) << 16) | (((u32)(pitch)) & 0xFFFFu);
}

/* 8007FE28 */
void hit_sparks(u32 pos, u32 kind)
{
    
    GUEST_FRAME(f, 48);
    if (kind >= 6) return;
    const s32 x = mem_r32s(pos), y = mem_r32s(pos + 4), z = mem_r32s(pos + 8);
    { const u32 p = pool_take(flashes(), 3, 7); if (p) {
        s32 size = 50;
        mem_w32(p, 0x8FFFFu);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 22, 0);
        if (kind == 2) size = 100;
        mem_w16(p + 24, 256);
        mem_w16(p + 26, ((u32)(size + (lib_rand() & 0x1F))));
    } }
    s32 n = kind == 2 ? 5 : 2;
    do {
        const u32 q = pool_take(debris(), 10, 7);
        if (!q) break;
        mem_w16(q, 0);
        mem_w16(q + 2, ((u32)(n + 29)));
        const s32 r = lib_rand();
        const s32 r2 = (r >> 8) | (r << 7);
        mem_w16(q + 16, ((u32)(((r >> 8) & 0x7F) - 64)));
        mem_w16(q + 18, ((u32)(((r2 >> 3) & 0x7F) - 80)));
        mem_w16(q + 20, ((u32)(((r2 >> 6) & 0x7F) - 64)));
        mem_w32(q + 4, ((u32)(x + (((r & 0x7F) - 64) << 10))));
        mem_w32(q + 8, ((u32)(y + ((((r >> 3) & 0x7F) - 64) << 10))));
        mem_w32(q + 12, ((u32)(z + ((((r >> 6) & 0x7F) - 64) << 10))));
        u32 look;
        if (n == 1) {
            mem_w16(q + 24, 5636);
            mem_w16(q + 26, ((u32)(((r >> 8) & 0x3F) + 110)));
            look = 145;
            mem_w16(q + 22, 0);
        } else {
            mem_w16(q + 26, ((u32)(n + ((r >> 8) & 3) + 11)));
            look = 392;
            mem_w16(q + 24, 0);
        }
        --n;
        mem_w16(q + 22, look);
    } while (n > 0);
    if (kind < 3) return;
    const u32 q = pool_take(debris(), 10, 7);
    if (!q) return;
    s32 life;
    if (kind == 3) {
        mem_w32(q, 0xE0001u);
        mem_w16(q + 24, 2049);
        life = (lib_rand() & 0x1F) + 144;
    } else {
        mem_w32(q, 0x120001u);
        mem_w16(q + 24, kind == 4 ? 3072u : 3075u);
        life = (lib_rand() & 0x1F) + 184;
    }
    mem_w16(q + 26, ((u32)(life)));
    mem_w32(q + 4, ((u32)(x)));
    mem_w32(q + 8, ((u32)(y)));
    mem_w32(q + 12, ((u32)(z)));
    const s32 r = lib_rand();
    mem_w16(q + 16, ((u32)((r & 0x3F) - 32)));
    mem_w16(q + 18, ((u32)(((r >> 3) & 0x3F) - 132)));
    mem_w16(q + 20, ((u32)(((r >> 6) & 0x3F) - 32)));
    mem_w16(q + 22, 144);
}

/* 800800E0 */
void hit_sparks_recorded(u32 pos, u32 kind)
{
    
    GUEST_FRAME(f, 32);
    const u32 r = record_effect(0, pos);
    mem_w32(r + 8, (mem_r32(r + 8) & 0xFFFFF00Fu) | ((kind & 0xFFu) << 4));
    hit_sparks(pos, kind);
}

/* 80080140 */
void ground_hit(u32 pos, u32 surface, u32 kind)
{
    
    GUEST_FRAME(f, 48);
    if (kind >= 6) return;
    const s32 x = mem_r32s(pos), y = mem_r32s(pos + 4), z = mem_r32s(pos + 8);
    if (kind < 3) {
        const u32 p = pool_take(flashes(), 3, 7);
        if (!p) return;
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
    void flash(u32 head, u32 look) {
            mem_w32(p, head);
            mem_w16(p + 22, 0);
            mem_w32(p + 24, look);
        }
        if (kind == 2) {
            if (surface == 1) {
                flash(0xEFFFFu, 0x640120u);
                return;
            }
            mem_w32(p, 0xBFFFFu);
            mem_w16(p + 22, 0);
            mem_w16(p + 24, 256);
            mem_w16(p + 26, ((u32)((lib_rand() & 0x7F) + 120)));
            for (s32 k = 0; k < 4; ++k) {
                const u32 q = pool_take(debris(), 10, 7);
                if (!q) break;
                mem_w16(q, 0);
                mem_w16(q + 2, ((u32)(k + 16)));
                const s32 r = lib_rand();
                const s32 r2 = (r >> 8) | (r << 7);
                mem_w16(q + 16, ((u32)(4 * (u8of(r2) - 128))));
                mem_w16(q + 18, ((u32)(((r2 >> 1) & 0x3FC) - 640)));
                mem_w16(q + 20, ((u32)(4 * (u8of(r2 >> 6) - 128))));
                mem_w16(q + 22, 394);
                mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 8))));
                mem_w32(q + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 8) - 163840)));
                mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 8))));
                mem_w16(q + 24, 0);
                mem_w16(q + 26, ((u32)((k & 3) + 14)));
            }
            return;
        }
        switch (surface) {
        case 1: flash(0xCFFFFu, 0x500120u); break;
        case 2: flash(0xAFFFFu, 0x500121u); break;
        case 3: flash(0xAFFFFu, 0x500122u); break;
        case 4: {
            mem_w32(p, 0xCFFFFu);
            const s32 r = lib_rand();
            mem_w16(p + 16, ((u32)((r & 0x3F) - 32)));
            mem_w16(p + 20, ((u32)(((r >> 6) & 0x3F) - 32)));
            mem_w16(p + 18, ((u32)(((r >> 3) & 0x3F) - 32)));
            mem_w16(p + 22, 136);
            mem_w32(p + 24, 0x640123u);
            break;
        }
        case 5: flash(0xAFFFFu, 0x500124u); break;
        default: flash(0xAFFFFu, 0x500000u); break;
        }
        return;
    }
    const u32 q = pool_take(debris(), 10, 7);
    if (!q) return;
    mem_w16(q + 22, 144);
    mem_w32(q + 4, ((u32)(x)));
    mem_w32(q + 8, ((u32)(y)));
    mem_w32(q + 12, ((u32)(z)));
    mem_w16(q + 20, 0);
    if (kind == 3) {
        mem_w32(q, 0x100000u);
        mem_w32(q + 16, 0xFF800000u);
        mem_w16(q + 24, 1537);
        mem_w16(q + 26, ((u32)((lib_rand() & 0x3F) + 208)));
        return;
    }
    mem_w32(q, 0x140000u);
    mem_w32(q + 16, 0xFF600000u);
    mem_w16(q + 24, kind == 4 ? 2048u : 2051u);
    mem_w16(q + 26, ((u32)((lib_rand() & 0x3F) + 268)));
}

/* 800804B8 */
void ground_hit_recorded(u32 pos, u32 surface, u32 kind)
{
    
    GUEST_FRAME(f, 32);
    const u32 s = surface & 0xFu;
    const u32 r = record_effect(1, pos);
    mem_w32(r + 8, (mem_r32(r + 8) & 0xFFFFF000u) | ((kind & 0xFFu) << 4) | s);
    ground_hit(pos, s, kind);
}

/* 80080534 */
void air_burst(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 56);
    const s32 x = mem_r32s(pos), y = mem_r32s(pos + 4), z = mem_r32s(pos + 8);
    { const u32 p = pool_take(flashes(), 3, 7); if (p) {
        mem_w32(p, 0xEFFFFu);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 22, 0);
        mem_w32(p + 24, 0x1000100u);
    } }
    { const u32 q = pool_take(lights(), 1, 6); if (q) {
        const s32 r = lib_rand();
        mem_w16(q, 0);
        mem_w16(q + 2, ((u32)((r & 3) + 9)));
        mem_w32(q + 4, ((u32)(x)));
        mem_w32(q + 8, ((u32)(y)));
        mem_w32(q + 12, ((u32)(z)));
        mem_w16(q + 20, 0);
        mem_w16(q + 22, ((u32)((r & 0x3F) + 400)));
    } }
    const s32 dx = mem_r32s(vel) >> 9, dy = mem_r32s(vel + 4) >> 9, dz = (mem_r32s(vel + 8) >> 9) - 128;
    for (s32 k = 0; k < 8; ++k) {
        const u32 q = pool_take(debris(), 10, 7);
        if (!q) break;
        mem_w16(q, 0);
        mem_w16(q + 2, ((u32)(k + 32)));
        const s32 r = lib_rand();
        const s32 r2 = (r >> 8) | (r << 7);
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 8))));
        mem_w16(q + 16, ((u32)(dx - 128 + u8of(r2))));
        mem_w16(q + 18, ((u32)(dy + u8of(r2 >> 3) - 256)));
        mem_w16(q + 20, ((u32)(dz + u8of(r2 >> 6))));
        mem_w32(q + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 8))));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 8))));
        if (k >= 2) {
            mem_w16(q + 22, 392);
            mem_w16(q + 24, 0);
            mem_w16(q + 26, ((u32)(k + 20)));
        } else {
            mem_w16(q + 22, 147);
            mem_w16(q + 24, 5380);
            mem_w16(q + 26, ((u32)(((r >> 8) & 0x1F) + 240)));
        }
    }
}

/* 8008074C */
void explosion_air(u32 pos, u32 vel, u32 b2)
{
    
    GUEST_FRAME(f, 32);
    mem_w8(record_motion(4, 0, pos, vel) + 2, b2);
    rumble_blast(pos, 1500, 200);
    air_burst(pos, vel);
}

/* 800807A4 */
void fireball(u32 pos, u32 vel, u32 angles)
{
    
    GUEST_FRAME(f, 56);
    const s32 x = mem_r32s(pos), y = mem_r32s(pos + 4), z = mem_r32s(pos + 8);
    { const u32 p = pool_take(flashes(), 3, 7); if (p) {
        mem_w32(p, 0xEFFFFu);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 22, 0);
        mem_w32(p + 24, 0x1000100u);
    } }
    { const u32 q = pool_take(lights(), 1, 6); if (q) {
        const s32 r = lib_rand();
        mem_w16(q + 2, ((u32)((r & 3) + 9)));
        mem_w16(q, 0);
        mem_w32(q + 4, ((u32)(x)));
        mem_w32(q + 8, ((u32)(y)));
        mem_w32(q + 12, ((u32)(z)));
        mem_w32(q + 16, angles);
        mem_w16(q + 20, 1);
        mem_w16(q + 22, ((u32)((r & 0x3F) + 400)));
    } }
    const s32 dx = (0 - mem_r32s(vel)) >> 11, dy = (0 - mem_r32s(vel + 4)) >> 11, dz = (0 - mem_r32s(vel + 8)) >> 11;
    for (s32 k = 0; k < 8; ++k) {
        const u32 q = pool_take(debris(), 10, 7);
        if (!q) break;
        mem_w16(q, 0);
        mem_w16(q + 2, ((u32)(k + 24)));
        const s32 r = lib_rand();
        const s32 r2 = (r >> 8) | (r << 7);
        mem_w16(q + 16, ((u32)(dx + 2 * (u8of(r2) - 128))));
        mem_w16(q + 18, ((u32)(dy + ((r2 >> 2) & 0x1FE) - 304)));
        mem_w16(q + 20, ((u32)(dz + 2 * (u8of(r2 >> 6) - 128))));
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 9))));
        mem_w32(q + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 9))));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 9))));
        if (k >= 2) {
            mem_w16(q + 22, 392);
            mem_w16(q + 24, 0);
            mem_w16(q + 26, ((u32)(k + 20)));
        } else {
            mem_w16(q + 22, 139);
            mem_w16(q + 24, 5380);
            mem_w16(q + 26, ((u32)(((r >> 8) & 0x1F) + 240)));
            mem_w16(q + 18, mem_r16(q + 18) - 128u);
        }
    }
}

/* 800809F0 */
void explosion_big(u32 pos, u32 vel, u32 normal, u32 b2)
{
    
    GUEST_FRAME(f, 40);
    const u32 a = surface_angles(normal);
    const u32 r = record_motion(5, 0, pos, vel);
    const u32 w = mem_r32(r + 16);
    mem_w8(r + 2, b2);
    mem_w32(r + 16, (w & 0xFF000000u) | (a & 0xFFFu) | (((a >> 16) & 0xFFFu) << 12));
    fireball(pos, vel, a);
    rumble_blast(pos, 1800, 230);
}

/* 80080A94 */
void blast_small(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    { const u32 q = pool_take(lights(), 1, 6); if (q) {
        mem_w32(q, 0x29000Au);
        mem_w32(q + 4, ((u32)(x)));
        mem_w32(q + 8, ((u32)(y)));
        mem_w32(q + 12, ((u32)(z)));
        mem_w32(q + 20, 0x3200002u);
    } }
    s32 life = 800;
    for (s32 k = 0; k < 20; ++k) {
        const u32 p = pool_take(debris(), 10, 7);
        if (!p) break;
        mem_w16(p, 0);
        mem_w16(p + 2, ((u32)((k & 3) + 60)));
        const s32 r = lib_rand();
        const s32 r2 = (r >> 8) | (r << 7);
        mem_w16(p + 26, ((u32)(life)));
        life += 2;
        mem_w16(p + 16, ((u32)(2 * (u8of(r2) - 128))));
        mem_w16(p + 18, ((u32)(((r2 >> 2) & 0x1FE) - 384)));
        mem_w16(p + 20, ((u32)(2 * (u8of(r2 >> 6) - 128))));
        mem_w16(p + 22, 398);
        mem_w16(p + 24, 6658);
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 8))));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 8))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 8))));
    }
}

/* 80080C08 */
void blast_large(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    { const u32 p = pool_take(flashes(), 3, 7); if (p) {
        const s32 r = lib_rand();
        s32 order = -1;
        mem_w16(p, 0xFFFFu);
        mem_w16(p + 2, ((u32)((r & 7) + 40)));
        mem_w16(p + 22, 149);
        mem_w16(p + 18, ((u32)(-512 - (r & 0x3F))));
        mem_w16(p + 24, 528);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 16, 0);
        mem_w16(p + 20, 0);
        mem_w16(p + 26, ((u32)((r & 0x7F) + 720)));
        for (s32 k = 0; k < 7; ++k) {
            const u32 q = pool_take(flashes(), 3, 7);
            if (!q) break;
            const s32 s = lib_rand();
            mem_w16(q, ((u32)(order)));
            order -= 2;
            mem_w16(q + 2, ((u32)((s & 3) + 12)));
            mem_w32(q + 4, ((u32)(x + ((u8of(s) - 128) << 14))));
            mem_w32(q + 12, ((u32)(z + ((u8of(s >> 6) - 128) << 14))));
            mem_w16(q + 24, 256);
            mem_w16(q + 26, ((u32)(((s >> 7) & 0x7F) + 500)));
            mem_w32(q + 8, ((u32)(y)));
            mem_w16(q + 22, 0);
        }
    } }
    { const u32 q = pool_take(lights(), 1, 6); if (q) {
        const s32 r = lib_rand();
        mem_w16(q + 2, ((u32)((r & 3) + 24)));
        mem_w16(q + 20, 1);
        mem_w16(q + 22, ((u32)((r & 0x7F) + 1200)));
        mem_w16(q, 0);
        mem_w32(q + 4, ((u32)(x)));
        mem_w32(q + 8, ((u32)(y)));
        mem_w32(q + 12, ((u32)(z)));
        mem_w32(q + 16, 1024);
    } }
    const s32 top = y - 327680;
    for (s32 k = 0; k < 10; ++k) {
        const u32 p = pool_take(debris(), 10, 7);
        if (!p) break;
        const s32 r = lib_rand();
        mem_w16(p + 2, ((u32)((r & 0xF) + 30)));
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 13))));
        mem_w16(p, 0);
        mem_w32(p + 8, ((u32)(top)));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 4) - 128) << 13))));
        const s32 s = lib_rand();
        mem_w16(p + 16, ((u32)(2 * (u8of(s) - 128))));
        mem_w16(p + 18, ((u32)(((s >> 2) & 0x1FE) - 576)));
        mem_w16(p + 20, ((u32)(2 * (u8of(s >> 6) - 128))));
        mem_w16(p + 22, 141);
        mem_w16(p + 24, 7172);
        mem_w16(p + 26, ((u32)(((s >> 8) & 0x7F) + 800)));
    }
}

/* 80080F10 */
void blast_effect(u32 pos, u32 size)
{
    
    GUEST_FRAME(f, 32);
    const u32 r = record_effect(5, pos);
    mem_w32(r + 8, (mem_r32(r + 8) & 0xFFFFF00Fu) | ((size & 0xFFu) << 4));
    blast_effect_fx(pos, size);
    rumble_blast(pos, (size & 1u) ? 2600 : 1400, (size & 1u) ? 255 : 190);
}

/* 80080EB4 */
void blast_effect_fx(u32 pos, u32 size)
{
    
    GUEST_FRAME(g, 32);
    mem_w32(FRAME_AT(g, 0x10), 0x80080A94u);
    mem_w32(FRAME_AT(g, 0x14), 0x80080C08u);
    if (size & 1u) blast_large(mem_r32s(pos), mem_r32s(pos + 4), mem_r32s(pos + 8));
    else blast_small(mem_r32s(pos), mem_r32s(pos + 4), mem_r32s(pos + 8));
}
