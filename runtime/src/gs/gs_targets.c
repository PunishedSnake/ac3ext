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

/* ---- PRECISION 32-BIT: the work target W and the shown copy F ----------
 *
 * Both framebuffers' targets exist, but only the one being written into
 * (the owner) has its pages at W (PSMCT32, page 0); the other's are F's
 * (PSMCT16S, s_map.fbp1), which holds the last finished picture and is
 * what the TV shows. Writing into the other framebuffer makes it the
 * owner (w_take): W's picture is first resolved into F if anything was
 * drawn since, and the new owner starts from W's picture, the one it
 * would have had otherwise one frame older. (A 16-bit target pair and a
 * 32-bit pair do not both fit beside the texture cache: GS memory.)
 *
 * The rows below the shown ones are each framebuffer's own: the game keeps
 * things there from frame to frame (the far ground's palettes are copied
 * from both framebuffers' lines 240..255 into the texture area, by gpu.c's
 * copies, every frame), so a take swaps that band between W and F through
 * the staging area, and a resolve copies only the shown rows.
 *
 * The copies go through context 1, which nothing else uses, so that a
 * take in the middle of setting up a primitive leaves context 2 alone. */
static int s_w_owner = -1;            /* target whose pages are W, -1: none */
static int s_w_dirty;                 /* W drawn into since its last resolve */
static int s_w_fresh;                 /* F resolved since the last present (SCANLINES) */
static int s_w_vis = 480;             /* shown rows (target pixels): the band below is the framebuffers' own */

/* (sx, sy)-(sx + w, sy + h) of the buffer at page src (sfbw x 64 wide,
 * format spsm) at (dx, dy) of the one at dst, as 64-pixel sprite columns;
 * dither: DTHE on (into 16 bits) */
static void w_blit_fmt(int src, int sfbw, int spsm, int dst, int dfbw, int dpsm, int sx, int sy, int dx, int dy, int w, int h, int dither)
{
    if (w <= 0 || h <= 0) return;
    ad(GS_REG_TEXFLUSH, 0);
    s_detail_valid = 0;
    ad(GS_REG_FRAME_1, GS_SET_FRAME(dst, dfbw, dpsm, 0));
    ad(GS_REG_ZBUF_1, GS_SET_ZBUF(ZBUF_FBP, zpsm(), 1));               /* (never written; the pair's group) */
    ad(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_FBA_1, 0);
    ad(GS_REG_XYOFFSET_1, GS_SET_XYOFFSET(0, 0));
    ad(GS_REG_SCISSOR_1, GS_SET_SCISSOR(dx, dx + w - 1, dy, dy + h - 1));
    ad(GS_REG_TEX0_1, GS_SET_TEX0(src * 32, sfbw, spsm, 10, 10, 1, 1, 0, 0, 0, 0, 0));   /* RGBA, DECAL */
    ad(GS_REG_TEX1_1, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
    ad(GS_REG_CLAMP_1, GS_SET_CLAMP(0, 0, 0, 0, 0, 0));
    if (spsm != GS_PSM_32) { ad(GS_REG_TEXA, GS_SET_TEXA(0x00, 0, 0x80)); s_texa = ~0ull; }   /* (the mask bit as alpha bit 7) */
    if (dither) ad(GS_REG_DTHE, 1);
    for (int x = 0; x < w; x += 64) {
        const int x1 = x + 64 < w ? x + 64 : w;
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0));      /* sprite, textured (UV), context 1 */
        ad(GS_REG_UV, GS_SET_UV((sx + x) << 4, sy << 4));
        ad(GS_REG_XYZ2, GS_SET_XYZ((dx + x) << 4, dy << 4, 0));
        ad(GS_REG_UV, GS_SET_UV((sx + x1) << 4, (sy + h) << 4));
        ad(GS_REG_XYZ2, GS_SET_XYZ((dx + x1) << 4, (dy + h) << 4, 0));
    }
    if (dither) { ad(GS_REG_DTHE, 0); s_dthe = 0; }
    ad(GS_REG_TEXFLUSH, 0);
#ifdef AC3_NATIVE_PS2
    hw_stats.w_blits++;
#endif
}
static inline void w_blit(int src, int dst, int sx, int sy, int dx, int dy, int w, int h, int dither)
{
    w_blit_fmt(src, target_fbw(), psm_at(src), dst, target_fbw(), psm_at(dst), sx, sy, dx, dy, w, h, dither);
}

/* W's picture into F (dithered, the shown rows), if drawn into since */
static void w_resolve(void)
{
    if (!s_map.w32 || s_w_owner < 0 || !s_w_dirty) return;
    const HiresTarget *h = &s_hr[s_w_owner];
    s_w_dirty = 0;
    if (!h->valid) return;
    DBG_TRACE("w resolve t%d", s_w_owner);
    const int H = syp(h->h) < s_w_vis ? syp(h->h) : s_w_vis;
    w_blit(0, s_map.fbp1, 0, 0, 0, 0, sxp(h->w), H, 1);
    s_w_fresh = 1;
}

/* the band below the shown rows, W <-> F, through the staging area (512
 * wide: a 640-wide band in two pieces, one under the other) */
static void w_swap_band(int y0, int y1, int w)
{
    const int bh = y1 - y0, sp = STAGE_BLK / 32, sw = STAGE_W / 64;
    if (bh <= 0 || 2 * bh > STAGE_H || w > 2 * STAGE_W) return;
    const int w0 = w < STAGE_W ? w : STAGE_W, w1 = w - w0;
    DBG_TRACE("w band rows %d..%d", y0, y1 - 1);
    const int f = s_map.fbp1, fp = psm_at(f), wp = psm_at(0), fw = target_fbw();
    w_blit_fmt(f, fw, fp, sp, sw, GS_PSM_16, 0, y0, 0, 0, w0, bh, 0);          /* F's band aside */
    w_blit_fmt(f, fw, fp, sp, sw, GS_PSM_16, w0, y0, 0, bh, w1, bh, 0);
    w_blit_fmt(0, fw, wp, f, fw, fp, 0, y0, 0, y0, w, bh, 0);                   /* W's into F (no dither: data) */
    w_blit_fmt(sp, sw, GS_PSM_16, 0, fw, wp, 0, 0, 0, y0, w0, bh, 0);          /* F's into W */
    w_blit_fmt(sp, sw, GS_PSM_16, 0, fw, wp, 0, bh, w0, y0, w1, bh, 0);
}

/* target t is about to be written into: its pages become W's. (Before
 * anything is put in the staging area for it: the band goes through it.) */
static void w_take(int t)
{
    if (!s_map.w32 || s_w_owner == t) return;
    DBG_TRACE("w take t%d (from t%d, dirty %d)", t, s_w_owner, s_w_dirty);
    w_resolve();
    if (s_w_owner >= 0 && s_hr[s_w_owner].valid && s_hr[t].valid) {
        const HiresTarget *a = &s_hr[s_w_owner], *b = &s_hr[t];
        const int bot = syp(a->h) < syp(b->h) ? syp(a->h) : syp(b->h);
        w_swap_band(s_w_vis, bot, sxp(a->w) > sxp(b->w) ? sxp(a->w) : sxp(b->w));
    }
    if (s_w_owner >= 0) s_hr[s_w_owner].fbp = s_map.fbp1;
    s_hr[t].fbp = 0;
    s_w_owner = t;
    s_hr_cur = -1;                    /* (FRAME_2 again at the bind) */
}

/* An XYOFFSET of the kept world: its first pass's place, and a note of where
 * the packet has it (gs_samples.c). */
static void world_offset(uint64_t offset)
{
    ad(GS_REG_XYOFFSET_2, offset + world_place(s_world.samples, 0));
    if (s_world.offsets == WORLD_OFFSETS) { world_spoilt(SPOILT_SIZE); return; }
#ifdef HOST_GS
    s_world.at[s_world.offsets] = &s_pkt_memory[s_cur][s_n - 1].lo;
#else
    s_world.at[s_world.offsets] = (volatile uint64_t *)(((uintptr_t)&s_pkt_memory[s_cur][s_n - 1].lo & 0x1FFFFFFFu) | 0x20000000u);
#endif
    s_world.offset[s_world.offsets++] = offset;
}

/* Context 2 now draws into target t (frame, offset, scissor). */
static void hires_bind(int t, int cx0, int cy0, int cx1, int cy1)
{
    w_take(t);
    if (t == s_w_owner) s_w_dirty = 1;
    const HiresTarget *h = &s_hr[t];
    s_hr_drawn[t] = 1;
    if (s_hr_cur != t) {
        s_hr_cur = t;
        ad(GS_REG_FRAME_2, GS_SET_FRAME(h->fbp, target_fbw(), psm_at(h->fbp), 0));
        const uint64_t offset = GS_SET_XYOFFSET(txx((1024 + h->x) << 4), txy((1024 + h->y) << 4));
        if (s_world.state > 0) world_offset(offset);
        else ad(GS_REG_XYOFFSET_2, offset);
        s_scissor2 = ~0ull;
    }
    int x0 = sxp(cx0 - h->x), x1 = sxp(cx1 + 1 - h->x) - 1;
    int y0 = syp(cy0 - h->y), y1 = syp(cy1 + 1 - h->y) - 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > sxp(h->w) - 1) x1 = sxp(h->w) - 1;
    if (y1 > syp(h->h) - 1) y1 = syp(h->h) - 1;
    if (s_map.z24 && s_world_z && y1 >= Z_ROWS) y1 = Z_ROWS - 1;     /* (the Z buffer ends there) */
    uint64_t sc = GS_SET_SCISSOR(x0, x1, y0, y1);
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
    w_take(t);   /* (PRECISION 32-BIT: before the staging area is filled) */
    DBG_TRACE("upload t%d %d,%d %dx%d%s", t, x, y, w, h, src ? "" : " (from the VRAM)");
    /* stage whole qwords: columns from x rounded down to 8, width up to 8
     * (the extra columns are not drawn: anything will do there) */
    const int sx = x & ~7, sw = ((x + w + 7) & ~7) - sx;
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
    ad(GS_REG_TEX0_2, GS_SET_TEX0(STAGE_BLK, STAGE_W / 64, GS_PSM_16, 9, 7, 1, 1, 0, 0, 0, 0, 0));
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
    int any = 0;
    for (int t = 0; t < 2 && !s_hr_off; t++) {
        const HiresTarget *r = &s_hr[t];
        if (!r->valid) continue;
        const int x0 = x > r->x ? x : r->x, y0 = y > r->y ? y : r->y;
        const int x1 = x + w < r->x + r->w ? x + w : r->x + r->w, y1 = y + h < r->y + r->h ? y + h : r->y + r->h;
        if (x1 <= x0 || y1 <= y0) continue;
        for (int cy = y0; cy < y1; cy += STAGE_H)
            for (int cx = x0; cx < x1; cx += STAGE_W - 8) {
                const int cw = x1 - cx < STAGE_W - 8 ? x1 - cx : STAGE_W - 8, ch = y1 - cy < STAGE_H ? y1 - cy : STAGE_H;
                stage_into(t, cx, cy, cw, ch, src ? src + (size_t)(cy - y) * stride + (cx - x) : NULL, stride);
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
    /* (kept a while: a frame can take more than one list, and the haze
     * comes and goes with the puffs) */
    if (s_copy_slot >= 0) { s_copy_thr = s_copy_slot + 16; s_copy_age = 0; }
    else if (s_copy_thr >= 0 && ++s_copy_age > 30) s_copy_thr = -1;
    s_copy_slot = -1;
    DBG_TRACE("z clear");
    int t = s_hr[0].valid ? 0 : s_hr[1].valid ? 1 : -1;
    if (s_map.w32 && s_w_owner >= 0 && s_hr[s_w_owner].valid) t = s_w_owner;   /* (W: not a take) */
    if (t < 0 || s_hr_off) return;
    const HiresTarget *r = &s_hr[t];
    const int dirty = s_w_dirty;
    hires_bind(t, r->x, r->y, r->x + r->w - 1, r->y + r->h - 1);
    s_w_dirty = dirty;                               /* (colour masked off: nothing drawn) */
    ad(GS_REG_FRAME_2, GS_SET_FRAME(r->fbp, target_fbw(), psm_at(r->fbp), 0xFFFFFFFFu));
    ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, zpsm(), 0));
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 1, 1, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, 0, 0));
    int rows = r->h;
    while (s_map.z24 && syp(rows) > Z_ROWS) --rows;  /* (texture slots begin behind the Z24 buffer) */
    sprite_columns(t, r->x, r->y, r->x + r->w, r->y + rows, 0);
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

