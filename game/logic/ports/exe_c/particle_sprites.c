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

static u32 packed(s32 x, s32 y)
{ return (signed_word(x) & 0xFFFFu) | (signed_word(y) << 16); }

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
            const u32 cosine = sineCosine >> 16;
            gte_ctc2(0, cosine | ((0u - sineCosine) << 16));
            gte_ctc2(2, cosine); gte_ctc2(1, sineCosine << 16);
            gte_ctc2(3, 0); gte_ctc2(4, 4096);
        }
        if (offset) {
            gte_mtc2(0, offset); gte_op(0x486012u);
            centerX = wrap_add(centerX, ((s32)(gte_mfc2(25))));
            centerY = wrap_add(centerY, ((s32)(gte_mfc2(26))));
        }
        const s32 halfWidth = mem_r16(context + K_WIDTH) >> 1;
        const s32 height = mem_r16s(context + K_HEIGHT);
        gte_mtc2(0, packed(halfWidth, height >> 1)); gte_op(0x486012u);
        upperX = ((s32)(gte_mfc2(25))); upperY = ((s32)(gte_mfc2(26)));
        gte_mtc2(0, packed(halfWidth, -((height + 1) >> 1))); gte_op(0x486012u);
        lowerX = ((s32)(gte_mfc2(25))); lowerY = ((s32)(gte_mfc2(26)));
    } else {
        centerX += mem_r16s(context + K_OFFSET); centerY += mem_r16s(context + K_OFFSET + 2);
        upperX = lowerX = mem_r16s(context + K_WIDTH) >> 1;
        const s32 height = mem_r16s(context + K_HEIGHT);
        upperY = height >> 1; lowerY = (1 - height) >> 1;
    }
    dr_xy4(q, dr_pt(wrap_sub(centerX, upperX), wrap_sub(centerY, upperY)), dr_pt(wrap_add(centerX, lowerX), wrap_add(centerY, lowerY)),
           dr_pt(wrap_sub(centerX, lowerX), wrap_sub(centerY, lowerY)), dr_pt(wrap_add(centerX, upperX), wrap_add(centerY, upperY)));
    if (gte_fast_on) {   /* native: whole-pixel offsets from the projected centre share its fraction */
        const u16 f = (u16)gte_value_frac(mem_r32(context + K_CENTER));
        if (f) { const u16 fr[4] = { f, f, f, f }; dr_notes(q, fr, NULL, NOTE_DEPTH_ENTRY); }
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
    const s32 progress = age * 4096 / (lifetime ? lifetime : 1);
    const u32 variant = mem_r32(context + K_VARIANT);
    const s32 size = mem_r16s(sample + 6);
    gte_mtc2(25, 6); gte_mtc2(9, 10); gte_mtc2(8, signed_word(progress)); gte_mtc2(26, signed_word(size));
    gte_mtc2(10, signed_word(variant ? 2 * size : size));
    mem_w32(context + K_ANGLE, mem_r32(context + K_ANGLE) + (signed_word(age) << ((variant + 5) & 31u)));
    gte_op(0x1A8003Eu);
    gte_ctc2(21, 60); gte_ctc2(22, 60); gte_ctc2(23, 60); gte_mtc2(6, 0x2E535353u);
    const s32 grownSize = ((s32)(gte_mfc2(26))), index = ((s32)(gte_mfc2(25)));
    mem_w16(context + K_HEIGHT, grownSize); mem_w16(context + K_WIDTH, grownSize);
    gte_op(0x780010u);
    const u32 blend = mem_r32(context + K_BLEND), run = gr_pos();
    if (grownSize < 8) mem_w32(context + K_ANGLE, 0);
    GsPoly *q = dr_poly(gte_mfc2(22));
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
    const s32 progress = age * 4096 / (originalLifetime ? originalLifetime : 1);
    const u32 lookup = signed_word(progress < 2048 ? progress : progress - 2048);
    const s32 cosine = mem_r16s(K_ANGLES + 2 + ((lookup << 1) & 0x3FFCu));
    const s32 envelope = progress < 2048 ? 4096 - cosine : cosine;
    const u32 color = mem_r32(context + K_COLOR);
    gte_mtc2(8, signed_word(4608 - (envelope >> 1))); gte_mtc2(6, color);
    gte_ctc2(21, (color & 255u) << 2); gte_ctc2(22, ((color >> 8) & 255u) << 2);
    gte_ctc2(23, (color >> 14) & 0x3FCu);
    const s32 size = mem_r16s(sample + 6);
    const s32 width = progress < 2048 ? wrap_mul(size, wrap_add(progress, 682)) / 2730 : size;
    gte_op(0x780010u);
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
    GsPoly *q = dr_poly(gte_mfc2(22));
    dr_tex(q, 0x40D60000u | from, 0x00370000u | to, bottom | from, bottom | to);
    particle_quad(context, q);
    return link_sprite(context, sample, run);
}
