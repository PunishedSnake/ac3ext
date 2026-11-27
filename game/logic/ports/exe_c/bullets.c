/*
 * ports/exe_c/bullets.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/bullets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_HIT_FLAGS (0x800BD0C4u)

#define K_BULLETS (0x15D0u)

#define K_BULLET_MASKS (0x33D0u)

static u32 weapons_base(void)
{ return mem_r32(G_WEAPONS); }

typedef struct Gun {
    u32 flags, life;
    u16 speed, tracer;
} Gun;

static const Gun K_GUNS[6] = {
    {0x20410u, 0x25u, 0x1580u, 0x800u}, {0x20820u, 0x18u, 0x19C0u, 0x990u},
    {0x41040u, 0x3Eu, 0x1020u, 0x4C0u}, {0x82080u, 0x23u, 0x1120u, 0u},
    {0x94103u, 0x10u, 0x35C0u, 0u},     {0x98202u, 0x10u, 0x2B00u, 0x800u},
};

static u32 effect_kind(u32 flags)
{
    if (flags & 0x20u) return 1;
    if (flags & 0x40u) return 2;
    if (flags & 0x80u) return 3;
    if (flags & 0x100u) return 4;
    if (flags & 0x200u) return 5;
    return 0;
}

/* 8006B110 */
void bullets_spawn(void)
{
    
    GUEST_FRAME(f, 0xA0);
    const u32 ra = FRAME_AT(f, 0x10), rb = FRAME_AT(f, 0x20), rot = FRAME_AT(f, 0x30), va = FRAME_AT(f, 0x50), vb = FRAME_AT(f, 0x58), rec = FRAME_AT(f, 0x60);
    for (s32 k = 0; k < mem_r32s(weapons_base() + 0x154C); ++k) {
        const u32 w = weapons_base();
        const u32 req = w + 0x1550 + 16u * ((u32)(k));
        const u32 mount = mem_r32(req + 8);
        const u32 b = w + K_BULLETS + 60u * ((u32)(mem_r16s(req)));
        mem_w32(b + 0x38, mem_r32(req + 4));
        mem_w16(va, mem_r16(mount + 0x10));
        mem_w16(va + 2, mem_r16(mount + 0x12));
        mem_w16(va + 4, mem_r16(mount + 0x14));
        rot_matrix_yxz(va, rot);
        for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
        const u32 gun = ((u32)(mem_r16s(req + 2)));
        if (gun < 6) {
            const Gun g = K_GUNS[gun];
            mem_w32(b, g.flags);
            mem_w32(b + 4, g.life);
            mem_w16(va, 0);
            mem_w16(va + 2, 0);
            mem_w16(va + 4, g.speed);
            mem_w16(vb, 0);
            mem_w16(vb + 2, 0);
            mem_w16(vb + 4, g.tracer);
        }
    void turn(u32 v, u32 out) {
            gte_mtc2(0, mem_r32(v));
            gte_mtc2(1, mem_r32(v + 4));
            gte_op(0x486012);
            mem_w32(out, gte_mfc2(25));
            mem_w32(out + 4, gte_mfc2(26));
            mem_w32(out + 8, gte_mfc2(27));
        }
        turn(va, ra);
        turn(vb, rb);
        s32 sx = 0, sy = 0, sz = 0;
        if (!(mem_r32(b) & 0x10000u)) {
            sx = (0x4000 - lib_rand()) >> 1;
            sy = (0x4000 - lib_rand()) >> 1;
            sz = (0x4000 - lib_rand()) >> 1;
        }
        if (!(mem_r32(b) & 2u)) sy -= 0x3332;
        mem_w32(b + 0x28, (mem_r32(ra) << 7) + mem_r32(mem_r32(req + 12)) + ((u32)(sx)));
        mem_w32(b + 0x2C, (mem_r32(ra + 4) << 7) + mem_r32(mem_r32(req + 12) + 4) + ((u32)(sy)));
        const u32 vz = (mem_r32(ra + 8) << 7) + mem_r32(mem_r32(req + 12) + 8) + ((u32)(sz));
        mem_w32(b + 0x30, vz);
        const u32 x = mem_r32(mount) - mem_r32(b + 0x28);
        const u32 y = mem_r32(mount + 4) - mem_r32(b + 0x2C);
        const u32 z = mem_r32(mount + 8) - vz;
        mem_w32(b + 8, x);
        mem_w32(b + 0xC, y);
        mem_w32(b + 0x10, z);
        mem_w32(b + 0x18, x + (mem_r32(rb) << 8));
        mem_w32(b + 0x1C, y + (mem_r32(rb + 4) << 8));
        mem_w32(b + 0x20, z + (mem_r32(rb + 8) << 8));
        if (mem_r32(b + 0x38) & 0x2000u) {
            mem_w32(rec, ((u32)(x)));
            mem_w32(rec + 4, mem_r32(b + 0xC));
            mem_w32(rec + 8, mem_r32(b + 0x10));
            mem_w16(rec + 0x10, mem_r16(mount + 0x10));
            mem_w16(rec + 0x12, mem_r16(mount + 0x12));
            mem_w16(rec + 0x14, mem_r16(mount + 0x14));
            record_weapon(0, ((u32)(mem_r16s(req))), rec, b + 0x28, ((u32)(mem_r16s(req + 2))));
        }
    }
    mem_w32(weapons_base() + 0x154C, 0);
}

static void surface_sound(u32 flags, u32 surface, u32* id, u32* shift)
{
    (*id) = 0x1E;
    (*shift) = 2;
    if (flags & 0x20000u) {
        if ((surface & 0xFu) == 1) (*id) = 0x23;
    } else if (flags & 0x40000u) {
        (*id) = (surface & 0xFu) == 1 ? 0x23u : 0x28u;
    } else if (flags & 0x80000u) {
        (*id) = 0x29;
        (*shift) = 1;
    }
}

/* 8006B504 */
void bullets_update(void)
{
    
    GUEST_FRAME(f, 0x2D0);
    const u32 radii = FRAME_AT(f, 0x18), expired = FRAME_AT(f, 0x218), models = FRAME_AT(f, 0x220);
    const u32 hit = FRAME_AT(f, 0x260), at = FRAME_AT(f, 0x270);
    u32 n = 0;
    for (u32 i = 0, e_at = G_SCRATCH; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 ef = mem_r32(e);
        if ((ef & 0x4200u) != 0x4200u) continue;
        ++n;
        const s32 r = mem_r16s(e + 0x4A);
        mem_w32(e_at, ((u32)(mem_r32s(e + 8) >> 12)));
        mem_w32(e_at + 4, ((u32)(mem_r32s(e + 12) >> 12)));
        mem_w32(e_at + 8, ((u32)(mem_r32s(e + 16) >> 12)));
        mem_w32(e_at + 12, ef);
        e_at += 16;
        mem_w32(radii + 8 * (n - 1), ((u32)(3 * r)));
        mem_w32(radii + 8 * (n - 1) + 4, ((u32)(r * r)));
    }
    const u32 s4 = G_SCRATCH + 16 * n;
    u32 n_models = 0;

    const u32 masks = weapons_base() + K_BULLET_MASKS;
    for (u32 grp = 0; grp < 128; grp += 32) {
        const u32 mask = mem_r32(masks + grp / 8);
        if (!mask) continue;
        for (u32 i = 0; i < 32; ++i) {
            if (!(mask & wrap_shl(1u, i))) continue;
            const u32 b = weapons_base() + K_BULLETS + 60 * (grp + i);
            const s32 vx = mem_r32s(b + 0x28), vy = mem_r32s(b + 0x2C), vz = mem_r32s(b + 0x30);
    s32 magnitude(s32 value) { return value < 0 ? wrap_neg(value) : value; }
            const s32 reach = wrap_add(wrap_add(magnitude(vx), magnitude(vy)), magnitude(vz)) >> 13;
            const s32 ny = wrap_add(mem_r32s(b + 0xC), vy) >> 12;
            const s32 nx = wrap_add(mem_r32s(b + 8), vx) >> 12;
            const s32 nz = wrap_add(mem_r32s(b + 0x10), vz) >> 12;
            const s32 reach9 = wrap_mul(reach, reach) / 9;
            if (n == 0) continue;
            const u32 team = ~(mem_r32(b + 0x38) & 0x1C0u) & 0x1C0u;
            for (u32 k = 0; k < n; ++k) {
                const u32 ea = G_SCRATCH + 16 * k;
                const u32 ef = mem_r32(ea + 12);
                if (!(ef & team)) continue;
                const s32 dx = mem_r32s(ea) - nx, dz = mem_r32s(ea + 8) - nz, dy = mem_r32s(ea + 4) - ny;
                const s32 man = (dx < 0 ? -dx : dx) + (dz < 0 ? -dz : dz) + (dy < 0 ? -dy : dy);
                if (wrap_add(mem_r32s(radii + 8 * k), reach) < man) continue;
                const s32 distanceSquared = wrap_add(wrap_add(wrap_mul(dx, dx), wrap_mul(dy, dy)), wrap_mul(dz, dz));
                if (wrap_add(mem_r32s(radii + 8 * k + 4), reach9) < distanceSquared) continue;
                const u32 e = slot(ef & 0x3Fu);
                if (ef & 0x1800u) {
                    mem_w32(models + 8 * n_models, b);
                    mem_w32(models + 8 * n_models + 4, e);
                    if (n_models < 8) ++n_models;
                    continue;
                }
                const u32 fl = mem_r32(b);
                static const u32 kDamage[6][2] = {{0x400u, 1}, {0x800u, 2}, {0x1000u, 4}, {0x2000u, 8}, {0x4000u, 0x10}, {0x8000u, 0x20}};
                for (size_t k_ = 0; k_ < AC3_COUNT(kDamage); ++k_) { const __auto_type bit = kDamage[k_][0]; const __auto_type dmg = kDamage[k_][1]; if (fl & bit) {
                        mem_w32(e + 0x54, mem_r32(e + 0x54) | dmg);
                        break;
                    } }
                mem_w32(e + 0x50, mem_r32(b + 0x38));
                mem_w32(b + 8, ((u32)(nx)) << 12);
                mem_w32(b + 0xC, ((u32)(ny)) << 12);
                mem_w32(b + 0x10, ((u32)(nz)) << 12);
                mem_w32(b + 4, 0);
                u32 id = 0x1E, shift = 2;
                if (k == 0) {
                    id = (mem_r32(b) & 0xC0000u) ? 0x2Au : 0x1Fu;
                } else if (mem_r32(b) & 0x40000u) {
                    id = 0x28;
                } else if (mem_r32(b) & 0x80000u) {
                    id = 0x29;
                    shift = 1;
                }
                sound_at_repeat(id, b + 8, shift);
                hit_sparks_recorded(b + 8, effect_kind(mem_r32(b)));
            }
        }
    }

    for (u32 k = 0; k < n_models; ++k) {
        const u32 e = mem_r32(models + 8 * k + 4), b = mem_r32(models + 8 * k);
        s32 r;
        if ((mem_r32(e) & 0x1020u) == 0x1020u && !(mem_r8(e + 5) & 2u)) {
            mem_w32(FRAME_AT(f, 0x10), G_SCRATCH);
            r = model_raycast(b + 8, b + 0x28, e, hit, G_SCRATCH, s4);
        } else {
            mem_w32(hit, mem_r32(b + 8));
            mem_w32(hit + 4, mem_r32(b + 0xC));
            mem_w32(hit + 8, mem_r32(b + 0x10));
            r = 0;
        }
        if (0x7FFFFFFE < r) continue;
        const u32 fl = mem_r32(b);
        if (fl & 0x400u) mem_w32(e + 0x54, mem_r32(e + 0x54) | 1u);
        else if (fl & 0x800u) mem_w32(e + 0x54, mem_r32(e + 0x54) | 2u);
        else if (fl & 0x1000u) mem_w32(e + 0x54, mem_r32(e + 0x54) | 4u);
        mem_w32(e + 0x50, mem_r32(b + 0x38));
        mem_w32(b + 4, 0);
        u32 id, shift;
        surface_sound(mem_r32(b), mem_r32(K_HIT_FLAGS), &(id), &(shift));
        sound_at_repeat(id, hit, shift);
        ground_hit_recorded(hit, mem_r32(K_HIT_FLAGS), effect_kind(mem_r32(b)));
    }

    const u32 world = mem_r32(G_WORLD);
    const u32 bb = world + 0x2A0, env = world + 0x244;
    const u32 masks2 = weapons_base() + K_BULLET_MASKS;
    const u32 grid = mem_r32(env + 4);
    s32 cell(s32 v) {
        s32 c = (v >> 23) + 0x80;
        if (c < 0) c &= 7;
        if (c >= 0x100) c = (c & 7) + 0xF8;
        return c;
    }
    for (u32 grp = 0; grp < 128; grp += 32) {
        const u32 mask = mem_r32(masks2 + grp / 8);
        if (!mask) continue;
        for (u32 i = 0; i < 32; ++i) {
            if (!(mask & wrap_shl(1u, i))) continue;
            const u32 b = weapons_base() + K_BULLETS + 60 * (grp + i);
            const s32 x = mem_r32s(b + 8), y = mem_r32s(b + 0xC), z = mem_r32s(b + 0x10);
            s32 tx = wrap_add(mem_r32s(b + 0x28), x), ty = wrap_add(mem_r32s(b + 0x2C), y), tz = wrap_add(mem_r32s(b + 0x30), z);
            u32 side = 0;
            if (tx < mem_r32s(bb)) { side = 4; tx = mem_r32s(bb); }
            if (mem_r32s(bb + 4) < tx) { side = 4; tx = mem_r32s(bb + 4); }
            if (ty < mem_r32s(bb + 8)) { side = 3; ty = mem_r32s(bb + 8); }
            if (mem_r32s(bb + 12) < ty) { side = 1; ty = mem_r32s(bb + 12); }
            if (tz < mem_r32s(bb + 16)) { side = 4; tz = mem_r32s(bb + 16); }
            if (mem_r32s(bb + 20) < tz) { side = 4; tz = mem_r32s(bb + 20); }
            if (side) {
                mem_w32(b + 4, 0);
                mem_w32(at, ((u32)(tx)));
                mem_w32(at + 4, ((u32)(ty)));
                mem_w32(at + 8, ((u32)(tz)));
                mem_w32(K_HIT_FLAGS, side);
                const u32 fl = mem_r32(b);
                u32 id = 0x1E, shift = 2;
                if (fl & 0x20000u) {
                    if ((side & 0xFu) == 1) id = 0x23;
                } else if (fl & 0x40000u) {
                    id = 0x28;
                } else if (fl & 0x80000u) {
                    id = 0x29;
                    shift = 1;
                }
                sound_at_repeat(id, at, shift);
                ground_hit_recorded(at, mem_r32(K_HIT_FLAGS), effect_kind(mem_r32(b)));
                continue;
            }
            const s32 c0 = cell(x) + (cell(z) << 8), c1 = cell(tx) + (cell(tz) << 8);
            mem_w32(hit, ((u32)(tx)));
            mem_w32(hit + 4, ((u32)(ty)));
            mem_w32(hit + 8, ((u32)(tz)));
            s32 r;
            if (c0 == c1) {
                const u32 tile = mem_r16(grid + 2u * ((u32)(c0))) & 0x1FFu;
                if (!tile) continue;
                const s32 top = mem_r16s(mem_r32(mem_r32(env + 8) + 4 * tile) + 0x16);
                if ((y >> 12) < top && (ty >> 12) < top) continue;
                r = ray_cell(b + 8, hit, at, G_SCRATCH);
            } else {
                r = terrain_raycast(b + 8, hit, at, G_SCRATCH);
            }
            if (0x7FFFFFFE < r) continue;
            mem_w32(b + 4, 0);
            u32 id, shift;
            surface_sound(mem_r32(b), mem_r32(K_HIT_FLAGS), &(id), &(shift));
            sound_at_repeat(id, at, shift);
            ground_hit_recorded(at, mem_r32(K_HIT_FLAGS), effect_kind(mem_r32(b)));
        }
    }

    gte_mtc2(8, 0xFA0);
    u32 n_expired = 0;
    const u32 masks3 = weapons_base() + K_BULLET_MASKS;
    for (u32 grp = 0; grp < 128; grp += 32) {
        const u32 mask_at = masks3 + grp / 8;
        u32 mask = mem_r32(mask_at);
        if (!mask) continue;
        for (u32 i = 0; i < 32; ++i) {
            const u32 bit = wrap_shl(1u, i);
            if (!(mask & bit)) continue;
            const u32 idx = grp + i;
            const u32 b = weapons_base() + K_BULLETS + 60 * idx;
            const s32 life = wrap_sub(mem_r32s(b + 4), 1);
            mem_w32(b + 4, ((u32)(life)));
            if (life < 0) {
                mask &= ~bit;
                mem_w8(expired + n_expired, idx);
                ++n_expired;
                continue;
            }
            s32 vx = mem_r32s(b + 0x28), vy = mem_r32s(b + 0x2C), vz = mem_r32s(b + 0x30);
            mem_w32(b + 8, mem_r32(b + 8) + ((u32)(vx)));
            mem_w32(b + 0x10, mem_r32(b + 0x10) + ((u32)(vz)));
            mem_w32(b + 0xC, mem_r32(b + 0xC) + ((u32)(vy)));
            mem_w32(b + 0x1C, mem_r32(b + 0x1C) + ((u32)(vy)));
            mem_w32(b + 0x18, mem_r32(b + 0x18) + ((u32)(vx)));
            mem_w32(b + 0x20, mem_r32(b + 0x20) + ((u32)(vz)));
            const u32 nf = ~mem_r32(b);
            if (nf & 2u) vy = wrap_add(vy, 0x444);
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (nf & 1u) {
                gte_mtc2(9, ((u32)(vx)));
                gte_mtc2(10, ((u32)(vy)));
                gte_mtc2(11, ((u32)(vz)));
                gte_op(0x198003D);
                vx = ((s32)(gte_mfc2(25)));
                vy = ((s32)(gte_mfc2(26)));
                vz = ((s32)(gte_mfc2(27)));
            }
            mem_w32(b + 0x28, ((u32)(vx)) << 6);
            mem_w32(b + 0x2C, ((u32)(vy)) << 6);
            mem_w32(b + 0x30, ((u32)(vz)) << 6);
        }
        mem_w32(mask_at, mask);
    }
    for (u32 k = 0; k < n_expired; ++k) {
        const u32 idx = mem_r8(expired + k);
        if (mem_r32(weapons_base() + 60 * idx + 0x1608) & 0x2000u) record_weapon(1, idx, 0, 0, 0);
    }
}
