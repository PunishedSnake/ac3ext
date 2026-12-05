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
void gsb_far_mesh(RasterState *rs, const FarMeshVert *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips)
{
    if (!nv || !nstrips || s_fade) return;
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
