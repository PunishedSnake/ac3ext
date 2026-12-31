/*
 * gs/gs_clouds.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * The lumps the clouds are put together from (GsPuff: logic/clouds.c places
 * and lights them). What the game's own quads cannot do and the GS can: how
 * much of the picture a texel takes away is the texel's own (Cs As + Cd (1 -
 * As)), so a cloud can be bright above, dark below, and thin at its edges.
 * The picture (cloud_puffs.h) has eight bits a texel, four of light and four
 * of alpha; its palette of 256 makes a grey and an alpha of each before the
 * filter mixes them. Both lie in one texture slot of the ground's.
 *
 * Tested against the Z buffer, never written there. Compiled as part of
 * gs_backend.c; not built on its own.
 */
#include "cloud_puffs.h"

enum { CLOUDS_ID = 1072, CLOUDS_PALETTE = 124 };       /* TexSlot.tpy, beside the canvas's; the palette's block in the slot */

static int clouds_slot(void)
{
    for (int k = 0; k < TEXC_SLOTS; k++)
        if (s_slots[k].valid && s_slots[k].tpx == TP_SLOT && s_slots[k].tpy == CLOUDS_ID) { s_slots[k].used = ++s_use_clock; return TEXC_BLOCK0 + k * TEXC_SLOT_BLKS; }
    const int i = texture_slot_free(1);
    TexSlot *s = &s_slots[i];
    s->tpx = TP_SLOT; s->tpy = CLOUDS_ID; s->depth = 0; s->ver = 1; s->valid = 1; s->used = ++s_use_clock; s->head = i;
    memset(s->tver, 0, sizeof s->tver);
    const int blk = TEXC_BLOCK0 + i * TEXC_SLOT_BLKS;
    for (int half = 0; half < 2; half++) tp_put(blk, 4, 0, 64 * half, 256, 64, GS_PSM_8, k_cloud_puffs + 16384 * half, 16384);
    static uint32_t palette[256] __attribute__((aligned(16)));
    for (int k = 0; k < 256; k++) {
        /* (CSM1 has the second and third eight of each thirty-two changed over) */
        const int at = (k & 0xE7) | (k & 8) << 1 | (k & 16) >> 1, light = 77 + (k >> 4) * 178 / 15;       /* 0.3 to 1 of 255 */
        palette[at] = (uint32_t)light * 0x010101u | (uint32_t)((k & 15) * 128 / 15) << 24;
    }
    tp_put(blk + CLOUDS_PALETTE, 1, 0, 0, 16, 16, GS_PSM_32, palette, 1024);
    ad(GS_REG_TEXFLUSH, 0);
    s_tex0 = ~0ull;
    return blk;
}

#ifdef AC3_EMOTION_POOL_H
/* Z. A+D writes to ST and XYZ2 leave the last RGBAQ alone. Start
 * every new tag with an explicit Q of 1, including after a packet split.
 * A zero mask is safe only with modulated texture alpha and TEST
 * rejecting zero with KEEP, as set below. */
static inline unsigned puff_colours(const GsPuff *p)
{
    if (!((p->rgba[0] | p->rgba[1] | p->rgba[2] | p->rgba[3]) >> 24)) return 0;
    return 1u | ((p->rgba[1] != p->rgba[0]) << 1) | ((p->rgba[2] != p->rgba[1]) << 2)
              | ((p->rgba[3] != p->rgba[2]) << 3);
}
#endif

void gsb_puffs(RasterState *env, const GsPuff *p, int n)
{
    static struct { uint32_t epoch; int valid; RasterState rs; } s_kept;
    if (!n || s_mirrored) return;
    ZONE(Z_G_POLY);
    if (!s_kept.valid || s_kept.epoch != s_state_epoch || words_differ(&s_kept.rs, env, sizeof *env)) {
        RasterState rs = *env;
        const PrimState look = { 0, 0, 1, 1, 1, 0, 0, 0, 0, 0 };
        s_sq = 0;
        apply_state(&rs, &look, 0);                     /* the target, its scissor; the rest is this one's own */
        s_kept.valid = 0;
        if (s_hr_draw < 0) return;
        mark_drawn(&rs);
        const int blk = clouds_slot();
        set_flag(GS_REG_DTHE, g_gs_dither, &s_dthe);
        set_flag(GS_REG_PABE, 0, &s_pabe);
        set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
        set_reg(GS_REG_TEST_2, GS_SET_TEST(1, 6, 0, 0, rs.mask_check, 0, 1, 1), &s_test);
        set_reg(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), &s_tex1_2);
        set_reg(GS_REG_TEX0_2, GS_SET_TEX0(blk, 4, GS_PSM_8, 8, 7, 1, 0, blk + CLOUDS_PALETTE, GS_PSM_32, 0, 0, 1), &s_tex0);
        s_run.valid = 0;
        ++s_state_epoch;
        s_kept.valid = 1; s_kept.epoch = s_state_epoch; s_kept.rs = *env;
    }
    z_apply(s_world_z ? 2 : 0);
#ifdef AC3_EMOTION_POOL_H
    uint32_t previous=0;
    int previous_tag=-1, previous_packet=-1;
#endif
    for (; n > 0; n--, p++) {
        unsigned colours = 15, words = 13;
#ifdef AC3_EMOTION_POOL_H
        if (ep_stats.stages & EP_CLOUD) {
            colours = puff_colours(p);
            ++ep_stats.clouds;
            if (!colours) {
                ++ep_stats.clouds_empty;
                ep_stats.clouds_qw += 13;
                continue;
            }
            words = 10 + ((colours >> 1) & 1) + ((colours >> 2) & 1) + (colours >> 3);
            if (s_world.state > 0) ++ep_stats.cloud_pending;
        }
#endif
        const uint32_t z = s_world_z ? zval_sz(p->z) : 0, u0 = (p->kind & 3) * 64, v0 = (p->kind >> 2 & 1) * 64;
        /* (its own picture's edge, which is empty, for all that is past it: a
         * near lump's corners may lie anywhere) */
        set_reg(GS_REG_CLAMP_2, GS_SET_CLAMP(2, 2, u0, u0 + 63, v0, v0 + 63), &s_clamp);
#ifdef AC3_EMOTION_POOL_H
        if (ep_stats.stages & EP_CLOUD) {
            /* The only intervening writes can be CLAMP and PRIM. Use
             * ad_reserve's conservative limits, even for one less word. */
            if (previous_tag==s_tag && previous_packet==s_cur && previous==p->rgba[0] && s_tag>=0 &&
                s_n+words+5<PKT_QW && s_n-s_tag-1+words<0x7000) {
                colours&=~1u;
                --words;
                ++ep_stats.puff_runs;
            }
            previous=p->rgba[3];
            ep_stats.clouds_qw += 13 - words;
        }
#endif
        qword *q = ad_reserve(words);
#ifdef AC3_EMOTION_POOL_H
        previous_tag=s_tag; previous_packet=s_cur;
#endif
        AD_PUT(q, GS_REG_PRIM, GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 1, 0));
        for (int i = 0; i < 4; i++) {
            union { float f; uint32_t w; } s = { ((float)p->u[i] / 16.0f + (float)u0) / 256.0f }, t = { ((float)p->v[i] / 16.0f + (float)v0) / 128.0f };
            if (colours & (1u << i)) AD_PUT(q, GS_REG_RGBAQ, (uint64_t)p->rgba[i] | (uint64_t)0x3F800000u << 32);
            AD_PUT(q, GS_REG_ST, (uint64_t)s.w | (uint64_t)t.w << 32);
            AD_PUT(q, GS_REG_XYZ2, GS_SET_XYZ(txx(p->x[i] + ((env->off_x + 1024) << 4)), txy(p->y[i] + ((env->off_y + 1024) << 4)), z));
        }
    }
}
