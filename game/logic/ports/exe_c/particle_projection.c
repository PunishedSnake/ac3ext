/*
 * ports/exe_c/particle_projection.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/particle_projection.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_TRIG (0x800B7104u)
#define K_SCRATCH (0x1F800000u)

#define K_CONTEXT (K_SCRATCH + 28)
#define K_SAVED_ROTATION (K_CONTEXT + 56)

typedef struct Product {
    s32 x, y, z;
} Product;

static Product products(Gte* gte)
{
    return {((s32)(gte_mfc2(25))), ((s32)(gte_mfc2(26))), ((s32)(gte_mfc2(27)))};
}

typedef struct Column {
    u32 x, y, z;
} Column;

static Column rotated_column(Gte* gte)
{ return {gte_mfc2(9), gte_mfc2(10), gte_mfc2(11)}; }

static s32 magnitude(s32 x)
{ return x < 0 ? wrap_neg(x) : x; }

/* 800867E4 */
u32 particle_rotation(u32 angles, u32 scale, u32 matrix)
{
    
    const u32 pitch = 4 * (mem_r16(angles) & 4095u), yaw = 4 * (mem_r16(angles + 2) & 4095u);
    const s32 cp = mem_r16s(K_TRIG + pitch + 2), spitch = mem_r16s(K_TRIG + pitch);
    const s32 cy = mem_r16s(K_TRIG + yaw + 2), sy = mem_r16s(K_TRIG + yaw);
    gte_mtc2(8, scale); gte_mtc2(9, spitch); gte_mtc2(10, cp); gte_mtc2(11, cy);
    gte_op(0x198003Du); const Product scaled = products(&(g_gte));
    const u32 roll = 4 * (mem_r16(angles + 4) & 4095u);
    const s32 cr = mem_r16s(K_TRIG + roll + 2), sr = mem_r16s(K_TRIG + roll);
    gte_mtc2(8, scaled.y); gte_mtc2(9, sy); gte_mtc2(10, sr); gte_mtc2(11, cr);
    mem_w16(matrix + 10, wrap_neg(scaled.x));
    gte_op(0x198003Du); const Product pitchProducts = products(&(g_gte));
    const s32 scaledYawSine = wrap_mul(((s32)(scale)), sy) >> 12;
    gte_mtc2(8, scaled.z); gte_mtc2(9, sr); gte_mtc2(10, cr); gte_mtc2(11, cp);
    mem_w16(matrix + 4, pitchProducts.x); mem_w16(matrix + 6, pitchProducts.y);
    gte_op(0x198003Du); mem_w16(matrix + 8, pitchProducts.z);
    const Product yawProducts = products(&(g_gte));
    gte_mtc2(8, scaledYawSine); gte_mtc2(9, cr); gte_mtc2(10, sr);
    mem_w16(matrix + 16, yawProducts.z); gte_op(0x198003Du);
    const Product crossed = products(&(g_gte));
    gte_mtc2(8, spitch); gte_mtc2(9, crossed.x); gte_mtc2(10, yawProducts.x); gte_mtc2(11, yawProducts.y);
    gte_op(0x198003Du); const Product pitchCrossed = products(&(g_gte));
    gte_mtc2(8, spitch); gte_mtc2(9, crossed.y);
    mem_w16(matrix + 2, wrap_sub(pitchCrossed.x, yawProducts.x)); gte_op(0x198003Du);
    mem_w16(matrix + 12, wrap_sub(pitchCrossed.y, crossed.x));
    mem_w16(matrix + 14, wrap_add(crossed.y, pitchCrossed.z));
    const u32 lastProduct = gte_mfc2(25);
    mem_w16(matrix, yawProducts.y + lastProduct);
    return lastProduct;
}

/* 80086948 */
u32 particle_compose_rotation(u32 matrix)
{
    
    gte_mtc2(9, mem_r16s(matrix)); gte_mtc2(10, mem_r16s(matrix + 6)); gte_mtc2(11, mem_r16s(matrix + 12));
    const s32 secondX = mem_r16s(matrix + 2), secondY = mem_r16s(matrix + 8);
    gte_op(0x49E012u); const s32 secondZ = mem_r16s(matrix + 14);
    const Column first = rotated_column(&(g_gte));
    gte_mtc2(9, secondX); gte_mtc2(10, secondY); gte_mtc2(11, secondZ); gte_op(0x49E012u);
    const s32 thirdX = mem_r16s(matrix + 4), thirdY = mem_r16s(matrix + 10), thirdZ = mem_r16s(matrix + 16);
    const Column second = rotated_column(&(g_gte));
    gte_mtc2(9, thirdX); gte_mtc2(10, thirdY); gte_mtc2(11, thirdZ); gte_op(0x49E012u);
    const Column third = rotated_column(&(g_gte));
    gte_ctc2(0, (first.x & 65535u) | (second.x << 16));
    gte_ctc2(1, (first.y << 16) | (third.x & 65535u));
    gte_ctc2(2, (second.y & 65535u) | (third.y << 16));
    gte_ctc2(3, (first.z & 65535u) | (second.z << 16)); gte_ctc2(4, third.z);
    return third.x & 65535u;
}

/* 800854B8 */
u32 particle_spray_draw(u32 bank)
{
    
    GUEST_FRAME(frame, 0x40);
    u32 count = 0;
    struct Exact {
        Gte::Exact centre;
        double radius = 0;
    };
    Exact exact[256] = {};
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
            gte_mtc2(0, (((u32)(close ? 2 * x : x)) & 65535u) |
                (((u32)(close ? 2 * y : y)) << 16));
            gte_mtc2(1, close ? 2 * z : z);
            const s32 nearPlane = mem_r16s(K_SCRATCH + 26);
            gte_op(0x180001u);
            const s32 depth = ((s32)(gte_mfc2(27)));
            if (depth < nearPlane) continue;
            const s32 adjustedDepth = depth >> (close ? 1 : 0);
            const s32 numerator = wrap_mul(size, nearPlane);
            if (!adjustedDepth) unported(0x80085688u, "particle projection division by zero");
            if (adjustedDepth == -1 && numerator == ((s32)(0x80000000u)))
                unported(0x800856A0u, "particle projection division overflow");
            const s32 radius = ((s32)(wrap_div(numerator, adjustedDepth).lo));
            if (!radius) continue;
            const u32 screen = gte_mfc2(14);
            if (radius + 160 < magnitude(((s16)(screen)))) { mem_w16(sample + 6, radius); continue; }
            mem_w16(sample + 6, radius);
            if (radius + 120 < magnitude(((s32)(screen)) >> 16)) continue;
            s32 layer = (adjustedDepth >> 3) - 1;
            mem_w32(sample, screen);
            if (layer >= 4095) layer = 4094;
            else if (layer < 0) layer = 0;
            mem_w16(sample + 4, layer);
            if (count < exact.size()) {
                const Gte::Exact& e = g_gte_exact_fifo[2];
                exact[count].centre = e;
                exact[count].radius = e.ok && e.vz > 0 ? ((double)(numerator)) / (e.vz / (close ? 2.0 : 1.0)) /
                                                             ((double)(radius))
                                                       : 0.0;
            }
            ++count;
            const u32 visible = K_CONTEXT + 40 + 4 * group;
            mem_w32(visible, mem_r32(visible) | (1u << bit));
        }
    }
    if (!count) return K_SAVED_ROTATION;
    for (u32 word = 0; word < 5; ++word) mem_w32(K_SAVED_ROTATION + 4 * word, gte_cfc2(word));
    gte_mtc2(1, 0);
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
            const u32 index = sampleIndex;
            const u32 sample = K_CONTEXT + 100 + 8 * sampleIndex++;
            mem_w32(K_CONTEXT + 8, (kind >> 8) & 3u); mem_w32(K_CONTEXT + 12, kind & 15u);
            mem_w32(FRAME_AT(frame, 0x10), bank);
            const u32 first = mem_r32(K_CONTEXT + 4);
            if (index < exact.size()) fx_begin(mem_r32(sample), &(exact[index].centre), exact[index].radius);
            switch (type) {
            case 0: particle_puff(K_CONTEXT, sample, particle); break;
            case 1: particle_growing_puff(K_CONTEXT, sample, particle); break;
            case 2: particle_splash(K_CONTEXT, sample, particle); break;
            case 3: particle_pulse(K_CONTEXT, sample, particle); break;
            }
            fx_record(first, mem_r32(K_CONTEXT + 4));
            fx_end();
        }
    }
    mem_w32(K_SCRATCH + 4, mem_r32(K_CONTEXT + 4));
    for (u32 word = 0; word < 5; ++word) gte_ctc2(word, mem_r32(K_SAVED_ROTATION + 4 * word));
    return K_SAVED_ROTATION;
}
