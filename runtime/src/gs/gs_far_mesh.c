/*
 * gs/gs_far_mesh.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * The far terrain mesh (ac3/far_mesh.h, built by game/logic/ports/exe_a/
 * far_mesh.c): Gouraud triangle strips, already projected and coloured,
 * drawn first in the world without the Z buffer (they lie behind everything
 * else and come far to near), blended by their alpha into the sky where
 * the land ends.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
static void far_mesh_vu(const RasterState *rs, const FarMeshVertV *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips,
                        const FarMeshFrame *f, uint64_t prim);
int gsb_far_mesh_vu_ok(void) { return !s_fade; }

void gsb_far_mesh(RasterState *rs, const FarMeshVert *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips, const FarMeshFrame *f)
{
    if (!nv || !nstrips || s_fade) return;
    DBG_TRACE("far mesh %u vertices, %u strips", (unsigned)nv, (unsigned)nstrips);
    ZONE(Z_G_VUF);
    gsb_vu_close();
    PrimState p = { 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 };
    p.dither_ok = dither_now();
    s_sq = 0;
    apply_state(rs, &p, 0);
    if (s_hr_draw < 0) return;
    mark_drawn(rs);
    z_apply(0);
    set_flag(GS_REG_PABE, 0, &s_pabe);
    set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);   /* (Cs - Cd) As + Cd */
    s_state_epoch++;                                                   /* (the state is the mesh's now) */
    const int bx = (rs->off_x + 1024) << 4, by = (rs->off_y + 1024) << 4;
    const uint64_t prim = GS_SET_PRIM(4, 1, 0, 0, 1, 0, 0, 1, 0);      /* strip, Gouraud, blended, context 2 */
    if (f) { far_mesh_vu(rs, (const FarMeshVertV *)v, nv, strips, nstrips, f, prim); return; }
    uint32_t at = 0;
    for (uint32_t s = 0; s < nstrips; s++) {
        const uint32_t len = strips[s];
        if (at + len > nv) break;
        qword *q = ad_reserve(1);
        AD_PUT(q, GS_REG_PRIM, prim);
        for (uint32_t i = 0; i < len; ) {
            const uint32_t chunk = len - i < 64 ? len - i : 64;
            q = ad_reserve((int)(2 * chunk));
            for (uint32_t k = 0; k < chunk; k++, i++) {
                const FarMeshVert *w = &v[at + i];
                const uint32_t c = w->rgba;
                AD_PUT(q, GS_REG_RGBAQ, GS_SET_RGBAQ(c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, c >> 24, 0));
                AD_PUT(q, GS_REG_XYZ2, GS_SET_XYZ(txx(w->x16 + bx), txy(w->y16 + by), 0));
            }
        }
        at += len;
    }
}

/* ---- on VU1 (runtime/src/vu/vu1_mesh.vsm) ----
 * The frame's numbers once, then each strip as its own call: its vertices
 * unprojected (position relative to the camera, colour), VU1 projects, hazes
 * and kicks them. A strip longer than a call holds goes in pieces that
 * repeat the last two vertices (an even count each: the winding stays). */
#define VUM_MAX 240
static void far_mesh_vu(const RasterState *rs, const FarMeshVertV *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips,
                        const FarMeshFrame *f, uint64_t prim)
{
    close_direct();
    room(1 + 9);
    qword *b = &s_pkt[s_cur][s_n];
    vif_qword(&b[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(9, 0));
    float (*c)[4] = (float (*)[4])&b[1];
    for (int i = 0; i < 3; i++) { c[i][0] = f->r[0][i]; c[i][1] = f->r[1][i]; c[i][2] = f->r[2][i]; c[i][3] = 0.0f; }
    const float sx = (float)s_sfx / 65536.0f, sy = (float)s_sfy / 65536.0f;
    c[3][0] = f->h * f->squeeze * sx; c[3][1] = f->h * sy;
    c[3][2] = (f->ofx + (float)rs->off_x) * sx + 1024.0f; c[3][3] = (f->ofy + (float)rs->off_y) * sy + 1024.0f;
    c[4][0] = c[4][1] = 0.0f; c[4][2] = f->band0; c[4][3] = f->alpha0;
    c[5][0] = c[5][1] = 0.0f; c[5][2] = f->band_inv; c[5][3] = f->alpha_inv;
    c[6][0] = (float)(f->haze & 255); c[6][1] = (float)((f->haze >> 8) & 255); c[6][2] = (float)((f->haze >> 16) & 255); c[6][3] = 0.0f;
    c[7][0] = 3.0f; c[7][1] = 128.0f; c[7][2] = 0.0f; c[7][3] = 2.0f;
    c[8][0] = 4095.0f; c[8][1] = 4095.0f; c[8][2] = 0.0f; c[8][3] = 0.0f;
    s_n += 10;
    /* aerial perspective toward the sun: its direction and the tint (12, 13) */
    room(1 + 2);
    qword *b2 = &s_pkt[s_cur][s_n];
    vif_qword(&b2[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(2, 12));
    float (*c2)[4] = (float (*)[4])&b2[1];
    for (int i = 0; i < 3; i++) { c2[0][i] = f->sun[i]; c2[1][i] = f->tint[i]; }
    c2[0][3] = c2[1][3] = 0.0f;
    s_n += 3;
    uint32_t at = 0;
    for (uint32_t s = 0; s < nstrips; s++) {
        const uint32_t len = strips[s];
        if (at + len > nv) break;
        if (len < 3) { at += len; continue; }
        for (uint32_t i = 0;;) {
            uint32_t k = len - i;
            if (k > VUM_MAX) k = VUM_MAX;
            /* header (count, tag), then the vertices: positions V4-32 and colours V4-8, one record of two qwords each */
            room(2 + 2 + (int)k + 1 + ((int)k + 3) / 4 + 2);
            qword *h = &s_pkt[s_cur][s_n];
            vif_qword(&h[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(2, 9));
            uint32_t *cnt = (uint32_t *)&h[1];
            cnt[0] = k; cnt[1] = cnt[2] = cnt[3] = 0;
            h[2].lo = GIF_TAG(k, 1, 1, prim & 0x7FF, 0, 2); h[2].hi = 0x51;   /* RGBAQ, XYZ2 */
            uint32_t *w = (uint32_t *)&h[3];
            *w++ = VIF_STCYCL(2, 1);
            *w++ = VIF_NOP;
            *w++ = VIF_NOP;
            *w++ = VIF_UNPACK(0x6C, k, 0, 16);                   /* V4-32: positions */
            for (uint32_t j = 0; j < k; j++) {
                const FarMeshVertV *p = &v[at + i + j];
                float *o = (float *)w;
                o[0] = p->x; o[1] = p->y; o[2] = p->z; o[3] = 0.0f;
                w += 4;
            }
            *w++ = VIF_UNPACK(0x6E, k, 1, 17);                   /* V4-8 unsigned: colours */
            for (uint32_t j = 0; j < k; j++) *w++ = v[at + i + j].rgb;
            *w++ = VIF_MSCAL(VU_MESH_PROG);
            while (((uintptr_t)w & 15) != 0) *w++ = VIF_NOP;
            s_n = (int)((qword *)w - s_pkt[s_cur]);
            if (i + k >= len) break;
            i += k - 2;
        }
        at += len;
    }
    s_after_vu = 1;
    state_forget();
}
