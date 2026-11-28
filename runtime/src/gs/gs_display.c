/*
 * gs/gs_display.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Display: presenting a framebuffer, vsync, FMV upload, GS -> EE readback,
 * initialisation.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* ---- display ---- */
static int s_crt_mode = -1;                 /* 0 = 240p, 1 = 480i */

/* Pacing: a VSync interrupt counts real frames; each present advances the guest
 * frame count. We wait only while the guest is ahead of real time, so a frame
 * that overruns is made up by the next light one (the game runs at 30 fps:
 * heavy and light guest frames alternate). More than two frames behind, the
 * baseline resets instead of fast-forwarding. */
static volatile uint32_t s_vsyncs;
static uint32_t s_presented;

static int vsync_handler(int cause)
{
    (void)cause;
    s_vsyncs++;
    ExitHandler();
    return 0;
}

extern int g_behind;
static void wait_vsync(void)
{
    s_presented++;
    int32_t ahead = (int32_t)(s_presented - s_vsyncs);
    g_behind = ahead < -1;                              /* SPU drops to linear interpolation */
    if (ahead < -6) s_presented = s_vsyncs;            /* far behind (>100 ms): don't try to catch up */
    while ((int32_t)(s_presented - s_vsyncs) > 0) { }
}

static void fmv_upload(int x0, int y0, int w, int h)
{
    /* 24-bit display: R,G,B bytes packed in the PS1 VRAM rows; PSMCT24 takes the same order */
    int row_bytes = w * 3;
    int rows_per = (PKT_QW / 2) * 16 / row_bytes;
    for (int r = 0; r < h; ) {
        int rh = h - r < rows_per ? h - r : rows_per;
        int bytes = row_bytes * rh;
        int qw = (bytes + 15) / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, FMV_FBP * 32, 10, GS_PSM_24), 0, r, w, rh, qw);
        uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
        for (int j = 0; j < rh; j++) {
            const uint8_t *row = (const uint8_t *)&g_vram[((y0 + r + j) & 511) * 1024];
            int start = x0 * 2;
            if (start + row_bytes <= 2048) memcpy(d, row + start, (size_t)row_bytes);
            else for (int b = 0; b < row_bytes; b++) d[b] = row[(start + b) & 2047];
            d += row_bytes;
        }
        s_n += qw;
        r += rh;
    }
}

/* ---- GS -> EE readback ----
 * Copies a rectangle of the mirror back into the EE VRAM copy (local->host
 * transfer through the VIF1 FIFO). Used when the display switches to 24-bit:
 * that path shows the EE copy, which misses what only the GS drew before. */
#define VIF1_STAT ((volatile uint32_t *)0x10003C00)
static qword s_rb[64 * 64 * 2 / 16] __attribute__((aligned(64)));

static void readback_tile(int t)
{
    int x = (t % 16) * 64, y = (t / 16) * 64;
#ifdef AC3_GS_HIRES
    hires_sync_mirror(x, y, 64, 64);
#endif
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    *GS_REG_CSR = 2;                                        /* clear FINISH */
    ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(MIRROR_FBP * 32, 16, GS_PSM_16, 0, 0, 0));
    ad(GS_REG_TRXPOS, GS_SET_TRXPOS(x, y, 0, 0, 0));
    ad(GS_REG_TRXREG, GS_SET_TRXREG(64, 64));
    ad(GS_REG_FINISH, 0);
    ad(GS_REG_TRXDIR, GS_SET_TRXDIR(1));
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    while (!(*GS_REG_CSR & 2)) { }                          /* GS done with everything before */
    while (*VIF1_STAT & 0x1F000000u) { }                    /* VIF1 FIFO empty */
    *VIF1_STAT = 1u << 23;                                  /* FDR: VIF1 FIFO GS -> memory */
    *GS_REG_BUSDIR = GS_SET_BUSDIR(1);
    FlushCache(0);
    dma_channel_receive_normal(DMA_CHANNEL_VIF1, s_rb, (int)sizeof s_rb, 0, 0);   /* size in bytes here */
    dma_channel_wait(DMA_CHANNEL_VIF1, 0);
    __asm__ volatile("sync.l");
    *VIF1_STAT = 0;
    *GS_REG_BUSDIR = GS_SET_BUSDIR(0);
    *GS_REG_CSR = 2;
    const uint16_t *src = (const uint16_t *)((uintptr_t)s_rb | 0x20000000u);   /* uncached view */
    for (int j = 0; j < 64; j++) memcpy(&g_vram[(y + j) * 1024 + x], &src[j * 64], 128);
    s_tile_gs[t] = 0;
    g_gs_readbacks++;
}

/* Bring the EE copy of a VRAM rectangle up to date with the GS. */
int gsb_sync_ee(int x, int y, int w, int h)
{
    int n = 0;
    for (int ty = 0; ty < 8; ty++)
        for (int tx = 0; tx < 16; tx++) {
            int t = ty * 16 + tx;
            if (!s_tile_gs[t]) continue;
            int bx = tx * 64, by = ty * 64;
            /* rectangle overlap, with wrap-around taken as covering everything */
            int ox = (x + w > 1024) || (bx < x + w && bx + 64 > x);
            int oy = (y + h > 512) || (by < y + h && by + 64 > y);
            if (ox && oy) { readback_tile(t); n++; }
        }
    return n;
}

void gsb_present(uint32_t disp_start, uint32_t disp_mode, int disp_off)
{
    ZONE(Z_PRESENT);
    static const int widths[4] = { 256, 320, 512, 640 };
    int w = (disp_mode & 0x40) ? 368 : widths[disp_mode & 3];
    int interlaced = (disp_mode & 0x24) == 0x24;
    int h = interlaced ? 480 : 240;
    int x0 = (int)(disp_start & 0x3FF), y0 = (int)((disp_start >> 10) & 0x1FF);
    int depth24 = (disp_mode & 0x10) != 0;

    uint32_t t0 = prof_now();
#ifdef AC3_GS_HIRES
    if (depth24 || !g_gs_hires || w > 320 || h > 240)   /* shown 1x: the mirror must be current */
        hires_sync_mirror(0, 0, 1024, 512);
#endif
    if (depth24 && !disp_off) gsb_sync_ee(x0, y0, (w * 3 + 1) / 2, h);   /* only GS-only (stale) tiles */
    if (depth24 && !disp_off) fmv_upload(x0, y0, w, h);
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    prof_add(PROF_PRESENT, t0);

    uint32_t t1 = prof_now();
    wait_vsync();
    prof_add(PROF_VSYNC_WAIT, t1);

#ifdef AC3_GS_HIRES
    /* 2x display: a 16-bit 320x240 (or smaller) framebuffer is shown from its
     * twin; a framebuffer seen for the first time gets one (filled from the
     * mirror). 24-bit screens (movies) use the twins' pages: they are dropped,
     * and so are the twins when the setting is off (the mirror is current). */
    int hr = -1;
    if (depth24 || !g_gs_hires) {
        s_hr_off = 1;
        s_hr[0].valid = s_hr[1].valid = 0;
        s_hr_cur = -1;
    } else if (w <= 320 && h <= 240 && !disp_off) {
        s_hr_off = 0;
        for (int t = 0; t < 2; t++)
            if (s_hr[t].valid && s_hr[t].x == x0 && s_hr[t].y == y0 && s_hr[t].w == w && s_hr[t].h == h) hr = t;
        if (hr < 0) {
            static int s_hr_last;
            hr = !s_hr[0].valid ? 0 : !s_hr[1].valid ? 1 : 1 - s_hr_last;
            s_hr[hr] = (HiresTarget){ 1, x0, y0, w, h, hr ? HIRES_FBP1 : HIRES_FBP0 };
            if (s_hr_cur == hr) s_hr_cur = -1;
            hires_resolve(x0, y0, w, h);
            gsb_flush();
            dma_channel_wait(DMA_CHANNEL_GIF, 0);
            s_dma_busy = 0;
            s_hr_last = hr;
        }
    }
    if (hr >= 0) {
        /* VIDEO OUTPUT setting: 480p (component/D-terminal: every line every
         * frame) or NTSC 480i */
        const int crt = g_gs_480p ? 3 : 2;
        if (s_crt_mode != crt) {
            s_crt_mode = crt;
            if (crt == 3) SetGsCrt(0, 0x50, 0);                     /* 480p (DTV) */
            else SetGsCrt(1, 2, 0);                                 /* NTSC interlaced, as the 480-line PS1 modes (all 480 lines) */
        }
        *GS_REG_PMODE = GS_SET_PMODE(1, 0, 1, 0, 0, 0xFF);
        *GS_REG_DISPFB1 = GS_SET_DISPFB(s_hr[hr].fbp, 10, GS_PSM_16, 0, 0);
        if (crt == 3) {   /* 27 MHz: two clocks per pixel, 640 wide */
            const int magh3 = (1280 + w) / (2 * w) - 1;
            *GS_REG_DISPLAY1 = GS_SET_DISPLAY(290, 35, magh3, 0, 2 * w * (magh3 + 1) - 1, 2 * h - 1);
        } else {
            const int magh2 = (2560 + w) / (2 * w) - 1;
            *GS_REG_DISPLAY1 = GS_SET_DISPLAY(652, 50, magh2, 0, 2 * w * (magh2 + 1) - 1, 2 * h - 1);
        }
        *GS_REG_BGCOLOR = GS_SET_BGCOLOR(0, 0, 0);
        return;
    }
#endif
    if (interlaced != s_crt_mode) {
        s_crt_mode = interlaced;
        SetGsCrt(interlaced ? 1 : 0, 2, interlaced ? 0 : 0);       /* NTSC; FIELD mode when interlaced */
    }
    int magh = (2560 + w / 2) / w - 1;
    uint64_t dispfb = depth24 ? GS_SET_DISPFB(FMV_FBP, 10, GS_PSM_24, 0, 0)
                              : GS_SET_DISPFB(MIRROR_FBP, 16, GS_PSM_16, x0, y0);
    *GS_REG_PMODE = GS_SET_PMODE(disp_off ? 0 : 1, 0, 1, 0, 0, 0xFF);
    *GS_REG_DISPFB1 = dispfb;
    *GS_REG_DISPLAY1 = GS_SET_DISPLAY(652, interlaced ? 50 : 25, magh, 0, w * (magh + 1) - 1, h - 1);
    *GS_REG_BGCOLOR = GS_SET_BGCOLOR(0, 0, 0);
}

int gsb_init(void)
{
    AddIntcHandler(INTC_VBLANK_S, vsync_handler, 0);
    EnableIntc(INTC_VBLANK_S);
    dma_channel_initialize(DMA_CHANNEL_GIF, NULL, 0);
    dma_channel_fast_waits(DMA_CHANNEL_GIF);
    dma_channel_initialize(DMA_CHANNEL_VIF1, NULL, 0);
    *GS_REG_CSR = GS_SET_CSR(0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0);     /* reset */
    __asm__ volatile("sync.p");
    *GS_REG_CSR = 0;
    SetGsCrt(0, 2, 0);
    s_crt_mode = 0;
    s_tag = -1;
    /* fixed state */
    ad(GS_REG_FRAME_1, GS_SET_FRAME(MIRROR_FBP, 16, GS_PSM_16, 0));
    ad(GS_REG_ZBUF_1, GS_SET_ZBUF(0, 0, 1));
#ifdef AC3_GS_HIRES
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(0, 0, 1));
    ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
#ifdef AC3_GS_HIRES
    s_tex1_2 = GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
#endif
    ad(GS_REG_FRAME_2, GS_SET_FRAME(HIRES_FBP0, 10, GS_PSM_16, 0));
#endif
    ad(GS_REG_XYOFFSET_1, GS_SET_XYOFFSET(1024 << 4, 1024 << 4));
    ad(GS_REG_PRMODECONT, 1);
    ad(GS_REG_COLCLAMP, 1);
    ad(GS_REG_TEX1_1, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));        /* nearest */
    ad(GS_REG_TEXA, GS_SET_TEXA(0x40, 1, 0x80));                 /* AEM: black with A=0 -> alpha 0 */
    ad(GS_REG_DIMX, GS_SET_DIMX(4, 0, 5, 1, 2, 6, 3, 7, 5, 1, 4, 0, 3, 7, 2, 6));   /* PS1 matrix, 3-bit signed */
    /* clear the whole mirror */
    gsb_fill(0, 0, 1024, 512, 0);
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    {   /* readback self-test on tile 127 (bottom-right corner, unused at boot) */
        for (int j = 0; j < 64; j++) for (int i = 0; i < 64; i++) g_vram[(448 + j) * 1024 + 960 + i] = (uint16_t)(j * 64 + i + 1);
        gsb_upload(960, 448, 64, 64);
        for (int j = 0; j < 64; j++) for (int i = 0; i < 64; i++) g_vram[(448 + j) * 1024 + 960 + i] = 0;
        readback_tile(127);
        int ok = 0, first_bad = -1;
        for (int k = 0; k < 4096; k++) { if (g_vram[(448 + k / 64) * 1024 + 960 + k % 64] == (uint16_t)(k + 1)) ok++; else if (first_bad < 0) first_bad = k; }
        rt_log("gs: readback self-test: %d/4096 ok, first bad %d (got %04X)\n", ok, first_bad,
               first_bad >= 0 ? g_vram[(448 + first_bad / 64) * 1024 + 960 + first_bad % 64] : 0);
        for (int j = 0; j < 64; j++) for (int i = 0; i < 64; i++) g_vram[(448 + j) * 1024 + 960 + i] = 0;
        gsb_upload(960, 448, 64, 64);
        g_gs_readbacks = 0;
    }
    rt_log("gs: native backend: mirror CT16 1024x512 @page %d, FMV CT24 @page %d, %d texture slots%s\n",
           MIRROR_FBP, FMV_FBP, TEXC_SLOTS,
#ifdef AC3_GS_HIRES
           ", 2x display targets @pages 128/208"
#else
           ""
#endif
           );
    return 0;
}

