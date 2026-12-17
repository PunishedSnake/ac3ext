/*
 * gs/gs_vu1_terrain.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * The 3D world's terrain on VU1 (runtime/src/vu/vu1_terrain.vsm): the game's
 * terrain pass hands its far quads over (runtime/src/gpu/gpu_hooks.c,
 * vu_terrain_begin / vu_terrain_quad) and the list walk sends them here a
 * stretch at a time, with the Z buffer on. Per quad the EE only copied its
 * vertices and words and noted its material; the backface test was the
 * game's, and the depth cue, Z, perspective and the GS packets are VU1's.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
/* ---- VU1 terrain (vu1_terrain.vsm) ----
 * A stretch of the walk's waiting terrain quads: the frame's materials
 * (texture page, palette, kind) become GS register packets in VU1 memory,
 * the quads go up as they are (vertices V4-16, the rest V4-8), and VU1
 * does the rest in batches of 30. */
int gsb_vu_terrain_ok(void) { return s_world_z && !s_fade && g_gs_perspective; }

#define VUT_CONSTS 5
#define VUT_MAT0   5
#define VUT_VTX    53                          /* 4 qwords a quad */
#define VUT_REC    173                         /* 8 qwords a quad */
#define VUT_BATCH  30                          /* (output from 413: 13 qwords a quad, EOP tags) */

void gsb_vu_terrain(RasterState *rs, const VutQuad *const *quads, int n, const VutMaterials *mats)
{
    DBG_TRACE("terrain quads %d (VU1)", n);
    ZONE(Z_G_VUT);
    static const uint64_t modes[4] = {
        GS_SET_ALPHA(0, 1, 2, 1, 0x40), GS_SET_ALPHA(0, 2, 2, 1, 0x80),
        GS_SET_ALPHA(1, 0, 2, 2, 0x80), GS_SET_ALPHA(0, 2, 2, 1, 0x20) };
    if (n <= 0 || mats->n <= 0) return;
    gsb_vu_close();
    s_in_native = 1;
    gsb_set_filter(1);
    s_sq = 0;
    /* the materials: texture slots and palette rows (uploaded now if
     * needed), as register values */
    uint64_t texclut[VUT_MATS], tex0[VUT_MATS], alpha[VUT_MATS], zbuf[VUT_MATS], prim[VUT_MATS];
    {
        const int m = 0;
        RasterState r = *rs;
        const uint32_t tpage = mats->key[m] & 0xFFFF, clut = mats->key[m] >> 16;
        gpu_set_texpage(&r, tpage);
        r.clut_x = (int)(clut & 0x3F) * 16; r.clut_y = (int)((clut >> 6) & 0x1FF);
        const int semi = (mats->op[m] & 2) != 0, raw = mats->op[m] & 1;
        PrimState q = { 1, raw, semi, 1, 0, r.tp_x, r.tp_y, r.tp_depth, r.clut_x, r.clut_y, 0 };
        q.dither_ok = dither_now();
        apply_state(rs, &q, 0);
        if (s_hr_draw < 0) { s_in_native = 0; return; }
        mark_drawn(rs);
        z_apply(1);
    }
    int blocks[VUT_MATS];
    s_rep_batch = s_rep_clock + 1;   /* (gs_texrep.c: 2x pages used from here on stay) */
    /* Pin every page until the material table is complete, cache hits and
     * the slots of multi-slot pages included. */
    for (int size = 2; size >= 0; size--) {                /* (larger pages first: they need aligned runs) */
        for (int m = 0; m < mats->n; m++) {
            RasterState r = *rs;
            gpu_set_texpage(&r, mats->key[m] & 0xffff);
            if ((r.tp_depth >= 2 ? 2 : r.tp_depth) != size) continue;
            blocks[m] = texture_slot(r.tp_x, r.tp_y, r.tp_depth);
            int slot = (blocks[m] - TEXC_BLOCK0) / TEXC_SLOT_BLKS;
            pinned_slots |= span_mask(r.tp_depth) << slot;
        }
    }
    for (int m = 0; m < mats->n; m++) {
        RasterState r = *rs;
        const uint32_t tpage = mats->key[m] & 0xFFFF, clut = mats->key[m] >> 16;
        gpu_set_texpage(&r, tpage);
        r.clut_x = (int)(clut & 0x3F) * 16; r.clut_y = (int)((clut >> 6) & 0x1FF);
        const int semi = (mats->op[m] & 2) != 0, raw = mats->op[m] & 1;
        const int blk = blocks[m];
        if (r.tp_depth >= 2) {
            tex0[m] = GS_SET_TEX0(blk, 4, GS_PSM_16, 8, 8, 1, raw, 0, 0, 0, 0, 0);
            texclut[m] = s_texclut == ~0ull ? GS_SET_TEXCLUT(4, 0, 0) : s_texclut;
        } else {
            const int cbp = clut_ref(r.clut_x, r.clut_y, r.tp_depth == 0 ? 16 : 256, &texclut[m]);
            tex0[m] = GS_SET_TEX0(blk, 4, r.tp_depth == 0 ? GS_PSM_4 : GS_PSM_8, 8, 8, 1, raw, cbp, GS_PSM_16, 1, 0, 1);
            const int hd = r.tp_depth == 0 ? texrep_page(r.tp_x, r.tp_y) : -1;   /* HD ground: the page at 2x (gs_texrep.c) */
            if (hd >= 0) tex0[m] = GS_SET_TEX0(hd, 8, GS_PSM_4, 9, 9, 1, raw, cbp, GS_PSM_16, 1, 0, 1);
        }
        alpha[m] = semi ? modes[r.semi_mode & 3] : GS_SET_ALPHA(0, 1, 2, 1, 0x80);
        zbuf[m] = GS_SET_ZBUF(ZBUF_FBP, zpsm(), semi);
        prim[m] = GS_SET_PRIM(4, 1, 1, 0, semi, 0, 0, 1, 0);   /* strip, gouraud, ST and Q, context 2 */
    }
    /* the constants and materials */
    pinned_slots = 0;
    close_direct();
    const int head_qw = VUT_CONSTS + 6 * mats->n;
    room(1 + head_qw);
    qword *b = &s_pkt[s_cur][s_n];
    s_far_material_qw = 0;
    vif_qword(&b[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(head_qw, 0));
    float *sc = (float *)&b[1], *of = (float *)&b[2], *cu = (float *)&b[3], *k4 = (float *)&b[5];
    float off_saved[4];
    const float fx = (float)s_sfx / 65536.0f, fy = (float)s_sfy / 65536.0f;
    /* Z = sz sc.z + of.z + cu.w / sz, min 65535 (k4.w): classic -sz/4 + 65535,
     * reciprocal C / sz (gs_core.c, zval_sz) */
    sc[0] = fx; sc[1] = fy; sc[2] = -0.25f * s_zk; sc[3] = 1.0f / 256.0f;   /* (Z terms x 256 with a Z24 buffer) */
    of[0] = 16384.0f + 16.0f * (float)rs->off_x * fx; of[1] = 16384.0f + 16.0f * (float)rs->off_y * fy;
    of[2] = 65535.0f * s_zk; ((uint32_t *)of)[3] = 0;
    memcpy(off_saved, of, 16);
    for (int c = 0; c < 3; c++) cu[c] = (float)mats->fc[c] / 65536.0f;
    cu[3] = g_gs_depth ? Z_C * s_zk : 1.0e30f;
    b[4].lo = GIF_TAG(0, 1, 0, 0, 0, 0); b[4].hi = 0;                  /* EOP */
    k4[0] = 1.0f / 4096.0f; k4[1] = 128.0f; k4[2] = 255.0f; k4[3] = 65535.0f * s_zk;
    for (int m = 0; m < mats->n; m++) {
        qword *e = &b[1 + VUT_MAT0 + 6 * m];
        e[0].lo = GIF_TAG(4, 1, 0, 0, 0, 1); e[0].hi = GIF_AD;
        e[1].lo = texclut[m]; e[1].hi = GS_REG_TEXCLUT;
        e[2].lo = tex0[m]; e[2].hi = GS_REG_TEX0_2;
        e[3].lo = alpha[m]; e[3].hi = GS_REG_ALPHA_2;
        e[4].lo = zbuf[m]; e[4].hi = GS_REG_ZBUF_2;
        e[5].lo = GIF_TAG(4, 0, 1, prim[m] & 0x7FF, 0, 3); e[5].hi = 0x512;   /* ST, RGBAQ, XYZ2 */
    }
    s_n += 1 + head_qw;
    /* the quads, in batches */
    for (int q0 = 0; q0 < n; q0 += VUT_BATCH) {
        const int k = n - q0 < VUT_BATCH ? n - q0 : VUT_BATCH;
        room(2 + 1 + 2 * k + 1 + 2 * k + 1);
        qword *c = &s_pkt[s_cur][s_n];
        /* FLUSH: the last batch's program and its packets are done with VU1 memory */
        vif_qword(&c[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(1, 1));
        memcpy(&c[1], off_saved, 16);
        ((uint32_t *)&c[1])[3] = (uint32_t)k;
        /* the data qword-aligned, moved 128 bits at a time (lq / sq) */
        typedef unsigned int u128v __attribute__((mode(TI)));
        vif_qword(&c[2], VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK(0x6D, 4 * k, 0, VUT_VTX));   /* V4-16 signed: the vertices */
        u128v *d = (u128v *)&c[3];
        for (int i = 0; i < k; i++) { const u128v *src = (const u128v *)quads[q0 + i]; d[0] = src[0]; d[1] = src[1]; d += 2; }
        vif_qword((qword *)d, VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK(0x6E, 8 * k, 1, VUT_REC));   /* V4-8: the rest */
        d++;
        for (int i = 0; i < k; i++) { const u128v *src = (const u128v *)quads[q0 + i]; d[0] = src[2]; d[1] = src[3]; d += 2; }
        vif_qword((qword *)d, VIF_NOP, VIF_NOP, VIF_NOP, VIF_MSCAL(VU_TERRAIN_PROG));
        uint32_t *x = (uint32_t *)(d + 1);
        s_n = (int)((qword *)x - s_pkt[s_cur]);
    }
    s_after_vu = 1;
    /* the GS registers now hold the last material: the shadows forget */
    state_forget();
    s_texclut = ~0ull;
    s_in_native = 0;
}
