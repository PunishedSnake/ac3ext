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
 * Half of a picture's texels are empty, most of them in its corners. A large
 * lump is drawn as an octagon without them, the same picture for three tenths
 * fewer pixels: what the GS reads, blends and throws away is what a cloud
 * costs.
 *
 * Tested against the Z buffer, never written there. Compiled as part of
 * gs_backend.c; not built on its own.
 */
#include "cloud_puffs.h"

enum { CLOUDS_ID = 1072, CLOUDS_PALETTE = 124 };       /* TexSlot.tpy, beside the canvas's; the palette's block in the slot */

/* how far the corner of each picture is empty, along its sides, in 63rds of a
 * side: at (0, 0), (63, 0), (0, 63), (63, 63); the filter's texel left out */
static uint8_t s_puff_cut[8][4];
static void puff_cuts(void)
{
    for (int kind = 0; kind < 8; kind++) for (int c = 0; c < 4; c++) {
        int nearest = 33;                       /* (two cuts of a side never meet) */
        for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
            const int from = (c & 1 ? 63 - x : x) + (c & 2 ? 63 - y : y);
            if (from < nearest && (k_cloud_puffs[((kind >> 2) * 64 + y) * 256 + (kind & 3) * 64 + x] & 15)) nearest = from;
        }
        s_puff_cut[kind][c] = (uint8_t)(nearest > 2 ? nearest - 2 : 0);
    }
}
static inline uint32_t puff_mix(uint32_t a, uint32_t b, int part)      /* part: 63rds */
{
    uint32_t out = 0;
    for (int c = 0; c < 32; c += 8) { const int x = (int)(a >> c & 255), y = (int)(b >> c & 255); out |= (uint32_t)(x + (y - x) * part / 63) << c; }
    return out;
}
/* p without its corners, as a strip of eight; 0: it is not the whole of a
 * picture, or not worth four more vertices of the EE's time */
enum { PUFF_LARGE = 96 * 96 };                  /* (pixels of the PS1's lines: a seventh of the picture) */
static int puff_octagon(const GsPuff *p, int x[8], int y[8], float u[8], float v[8], uint32_t rgba[8])
{
    const int ax = p->x[1] - p->x[0], ay = p->y[1] - p->y[0], bx = p->x[2] - p->x[0], by = p->y[2] - p->y[0];
    const int area = (ax >> 2) * (by >> 2) - (ay >> 2) * (bx >> 2);      /* (sixteenths, a quarter of them) */
    if ((area < 0 ? -area : area) < PUFF_LARGE * 16) return 0;
    int corner[4];
    for (int k = 0; k < 4; k++) {
        if ((p->u[k] != 8 && p->u[k] != 1016) || (p->v[k] != 8 && p->v[k] != 1016)) return 0;
        corner[k] = s_puff_cut[p->kind & 7][(p->u[k] == 1016) | (p->v[k] == 1016) << 1];
    }
    /* round it: each corner (0 1 3 2) as two points, on the side it came by
     * and on the one it leaves by; then as a strip from both ends */
    static const uint8_t round[4] = { 0, 1, 3, 2 }, strip[8] = { 0, 7, 1, 6, 2, 5, 3, 4 };
    for (int i = 0; i < 8; i++) {
        const int at = strip[i], k = round[at >> 1], to = round[((at >> 1) + (at & 1 ? 1 : 3)) & 3], part = corner[k];
        x[i] = p->x[k] + (p->x[to] - p->x[k]) * part / 63; y[i] = p->y[k] + (p->y[to] - p->y[k]) * part / 63;
        u[i] = (float)p->u[k] + (float)((p->u[to] - p->u[k]) * part) / 63.0f; v[i] = (float)p->v[k] + (float)((p->v[to] - p->v[k]) * part) / 63.0f;
        rgba[i] = p->rgba[to] == p->rgba[k] ? p->rgba[k] : puff_mix(p->rgba[k], p->rgba[to], part);
    }
    return 1;
}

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
    if (!s_puff_cut[0][0]) puff_cuts();
    ad(GS_REG_TEXFLUSH, 0);
    s_tex0 = ~0ull;
    return blk;
}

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

void gsb_puffs(RasterState *env, const GsPuff *p, int n)
{
    static struct { uint32_t epoch; int valid; RasterState rs; } s_kept;
    if (!n || s_mirrored) return;
    ZONE(Z_G_POLY);
    draw_begin();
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
    uint32_t previous=0;
    int previous_tag=-1, previous_packet=-1;
    for (; n > 0; n--, p++) {
        unsigned colours = 15, words = 13;
        colours = puff_colours(p);
        ++ep_stats.clouds;
        if (!colours) {
            ++ep_stats.clouds_empty;
            ep_stats.clouds_qw += 13;
            continue;
        }
        words = 10 + ((colours >> 1) & 1) + ((colours >> 2) & 1) + (colours >> 3);
        if (s_world.state > 0) ++ep_stats.cloud_pending;
        const uint32_t z = s_world_z ? zval_sz(p->z) : 0, u0 = (p->kind & 3) * 64, v0 = (p->kind >> 2 & 1) * 64;
        /* (its own picture's edge, which is empty, for all that is past it: a
         * near lump's corners may lie anywhere) */
        set_reg(GS_REG_CLAMP_2, GS_SET_CLAMP(2, 2, u0, u0 + 63, v0, v0 + 63), &s_clamp);
        int ox[8], oy[8];
        float ou[8], ov[8];
        uint32_t oc[8];
        if (puff_octagon(p, ox, oy, ou, ov, oc)) {
            ++ep_stats.puff_cut;
            previous_tag = -1;
            qword *q = ad_reserve(1 + 3 * 8);
            AD_PUT(q, GS_REG_PRIM, GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 1, 0));
            for (int i = 0; i < 8; i++) {
                union { float f; uint32_t w; } s = { (ou[i] / 16.0f + (float)u0) / 256.0f }, t = { (ov[i] / 16.0f + (float)v0) / 128.0f };
                AD_PUT(q, GS_REG_RGBAQ, (uint64_t)oc[i] | (uint64_t)0x3F800000u << 32);
                AD_PUT(q, GS_REG_ST, (uint64_t)s.w | (uint64_t)t.w << 32);
                AD_PUT(q, GS_REG_XYZ2, GS_SET_XYZ(txx(ox[i] + ((env->off_x + 1024) << 4)), txy(oy[i] + ((env->off_y + 1024) << 4)), z));
            }
            continue;
        }
        /* The only intervening writes can be CLAMP and PRIM. Use
         * ad_reserve's conservative limits, even for one less word. */
        if (previous_tag==s_tag && previous_packet==s_cur && previous==p->rgba[0] && s_tag>=0 &&
            s_n+words+5+ROOM_AGAIN<PKT_QW && s_n-s_tag-1+words<0x7000) {
            colours&=~1u;
            --words;
            ++ep_stats.puff_runs;
        }
        previous=p->rgba[3];
        ep_stats.clouds_qw += 13 - words;
        qword *q = ad_reserve(words);
        previous_tag=s_tag; previous_packet=s_cur;
        AD_PUT(q, GS_REG_PRIM, GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 1, 0));
        for (int i = 0; i < 4; i++) {
            union { float f; uint32_t w; } s = { ((float)p->u[i] / 16.0f + (float)u0) / 256.0f }, t = { ((float)p->v[i] / 16.0f + (float)v0) / 128.0f };
            if (colours & (1u << i)) AD_PUT(q, GS_REG_RGBAQ, (uint64_t)p->rgba[i] | (uint64_t)0x3F800000u << 32);
            AD_PUT(q, GS_REG_ST, (uint64_t)s.w | (uint64_t)t.w << 32);
            AD_PUT(q, GS_REG_XYZ2, GS_SET_XYZ(txx(p->x[i] + ((env->off_x + 1024) << 4)), txy(p->y[i] + ((env->off_y + 1024) << 4)), z));
        }
    }
}
