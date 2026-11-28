/*
 * gs/gs_hires.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * 2x rendering: the display buffers' twins drawn through context 2, scaled
 * into and out of the 1x mirror when the game reads or writes them.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
#ifdef AC3_GS_HIRES
static inline uint64_t xyz_2x(uint64_t v)
{
    uint64_t x = v & 0xFFFF, y = (v >> 16) & 0xFFFF;
    x = (2 * x - (1024 << 4)) & 0xFFFF;
    y = (2 * y - (1024 << 4)) & 0xFFFF;
    return (v & ~0xFFFFFFFFull) | (y << 16) | x;
}

/* Context 2 now draws into target t (frame, offset, scissor). */
static void hires_bind(int t, int cx0, int cy0, int cx1, int cy1)
{
    const HiresTarget *h = &s_hr[t];
    if (s_hr_cur != t) {
        s_hr_cur = t;
        ad(GS_REG_FRAME_2, GS_SET_FRAME(h->fbp, 10, GS_PSM_16, 0));
        ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET((1024 + 2 * h->x) << 4, (1024 + 2 * h->y) << 4));
        s_scissor2 = ~0ull;
    }
    int x0 = 2 * (cx0 - h->x), x1 = 2 * (cx1 - h->x) + 1, y0 = 2 * (cy0 - h->y), y1 = 2 * (cy1 - h->y) + 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > 2 * h->w - 1) x1 = 2 * h->w - 1;
    if (y1 > 2 * h->h - 1) y1 = 2 * h->h - 1;
    uint64_t sc = GS_SET_SCISSOR(x0, x1, y0, y1);
    if (sc != s_scissor2) { s_scissor2 = sc; ad(GS_REG_SCISSOR_2, sc); }
}

static int hires_target_of(int x0, int y0, int x1, int y1)
{
    for (int t = 0; t < 2; t++) {
        const HiresTarget *h = &s_hr[t];
        if (h->valid && !s_hr_off && x0 >= h->x && y0 >= h->y && x1 < h->x + h->w && y1 < h->y + h->h) return t;
    }
    return -1;
}

/* Draw state for a primitive with this clip rect (s_hr_draw: -1 = no twin). */
static void hires_select(int cx0, int cy0, int cx1, int cy1)
{
    s_hr_draw = hires_target_of(cx0, cy0, cx1, cy1);
    if (s_hr_draw >= 0) hires_bind(s_hr_draw, cx0, cy0, cx1, cy1);
}

/* Turns the primitive written since (buf, start) into a context 2 draw at 2x:
 * it is drawn only into the twin, and the twin's region of the 1x mirror is
 * stale until something reads it (hires_sync_mirror). */
static void hires_dup(int buf, int start)
{
    if (s_hr_draw < 0 || buf != s_cur || start > s_n || (s_tag >= start)) return;
    for (int i = start; i < s_n; i++) {
        qword *q = &s_pkt[s_cur][i];
        uint64_t reg = q->hi & 0xFF;
        if (reg == GS_REG_PRIM) q->lo |= 1ull << 9;                       /* CTXT = 2 */
        else if (reg == GS_REG_XYZ2 || reg == GS_REG_XYZ3) q->lo = xyz_2x(q->lo);
    }
    s_hr[s_hr_draw].stale = 1;
}

/* Brings the 1x mirror up to date where (x, y, w, h) overlaps a stale twin:
 * the twin scaled down by 2 into it. Needed before the region is used as a
 * texture, copied, read back by the EE, shown 1x or drawn into at 1x. */
static uint64_t s_tex1_dummy;
static void hires_sync_mirror(int x, int y, int w, int h)
{
    ZONE(Z_G_SYNC);
    for (int t = 0; t < 2; t++) {
        HiresTarget *r = &s_hr[t];
        if (!r->valid || !r->stale || x >= r->x + r->w || r->x >= x + w || y >= r->y + r->h || r->y >= y + h) continue;
        r->stale = 0;
        ad(GS_REG_TEXFLUSH, 0);
        ad(GS_REG_SCISSOR_1, GS_SET_SCISSOR(r->x, r->x + r->w - 1, r->y, r->y + r->h - 1));
        ad(GS_REG_TEX0_1, GS_SET_TEX0(r->fbp * 32, 10, GS_PSM_16, 10, 9, 1, 1, 0, 0, 0, 0, 0));
        ad(GS_REG_CLAMP_1, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
        ad(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
        ad(GS_REG_FBA_1, 0);
        ad(GS_REG_PABE, 0);
        ad(GS_REG_DTHE, 0);
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
        ad(GS_REG_UV, GS_SET_UV(0, 0));
        ad(GS_REG_XYZ2, GS_SET_XYZ((r->x + 1024) << 4, (r->y + 1024) << 4, 0));
        ad(GS_REG_UV, GS_SET_UV((2 * r->w) << 4, (2 * r->h) << 4));
        ad(GS_REG_XYZ2, GS_SET_XYZ((r->x + r->w + 1024) << 4, (r->y + r->h + 1024) << 4, 0));
        tiles_rect(r->x, r->y, r->w, r->h, tile_gs_draw, NULL);
        /* context 1 state is unknown now: re-emit everything next time */
        s_tex0 = s_clamp = s_test = s_alpha = s_scissor = ~0ull;
        s_fba = s_dthe = s_pabe = -1;
        (void)s_tex1_dummy;
    }
}

/* Scales a mirror rectangle into every twin it touches (after uploads and
 * copies, which only the 1x mirror received). */
static void hires_resolve(int x, int y, int w, int h)
{
    int any = 0;
    for (int t = 0; t < 2; t++) {
        const HiresTarget *r = &s_hr[t];
        if (!r->valid || s_hr_off) continue;
        int x0 = x > r->x ? x : r->x, y0 = y > r->y ? y : r->y;
        int x1 = (x + w < r->x + r->w ? x + w : r->x + r->w), y1 = (y + h < r->y + r->h ? y + h : r->y + r->h);
        if (x1 <= x0 || y1 <= y0) continue;
        if (!any) {
            z_apply(0);                              /* (no Z write for the scaled copy) */
            ad(GS_REG_TEXFLUSH, 0);
            ad(GS_REG_TEX0_2, GS_SET_TEX0(MIRROR_FBP * 32, 16, GS_PSM_16, 10, 9, 1, 1, 0, 0, 0, 0, 0));
            ad(GS_REG_CLAMP_2, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
            ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
            ad(GS_REG_FBA_2, 0);
            any = 1;
        }
        hires_bind(t, r->x, r->y, r->x + r->w - 1, r->y + r->h - 1);
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
        ad(GS_REG_UV, GS_SET_UV(x0 << 4, y0 << 4));
        ad(GS_REG_XYZ2, xyz_2x(GS_SET_XYZ((x0 + 1024) << 4, (y0 + 1024) << 4, 0)));
        ad(GS_REG_UV, GS_SET_UV(x1 << 4, y1 << 4));
        ad(GS_REG_XYZ2, xyz_2x(GS_SET_XYZ((x1 + 1024) << 4, (y1 + 1024) << 4, 0)));
    }
    if (any) {   /* context 2 follows context 1's state again */
        if (s_tex0 != ~0ull) ad(GS_REG_TEX0_2, s_tex0);
        if (s_clamp != ~0ull) ad(GS_REG_CLAMP_2, s_clamp);
        if (s_fba >= 0) ad(GS_REG_FBA_2, (uint64_t)s_fba);
        s_zmode_cur = -1;                            /* TEST_2 and ZBUF_2 again at the next draw */
        z_apply(0);
        s_hr_draw = -1;
    }
}
/* Clears the Z buffer to the far value for a new frame of the 3D world (a
 * sprite over a 2x target with the colour masked off). */
void gsb_z_frame(void)
{
    extern int g_gs_zbuffer;
    if (!g_gs_zbuffer) return;
    int t = s_hr[0].valid ? 0 : s_hr[1].valid ? 1 : -1;
    if (t < 0 || s_hr_off) return;
    const HiresTarget *r = &s_hr[t];
    hires_bind(t, r->x, r->y, r->x + r->w - 1, r->y + r->h - 1);
    ad(GS_REG_FRAME_2, GS_SET_FRAME(r->fbp, 10, GS_PSM_16, 0xFFFFFFFFu));
    ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, 2, 0));
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 1, 1, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, 0, 0));
    ad(GS_REG_XYZ2, xyz_2x(GS_SET_XYZ((r->x + 1024) << 4, (r->y + 1024) << 4, 0)));
    ad(GS_REG_XYZ2, xyz_2x(GS_SET_XYZ((r->x + r->w + 1024) << 4, (r->y + r->h + 1024) << 4, 0)));
    s_hr_cur = -1;                                   /* FRAME_2 unmasked again at the next bind */
    s_zmode_cur = -1;
    z_apply(0);
}

int g_gs_zbuffer = 1;                                /* setting: 0 keeps the PS1's ordering only */
int g_gs_hires = 1;                                  /* setting: 0 shows the PS1 framebuffers at 1x */
int g_gs_filter;                                     /* FILTERING setting: bilinear for the ground */
static uint64_t s_tex1_2 = ~0ull;
/* Bilinear filtering for the native polygons (terrain, far terrain: no
 * transparent texels). Sprites and models stay sharp: filtering their
 * transparent (black) texels would draw dark fringes. */
void gsb_set_filter(int on)
{
    const int lin = on && g_gs_filter && !s_hr_off;
    set_reg(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, lin, lin, 0, 0, 0), &s_tex1_2);
}
void gsb_set_world_z(int on) { s_world_z = on && g_gs_zbuffer && !s_hr_off; }
int gsb_world_z(void) { return s_world_z; }

#define HIRES_BEGIN int hr_buf = s_cur, hr_start = s_n
#define HIRES_END() hires_dup(hr_buf, hr_start)
#else
int g_gs_zbuffer, g_gs_hires, g_gs_filter;
void gsb_set_filter(int on) { (void)on; }
void gsb_z_frame(void) {}
void gsb_set_world_z(int on) { (void)on; }
int gsb_world_z(void) { return 0; }
#define HIRES_BEGIN do { } while (0)
#define HIRES_END() do { } while (0)
#endif

/* Sub-pixel vertex fractions from the GTE (game/platform/gte.c in the native
 * build); none elsewhere. */
__attribute__((weak)) int subpixel_lookup(uint32_t xy, int *fx, int *fy) { (void)xy; (void)fx; (void)fy; return 0; }
__attribute__((weak)) int gte_packet_frac(uint32_t cmd_addr, int i, int *fx, int *fy) { (void)cmd_addr; (void)i; (void)fx; (void)fy; return 0; }
extern uint32_t g_gpu_cmd_addr;

