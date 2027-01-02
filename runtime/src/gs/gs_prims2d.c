/*
 * gs/gs_prims2d.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Sprites/rectangles, lines, fills and VRAM copies.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* a rectangle record (ac3/gs_rec.h) */
void gsb_rect_rec(RasterState *rs, const GsRect *t)
{
    ZONE(Z_G_RECT);
    uint32_t op = t->op;
    DBG_TRACE("rect %02X %08X %06X %04X %04X %ux%u", (unsigned)op, (unsigned)t->xy, (unsigned)(t->rgb & 0xFFFFFF), (unsigned)((op & 4) ? t->uv : 0), (unsigned)((op & 4) ? t->clut : 0), (unsigned)t->w, (unsigned)t->h);
    int tex = (op & 0x04) != 0, size = (op >> 3) & 3;
    uint32_t xy = t->xy;
    int x = sx11(xy) + rs->off_x, y = sx11(xy >> 16) + rs->off_y;
    int u = 0, v = 0;
    if (tex) {
        u = t->uv & 0xFF; v = t->uv >> 8;
        rs->clut_x = (int)(t->clut & 0x3F) * 16; rs->clut_y = (int)((t->clut >> 6) & 0x1FF);
    }
    int w, h;
    switch (size) {
    case 0: w = t->w; h = t->h; break;
    case 1: w = h = 1; break;
    case 2: w = h = 8; break;
    default: w = h = 16; break;
    }
    if (w <= 0 || h <= 0) return;
    if (x + w <= rs->clip_x0 || x > rs->clip_x1 || y + h <= rs->clip_y0 || y > rs->clip_y1) return;
    PrimState p = { tex, tex && (op & 0x01), (op & 0x02) != 0, 0, 0, rs->tp_x, rs->tp_y, rs->tp_depth, rs->clut_x, rs->clut_y };
    squeeze_begin(rs);
    if (s_sq && s_sq_part != 1 && w >= rs->clip_x1 - rs->clip_x0 + 1) s_sq = s_sq_part ? 0x10000 : 0;   /* (full-width bars stay) */
    if (s_sq && fbtex_of(&p) >= 0) s_sq = 0;          /* (the screen as a texture: an effect over all of it) */
    draw_begin();
    if (!state_again(rs, &p, 1)) {
        apply_state(rs, &p, 1);
        if (s_hr_draw < 0) return;                   /* outside every target */
        mark_drawn(rs);
        state_note(rs, &p, 1);
    }
    const int zm = entry_zmode();
    const uint32_t zv = !zm ? 0 : t->z ? zval_sz((float)t->z) : entry_zval();
    z_apply(zm);
    uint32_t c = t->rgb;
    uint32_t r = c & 0xFF, g = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
    if (p.raw) r = g = b = 0x80;
    /* the texture first (an image may be loaded: not between PRIM and the vertices) */
    int u0 = u, u1 = u + w, v0 = v, v1 = v + h;
    if (tex) {
        if (rs->flip_x) { u0 = u + 1; u1 = u + 1 - w; }
        if (rs->flip_y) { v0 = v + 1; v1 = v + 1 - h; }
        TexRepUse ru;
        const int bu[2] = { u0, u1 }, bv[2] = { v0, v1 };
        if (tex_bind(rs, &p, bu, bv, 2, &ru)) {
            u0 = (u0 - ru.u0) * ru.scale; u1 = (u1 - ru.u0) * ru.scale;
            v0 = (v0 - ru.v0) * ru.scale; v1 = (v1 - ru.v0) * ru.scale;
        }
    }
    dp_tint(&r, &g, &b, DP_SPRITE, tex);
    ad(GS_REG_PRIM, prim_bits(6, &p));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(r, g, b, tex ? 0x80 : 0, 0));
    if (tex) {                                       /* (UVs within the cached page, or the image) */
        if (s_fb_t >= 0) { u0 = fb_u(u0 << 4); v0 = fb_v(v0 << 4); u1 = fb_u(u1 << 4); v1 = fb_v(v1 << 4); }
        else { u0 <<= 4; v0 <<= 4; u1 <<= 4; v1 <<= 4; }
        ad(GS_REG_UV, GS_SET_UV(u0, v0));
        ad(GS_REG_XYZ2, GS_SET_XYZ(txx(sqx((x + 1024) << 4)), txy(sqy((y + 1024) << 4)), zv));
        ad(GS_REG_UV, GS_SET_UV(u1, v1));
    } else {
        ad(GS_REG_XYZ2, GS_SET_XYZ(txx(sqx((x + 1024) << 4)), txy(sqy((y + 1024) << 4)), zv));
    }
    ad(GS_REG_XYZ2, GS_SET_XYZ(txx(sqx((x + w + 1024) << 4)), txy(sqy((y + h + 1024) << 4)), zv));
}

/* Dots, n pairs of words (ac3/gs_rec.h): a rectangle of one texel each,
 * without texture. One state for all, and after it one tag for up to
 * DOTS_AT_ONCE of them, colour and two corners in 24 bytes. False: they
 * have to go one by one (gpu.c). */
int gsb_dots(RasterState *rs, const uint32_t *w, uint32_t n)
{
    enum { DOTS_AT_ONCE = 512 };
    const uint32_t op = n ? w[0] >> 24 : 0;
    if ((op & 0xFC) != 0x68 || g_gs_drawpath) return !n;
    for (uint32_t i = 1; i < n; ++i) if (w[2 * i] >> 24 != op) return 0;
    PrimState p = { 0, 0, (op & 0x02) != 0, 0, 0, rs->tp_x, rs->tp_y, rs->tp_depth, rs->clut_x, rs->clut_y };
    squeeze_begin(rs);
    draw_begin();
    if (!state_again(rs, &p, 1)) {
        apply_state(rs, &p, 1);
        if (s_hr_draw < 0) return !g_gs_dropped;     /* outside every target */
        mark_drawn(rs);
        state_note(rs, &p, 1);
    }
    const int zm = entry_zmode();
    const uint64_t zv = (uint64_t)(zm ? entry_zval() : 0) << 32;
    z_apply(zm);
    ad(GS_REG_PRIM, prim_bits(6, &p));
    close_tag();
    while (n) {
        room(DOTS_AT_ONCE * 3 / 2 + 2);
        open_direct();
        qword *const tag = &s_pkt[s_cur][s_n];
        uint64_t *to = &tag[1].lo;
        uint32_t took = 0;
        for (; n && took < DOTS_AT_ONCE; --n, w += 2) {
            const int x = sx11(w[1]) + rs->off_x, y = sx11(w[1] >> 16) + rs->off_y;
            if (x < rs->clip_x0 || x > rs->clip_x1 || y < rs->clip_y0 || y > rs->clip_y1) continue;
            const int l = sqx((x + 1024) << 4), r = sqx((x + 1025) << 4);
            to[0] = w[0] & 0xFFFFFF;
            to[1] = zv | (uint32_t)txx(l) | (uint32_t)txy(sqy((y + 1024) << 4)) << 16;
            to[2] = zv | (uint32_t)txx(r) | (uint32_t)txy(sqy((y + 1025) << 4)) << 16;
            to += 3; ++took;
        }
        if (!took) continue;
        if (took & 1) *to = 0;                       /* (the last quadword's other half) */
        tag->lo = GIF_TAG(took, 0, 0, 0, 1, 3);      /* REGLIST */
        tag->hi = 0x551;                             /* RGBAQ, XYZ2, XYZ2 */
        s_n += 1 + (int)(3 * took + 1) / 2;
    }
    return 1;
}

void gsb_line(RasterState *rs, const GsLine *line)
{
    const int gouraud = !!(line->op & 16), semi = !!(line->op & 2);
    const uint32_t c0 = line->rgb[0], c1 = line->rgb[1], xy0 = line->xy[0], xy1 = line->xy[1];
    PrimState p = { 0, 0, semi, gouraud, 0, 0, 0, 0, 0, 0 };
    p.dither_ok = dither_now() && gouraud;
    int x0 = sx11(xy0) + rs->off_x, y0 = sx11(xy0 >> 16) + rs->off_y;
    int x1 = sx11(xy1) + rs->off_x, y1 = sx11(xy1 >> 16) + rs->off_y;
    int dx = x1 - x0, dy = y1 - y0;
    if (dx > 1023 || dx < -1023 || dy > 511 || dy < -511) return;
    squeeze_begin(rs);
    draw_begin();
    if (!state_again(rs, &p, 2)) {
        apply_state(rs, &p, 0);
        if (s_hr_draw < 0) return;                   /* outside every target */
        mark_drawn(rs);
        state_note(rs, &p, 2);
    }
    /* Never use a single OT bucket for lines. HUD and Electrosphere grid
     * stay ordered. Only a tagged world trail with two depths tests Z. */
    const int test = line->trail && semi && s_world_z && line->z[0] && line->z[1];
    uint32_t z[2] = {0, 0};
    if (test) {
        z[0] = zval_model(line->z[0], line->zs[0]);
        z[1] = zval_model(line->z[1], line->zs[1]);
    }
#ifdef AC3_NATIVE_PS2
    if (line->trail) ++hw_stats.trail_lines[test ? 0 : 1];
#endif
    z_apply(test ? 2 : 0);
    if (past_reach(x0 < x1 ? x0 : x1, y0 < y1 ? y0 : y1, x0 > x1 ? x0 : x1, y0 > y1 ? y0 : y1)) {
        const uint32_t last = gouraud ? c1 : c0;
        float at[2][2] = { { (float)txx_far(sqx((x0 + 1024) << 4)), (float)txy_far(sqy((y0 + 1024) << 4)) }, { (float)txx_far(sqx((x1 + 1024) << 4)), (float)txy_far(sqy((y1 + 1024) << 4)) } };
        float rgb[2][3];
        for (int k = 0; k < 3; ++k) { rgb[0][k] = (float)(c0 >> 8 * k & 0xFF); rgb[1][k] = (float)(last >> 8 * k & 0xFF); }
        if (!line_cut(at, rgb, z)) return;
        ad(GS_REG_PRIM, prim_bits(1, &p));
        for (int end = 0; end < 2; ++end) {
            ad(GS_REG_RGBAQ, GS_SET_RGBAQ((int)rgb[end][0], (int)rgb[end][1], (int)rgb[end][2], 0, 0));
            ad(GS_REG_XYZ2, GS_SET_XYZ((int)at[end][0], (int)at[end][1], z[end]));
        }
        return;
    }
    ad(GS_REG_PRIM, prim_bits(1, &p));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(c0 & 0xFF, (c0 >> 8) & 0xFF, (c0 >> 16) & 0xFF, 0, 0));
    ad(GS_REG_XYZ2, GS_SET_XYZ(txx(sqx((x0 + 1024) << 4)), txy(sqy((y0 + 1024) << 4)), z[0]));
    uint32_t c = gouraud ? c1 : c0;
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, 0, 0));
    /* PS1 lines include the end point; GS lines stop one short: one target
     * pixel past it, not one PS1 pixel (at 2x and up that ran past the
     * corner of every HUD box) */
    int ex = txx(sqx((x1 + 1024) << 4)) + 16 * ((dx > 0) - (dx < 0)), ey = txy(sqy((y1 + 1024) << 4)) + 16 * ((dy > 0) - (dy < 0));
    if (!dx && !dy) ex += 16;
    ad(GS_REG_XYZ2, GS_SET_XYZ(ex & 0xFFFF, ey & 0xFFFF, z[1]));
}

/* GP0 02h: unaffected by draw area, offset and mask; clears the mask bit.
 * gpu.c fills the PS1 VRAM store too (vram_fill); the targets get it as a sprite. */
/* tiles_rect callback: whole tiles inside a target are left to the GS */
static void tile_fill(int t, int full, void *a)
{
    uint16_t *gs_only = a;
    if (full && target_holding((t & 15) * 64, (t >> 4) * 64, 64, 64) >= 0) {
        tile_gs_draw(t, full, NULL);
        gs_only[t >> 4] |= (uint16_t)(1u << (t & 15));
    } else {
        tile_ee_write(t, full, NULL);
    }
}

void gsb_fill(int x, int y, int w, int h, uint32_t rgb, uint16_t gs_only[8])
{
    memset(gs_only, 0, 8 * sizeof *gs_only);
    if (w <= 0 || h <= 0) return;
    tiles_rect(x, y, w, h, tile_fill, gs_only);
    for (int pass = 0; pass < 4; pass++) {                    /* wrap around the VRAM edges */
        int px = pass & 1 ? 0 : x, py = pass & 2 ? 0 : y;
        int pw = pass & 1 ? x + w - 1024 : (x + w > 1024 ? 1024 - x : w);
        int ph = pass & 2 ? y + h - 512 : (y + h > 512 ? 512 - y : h);
        if (pw <= 0 || ph <= 0) continue;
        targets_fill(px, py, pw, ph, rgb);
    }
}

static int img_from_target(int t, int sx, int sy, int dx, int dy, int w, int h, int mask_set);
/* GP0 80h: VRAM -> VRAM. Inside one target to inside one target: a local
 * transfer at target scale (returns 1); a small one out of a target into the
 * texture area: drawn on the GS (img_from_target, returns 1). Otherwise
 * the GS-drawn source parts are read back first, gpu.c copies through the VRAM store
 * (return 0) and then hands the destination to gsb_upload. */
int gsb_copy(int sx, int sy, int dx, int dy, int w, int h, int mask_set)
{
    if (w <= 0 || h <= 0) return 0;
    const int ts = target_holding(sx, sy, w, h), td = target_holding(dx, dy, w, h);
    DBG_TRACE("copy %d,%d -> %d,%d %dx%d t%d -> t%d", sx, sy, dx, dy, w, h, ts, td);
    if (td >= 0 || (ts >= 0 && (h != 1 || ts != s_world.t))) world_spoilt(SPOILT_VIEW);      /* (the picture is in no place for that yet) */
    if (ts >= 0 && td >= 0 && scale_whole() && (sxp(w) & 3) == 0) {
        const HiresTarget *a = &s_hr[ts], *b = &s_hr[td];
        const int ax = sxp(sx - a->x), ay = syp(sy - a->y);
        const int bx = sxp(dx - b->x), by = syp(dy - b->y);
        const int dir = (ts == td && (by > ay || (by == ay && bx > ax))) ? 3 : 0;   /* overlap: from the far corner */
        ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(a->fbp * 32, target_fbw(), T_PSM, b->fbp * 32, target_fbw(), T_PSM));
        ad(GS_REG_TRXPOS, GS_SET_TRXPOS(ax, ay, bx, by, dir));
        ad(GS_REG_TRXREG, GS_SET_TRXREG(sxp(w), syp(h)));
        ad(GS_REG_TRXDIR, 2);
        tiles_rect(dx, dy, w, h, tile_gs_draw, NULL);
        strip_mark(dx, dy, dx + w - 1, dy + h - 1);
        return 1;
    }
    if (ts >= 0 && td < 0 && img_from_target(ts, sx, sy, dx, dy, w, h, mask_set)) return 1;   /* (into the texture area, on the GS) */
    target_readback(sx, sy, w, h);                            /* (only GS-drawn tiles) */
    return 0;
}
