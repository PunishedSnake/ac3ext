/*
 * gs/gs_prims2d.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Sprites/rectangles, lines, fills and VRAM copies.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
void gsb_rect(RasterState *rs, const uint32_t *cmd)
{
    ZONE(Z_G_RECT);
    uint32_t op = cmd[0] >> 24;
    int tex = (op & 0x04) != 0, size = (op >> 3) & 3;
    int k = 1;
    uint32_t xy = cmd[k++];
    int x = sx11(xy) + rs->off_x, y = sx11(xy >> 16) + rs->off_y;
    int u = 0, v = 0;
    if (tex) {
        uint32_t uv = cmd[k++];
        u = (int)(uv & 0xFF); v = (int)((uv >> 8) & 0xFF);
        rs->clut_x = (int)((uv >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv >> 22) & 0x1FF);
    }
    int w, h;
    switch (size) {
    case 0: w = (int)(cmd[k] & 0x3FF); h = (int)((cmd[k] >> 16) & 0x1FF); break;
    case 1: w = h = 1; break;
    case 2: w = h = 8; break;
    default: w = h = 16; break;
    }
    if (w <= 0 || h <= 0) return;
    if (x + w <= rs->clip_x0 || x > rs->clip_x1 || y + h <= rs->clip_y0 || y > rs->clip_y1) return;
    PrimState p = { tex, tex && (op & 0x01), (op & 0x02) != 0, 0, 0, rs->tp_x, rs->tp_y, rs->tp_depth, rs->clut_x, rs->clut_y };
    squeeze_begin(rs);
    if (s_sq && !s_sq_part && w >= rs->clip_x1 - rs->clip_x0 + 1) s_sq = 0;   /* (full-width bars stay) */
    apply_state(rs, &p, 1);
#ifdef AC3_GS_HIRES
    z_apply(0);
#endif
    mark_drawn(rs);
    uint32_t c = cmd[0];
    uint32_t r = c & 0xFF, g = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
    if (p.raw) r = g = b = 0x80;
    ad_reserve(0);                                   /* (an open tag before the copy point) */
    room(8);
    HIRES_BEGIN;
    ad(GS_REG_PRIM, prim_bits(6, &p));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(r, g, b, tex ? 0x80 : 0, 0));
    if (tex) {
        int bu = p.depth >= 2 ? p.tpx : 0, bv = p.depth >= 2 ? p.tpy : 0;
        int u0 = u, u1 = u + w, v0 = v, v1 = v + h;
        if (rs->flip_x) { u0 = u + 1; u1 = u + 1 - w; }
        if (rs->flip_y) { v0 = v + 1; v1 = v + 1 - h; }
        ad(GS_REG_UV, GS_SET_UV((bu + u0) << 4, (bv + v0) << 4));
        ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x + 1024) << 4), (y + 1024) << 4, 0));
        ad(GS_REG_UV, GS_SET_UV((bu + u1) << 4, (bv + v1) << 4));
    } else {
        ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x + 1024) << 4), (y + 1024) << 4, 0));
    }
    ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x + w + 1024) << 4), (y + h + 1024) << 4, 0));
    HIRES_END();
}

void gsb_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi)
{
    PrimState p = { 0, 0, semi, gouraud, 0, 0, 0, 0, 0, 0 };
    p.dither_ok = s_dither && gouraud;
    int x0 = sx11(xy0) + rs->off_x, y0 = sx11(xy0 >> 16) + rs->off_y;
    int x1 = sx11(xy1) + rs->off_x, y1 = sx11(xy1 >> 16) + rs->off_y;
    int dx = x1 - x0, dy = y1 - y0;
    if (dx > 1023 || dx < -1023 || dy > 511 || dy < -511) return;
    squeeze_begin(rs);
    apply_state(rs, &p, 0);
#ifdef AC3_GS_HIRES
    z_apply(0);
#endif
    mark_drawn(rs);
    ad_reserve(0);
    room(8);
    HIRES_BEGIN;
    ad(GS_REG_PRIM, prim_bits(1, &p));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(c0 & 0xFF, (c0 >> 8) & 0xFF, (c0 >> 16) & 0xFF, 0, 0));
    ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x0 + 1024) << 4), (y0 + 1024) << 4, 0));
    uint32_t c = gouraud ? c1 : c0;
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, 0, 0));
    /* PS1 lines include the end point; GS lines stop one short */
    int ex = x1 + (dx > 0) - (dx < 0), ey = y1 + (dy > 0) - (dy < 0);
    if (!dx && !dy) ex = x1 + 1;
    ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((ex + 1024) << 4), (ey + 1024) << 4, 0));
    HIRES_END();
}

/* GP0 02h: unaffected by draw area, offset and mask; clears the mask bit. */
void gsb_fill(int x, int y, int w, int h, uint32_t rgb)
{
    if (w <= 0 || h <= 0) return;
    tiles_rect(x, y, w, h, tile_ee_write, NULL);            /* gpu.c fills the EE copy too */
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(0, 1023, 0, 511), &s_scissor);
    set_reg(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), &s_test);
    set_flag(GS_REG_FBA, 0, &s_fba);
    set_flag(GS_REG_DTHE, 0, &s_dthe);
    set_flag(GS_REG_PABE, 0, &s_pabe);
    for (int pass = 0; pass < 4; pass++) {                    /* wrap around the VRAM edges */
        int px = pass & 1 ? 0 : x, py = pass & 2 ? 0 : y;
        int pw = pass & 1 ? x + w - 1024 : (x + w > 1024 ? 1024 - x : w);
        int ph = pass & 2 ? y + h - 512 : (y + h > 512 ? 512 - y : h);
        if (pw <= 0 || ph <= 0) continue;
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(rgb & 0xF8, (rgb >> 8) & 0xF8, (rgb >> 16) & 0xF8, 0, 0));
        ad(GS_REG_XYZ2, GS_SET_XYZ((px + 1024) << 4, (py + 1024) << 4, 0));
        ad(GS_REG_XYZ2, GS_SET_XYZ((px + pw + 1024) << 4, (py + ph + 1024) << 4, 0));
    }
#ifdef AC3_GS_HIRES
    hires_resolve(x, y, w, h);
#endif
}

/* GP0 80h: VRAM -> VRAM. Local-to-local transfer when the width allows it,
 * otherwise a 1:1 textured sprite from the mirror. */
int gsb_copy(int sx, int sy, int dx, int dy, int w, int h)
{
    if (w <= 0 || h <= 0) return 0;
#ifdef AC3_GS_HIRES
    hires_sync_mirror(sx, sy, w, h);
#endif
    s_any_gs = 0;                                           /* gpu.c copies the EE side too: exact unless the source was GS-drawn */
    tiles_rect(sx, sy, w, h, tile_probe_gs, NULL);
    tiles_rect(dx, dy, w, h, s_any_gs ? tile_gs_draw : tile_ee_write, NULL);
    if (sx + w > 1024 || dx + w > 1024 || sy + h > 512 || dy + h > 512) {
        static uint32_t warned;
        if (warned++ < 4) rt_log("gs: wrapping VRAM copy %d,%d -> %d,%d %dx%d (clipped)\n", sx, sy, dx, dy, w, h);
        if (sx + w > 1024) w = 1024 - sx;
        if (dx + w > 1024) w = 1024 - dx;
        if (sy + h > 512) h = 512 - sy;
        if (dy + h > 512) h = 512 - dy;
    }
    if ((w & 3) == 0) {
        int dir = (dy > sy || (dy == sy && dx > sx)) ? 3 : 0;      /* overlap: copy from the far corner */
        ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(MIRROR_FBP * 32, 16, GS_PSM_16, MIRROR_FBP * 32, 16, GS_PSM_16));
        ad(GS_REG_TRXPOS, GS_SET_TRXPOS(sx, sy, dx, dy, dir));
        ad(GS_REG_TRXREG, GS_SET_TRXREG(w, h));
        ad(GS_REG_TRXDIR, 2);
#ifdef AC3_GS_HIRES
        hires_resolve(dx, dy, w, h);
#endif
        return s_any_gs;
    }
    need_texflush_for(sx, sy, w, h);
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(0, 1023, 0, 511), &s_scissor);
    set_reg(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), &s_test);
    set_flag(GS_REG_FBA, 0, &s_fba);
    set_flag(GS_REG_DTHE, 0, &s_dthe);
    set_flag(GS_REG_PABE, 0, &s_pabe);
    set_reg(GS_REG_TEX0_1, GS_SET_TEX0(MIRROR_FBP * 32, 16, GS_PSM_16, 10, 9, 1, 1, 0, 0, 0, 0, 0), &s_tex0);
    set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(1, 1, 0, 0, 0, 0), &s_clamp);
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
    ad(GS_REG_UV, GS_SET_UV(sx << 4, sy << 4));
    ad(GS_REG_XYZ2, GS_SET_XYZ((dx + 1024) << 4, (dy + 1024) << 4, 0));
    ad(GS_REG_UV, GS_SET_UV((sx + w) << 4, (sy + h) << 4));
    ad(GS_REG_XYZ2, GS_SET_XYZ((dx + w + 1024) << 4, (dy + h + 1024) << 4, 0));
#ifdef AC3_GS_HIRES
    hires_resolve(dx, dy, w, h);
#endif
    return s_any_gs;
}


