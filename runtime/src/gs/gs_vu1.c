/*
 * gs/gs_vu1.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * VU1 batches: triangles handed to the VU1 microprogram vu1_tris
 * (runtime/src/vu/vu1_tris.vsm), which scales the vertices into the bound
 * target, computes Z and the perspective-correct S, T, Q, and kicks the GS
 * packet itself (PATH1). VIF expands five packed words per vertex.
 *
 * A batch is one segment of the VIF1 stream (gs_core.c):
 *   FLUSH, STCYCL 1 1, UNPACK V4-32 to VU1 address 0
 *   scale, offset, constants, GIF tag, four UNPACK streams
 *   MSCAL 0
 * Batches use one VU1 buffer: the FLUSH waits for the previous batch's
 * program and kick. Any register write (A+D) ends the open batch, so the
 * GS sees everything in the order it was written.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
/* Where the picture is drawn, the same place for every program (gs_samples.c):
 * the address behind the last place, then a place each, a GIF packet of five
 * quadwords. A program gives each packet it has made to the GS once a place. */
#define VU_PLACES 949
#define VU_BATCH_MAX 126                      /* vertices: 3 n output from 3, 4 n input qwords from VU_INPUT (and whole triangles) */
_Static_assert(436 + 4 * VU_BATCH_MAX <= VU_PLACES, "a batch's input overlaps the places");
#define VU_INPUT 436                          /* VU1 address of the input records */
static int s_vb = -1;                         /* 1: a batch is open */
static int s_vb_n;                            /* vertices in it */
static uint64_t s_vb_prim;
static float s_vb_zmul, s_vb_half, s_vb_su, s_vb_sv;   /* (half: added to U and V; su, sv: S and T per texel, vu1_tris row 2) */
/* the open batch's vertices, one array per UNPACK (the PS1's words) */
static uint32_t s_vc[VU_BATCH_MAX], s_vxy[VU_BATCH_MAX], s_vuv[VU_BATCH_MAX], s_vex[2 * VU_BATCH_MAX];
extern const uint8_t vu1_tris_code[], vu1_tris_code_end[];
extern const uint8_t vu1_clip_code[], vu1_clip_code_end[];
extern const uint8_t vu1_far_code[], vu1_far_code_end[], vu1_mesh_code[], vu1_mesh_code_end[], vu1_land_code[], vu1_land_code_end[];
#define VU_FAR_PROG     512                   /* places in VU1 micro memory (instructions; 0: vu1_tris) */
#define VU_MESH_PROG    1024
#define VU_LAND_PROG    1152
#define VU_CLIP_PROG    1288                  /* (to 1889 of 2048) */

#define VIF_STCYCL(cl, wl) (0x01000000u | (wl) << 8 | (cl))
#define VIF_UNPACK(cmd, n, usn, a) ((uint32_t)(cmd) << 24 | ((uint32_t)(n) & 0xFF) << 16 | (usn) << 14 | (a))

/* the bands of the screen the open batch reaches: by its corners' rows, which are known here */
static uint32_t band_rows(int from, int to);    /* (gs_samples.c) */
static uint32_t vu_batch_bands(int n)
{
    if (!world_kept()) return 0xF00u;
    int from = 0x7FFF, to = -0x8000;
    for (int i = 0; i < n; ++i) {
        const int y = (int16_t)(s_vxy[i] >> 16);
        if (y < from) from = y;
        if (y > to) to = y;
    }
    return band_rows(from, to);
}
static void gsb_vu_close(void)
{
    if (s_vb < 0) return;
    s_vb = -1;
    const int n = s_vb_n;
    if (!n) return;
    room(5 + (6 + 5 * n + 3) / 4);
    qword *b = &s_pkt[s_cur][s_n];
    s_far_material_qw = 0;
    vif_qword(&b[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(4, 0));
    float *sc = (float *)&b[1], *of = (float *)&b[2], *k = (float *)&b[3];
    const float fx = (float)s_sfx / 65536.0f, fy = (float)s_sfy / 65536.0f;
    sc[0] = fx; sc[1] = fy; sc[2] = s_vb_zmul; sc[3] = s_vb_half;
    of[0] = 16384.0f * (1.0f - fx); of[1] = 16384.0f * (1.0f - fy);
    ((uint32_t *)of)[2] = vu_batch_bands(n);
    ((uint32_t *)of)[3] = (uint32_t)n;
    k[0] = s_vb_su; k[1] = s_vb_sv; k[2] = 16.0f; k[3] = 16384.0f;
    b[4].lo = GIF_TAG(n, 1, 1, s_vb_prim & 0x7FF, 0, 3);
    b[4].hi = 0x512;                                      /* ST, RGBAQ, XYZ2 */
    uint32_t *w = (uint32_t *)&b[5];
    *w++ = VIF_STCYCL(4, 1);                              /* one qword of each record per UNPACK */
    *w++ = VIF_UNPACK(0x6E, n, 1, VU_INPUT + 0);          /* V4-8: colours */
    memcpy(w, s_vc, 4u * n); w += n;
    *w++ = VIF_UNPACK(0x65, n, 0, VU_INPUT + 1);          /* V2-16 signed: positions */
    memcpy(w, s_vxy, 4u * n); w += n;
    *w++ = VIF_UNPACK(0x6E, n, 1, VU_INPUT + 2);          /* V4-8: texture coordinates */
    memcpy(w, s_vuv, 4u * n); w += n;
    *w++ = VIF_UNPACK(0x6D, n, 1, VU_INPUT + 3);          /* V4-16: depth, Z, fraction, ADC */
    memcpy(w, s_vex, 8u * n); w += 2 * n;
    *w++ = VIF_MSCAL(0);
    while (((uintptr_t)w & 15) != 0) *w++ = VIF_NOP;
    s_n = (int)((qword *)w - s_pkt[s_cur]);
    s_after_vu = 1;
}

/* A batch of triangles with this PRIM (FST must be 0: ST and Q) and Z
 * handling (z = zin zmul). half: 1/2 where the texture is filtered. */
static void gsb_vu_open(uint64_t prim, float zmul, float half, float su, float sv)
{
    gsb_vu_close();
    close_direct();
    s_vb = 1;
    s_vb_n = 0;
    s_vb_prim = prim; s_vb_zmul = zmul; s_vb_half = half; s_vb_su = su; s_vb_sv = sv;
}
static inline int gsb_vu_same(uint64_t prim, float zmul, float half, float su, float sv)
{
    return s_vb >= 0 && s_vb_prim == prim && s_vb_zmul == zmul && s_vb_half == half && s_vb_su == su && s_vb_sv == sv;
}

/* Keep both triangles of a quad together so shared corners can reuse
 * their packed depth, fractions and colour even at batch boundaries. */
static inline int gsb_vu_reserve(int count)
{
    if (__builtin_expect(s_vb_n + count > VU_BATCH_MAX, 0))
        gsb_vu_open(s_vb_prim, s_vb_zmul, s_vb_half, s_vb_su, s_vb_sv);
    const int first = s_vb_n;
    s_vb_n += count;
    return first;
}

/* The packed UV word has two spare bytes after texture selection.
 * Split the final GS Z between UV.z and EX.y, independent of Z format. */
static inline void gsb_vu_vertex(int i, uint32_t colour, uint32_t xy, uint32_t uv,
                                 uint32_t d, uint32_t z, uint32_t a, uint32_t frac, int suppress)
{
    s_vc[i] = (colour & 0xffffffu) | (a << 24);
    s_vxy[i] = xy;
    s_vuv[i] = (uv & 65535u) | ((z & 255u) << 16) | ((frac & 15u) << 24);
    s_vex[2*i] = d | ((z >> 8) << 16);
    s_vex[2*i+1] = (suppress ? 0x80000000u : 0u) | ((frac >> 4) & 15u);
}

static inline void gsb_vu_repeat(int dst, int src)
{
    s_vc[dst] = s_vc[src]; s_vxy[dst] = s_vxy[src]; s_vuv[dst] = s_vuv[src];
    s_vex[2*dst] = s_vex[2*src]; s_vex[2*dst+1] = s_vex[2*src+1];
}

/* The first two XYZ writes seed the strip without drawing. In triangle
 * mode the second triangle reuses the already packed middle corners. */
static inline __attribute__((always_inline)) void gsb_vu_polygon(int n, int strip, const uint32_t *cmd, int stride,
                                  int raw, int gouraud, int tex, const int *vx, const int *vy,
                                  const NativePoly *np, int zmode, int persp, const uint32_t *uv_over)
{
    const int first = gsb_vu_reserve(strip ? n : (n == 4 ? 6 : 3));
    for (int v = 0; v < n; ++v) {
        const uint32_t c = raw ? 0x808080u : (gouraud ? cmd[stride*v] : cmd[0]);
        const uint32_t a = tex ? 0x80u : 0u;
        const uint32_t xy = ((uint32_t)vx[v] & 65535u) | (uint32_t)vy[v] << 16;
        const uint32_t z = zmode ? zval_model(np->vz[v], np->zs) : 0;
        gsb_vu_vertex(first + (!strip && v == 3 ? 5 : v), c, xy, !tex ? 0 : uv_over ? uv_over[v] : cmd[stride*v+2],
                      persp ? np->vz[v] : 1, z, a, (np->fvalid >> v)&1 ? np->frac[v] : 0, strip && v < 2);
    }
    if (n == 4 && !strip) {
        gsb_vu_repeat(first+3,first+1);
        gsb_vu_repeat(first+4,first+2);
    }
}

/* a microprogram into VU1 micro memory at `at` (instructions; at boot) */
static void gsb_vu_upload_prog(const uint8_t *code, const uint8_t *end, int at)
{
    close_direct();
    while (code < end) {   /* one MPG takes 256 instructions at most */
        const int bytes = end - code > 2048 ? 2048 : (int)(end - code), dwords = bytes / 8;
        room(2 + (dwords + 1) / 2 + 1);
        qword *q = &s_pkt[s_cur][s_n];
        vif_qword(q, VIF_NOP, VIF_NOP, VIF_NOP, VIF_MPG(dwords, at));   /* (0 = 256) */
        memcpy(&q[1], code, (size_t)bytes);
        if (bytes & 15) memset((uint8_t *)&q[1] + bytes, 0, (size_t)(16 - (bytes & 15)));   /* (NOP padding) */
        s_n += 1 + (bytes + 15) / 16;
        code += bytes; at += dwords;
    }
    gsb_flush();
    gs_dma_wait();
}
static void places_none(void);                 /* (gs_samples.c) */
static void gsb_vu_upload(void)
{
    gsb_vu_upload_prog(vu1_tris_code, vu1_tris_code_end, 0);
    gsb_vu_upload_prog(vu1_far_code, vu1_far_code_end, VU_FAR_PROG);
    gsb_vu_upload_prog(vu1_mesh_code, vu1_mesh_code_end, VU_MESH_PROG);
    gsb_vu_upload_prog(vu1_land_code, vu1_land_code_end, VU_LAND_PROG);
    gsb_vu_upload_prog(vu1_clip_code, vu1_clip_code_end, VU_CLIP_PROG);
    places_none();
}
