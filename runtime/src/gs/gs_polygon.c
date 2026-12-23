/*
 * gs/gs_polygon.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * PS1 polygons from GPU commands (sub-pixel notes, fades, squeeze).
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* ---- primitives ---- */
static int s_dither;
int g_gs_dither = 1;   /* DITHER setting: 0 never dithers, whatever the game asks */
void gsb_set_dither(int on) { s_dither = on && g_gs_dither; }
/* 1080i is 16-bit on a larger screen: shading and blending are dithered
 * whatever the game or the DITHER setting asks (raw texels and flat 2D
 * stay exact) */
static inline int dither_now(void) { return s_dither || g_gs_output == 3; }

int display_subpixel_scope(void);
int gte_poly_notes_given(int notes, const uint8_t *frac, const uint16_t *own, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z);
/* Corner depths found by screen position (a polygon whose producer gave
 * none) belong to whatever was projected there last. One far from what the
 * polygon's own entry stands for (a slot is a depth of eight) is another
 * object's: then none counts and the entry's depth is used, as for any
 * polygon without. Wide enough for a surface running away from the eye. */
extern int g_own_depth;
__attribute__((weak)) int g_own_depth = 1;
uint32_t g_notes_refused;
static inline int notes_plausible(const int *z, int n, int entry)
{
    if (entry < 0) return 1;
    const int lo = entry * 8 / 3 - 512, hi = entry * 24 + 1024;
    for (int i = 0; i < n; i++) if (z[i] < lo || z[i] > hi) return 0;
    return 1;
}
/* a polygon record (ac3/gs_rec.h): the one emission for parsed packets and
 * records alike */
void gsb_poly(RasterState *rs, const GsPoly *pr)
{
    ZONE(Z_G_POLY);
    uint32_t op = pr->op;
    int quad = (op & 0x08) != 0, tex = (op & 0x04) != 0, g = (op & 0x10) != 0;
    int n = quad ? 4 : 3;
    PrimState p = { tex, tex && (op & 0x01), (op & 0x02) != 0, g, 0, 0, 0, 0, 0, 0 };
    int vx[4], vy[4], vu[4] = { 0 }, vv[4] = { 0 }, fx[4] = { 0 }, fy[4] = { 0 };
    uint32_t col[4], xys[4];
    int found, depth_given, tz = -1, vz[4] = { -1, -1, -1, -1 };
#ifdef AC3_TEST_SCRIPT
    int sp_hits = 0, sp_exact = 0;
#endif
    { ZONE(Z_G_LOOK);
    for (int i = 0; i < n; i++) {
        col[i] = pr->rgb[g ? i : 0] | (i == 0 ? (uint32_t)op << 24 : 0);
        uint32_t xy = pr->xy[i];
        xys[i] = xy;
        vx[i] = sx11(xy) + rs->off_x; vy[i] = sx11(xy >> 16) + rs->off_y;
        if (tex) {
            vu[i] = pr->uv[i] & 0xFF; vv[i] = pr->uv[i] >> 8;
            if (i == 0) { rs->clut_x = (int)(pr->clut & 0x3F) * 16; rs->clut_y = (int)((pr->clut >> 6) & 0x1FF); }
            if (i == 1) gpu_set_texpage(rs, pr->tpage);
        }
    }
    found = pr->notes ? gte_poly_notes_given(pr->notes, pr->frac, pr->z, xys, n, fx, fy, &tz, vz)
                                  : gte_poly_notes(g_gpu_cmd_addr, xys, n, fx, fy, &tz, vz);
    depth_given = (pr->notes & NOTE_DEPTH) || (found & 0x400);
    {   /* (gpu_hooks.c: none in the HUD, by packet only outside the 3D world) */
        const int scope = display_subpixel_scope();
        /* outside the 3D world: by packet, or every corner found by its
         * position (the cutscenes' cloud and sky backdrops: they stepped a
         * whole pixel at a time); one corner alone is a 2D panel that
         * happens to sit on a projected vertex */
        /* (below, anywhere: a half-transparent quad (the sun's flare,
         * glows) with only some corners found was bent out of shape by a
         * fraction of a pixel, differently every frame: whole pixels, as on
         * the PS1; meshes are opaque and keep theirs, their shared corners
         * must meet) */
        const int partial = !(found & 0x100) && (found & 0xF) != n;

        if (scope == 0 || (scope == 1 && partial)) {
            for (int i = 0; i < n; i++) fx[i] = fy[i] = 0;
            found &= 0x200;
        }
    }
    if (n == 4 && !g && (found & 0x20F) == 3) {
        /* a quad whose fourth corner the game completed as a parallelogram
         * (corner = a + b - c of the three projected ones): its exact position
         * is the same sum of exact ones, so its offset from the integer
         * corner is fa + fb - fc (may leave 0..15: GS coordinates take it).
         * Flat quads off the terrain only (sprites, billboards): in a mesh
         * (the briefing's 3D map, the subdivided ground) neighbours complete
         * a shared corner from different triples, and their edges no longer
         * met: black cracks, different every frame. */
        static const int other[4][3] = { { 1, 2, 3 }, { 0, 3, 2 }, { 0, 3, 1 }, { 1, 2, 0 } };   /* m = a + b - c */
        const int m = (found & 0x10) == 0 ? 0 : (found & 0x20) == 0 ? 1 : (found & 0x40) == 0 ? 2 : 3;
        const int a = other[m][0], b = other[m][1], c = other[m][2];
        if (vx[m] == vx[a] + vx[b] - vx[c] && vy[m] == vy[a] + vy[b] - vy[c]) {
            fx[m] = fx[a] + fx[b] - fx[c];
            fy[m] = fy[a] + fy[b] - fy[c];
            found = (found & ~0xFF) | 4 | 0xF0;
        }
    }
    if (!(found & 0x100) && (found & 0xF) && (found & 0xF) != n && p.semi) {   /* (see above: partial, half-transparent) */
        for (int i = 0; i < n; i++) fx[i] = fy[i] = 0;
        found &= 0x200;
    }
#ifdef AC3_DEBUG
    {   /* the draw trace: what this polygon is, whatever it came from (packets, records) */
        char t[200]; int m = snprintf(t, sizeof t, "poly %02X", (unsigned)op);
        for (int i = 0; i < n && m < (int)sizeof t - 40; i++)
            m += snprintf(t + m, sizeof t - (size_t)m, " %08X %06X %04X %X%X", (unsigned)xys[i], (unsigned)(col[i] & 0xFFFFFF), (unsigned)(tex ? pr->uv[i] : 0), fx[i] & 15, fy[i] & 15);
        DBG_TRACE("%s", t);
    }
#endif
#ifdef AC3_TEST_SCRIPT
    sp_hits = found & 0xF;
    sp_exact = found & 0x100 ? n : 0;
#endif
    }
#ifdef AC3_TEST_SCRIPT
    {   /* sub-pixel coverage: polygons with all, some or none of their vertices found */
        static unsigned all, some, none, exact, polys;
        if (sp_hits == n) all++; else if (sp_hits) some++; else none++;
#ifdef AC3_PROF_NATIVE
        {   /* by the pass whose packets this command is in */
            extern u32 g_zone_packet_range[][2], g_zone_subpx[][3];
            for (int z = 0; z < Z_COUNT; z++)
                if (g_gpu_cmd_addr >= g_zone_packet_range[z][0] && g_gpu_cmd_addr < g_zone_packet_range[z][1]) {
                    g_zone_subpx[z][sp_hits == n ? 0 : sp_hits ? 1 : 2]++;
                    {   static unsigned logged;
                        if (sp_hits && sp_hits < n && logged < 40 && g_zone_packet_range[z][1] - g_zone_packet_range[z][0] > 0) {
                            logged++;
                            rt_log("subpx partial: zone %d op %02X hits %d/%d xy %08X %08X %08X\n", z, (unsigned)op, sp_hits, n,
                                   (unsigned)xys[0], (unsigned)xys[1], (unsigned)xys[2]);
                        }
                    }
                    break;
                }
        }
#endif
        if (sp_exact == n) exact++;
        if (++polys % 200000 == 0) rt_log("subpx: polygons all %u (by packet %u), some %u, none %u\n", all, exact, some, none);
    }
#endif
    /* the PS1 drops polygons wider than 1023 or taller than 511 */
    int minx = vx[0], maxx = vx[0], miny = vy[0], maxy = vy[0];
    for (int i = 1; i < n; i++) {
        if (vx[i] < minx) minx = vx[i];
        if (vx[i] > maxx) maxx = vx[i];
        if (vy[i] < miny) miny = vy[i];
        if (vy[i] > maxy) maxy = vy[i];
    }
    if (maxx - minx > 1023 || maxy - miny > 511) return;
    if (maxx < rs->clip_x0 || minx > rs->clip_x1 + 1 || maxy < rs->clip_y0 || miny > rs->clip_y1 + 1) return;
    if (tex) { p.tpx = rs->tp_x; p.tpy = rs->tp_y; p.depth = rs->tp_depth; p.clutx = rs->clut_x; p.cluty = rs->clut_y; }
    p.dither_ok = dither_now() && (g || (tex && !p.raw));
    if (!p.semi) {
        if (s_fade) p.fade = s_fade;
        else if (s_tfade_end && tz >= 0) {
            int f = terrain_fade_z(tz);
            if (f < 0) return;
            p.fade = f;
        }
    }
    squeeze_begin(rs);
    /* a polygon over the whole width (a screen effect: the Electrosphere's
     * darkening and colour layers; full-width bars) is not squeezed: it
     * covered only the 4:3 middle of a 16:9 picture */
    if (s_sq && !s_sq_part && minx <= rs->clip_x0 && maxx > rs->clip_x1) s_sq = 0;
    if (s_sq && fbtex_of(&p) >= 0) s_sq = 0;          /* (the screen as a texture: an effect over all of it) */
    if (!state_again(rs, &p, 0)) {
        apply_state(rs, &p, 0);
        if (s_hr_draw < 0) return;         /* outside every target */
        { ZONE(Z_G_MARK); mark_drawn(rs); }
        state_note(rs, &p, 0);
    }
    ZONE(Z_G_EMIT);
    int zmode = 0;
    if (s_world_z) {                       /* the 3D world with every vertex's depth known */
        zmode = p.semi ? 2 : 1;
        for (int i = 0; i < n; i++) if (vz[i] < 0) zmode = 0;
        if (zmode && g_own_depth && !depth_given && !notes_plausible(vz, n, s_entry)) {
            ++g_notes_refused;
            zmode = 0;
            for (int i = 0; i < n; i++) vz[i] = -1;
        }
    }
    int zentry = 0;                        /* no depths: its entry's (entry_zval) */
    if (!zmode && (zmode = entry_zmode()) != 0) zentry = 1;
    z_apply(zmode);
    /* perspective-correct texturing (TEXTURES setting) when every vertex's
     * depth came with the packet's notes: models, effects in the world */
    int persp = tex && g_gs_perspective;
    for (int i = 0; persp && i < n; i++)
        persp = vz[i] > 0;
    if (s_fb_t >= 0) persp = 0;                        /* (UVs in the target's pixels) */
    /* A flat quad whose texture runs backwards (a mirrored image: the
     * radar map is one quarter drawn four ways): the PS1 never samples the
     * texel at the right or bottom edge's U or V (that edge is not drawn),
     * and its last pixel samples a whole step in. Drawn at 2x the last
     * target pixel came within half a step and sampled that edge texel:
     * the next quarter's edge, a dark line along the radar's right and
     * bottom. The edge's U (V) moves one texel in. */
    if (quad && tex && !persp && s_fb_t < 0 && (s_sfx > (1 << 16) || s_sfy > (1 << 16))) {
        int ux = 1, vy_ = 1;                          /* U a function of X only, V of Y only */
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                if (vx[i] == vx[j] && vu[i] != vu[j]) ux = 0;
                if (vy[i] == vy[j] && vv[i] != vv[j]) vy_ = 0;
            }
        if (ux && vy_ && maxx > minx && maxy > miny) {
            int ul = -1, ur = -1, vt = -1, vb = -1;
            for (int i = 0; i < n; i++) {
                if (vx[i] == minx) ul = vu[i]; else if (vx[i] == maxx) ur = vu[i];
                if (vy[i] == miny) vt = vv[i]; else if (vy[i] == maxy) vb = vv[i];
            }
            for (int i = 0; i < n; i++) {
                if (vx[i] == maxx && ur >= 0 && ur < ul) vu[i]++;
                if (vy[i] == maxy && vb >= 0 && vb < vt) vv[i]++;
            }
        }
    }
    /* the texture: a replacement, an image or the page (gs_imgcache.c) */
    TexRepUse ru;
    int iu[4], iv[4];
    for (int i = 0; tex && i < n; i++) iu[i] = vu[i], iv[i] = vv[i];
    if (tex) {
        s_bind_n = n; s_bind_persp = persp;
        for (int i = 0; i < n; i++) { s_bind_x[i] = (float)vx[i]; s_bind_y[i] = (float)vy[i]; s_bind_z[i] = (float)vz[i]; }
    }
    const int rep = tex && tex_bind(rs, &p, iu, iv, n, &ru);
    if (rep) for (int i = 0; i < n; i++) vu[i] = (vu[i] - ru.u0) * ru.scale, vv[i] = (vv[i] - ru.v0) * ru.scale;
    qword *q = ad_reserve(1 + n * (tex ? 3 : 2));
    const uint64_t prim = prim_bits(quad ? 4 : 3, &p);
    AD_PUT(q, GS_REG_PRIM, persp ? prim & ~(1ull << 8) : prim);   /* quad = strip 0-1-2, 1-2-3 */
    const int base_u = 0, base_v = 0;                  /* (UVs are within the cached 256x256 page) */
    const float inv_w = rep ? 1.0f / (float)(1 << ru.tw_log) : 1.0f / 256.0f, inv_h = rep ? 1.0f / (float)(1 << ru.th_log) : 1.0f / 256.0f;
    uint32_t a = (tex ? 0x80u : 0u);
    for (int i = 0; i < n; i++) {
        uint32_t c = g ? col[i] : col[0];
        uint32_t r = c & 0xFF, gg = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
        if (p.raw) r = gg = b = 0x80;
        dp_tint(&r, &gg, &b, DP_GPU, tex);
        if (persp) {
            const float qf = 1.0f / (float)vz[i];
            AD_PUT(q, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, fbits(qf)));
            AD_PUT(q, GS_REG_ST, GS_SET_ST(fbits((float)(base_u + vu[i]) * inv_w * qf), fbits((float)(base_v + vv[i]) * inv_h * qf)));
        } else {
            AD_PUT(q, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, 0));
            if (tex && s_fb_t >= 0) AD_PUT(q, GS_REG_UV, GS_SET_UV(fb_u(vu[i] << 4), fb_v(vv[i] << 4)));
            else if (tex) AD_PUT(q, GS_REG_UV, GS_SET_UV((base_u + vu[i]) << 4, (base_v + vv[i]) << 4));
        }
        const int x16 = txx(sqx(((vx[i] + 1024) << 4) + fx[i])), y16 = txy(((vy[i] + 1024) << 4) + fy[i]);
        const uint32_t zv = zentry ? entry_zval() : zmode ? zval_sz((float)vz[i]) : 0;
        AD_PUT(q, GS_REG_XYZ2, GS_SET_XYZ(x16, y16, zv));
    }
}

/* A quad of the world its producer projected (GsWorldQuad): flecks, clouds,
 * a hundred a picture that share one page and palette. Drawn as gsb_poly
 * draws the same quad, without asking again what the record says. */
static struct { uint32_t epoch, key; uint8_t op, valid; RasterState rs; } s_wq;
uint32_t g_world_quads, g_world_quad_setups;
void gsb_world_quad(RasterState *env, const GsWorldQuad *q)
{
    extern int g_gs_perspective;
    if (s_img_slots || s_rep_slots || s_fade) {   /* (an image, a replacement or a fade a quad) */
        GsPoly general;
        RasterState rs = *env;
        gs_world_quad_poly(q, &general);
        gsb_poly(&rs, &general);
        return;
    }
    ZONE(Z_G_POLY);
    ++g_world_quads;
    int x[4], y[4];
    for (int i = 0; i < 4; i++) { x[i] = q->x[i] + (env->off_x << 4); y[i] = q->y[i] + (env->off_y << 4); }
    int minx = x[0], maxx = x[0], miny = y[0], maxy = y[0];
    for (int i = 1; i < 4; i++) {
        if (x[i] < minx) minx = x[i]; else if (x[i] > maxx) maxx = x[i];
        if (y[i] < miny) miny = y[i]; else if (y[i] > maxy) maxy = y[i];
    }
    if ((maxx >> 4) - (minx >> 4) > 1023 || (maxy >> 4) - (miny >> 4) > 511) return;
    if (maxx >> 4 < env->clip_x0 || minx >> 4 > env->clip_x1 + 1 || maxy >> 4 < env->clip_y0 || miny >> 4 > env->clip_y1 + 1) return;
    const uint32_t key = (uint32_t)q->tpage | (uint32_t)q->clut << 16;
    if (!s_wq.valid || s_wq.epoch != s_state_epoch || s_wq.key != key || s_wq.op != q->op || s_mirrored || s_in_native ||
        words_differ(&s_wq.rs, env, sizeof *env)) {
        ++g_world_quad_setups;
        RasterState rs = *env;
        rs.clut_x = (int)(q->clut & 0x3F) * 16; rs.clut_y = (int)((q->clut >> 6) & 0x1FF);
        gpu_set_texpage(&rs, q->tpage);
        PrimState p = { 1, q->op & 1, (q->op & 2) != 0, 0, 0, rs.tp_x, rs.tp_y, rs.tp_depth, rs.clut_x, rs.clut_y, 0 };
        p.dither_ok = dither_now() && !p.raw;
        s_sq = 0;                                  /* (the HUD's squeeze: the world has none) */
        s_wq.valid = 0;
        if (!state_again(&rs, &p, 0)) {
            apply_state(&rs, &p, 0);
            if (s_hr_draw < 0) return;
            mark_drawn(&rs);
            state_note(&rs, &p, 0);
        }
        if (s_fb_t >= 0 || s_page_lazy) {
            GsPoly general;
            gs_world_quad_poly(q, &general);
            gsb_poly(&rs, &general);
            return;
        }
        s_wq.valid = 1; s_wq.epoch = s_state_epoch; s_wq.key = key; s_wq.op = q->op; s_wq.rs = *env;
    }
    const int semi = (q->op & 2) != 0, zentry = !s_world_z, zmode = zentry ? entry_zmode() : semi ? 2 : 1;
    z_apply(zmode);
    const int persp = g_gs_perspective && q->z[0] && q->z[1] && q->z[2] && q->z[3];
    uint32_t r = q->rgb & 0xFF, g = (q->rgb >> 8) & 0xFF, b = (q->rgb >> 16) & 0xFF;
    if (q->op & 1) r = g = b = 0x80;
    dp_tint(&r, &g, &b, DP_GPU, 1);
    qword *d = ad_reserve(13);
    AD_PUT(d, GS_REG_PRIM, GS_SET_PRIM(4, 0, 1, 0, semi, 0, !persp, 1, 0));
    for (int i = 0; i < 4; i++) {
        const int u = q->uv[i] & 0xFF, v = q->uv[i] >> 8;
        if (persp) {
            const float qf = 1.0f / (float)q->z[i], uvs = qf * (1.0f / 256.0f);
            AD_PUT(d, GS_REG_RGBAQ, GS_SET_RGBAQ(r, g, b, 0x80, fbits(qf)));
            AD_PUT(d, GS_REG_ST, GS_SET_ST(fbits((float)u * uvs), fbits((float)v * uvs)));
        } else {
            AD_PUT(d, GS_REG_RGBAQ, GS_SET_RGBAQ(r, g, b, 0x80, 0));
            AD_PUT(d, GS_REG_UV, GS_SET_UV(u << 4, v << 4));
        }
        const uint32_t zv = zentry ? (zmode ? entry_zval() : 0) : zval_sz((float)q->z[i]);
        AD_PUT(d, GS_REG_XYZ2, GS_SET_XYZ(txx(x[i] + (1024 << 4)), txy(y[i] + (1024 << 4)), zv));
    }
}
