/*
 * ports/exe_c/particle_projection.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/particle_projection.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "ac3/layers.h"

#define K_TRIG (0x800B7104u)
#define K_SCRATCH (0x1F800000u)

#define K_CONTEXT (K_SCRATCH + 28)
#define K_SAVED_ROTATION (K_CONTEXT + 56)

static s32 magnitude(s32 x)
{ return x < 0 ? wrap_neg(x) : x; }

static s32 part(s32 a, s32 b) { return (s16)a * (s16)b >> 12; }

/* 800867E4 */
u32 particle_rotation(u32 angles, u32 scale, u32 matrix)
{
    const u32 pitch = 4 * (mem_r16(angles) & 4095u), yaw = 4 * (mem_r16(angles + 2) & 4095u), roll = 4 * (mem_r16(angles + 4) & 4095u);
    const s32 cp = mem_r16s(K_TRIG + pitch + 2), sp = mem_r16s(K_TRIG + pitch);
    const s32 cy = mem_r16s(K_TRIG + yaw + 2), sy = mem_r16s(K_TRIG + yaw);
    const s32 cr = mem_r16s(K_TRIG + roll + 2), sr = mem_r16s(K_TRIG + roll);
    const s32 up = part((s32)scale, cp), along = part((s32)scale, cy), across = wrap_mul((s32)scale, sy) >> 12;
    const s32 along_sr = part(along, sr), along_cr = part(along, cr), across_cr = part(across, cr), across_sr = part(across, sr);
    const s32 last = part(sp, across_sr);
    mem_w16(matrix, (u32)(along_cr + last));
    mem_w16(matrix + 2, (u32)(part(sp, across_cr) - along_sr));
    mem_w16(matrix + 4, (u32)part(up, sy));
    mem_w16(matrix + 6, (u32)part(up, sr));
    mem_w16(matrix + 8, (u32)part(up, cr));
    mem_w16(matrix + 10, (u32)-part((s32)scale, sp));
    mem_w16(matrix + 12, (u32)(part(sp, along_sr) - across_cr));
    mem_w16(matrix + 14, (u32)(across_sr + part(sp, along_cr)));
    mem_w16(matrix + 16, (u32)part(along, cp));
    return (u32)last;
}

/* 80086948: the view, turned by it */
u32 particle_compose_rotation(u32 matrix)
{
    s16 m[9];
    matrix_at(m, matrix);
    matrix_mul(geom.rot, geom.rot, m);
    return (u16)geom.rot[2];
}

/* where in its pixel the particle being drawn is (spot_frac) */
u8 g_particle_frac;
u16 g_particle_depth;
int g_layer_particles = !!(LAYER_DEFAULT & LAYER_PARTICLES);
u32 g_particle_exact, g_particle_fallback;

/* 800854B8 */
u32 particle_spray_draw(u32 bank)
{
    
    GUEST_FRAME(frame, 0x40);
    u32 count = 0;
    u8 frac[96];
    /* The scratchpad sample is fixed at eight bytes. The emitter consumes
     * only the first two 32-bit groups. No writes into guest storage. */
    u16 depth_of[64];
    const int exact = g_layer_particles;
    for (u32 group = 0; group < 3; ++group) {
        u32 mask = mem_r32(bank + 4 * group);
        mem_w32(K_CONTEXT + 40 + 4 * group, 0);
        for (u32 bit = 0; mask; ++bit, mask >>= 1) {
            if (!(mask & 1u)) continue;
            const u32 particle = bank + 12 + 896 * group + 28 * bit;
            if (mem_r16s(particle) < 0) continue;
            const s32 x = wrap_sub(mem_r32s(particle + 4), mem_r32s(K_SCRATCH + 8)) >> 12;
            if (((u32)(x)) + 32768u > 65535u) continue;
            const s32 y = wrap_sub(mem_r32s(particle + 8), mem_r32s(K_SCRATCH + 12)) >> 12;
            if (((u32)(y)) + 32768u > 65535u) continue;
            const s32 z = wrap_sub(mem_r32s(particle + 12), mem_r32s(K_SCRATCH + 16)) >> 12;
            if (((u32)(z)) + 32768u > 65535u) continue;
            const s32 size = mem_r16s(particle + 26);
            const u32 sample = K_CONTEXT + 100 + 8 * count;
            mem_w16(sample + 6, size);
            const bool close = size < 256 && magnitude(x) + magnitude(y) + magnitude(z) < 1024;
            Spot at;
            geom_project(&at, close ? v3(2 * x, 2 * y, 2 * z) : v3(x, y, z));
            const s32 nearPlane = mem_r16s(K_SCRATCH + 26);
            const s32 depth = at.view.z;
            if (depth < nearPlane) continue;
            const s32 adjustedDepth = depth >> (close ? 1 : 0);
            const s32 numerator = wrap_mul(size, nearPlane);
            if (!adjustedDepth) unported(0x80085688u, "particle projection division by zero");
            if (adjustedDepth == -1 && numerator == ((s32)(0x80000000u)))
                unported(0x800856A0u, "particle projection division overflow");
            const s32 radius = ((s32)(wrap_div(numerator, adjustedDepth).lo));
            if (!radius) continue;
            const u32 screen = at.xy;
            if (radius + 160 < magnitude(((s16)(screen)))) { mem_w16(sample + 6, radius); continue; }
            mem_w16(sample + 6, radius);
            if (radius + 120 < magnitude(((s32)(screen)) >> 16)) continue;
            s32 layer = (adjustedDepth >> 3) - 1;
            mem_w32(sample, screen);
            if (layer >= 4095) layer = 4094;
            else if (layer < 0) layer = 0;
            mem_w16(sample + 4, layer);
            frac[count] = (u8)spot_frac(&at);
            if (exact && group < 2)
                depth_of[count] = adjustedDepth > 0 && adjustedDepth <= 65535 ? (u16)adjustedDepth : 0;
            ++count;
            const u32 visible = K_CONTEXT + 40 + 4 * group;
            mem_w32(visible, mem_r32(visible) | (1u << bit));
        }
    }
    if (!count) return K_SAVED_ROTATION;
    matrix_put(K_SAVED_ROTATION, geom.rot);
    mem_w32(K_CONTEXT + 88, 0xFFFFFFFFu);
    mem_w32(K_CONTEXT, mem_r32(K_SCRATCH)); mem_w32(K_CONTEXT + 4, mem_r32(K_SCRATCH + 4));
    const u32 colors = mem_r32(mem_r32(G_WORLD) + 616);
    mem_w32(K_CONTEXT + 96, (mem_r32(colors + 16) & 0xFFFFFFu) | 0x2E000000u);
    u32 sampleIndex = 0;
    for (u32 group = 0; group < 2; ++group) {
        u32 mask = mem_r32(K_CONTEXT + 40 + 4 * group);
        for (u32 bit = 0; mask; ++bit, mask >>= 1) {
            if (!(mask & 1u)) continue;
            const u32 particle = bank + 12 + 896 * group + 28 * bit;
            mem_w32(K_CONTEXT + 16, 0u - ((u32)(mem_r16s(K_SCRATCH + 24))));
            const u32 kind = mem_r16(particle + 24);
            const u32 type = ((kind >> 4) & 15u) < 4 ? (kind >> 4) & 15u : 3u;
            g_particle_frac = frac[sampleIndex];
            if (exact) {
                g_particle_depth = depth_of[sampleIndex];
                if (g_particle_depth) ++g_particle_exact;
                else ++g_particle_fallback;
            }
            const u32 sample = K_CONTEXT + 100 + 8 * sampleIndex++;
            mem_w32(K_CONTEXT + 8, (kind >> 8) & 3u); mem_w32(K_CONTEXT + 12, kind & 15u);
            mem_w32(FRAME_AT(frame, 0x10), bank);
            switch (type) {
            case 0: particle_puff(K_CONTEXT, sample, particle); break;
            case 1: particle_growing_puff(K_CONTEXT, sample, particle); break;
            case 2: particle_splash(K_CONTEXT, sample, particle); break;
            case 3: particle_pulse(K_CONTEXT, sample, particle); break;
            }
            if (exact) g_particle_depth = 0;
        }
    }
    mem_w32(K_SCRATCH + 4, mem_r32(K_CONTEXT + 4));
    geom_rot_at(K_SAVED_ROTATION);
    return K_SAVED_ROTATION;
}
