/*
 * gs/gs_native.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Native polygons: batches per ordering-table entry with incremental state.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* Palette switch for a 4/8-bit textured polygon whose state differs from
 * the one just set only in its CLUT: the palette's row looked up (loaded
 * from the PS1 VRAM image or the palette cache), TEXCLUT moved and TEX0 written again (CLD=1 loads
 * the palette on every TEX0 write). Everything else stays. */
static void clut_switch(RasterState *rs, PrimState *p, uint32_t uv0)
{
    ZONE(Z_G_CLUT);
    rs->clut_x = (int)((uv0 >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv0 >> 22) & 0x1FF);
    p->clutx = rs->clut_x; p->cluty = rs->clut_y;
    uint64_t tc;
    const int cbp = clut_ref(p->clutx, p->cluty, p->depth == 0 ? 16 : 256, &tc);
    const uint64_t tex0 = (s_tex0_want & ~(0x3FFFull << 37)) | (uint64_t)cbp << 37;   /* (CBP: the image or the palette cache) */
    set_reg(GS_REG_TEXCLUT, tc, &s_texclut);
    s_tex0_want = tex0;
    s_tex0 = ~0ull;                          /* (written by tex_bind: CLD=1 loads the palette) */
}

static inline uint32_t native_key(const NativePoly *np)
{
    const uint32_t op = np->w[0] >> 24;
    const int g = (op & 0x10) != 0;
    return ((op & 0x07) << 16) | ((op & 0x04) ? ((g ? np->w[5] : np->w[4]) >> 16) & 0xFFFF : 0);
}

/* A list of native polygons for one ordering-table entry (textured quads of
 * the world: never in the HUD, never 24-bit). Same results as gsb_polygon
 * per polygon, but the draw state is only set again when a polygon's texture
 * page, palette or kind differs from the one before it, and the fractions
 * and depth come with the polygon. */
static void native_draw_list(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done);

int g_native_palette_pairs = 1;
int g_native_vu_models = 1;

/* Within one OT slot, turn alternating opaque palettes ABAB into AABB.
 * Only swap the middle primitives when they have disjoint screen bounds.
 * Keep the same page, first/last palette and all decal overlaps in order. */
static inline int native_separate(const NativePoly *a, const NativePoly *b, unsigned op)
{
    const int stride = (op & 16) ? 3 : 2;
    const int count = (op & 8) ? 4 : 3;
    for (int shift = 0; shift <= 16; shift += 16) {
        int lo[2] = {1024,1024}, hi[2] = {-1024,-1024};
        for (int j = 0; j < 2; ++j) {
            const uint32_t *p = (j ? b : a)->w + 1;
            for (int i = 0; i < count; ++i) {
                int x = (int)(((p[i*stride] >> shift) & 2047u) ^ 1024u) - 1024;
                if (x < lo[j]) lo[j] = x;
                if (x > hi[j]) hi[j] = x;
            }
        }
        if (hi[0] + 2 < lo[1] || hi[1] + 2 < lo[0]) return 1;
    }
    return 0;
}

static void native_pair_palettes(const NativePoly **list, int count)
{
    if (!g_native_palette_pairs) return;
    for (int i = 3; i < count; ++i) {
        const NativePoly *a=list[i-3], *b=list[i-2], *c=list[i-1], *d=list[i];
        const unsigned op = a->w[0] >> 24;
        if ((op & 0xE6) != 0x24 || (b->w[0] >> 24) != op ||
            (c->w[0] >> 24) != op || (d->w[0] >> 24) != op) continue;
        if (a->fade || b->fade || c->fade || d->fade || a->band || b->band || c->band || d->band) continue;
        const unsigned page = (op & 16) ? 5 : 4;
        if ((a->w[2] >> 16) == (b->w[2] >> 16) ||
            ((a->w[2] ^ c->w[2]) >> 16) ||
            /* ABAC -> AABC also saves a bind. ABAA would add one. */
            !((a->w[2] ^ d->w[2]) >> 16) ||
            ((a->w[page] ^ b->w[page]) | (a->w[page] ^ c->w[page]) |
             (a->w[page] ^ d->w[page])) >> 16) continue;
        if (native_separate(b,c,op)) {
            list[i-2] = c;
            list[i-1] = b;
            i += 2;
        }
    }
}

void gsb_native_polys(RasterState *rs, const NativePoly *pool, uint16_t head, uint8_t *done)
{
    DBG_TRACE("native polys (an entry)");
    ZONE(Z_G_NATIVE);
    /* Preserve boundaries between ordering-table entries. */
    static const NativePoly *list[512];
    int count = 0;
    for (uint16_t i = head; i; i = pool[i - 1].next) {
        if (done[i - 1]) continue;
        if (count == 512) {
            if (s_world_z && !s_fade) native_pair_palettes(list, count);
            native_draw_list(rs, pool, list, count, 0, done);
            count = 0;
        }
        list[count++] = &pool[i - 1];
    }
    if (count >= 4 && s_world_z && !s_fade) native_pair_palettes(list, count);
    native_draw_list(rs, pool, list, count, 0, done);
}

/* With the Z buffer on: every opaque, unfaded native polygon of the frame at
 * once, at the start of the 3D world, sorted by texture page and kind (the Z
 * test keeps them correct whatever the order). The rest stays with its
 * ordering-table entry. */
/* Thread the existing bucket links together. The draw loop consumes
 * these indices directly, so no 65,535-pointer staging array is needed. */
static uint16_t world_next[65535], world_first;
void gsb_native_world(RasterState *rs, const NativePoly *pool, int count, uint8_t *done)
{
    DBG_TRACE("native world %d", count);
    ZONE(Z_G_NATIVE);
    /* (as large as the pool can be: 65,535, with 0xFFFF the list's end) */
    static uint32_t keys[64];
    static uint16_t first[64], tail[64];
    int nkeys = 0, n = 0;
    if (count > 65535) count = 65535;
    for (int i = count - 1; i >= 0; i--) {          /* buckets by key (reverse: kept in pool order) */
        if ((int)pool[i].slot <= s_copy_thr) continue;   /* (at or nearer than a screen copy: in order) */
        const uint32_t k = native_key(&pool[i]);
        int b = 0;
        while (b < nkeys && keys[b] != k) b++;
        if (b == nkeys) {
            if (nkeys == 64) b = 63;
            else { keys[nkeys] = k; first[nkeys] = 0xFFFF; tail[nkeys] = (uint16_t)i; nkeys++; }
        }
        world_next[i] = first[b];
        first[b] = (uint16_t)i;
        ++n;
    }
    world_first = nkeys ? first[0] : 0xFFFF;
    for (int b = 1; b < nkeys; ++b) world_next[tail[b - 1]] = first[b];
    native_draw_list(rs, pool, NULL, n, 1, done);
}

static void native_draw_list_body(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done);
static void native_draw_list(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done)
{
    s_in_native = 1;
    gsb_set_filter(1);                       /* (back to 0 at the next other draw: apply_state) */
    native_draw_list_body(rs, pool, list, count, mode, done);
    s_in_native = 0;
}

/* The state the last native list ended with, kept while nothing else has
 * touched the drawing state (s_state_epoch): the next list whose first
 * polygon has the same texture page, kind, fade and drawing environment
 * goes on without setting it up again (most lists start that way). */
static struct {
    int valid;
    uint32_t epoch, key0, key1, key2;
    int fade, clip[4], mask_set, mask_check, tw[4], semi_mode, dither, hr;
    PrimState p;
} s_nlast;
static inline int nlast_env_same(const RasterState *rs)
{
    return s_nlast.clip[0] == rs->clip_x0 && s_nlast.clip[1] == rs->clip_y0 && s_nlast.clip[2] == rs->clip_x1 &&
           s_nlast.clip[3] == rs->clip_y1 && s_nlast.mask_set == rs->mask_set && s_nlast.mask_check == rs->mask_check &&
           s_nlast.tw[0] == rs->tw_mask_x && s_nlast.tw[1] == rs->tw_mask_y && s_nlast.tw[2] == rs->tw_off_x &&
           s_nlast.tw[3] == rs->tw_off_y && s_nlast.semi_mode == rs->semi_mode && s_nlast.dither == s_dither;
}

static void native_draw_list_body(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done)
{
    uint32_t key0 = 0, key1 = 0, key2 = 0;
    int have_state = 0, fade_prev = -2;
    PrimState p;
    s_sq = 0;
    uint16_t index = world_first;
    for (int li = 0; li < count; li++) {
        const NativePoly *np;
        if (mode == 1) {
            np = &pool[index];
            index = world_next[index];   /* advance before any clip or fade rejection */
        } else np = list[li];
        const uint32_t *cmd = np->w;
        uint32_t zt0 = 0;
#ifdef AC3_PROF_NATIVE
        zt0 = zone_now();
#endif
        const uint32_t op = cmd[0] >> 24;
        const int g = (op & 0x10) != 0, tex = (op & 0x04) != 0, quad = (op & 0x08) != 0;
        const int n = quad ? 4 : 3;
        const int stride = 1 + g + tex; /* XY, optional color and UV per corner */
        int vx[4], vy[4];
        int minx = 1 << 20, maxx = -(1 << 20), miny = 1 << 20, maxy = -(1 << 20);
        /* vertex words: flat textured: c xy uv xy uv ...; Gouraud: c xy uv c xy uv ... */
        for (int v = 0; v < n; v++) {
            const uint32_t xy = cmd[stride * v + 1];
            vx[v] = sx11(xy) + rs->off_x; vy[v] = sx11(xy >> 16) + rs->off_y;
            if (vx[v] < minx) minx = vx[v];
            if (vx[v] > maxx) maxx = vx[v];
            if (vy[v] < miny) miny = vy[v];
            if (vy[v] > maxy) maxy = vy[v];
        }
        if (maxx - minx > 1023 || maxy - miny > 511) continue;
        if (maxx < rs->clip_x0 || minx > rs->clip_x1 + 1 || maxy < rs->clip_y0 || miny > rs->clip_y1 + 1) continue;
        /* fade by depth, per vertex: the GS blends with each vertex's alpha
         * (interpolated across the polygon), so the edge of the drawn ground
         * is a smooth gradient instead of whole polygons or tiles */
        int av[4] = { 256, 256, 256, 256 }, vfade = 0;
        if (np->band && !(op & 0x02)) {
            const int bs = s_band[np->band][0], be = s_band[np->band][1];
            if (be > bs) {
                int all_gone = 1;
                for (int v = 0; v < n; v++) {
                    const int z = np->vz[v];
                    av[v] = z <= bs ? 256 : z >= be ? 0 : (be - z) * 256 / (be - bs);
                    if (av[v] < 256) vfade = 1;
                    if (av[v] > 0) all_gone = 0;
                }
                if (all_gone) continue;
            }
        }
        int fade = vfade ? FADE_VERTEX : np->fade ? np->fade : s_fade;
        if (mode == 1) {                         /* the world batch: opaque, unfaded only */
            if (fade || (op & 0x02)) continue;
        }
#ifdef AC3_NATIVE_PS2
        hw_stats.native_drawn++;
#endif
        done[np - pool] = 1;
        const uint32_t uv0 = tex ? cmd[2] : 0, uv1 = tex ? (g ? cmd[5] : cmd[4]) : 0;
        /* only what changed: a texture page or blending kind needs the full
         * state; palette, shading and fade have their own cheap switches */
        if (!have_state && s_nlast.valid && s_nlast.epoch == s_state_epoch && s_nlast.hr == s_hr_draw &&
            s_hr_draw >= 0 && s_nlast.fade == fade && nlast_env_same(rs)) {
            have_state = 1;                         /* the previous list's state is still in place */
            p = s_nlast.p; key0 = s_nlast.key0; key1 = s_nlast.key1; key2 = s_nlast.key2; fade_prev = fade;
            if (tex) gpu_set_texpage(rs, (uv1 >> 16) & 0xFFFF);
            mark_drawn(rs);
        }
        const int page_change = !have_state || tex != (int)p.textured || (op & 0x03) != (key0 & 0x03) ||
                                (uv1 >> 16) != key2 || (!tex && op != key0);
        if (page_change) {
            ZONE(Z_N_PAGE);
            key0 = op; key1 = uv0 >> 16; key2 = uv1 >> 16; fade_prev = fade;
            if (tex) {
                rs->clut_x = (int)((uv0 >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv0 >> 22) & 0x1FF);
                gpu_set_texpage(rs, (uv1 >> 16) & 0xFFFF);
            }
            PrimState q = { tex, tex && (op & 0x01), (op & 0x02) != 0, g, 0, 0, 0, 0, 0, 0, 0 };
            if (tex) { q.tpx = rs->tp_x; q.tpy = rs->tp_y; q.depth = rs->tp_depth; q.clutx = rs->clut_x; q.cluty = rs->clut_y; }
            q.dither_ok = dither_now() && (g || (tex && !q.raw));
            if (!q.semi) q.fade = fade;
            apply_state(rs, &q, 0);
            if (s_hr_draw < 0) return;               /* the whole list: outside every target */
            if (q.fade == FADE_VERTEX)               /* Cs * As + Cd * (1 - As), As from the vertices */
                set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
            if (!have_state) mark_drawn(rs);
            p = q;
            have_state = 1;
        } else {
            if (g != p.gouraud) {                   /* Gouraud or flat: dithering only */
                p.gouraud = g;
                p.dither_ok = dither_now() && (g || (tex && !p.raw));
                set_flag(GS_REG_DTHE, p.dither_ok ? 1 : 0, &s_dthe);
            }
            key0 = op;
            if ((uv0 >> 16) != key1) {
                key1 = uv0 >> 16;
                if (p.depth < 2) clut_switch(rs, &p, uv0);
            }
            if (fade != fade_prev && !p.semi) {     /* fade: the blend factor only */
                fade_prev = fade;
                p.fade = fade;
                texa_fade(tex && fade == FADE_VERTEX);
                if (fade == FADE_VERTEX) {
                    set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
                    set_flag(GS_REG_PABE, 0, &s_pabe);
                } else if (fade) {
                    set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 2, 1, fade), &s_alpha);
                    set_flag(GS_REG_PABE, 0, &s_pabe);
                } else {
                    set_flag(GS_REG_PABE, tex ? 1 : 0, &s_pabe);
                }
            }
        }
#ifdef AC3_TEST_SCRIPT
        {
            static unsigned total, exact;
            total++; exact += np->fvalid != 0;
            if (total % 100000 == 0) rt_log("subpx: native polygons %u, exact %u\n", total, exact);
        }
#endif
#ifdef AC3_PROF_NATIVE
        g_zone_cycles[Z_N_PRE] += zone_now() - zt0; g_zone_calls[Z_N_PRE]++;
        ZONE(Z_N_EMIT);
#endif
        (void)zt0;
        /* a palette or image upload since TEX0 was written (another list's
         * palette, a VRAM row synced into the image): the CLUT buffer and
         * TEX0 load again before this polygon samples them */
        const int zmode = s_world_z ? (p.semi ? 2 : 1) : 0;
        z_apply(zmode);
        /* perspective-correct texturing (TEXTURES setting): S, T and Q = 1/depth
         * per vertex instead of the PS1's affine UV, when the depths are known */
        int persp = tex && g_gs_perspective;
        for (int v = 0; persp && v < n; v++)
            persp = np->vz[v] > 0;
        /* a replacement image from the texture pack (gs_texrep.c) */
        /* the texture: a replacement, an image or the page (gs_imgcache.c) */
        TexRepUse ru;
        int ru_u[4] = { 0 }, ru_v[4] = { 0 }, rep = 0;
        if (tex) {
            for (int v = 0; v < n; v++) {
                const uint32_t uv = g ? cmd[3 * v + 2] : cmd[2 * v + 2];
                ru_u[v] = (int)(uv & 0xFF); ru_v[v] = (int)((uv >> 8) & 0xFF);
            }
            s_bind_n = n; s_bind_persp = persp;
            for (int v = 0; v < n; v++) { s_bind_x[v] = (float)vx[v]; s_bind_y[v] = (float)vy[v]; s_bind_z[v] = (float)np->vz[v]; }
            rep = tex_bind(rs, &p, ru_u, ru_v, n, &ru);
            if (rep) for (int v = 0; v < n; v++) ru_u[v] = (ru_u[v] - ru.u0) * ru.scale, ru_v[v] = (ru_v[v] - ru.v0) * ru.scale;
        }
        /* Resolve the actual texture before choosing VU1. Replacement images
         * use different UV scales. Keep framebuffers and decals on the EE. */
        const int stream = g_native_vu_models && tex && persp && !quad &&
                           !fade && !p.semi && !np->band && zmode == 1;
        if ((g_gs_vu1 || stream) && !rep && s_fb_t < 0 && !s_map.z24) {   /* (the VU1 triangle program takes 16-bit depths) */
#ifdef AC3_NATIVE_PS2
            ++hw_stats.model_vu;
#endif
            /* VU1: the vertices as the PS1's words, the program does the
             * rest; a quad is two triangles of the strip 0-1-2, 1-2-3 */
            const uint64_t prim = prim_bits(3, &p) & ~(1ull << 8);          /* triangles, ST and Q */
            const float zmul = zmode ? -1.0f : 0.0f, zadd = zmode ? 65535.0f : 0.0f;
            if (!gsb_vu_same(prim, zmul)) gsb_vu_open(prim, zmul, zadd);
            uint32_t vc[4], vxy[4], vuv[4], vd[4], vzin[4], va[4], vf[4];
            for (int v = 0; v < n; v++) {
                vc[v] = p.raw ? 0x808080u : (g ? cmd[stride * v] : cmd[0]);
                va[v] = fade == FADE_VERTEX ? (tex ? (uint32_t)(av[v] > 255 ? 255 : av[v]) : (uint32_t)av[v] >> 1)
                                            : (tex ? 0x80u : 0u);
                vuv[v] = tex ? (g ? cmd[3 * v + 2] : cmd[2 * v + 2]) : 0;
                vxy[v] = ((uint32_t)vx[v] & 0xFFFF) | (uint32_t)vy[v] << 16;
                vf[v] = (np->fvalid >> v) & 1 ? np->frac[v] : 0;
                /* (VU1: Z = 65535 - vzin) */
                vzin[v] = zmode ? 65535u - (np->band == 2 ? zval_far4(np->vz[v]) : zval_sz((float)np->vz[v])) : 0;
                vd[v] = persp ? np->vz[v] : 1;
            }
            for (int t = 0; t < n - 2; t++) {
                const int i = gsb_vu_tri();
                for (int k = 0; k < 3; k++) {
                    const int v = t + k;
                    gsb_vu_vertex(i + k, vc[v], vxy[v], vuv[v], vd[v], vzin[v], va[v], vf[v]);
                }
            }
            continue;
        }
        qword *qw = ad_reserve(1 + n * (tex ? 3 : 2));
        const uint64_t prim = prim_bits(quad ? 4 : 3, &p);
        AD_PUT(qw, GS_REG_PRIM, persp ? prim & ~(1ull << 8) : prim);   /* FST off: ST and Q */
        const float inv_w = rep ? 1.0f / (float)(1 << ru.tw_log) : 1.0f / 256.0f;   /* (the cached 256x256 page) */
        const float inv_h = rep ? 1.0f / (float)(1 << ru.th_log) : 1.0f / 256.0f;
        const int base_u = 0, base_v = 0;
        for (int v = 0; v < n; v++) {
            /* vertex alpha: textured, As = texel alpha (40h) x A / 128, so A
             * up to FFh gives 1; untextured, As = A / 128 */
            const uint32_t a = fade == FADE_VERTEX ? (tex ? (uint32_t)(av[v] > 255 ? 255 : av[v]) : (uint32_t)av[v] >> 1)
                                                   : (tex ? 0x80u : 0u);
            const uint32_t c = g ? cmd[stride * v] : cmd[0];
            uint32_t r = c & 0xFF, gg = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
            if (p.raw) r = gg = b = 0x80;
            dp_tint(&r, &gg, &b, mode == 1 ? DP_WORLD : DP_ENTRY, tex);
            if (persp) {
                const uint32_t uv = g ? cmd[3 * v + 2] : cmd[2 * v + 2];
                const float q = 1.0f / (float)np->vz[v];
                const float sx = (float)(base_u + (rep ? ru_u[v] : (int)(uv & 0xFF))) * inv_w * q;
                const float ty = (float)(base_v + (rep ? ru_v[v] : (int)((uv >> 8) & 0xFF))) * inv_h * q;
                AD_PUT(qw, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, fbits(q)));
                AD_PUT(qw, GS_REG_ST, GS_SET_ST(fbits(sx), fbits(ty)));
            } else {
                AD_PUT(qw, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, 0));
                if (tex) {
                    const uint32_t uv = g ? cmd[3 * v + 2] : cmd[2 * v + 2];
                    if (rep) AD_PUT(qw, GS_REG_UV, GS_SET_UV(ru_u[v] << 4, ru_v[v] << 4));
                    else AD_PUT(qw, GS_REG_UV, GS_SET_UV((base_u + (int)(uv & 0xFF)) << 4, (base_v + (int)((uv >> 8) & 0xFF)) << 4));
                }
            }
            int fx = 0, fy = 0;
            if ((np->fvalid >> v) & 1) { fx = np->frac[v] & 15; fy = np->frac[v] >> 4; }
            const int x16 = txx(((vx[v] + 1024) << 4) + fx), y16 = txy(((vy[v] + 1024) << 4) + fy);
            /* far terrain overlaps the game's tiles near the cut with its own
             * projection of the same ground: it stays a little behind them */
            const uint32_t zv = zmode ? (np->band == 2 ? zval_far4(np->vz[v]) : zval_sz((float)np->vz[v])) : 0;
            AD_PUT(qw, GS_REG_XYZ2, GS_SET_XYZ(x16, y16, zv));
        }
    }
    if (have_state) {                               /* for the next list */
        s_nlast.valid = 1; s_nlast.epoch = s_state_epoch; s_nlast.hr = s_hr_draw;
        s_nlast.key0 = key0; s_nlast.key1 = key1; s_nlast.key2 = key2; s_nlast.fade = fade_prev; s_nlast.p = p;
        s_nlast.clip[0] = rs->clip_x0; s_nlast.clip[1] = rs->clip_y0; s_nlast.clip[2] = rs->clip_x1; s_nlast.clip[3] = rs->clip_y1;
        s_nlast.mask_set = rs->mask_set; s_nlast.mask_check = rs->mask_check;
        s_nlast.tw[0] = rs->tw_mask_x; s_nlast.tw[1] = rs->tw_mask_y; s_nlast.tw[2] = rs->tw_off_x; s_nlast.tw[3] = rs->tw_off_y;
        s_nlast.semi_mode = rs->semi_mode; s_nlast.dither = s_dither;
    }
}
