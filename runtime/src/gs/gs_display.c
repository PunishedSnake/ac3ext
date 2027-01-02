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

/* Pacing and tear-free display changes.
 *
 * The VSync interrupt counts real fields and notes when the latest vertical
 * blank began. Each present is one guest field: it waits only while the game
 * is ahead of real time (s_due > s_vsyncs), so a field that overruns is made
 * up by the next light one, as the PS1 game expects.
 *
 * The display registers (PMODE, DISPFB1, DISPLAY1) are read by the CRTC while
 * it scans: a change in mid-field shows as a tear, two pictures with a bar
 * between them. So a change is written only inside a vertical blank: at once
 * when the current blank began less than VBLANK_WINDOW ago (the usual case:
 * the game flips right after its VSync), otherwise at the start of the next
 * one (a late frame waits at most one field). Values that do not change are
 * not written. The GS has finished the frame (FINISH) before it is shown. */
static volatile uint32_t s_vsyncs;
static volatile uint32_t s_vblank_tick;     /* COP0 Count when the latest vertical blank began */
static uint32_t s_due;
#define VBLANK_WINDOW 235000u               /* 0.8 ms: inside every mode's vertical blank (NTSC ~1.4 ms) */
#ifdef AC3_NATIVE_PS2
static int s_vblank_sampled;
#endif

#ifdef AC3_NATIVE_PS2
static void flip_now(void);
#endif
static int vsync_handler(int cause)
{
    (void)cause;
    uint32_t c;
    __asm__ volatile("mfc0 %0, $9" : "=r"(c));
    s_vblank_tick = c;
    s_vsyncs++;
#ifdef AC3_NATIVE_PS2
    if (s_flips) vif1_kick();                            /* (the GS may have finished since the last look) */
    if (s_flip_pending) flip_now();
#endif
    ExitHandler();
    return 0;
}

extern int g_behind;
static void wait_vsync(void);

/* In the vertical blank now (it began less than VBLANK_WINDOW ago)? */
static int in_vblank(void)
{
    const uint32_t field = s_vsyncs, began = s_vblank_tick;
    return field == s_vsyncs && prof_now() - began < VBLANK_WINDOW;
}

/* Launch only in the first 15 ms of a physical field, outside the
 * display window. Recheck the interrupt-owned gate inside the job. */
static inline void waited(uint32_t ticks) { hw_stats.vsync_ticks += ticks; s_idle.now += ticks; }
/* us of background work this tick may hold: half of what the last picture had
 * to spare, between least and most. (Test builds: always `steady`.) */
uint32_t display_spare(uint32_t steady, uint32_t least, uint32_t most)
{
#ifdef AC3_TEST_SCRIPT
    (void)least; (void)most;
    return steady;
#else
    (void)steady;
    const uint32_t half = s_idle.last / (2 * 295);
    return half < least ? least : half > most ? most : half;
#endif
}
static inline int flight_reserve(uint32_t start)
{
    const uint32_t age = start - s_vblank_tick;
    return age >= VBLANK_WINDOW && age < 4423680u;
}

/* Called before a visible display change: returns inside a vertical blank. */
static void to_vblank(void)
{
    if (!in_vblank()) wait_vsync();
#ifdef AC3_NATIVE_PS2
    else hw_stats.flips_in_blank++;
#endif
}

/* The display registers as last written (all ones: unknown, as after a mode change). */
static uint64_t s_pmode = ~0ull, s_dispfb = ~0ull, s_display = ~0ull;
static void display_forget(void) { s_pmode = s_dispfb = s_display = ~0ull; }
#ifdef AC3_NATIVE_PS2
static volatile struct { uint32_t last, valid, reserved, origin; } s_present;
#endif
static void display_write_fb(uint64_t dispfb)
{
    const int repeat = s_dispfb == dispfb;
    *GS_REG_DISPFB1 = s_dispfb = dispfb;
#ifdef AC3_NATIVE_PS2
    const uint32_t last = s_present.last, valid = s_present.valid, now = s_vsyncs;
    if (valid) {
        const uint32_t delta = now - last;
        ++ep_stats.fb_delta[delta < 3 ? delta : 3];
        if (!delta && repeat) ++ep_stats.fb_repeat;
    }
    ++hw_stats.fb_changes;
    if (valid && now == last) ++hw_stats.fb_same_blank;
    s_present.last = now;
    s_present.valid = 1;
#endif
}

#ifdef AC3_NATIVE_PS2
static void flight_flip_commit(int block);
static int s_flight_window, s_fenced;                   /* (a FINISH is on its way that no flip has asked for yet) */
static uint64_t s_queued_fb;                            /* what the last flip queued will show */
#endif
/* The first line of an NTSC picture. 448 lines (224 without interlace) are what
 * a television shows, from 50 (25) on; the game has 480 (240), as the PS1 had,
 * and its picture lies about the same middle: eight of its lines are lost above
 * and eight below, where it keeps nothing. Begun at 50 it lost sixteen below,
 * and with them the HUD's lower edge (the damage, the line under it). */
static int ntsc_top(int lines, int interlaced) { return interlaced ? 50 + (448 - lines) / 2 : 25 + (224 - lines) / 2; }

static void display_set(uint64_t pmode, uint64_t dispfb, uint64_t display)
{
#ifdef AC3_NATIVE_PS2
    /* (what the queue is going to show, with the screen as it is: nothing to do) */
    if (flips_open() && pmode == s_pmode && dispfb == s_queued_fb && display == s_display) return;
    if (flips_open()) flight_flip_commit(1);
#endif
    if (pmode == s_pmode && dispfb == s_dispfb && display == s_display) return;
    to_vblank();
    if (pmode != s_pmode) *GS_REG_PMODE = s_pmode = pmode;
    if (dispfb != s_dispfb) display_write_fb(dispfb);
    if (display != s_display) *GS_REG_DISPLAY1 = s_display = display;
}

#ifdef AC3_NATIVE_PS2
static uint64_t s_pending_fb;

/* the picture that waits is shown, and the packets after it may go (in the
 * vertical blank's handler, or with interrupts off) */
static void flip_now(void)
{
    if (s_present.reserved) {
        if (s_vsyncs == s_present.origin) return;
        if (s_vsyncs - s_present.origin == 1) ++ep_stats.presented_next;
        else ++ep_stats.queued_late;
        s_present.reserved = 0;
        ep_stats.queued_pending = 0;
    }
    display_write_fb(s_pending_fb);
    s_clock.release = clock_stamp();
    ++s_clock.flips;
    s_flip_pending = 0;
    vif1_kick();
}
/* a flip's turn has come (vif1_kick): it waits for a blank in which nothing was shown yet */
static void flip_ready(uint64_t fb)
{
    s_pending_fb = fb;
    s_present.reserved = s_present.valid;
    s_present.origin = s_present.last;
    s_flip_pending = 1;
}
/* From here on the picture goes out when it is ready: the packets that follow
 * may be written meanwhile. Its FINISH is in the stream already (gsb_flight_send). */
static void display_fb_queued(uint64_t dispfb)
{
    const uint32_t k = s_sent % QUEUE;
    if ((int32_t)(s_sent - s_started) >= QUEUE) vif1_wait(s_sent - QUEUE + 1);
    s_queue[k].at = NULL; s_queue[k].n = s_queue[k].pass = 0; s_queue[k].fb = dispfb;
    s_queued_fb = dispfb;
    DIntr();
    s_flips++;
    s_sent++;
    vif1_kick();
    EIntr();
    ++ep_stats.flips_queued;
    flight_flip_commit(0);                  /* (ready, and in the blank: now) */
}
static void flight_flip_commit(int block)
{
    DIntr();
    if (s_flips) vif1_kick();
    if (s_flip_pending && in_vblank()
        && (!s_present.reserved || s_vsyncs != s_present.origin)
    ) {
        ++hw_stats.overlapped_flips;
        ++hw_stats.flips_in_blank;
        flip_now();
    }
    EIntr();
    if (!block) return;
    const uint32_t start = prof_now();
    while (flips_open()) {
        if (s_flips) vif1_completed();      /* (looks whether the GS has finished) */
        if (prof_now() - start > 294912000u) rt_fatal("GS: no vertical blank");
    }
    const uint32_t ticks = prof_now() - start;
    waited(ticks);
    ep_stats.flip_wait += ticks;
    if (ticks > ep_stats.flip_wait_peak) ep_stats.flip_wait_peak = ticks;
}

/* The end of a flight's submission need not see its picture shown: the
 * queue does (vif1_kick). */
void gsb_flight_window(int open)
{
    if (flips_open() && open) flight_flip_commit(1);
    if (open) ep_victim_flight();
    s_flight_window = open;
}
/* ... and its last packet goes at once, not with the next picture's first. done:
 * the picture is whole (of two halves, logic/split.c, the second). Then the GS
 * says so itself (FINISH), and the next flip stands in the queue and not in the
 * EE's way: gsb_present used to wait there for VU1 and the GS, 9 ms a tick in
 * the dense city by the model of tools/tests/chain_cost.py. */
static void finish_frame(void);
static int s_shown;
void gsb_flight_send(int done)
{
#ifndef AC3_DEBUG
    if (done && s_shown >= 0 && !s_hr_off && !g_gs_scanlines) {
        if (s_fenced) finish_frame();
        gsb_vu_close();
        DIntr();
        if (!s_flips) *GS_REG_CSR = 2;                  /* (else the flip takes the one before, and clears it) */
        EIntr();
        ad(GS_REG_FINISH, 0);
        gsb_flush();
        s_fenced = 1;
        return;
    }
#endif
    gsb_flush();
}
#endif

static void display_fb(uint64_t dispfb)
{
#ifdef AC3_NATIVE_PS2
    if (flips_open()) flight_flip_commit(1);
#endif
    if (dispfb == s_dispfb) return;
#ifdef AC3_NATIVE_PS2
    /* Only the completed, double-buffered flight swap can overlap EE
     * packet preparation, and only it has a VBlank consumer. Reserve a
     * second swap for the next physical blank. Publish the target and
     * the VIF1 gate atomically, so a racing ISR cannot lose a field. */
    if (s_flight_window) {
        DIntr();
        const int blank = in_vblank();
        const int taken = s_present.valid && s_present.last == s_vsyncs;
        if (blank && !taken) {
            ++hw_stats.flips_in_blank;
            display_write_fb(dispfb);
        } else {
            if (blank && taken) {
                ++ep_stats.queued_same;
                ep_stats.queued_pending = 1;
                s_present.reserved = 1;
                s_present.origin = s_vsyncs;
            }
            s_pending_fb = dispfb;
            s_flip_pending = 1;
            ++hw_stats.deferred_flips;
        }
        EIntr();
        return;
    }
#endif
    to_vblank();
    display_write_fb(dispfb);
}

/* Blank the picture (PMODE: no circuit) at the next vertical blank. */
static void display_blank(void)
{
    const uint64_t off = GS_SET_PMODE(0, 0, 1, 0, 0, 0xff);
    if (off == s_pmode) return;
    to_vblank();
    *GS_REG_PMODE = s_pmode = off;
}

/* One guest field presented: wait while the game is ahead of real time.
 * More than six fields behind (a load), the schedule restarts from now
 * instead of fast-forwarding. */
static void pace_field(void)
{
    s_due++;
    const int32_t ahead = (int32_t)(s_due - s_vsyncs);
    g_behind = ahead < -1;                              /* SPU drops to linear interpolation */
#ifdef AC3_NATIVE_PS2
    /* (only lag new since the last field: the whole lag again each late
     * field counted one missed blank many times) */
    { static int32_t lag; const int32_t now = ahead < 0 ? -ahead : 0;
      if (s_vblank_sampled && now > lag) hw_stats.missed_vblanks += (uint32_t)(now - lag);
      lag = now; }
    s_vblank_sampled = 1;
#endif
    if (ahead < -6) {
        /* Too far behind to catch up (a load, a heavy stretch of a movie):
         * the schedule restarts from now, but the drive does not lose the
         * time. The fields given up are still streamed (CD sectors, so XA
         * audio and the movie's sound keep real time); without this a
         * movie that kept missing vertical blanks fell behind its own
         * sound and the voices ran dry every couple of seconds. Not past a
         * second (a load: nothing streams through it), and only while the
         * voices' ring has room (machine.c, spu2.c). */
        /* (Not in test-script builds: there the drive follows the game's
         * field clock only, so the game state at a field does not depend on
         * how fast the build ran: A/B comparisons and goldens stay exact.
         * AC3_REALTIME_CD keeps it.) */
#if !defined(AC3_TEST_SCRIPT) || defined(AC3_REALTIME_CD)
        extern void psx_cd_catch_up(int fields);
        if (-ahead <= 60) psx_cd_catch_up(-ahead);
#endif
        s_due = s_vsyncs;
    }
    const uint32_t start = prof_now();
#ifndef AC3_TEST_SCRIPT
    /* Work only while the existing field deadline is still ahead.
     * Outside the first 15 ms leave the entire tail to presentation. */
    if (s_mpj.ready && ahead>0 && flight_reserve(start)) {
        const uint32_t field=s_vsyncs;
        if ((int32_t)(s_due-field)>0) mpl_slice(start,&s_vsyncs,field);
    }
#endif
    while ((int32_t)(s_due - s_vsyncs) > 0)
        if (prof_now() - start > 294912000u) rt_fatal("GS: no vertical blank");
#ifdef AC3_NATIVE_PS2
    waited(prof_now() - start);
#endif
}

/* FRAME RATE 60 (logic/smooth.c), asked once a tick, before a picture between
 * would be made: does the machine keep up? A tick that begins late has none,
 * and so catches up. Where that happens again and again the pictures between
 * stay away for two seconds, then longer: a steady 30 is better than one that
 * comes and goes. */
uint32_t g_between_late, g_between_paused;      /* (heartbeat) */
static int samples_now(void);                   /* (gs_samples.c) */
static int s_samples_heavy;
static void world_leave(void);
static void samples_shown(int behind, int fields);
int display_room_between(void)
{
#ifdef AC3_TEST_SCRIPT
    return 1;                                   /* (slow with their checks; and what is drawn must not depend on the time) */
#endif
    static int hold, pause = 60, lates, good, was;
    const int behind = (int32_t)(s_vsyncs - s_due), more = behind > was;    /* (fields; after a load it takes a while to catch up) */
    was = behind > 0 ? behind : 0;
    if (hold > 0) { --hold; ++g_between_paused; return 0; }
    if (behind <= 0) {
        if (++good >= 150) { good = lates = 0; if (pause > 60) pause /= 2; }
        return 1;
    }
    if (!more) return 0;
    if (samples_now() > 1 && s_samples_heavy) return 0;     /* (EDGE SMOOTHING gives way first, where that helps: gs_quality.h) */
    good = 0;
    ++g_between_late;
    if (++lates == 4) { lates = 0; hold = pause; if (pause < 480) pause *= 2; }
    return 0;
}

/* Waits for the start of the next vertical blank. */
static void wait_vsync(void)
{
#ifdef AC3_NATIVE_PS2
    hw_stats.vblank_waits++;
#endif
    uint32_t field = s_vsyncs;
    uint32_t start = prof_now();
    while (field == s_vsyncs)
        if (prof_now() - start > 294912000u) rt_fatal("GS: no vertical blank");
#ifdef AC3_NATIVE_PS2
    waited(prof_now() - start);
#endif
}

/* Write FINISH through the same ordered VIF stream as the drawing commands. */
static void finish_frame(void)
{
    gsb_vu_close();
    close_direct();
    if (s_stream_finished && s_n <= 1 && !s_cnt && !s_after_vu) {
#ifdef AC3_NATIVE_PS2
        hw_stats.reused_fences++;
#endif
        return;
    }
#ifdef AC3_NATIVE_PS2
    uint32_t began = prof_now();
#endif
#ifdef AC3_NATIVE_PS2
    DIntr();
    if (!s_flips) *GS_REG_CSR = 2;
    EIntr();
    s_fenced = 0;
#else
    *GS_REG_CSR = 2;
#endif
    ad(GS_REG_FINISH, 0);
    gsb_drain();
    uint32_t start = prof_now();
    while (!(*GS_REG_CSR & 2))
        if (prof_now() - start > 294912000u) rt_fatal("GS: presentation FINISH timed out");
    s_stream_finished = 1;
#ifdef AC3_NATIVE_PS2
    hw_stats.fences++;
    hw_stats.fence_ticks += prof_now() - began;
#endif
}

static int movie_page;
/* Movies: the game's 24-bit screens are CT24 frames at pages 300 and 340
 * (gs_vram.c), written as the game uploads; at each present the one shown
 * is copied (1x) or scaled (1080i) into one of two scanout slots at
 * pages 0 and 150 (150 CT24 pages at most each): dw x dh, black on both
 * sides for the first and last `bar` pixels of each line. */
static void fmv_scale(int src_page, int sx, int sy, int w, int h, int dw, int dh, int bar)
{
    int pitch = (dw + 63) / 64;
    ad(GS_REG_TEXFLUSH, 0);
    ad(GS_REG_FRAME_2, GS_SET_FRAME(movie_page, pitch, GS_PSM_24, 0));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(400, 2, 1));   /* (never written: below the VRAM image) */
    ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(0, 0));
    ad(GS_REG_SCISSOR_2, GS_SET_SCISSOR(0, dw - 1, 0, dh - 1));
    ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_TEX0_2, GS_SET_TEX0(src_page * 32, MOV_FBW, GS_PSM_24, 9, 9, 0, 1, 0, 0, 0, 0, 0));
    ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    ad(GS_REG_CLAMP_2, GS_SET_CLAMP(2, 2, sx, sx + w - 1, sy, sy + h - 1));
    if (bar) {
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 1, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, 0x80, 0));
        for (int k = 0; k < 2; k++) {
            ad(GS_REG_XYZ2, GS_SET_XYZ((k ? dw - bar : 0) << 4, 0, 0));
            ad(GS_REG_XYZ2, GS_SET_XYZ((k ? dw : bar) << 4, dh << 4, 0));
        }
    }
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0));
    ad(GS_REG_UV, GS_SET_UV(sx << 4, sy << 4));
    ad(GS_REG_XYZ2, GS_SET_XYZ(bar << 4, 0, 0));
    ad(GS_REG_UV, GS_SET_UV((sx + w) << 4, (sy + h) << 4));
    ad(GS_REG_XYZ2, GS_SET_XYZ((dw - bar) << 4, dh << 4, 0));
    state_forget();
}

/* ---- GS -> EE readback ----
 * What only the GS drew (into a target) is read back into the PS1 VRAM when the
 * CPU side needs it: a VRAM -> CPU transfer, a copy out of a target, a
 * texture page the game drew into, a target being dropped. A local -> host
 * transfer through the VIF1 FIFO, then for each PS1 pixel the target pixel
 * where it starts (rounded: every second one at 2x). */
#define VIF1_STAT ((volatile uint32_t *)0x10003C00)
static void wait_vif_idle(void)
{
    for (unsigned spin = 0; *VIF1_STAT & 0x1f000003u; spin++)
        if (spin == 50000000u) rt_fatal("GS: VIF1 did not become idle");
}

#define RB_W 336                         /* two adjacent 64-pixel tiles at up to 2.5x, rounded */
#define RB_H 192
static qword s_rb[RB_W * RB_H * 2 / 16] __attribute__((aligned(64)));

/* A rectangle of GS memory into s_rb (returned: its uncached view), tw x th
 * pixels of bpp bytes (2: CT16 / Z16, 4: CT32) at (ax, ly) of
 * the buffer bitbltbuf names (source half); at most RB_W x RB_H x 2 bytes. */
static const void *gs_read_raw_at(uint64_t bitbltbuf, int ax, int ly, int tw, int th, int bpp, unsigned off)
{
    /* the stream so far, all the way to the GS (VIF1 idle, VU1 kicked) */
    gsb_drain();
    wait_vif_idle();                    /* VIF1 FIFO empty, no command in progress */
    /* the transfer setup through the GIF channel (PATH3), as the VIF1 FIFO
     * is about to turn round: nothing may be left in it */
    static qword s_rbs[7] __attribute__((aligned(64)));
    s_rbs[0].lo = GIF_TAG(5, 1, 0, 0, 0, 1); s_rbs[0].hi = GIF_AD;
    s_rbs[1].lo = bitbltbuf; s_rbs[1].hi = GS_REG_BITBLTBUF;
    s_rbs[2].lo = GS_SET_TRXPOS(ax, ly, 0, 0, 0); s_rbs[2].hi = GS_REG_TRXPOS;
    s_rbs[3].lo = GS_SET_TRXREG(tw, th); s_rbs[3].hi = GS_REG_TRXREG;
    s_rbs[4].lo = 0; s_rbs[4].hi = GS_REG_FINISH;
    s_rbs[5].lo = GS_SET_TRXDIR(1); s_rbs[5].hi = GS_REG_TRXDIR;
    *GS_REG_CSR = 2;                                        /* clear FINISH */
    dma_channel_send_normal(DMA_CHANNEL_GIF, s_rbs, 6, 0, 0);
    if (dma_channel_wait(DMA_CHANNEL_GIF, 50000000) < 0) rt_fatal("GS: readback setup DMA timed out");
    for (unsigned spin = 0; !(*GS_REG_CSR & 2); spin++)
        if (spin == 50000000u)                              /* (GS done with everything before) */
            rt_fatal("GS: readback FINISH timed out: GIF_STAT %08X, VIF1_STAT %08X, D1 %08X, D2 %08X, CSR %08X, sent %u started %u flip %d\n", (unsigned)*(volatile uint32_t *)0x10003020,
                     (unsigned)*VIF1_STAT, (unsigned)D1_CHCR, (unsigned)*(volatile uint32_t *)0x1000A000, (unsigned)*GS_REG_CSR, (unsigned)s_sent, (unsigned)s_started, s_flip_pending);
    *VIF1_STAT = 1u << 23;                                  /* FDR: VIF1 FIFO GS -> memory */
    *GS_REG_BUSDIR = GS_SET_BUSDIR(1);
    FlushCache(0);
#ifdef AC3_NATIVE_PS2
    uint32_t dma_started = prof_now();
#endif
    dma_channel_receive_normal(DMA_CHANNEL_VIF1, (char *)s_rb + off, tw * th * bpp, 0, 0);   /* size in bytes here */
    if (dma_channel_wait(DMA_CHANNEL_VIF1, 50000000) < 0)
        rt_fatal("GS: reverse DMA timed out");
    __asm__ volatile("sync.l");
#ifdef AC3_NATIVE_PS2
    hw_stats.read_dma_ticks += prof_now() - dma_started;
#endif
    *VIF1_STAT = 0;
    *GS_REG_BUSDIR = GS_SET_BUSDIR(0);
    *GS_REG_CSR = 2;
#ifdef AC3_NATIVE_PS2
    s_fenced = 0;                                           /* (that FINISH is used up, and all that was sent is drawn) */
    s_stream_finished = 1;
#endif
    return (const void *)(((uintptr_t)s_rb + off) | 0x20000000u);   /* uncached view */
}
static const void *gs_read_raw_b(uint64_t bitbltbuf, int ax, int ly, int tw, int th, int bpp)
{
    return gs_read_raw_at(bitbltbuf, ax, ly, tw, th, bpp, 0);
}
/* a rectangle of a target's pages as PS1 pixels (15 bits and the mask bit), tw a multiple of 8 */
static const uint16_t *gs_read_target16(int fbp, int ax, int ly, int tw, int th)
{
    return (const uint16_t *)gs_read_raw_b(GS_SET_BITBLTBUF(fbp * 32, target_fbw(), T_PSM, 0, 0, 0), ax, ly, tw, th, 2);
}
static const uint16_t *gs_read_raw(uint64_t bitbltbuf, int ax, int ly, int tw, int th)
{
    return (const uint16_t *)gs_read_raw_b(bitbltbuf, ax, ly, tw, th, 2);
}

static int s_rb_busy;                    /* readback_rect is storing what it read (gs_vram.c: no readback of targets then) */
/* Target t's pixels into the PS1 VRAM, up to 128x64, inside the target. */
static void readback_rect(int t, int x, int y, int w, int h)
{
    DBG_TRACE("readback t%d fbp%d %d,%d %dx%d", t, s_hr[t].fbp, x, y, w, h);
#ifdef AC3_NATIVE_PS2
    uint32_t started = prof_now();
#endif
    const HiresTarget *r = &s_hr[t];
    /* transfer whole qwords: start rounded down to 8 target pixels, width up */
    const int lx = sxp(x - r->x), ly = syp(y - r->y);
    const int ax = lx & ~7, tw = ((sxp_up(x + w - r->x) + 7) & ~7) - ax, th = syp_up(y + h - r->y) - ly;
    if (tw > RB_W || th > RB_H) rt_fatal("GS: readback exceeds staging buffer");                     /* (cannot happen with the scales in use) */
    const uint16_t *src = gs_read_target16(r->fbp, ax, ly, tw, th);
    const int px0 = x - r->x, py0 = y - r->y;
    static uint16_t s_rbpix[128 * 64] __attribute__((aligned(16)));   /* (into the PS1 VRAM at the end) */
    for (int j = 0; j < h; j++) {
        const int sy = (int)((((int64_t)(py0 + j) * s_sfy) + 0x8000) >> 16) - ly;
        const uint16_t *row = &src[(sy < th ? sy : th - 1) * tw];
        uint16_t *d = &s_rbpix[j * w];
        if (s_sfx == 1 << 16) memcpy(d, row + (lx - ax), (size_t)w * 2);
        else for (int i = 0; i < w; i++) {
            const int sx = (int)((((int64_t)(px0 + i) * s_sfx) + 0x8000) >> 16) - ax;
            d[i] = row[sx < tw ? sx : tw - 1];
        }
    }
    s_rb_busy = 1;
    vs_put(x, y, w, h, s_rbpix, w);
    s_rb_busy = 0;
#ifdef AC3_NATIVE_PS2
    hw_stats.reads++;
    hw_stats.read_bytes += tw * th * 2;
    hw_max(&hw_stats.read_max, prof_now() - started);
#endif
}

/* Dirty tiles eligible for the requested toroidal rectangle. Never join
 * across an edge, across a clean tile, or into an unrequested tile. */
static int readback_tile(int tx, int ty, int x, int y, int w, int h)
{
    if (!s_tile_gs[ty * 16 + tx]) return 0;
    if (!img_tile(ty * 16 + tx) && !s_vt_of[ty * 16 + tx]) return 0;   /* (no EE copy: read when fetched, gs_vram.c) */
    const int bx = tx * 64, by = ty * 64;
    if ((ty == 3 || ty == 7) && y >= by + 48 && y + h <= by + 64 && x + w <= 1024 &&
        !((s_strip_gs[ty == 7] >> tx) & 1)) return 0;
    const int ox = (bx < x + w && bx + 64 > x) || bx < x + w - 1024;
    const int oy = (by < y + h && by + 64 > y) || by < y + h - 512;
    return ox && oy;
}

/* Return the number of tiles reconciled, not the number of DMA transfers. */
static int target_readback(int x, int y, int w, int h)
{
    int n = 0;
    if (w <= 0 || h <= 0) return 0;
    x &= 1023; y &= 511;
    /* the tile rows and columns the (wrapping) rectangle touches; called for
     * every copy and texture page lookup, so the other tiles are not visited */
    uint32_t cols = 0, rows = 0;
    for (int c = x >> 6, e = (w >= 1024 ? 1024 : x + w - 1) >> 6; ; c++) {
        cols |= 1u << (c & 15);
        if (c >= e || (cols & 0xFFFF) == 0xFFFF) break;
    }
    for (int c = y >> 6, e = (h >= 512 ? 512 : y + h - 1) >> 6; ; c++) {
        rows |= 1u << (c & 7);
        if (c >= e || (rows & 0xFF) == 0xFF) break;
    }
    for (int ty = 0; ty < 8; ty++) {
        if (!((rows >> ty) & 1)) continue;
        for (int tx = 0; tx < 16; tx++) {
            if (!((cols >> tx) & 1) || !readback_tile(tx, ty, x, y, w, h)) continue;
            const int pair = tx < 15 && readback_tile(tx + 1, ty, x, y, w, h);
            const int bx = tx * 64, by = ty * 64, right = bx + 64 * (pair + 1);
            for (int k = 0; k < 2; k++) {
                const HiresTarget *r = &s_hr[k];
                if (!r->valid) continue;
                const int x0 = bx > r->x ? bx : r->x, y0 = by > r->y ? by : r->y;
                const int x1 = right < r->x + r->w ? right : r->x + r->w;
                const int y1 = by + 64 < r->y + r->h ? by + 64 : r->y + r->h;
                if (x1 > x0 && y1 > y0) { world_spoilt(SPOILT_VIEW); readback_rect(k, x0, y0, x1 - x0, y1 - y0); }
            }
            for (int col = tx; col <= tx + pair; col++) {
                const int t = ty * 16 + col;
                s_tile_gs[t] = 0;
                if (ty == 3 || ty == 7) s_strip_gs[ty == 7] &= (uint16_t)~(1u << col);
                s_marked.word[t >> 5] &= ~(1u << (t & 31));
            }
            n += pair + 1;
            tx += pair;
        }
    }
    g_gs_readbacks += n;
    if (n) state_forget();
    return n;
}

/* Framebuffer tile t from the targets over it into its EE cache slot (the
 * slot exists: gs_vram.c's vt_tile). */
static void target_tile_read(int t)
{
    const int bx = (t & 15) * 64, by = (t >> 4) * 64;
    for (int k = 0; k < 2; k++) {
        const HiresTarget *r = &s_hr[k];
        if (!r->valid) continue;
        const int x0 = bx > r->x ? bx : r->x, y0 = by > r->y ? by : r->y;
        const int x1 = bx + 64 < r->x + r->w ? bx + 64 : r->x + r->w;
        const int y1 = by + 64 < r->y + r->h ? by + 64 : r->y + r->h;
        if (x1 > x0 && y1 > y0) { world_spoilt(SPOILT_VIEW); readback_rect(k, x0, y0, x1 - x0, y1 - y0); }
    }
    s_tile_gs[t] = 0;
    if ((t >> 4) == 3 || (t >> 4) == 7) s_strip_gs[(t >> 4) == 7] &= (uint16_t)~(1u << (t & 15));
    s_marked.word[t >> 5] &= ~(1u << (t & 31));
    g_gs_readbacks++;
    state_forget();
}

/* Bring the EE copy of a VRAM rectangle up to date with the GS. */
int gsb_sync_ee(int x, int y, int w, int h)
{
#ifdef AC3_NATIVE_PS2
    const uint32_t before = hw_stats.reads;
#endif
    const int n = target_readback(x, y, w, h);
#ifdef AC3_NATIVE_PS2
    hw_stats.read_guest += hw_stats.reads - before;
#endif
    return n;
}

/* Every target's pixels into the PS1 VRAM, then no targets. */
static void vt_pin_unbacked(void);
static void targets_drop(void)
{
    for (int t = 0; t < 2; t++)
        if (s_hr[t].valid) target_readback(s_hr[t].x, s_hr[t].y, s_hr[t].w, s_hr[t].h);
    s_hr[0].valid = s_hr[1].valid = 0;
    s_hr_cur = -1;
    vt_pin_unbacked();   /* (framebuffer tiles cached on the EE: kept; the rest is gone with the targets) */
}

/* What no drawing sets again for itself: everything draws through context 2
 * (gs_targets.c). Then nothing is known of the rest. */
static void gs_fixed_state(void)
{
    ad(GS_REG_FRAME_2, GS_SET_FRAME(TARGET_FBP0, target_fbw(), T_PSM, 0));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, Z_PSM, 1));
    ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));        /* nearest */
    ad(GS_REG_PRMODECONT, 1);
    ad(GS_REG_COLCLAMP, 1);
    ad(GS_REG_SCANMSK, 0);
    ad(GS_REG_DIMX, K_DIMX);   /* PS1 matrix, 3-bit signed */
    state_forget();
    s_scissor2 = s_texclut = s_texa = ~0ull;
    texa_fade(0);                                                /* (AEM: black with A=0 -> alpha 0) */
    s_tex1_2 = GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    s_detail_valid = s_far_material_qw = 0;
}

/* SetGsCrt resets the GS and leaves the GIF on PATH3 (PCSX2 shows
 * APATH 3 afterwards), which would block the VIF1 stream's PATH1/PATH2
 * transfers: the GIF is reset after it, with the stream idle. */
static void crt_mode(int interlace, int mode, int ffmd)
{
    wait_vif_idle();   /* VIF1 idle */
    s_stream_finished = 0;
#ifdef AC3_SCRIPTED
    /* Some BIOSes reset the whole GS here, others leave its registers alone
     * (2 January 2027: a tester's, going to and from 1080i). Tests get the first kind. */
    *GS_REG_CSR = GS_SET_CSR(0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0);
    __asm__ volatile("sync.p");
    *GS_REG_CSR = 0;
#endif
    SetGsCrt(interlace, mode, ffmd);
    display_forget();
    *(volatile uint32_t *)0x10003000 = 1;                          /* GIF_CTRL: reset */
    __asm__ volatile("sync.l");
}
/* Another picture on the cable. All that was given to the GS is drawn before, for
 * it goes by registers that may be gone afterwards (crt_mode): with PRMODECONT at 0
 * nothing was ever drawn again, and the screen kept the strip it had, or none. */
/* Is this an emulator? On a PS2 what the EE writes stays in its data cache until
 * somebody sends it on, and memory read past the cache still has what was there
 * before. No emulator takes the trouble to keep the two apart. Interrupts are off,
 * or the line might be needed for something else meanwhile. */
static int gs_emulated(void)
{
#ifdef AC3_GS_TURNS
    return AC3_GS_TURNS;                        /* (test builds: either way, wherever they run) */
#elif defined(HOST_GS) || defined(AC3_SCRIPTED)
    return 0;                                   /* (the pictures they are compared with were made in bands) */
#else
    static volatile uint32_t line[16] __attribute__((aligned(64)));
    volatile uint32_t *const past = UNCACHED(&line[0]);
    int seen = 0;
    for (uint32_t i = 1; i <= 8; ++i) {
        DI();
        SyncDCache((void *)line, (void *)(line + 16));
        *past = 0;
        __asm__ volatile("sync.l");
        (void)line[1];                          /* (the line into the cache) */
        line[0] = 0x5A5A0000u | i;
        __asm__ volatile("sync.l");
        seen += *past == (0x5A5A0000u | i);
        EI();
    }
    SyncDCache((void *)line, (void *)(line + 16));
    return seen == 8;
#endif
}

static void gs_set_crt(int interlace, int mode, int ffmd)
{
#ifdef AC3_NATIVE_PS2
    if (flips_open()) flight_flip_commit(1);
#endif
    finish_frame();
    gs_dma_wait();
    crt_mode(interlace, mode, ffmd);
    gs_fixed_state();
}

static int s_shown = -1;                    /* target on screen (-1: none / the movie frame) */

/* GP1 05h: the game shows another framebuffer. A PS1 game swaps right after
 * its VSync and then draws into the buffer that was on screen; waiting for
 * the next present would show that buffer half drawn for a field. So when
 * the new framebuffer has a target, it goes on screen now (we are just past
 * the vertical blank the present waited for), once the GS has drawn
 * everything queued for it. */
/* Single-buffered screens (the briefing's 480-line one: the game draws into
 * the buffer it shows, a frame over several fields, in two lists): what
 * the TV gets is a copy of the target taken when the game puts its display
 * environment, i.e. between two of its frames, kept in the other target's
 * pages (unused then). Showing the target itself showed half-drawn frames
 * (the background without the panels) every few fields. */
static int s_snap = -1;                     /* target whose copy is shown, -1: none */
static int s_beside;
/* The same for 1080i, whose picture is 480 wide: its 80 black pixels are more than
 * the page that s_beside has. But pictures of 480 lines are shown from their copy,
 * and that can lie anywhere: in the middle of 640 (boxed_snapshot). */
enum { HD_BAR = 80 };
static int s_hd_box;                        /* 1080i, and such a picture */
static inline int hd_boxed(int t) { return s_hd_box && s_snap == t && !s_hr[1 - t].valid; }
static inline int shown_fbp(int t)
{
    return s_snap == t && !s_hr[1 - t].valid ? (t ? TARGET_FBP0 : TARGET_FBP1) + (s_beside ? 1 : 0) : s_hr[t].fbp;
}
/* 16:9, and a picture that is to keep its 4:3 shape (gsb_present): black beside
 * it. The CRTC could show it narrower, but PCSX2 spreads whatever is shown over
 * its window. So the picture lies one page (64 pixels) further right in its
 * buffer, which has room for 640, and s_beside pixels more are shown on either
 * side of it. Everything else goes by the target's address and is not told. */
static uint64_t shown_fb(int t)
{
    if (hd_boxed(t)) return GS_SET_DISPFB(t ? TARGET_FBP0 : TARGET_FBP1, 10, T_PSM, 0, 0);
    return GS_SET_DISPFB(shown_fbp(t) - (s_beside ? 1 : 0), target_fbw(), T_PSM, s_beside ? 64 - s_beside : 0, 0);
}
static void black_beside(int page, int psm, int from, int w, int lines)
{
    ad(GS_REG_TEXFLUSH, 0);
    ad(GS_REG_FRAME_2, GS_SET_FRAME(page, 10, psm, 0));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(400, 2, 1));   /* (never written) */
    ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(0, 0));
    ad(GS_REG_SCISSOR_2, GS_SET_SCISSOR(0, 639, 0, lines - 1));
    ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 1, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, 0x80, 0));
    for (int k = 0; k < 2; k++) {
        ad(GS_REG_XYZ2, GS_SET_XYZ((k ? from + w : 0) << 4, 0, 0));
        ad(GS_REG_XYZ2, GS_SET_XYZ((k ? 640 : from) << 4, lines << 4, 0));
    }
    state_forget();
}
/* A boxed menu draws a page to the right of the display base. A local
 * transfer to that offset page can leave PCSX2 without a render target
 * at DISPFB. Render the complete visible width at the actual display
 * base instead. Keep the PS2's local copy and all flight swaps intact.
 * (1080i, on the PS2 too: the copy is moved by less than a page.)
 * left: where the picture begins, bar: how much black is shown beside it. */
static void boxed_snapshot(const HiresTarget *r, int page, int left, int bar)
{
    const int w = sxp(r->w), h = syp(s_vis_h < r->h ? s_vis_h : r->h);
    const int right = left + w;
    post_begin();
    ad(GS_REG_TEXFLUSH, 0);
    post_frame(page, target_fbw(), right + bar, h);
    post_sprite(0, 0, 0, 0, 0, 0, 0, left - bar, 0, left, h);
    post_sprite(0, 0, 0, 0, 0, 0, 0, right, 0, right + bar, h);
    ad(GS_REG_TEX0_2, post_tex(r->fbp, target_fbw(), 9, h > 512 ? 10 : 9));
    ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
    post_sprite(1, 0, 0x808080, 0, 0, w << 4, h << 4, left, 0, right, h);
    post_end();
}

static void target_snapshot(int t)
{
#ifdef AC3_NATIVE_PS2
    ++hw_stats.snapshots;
#endif
    const HiresTarget *r = &s_hr[t];
    const int page = t ? TARGET_FBP0 : TARGET_FBP1;
    if (s_hd_box && !s_hr_off) {
        boxed_snapshot(r, page, HD_BAR, HD_BAR);
        s_snap = t;
        return;
    }
#ifdef AC3_HOST_BOOT
    if (s_beside && s_vis_h == 480 && !s_hr_off) {
        boxed_snapshot(r, page, 64, s_beside);
        s_snap = t;
        return;
    }
#endif
    const int dst = page + (s_beside ? 1 : 0);
    ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(r->fbp * 32, target_fbw(), T_PSM, dst * 32, target_fbw(), T_PSM));
    ad(GS_REG_TRXPOS, GS_SET_TRXPOS(0, 0, 0, 0, 0));
    ad(GS_REG_TRXREG, GS_SET_TRXREG(sxp(r->w), syp(r->h)));
    ad(GS_REG_TRXDIR, 2);
    s_snap = t;
}

void gsb_display_start(uint32_t disp_start)
{
    DBG_TRACE("display start %u,%u", (unsigned)(disp_start & 0x3FF), (unsigned)((disp_start >> 10) & 0x1FF));
    if (s_shown < 0 || s_hr_off) return;
    const int x0 = (int)(disp_start & 0x3FF), y0 = (int)((disp_start >> 10) & 0x1FF);
    for (int t = 0; t < 2; t++) {
        const HiresTarget *r = &s_hr[t];
        if (t == s_shown || !r->valid || r->x != x0 || r->y != y0) continue;
        /* the new picture is complete before it is shown (a swap: double-buffered) */
#ifdef AC3_NATIVE_PS2
        if (s_fenced && s_flight_window) { s_fenced = 0; display_fb_queued(shown_fb(t)); }
        else
#endif
        { finish_frame(); display_fb(shown_fb(t)); }
#ifdef AC3_NATIVE_PS2
        hw_stats.display_flips++;
#endif
        s_shown = t;
        s_snap = -1;
        return;
    }
    /* the same buffer again: single-buffered while the other slot is free */
    const HiresTarget *r = &s_hr[s_shown];
    if (r->valid && r->x == x0 && r->y == y0 && !s_hr[1 - s_shown].valid) target_snapshot(s_shown);
    else s_snap = -1;
}

void gsb_present(uint32_t disp_start, uint32_t disp_mode, int disp_off)
{
    ZONE(Z_PRESENT);
#ifdef AC3_NATIVE_PS2
    s_idle.last = s_idle.now; s_idle.now = 0;
#endif
    world_leave();                      /* (one whose HUD never came) */
    s_state_epoch++;
    s_clut_frame = s_use_clock;
    s_frame_clock[++s_frame_no & 7] = s_use_clock;
    texrep_frame();
    post_frame_start();
    s_detail_valid = 0;
    imgc_frame();
    static const int widths[4] = { 256, 320, 512, 640 };
    int w = (disp_mode & 0x40) ? 368 : widths[disp_mode & 3];
    int interlaced = (disp_mode & 0x24) == 0x24;
    int h = interlaced ? 480 : 240;
    int x0 = (int)(disp_start & 0x3FF), y0 = (int)((disp_start >> 10) & 0x1FF);
    int depth24 = (disp_mode & 0x10) != 0;

    uint32_t t0 = prof_now();
    /* 24-bit screens (movies) show their CT24 frames, which lie over the
     * targets' pages: the targets go and nothing is drawn until a 16-bit
     * screen again. */
    const int hd = g_gs_output == 3, hd_lines = 540;   /* (1080i; 720p was dropped) */
    /* In 16:9 a mission's pictures (240 lines) are drawn for the wide screen.
     * All between missions is of 480 lines, or a movie: that keeps its shape,
     * with black beside it: in the buffer, or for pictures it has no room
     * beside, by the CRTC. */
    const int boxed = g_gs_wide && (h == 480 || depth24);
    /* (a movie's in 1080i: 360 of 480 pixels, four of the screen's each) */
    const int movie_width = hd ? 480 : 320, movie_bar = boxed && hd ? 60 : 0;
    const int beside = boxed && !hd && w <= 368 ? (w / 6) & ~3 : 0;
    if (depth24) {
        if (!s_hr_off || beside != s_beside) {
            /* Both CT24 surfaces reuse target, depth and texture pages. Blank
             * the old CT16 scanout before recycling them. */
            display_blank();
            targets_drop();
            texcache_reset();
            state_forget();
            s_hr_off = 1;
            s_beside = beside;
            if (beside) for (int k = 0; k < 2; k++) black_beside(150 * k, GS_PSM_24, beside, w, 240);
        }
        /* A timing change resets GIF. Do it before submitting the first
         * movie upload rather than resetting the path carrying that image. */
        int mode = hd ? 5 : interlaced;
        if (mode != s_crt_mode) {
            if (mode == 5) gs_set_crt(1, 0x51, 0);
            else gs_set_crt(interlaced, 2, 0);
            s_crt_mode = mode;
        }
        if (!disp_off && !hd) {   /* shown from a copy (in place, PCSX2 kept showing black) */
            movie_page = movie_page ? 0 : 150;
            ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(MOV_PAGE(y0) * 32, MOV_FBW, GS_PSM_24, movie_page * 32, 10, GS_PSM_24));
            ad(GS_REG_TRXPOS, GS_SET_TRXPOS(x0 * 2 / 3, y0 & 255, beside, 0, 0));
            ad(GS_REG_TRXREG, GS_SET_TRXREG(w < 320 ? w : 320, h < 256 ? h : 256));
            ad(GS_REG_TRXDIR, 2);
        }
        if (!disp_off && hd) {   /* (the frames are written as the game uploads: gs_vram.c) */
            movie_page = movie_page ? 0 : 150;
            fmv_scale(MOV_PAGE(y0), x0 * 2 / 3, y0 & 255, w, h, movie_width, hd_lines, movie_bar);
        }
    }
    int hr = -1;
    if (!depth24 && !disp_off) {
        if (s_hr_off) {
            /* CT16 targets reuse the pages still being scanned as CT24. */
            display_blank();
        }
        s_hr_off = 0;
        /* scale: 1080i: the buffer is 640 (16:9) or 480 (4:3) wide and 540
         * lines tall; otherwise 2x for the game's 320x240 screens with the
         * RESOLUTION setting on, 1x for the rest (640 wide is the most) */
        int32_t fx, fy;
        if (hd) { fx = (int32_t)(((g_gs_wide && !boxed ? 640 : 480) << 16) / w); fy = (int32_t)((hd_lines << 16) / h); }
        else if (g_gs_hires && w <= 320 && h <= 240) fx = fy = 2 << 16;
        else fx = fy = 1 << 16;
        const int hd_box = hd && boxed;
        /* (EDGE SMOOTHING has a third buffer) */
        const GsMap *map = gs_layout(hd, fy, g_gs_samples, g_gs_mipmaps);
        if (fx != s_sfx || fy != s_sfy || beside != s_beside || hd_box != s_hd_box || memcmp(map, &s_map, sizeof s_map)) {
            targets_drop();
            s_beside = beside; s_hd_box = hd_box;
            if (memcmp(map, &s_map, sizeof s_map)) {
                s_map = *map;
                texrep_map_changed();
                texcache_reset(); state_forget();
                rt_log("gs: staging %dx%d, texture slots %d (%d pack, %d post, %d available)\n",
                       STAGE_W, STAGE_H, s_map.slots, s_rep_slots, s_post_slots, TEXC_SLOTS);
            }
            s_sfx = fx; s_sfy = fy;
        }
        /* a target covers the framebuffer down to the next 256-line edge:
         * the game draws into the rows below the shown ones (240..255) and
         * copies from there (the radar) */
        int th = ((y0 + h + 255) & ~255) - y0;
        while (syp_up(th) > s_map.hmax) th--;
        if (th < h) th = h;
        for (int t = 0; t < 2; t++)
            if (s_hr[t].valid && s_hr[t].x == x0 && s_hr[t].y == y0 && s_hr[t].w == w && s_hr[t].h == th) hr = t;
        if (hr < 0) {   /* a framebuffer seen for the first time: a target */
            static int s_hr_last;
            hr = !s_hr[0].valid ? 0 : !s_hr[1].valid ? 1 : 1 - s_hr_last;
            if (s_hr[hr].valid) { target_readback(s_hr[hr].x, s_hr[hr].y, s_hr[hr].w, s_hr[hr].h); s_hr[hr].valid = 0; vt_pin_unbacked(); }
            for (int k = 0; k < 2; k++) {                   /* an older target it overlaps goes */
                const HiresTarget *o = &s_hr[k];
                if (k != hr && o->valid && o->x < x0 + w && x0 < o->x + o->w && o->y < y0 + th && y0 < o->y + o->h) {
                    target_readback(o->x, o->y, o->w, o->h);
                    s_hr[k].valid = 0;
                    vt_pin_unbacked();
                }
            }
            if (beside) for (int k = 0; k < 2; k++) black_beside(k ? TARGET_FBP1 : TARGET_FBP0, T_PSM, 64, w, 512);
            s_hr[hr] = (HiresTarget){ 1, x0, y0, w, th, (hr ? TARGET_FBP1 : TARGET_FBP0) + (beside ? 1 : 0) };
            s_hr_cur = -1;
            if (s_hd_box) s_snap = -1;              /* (the copy is of another) */
            /* its pixels: black, then the tiles the EE holds (what the
             * PS1 VRAM had there and is kept nowhere else) */
            targets_fill(x0, y0, w, th, 0);
            for (int ty = y0 >> 6; ty <= (y0 + th - 1) >> 6; ty++)
                for (int tx = x0 >> 6; tx <= (x0 + w - 1) >> 6; tx++)
                    if (s_vt_of[(ty & 7) * 16 + (tx & 15)]) {
                        const int bx = tx * 64 > x0 ? tx * 64 : x0, by = ty * 64 > y0 ? ty * 64 : y0;
                        const int ex = tx * 64 + 64 < x0 + w ? tx * 64 + 64 : x0 + w, ey = ty * 64 + 64 < y0 + th ? ty * 64 + 64 : y0 + th;
                        targets_load(bx, by, ex - bx, ey - by, NULL, 0);
                    }
            vt_unpin_backed();
            s_hr_last = hr;
#ifdef AC3_TEST_SCRIPT
            { static int n; if (n++ < 40) rt_log("gs: target %d for framebuffer %d,%d %dx%d (%dx%d)\n", hr, x0, y0, w, th, sxp(w), syp(th)); }
#endif
        }
        gs_post_present(hr, h);         /* (SCANLINES: gs_post.c) */
        if (s_hd_box && s_snap != hr && !s_hr[1 - hr].valid) target_snapshot(hr);      /* (none yet: the picture as it is) */
    }
    vram_image_frame();
#ifdef AC3_NATIVE_PS2
    if (!s_fenced || hr < 0 || hr != s_shown)           /* (else the same picture stays, and the one being drawn is fenced) */
#endif
    finish_frame();
#ifdef AC3_DEBUG
    dbg_present(hr);   /* (gs_debug.c: the frame log) */
#endif
    prof_add(PROF_PRESENT, t0);

    uint32_t t1 = prof_now();
    pace_field();
    static uint32_t due;                        /* (the picture's fields: one at FRAME RATE 60) */
    const int fields = s_due - due == 1 ? 1 : 2;
    due = s_due;
    samples_shown((int32_t)(s_vsyncs - s_due), fields);
    prof_add(PROF_VSYNC_WAIT, t1);

    s_shown = hr;
    if (hd) {
        /* 1080i: the target (or the movie frame) magnified by the CRTC;
         * 4:3 pictures are pillarboxed. Every buffer line is two of the
         * screen's, one in each field: 540 lines -> 1080. (MAGV says so.
         * FRAME mode would too, but SetGsCrt leaves it off for this mode,
         * whatever it is asked: gsKit sets SMODE2 behind it.) */
        if (s_crt_mode != 5) { s_crt_mode = 5; gs_set_crt(1, 0x51, 0); }
        int bw, bh, magv;
        uint64_t dispfb;
        if (hr >= 0) {
            bw = hd_boxed(hr) ? 640 : sxp(w); bh = hd_lines; magv = 1;
            dispfb = shown_fb(hr);
        } else {
            bw = movie_width; bh = hd_lines; magv = 1;
            dispfb = GS_SET_DISPFB(movie_page, (bw + 63) / 64, GS_PSM_24, 0, 0);
        }
        const int full = 1920;
        const int out_w = (hr >= 0 ? (g_gs_wide && !boxed) || hd_boxed(hr) : movie_bar) ? full : full * 3 / 4;   /* (the bars of 4:3 are in the picture, or the CRTC's) */
        int magh = out_w / bw - 1;
        if (magh < 0) magh = 0;
        const int dw = bw * (magh + 1);
        const int dh = bh * (magv + 1);   /* (of both fields) */
        const int dx = 238 + (1920 - dw) / 2;
        /* The first line: 20 lines after the sync in each field. PCSX2 takes its
         * 40 for one field's and would push the picture 40 lines off the top. */
#ifdef AC3_HOST_BOOT
        const int top = 80;
#else
        const int top = 40;
#endif
        const int dy = top + (1080 - dh) / 2;
        display_set(GS_SET_PMODE(disp_off || (!depth24 && hr < 0) ? 0 : 1, 0, 1, 0, 0, 0xFF), dispfb,
                    GS_SET_DISPLAY(dx, dy, magh, magv, dw - 1, dh - 1));
        *GS_REG_BGCOLOR = GS_SET_BGCOLOR(0, 0, 0);
        return;
    }
    if (hr >= 0 && s_sfx == 2 << 16) {
        /* VIDEO OUTPUT setting: 480p (component/D-terminal: every line every
         * frame) or NTSC 480i */
        const int crt = g_gs_output == 1 ? 3 : 2;
        if (s_crt_mode != crt) {
            s_crt_mode = crt;
            if (crt == 3) gs_set_crt(0, 0x50, 0);                     /* 480p (DTV) */
            else gs_set_crt(1, 2, 0);                                 /* NTSC interlaced, as the 480-line PS1 modes (all 480 lines) */
        }
        uint64_t display;
        if (crt == 3) {   /* 27 MHz: two clocks per pixel, 640 wide */
            const int magh3 = (1280 + w) / (2 * w) - 1;
            display = GS_SET_DISPLAY(290, 35, magh3, 0, 2 * w * (magh3 + 1) - 1, 2 * h - 1);
        } else {
            const int magh2 = (2560 + w) / (2 * w) - 1;
            display = GS_SET_DISPLAY(652, ntsc_top(2 * h, 1), magh2, 0, 2 * w * (magh2 + 1) - 1, 2 * h - 1);
        }
        display_set(GS_SET_PMODE(1, 0, 1, 0, 0, 0xFF),
                    shown_fb(hr), display);
        *GS_REG_BGCOLOR = GS_SET_BGCOLOR(0, 0, 0);
        return;
    }
    /* 1x: the target as the PS1 showed it, or the movie frame */
    if (interlaced != s_crt_mode) {
        s_crt_mode = interlaced;
        gs_set_crt(interlaced ? 1 : 0, 2, 0);                         /* NTSC; FIELD mode when interlaced */
    }
    const int wide = w + 2 * beside;
    int magh = ((boxed && !beside ? 1920 : 2560) + (beside ? 0 : wide / 2)) / wide - 1;
    const int left = boxed ? (2560 - wide * (magh + 1)) / 2 : 0;
    uint64_t dispfb = depth24 ? GS_SET_DISPFB(movie_page, 10, GS_PSM_24, 0, 0)
                    : hr >= 0 ? shown_fb(hr)
                              : 0;
    display_set(GS_SET_PMODE(disp_off || (!depth24 && hr < 0) ? 0 : 1, 0, 1, 0, 0, 0xFF), dispfb,
                GS_SET_DISPLAY(652 + left, ntsc_top(h, interlaced), magh, 0, wide * (magh + 1) - 1, h - 1));
    *GS_REG_BGCOLOR = GS_SET_BGCOLOR(0, 0, 0);
}

static void gs_map_check(void);   /* gs_check.c */
int gsb_init(void)
{
    s_detail_valid = s_far_material_qw = 0;
    s_detail_at = -1;
    gs_map_check();
    packet_window();
    if (AddIntcHandler(INTC_VBLANK_S, vsync_handler, 0) < 0)
        rt_fatal("GS: cannot install vertical blank handler");
    EnableIntc(INTC_VBLANK_S);
    dma_channel_initialize(DMA_CHANNEL_GIF, NULL, 0);
    dma_channel_fast_waits(DMA_CHANNEL_GIF);
    dma_channel_initialize(DMA_CHANNEL_VIF1, NULL, 0);
#ifndef HOST_GS
    AddDmacHandler(DMAC_VIF1, vif1_done, 0);
    EnableDmac(DMAC_VIF1);
#endif
    *GS_REG_CSR = GS_SET_CSR(0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0);     /* reset */
    __asm__ volatile("sync.p");
    *GS_REG_CSR = 0;
    crt_mode(0, 2, 0);
    s_crt_mode = 0;
    s_tag = -1;
    gsb_vu_upload();                                             /* VU1: the triangle program */
    gs_fixed_state();
    vram_store_init();                                           /* the PS1 VRAM image (gs_vram.c) */
    gsb_drain();
    g_gs_turns = gs_emulated();
    if (g_gs_turns) rt_log("gs: an emulator: smoothing takes the picture a sample at a time, not a band\n");
    rt_log("gs: native backend: targets CT16 @pages %d/%d, Z @%d, %d texture slots, %d palette rows, "
           "PS1 VRAM texture area CT16 @%d, movie frames CT24 @%d/%d\n",
           TARGET_FBP0, TARGET_FBP1, ZBUF_FBP, TEXC_SLOTS, CLUT_ROWS, IMG_PAGE, MOV_PAGE(0), MOV_PAGE(256));
    return 0;
}
void display_present(uint32_t disp_start, uint32_t disp_mode, int disp_off) { gsb_present(disp_start, disp_mode, disp_off); }
