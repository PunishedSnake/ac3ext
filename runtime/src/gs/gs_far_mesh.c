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
int gsb_far_mesh_vu_ok(void) { return 1; }

/* the mesh's drawing state; 0 if there is no target to draw into */
static int far_mesh_state(RasterState *rs)
{
    gsb_vu_close();
    PrimState p = { .gouraud = 1 };
    p.dither_ok = dither_now();
    s_sq = 0;
    apply_state(rs, &p, 0);
    if (s_hr_draw < 0) return 0;
    mark_drawn(rs);
    z_apply(0);
    set_flag(GS_REG_PABE, 0, &s_pabe);
    set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);   /* (Cs - Cd) As + Cd */
    s_state_epoch++;                                                   /* (the state is the mesh's now) */
    return 1;
}
#define FAR_MESH_PRIM GS_SET_PRIM(4, 1, 0, 0, 1, 0, 0, 1, 0)             /* strip, Gouraud, blended, context 2 */

void gsb_far_mesh(RasterState *rs, const FarMeshVert *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips, const FarMeshFrame *f)
{
    if (!nv || !nstrips) return;
    DBG_TRACE("far mesh %u vertices, %u strips", (unsigned)nv, (unsigned)nstrips);
    ZONE(Z_G_VUF);
    if (!f) draw_begin();
    if (!far_mesh_state(rs)) return;
    const int bx = (rs->off_x + 1024) << 4, by = (rs->off_y + 1024) << 4;
    const uint64_t prim = FAR_MESH_PRIM;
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
#define VUM_MAX 220                           /* (the packet: from 504, 1 + 2 qwords a vertex) */
_Static_assert(504 + 1 + 2 * VUM_MAX <= VU_PLACES, "a strip's packet overlaps the places");
static void far_mesh_consts(const RasterState *rs, const FarMeshFrame *f)
{
    close_direct();
    room(1 + 9);
    qword *b = &s_pkt[s_cur][s_n];
    s_far_material_qw = 0;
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
    vif_qword(&b2[0], VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK_V4_32(2, 12));
    float (*c2)[4] = (float (*)[4])&b2[1];
    for (int i = 0; i < 3; i++) { c2[0][i] = f->sun[i]; c2[1][i] = f->tint[i]; }
    c2[0][3] = c2[1][3] = 0.0f;
    s_n += 3;
}
static void far_mesh_vu(const RasterState *rs, const FarMeshVertV *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips,
                        const FarMeshFrame *f, uint64_t prim)
{
    if (f) far_mesh_consts(rs, f);
    uint32_t at = 0;                            /* (the land before its grids are ready: in every band) */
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
            cnt[0] = k; cnt[1] = BANDS_ALL; cnt[2] = cnt[3] = 0;
            h[2].lo = GIF_TAG(k, 1, 1, prim & 0x7FF, 0, 2); h[2].hi = 0x51;   /* RGBAQ, XYZ2 */
            uint32_t *w = (uint32_t *)&h[3];
            *w++ = VIF_STCYCL(2, 1);
            *w++ = VIF_NOP;
            *w++ = VIF_NOP;
            *w++ = VIF_UNPACK(0x6C, k, 0, 16);                   /* V4-32: positions */
            for (uint32_t j = 0; j < k; j++) {
                const FarMeshVertV *p = &v[at + i + j];
                int32_t *o = (int32_t *)w;                    /* (whole numbers: the program's input) */
                o[0] = (int32_t)p->x; o[1] = (int32_t)p->y; o[2] = (int32_t)p->z; o[3] = 0;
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
    ++s_state_epoch;  /* VU emits only PRIM, RGBAQ and XYZ2. */
}

/* Tile faces from where they were baked (FarPatchRun): the EE writes two
 * tags for a run of faces, three quadwords for a tile and none of their
 * corners. The VIF adds the
 * tile's place, relative to the camera, to every corner as it unpacks it
 * (its ROW registers, mode 1). A call takes up to VUM_MAX corners, of any
 * number of runs. */
#define VIF_STMOD(m) (0x05000000u | (m))
#define VIF_STROW    0x30000000u
static void far_patch_runs(const FarMeshFrame *f, const FarLandStrip *s, const BandLines *reach)
{
    const FarPatchRun *run = s->runs, *const end = run + s->nruns;
    uint32_t done = 0;                       /* corners of *run already sent */
    const int32_t *place = NULL;             /* in the ROW registers */
    uint32_t its = 0;                        /* the bands what lies there reaches */
    int top = 0, foot = 0;                   /* ... with these heights */
    while (run < end) {
        uint32_t k = 0, pieces = 0;
        for (const FarPatchRun *r = run; r < end && k < VUM_MAX; ++r, ++pieces) k += r->n - (r == run ? done : 0);
        if (k > VUM_MAX) k = VUM_MAX;
        room(4 + 6 * (int)pieces + 2);
        qword *h = &s_pkt[s_cur][s_n];
        vif_qword(&h[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(2, 9));
        uint32_t *cnt = (uint32_t *)&h[1];
        cnt[0] = k; cnt[2] = cnt[3] = 0;          /* (cnt[1]: below) */
        h[2].lo = GIF_TAG(k, 1, 1, FAR_MESH_PRIM & 0x7FF, 0, 2); h[2].hi = 0x51;   /* RGBAQ, XYZ2 */
        vif_qword(&h[3], VIF_NOP, VIF_NOP, VIF_NOP, VIF_STCYCL(2, 1));
        s_n += 4;
        /* room() has made place for six quadwords a piece: a CNT for the
         * tile's place, where it is another (the ground is one height), and a
         * REF each for the corners and the colours. s_cnt: the CNT left open. */
        qword *const pkt = s_pkt[s_cur];
        int q = s_n, open = s_cnt;
        uint32_t sum = 0, bands = 0;
        for (uint32_t at = 0; at < k;) {
            uint32_t n = run->n - done;
            if (n > k - at) n = k - at;
            if (!place || place[0] != run->at[0] || place[2] != run->at[2]) {
                vif_qword(&pkt[q], VIF_NOP, VIF_NOP, VIF_NOP, VIF_STROW);
                vif_qword(&pkt[q + 1], (uint32_t)run->at[0], (uint32_t)run->at[1], (uint32_t)run->at[2], 0);
                q += 2;
                place = run->at;
                top = 128;                       /* (asked again) */
            }
            if (top != run->top || foot != run->foot) its = band_ground(reach, place, top = run->top, foot = run->foot);
            bands |= its;
            if (q == open + 1) --q;              /* (nothing in it) */
            else { pkt[open].lo = DMA_TAG(DMA_CNT, q - open - 1, 0); pkt[open].hi = 0; }
            pkt[q].lo = DMA_TAG(DMA_REF, n / 2, (uint32_t)(uintptr_t)(run->corners + 4 * done) & 0x7FFFFFF0u);
            pkt[q].hi = (uint64_t)VIF_STMOD(1) | (uint64_t)VIF_UNPACK(0x6D, n, 0, 16 + 2 * at) << 32;
            pkt[q + 1].lo = DMA_TAG(DMA_REF, n / 4, (uint32_t)(uintptr_t)(run->rgb + done) & 0x7FFFFFF0u);
            pkt[q + 1].hi = (uint64_t)VIF_STMOD(0) | (uint64_t)VIF_UNPACK(0x6E, n, 1, 17 + 2 * at) << 32;
            q += 2;
            open = q++;
            sum += n / 2 + n / 4;
            at += n; done += n;
            if (done == run->n) { ++run; done = 0; }
        }
        cnt[1] = bands;
        s_n = q; s_cnt = open;
        s_ref_pending |= f->arena_bit;
        s_ref_qw += sum;
        vif_qword(&s_pkt[s_cur][s_n++], VIF_NOP, VIF_NOP, VIF_NOP, VIF_MSCAL(VU_MESH_PROG));
    }
}

/* ---- the land from baked grids, on VU1 (runtime/src/vu/vu1_land.vsm) ----
 * Per strip piece: its numbers (count, the first vertex's place, the GIF
 * tag, where it starts, the steps, the morph), then six REF tags: rows A
 * and B of the heights (V2-16), colours and coarser colours (V4-8), each
 * read in place and spread by the VIF's write cycle (one qword in six) so
 * a column's A and B records lie together. A piece covers up to VUL_COLS
 * columns; the next repeats its last column. Rows are read from the
 * 16-byte boundary at or before the first column (up to three extra
 * vertices, not drawn). */
#define VUL_COLS 80
#define VUL_SPLIT 16                    /* columns from which a piece that reaches several bands is halved */
uint32_t g_land_strips_out;              /* (cumulative: above or below the picture) */
void gsb_far_land(RasterState *rs, const FarLandStrip *st, uint32_t n, const FarMeshFrame *f)
{
    if (!n) return;
    DBG_TRACE("far land %u strips (VU1)", (unsigned)n);
    ZONE(Z_G_VUF);
    if (!far_mesh_state(rs)) return;
    far_mesh_consts(rs, f);
    BandLines reach;
    band_view(&reach, f->r, f->h, f->ofy + (float)rs->off_y, rs->clip_y0, rs->clip_y1);
    for (uint32_t i = 0; i < n; i++) {
        const FarLandStrip *s = &st[i];
        if (!s->cols) {
            /* The two programs share projection and haze constants.
             * The next land strip restores all of its per-strip data. */
            far_patch_runs(f, s, &reach);
            continue;
        }
        float col[3];
        for (int c = 0; c < 3; c++) col[c] = s->ab[c] + s->ba[c];
        for (uint32_t j = 0;;) {
            uint32_t k = (uint32_t)s->cols - j;
            if (k > VUL_COLS) k = VUL_COLS;
            float o[4];
            for (int c = 0; c < 3; c++) o[c] = s->org[c] + (float)j * col[c];
            o[3] = 0.0f;
            uint32_t bands = band_strip(&reach, o, s->ab, col, (float)(k - 1), s->top, s->foot);
            while (reach.lines && k > VUL_SPLIT && (bands & (bands - 1))) {     /* (of two halves each may reach fewer) */
                k = (k + 1) / 2;
                bands = band_strip(&reach, o, s->ab, col, (float)(k - 1), s->top, s->foot);
            }
            if (!bands) { ++g_land_strips_out; if (j + k >= s->cols) break; j += k - 1; continue; }
            const uint32_t idx = s->skip + j, a = idx & ~3u, sk = idx & 3u, n4 = (sk + k + 3) & ~3u;
            /* Eight setup qwords, six contiguous REFs, a CNT and MSCAL. */
            room(8 + 6 + 2);
            qword *h = &s_pkt[s_cur][s_n];
            vif_qword(&h[0], (i || j) ? VIF_FLUSH : VIF_NOP, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(3, 9));
            uint32_t *ci = (uint32_t *)&h[1];
            ci[0] = 2 * k; ci[1] = 17 + 6 * sk; ci[3] = 0;
            h[2].lo = GIF_TAG(2 * k, 1, 1, FAR_MESH_PRIM & 0x7FF, 0, 2); h[2].hi = 0x51;   /* RGBAQ, XYZ2 */
            memcpy(&h[3], o, 16);
            ci[2] = bands;
            vif_qword(&h[4], VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK_V4_32(3, 14));
            memcpy(&h[5], s->ab, 16); memcpy(&h[6], s->ba, 16); memcpy(&h[7], s->morph, 16);
            s_n += 8;
            for (uint32_t r = 0; r < 2; r++) {
                dma_ref(f->arena_bit, s->h[r] + a, (int)(n4 / 4), VIF_STCYCL(6, 1), VIF_UNPACK(0x65, n4, 0, 17 + 3 * r));        /* V2-16: y, coarser y */
                dma_ref(f->arena_bit, s->c[r] + a, (int)(n4 / 4), VIF_STCYCL(6, 1), VIF_UNPACK(0x6E, n4, 1, 18 + 3 * r));       /* V4-8 */
                dma_ref(f->arena_bit, s->cc[r] + a, (int)(n4 / 4), VIF_STCYCL(6, 1), VIF_UNPACK(0x6E, n4, 1, 19 + 3 * r));
            }
            vif_qword(&s_pkt[s_cur][s_n++], VIF_NOP, VIF_NOP, VIF_NOP, VIF_MSCAL(VU_LAND_PROG));
            if (j + k >= s->cols) break;
            j += k - 1;
        }
    }
    s_after_vu = 1;
    ++s_state_epoch;  /* VU emits only PRIM, RGBAQ and XYZ2. */
}
