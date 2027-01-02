/*
 * gs/gs_targets.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Render targets: one per displayed PS1 framebuffer, scaled by s_sfx /
 * s_sfy (2x; 1x; 1080i), drawn through context 2. There is no PS1 VRAM in GS memory, so:
 *
 *   - a primitive is drawn into the target its draw area overlaps most
 *     (scissored to that target); one outside every target is dropped (the
 *     game draws only into its framebuffers; a survey of the whole game
 *     found no other render target);
 *   - what the CPU writes into a framebuffer area is scaled into the
 *     target through the staging area (targets_load);
 *   - what the game reads back from a framebuffer area is read from the
 *     target into the EE tile cache (target_readback: the target pixel at each PS1 pixel's centre).
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
static int target_fbw(void) { return 10; }      /* 640 wide: 320 at 2x, up to 640 at 1x */
static uint64_t s_tex1_2 = ~0ull;                    /* TEX1_2 shadow (filtering) */

static void world_frame(int c, uint64_t mask);       /* (gs_samples.c) */
/* a rectangle of the PS1's screen, as target t's SCISSOR */
static uint64_t hires_scissor(int t, int cx0, int cy0, int cx1, int cy1)
{
    const HiresTarget *h = &s_hr[t];
    int x0 = sxp(cx0 - h->x), x1 = sxp(cx1 + 1 - h->x) - 1;
    int y0 = syp(cy0 - h->y), y1 = syp(cy1 + 1 - h->y) - 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > sxp(h->w) - 1) x1 = sxp(h->w) - 1;
    if (y1 > syp(h->h) - 1) y1 = syp(h->h) - 1;
    return GS_SET_SCISSOR(x0, x1, y0, y1);
}

/* Context 2 now draws into target t (frame, offset, scissor). */
static void hires_bind(int t, int cx0, int cy0, int cx1, int cy1)
{
    const HiresTarget *h = &s_hr[t];
    s_hr_drawn[t] = 1;
    const uint64_t sc = hires_scissor(t, cx0, cy0, cx1, cy1);
    if (world_kept()) {                         /* (its offset and scissor are its samples': gs_samples.c) */
        if (t == s_world.t && sc == s_world.scissor) {
            s_world.drawn = 1;
            if (s_hr_cur != t) world_frame(0, 0);
            s_hr_cur = t; s_scissor2 = sc;
            return;
        }
        if (t == s_world.t && world_view(sc)) { hires_bind(t, cx0, cy0, cx1, cy1); return; }
        world_spoilt(SPOILT_VIEW);
    }
    if (s_hr_cur != t) {
        s_hr_cur = t;
        ad(GS_REG_FRAME_2, GS_SET_FRAME(h->fbp, target_fbw(), T_PSM, 0));
        ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(txx((1024 + h->x) << 4), txy((1024 + h->y) << 4)));
        s_scissor2 = ~0ull;
    }
    if (sc != s_scissor2) { s_scissor2 = sc; ad(GS_REG_SCISSOR_2, sc); }
}

/* The target a draw area belongs to: the one it overlaps most, or -1. */
static int hires_target_of(int x0, int y0, int x1, int y1)
{
    int best = -1, best_area = 0;
    for (int t = 0; t < 2 && !s_hr_off; t++) {
        const HiresTarget *h = &s_hr[t];
        if (!h->valid) continue;
        const int ox0 = x0 > h->x ? x0 : h->x, oy0 = y0 > h->y ? y0 : h->y;
        const int ox1 = x1 < h->x + h->w - 1 ? x1 : h->x + h->w - 1, oy1 = y1 < h->y + h->h - 1 ? y1 : h->y + h->h - 1;
        const int area = ox1 >= ox0 && oy1 >= oy0 ? (ox1 - ox0 + 1) * (oy1 - oy0 + 1) : 0;
        if (area > best_area) { best_area = area; best = t; }
    }
    return best;
}

/* Draw state for a primitive with this clip rect (s_hr_draw: -1 = no
 * target: the primitive is not drawn). */
static void hires_select(int cx0, int cy0, int cx1, int cy1)
{
    s_hr_draw = hires_target_of(cx0, cy0, cx1, cy1);
    if (s_hr_draw >= 0) hires_bind(s_hr_draw, cx0, cy0, cx1, cy1);
}

/* ---- CPU data into targets ------------------------------------------- */

/* A rectangle of PS1 VRAM (at most STAGE_W x STAGE_H, in one target) scaled
 * into target t through the staging area. */
static void stage_into(int t, int x, int y, int w, int h, const uint16_t *src, int stride)
{
    DBG_TRACE("upload t%d %d,%d %dx%d%s", t, x, y, w, h, src ? "" : " (from the VRAM)");
    /* stage whole qwords: columns from x rounded down to 8, width up to 8
     * (the extra columns are not drawn: anything will do there) */
    const int sx = x & ~7, sw = ((x + w + 7) & ~7) - sx;
#ifdef AC3_TEST_SCRIPT
    if (sw > STAGE_W || h > STAGE_H) rt_fatal("gs: stage upload %dx%d exceeds %dx%d", sw, h, STAGE_W, STAGE_H);
#endif
    const int qw = sw * h / 8;
    if (!src) vram_prefetch(sx, y, sw, h);
    image_begin(GS_SET_BITBLTBUF(0, 0, 0, STAGE_BLK, STAGE_W / 64, GS_PSM_16), 0, 0, sw, h, qw);
    uint16_t *d = (uint16_t *)&s_pkt[s_cur][s_n];
    if (!src) vram_read(sx, y, sw, h, d, sw);                /* (from the PS1 VRAM) */
    else for (int j = 0; j < h; j++) {
        memcpy(d + (x - sx), src + (size_t)j * stride, (size_t)w * 2);
        d += sw;
    }
    s_n += qw;
    ad(GS_REG_TEXFLUSH, 0);
    z_apply(0);
    hires_bind(t, x, y, x + w - 1, y + h - 1);
    ad(GS_REG_TEX0_2, GS_SET_TEX0(STAGE_BLK, STAGE_W / 64, GS_PSM_16, (9 - s_map.stage_shift), (7 - s_map.stage_shift), 1, 1, 0, 0, 0, 0, 0));
    ad(GS_REG_CLAMP_2, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
    ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_FBA_2, 0);
    ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
    ad(GS_REG_PABE, 0);
    ad(GS_REG_DTHE, 0);
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
    ad(GS_REG_UV, GS_SET_UV((x - sx) << 4, 0));
    ad(GS_REG_XYZ2, GS_SET_XYZ(txx((x + 1024) << 4), txy((y + 1024) << 4), 0));
    ad(GS_REG_UV, GS_SET_UV((x - sx + w) << 4, h << 4));
    ad(GS_REG_XYZ2, GS_SET_XYZ(txx((x + w + 1024) << 4), txy((y + h + 1024) << 4), 0));
}

/* Forget the drawing state context 2 had (after a staging copy or a clear). */
static void state_forget(void)
{
    s_state_epoch++;
    s_tex0 = s_clamp = s_test = s_alpha = ~0ull;
    s_fba = s_dthe = s_pabe = -1;
    s_tex1_2 = ~0ull;
    s_miptbp = ~0ull;
    s_zmode_cur = -1;
    s_hr_cur = -1;
}

/* (x, y, w, h) of PS1 VRAM (from src, stride pixels a row; NULL: read from
 * the VRAM) scaled into every target it touches. */
static void targets_load_piece(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    const int step_x = STAGE_W, step_y = STAGE_H;
    int any = 0;
    for (int t = 0; t < 2 && !s_hr_off; t++) {
        const HiresTarget *r = &s_hr[t];
        if (!r->valid) continue;
        const int x0 = x > r->x ? x : r->x, y0 = y > r->y ? y : r->y;
        const int x1 = x + w < r->x + r->w ? x + w : r->x + r->w, y1 = y + h < r->y + r->h ? y + h : r->y + r->h;
        if (x1 <= x0 || y1 <= y0) continue;
        for (int cy = y0; cy < y1; cy += step_y)
            for (int cx = x0; cx < x1; ) {
                /* Only the first piece needs leading alignment padding. */
                const int room = step_x - (cx & 7);
                const int cw = x1 - cx < room ? x1 - cx : room, ch = y1 - cy < step_y ? y1 - cy : step_y;
                stage_into(t, cx, cy, cw, ch, src ? src + (size_t)(cy - y) * stride + (cx - x) : NULL, stride);
                cx += cw;
            }
        any = 1;
    }
    if (any) state_forget();
}

/* Split the toroidal guest rectangle before intersecting linear GS targets. */
static void targets_load(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    if (w <= 0 || h <= 0 || s_hr_off) return;
    x &= 1023;
    y &= 511;
    if (w > 1024) w = 1024;
    if (h > 512) h = 512;
    int right = w < 1024 - x ? w : 1024 - x;
    int bottom = h < 512 - y ? h : 512 - y;
#define TL_SRC(dx, dy) (src ? src + (size_t)(dy) * stride + (dx) : NULL)
    targets_load_piece(x, y, right, bottom, src, stride);
    if (right < w) targets_load_piece(0, y, w - right, bottom, TL_SRC(right, 0), stride);
    if (bottom < h) {
        targets_load_piece(x, 0, right, h - bottom, TL_SRC(0, bottom), stride);
        if (right < w) targets_load_piece(0, 0, w - right, h - bottom, TL_SRC(right, bottom), stride);
    }
#undef TL_SRC
}

/* A fill (GP0 02h) in the targets: a sprite. */
/* A sprite over (x0, y0)-(x1, y1) (PS1 pixels, end exclusive) in target t,
 * drawn as columns one 16-bit page (64 target pixels) wide, aligned to the
 * pages: the GS works a page at a time, and one sprite across the whole
 * target breaks pages every few cycles (SCE: "many small primitives are
 * much quicker than one large one"). PRIM must be set to SPRITE before. */
static void sprite_columns(int t, int x0, int y0, int x1, int y1, uint32_t z)
{
    const int ox = txx((1024 + s_hr[t].x) << 4);
    const int X0 = txx((x0 + 1024) << 4), X1 = txx((x1 + 1024) << 4);
    const int Y0 = txy((y0 + 1024) << 4), Y1 = txy((y1 + 1024) << 4);
    for (int a = X0; a < X1; ) {
        int b = ox + ((a - ox) / 1024 + 1) * 1024;
        if (b > X1) b = X1;
        ad(GS_REG_XYZ2, GS_SET_XYZ(a, Y0, z));
        ad(GS_REG_XYZ2, GS_SET_XYZ(b, Y1, z));
        a = b;
    }
}

static void targets_fill(int x, int y, int w, int h, uint32_t rgb)
{
    DBG_TRACE("fill %d,%d %dx%d %06x", x, y, w, h, (unsigned)rgb);
    int any = 0;
    for (int t = 0; t < 2 && !s_hr_off; t++) {
        const HiresTarget *r = &s_hr[t];
        if (!r->valid) continue;
        const int x0 = x > r->x ? x : r->x, y0 = y > r->y ? y : r->y;
        const int x1 = x + w < r->x + r->w ? x + w : r->x + r->w, y1 = y + h < r->y + r->h ? y + h : r->y + r->h;
        if (x1 <= x0 || y1 <= y0) continue;
        if (!any) {
            draw_begin();
            z_apply(0);
            ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
            ad(GS_REG_FBA_2, 0);
            ad(GS_REG_PABE, 0);
            ad(GS_REG_DTHE, 0);
            any = 1;
        }
        hires_bind(t, x0, y0, x1 - 1, y1 - 1);
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 1, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(rgb & 0xF8, (rgb >> 8) & 0xF8, (rgb >> 16) & 0xF8, 0, 0));
        sprite_columns(t, x0, y0, x1, y1, 0);
    }
    if (any) state_forget();
}

/* (x, y, w, h) entirely inside one target, or -1. */
static int target_holding(int x, int y, int w, int h)
{
    for (int t = 0; t < 2 && !s_hr_off; t++) {
        const HiresTarget *r = &s_hr[t];
        if (r->valid && x >= r->x && y >= r->y && x + w <= r->x + r->w && y + h <= r->y + r->h) return t;
    }
    return -1;
}

/* ---- the Z buffer, filtering, the world flag --------------------------- */

/* Clears the Z buffer to the far value for a new frame of the 3D world (a
 * sprite over a target with the colour masked off). */
void gsb_z_frame(void)
{
    DBG_TRACE("z clear");
    int t = world_kept() ? s_world.t : s_hr[0].valid ? 0 : s_hr[1].valid ? 1 : -1;
    if (t < 0 || s_hr_off) return;
    const HiresTarget *r = &s_hr[t];
    draw_begin();
    if (world_kept()) world_frame(0, 0xFFFFFFFFull << 32);       /* (of a part of the screen: that part) */
    else {
        hires_bind(t, r->x, r->y, r->x + r->w - 1, r->y + r->h - 1);
        ad(GS_REG_FRAME_2, GS_SET_FRAME(r->fbp, target_fbw(), T_PSM, 0xFFFFFFFFu));
    }
    /* (a sample's FRAME may come with its place and have no mask: then an alpha test that nothing passes, and what fails writes depth alone) */
    ad(GS_REG_TEST_2, world_kept() && s_world.direct ? GS_SET_TEST(1, 0, 0, 2, 0, 0, 1, 1) : GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, Z_PSM, 0));
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 1, 1, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, 0, 0));
    sprite_columns(t, r->x, r->y, r->x + r->w, r->y + r->h, 0);
    s_hr_cur = -1;                                   /* FRAME_2 unmasked again at the next bind */
    s_test = ~0ull;
    s_zmode_cur = -1;
    z_apply(0);
}

int g_gs_hires = 1;                                  /* setting: 0 draws the targets at 1x */
int g_gs_filter;                                     /* FILTERING setting: bilinear for the ground */
/* Bilinear filtering for the native polygons (terrain, far terrain: no
 * transparent texels). Sprites and models stay sharp: filtering their
 * transparent (black) texels would draw dark fringes. */
void gsb_set_filter(int on)
{
    const int lin = on && g_gs_filter && !s_hr_off;
    const uint64_t v = GS_SET_TEX1(0, 0, lin, lin, 0, 0, 0);
    s_tex1_base = v;
    if (v != s_tex1_2) s_state_epoch++;   /* (a state run's filtering changes) */
    set_reg(GS_REG_TEX1_2, v, &s_tex1_2);
}
void gsb_set_world_z(int on) { s_world_z = on && !s_hr_off; }
int gsb_world_z(void) { return s_world_z; }

