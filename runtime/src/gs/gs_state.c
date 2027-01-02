/*
 * gs/gs_state.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Draw state for one primitive (scissor, texture, test, blending) and the
 * drawn-tile marking that keeps the targets and the EE copy coherent.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
#include "ac3/bit_scan.h"
/* ---- primitive state ---- */
typedef struct { int textured, raw, semi, gouraud, dither_ok; int tpx, tpy, depth, clutx, cluty; } PrimState;
#include "gs_adaptive.h"

static int s_mirrored;
int g_gs_dropped;                    /* the last primitive hit no target (gpu.c, draw_outside) */
void gsb_set_mirrored(int on) { s_mirrored = on; }

/* 24-bit screens: gpu.c draws in software (the VRAM store) what lands on the
 * display, which lies over the targets' pages; here only the texture and
 * palette bookkeeping. A draw the EE copy also gets: textures / CLUTs there change, nothing goes stale */
static void tile_both_draw(int t)
{
    s_tile_ver[t]++;
    s_tile_coarse[t]++;
    mark_tex_dirty(t);
    tile_changed(t);
}

/* Draw state for one primitive. Afterwards s_hr_draw says which target it
 * draws into; -1: none, the caller drops the primitive. */
/* Bumped by everything that may change what the GS's drawing state means
 * (a full state setup, forgotten shadows, texture or palette data changing):
 * the native lists keep their last state across ordering-table entries
 * while it stays the same (gs_native.c). */
static int s_in_native;

static int palette_blends(int x, int y);                /* gs_vram.c */
/* PABE for a primitive of p's: one that is not blended does not ask */
static inline int pabe_of(const PrimState *p) { return !(p->semi && !p->depth && palette_blends(p->clutx, p->cluty)); }
void gsb_set_filter(int on);
/* Textures in a framebuffer (the screen as a texture: the mission end's
 * blur, the Electrosphere's trails): 15-bit pages over a target are taken
 * from the target itself, at its scale, instead of being read back to the
 * EE and sent up again as a texture page (a GS drain each, several a
 * frame); UVs go into the target's pixels (fb_u, fb_v). Such a primitive
 * is a screen effect: the HUD's squeeze leaves it alone, so it covers the
 * whole 16:9 picture it samples. */
static int target_fbw(void);
static int s_fb_t = -1, s_fb_ox, s_fb_oy;
/* entry depths (gs_core.c): not for the screen used as a texture (an effect over all of it) */
static inline int entry_zmode(void)
{
    unsigned flags = s_world_z && s_entry >= 0 && s_fb_t < 0 ? MAT_DEPTH | MAT_APPROX : 0;
    return layer_depth_mode(layer_material(0, 0, flags));
}

/* One GS blend table for both direct primitives and VU terrain materials. */
static inline uint64_t layer_alpha(unsigned mode)
{
    static const uint64_t modes[4] = {
        GS_SET_ALPHA(0, 1, 2, 1, 0x40), GS_SET_ALPHA(0, 2, 2, 1, 0x80),
        GS_SET_ALPHA(1, 0, 2, 2, 0x80), GS_SET_ALPHA(0, 2, 2, 1, 0x20) };
    return modes[mode & 3];
}
static inline uint32_t entry_zval(void)
{
    return zval_sz((float)(s_entry * 8) * Z_ENTRY_F - Z_ENTRY_NEAR);   /* (slot x 7.5 - 32) */
}
static int fbtex_of(const PrimState *p)
{
    if (!p->textured || p->depth < 2 || p->depth == UNIT_DEPTH || p->depth == TP_DEPTH || s_hr_off) return -1;
    for (int t = 0; t < 2; t++) {
        const HiresTarget *h = &s_hr[t];
        if (h->valid && p->tpx >= h->x && p->tpx < h->x + h->w && p->tpy >= h->y && p->tpy < h->y + h->h) return t;
    }
    return -1;
}
static inline int fb_u(int u16) { return (int)(((int64_t)((s_fb_ox << 4) + u16) * s_sfx) >> 16); }
static inline int fb_v(int v16) { return (int)(((int64_t)((s_fb_oy << 4) + v16) * s_sfy) >> 16); }
static void apply_state(const RasterState *rs, const PrimState *p, int sprite)
{
    ZONE(Z_G_STATE);
    s_state_epoch++;
    if (!s_in_native) gsb_set_filter(0);
    const int cx0 = clip_x0_of(rs), cx1 = clip_x1_of(rs), cy0 = clip_y0_of(rs), cy1 = clip_y1_of(rs);
    g_gs_dropped = 0;
    if (s_mirrored) {
        if (!s_hr_off) target_readback(cx0, rs->clip_y0, cx1 - cx0 + 1, rs->clip_y1 - rs->clip_y0 + 1);
        s_hr_draw = -1;
    } else hires_select(cx0, cy0, cx1, cy1);
    DBG_TRACE("prim t%d fbp%d %s%s tex%d %d,%d d%d semi%d/%d mask%d%d clip %d,%d-%d,%d", s_hr_draw, s_hr_draw >= 0 ? s_hr[s_hr_draw].fbp : -1,
              sprite ? "sprite" : "poly", p->gouraud ? " g" : "", p->textured, p->tpx, p->tpy, p->depth, p->semi, rs->semi_mode,
              rs->mask_set, rs->mask_check, cx0, rs->clip_y0, cx1, rs->clip_y1);
    if (s_hr_draw < 0) {   /* gpu.c draws it in software (gs_vram.c's tiles): textures there change */
        g_gs_dropped = 1;
#ifdef AC3_TEST_SCRIPT
        { static int kx = -1, ky, n; if (!s_mirrored && (kx != cx0 || ky != rs->clip_y0) && n++ < 60) { kx = cx0; ky = rs->clip_y0;
            rt_log("gs: draw outside the targets (software): area %d,%d-%d,%d\n", cx0, rs->clip_y0, cx1, rs->clip_y1); } }
#endif
        if (cx1 >= cx0 && rs->clip_y1 >= rs->clip_y0)
            for (int ty = (rs->clip_y0 & 511) >> 6; ty <= ((rs->clip_y1 & 511) >> 6); ty++)
                for (int tx = (cx0 & 1023) >> 6; tx <= ((cx1 & 1023) >> 6); tx++) tile_both_draw(ty * 16 + tx);
        return;
    }
    set_flag(GS_REG_FBA_2, rs->mask_set, &s_fba);
    set_flag(GS_REG_DTHE, (!sprite && p->dither_ok) ? 1 : 0, &s_dthe);

    s_fb_t = -1;
    if (p->textured) {
        int tfx = p->raw ? 1 : 0;                           /* 0 MODULATE, 1 DECAL */
        uint64_t tex0;
        const int own = p->depth == TP_DEPTH;               /* (a page of our own maps: it comes with the materials) */
        const int unit = p->depth == UNIT_DEPTH;            /* (a page of an aircraft of ours) */
        s_fb_t = own || unit ? -1 : fbtex_of(p);
        if (s_fb_t >= 0) world_spoilt(SPOILT_VIEW);         /* (the picture as a texture: it has to be all there) */
        /* Only defer full page residency for a compact candidate. */
        const int lazy = adaptive_lazy(p, rs) &&
                         s_fb_t < 0 && !own && !unit;
        const int blk = s_fb_t >= 0 || lazy || own ? 0 : unit ? tp_slot(TP_UNITS + p->tpx) : texture_slot(p->tpx, p->tpy, p->depth);
        s_page_lazy = lazy;
        s_lazy_tpx = p->tpx; s_lazy_tpy = p->tpy; s_lazy_depth = p->depth;
        if (s_fb_t >= 0) {
            const HiresTarget *h = &s_hr[s_fb_t];
            s_fb_ox = p->tpx - h->x; s_fb_oy = p->tpy - h->y;
            tex0 = GS_SET_TEX0(h->fbp * 32, target_fbw(), T_PSM, 10, 10, 1, tfx, 0, 0, 0, 0, 0);
            ad(GS_REG_TEXFLUSH, 0);                          /* (drawn into since it was last read) */
#ifdef AC3_TEST_SCRIPT
            { static int n; if (n++ < 12) { extern uint32_t psx_field_count(void); rt_log("gs: field %u texture from target %d: page %d,%d (%s, clip %d,%d-%d,%d)\n", (unsigned)psx_field_count(), s_fb_t, p->tpx, p->tpy,
                p->semi ? "semi" : "opaque", rs->clip_x0, rs->clip_y0, rs->clip_x1, rs->clip_y1); } }
#endif
        } else if (own) {
            tex0 = 0;
        } else if (unit) {
            uint64_t tc;
            const int cbp = up_clut(p->clutx, p->cluty, &tc);
            tex0 = GS_SET_TEX0(blk < 0 ? 0 : blk, 4, GS_PSM_4, 8, 8, 1, tfx, cbp, GS_PSM_16, 1, 0, 1);
            set_reg(GS_REG_TEXCLUT, tc, &s_texclut);
        } else if (p->depth >= 2) {
            tex0 = GS_SET_TEX0(blk, 4, GS_PSM_16, 8, 8, 1, tfx, 0, 0, 0, 0, 0);
        } else {
            const int n = p->depth == 0 ? 16 : 256;
            uint64_t tc;
            const int cbp = clut_ref(p->clutx, p->cluty, n, &tc);
            tex0 = GS_SET_TEX0(blk, 4, p->depth == 0 ? GS_PSM_4 : GS_PSM_8, 8, 8, 1, tfx, cbp, GS_PSM_16, 1, 0, 1);
            set_reg(GS_REG_TEXCLUT, tc, &s_texclut);
        }
        if (s_fb_t >= 0) {
            s_page_clamp = GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
        } else if (rs->tw_mask_x || rs->tw_mask_y) {        /* texture window */
            int minu = ~(rs->tw_mask_x * 8) & 0xFF, maxu = (rs->tw_off_x & rs->tw_mask_x) * 8;
            int minv = ~(rs->tw_mask_y * 8) & 0xFF, maxv = (rs->tw_off_y & rs->tw_mask_y) * 8;
            s_page_clamp = GS_SET_CLAMP(3, 3, minu, maxu, minv, maxv);
        } else {
            s_page_clamp = GS_SET_CLAMP(0, 0, 0, 0, 0, 0);  /* repeat within the page */
        }
        set_reg(GS_REG_CLAMP_2, s_page_clamp, &s_clamp);
        if (lazy) { s_tex0_want = tex0; s_tex0 = ~0ull; }   /* (written by tex_bind, with the page or an image) */
        else if (!own) set_reg(GS_REG_TEX0_2, tex0, &s_tex0);
        /* discard transparent texels (alpha 0) */
        set_reg(GS_REG_TEST_2, GS_SET_TEST(1, 6, 0, 0, rs->mask_check, 0, 1, 1), &s_test);   /* ATST GREATER 0 */
        set_flag(GS_REG_PABE, s_fb_t >= 0 || pabe_of(p), &s_pabe);
    } else {
        set_reg(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, rs->mask_check, 0, 1, 1), &s_test);
        set_flag(GS_REG_PABE, 0, &s_pabe);
    }
    texa_fade(0);
    if (p->semi) {
        set_reg(GS_REG_ALPHA_2, layer_alpha(rs->semi_mode), &s_alpha);
    }
#ifdef AA1_TEST
    else { set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha); set_flag(GS_REG_PABE, 0, &s_pabe); }   /* (AA1: Cs As + Cd (1 - As), As the coverage) */
#endif
}

/* ---- state runs ----
 * Most 2D and effect primitives come in runs with the same drawing state
 * (a HUD panel's glyphs and bars, a particle burst): the state the last
 * primitive set up is kept while nothing else has touched it (s_state_epoch:
 * any other draw, a texture or palette tile changing, a staging copy, the
 * frame's end), and the next one with the same environment, kind, texture
 * page, palette and squeeze draws without setting it up again. */
static struct {
    int valid, sprite, sq, sq_part, sq_cx, sqv, hr;
    uint32_t epoch;
    RasterState rs;
    PrimState p;
} s_run;
uint32_t g_gs_run_hits, g_gs_run_misses;
static inline int words_differ(const void *a, const void *b, unsigned n)
{
    const int *x = a, *y = b;
    int d = 0;
    for (unsigned i = 0; i < n / sizeof(int); i++) d |= x[i] ^ y[i];
    return d;
}
static inline int state_again(const RasterState *rs, const PrimState *p, int sprite)
{
    if (!s_run.valid || s_run.epoch != s_state_epoch || s_mirrored || s_in_native || s_run.sprite != sprite ||
        s_run.sq != s_sq || s_run.sq_part != s_sq_part || s_run.sq_cx != s_sq_cx || s_run.sqv != s_sqv ||
        words_differ(&s_run.rs, rs, sizeof *rs) | words_differ(&s_run.p, p, sizeof *p)) {
        g_gs_run_misses++;
        return 0;
    }
    g_gs_run_hits++;
    g_gs_dropped = 0;
    s_hr_draw = s_run.hr;
    return 1;
}
static inline void state_note(const RasterState *rs, const PrimState *p, int sprite)
{
    s_run.valid = 1; s_run.sprite = sprite; s_run.sq = s_sq; s_run.sq_part = s_sq_part; s_run.sq_cx = s_sq_cx; s_run.sqv = s_sqv;
    s_run.hr = s_hr_draw; s_run.rs = *rs; s_run.p = *p; s_run.epoch = s_state_epoch;
}

static inline uint64_t prim_bits(int type, const PrimState *p)
{
#ifdef AA1_TEST   /* (test builds: the GS's edge antialiasing on every opaque polygon) */
    if (!p->semi && type >= 3 && type <= 5) return GS_SET_PRIM(type, p->gouraud, p->textured, 0, 0, 1, 1, 1, 0);
#endif
    return GS_SET_PRIM(type, p->gouraud, p->textured, 0, p->semi, 0, 1, 1, 0);
}

static inline int sx11(uint32_t w) { return (int32_t)(w << 21) >> 21; }

static void mark_drawn(const RasterState *rs)
{
    if (s_hr_draw < 0) return;
    static int rx0 = -1, ry0, rx1, ry1, kt = -1;
    static TileMask mask;
    static int hx, hy, hw, hh;
    const HiresTarget *h = &s_hr[s_hr_draw];
    static uint16_t sm0, sm1;
    if (rs->clip_x0 != rx0 || rs->clip_y0 != ry0 || rs->clip_x1 != rx1 || rs->clip_y1 != ry1 || kt != s_hr_draw ||
        hx != h->x || hy != h->y || hw != h->w || hh != h->h) {
        hx = h->x; hy = h->y; hw = h->w; hh = h->h;   /* only the part inside the target is drawn */
        rx0 = rs->clip_x0; ry0 = rs->clip_y0; rx1 = rs->clip_x1; ry1 = rs->clip_y1; kt = s_hr_draw;
        int kx0, ky0, kx1, ky1;
        kx0 = rs->clip_x0 > h->x ? rs->clip_x0 : h->x;
        ky0 = rs->clip_y0 > h->y ? rs->clip_y0 : h->y;
        kx1 = rs->clip_x1 < h->x + h->w - 1 ? rs->clip_x1 : h->x + h->w - 1;
        ky1 = rs->clip_y1 < h->y + h->h - 1 ? rs->clip_y1 : h->y + h->h - 1;
        mask = (TileMask){0};
        sm0 = strip_cols(kx0, ky0, kx1, ky1, 0); sm1 = strip_cols(kx0, ky0, kx1, ky1, 1);
        if (kx1 >= kx0 && ky1 >= ky0) {
            int tx0 = (kx0 & 1023) >> 6, ty0 = (ky0 & 511) >> 6, tx1 = (kx1 & 1023) >> 6, ty1 = (ky1 & 511) >> 6;
            if (kx1 - kx0 + 1 + kx0 > 1024) { tx0 = 0; tx1 = 15; }
            if (ky1 - ky0 + 1 + ky0 > 512) { ty0 = 0; ty1 = 7; }
            for (int ty = ty0; ty <= ty1; ty++)
                for (int tx = tx0; tx <= tx1; tx++) { int t = ty * 16 + tx; mask.word[t >> 5] |= 1u << (t & 31); }
        }
    }
    s_strip_gs[0] |= sm0; s_strip_gs[1] |= sm1;
    for (int w = 0; w < 4; w++) {
        uint32_t bits = mask.word[w] & ~s_marked.word[w];
        while (bits) {
            int bit = ac3_low_bit(bits);
            tile_gs_draw(32 * w + bit, 0, NULL);
            bits &= bits - 1;
        }
        s_marked.word[w] |= mask.word[w];
    }
}

