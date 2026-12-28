/*
 * ports/exe_c/particle_sprites.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/particle_sprites.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_ANGLES (0x800B7104u)

#define K_ORDER_TABLE (0)
#define K_PACKETS (4)
#define K_BLEND (8)
#define K_VARIANT (12)

#define K_ANGLE (16)
#define K_WIDTH (20)
#define K_HEIGHT (22)
#define K_OFFSET (24)
#define K_CENTER (28)

#define K_CACHED_ANGLE (88)
#define K_COLOR (96)

static u32 signed_word(s32 value)
{ return ((u32)(value)); }

static void atlas_frame(GsPoly *q, s32 index, s32 size)
{
    const u32 shift = size < 17 ? 1u : 0u;
    const u32 column = (signed_word(index) & 3u) << 6;
    const s32 row = ((s32)(signed_word(index >> 2) << 6));
    const u32 left = (u8)(column >> shift), right = (u8)(((column + 64) >> shift) - 1);
    const u32 top = (u32)(u8)(row >> shift) << 8, bottom = (u32)(u8)(((row + 64) >> shift) - 1) << 8;
    q->uv[0] = top | left; q->uv[1] = top | right; q->uv[2] = bottom | left; q->uv[3] = bottom | right;
}

/* the records from run on, at the sample's place in the picture */
static u32 link_sprite(u32 context, u32 sample, u32 run)
{
    mem_w32(context + K_PACKETS, dr_link(mem_r32(context + K_ORDER_TABLE) + 4u * signed_word(mem_r16s(sample + 4)), run, mem_r32(context + K_PACKETS)));
    return mem_r32(context + K_PACKETS);
}

extern u16 g_particle_depth;
extern u8 g_particle_frac;     /* (particle_projection.c) */

/* 8008591C */
static void particle_quad(u32 context, GsPoly *q)
{
    
    s32 centerX = mem_r16s(context + K_CENTER), centerY = mem_r16s(context + K_CENTER + 2);
    const u32 angle = (mem_r32(context + K_ANGLE) >> 2) & 0xFFFu;
    s32 upperX, upperY, lowerX, lowerY;
    if (angle) {
        const u32 offset = mem_r32(context + K_OFFSET);
        if (angle != mem_r32(context + K_CACHED_ANGLE)) {
            const u32 sineCosine = mem_r32(K_ANGLES + 4 * angle);
            mem_w32(context + K_CACHED_ANGLE, angle);
            geom_turn((s16)sineCosine, (s32)sineCosine >> 16);
        }
        if (offset) {
            const V3 by = in_view(v3((s16)offset, (s32)offset >> 16, 0));
            centerX = wrap_add(centerX, by.x);
            centerY = wrap_add(centerY, by.y);
        }
        const s32 halfWidth = mem_r16(context + K_WIDTH) >> 1;
        const s32 height = mem_r16s(context + K_HEIGHT);
        const V3 upper = in_view(v3(halfWidth, height >> 1, 0)), lower = in_view(v3(halfWidth, -((height + 1) >> 1), 0));
        upperX = upper.x; upperY = upper.y;
        lowerX = lower.x; lowerY = lower.y;
    } else {
        centerX += mem_r16s(context + K_OFFSET); centerY += mem_r16s(context + K_OFFSET + 2);
        upperX = lowerX = mem_r16s(context + K_WIDTH) >> 1;
        const s32 height = mem_r16s(context + K_HEIGHT);
        upperY = height >> 1; lowerY = (1 - height) >> 1;
    }
    dr_xy4(q, dr_pt(wrap_sub(centerX, upperX), wrap_sub(centerY, upperY)), dr_pt(wrap_add(centerX, lowerX), wrap_add(centerY, lowerY)),
           dr_pt(wrap_sub(centerX, lowerX), wrap_sub(centerY, lowerY)), dr_pt(wrap_add(centerX, upperX), wrap_add(centerY, upperY)));
    dr_fine(q, g_particle_frac);
    if (g_particle_depth && (q->op & 2)) {
        q->notes |= NOTE_SPRITE_Z;
        q->z[0] = g_particle_depth;
    }
}

/* 80085A94 */
u32 particle_puff(u32 context, u32 sample, u32 particle)
{
    
    GUEST_FRAME(frame, 0x28);
    const s32 age = mem_r16s(particle), lifetime = mem_r16s(particle + 2);
    const s32 index = 10 * age / (lifetime ? lifetime : 1) + 6;
    const s32 size = mem_r16s(sample + 6);
    mem_w32(context + K_OFFSET, 0); mem_w32(context + K_CENTER, mem_r32(sample));
    mem_w16(context + K_HEIGHT, size); mem_w16(context + K_WIDTH, size);
    if (size < 8) mem_w32(context + K_ANGLE, 0);
    const u32 blend = mem_r32(context + K_BLEND), run = gr_pos();
    GsPoly *q = dr_poly(0x2E838383u);
    particle_quad(context, q); atlas_frame(q, index, size);
    q->clut = blend ? 0x4016 : 0x4056;
    q->tpage = blend ? 0x17u | ((blend & 3u) << 5) : 0x17u;
    if (!(blend & 1u)) dr_state(0xE1000220u);
    return link_sprite(context, sample, run);
}

/* 80085C8C */
u32 particle_growing_puff(u32 context, u32 sample, u32 particle)
{
    
    GUEST_FRAME(frame, 0x18);
    const s32 age = mem_r16s(particle), lifetime = mem_r16s(particle + 2);
    const s32 progress = half_ticks(age) * 2048 / (lifetime ? lifetime : 1);
    const u32 variant = mem_r32(context + K_VARIANT);
    const s32 size = mem_r16s(sample + 6);
    mem_w32(context + K_ANGLE, mem_r32(context + K_ANGLE) + (signed_word(half_ticks(age)) << ((variant + 4) & 31u)));
    geom_far(60, 60, 60);
    const s32 grownSize = size + ((s16)(variant ? 2 * size : size) * (s16)progress >> 12), index = 6 + (10 * (s16)progress >> 12);
    mem_w16(context + K_HEIGHT, grownSize); mem_w16(context + K_WIDTH, grownSize);
    const u32 blend = mem_r32(context + K_BLEND), run = gr_pos();
    if (grownSize < 8) mem_w32(context + K_ANGLE, 0);
    GsPoly *q = dr_poly(hazed(0x2E535353u, (s16)progress));
    atlas_frame(q, index, grownSize);
    q->clut = 0x40D6u;
    q->tpage = (blend & 1u) ? 0x37u : 0x17u | ((blend & 3u) << 5);
    mem_w32(context + K_OFFSET, 0); mem_w32(context + K_CENTER, mem_r32(sample));
    particle_quad(context, q);
    if (!(blend & 1u)) dr_state(0xE1000220u);
    return link_sprite(context, sample, run);
}

/* 80085EAC */
u32 particle_splash(u32 context, u32 sample, u32 particle)
{
    
    GUEST_FRAME(frame, 0x18);
    const s32 age = mem_r16s(particle), lifetime = mem_r16s(particle + 2);
    const u32 variant = mem_r32(context + K_VARIANT);
    const s32 index = age * (variant == 3 ? 8 : 6) / (lifetime ? lifetime : 1);
    const u32 textureX = signed_word(index) << 5;
    const u32 textureY = ((s32)(variant)) < 2 ? 0u : variant == 3 ? 64u : 32u;
    const u32 blend = mem_r32(context + K_BLEND), run = gr_pos();
    GsPoly *q = dr_poly(mem_r32(context + K_COLOR));
    dr_tex(q, (((variant + 260) << 6) | 0x16u) << 16 | (textureY << 8) | textureX,
           ((blend & 1u) ? 0x38u : 0x18u | ((blend & 3u) << 5)) << 16 | (textureY << 8) | (textureX + 31),
           ((textureY + 31) << 8) | textureX, ((textureY + 31) << 8) | (textureX + 31));
    const s32 width = mem_r16s(sample + 6), height = textureY < 64 ? width + (width >> 1) : width;
    mem_w16(context + K_WIDTH, width); mem_w16(context + K_HEIGHT, height);
    mem_w16(context + K_OFFSET, 0); mem_w16(context + K_OFFSET + 2, ((height >> 3) - height) >> 1);
    mem_w32(context + K_CENTER, mem_r32(sample));
    particle_quad(context, q);
    if (!(blend & 1u)) dr_state(0xE1000220u);
    return link_sprite(context, sample, run);
}

/* 800860A4 */
u32 particle_pulse(u32 context, u32 sample, u32 particle)
{
    
    GUEST_FRAME(frame, 0x20);
    const s32 age = mem_r16s(particle), originalLifetime = mem_r16s(particle + 2);
    mem_w16(context + 32, (age + originalLifetime) & 2);
    mem_w16(context + 34, ((originalLifetime & 1) << 6) + 128);
    const s32 progress = half_ticks(age) * 2048 / (originalLifetime ? originalLifetime : 1);
    const u32 lookup = signed_word(progress < 2048 ? progress : progress - 2048);
    const s32 cosine = mem_r16s(K_ANGLES + 2 + ((lookup << 1) & 0x3FFCu));
    const s32 envelope = progress < 2048 ? 4096 - cosine : cosine;
    const u32 color = mem_r32(context + K_COLOR);
    geom_far((s32)(color & 255u) << 2, (s32)(color >> 8 & 255u) << 2, (s32)(color >> 14 & 0x3FCu));
    const s32 size = mem_r16s(sample + 6);
    const s32 width = progress < 2048 ? wrap_mul(size, wrap_add(progress, 682)) / 2730 : size;
    s32 scaledHeight = wrap_mul(size, envelope + 682);
    if (scaledHeight < 0) scaledHeight = wrap_add(scaledHeight, 4095);
    const s32 height = scaledHeight >> 12;
    mem_w16(context + K_WIDTH, width); mem_w16(context + K_HEIGHT, height);
    mem_w16(context + K_OFFSET + 2, ((scaledHeight >> 15) - height) >> 1);
    mem_w16(context + K_OFFSET, 0); mem_w32(context + K_CENTER, mem_r32(sample));
    const u32 shift = height < 17 ? 1u : 0u;
    const s32 textureX = mem_r16s(context + 34);
    const s32 left = textureX >> shift, right = ((textureX + 64) >> shift) - 1;
    const bool mirrored = mem_r16s(context + 32) == 0;
    const u32 from = (u8)(mirrored ? right : left), to = (u8)(mirrored ? left : right), bottom = ((64u >> shift) - 1) << 8;
    const u32 run = gr_pos();
    GsPoly *q = dr_poly(hazed(color, (s16)(4608 - (envelope >> 1))));
    dr_tex(q, 0x40D60000u | from, 0x00370000u | to, bottom | from, bottom | to);
    particle_quad(context, q);
    return link_sprite(context, sample, run);
}
