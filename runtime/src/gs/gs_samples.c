/*
 * gs/gs_samples.c - part of the GS backend (runtime/src/gs_backend.c):
 * EDGE SMOOTHING, the 3D world drawn two or four times, a part of a pixel
 * apart, and averaged.
 *
 * The GS's own antialiasing (AA1) blends a polygon's edge with whatever was
 * drawn before it, so it needs everything sorted and shows dark seams between
 * neighbours (docs/ENHANCEMENTS.md). What a PS2 has to spare is fill rate and
 * VU1's time, and what it has not is the EE's. So the EE makes the world once.
 * Its packets stay in memory, and when the HUD begins they are queued again,
 * with the drawing offset moved a part of a pixel: the GS samples edges,
 * thin things and textures (which mostly have no smaller levels) at other
 * places. Between the passes a short packet adds the picture just drawn to a
 * third buffer, W; after the last one the average goes back into the target,
 * and the HUD is drawn over it once, as sharp as ever.
 *
 *   world | T to W | world, moved | W and T to T | HUD                 (2X)
 *   world | T to W | world | T into W | world | T into W | world | ... (4X)
 *
 * What makes the same packets draw the same thing again:
 *  - they begin with nothing taken for granted (gsb_world_begin: every
 *    register shadow and what VU1's memory holds is forgotten first);
 *  - GS memory is as it was when they began. A texture or a palette read by
 *    the world and replaced later in the same world would be the new one from
 *    the start the second time. Slots go by age, so it hardly happens, but
 *    whoever overwrites one asks world_reuses(), and then this picture is
 *    drawn once;
 *  - the packets and what they read in place stay as they are until the last
 *    pass has gone: their buffers and arenas are given the last pass's number.
 *
 * W takes 80 pages. The 480-line map has 21 or 24 texture slots
 * with sampling enabled. The other modes omit W.
 */
uint32_t g_samples_pictures, g_samples_spoiled[4], g_samples_late, g_samples_held;    /* (heartbeat) */

/* the passes' places, 1/16 pixel: every one another row and another column */
static const uint8_t k_places[2][4][2] = { { { 0, 0 }, { 8, 8 } }, { { 0, 4 }, { 4, 12 }, { 8, 0 }, { 12, 8 } } };
#ifdef HOST_GS
int g_samples_test;                     /* (flight_passes.py: every pass in the same place) */
#endif
static inline uint64_t world_place(int n, int pass)
{
#ifdef HOST_GS
    if (g_samples_test) return 0;
#endif
    const uint8_t *p = k_places[n > 2][pass];
    return (uint64_t)p[0] | (uint64_t)p[1] << 32;    /* (added to XYOFFSET: the picture moves up and left, and stays whole at 0, 0) */
}

/* The short packets, made once for a target and its size: what each adds. */
#define SIDE_QW 80
enum { SIDES = 5 };
static qword s_side[2][SIDES][SIDE_QW] __attribute__((aligned(64)));
static int s_side_n[2][SIDES];
static struct { int fbp, w, h, fbw, psm; } s_side_for[2];

#ifdef HOST_GS
#define UNCACHED(p) (p)
#else
#define UNCACHED(p) ((__typeof__(p))(((uintptr_t)(p) & 0x1FFFFFFFu) | 0x20000000u))
#endif

/* page src over page dst, w x h: at fix / 128, or 128: a copy. A 16-bit
 * buffer cuts what does not fit in its five bits a colour, so averages would
 * all come out a little dark: 3 of a step's 8 are added first (a dither matrix
 * of nothing but 3, the most it can hold), and the shares are such that no
 * average lies right between two steps. What is the same in every pass stays
 * the same. */
static int side_packet(qword *at, int src, int dst, int fbw, int psm, int w, int h, int fix)
{
    volatile qword *const q = UNCACHED(at);
    int n = 3;                                  /* (the DMA tag, the VIF codes, the GIF tag) */
#define SIDE(reg, val) do { q[n].lo = (val); q[n].hi = (reg); ++n; } while (0)
    SIDE(GS_REG_TEXFLUSH, 0);
    SIDE(GS_REG_FRAME_2, GS_SET_FRAME(dst, fbw, psm, 0x80000000u));      /* (the mask bits stay the picture's) */
    SIDE(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, Z_PSM, 1));
    SIDE(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    SIDE(GS_REG_FBA_2, 0);
    SIDE(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(0, 0));
    SIDE(GS_REG_SCISSOR_2, GS_SET_SCISSOR(0, w - 1, 0, h - 1));
    SIDE(GS_REG_TEX0_2, GS_SET_TEX0(src * 32, fbw, psm, 10, 10, 0, 1, 0, 0, 0, 0, 0));
    SIDE(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
    SIDE(GS_REG_CLAMP_2, GS_SET_CLAMP(0, 0, 0, 0, 0, 0));
    SIDE(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 2, 1, fix));                  /* (Cs - Cd) x fix / 128 + Cd */
    SIDE(GS_REG_PABE, 0);
    SIDE(GS_REG_DTHE, fix < 128);
    SIDE(GS_REG_DIMX, GS_SET_DIMX(3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3));
    SIDE(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
    SIDE(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, fix < 128, 0, 1, 1, 0));    /* sprite, textured (UV), context 2 */
    for (int x = 0; x < w; x += 64) {                                     /* (columns a page wide) */
        const int x1 = x + 64 < w ? x + 64 : w;
        SIDE(GS_REG_UV, GS_SET_UV(x << 4, 0));
        SIDE(GS_REG_XYZ2, GS_SET_XYZ(x << 4, 0, 0));
        SIDE(GS_REG_UV, GS_SET_UV(x1 << 4, h << 4));
        SIDE(GS_REG_XYZ2, GS_SET_XYZ(x1 << 4, h << 4, 0));
    }
    SIDE(GS_REG_TEXFLUSH, 0);
    SIDE(GS_REG_DTHE, 0);
    SIDE(GS_REG_DIMX, K_DIMX);
#undef SIDE
    if (n > SIDE_QW) rt_fatal("gs: a pass's packet of %d qwords", n);
    q[0].lo = DMA_TAG(DMA_END, n - 1, 0);
    q[0].hi = 0;
    q[1].lo = 0;                                                          /* (after VU1 and its last kick) */
    q[1].hi = (uint64_t)VIF_FLUSH | (uint64_t)VIF_DIRECT(n - 2) << 32;
    q[2].lo = GIF_TAG(n - 3, 1, 0, 0, 0, 1);
    q[2].hi = GIF_AD;
    __asm__ volatile("" : : : "memory");
    return n;
}

static void sides_make(int t, int samples)
{
    const HiresTarget *h = &s_hr[t];
    const int w = sxp(h->w), rows = syp(h->h) < 480 ? syp(h->h) : 480, page = s_map.samples;
    const int fbp = h->fbp | samples << 16, fbw = target_fbw(), psm = T_PSM;
    if (s_side_for[t].fbp == fbp && s_side_for[t].w == w && s_side_for[t].h == rows && s_side_for[t].fbw == fbw && s_side_for[t].psm == psm) return;
    gs_dma_wait();                              /* (a picture on its way may still read them) */
    s_side_for[t].fbp = fbp; s_side_for[t].w = w; s_side_for[t].h = rows; s_side_for[t].fbw = fbw; s_side_for[t].psm = psm;
    /* the first pass: a copy; then each one's share of W; last W's of the picture (about 1/2, 1/3; 1/2 and 3/4) */
    static const uint8_t k_share[4] = { 128, 80, 43, 0 };
    for (int p = 0; p < samples; ++p)
        s_side_n[t][p] = p == samples - 1 ? side_packet(s_side[t][p], page, h->fbp, fbw, psm, w, rows, samples == 2 ? 80 : 96)
                                          : side_packet(s_side[t][p], h->fbp, page, fbw, psm, w, rows, k_share[p]);
}

/* ---- is there time ----
 * Four pictures with the passes shown later than they should be, and they
 * stay away for a second or two, twice as long each time it happens again.
 * (Test builds are slow, and what they draw must not depend on it.) */
static int s_samples_hold, s_samples_pause = 60, s_samples_lates, s_samples_good, s_samples_drawn;
static int samples_wanted(void) { return s_map.samples && !s_hr_off && g_gs_samples > 1 && !s_samples_hold; }
/* a picture is shown, so many fields behind: it was late if that is more than before */
static void samples_shown(int behind)
{
    static int was;
    const int late = behind > was;
    was = behind > 0 ? behind : 0;
#ifndef AC3_TEST_SCRIPT
    if (s_samples_hold) { if (s_samples_drawn) { --s_samples_hold; ++g_samples_held; } }
    else if (s_samples_drawn && late) {
        s_samples_good = 0;
        ++g_samples_late;
        if (++s_samples_lates == 4) {
            s_samples_lates = 0;
            s_samples_hold = s_samples_pause;
            if (s_samples_pause < 960) s_samples_pause *= 2;
        }
    } else if (s_samples_drawn && ++s_samples_good >= 300) {
        s_samples_good = s_samples_lates = 0;
        if (s_samples_pause > 60) s_samples_pause /= 2;
    }
#endif
    s_samples_drawn = 0;
}

/* A picture with a 3D world begins (gpu.c, before its draw environment
 * clears anything): from here on its packets are kept. */
void gsb_world_begin(void)
{
    ep_stats.cloud_pending = 0;
    s_world.state = 0;
    s_samples_drawn = 1;                        /* (a world, however often) */
    if (!samples_wanted()) return;
    const int n = g_gs_samples;
    gsb_flush();
#ifdef AC3_NATIVE_PS2
    const uint32_t start = prof_now();
#endif
    vif1_submit_wait(s_moves[s_moves_at ^ 1].last, 0);      /* (the world before the last: its place is taken now) */
#ifdef AC3_NATIVE_PS2
    ep_stats.world_wait += prof_now() - start;
#endif
    state_forget();
    s_texclut = ~0ull;
    s_texa = ~0ull; texa_fade(0);
    s_far_material_qw = 0;
    s_detail_valid = 0;
    memset(s_img_read, 0, sizeof s_img_read);
    s_world.samples = n;
    s_world.packets = s_world.offsets = 0;
    s_world.arenas = s_world.fog_sets = 0;
    s_world.clock = s_use_clock;
    s_world.state = 1;
}

/* The world's last primitive is written: the other passes, and the average.
 * What follows is drawn on it. */
void gsb_world_again(void)
{
    if (s_world.state<0) ++ep_stats.replay_skips;
    if (s_world.state <= 0) { s_world.state = 0; return; }
    gsb_flush();
    const int t = s_hr_draw >= 0 ? s_hr_draw : s_hr_cur, n = s_world.samples;
    if (s_world.state != 1 || t < 0 || !s_world.offsets) {
        ++ep_stats.replay_skips;
        s_world.state = 0;
        return;
    }
    s_world.state = 0;
    sides_make(t, n);
    /* Count repeated packet storage only. REF payloads remain live and
     * the per-pass setup packets are deliberately excluded. */
    ++ep_stats.replay_worlds;
    ep_stats.replay_packets+=s_world.packets*(n-1);
    ep_stats.replay_ref+=s_world.arenas!=0;
    for (int k=0; k<s_world.packets; ++k)
        ep_stats.replay_qw+=(unsigned)s_world.qwords[k]*(n-1);
    s_moves_at ^= 1;
    s_moves[s_moves_at].samples = n;
    s_moves[s_moves_at].offsets = s_world.offsets;
    for (int k = 0; k < s_world.offsets; ++k) {
        s_moves[s_moves_at].at[k] = s_world.at[k];
        s_moves[s_moves_at].offset[k] = s_world.offset[k];
    }
    for (int p = 0; p < n; ++p) {
        if (p) for (int k = 0; k < s_world.packets; ++k)
            queue_packet(s_pkt_memory[s_world.buffer[k]], s_world.qwords[k], k ? 0 : p | s_moves_at << 8);
        queue_packet(s_side[t][p], s_side_n[t][p], 0);
    }
    s_moves[s_moves_at].last = s_sent;
    for (int k = 0; k < s_world.packets; ++k) s_pkt_seq[s_world.buffer[k]] = s_sent;
    for (int i = 0; i < 8; ++i) if (s_world.arenas >> i & 1) s_ref_seq[i] = s_sent;
    s_ref_reading |= s_world.arenas;
    s_dma_busy = 1;
    s_stream_finished = 0;
    s_after_vu = 0;
    state_forget();
    s_texclut = ~0ull;
    s_texa = ~0ull; texa_fade(0);
    s_detail_valid = 0;
    ep_stats.cloud_replayed += ep_stats.cloud_pending * (unsigned)(n-1);
    ++g_samples_pictures;
}
