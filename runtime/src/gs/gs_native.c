/*
 * gs/gs_native.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Native polygons: batches per ordering-table entry with incremental state.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* Palette switch for a 4/8-bit textured polygon whose state differs from
 * the one just set only in its CLUT: the CLUT's mirror area brought up to
 * date, flushed if drawn, TEXCLUT moved and TEX0 written again (CLD=1 loads
 * the palette on every TEX0 write). Everything else stays. */
static void clut_switch(RasterState *rs, PrimState *p, uint32_t uv0)
{
    ZONE(Z_G_CLUT);
    rs->clut_x = (int)((uv0 >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv0 >> 22) & 0x1FF);
    p->clutx = rs->clut_x; p->cluty = rs->clut_y;
#ifdef AC3_GS_HIRES
    hires_sync_mirror(p->clutx, p->cluty, p->depth == 1 ? 256 : 16, 1);
#endif
    need_texflush_for(p->clutx, p->cluty, p->depth == 0 ? 16 : 256, 1);
    set_reg(GS_REG_TEXCLUT, GS_SET_TEXCLUT(16, p->clutx >> 4, p->cluty), &s_texclut);
    s_cmemo.x = p->clutx; s_cmemo.y = p->cluty; s_cmemo.depth = p->depth;
    s_cmemo.lo = s_cmemo.hi = 0;
    const int w = p->depth == 0 ? 16 : 256;
    for (int tx = p->clutx >> 6; tx <= ((p->clutx + w - 1) >> 6) && tx < 16; tx++) {
        const int t = ((p->cluty >> 6) & 7) * 16 + tx;
        if (t < 64) s_cmemo.lo |= 1u << t; else s_cmemo.hi |= 1u << (t - 64);
    }
    s_cmemo.valid = 1;
    const uint64_t tex0 = s_tex0;
    s_tex0 = ~0ull;
    set_reg(GS_REG_TEX0_1, tex0, &s_tex0);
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

void gsb_native_polys(RasterState *rs, const NativePoly *pool, uint16_t head, uint8_t *done)
{
    ZONE(Z_G_NATIVE);
    /* grouped by texture page and kind (order inside one ordering-table entry
     * is free): fewer full state changes */
    static const NativePoly *list[512];
    int count = 0;
    for (uint16_t i = head; i && count < 512; i = pool[i - 1].next)
        if (!done[i - 1]) list[count++] = &pool[i - 1];
    if (count > 2 && count <= 48) {      /* (the far list arrives grouped already) */
        uint32_t key[48];
        for (int k = 0; k < count; k++) key[k] = native_key(list[k]);
        for (int a = 0; a < count; ) {
            const uint32_t ka = key[a];
            int end = a + 1;
            for (int b = a + 1; b < count; b++)
                if (key[b] == ka) {
                    const NativePoly *t = list[b];
                    for (int c = b; c > end; c--) { list[c] = list[c - 1]; key[c] = key[c - 1]; }
                    list[end] = t; key[end] = ka;
                    end++;
                }
            a = end;
        }
    }
    native_draw_list(rs, pool, list, count, 0, done);
}

/* With the Z buffer on: every opaque, unfaded native polygon of the frame at
 * once, at the start of the 3D world, sorted by texture page and kind (the Z
 * test keeps them correct whatever the order). The rest stays with its
 * ordering-table entry. */
void gsb_native_world(RasterState *rs, const NativePoly *pool, int count, uint8_t *done)
{
    ZONE(Z_G_NATIVE);
    static const NativePoly *list[16384];
    static uint32_t keys[64];
    static uint16_t nkey[64], first[64], next[16384];
    int nkeys = 0;
    if (count > 16384) count = 16384;
    for (int i = count - 1; i >= 0; i--) {          /* buckets by key (reverse: kept in pool order) */
        const uint32_t k = native_key(&pool[i]);
        int b = 0;
        while (b < nkeys && keys[b] != k) b++;
        if (b == nkeys) {
            if (nkeys == 64) b = 63;
            else { keys[nkeys] = k; first[nkeys] = 0xFFFF; nkey[nkeys] = 0; nkeys++; }
        }
        next[i] = first[b];
        first[b] = (uint16_t)i;
        nkey[b]++;
    }
    int n = 0;
    for (int b = 0; b < nkeys; b++)
        for (uint16_t i = first[b]; i != 0xFFFF; i = next[i]) list[n++] = &pool[i];
    native_draw_list(rs, pool, list, n, 1, done);
}

static void native_draw_list_body(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done);
static void native_draw_list(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done)
{
    gsb_set_filter(1);
    native_draw_list_body(rs, pool, list, count, mode, done);
    gsb_set_filter(0);
}

static void native_draw_list_body(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done)
{
    uint32_t key0 = 0, key1 = 0, key2 = 0;
    int have_state = 0, fade_prev = -2;
    PrimState p;
    s_sq = 0;
    for (int li = 0; li < count; li++) {
        const NativePoly *np = list[li];
        const uint32_t *cmd = np->w;
        const uint32_t op = cmd[0] >> 24;
        const int g = (op & 0x10) != 0, tex = (op & 0x04) != 0, quad = (op & 0x08) != 0;
        const int n = quad ? 4 : 3;
        int vx[4], vy[4];
        int minx = 1 << 20, maxx = -(1 << 20), miny = 1 << 20, maxy = -(1 << 20);
        /* vertex words: flat textured: c xy uv xy uv ...; Gouraud: c xy uv c xy uv ... */
        for (int v = 0; v < n; v++) {
            const uint32_t xy = g ? cmd[3 * v + 1] : cmd[2 * v + 1];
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
        done[np - pool] = 1;
        const uint32_t uv0 = tex ? cmd[2] : 0, uv1 = tex ? (g ? cmd[5] : cmd[4]) : 0;
        /* only what changed: a texture page or blending kind needs the full
         * state; palette, shading and fade have their own cheap switches */
        const int page_change = !have_state || tex != (int)p.textured || (op & 0x03) != (key0 & 0x03) ||
                                (uv1 >> 16) != key2 || (!tex && op != key0);
        if (page_change) {
            key0 = op; key1 = uv0 >> 16; key2 = uv1 >> 16; fade_prev = fade;
            if (tex) {
                rs->clut_x = (int)((uv0 >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv0 >> 22) & 0x1FF);
                gpu_set_texpage(rs, (uv1 >> 16) & 0xFFFF);
            }
            PrimState q = { tex, tex && (op & 0x01), (op & 0x02) != 0, g, 0, 0, 0, 0, 0, 0, 0 };
            if (tex) { q.tpx = rs->tp_x; q.tpy = rs->tp_y; q.depth = rs->tp_depth; q.clutx = rs->clut_x; q.cluty = rs->clut_y; }
            q.dither_ok = s_dither && (g || (tex && !q.raw));
            if (!q.semi) q.fade = fade;
            apply_state(rs, &q, 0);
            if (q.fade == FADE_VERTEX)               /* Cs * As + Cd * (1 - As), As from the vertices */
                set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
            if (!have_state) mark_drawn(rs);
            p = q;
            have_state = 1;
        } else {
            if (g != p.gouraud) {                   /* Gouraud or flat: dithering only */
                p.gouraud = g;
                p.dither_ok = s_dither && (g || (tex && !p.raw));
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
                if (fade == FADE_VERTEX) {
                    set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
                    set_flag(GS_REG_PABE, 0, &s_pabe);
                } else if (fade) {
                    set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 2, 1, fade), &s_alpha);
                    set_flag(GS_REG_PABE, 0, &s_pabe);
                } else {
                    set_flag(GS_REG_PABE, tex ? 1 : 0, &s_pabe);
                }
            }
        }
#ifdef AC3_TEST_SCRIPT
        {
            static unsigned total, exact;
            total++; exact += np->fvalid;
            if (total % 100000 == 0) rt_log("subpx: native polygons %u, exact %u\n", total, exact);
        }
#endif
#ifdef AC3_GS_HIRES
        const int zmode = s_world_z ? (p.semi ? 2 : 1) : 0;
        z_apply(zmode);
#endif
        qword *qw = ad_reserve(1 + n * (tex ? 3 : 2));
#ifdef AC3_GS_HIRES
        const int twin = s_hr_draw >= 0;
        if (twin) s_hr[s_hr_draw].stale = 1;
#else
        const int twin = 0;
#endif
        /* perspective-correct texturing (TEXTURES setting): S, T and Q = 1/depth
         * per vertex instead of the PS1's affine UV, when the depths are known */
        int persp = tex && g_gs_perspective;
        for (int v = 0; persp && v < n; v++)
            persp = np->vz[v] > 0;
        const uint64_t prim = prim_bits(quad ? 4 : 3, &p) | (twin ? 1ull << 9 : 0);
        AD_PUT(qw, GS_REG_PRIM, persp ? prim & ~(1ull << 8) : prim);   /* FST off: ST and Q */
        const float inv_w = p.depth >= 2 ? 1.0f / 1024.0f : 1.0f / 256.0f;
        const float inv_h = p.depth >= 2 ? 1.0f / 512.0f : 1.0f / 256.0f;
        const int base_u = (tex && p.depth >= 2) ? p.tpx : 0, base_v = (tex && p.depth >= 2) ? p.tpy : 0;
        for (int v = 0; v < n; v++) {
            /* vertex alpha: textured, As = texel alpha (40h) x A / 128, so A
             * up to FFh gives 1; untextured, As = A / 128 */
            const uint32_t a = fade == FADE_VERTEX ? (tex ? (uint32_t)(av[v] > 255 ? 255 : av[v]) : (uint32_t)av[v] >> 1)
                                                   : (tex ? 0x80u : 0u);
            const uint32_t c = g ? cmd[3 * v] : cmd[0];
            uint32_t r = c & 0xFF, gg = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
            if (p.raw) r = gg = b = 0x80;
            if (persp) {
                const uint32_t uv = g ? cmd[3 * v + 2] : cmd[2 * v + 2];
                const float q = 1.0f / (float)np->vz[v];
                const float sx = (float)(base_u + (int)(uv & 0xFF)) * inv_w * q;
                const float ty = (float)(base_v + (int)((uv >> 8) & 0xFF)) * inv_h * q;
                AD_PUT(qw, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, fbits(q)));
                AD_PUT(qw, GS_REG_ST, GS_SET_ST(fbits(sx), fbits(ty)));
            } else {
                AD_PUT(qw, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, 0));
                if (tex) {
                    const uint32_t uv = g ? cmd[3 * v + 2] : cmd[2 * v + 2];
                    AD_PUT(qw, GS_REG_UV, GS_SET_UV((base_u + (int)(uv & 0xFF)) << 4, (base_v + (int)((uv >> 8) & 0xFF)) << 4));
                }
            }
            int fx = 0, fy = 0;
            if (np->fvalid) { fx = np->frac[v] & 15; fy = np->frac[v] >> 4; }
            int x16 = ((vx[v] + 1024) << 4) + fx, y16 = ((vy[v] + 1024) << 4) + fy;
            if (twin) { x16 = (2 * x16 - (1024 << 4)) & 0xFFFF; y16 = (2 * y16 - (1024 << 4)) & 0xFFFF; }
#ifdef AC3_GS_HIRES
            /* far terrain overlaps the game's tiles near the cut with its own
             * projection of the same ground: it stays a little behind them */
            const uint32_t zv = zmode ? zval(np->band == 2 ? np->vz[v] + 256 : np->vz[v] >> 2) : 0;
#else
            const uint32_t zv = 0;
#endif
            AD_PUT(qw, GS_REG_XYZ2, GS_SET_XYZ(x16, y16, zv));
        }
    }
}

