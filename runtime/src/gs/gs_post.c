/*
 * gs/gs_post.c - part of the GS backend (runtime/src/gs_backend.c):
 * post-processing, done the way PS2 games did it, with the GS alone.
 *
 * At the HUD point (gpu_hooks.c: the 3D world is finished, the HUD not yet
 * drawn), on the target being drawn:
 *  - MOTION BLUR: a history of the world (without the HUD) at a quarter of
 *    the size, in two texture slots kept for it: each frame the new world,
 *    reduced, is blended into it, and it is laid back over the world,
 *    stretched (bilinear), at a fixed alpha: soft trails behind what moves.
 *  - BLOOM: the picture is reduced into the staging area (bilinear, to at
 *    most 160x128), a grey is subtracted (the GS's (Cd - Cs) blend with
 *    colour clamping: a bright pass), the rest doubled, blurred by four
 *    offset bilinear copies twice, and added back over the picture
 *    stretched (bilinear) at a fixed strength.
 *  - LIGHT SHAFTS (Mitchell, GPU Gems 3 ch. 13, the PS2 way): the picture
 *    reduced as for bloom, a bright pass (the brightest sky; what stands in
 *    front of the sun is dark), darkened with the distance from the sun (a
 *    Gouraud fan, Cd (1 - As), squared, nothing past a third of the
 *    width), then blurred toward the sun's point by three
 *    passes of four copies each, scaled about it, each pass reaching four
 *    times as far; added back over the picture. Only while the game has
 *    the sun on screen (display_sun), hidden by the land or not.
 * At a target's presentation (gs_display.c), once per drawn frame:
 *  - SCANLINES: every other line of the 2x picture darkened (Cd x FIX),
 *    HUD included, as a CRT's.
 * The HUD stays sharp and unblurred. All off by default (DISPLAY page).
 */

int g_gs_bloom, g_gs_mblur, g_gs_scanlines;   /* (settings_store.c) */
int g_gs_shafts;                              /* LIGHT SHAFTS (settings_store.c) */
static int s_sun_x, s_sun_y, s_sun_on;        /* the sun this frame: PS1 pixels, drawing offset included */
void gsb_post_sun(int x, int y, int on) { s_sun_x = x; s_sun_y = y; s_sun_on = on; }
static int s_post_fresh = 1;                  /* the history holds nothing yet */
static int s_vis_h = 240;                     /* the lines last shown (PS1): the rows below are the game's scratch */

/* at a frame's start: MOTION BLUR's two slots and GROUND DETAIL's one,
 * kept or given back */
static void post_frame_start(void)
{
    extern int g_gs_detail;
    const int want = (g_gs_mblur ? 2 : 0) + (g_gs_detail ? 1 : 0);   /* (MOTION BLUR's two, GROUND DETAIL's on top: gs_detail.c) */
    if (want == s_post_slots) return;
    s_post_slots = want;
    s_post_fresh = 1;
    texcache_reset();
    for (int i = 0; i < REP_SLOTS; i++) s_rep[i].rec = -1;   /* (the replacement slots moved down) */
}

static void post_frame(int fbp, int fbw, int w, int h)
{
    ad(GS_REG_FRAME_2, GS_SET_FRAME(fbp, fbw, T_PSM, 0));
    ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(0, 0));
    ad(GS_REG_SCISSOR_2, GS_SET_SCISSOR(0, w - 1, 0, h - 1));
}

static void post_begin(void)
{
    z_apply(0);
    ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));   /* (Z test always: the GS has no "off") */
    ad(GS_REG_FBA_2, 0);
    ad(GS_REG_DTHE, 0);
    ad(GS_REG_PABE, 0);
    ad(GS_REG_COLCLAMP, 1);
    ad(GS_REG_CLAMP_2, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
}

static void post_end(void)
{
    state_forget();
    s_scissor2 = ~0ull;
}

/* a sprite of texture (u0, v0)-(u1, v1) (texels x16) over (x0, y0)-(x1, y1)
 * (pixels), or flat in colour c when tme is 0; blended with alpha if abe */
static void post_sprite(int tme, int abe, uint32_t c, int u0, int v0, int u1, int v1, int x0, int y0, int x1, int y1)
{
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, tme, 0, abe, 0, 1, 1, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, 0x80, 0));
    if (tme) ad(GS_REG_UV, GS_SET_UV(u0, v0));
    ad(GS_REG_XYZ2, GS_SET_XYZ(x0 << 4, y0 << 4, 0));
    if (tme) ad(GS_REG_UV, GS_SET_UV(u1, v1));
    ad(GS_REG_XYZ2, GS_SET_XYZ(x1 << 4, y1 << 4, 0));
}

static inline uint64_t post_tex(int fbp, int fbw, int tw, int th)
{
    return GS_SET_TEX0(fbp * 32, fbw, T_PSM, tw, th, 0, 1, 0, 0, 0, 0, 0);   /* (RGB only, DECAL) */
}

/* LIGHT SHAFTS over target h's picture (W x H), from s_sun_x, s_sun_y */
static void post_shafts(const HiresTarget *h, int W, int H, int sp)
{
    const int f = (H + 127) / 128 > 4 ? (H + 127) / 128 : 4;
    const int dw = W / f, dh = H / f, sw = POST_WIDTH / 64;
    /* the sun in the reduced buffer, texels (it may lie a little outside) */
    const float sx = (float)(s_sun_x - h->x) * (float)s_sfx / 65536.0f / (float)f;
    const float sy = (float)(s_sun_y - h->y) * (float)s_sfy / 65536.0f / (float)f;
    ad(GS_REG_TEXFLUSH, 0);
    /* 1: reduced into A (0, 0) */
    post_frame(sp, sw, POST_WIDTH, POST_HEIGHT);
    ad(GS_REG_CLAMP_2, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
    ad(GS_REG_TEX0_2, post_tex(h->fbp, target_fbw(), 10, 10));
    ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    post_sprite(1, 0, 0x808080, 8, 8, (W << 4) - 8, (H << 4) - 8, 0, 0, dw, dh);
    /* 2: the bright pass (the sky by the sun; AC3's skies are bright, so
     * only the top of the range), x 4 */
    ad(GS_REG_ALPHA_2, GS_SET_ALPHA(1, 0, 2, 2, 128));        /* (Cd - Cs) x 1 */
    post_sprite(0, 1, 0xC8C8C8, 0, 0, 0, 0, 0, 0, dw, dh);
    ad(GS_REG_ALPHA_2, GS_SET_ALPHA(1, 2, 2, 2, 255));        /* Cd x 2, twice */
    post_sprite(0, 1, 0, 0, 0, 0, 0, 0, 0, dw, dh);
    post_sprite(0, 1, 0, 0, 0, 0, 0, 0, 0, dw, dh);
    /* 3: darker away from the sun, Cd (1 - As): a fan, As 0 at the sun to
     * 128 at a third of the buffer's width, then a ring out past the
     * corners at 128; twice (a squared falloff) */
    {
        const float r0 = (float)dw * 0.34f, r1 = (float)(dw + dh) * 2.0f;
        ad(GS_REG_ALPHA_2, GS_SET_ALPHA(2, 1, 0, 1, 0));      /* (0 - Cd) As + Cd */
        const int n = 16;
        #define XYC(t) ((t) < 0.0f ? 0 : (t) > 4000.0f ? 0xFA00 : (int)((t) * 16.0f))
        for (int twice = 0; twice < 2; twice++)
            for (int k = 0; k < n; k++) {
                const float a0 = 6.2831853f * (float)k / (float)n, a1 = 6.2831853f * (float)(k + 1) / (float)n;
                const float c0 = cosf(a0), s0 = sinf(a0), c1 = cosf(a1), s1 = sinf(a1);
                const float tx[3][3] = { { sx, sx + r0 * c0, sx + r0 * c1 }, { sx + r0 * c0, sx + r1 * c0, sx + r0 * c1 }, { sx + r0 * c1, sx + r1 * c0, sx + r1 * c1 } };
                const float ty[3][3] = { { sy, sy + r0 * s0, sy + r0 * s1 }, { sy + r0 * s0, sy + r1 * s0, sy + r0 * s1 }, { sy + r0 * s1, sy + r1 * s0, sy + r1 * s1 } };
                for (int t = 0; t < 3; t++) {
                    ad(GS_REG_PRIM, GS_SET_PRIM(3, 1, 0, 0, 1, 0, 0, 1, 0));   /* triangle, Gouraud, blended */
                    for (int v = 0; v < 3; v++) {
                        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, (t == 0 && v == 0) ? 0 : 0x80, 0));
                        ad(GS_REG_XYZ2, GS_SET_XYZ(XYC(tx[t][v]), XYC(ty[t][v]), 0));
                    }
                }
            }
        #undef XYC
    }
    /* 4: toward the sun, three passes A -> B -> A -> B: four copies each,
     * contracted about the sun by 1, 1 - d, 1 - 2d, 1 - 3d, a quarter each */
    static const float k_d[3] = { 0.025f, 0.1f, 0.4f };
    int src = 0;
    for (int pass = 0; pass < 3; pass++) {
        const int sx0 = src ? dw : 0, dx0 = src ? 0 : dw;
        ad(GS_REG_TEXFLUSH, 0);
        post_sprite(0, 0, 0, 0, 0, 0, 0, dx0, 0, dx0 + dw, dh);   /* (clear) */
        ad(GS_REG_TEX0_2, post_tex(sp, sw, 9, 7));
        ad(GS_REG_CLAMP_2, GS_SET_CLAMP(2, 2, sx0, sx0 + dw - 1, 0, dh - 1));   /* (region: this buffer alone) */
        ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 2, 2, 1, 32));          /* Cd + Cs / 4 */
        for (int k = 0; k < 4; k++) {
            const float c = 1.0f - (float)k * k_d[pass];
            const float u0 = sx + (0.0f - sx) * c, u1 = sx + ((float)dw - sx) * c;
            const float v0 = sy + (0.0f - sy) * c, v1 = sy + ((float)dh - sy) * c;
            #define UVC(t) ((t) < 0.0f ? 0 : (t) > 1000.0f ? 16000 : (int)((t) * 16.0f))   /* (UV is unsigned; the region clamp does the rest) */
            post_sprite(1, 1, 0x808080, UVC(u0 + (float)sx0), UVC(v0), UVC(u1 + (float)sx0), UVC(v1), dx0, 0, dx0 + dw, dh);
            #undef UVC
        }
        src ^= 1;
    }
    /* 5: added over the picture, stretched */
    const int fx0 = src ? dw : 0;
    ad(GS_REG_TEXFLUSH, 0);
    post_frame(h->fbp, target_fbw(), W, H);
    ad(GS_REG_TEX0_2, post_tex(sp, sw, 9, 7));
    ad(GS_REG_CLAMP_2, GS_SET_CLAMP(2, 2, fx0, fx0 + dw - 1, 0, dh - 1));
    ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 2, 2, 1, 80));              /* Cd + Cs x 5/8 */
    post_sprite(1, 1, 0x808080, (fx0 << 4) + 8, 8, ((fx0 + dw) << 4) - 8, (dh << 4) - 8, 0, 0, W, H);
}

/* the 3D world of target t is finished */
#include "gs_photo.c"

static void gs_post_world(int t)
{
    const int sp = post_scratch(&s_map, s_world.state);
    const int sun = g_gs_shafts && s_sun_on && s_sfy >= (2 << 16);
    const int bloom = sp >= 0 && g_gs_bloom;
    const int shafts = sp >= 0 && sun;
#ifdef AC3_EMOTION_POOL_H
    if (sp < 0 && (ep_stats.stages & EP_POST) && (g_gs_bloom || sun)) ++ep_stats.post_busy;
#endif
    if ((!bloom && !g_gs_mblur && !shafts && !g_photo.on && !g_canvas) || t < 0 || !s_hr[t].valid) return;
    const HiresTarget *h = &s_hr[t];
    const int W = sxp(h->w), H = syp(s_vis_h < h->h ? s_vis_h : h->h);
    if (W <= 0 || H <= 0) return;
#ifdef AC3_EMOTION_POOL_H
    if ((bloom || shafts) && s_map.stage_shift) ++ep_stats.post_reuse;
#endif
    post_begin();
    if (g_gs_mblur && s_post_slots) {   /* the world's history: the new world into it, then it over the world */
        const int f = (H + 127) / 128 > 4 ? (H + 127) / 128 : 4;
        const int hw = W / f, hh = H / f;
        const int hp = (TEXC_BLOCK0 + (s_map.slots - s_post_slots) * TEXC_SLOT_BLKS) / 32;   /* (its page; 192 wide) */
        ad(GS_REG_TEXFLUSH, 0);
        post_frame(hp, 3, hw, hh);
        ad(GS_REG_TEX0_2, post_tex(h->fbp, target_fbw(), 10, 10));
        ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
        ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 2, 1, s_post_fresh ? 128 : 64));   /* history = lerp(history, world, 1/2) */
        post_sprite(1, 1, 0x808080, 8, 8, (W << 4) - 8, (H << 4) - 8, 0, 0, hw, hh);
        s_post_fresh = 0;
        ad(GS_REG_TEXFLUSH, 0);
        post_frame(h->fbp, target_fbw(), W, H);
        ad(GS_REG_TEX0_2, post_tex(hp, 3, 8, 7));
        ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 2, 1, g_gs_mblur == 1 ? 36 : 60));   /* world = lerp(world, history, FIX) */
        post_sprite(1, 1, 0x808080, 8, 8, (hw << 4) - 8, (hh << 4) - 8, 0, 0, W, H);
    }
    if (bloom) {
        const int f = (H + 127) / 128 > 4 ? (H + 127) / 128 : 4;   /* reduction: into 128 lines at most */
        const int dw = W / f, dh = H / f;
        ad(GS_REG_TEXFLUSH, 0);
        /* 1: the picture, reduced into staging region A (0, 0) */
        post_frame(sp, POST_WIDTH / 64, POST_WIDTH, POST_HEIGHT);
        ad(GS_REG_TEX0_2, post_tex(h->fbp, target_fbw(), 10, 10));
        ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));       /* bilinear */
        post_sprite(1, 0, 0x808080, 8, 8, (W << 4) - 8, (H << 4) - 8, 0, 0, dw, dh);
        /* 2: the bright pass, Cd - grey (clamped), then doubled */
        const int thr = g_gs_bloom == 1 ? 0xB8 : 0xA0;   /* (only the brightest: flames, sun, explosions; AC3's skies are bright) */
        ad(GS_REG_ALPHA_2, GS_SET_ALPHA(1, 0, 2, 2, 128));        /* (Cd - Cs) x 1 */
        post_sprite(0, 1, (uint32_t)thr * 0x010101u, 0, 0, 0, 0, 0, 0, dw, dh);
        ad(GS_REG_ALPHA_2, GS_SET_ALPHA(1, 2, 2, 2, 255));        /* Cd x 2 */
        post_sprite(0, 1, 0, 0, 0, 0, 0, 0, 0, dw, dh);
        /* 3: blurred, A -> B -> A, four offset taps each, a quarter each */
        for (int pass = 0; pass < 2; pass++) {
            const int sx = pass ? dw : 0, dx = pass ? 0 : dw, r = pass ? 40 : 24;   /* (tap offsets, texels x16) */
            ad(GS_REG_TEXFLUSH, 0);
            post_sprite(0, 0, 0, 0, 0, 0, 0, dx, 0, dx + dw, dh);          /* (clear) */
            ad(GS_REG_TEX0_2, post_tex(sp, POST_WIDTH / 64, 9, 7));
            ad(GS_REG_CLAMP_2, GS_SET_CLAMP(2, 2, sx, sx + dw - 1, 0, dh - 1));   /* (this half alone) */
            ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 2, 2, 1, 32));               /* Cd + Cs / 4 */
            static const int k_off[4][2] = { { -1, -1 }, { 1, -1 }, { -1, 1 }, { 1, 1 } };
            for (int k = 0; k < 4; k++) {
                /* (UV has no sign: a tap that would start left of or above
                 * the texture starts a few pixels in. At -1 it read from
                 * 1023 down, all of it the last row: coloured bars.) */
                int u0 = (sx << 4) + k_off[k][0] * r + 8, v0 = k_off[k][1] * r + 8, x0 = 0, y0 = 0;
                const int u1 = u0 + (dw << 4) - 16, v1 = v0 + (dh << 4) - 16;
                while (u0 < 0) { u0 += 16; ++x0; }
                while (v0 < 0) { v0 += 16; ++y0; }
                post_sprite(1, 1, 0x808080, u0, v0, u1, v1, dx + x0, y0, dx + dw, dh);
            }
        }
        /* 4: added back over the picture, stretched */
        ad(GS_REG_TEXFLUSH, 0);
        post_frame(h->fbp, target_fbw(), W, H);
        ad(GS_REG_TEX0_2, post_tex(sp, POST_WIDTH / 64, 9, 7));
        ad(GS_REG_CLAMP_2, GS_SET_CLAMP(2, 2, 0, dw - 1, 0, dh - 1));
        ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 2, 2, 1, g_gs_bloom == 1 ? 64 : 112));   /* Cd + Cs x FIX */
        post_sprite(1, 1, 0x808080, 8, 8, (dw << 4) - 8, (dh << 4) - 8, 0, 0, W, H);
    }
    if (shafts) post_shafts(h, W, H, sp);
    if (g_photo.on) gs_photo(h, W, H);
    if (g_canvas) gs_canvas(g_canvas, W, H);
    post_end();
}

/* target t is about to be shown, its visible lines (PS1) vis_h */
static void gs_post_present(int t, int vis_h)
{
    s_vis_h = vis_h;
    if (!g_gs_scanlines || t < 0 || !s_hr[t].valid || s_sfy < (2 << 16)) return;
    if (!s_hr_drawn[t]) return;
    s_hr_drawn[t] = 0;
    const HiresTarget *h = &s_hr[t];
    const int W = sxp(h->w), H = syp(vis_h < h->h ? vis_h : h->h);
    post_begin();
    post_frame(h->fbp, target_fbw(), W, H);
    ad(GS_REG_ALPHA_2, GS_SET_ALPHA(1, 2, 2, 2, 80));   /* Cd x 80/128 on the odd lines */
    for (int y = 1; y < H; y += 2) post_sprite(0, 1, 0, 0, 0, 0, 0, 0, y, W, y + 1);
    post_end();
}

/* the canvas alone, over the framebuffer at (x, y) (a screen that has no world:
 * the first one). Nothing before that one has been shown once. */
void gsb_canvas_now(int x, int y)
{
    int t = -1;
    for (int k = 0; k < 2; k++) if (s_hr[k].valid && s_hr[k].x == x && s_hr[k].y == y) t = k;
    if (!g_canvas || t < 0) return;
    const HiresTarget *h = &s_hr[t];
    const int H = syp(s_vis_h > 0 && s_vis_h < h->h ? s_vis_h : h->h);
    post_begin();
    post_frame(h->fbp, target_fbw(), sxp(h->w), H);
    gs_canvas(g_canvas, sxp(h->w), H);
    post_end();
}

/* the HUD point (gpu/gpu_hooks.c): the 3D world just finished */
void gsb_post_world(void)
{
#ifdef AC3_DEBUG
    dbg_world_end();   /* (gs_debug.c: Z dumps, before the HUD and the next list clear it) */
#endif
    gs_post_world(s_hr_draw >= 0 ? s_hr_draw : s_hr_cur);
}
