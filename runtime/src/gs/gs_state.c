/*
 * gs/gs_state.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Draw state for one primitive (scissor, texture, test, blending) and the
 * drawn-tile marking that keeps the mirror and the EE copy coherent.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* ---- primitive state ---- */
typedef struct { int textured, raw, semi, gouraud, dither_ok; int tpx, tpy, depth, clutx, cluty, fade; } PrimState;

static void apply_state(const RasterState *rs, const PrimState *p, int sprite)
{
    ZONE(Z_G_STATE);
    /* draw area -> scissor (mirror coordinates) */
    const int cx0 = clip_x0_of(rs), cx1 = clip_x1_of(rs);
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(cx0, cx1, rs->clip_y0, rs->clip_y1), &s_scissor);
#ifdef AC3_GS_HIRES
    if (p->textured) {
        int tw = p->depth == 0 ? 64 : p->depth == 1 ? 128 : 256;
        hires_sync_mirror(p->tpx, p->tpy, tw, 256);
        hires_sync_mirror(p->clutx, p->cluty, p->depth == 1 ? 256 : 16, 1);
    }
    hires_select(cx0, rs->clip_y0, cx1, rs->clip_y1);
    if (s_hr_draw < 0)   /* a 1x draw where a twin may be ahead of the mirror */
        hires_sync_mirror(cx0, rs->clip_y0, cx1 - cx0 + 1, rs->clip_y1 - rs->clip_y0 + 1);
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(cx0, cx1, rs->clip_y0, rs->clip_y1), &s_scissor);
#endif
    set_flag(GS_REG_FBA, rs->mask_set, &s_fba);
    set_flag(GS_REG_DTHE, (!sprite && p->dither_ok) ? 1 : 0, &s_dthe);

    if (p->textured) {
        uint64_t tex0;
        int tfx = p->raw ? 1 : 0;                           /* 0 MODULATE, 1 DECAL */
        if (p->depth >= 2) {
            need_texflush_for(p->tpx, p->tpy, 256, 256);
            tex0 = GS_SET_TEX0(MIRROR_FBP * 32, 16, GS_PSM_16, 10, 9, 1, tfx, 0, 0, 0, 0, 0);
            set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(1, 1, 0, 0, 0, 0), &s_clamp);   /* clamp: page coords are absolute */
        } else {
            int blk = texture_slot(p->tpx, p->tpy, p->depth);
            need_texflush_for(p->clutx, p->cluty, p->depth == 0 ? 16 : 256, 1);
            int psm = p->depth == 0 ? GS_PSM_4 : GS_PSM_8;
            tex0 = GS_SET_TEX0(blk, 4, psm, 8, 8, 1, tfx, MIRROR_FBP * 32, GS_PSM_16, 1, 0, 1);
            set_reg(GS_REG_TEXCLUT, GS_SET_TEXCLUT(16, p->clutx >> 4, p->cluty), &s_texclut);
            if (rs->tw_mask_x || rs->tw_mask_y) {
                int minu = ~(rs->tw_mask_x * 8) & 0xFF, maxu = (rs->tw_off_x & rs->tw_mask_x) * 8;
                int minv = ~(rs->tw_mask_y * 8) & 0xFF, maxv = (rs->tw_off_y & rs->tw_mask_y) * 8;
                set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(3, 3, minu, maxu, minv, maxv), &s_clamp);
            } else {
                set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(0, 0, 0, 0, 0, 0), &s_clamp);  /* repeat within the page */
            }
            /* CLD=1 reloads the CLUT on every TEX0 write: rewrite when the palette may have changed */
            if (!s_cmemo.valid || s_cmemo.x != p->clutx || s_cmemo.y != p->cluty || s_cmemo.depth != p->depth) {
                s_tex0 = ~0ull;
                s_cmemo.x = p->clutx; s_cmemo.y = p->cluty; s_cmemo.depth = p->depth;
                s_cmemo.lo = s_cmemo.hi = 0;
                int w = p->depth == 0 ? 16 : 256;
                for (int tx = p->clutx >> 6; tx <= ((p->clutx + w - 1) >> 6) && tx < 16; tx++) {
                    int t = ((p->cluty >> 6) & 7) * 16 + tx;
                    if (t < 64) s_cmemo.lo |= 1u << t; else s_cmemo.hi |= 1u << (t - 64);
                }
                s_cmemo.valid = 1;
            }
        }
        set_reg(GS_REG_TEX0_1, tex0, &s_tex0);
        /* discard transparent texels (alpha 0) */
        set_reg(GS_REG_TEST_1, GS_SET_TEST(1, 6, 0, 0, rs->mask_check, 0, 1, 1), &s_test);   /* ATST GREATER 0 */
        set_flag(GS_REG_PABE, 1, &s_pabe);
    } else {
        set_reg(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, rs->mask_check, 0, 1, 1), &s_test);
        set_flag(GS_REG_PABE, 0, &s_pabe);
    }
    if (p->semi) {
        static const uint64_t modes[4] = {
            GS_SET_ALPHA(0, 1, 2, 1, 0x40), GS_SET_ALPHA(0, 2, 2, 1, 0x80),
            GS_SET_ALPHA(1, 0, 2, 2, 0x80), GS_SET_ALPHA(0, 2, 2, 1, 0x20) };
        set_reg(GS_REG_ALPHA_1, modes[rs->semi_mode & 3], &s_alpha);
    } else if (p->fade) {          /* fade: Cs * f + Cd * (1 - f), every pixel */
        set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 2, 1, p->fade), &s_alpha);
        set_flag(GS_REG_PABE, 0, &s_pabe);
    }
}

static inline uint64_t prim_bits(int type, const PrimState *p)
{
    return GS_SET_PRIM(type, p->gouraud, p->textured, 0, p->semi || p->fade, 0, 1, 0, 0);
}

static inline int sx11(uint32_t w) { return (int32_t)(w << 21) >> 21; }

static int s_mirrored;
void gsb_set_mirrored(int on) { s_mirrored = on; }

/* a draw the EE copy also gets: textures / CLUTs there change, nothing goes stale */
static void tile_both_draw(int t)
{
    s_tile_ver[t]++;
    mark_tex_dirty(t);
    tile_changed(t);
}

static void mark_drawn(const RasterState *rs)
{
    static int kx0 = -1, ky0, kx1, ky1;
    static uint32_t mlo, mhi;
    if (rs->clip_x0 != kx0 || rs->clip_y0 != ky0 || rs->clip_x1 != kx1 || rs->clip_y1 != ky1) {
        kx0 = rs->clip_x0; ky0 = rs->clip_y0; kx1 = rs->clip_x1; ky1 = rs->clip_y1;
        mlo = mhi = 0;
        if (kx1 >= kx0 && ky1 >= ky0) {
            int tx0 = (kx0 & 1023) >> 6, ty0 = (ky0 & 511) >> 6, tx1 = (kx1 & 1023) >> 6, ty1 = (ky1 & 511) >> 6;
            if (kx1 - kx0 + 1 + kx0 > 1024) { tx0 = 0; tx1 = 15; }
            if (ky1 - ky0 + 1 + ky0 > 512) { ty0 = 0; ty1 = 7; }
            for (int ty = ty0; ty <= ty1; ty++)
                for (int tx = tx0; tx <= tx1; tx++) { int t = ty * 16 + tx; if (t < 64) mlo |= 1u << t; else mhi |= 1u << (t - 64); }
        }
    }
    if (s_mirrored) {                                       /* rare (24-bit screens): no shortcut */
        for (int t = 0; t < 128; t++) if (in_mask(t, mlo, mhi)) tile_both_draw(t);
        return;
    }
    uint32_t nlo = mlo & ~s_marked_lo, nhi = mhi & ~s_marked_hi;
    if (!(nlo | nhi)) return;
    for (int t = 0; t < 128; t++) if (in_mask(t, nlo, nhi)) tile_gs_draw(t, 0, NULL);
    s_marked_lo |= mlo; s_marked_hi |= mhi;
}

