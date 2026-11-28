/*
 * gs/gs_vu1.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * VU1 batches: triangles handed to the VU1 microprogram vu1_tris
 * (runtime/src/vu/vu1_tris.vsm), which scales the vertices into the bound
 * target, computes Z and the perspective-correct S, T, Q, and kicks the GS
 * packet itself (PATH1). The EE only writes three qwords per vertex.
 *
 * A batch is one segment of the VIF1 stream (gs_core.c):
 *   FLUSH, STCYCL 1 1, UNPACK V4-32 to VU1 address 0
 *   scale, offset, GIF tag, vertices (3 qwords each)
 *   MSCAL 0
 * Batches use one VU1 buffer: the FLUSH waits for the previous batch's
 * program and kick. Any register write (A+D) ends the open batch, so the
 * GS sees everything in the order it was written.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
#define VU_BATCH_MAX 84                       /* vertices: 3 + 3 * 84 = 255 qwords, one UNPACK */
static int s_vb = -1;                         /* index of the open batch's VIF header, -1 = none */
static int s_vb_n;                            /* vertices in it */
extern const uint8_t vu1_tris_code[], vu1_tris_code_end[];
int g_gs_vu1 = 0;                             /* (development switch: 0 = EE-built packets) */

static void gsb_vu_close(void)
{
    if (s_vb < 0) return;
    qword *b = &s_pkt[s_cur][s_vb];
    if (!s_vb_n) { s_n = s_vb; s_vb = -1; return; }
    const int data = 3 + 3 * s_vb_n;
    vif_qword(&b[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(data, 0));
    ((uint32_t *)&b[2])[3] = (uint32_t)s_vb_n;            /* offset.w: the count */
    b[3].lo = (b[3].lo & ~0x7FFFull) | (uint64_t)s_vb_n;  /* GIF tag NLOOP */
    vif_qword(&s_pkt[s_cur][s_n], VIF_NOP, VIF_NOP, VIF_NOP, VIF_MSCAL(0));
    s_n++;
    s_vb = -1;
    s_after_vu = 1;
}

/* A batch of triangles with this PRIM (FST must be 0: ST and Q) and Z
 * handling (zmul, zadd: z = max(zin zmul + zadd, 0)). */
static void gsb_vu_open(uint64_t prim, float zmul, float zadd)
{
    gsb_vu_close();
    close_direct();
    room(4 + 3 * VU_BATCH_MAX + 2);
    s_vb = s_n;
    qword *b = &s_pkt[s_cur][s_n];
    float *sc = (float *)&b[1], *of = (float *)&b[2];
    const float fx = (float)s_sfx / 65536.0f, fy = (float)s_sfy / 65536.0f;
    sc[0] = fx; sc[1] = fy; sc[2] = zmul; sc[3] = 1.0f / 256.0f;
    of[0] = 16384.0f * (1.0f - fx); of[1] = 16384.0f * (1.0f - fy); of[2] = zadd; of[3] = 0.0f;
    b[3].lo = GIF_TAG(0, 1, 1, prim & 0x7FF, 0, 3);
    b[3].hi = 0x512;                                      /* ST, RGBAQ, XYZ2 */
    s_n += 4;
    s_vb_n = 0;
}

/* room for three more vertices in the open batch (a new batch with the
 * same setup when it is full); returns where they go */
static inline qword *gsb_vu_tri(void)
{
    if (__builtin_expect(s_vb_n + 3 > VU_BATCH_MAX, 0)) {
        const qword *b = &s_pkt[s_cur][s_vb];
        const float *sc = (const float *)&b[1], *of = (const float *)&b[2];
        const uint64_t prim = (b[3].lo >> 47) & 0x7FF;
        const float zmul = sc[2], zadd = of[2];
        gsb_vu_open(prim, zmul, zadd);
    }
    qword *q = &s_pkt[s_cur][s_n];
    s_n += 9;
    s_vb_n += 3;
    return q;
}

/* one vertex: texel u, v; colour; x, y in GS 12.4 units (PS1 offset 1024);
 * zin; d = depth for the perspective divide (1: affine) */
static inline void gsb_vu_vertex(qword *q, int u, int v, uint32_t r, uint32_t g, uint32_t b, uint32_t a,
                                 int x16, int y16, float zin, float d)
{
    float *t = (float *)&q[0];
    t[0] = (float)u; t[1] = (float)v; t[2] = 0.0f; t[3] = 0.0f;
    uint32_t *c = (uint32_t *)&q[1];
    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
    float *p = (float *)&q[2];
    p[0] = (float)x16; p[1] = (float)y16; p[2] = zin; p[3] = d;
}

/* the microprogram into VU1 micro memory (at boot) */
static void gsb_vu_upload(void)
{
    const int bytes = (int)(vu1_tris_code_end - vu1_tris_code), dwords = bytes / 8;
    close_direct();
    room(2 + (dwords + 1) / 2 + 1);
    qword *q = &s_pkt[s_cur][s_n];
    vif_qword(q, VIF_NOP, VIF_NOP, VIF_NOP, VIF_MPG(dwords, 0));   /* (256 instructions at most: 0 = 256) */
    memcpy(&q[1], vu1_tris_code, (size_t)bytes);
    int qw = 1 + (bytes + 15) / 16;
    if (bytes & 15) memset((uint8_t *)&q[1] + bytes, 0, (size_t)(16 - (bytes & 15)));   /* (NOP padding) */
    s_n += qw;
    gsb_flush();
    gs_dma_wait();
}
