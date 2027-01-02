/*
 * gs/gs_core.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * GS memory map, the GIF packet buffer, the register cache, the PS1 VRAM tile
 * bookkeeping (versions, GS-drawn tiles) and image transfers EE <-> GS.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif

/* ---- GS memory map (8 KB pages / 256-byte blocks) ----
 * Targets, Z, staging, palettes, textures, and the PS1 VRAM image (its
 * texture area, gs_vram.c) at the top, the same in every map: the movie
 * frames (CT24) reuse everything below it while a 24-bit screen shows.
 *
 *              480 lines (2x)              1080i (640x576)
 *   target 0   0..79    640x512 CT16       0..89
 *   target 1   80..159                     90..179
 *   Z buffer   160..239 Z16                180..269
 *   staging    240..255 512x128 CT16       270..285
 *   palettes   256..259 CT16 256x32        286..289
 *   textures   260..423 41 slots           290..423 33 (32 KB slots)
 *   VRAM image 424..511 704x512 CT16       (all maps)
 * (720p, 640x768 with 11 slots, was dropped in December 2026: too little
 * room for the texture pack and anything after it.)
 *
 * Every picture has 16 bits a pixel, dithered, and as many of depth
 * (zval_sz). Until December 2026 there were a map with a 24-bit Z buffer and
 * one with a 32-bit work target: either left 21 to 23 of the 41 texture slots
 * and ruled out EDGE SMOOTHING, which does more for the picture.
 *
 * EDGE SMOOTHING (480 lines only): a third buffer
 * W, where the passes of the 3D world are added up (gs_samples.c):
 *   targets and Z buffer as in the plain map (0..239)
 *   W        240..319 CT16
 *   staging 320..335, palettes 336..339, textures 340..423 (21 slots)
 *   with MIPMAPS a smaller staging buffer (the post effects borrow W once the
 *   passes are added up, post_scratch):
 *   staging 320..323, palettes 324..327, textures 328..423 (24 slots)
 */
#define IMG_PAGE 424
#define IMG_X0   320                           /* VRAM x of the PS1 VRAM image's left edge (gs_vram.c) */
#define IMG_FBW  11                            /* 704 / 64 */
#define IMG_BLK  (IMG_PAGE * 32)
typedef struct { int fbp1, zbuf, stage_blk, clut_blk, texc0, slots, hmax; uint16_t samples, stage_shift; } GsMap;
static const GsMap k_map480 = { 80, 160, 240 * 32, 256 * 32, 260 * 32, 41, 512, 0, 0 };
static const GsMap k_map480s = { 80, 160, 320 * 32, 336 * 32, 340 * 32, 21, 512, 240, 0 };
static const GsMap k_map480m = { 80, 160, 320 * 32, 324 * 32, 328 * 32, 24, 512, 240, 1 };
static const GsMap k_map1080 = { 90, 180, 270 * 32, 286 * 32, 290 * 32, 33, 576, 0, 0 };
static GsMap s_map AC3_HOT_INIT = { 80, 160, 240 * 32, 256 * 32, 260 * 32, 41, 512, 0, 0 };
/* samples is W's page (zero if absent). Keep the pitch and TEX0 in step
 * with the installed layout even while a settings change is pending. */
static inline int stage_w(const GsMap *m) { return 512 >> m->stage_shift; }
static inline int stage_h(const GsMap *m) { return 128 >> m->stage_shift; }
static const GsMap *gs_layout(int hd, int fy, int samples, int mipmaps)
{
    if (hd) return &k_map1080;
    if (fy != (2 << 16) || samples <= 1) return &k_map480;
    return mipmaps ? &k_map480m : &k_map480s;
}

/* The last resolve reads W before the next TEXFLUSH and post write on
 * the same GS stream. Each new world overwrites W before blending it.
 * Only the installed 480m map can lend these pages, never a live replay. */
enum { POST_WIDTH = 512, POST_HEIGHT = 128, POST_PAGES = POST_WIDTH * POST_HEIGHT * 2 / 8192 };
static inline int post_scratch(const GsMap *m, int state)
{
    /* Reject incomplete or overlapping scratch ranges before choosing
     * either owner. All addresses below are GS blocks except sample/Z pages. */
    if (m->stage_shift>1 || m->stage_blk<0 || (m->stage_blk&31) ||
        m->clut_blk>m->texc0 || m->texc0>512*32 ||
        m->stage_blk>m->clut_blk-(POST_PAGES*32 >> (2*m->stage_shift)) ||
        m->zbuf<0 || m->zbuf>m->stage_blk/32-m->fbp1) return -1;
    if (!m->stage_shift) return m->stage_blk / 32;
    if (!state && m->samples == k_map480m.samples &&
        m->zbuf + 80 <= m->samples && m->samples + POST_PAGES <= m->stage_blk / 32)
        return m->samples;
    return -1;
}
#define K_DIMX GS_SET_DIMX(4, 0, 5, 1, 2, 6, 3, 7, 5, 1, 4, 0, 3, 7, 2, 6)   /* (the PS1's dither matrix, 3-bit signed) */
int g_gs_turns;                               /* the GS is a PC's graphics card (gs_emulated): where to draw is changed as seldom as can be */
int g_gs_samples;                             /* EDGE SMOOTHING: times the 3D world is drawn (0 or 1: once; 2, 4) */
/* The targets' and the Z buffer's formats: of the two groups of the GS (User's
 * Manual 2.5.4), PSMCT16 with PSMZ16. */
#define T_PSM GS_PSM_16
#define Z_PSM 2
static void vram_image_frame(void);    /* gs_vram.c: end of frame (test check) */
static int s_fr_any;                                       /* gs_fogpal.c: rows of the terrain's palettes that stand for others */
static int fogpal_clut(int y, uint64_t *texclut);
static int fogpal_pixel(int x, int y, uint16_t px);
static int fogpal_read(int x, int y, int w, int h, uint16_t *dst, int stride);
static void fogpal_real(int r0, int r1), fogpal_ready(int x, int y, int w, int h), fogpal_written(int x, int y, int w, int h), fogpal_reset(void);
static int vram_image_clut(int x, int y, int n, uint64_t *texclut);  /* gs_vram.c: a palette from the image (CBP, 0: not there) */
static void vram_store_init(void);
static void vt_unpin_backed(void);
#define MOV_PAGE(y) ((y) < 256 ? 300 : 340)   /* gs_vram.c: the CT24 frames of 24-bit screens */
#define MOV_FBW 5
static int8_t s_vt_of[128];                   /* gs_vram.c: tile -> EE cache slot + 1 */
static inline int img_tile(int t) { return (t & 15) >= 5; }   /* the texture area (x >= 320): the GS image holds it */
static void vram_prefetch(int x, int y, int w, int h);   /* gs_vram.c: before an image transfer copies PS1 VRAM in */
static void vs_put(int x, int y, int w, int h, const uint16_t *src, int stride);
#ifdef AC3_DEBUG
/* gs_debug.c: the draw trace (DEBUG.CFG trace=<field>) */
static int g_dbg_tracing;
static void dbg_trace(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#define DBG_TRACE(...) do { if (g_dbg_tracing) dbg_trace(__VA_ARGS__); } while (0)
#else
#define DBG_TRACE(...) do { } while (0)
#endif
#define TARGET_FBP0    0
#define TARGET_FBP1    (s_map.fbp1)
#define ZBUF_FBP       (s_map.zbuf)
#define STAGE_BLK      (s_map.stage_blk)
#define STAGE_W        stage_w(&s_map)
#define STAGE_H        stage_h(&s_map)
#define CLUT_BLK       (s_map.clut_blk)
#define CLUT_ROWS      32
#define TEXC_BLOCK0    (s_map.texc0)
#define TEXC_SLOT_BLKS 128        /* 32 KB per slot: a 256x256 PSMT4 page; PSMT8 takes two, a 15-bit page four (aligned) */
#define TEXC_SLOTS_MAX 41
static int s_rep_slots;           /* slots kept for replacement images (gs_texrep.c), after the page cache's */
static int s_post_slots;          /* the top slots kept for MOTION BLUR's world history (gs_post.c) */
#define TEXC_SLOTS     (s_map.slots - s_rep_slots - s_post_slots)

/* ---- the GS stream: one VIF1 DMA stream ----
 * Everything for the GS goes through VIF1, in order: GIF packets (register
 * writes, image transfers) as VIF DIRECT segments (PATH2), and VU1 batches
 * (gs_vu1.c) that VU1 turns into GIF packets itself (XGKICK, PATH1). Each
 * DIRECT segment ends with an EOP tag so the GIF can switch paths, and one
 * that follows a VU1 batch starts with a FLUSH (the batch kicked first). */
#define PKT_QW 16384
typedef struct { uint64_t lo, hi; } __attribute__((aligned(16))) qword;
#define PKTS 5                          /* one being written, one on its way, one waiting (vif1_kick); two more to keep a world in (gs_samples.c) */
static qword s_pkt_memory[PKTS][PKT_QW] __attribute__((aligned(64)));
/* Where the EE writes them. Through the data cache, a new line of a packet
 * is read from memory first, only to be overwritten, pushes a line of the
 * renderer's own data out, and has to be written back before the DMA reads
 * it. The uncached accelerated window (3010_0000h up) does none of that:
 * stores are gathered into quadwords and go straight out. Which of the two
 * is faster depends on how the machine merges them, so gsb_init times both
 * (packet_window). Nothing may read a packet back through it: a load there
 * waits for the bus. */
static qword (*s_pkt)[PKT_QW] = s_pkt_memory;
/* The stream goes to VIF1 as a DMA chain (source chain mode, tags sent:
 * TTE), so that bulk data already in EE memory (the far land's vertices and
 * quads) is read by the DMA controller where it lies (REF tags) instead of
 * being copied into the stream by the EE. What the EE writes sits under CNT
 * tags: s_pkt[s_cnt] is the open one (a placeholder until it is closed with
 * its count); a tag's upper 64 bits go to the VIF as two VIF codes (NOPs,
 * or a REF's UNPACK). An END tag closes the chain at each send. */
static int s_cur, s_n = 1;                /* current buffer, qwords used (s_pkt[s_cur][0]: the first CNT tag) */
static int s_pair_tail;                 /* pending VRAM row pair, invalid after DMA submission */
static int s_cnt;                         /* index of the open CNT tag */
static uint32_t s_ref_qw;                 /* qwords the open chain reads by reference (hw_stats) */
static int s_ref_dirty;                   /* referenced data was written since the last cache write-back */
/* Short writes into persistent tile arrays. Large writes, fragmented
 * updates and producers without bounds still take the full write-back. */
uint32_t g_ref_full_flushes, g_ref_range_syncs, g_ref_fragmented, g_ref_large;
static struct { uintptr_t lo, hi; } s_ranges[8];
static unsigned s_nranges;
static uintptr_t s_dirty_bytes;
/* Only the terrain program leaves the material region at 13..140 intact. */
static int s_far_material_qw;
/* Context 1 is shared by W blits and the ground detail pass. The texture
 * itself lives longer than the registers, until its slot is repurposed. */
static int s_detail_valid, s_detail_at = -1;
void gsb_ref_written(void) { s_ref_dirty = 1; s_nranges = 0; s_dirty_bytes = 0; }

void gsb_ref_range(const void *p, uint32_t bytes)
{
    if (!bytes || s_ref_dirty) return;
    if (bytes >= 8192) {
        if (bytes >= 8192) ++g_ref_large;
        gsb_ref_written(); return;
    }
    uintptr_t lo = (uintptr_t)p & ~(uintptr_t)63;
    uintptr_t hi = ((uintptr_t)p + bytes + 63) & ~(uintptr_t)63;
    /* Sorted, disjoint lines. Sequential terrain writes normally extend
     * only the last range. A bridge may absorb several old ranges. */
    unsigned first = s_nranges;
    while (first && s_ranges[first - 1].hi >= lo) --first;
    unsigned end = first;
    while (end < s_nranges && s_ranges[end].lo <= hi) {
        if (s_ranges[end].lo < lo) lo = s_ranges[end].lo;
        if (s_ranges[end].hi > hi) hi = s_ranges[end].hi;
        s_dirty_bytes -= s_ranges[end].hi - s_ranges[end].lo;
        ++end;
    }
    /* At capacity bridge at most one clean cache line instead of forcing
     * a full writeback for a ninth small region. Charge the gap too. */
    if (first == end && s_nranges == 8) {
        if (first && lo - s_ranges[first - 1].hi <= 64) {
            --first;
            s_dirty_bytes -= s_ranges[first].hi - s_ranges[first].lo;
            lo = s_ranges[first].lo;
        } else if (end < s_nranges && s_ranges[end].lo - hi <= 64) {
            s_dirty_bytes -= s_ranges[end].hi - s_ranges[end].lo;
            hi = s_ranges[end++].hi;
        }
    }
    s_dirty_bytes += hi - lo;
    if ((first == end && s_nranges == 8) || s_dirty_bytes >= 8192) {
        if (first == end && s_nranges == 8) ++g_ref_fragmented;
        else ++g_ref_large;
        gsb_ref_written(); return;
    }
    if (first == end) {
        for (unsigned j = s_nranges; j > first; --j) s_ranges[j] = s_ranges[j - 1];
    } else if (end > first + 1) {
        for (unsigned j = end; j < s_nranges; ++j) s_ranges[first + 1 + j - end] = s_ranges[j];
    }
    s_nranges = first + 1 + (s_nranges - end);
    s_ranges[first].lo = lo;
    s_ranges[first].hi = hi;
}

static void ref_writeback(void)
{
    if (!s_ref_qw) return;
    if (s_ref_dirty) { ++g_ref_full_flushes; FlushCache(0); }
    else {
        g_ref_range_syncs += s_nranges;
        for (unsigned i = 0; i < s_nranges; ++i)
            SyncDCache((void *)s_ranges[i].lo, (void *)s_ranges[i].hi);
    }

    s_nranges = 0;
    s_dirty_bytes = 0;
    s_ref_dirty = 0;
}
static int s_tag;                         /* index of the open A+D tag, -1 = none */
static int s_dir = -1;                    /* index of the open DIRECT segment's VIF header, -1 = none */
static int s_dir_draws;                   /* it draws: once for every place (world_direct, gs_samples.c); 2: and goes on from a packet before */
static int s_after_vu;                    /* the last thing in the stream was a VU1 batch */
static int s_dma_busy;
/* REF ownership follows the chain, including automatic packet splits.
 * A VIF1 DMA completion releases EE source bytes. GS scanout and FINISH
 * are separate and unchanged. */
static volatile uint32_t s_sent, s_started;      /* packets handed over, and started */
static uint32_t s_ref_pending, s_ref_reading, s_ref_seq[8];     /* (seq: the last packet that reads arena n) */
/* A 3D world whose packets are kept, to be drawn band by band (gs_samples.c):
 * where they are, what they read, and every FRAME in them. */
#define WORLD_PKTS (PKTS - 2)
#define WORLD_FRAMES 32
static struct {
    int state;                          /* 1: being written, -1: it could not be repeated, and is drawn as if there were no smoothing */
    int samples, packets;
    int turns, places;                  /* an emulator: the whole world once a sample, not once a band (gs_samples.c); the samples a packet goes to at once */
    int t, bands, rows, x0, x1, y0, y1; /* the target, the screen's bands, their rows, the rectangle that is averaged */
    int view;                           /* which part of it is drawn in (world_view) */
    int place;                          /* quadwords of a place */
    int drawn;                          /* something is to be seen in it */
    int direct;                         /* a band's last sample goes straight into the picture (gs_samples.c) */
    uint64_t scissor;                   /* ... as a scissor */
    uint32_t clock, arenas, fog_sets;
    int buffer[WORLD_PKTS], qwords[WORLD_PKTS];
} s_world;
#define DETAIL_MASK (0xFF000000ull << 32)       /* FRAME_1 of GROUND DETAIL (gs_detail.c): the second look at the ground leaves the mask bit */
static inline int world_kept(void) { return __builtin_expect(s_world.state > 0, 0); }
static uint16_t s_img_read[512];        /* the rows of the VRAM image it took palettes from: a bit for 64 pixels */
extern uint32_t g_samples_spoiled[5];
enum { SPOILT_SLOT, SPOILT_PALETTE, SPOILT_IMAGE, SPOILT_SIZE, SPOILT_VIEW };
static void world_give_up(void);
static void world_screen(void);
static int world_view(uint64_t scissor);
/* before whatever spoils it is written */
static inline void world_spoilt(int why)
{
    if (s_world.state > 0) { ++g_samples_spoiled[why]; world_give_up(); }
}
/* what was last used at `used` (s_use_clock) is about to be overwritten in GS memory */
static inline void world_reuses(uint32_t used, int why)
{
    if (__builtin_expect(s_world.state > 0 && (int32_t)(used - s_world.clock) > 0, 0)) world_spoilt(why);
}
/* the VRAM image (gs_vram.c): a palette of n colours read, a rectangle written */
static inline uint16_t world_columns(int x, int w) { return (uint16_t)((2u << ((x + w - 1 - IMG_X0) >> 6)) - (1u << ((x - IMG_X0) >> 6))); }
static inline void world_reads_image(int x, int y, int n) { if (s_world.state > 0) s_img_read[y & 511] |= world_columns(x, n); }
static inline void world_writes_image(int x, int y, int w, int h)
{
    if (s_world.state <= 0) return;
    for (int j = y; j < y + h; ++j) if (s_img_read[j & 511] & world_columns(x, w)) { world_spoilt(SPOILT_IMAGE); return; }
}
/* the fog's sets of palettes in the palette area (gs_fogpal.c) */
static inline void world_reads_fog(int set) { if (s_world.state > 0) s_world.fog_sets |= 1u << set; }
static inline void world_loads_fog(int set) { if (s_world.fog_sets >> set & 1) world_spoilt(SPOILT_PALETTE); }

static inline void ref_submit(void)
{
    if (s_world.state > 0) s_world.arenas |= s_ref_pending;
    s_ref_reading |= s_ref_pending;       /* (both may be on their way: cleared by gs_dma_wait) */
    for (int i = 0; i < 8; ++i) if (s_ref_pending >> i & 1) s_ref_seq[i] = s_sent;
    s_ref_pending = 0;
}
static int s_stream_finished; /* acknowledged FINISH since last VIF submission */

#define GIF_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((uint64_t)(nloop) | (uint64_t)(eop) << 15 | (uint64_t)(pre) << 46 | (uint64_t)(prim) << 47 | \
     (uint64_t)(flg) << 58 | (uint64_t)(nreg) << 60)
#define GIF_AD 0x0E
#define VIF_NOP       0x00000000u
#define VIF_STCYCL11  0x01000101u
#define VIF_FLUSH     0x11000000u
#define VIF_MSCAL(a)  (0x14000000u | (a))
#define VIF_MPG(n, a) (0x4A000000u | ((uint32_t)(n) & 0xFF) << 16 | (a))
#define VIF_DIRECT(n) (0x50000000u | (n))
#define VIF_UNPACK_V4_32(n, a) (0x6C000000u | ((uint32_t)(n) & 0xFF) << 16 | (a))
static inline void vif_qword(qword *q, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3)
{
    q->lo = (uint64_t)w0 | (uint64_t)w1 << 32;
    q->hi = (uint64_t)w2 | (uint64_t)w3 << 32;
}
#define DMA_TAG(id, qwc, addr) ((uint64_t)(qwc) | (uint64_t)(id) << 28 | (uint64_t)(uint32_t)(addr) << 32)
enum { DMA_REFE = 0, DMA_CNT = 1, DMA_REF = 3, DMA_END = 7 };
static inline void cnt_close(void)
{
    s_pkt[s_cur][s_cnt].lo = DMA_TAG(DMA_CNT, s_n - s_cnt - 1, 0);
    s_pkt[s_cur][s_cnt].hi = 0;                                  /* (VIF NOP, NOP) */
}

static void gsb_vu_close(void);            /* gs_vu1.c: end the open VU1 batch */
/* ---- the cache or the uncached accelerated window for the packets ----
 * 64 KB of register writes each way, as the renderer makes them (two stores
 * a quadword), with what makes them visible to the DMA. */
uint32_t g_packet_cycles[2];            /* EE clocks for the 64 KB: cached, window */
static void packet_window(void)
{
#if defined(_EE) && !defined(HOST_GS)
    qword *const at[2] = { s_pkt_memory[0], (qword *)(((uintptr_t)s_pkt_memory & 0x1FFFFFFFu) | 0x30000000u) };
    enum { N = 4096 };
    for (int way = 0; way < 2; ++way) {
        g_packet_cycles[way] = ~0u;
        for (int pass = 0; pass < 4; ++pass) {      /* (the best of four: interrupts come in between) */
            uint32_t from, to;
            FlushCache(0);
            __asm__ volatile("sync.l\n mfc0 %0, $9" : "=r"(from));
            for (volatile uint64_t *q = &at[way][0].lo, *end = q + 2 * N; q != end; q += 2) { q[0] = (uintptr_t)q; q[1] = pass; }
            if (!way) SyncDCache(at[0], at[0] + N);
            __asm__ volatile("sync.l\n mfc0 %0, $9" : "=r"(to));
            if (to - from < g_packet_cycles[way]) g_packet_cycles[way] = to - from;
        }
    }
    FlushCache(0);                                  /* (no line of theirs may be written back later) */
    if (g_packet_cycles[1] < g_packet_cycles[0])
        s_pkt = (qword (*)[PKT_QW])(((uintptr_t)s_pkt_memory & 0x1FFFFFFFu) | 0x30000000u);
    rt_log("GS: packets %s: 64 KB took %u clocks through the cache, %u through the uncached accelerated window\n",
           s_pkt == s_pkt_memory ? "cached" : "uncached accelerated", (unsigned)g_packet_cycles[0], (unsigned)g_packet_cycles[1]);
#endif
}

/* ---- packets queued for VIF1 ----
 * The end of one packet starts the next from the DMA interrupt, so the EE
 * waits for VIF1 only when both other buffers are still in use. It used to
 * stand in every hand-over until the packet before had been read, which is
 * until VU1 had run it (5 to 8 ms a picture in a city, docs/SPEED_AUDIT.md).
 * A picture that is finished but not yet shown holds the queue: nothing may
 * draw into the buffer still on the screen. The vertical blank's handler
 * shows it and lets the queue go (gs_display.c, flip_now), where the EE used
 * to stand until the blank. */
#define D1_CHCR (*(volatile uint32_t *)0x10009000)
#define D1_QWC  (*(volatile uint32_t *)0x10009020)
#define D1_TADR (*(volatile uint32_t *)0x10009030)
static volatile int s_flip_pending;              /* a picture waits for the blank */
/* A flip can stand in the queue itself: a place without a packet (display_fb_queued,
 * gs_display.c). The chains behind it wait until the GS has finished the picture
 * before it (its FINISH) and the blank has shown it; the EE does not. */
static volatile int s_flips;
static void flip_ready(uint64_t fb);
static inline int flips_open(void) { return s_flip_pending | s_flips; }
#define QUEUE 32                                 /* (a picture's passes: 16 and 4 at most) */
static struct { const qword *volatile at; volatile int n, pass; volatile uint64_t fb; } s_queue[QUEUE];   /* (at NULL: a flip to fb) */
static uint32_t s_pkt_seq[PKTS];
static void world_move(int pass);               /* (gs_samples.c) */
/* How long the channel is at work, a picture: VU1 and the GS behind it hold it up, so
 * that is their work too. Kept by whoever starts a chain and whoever sees it end. */
static volatile struct { uint32_t began, open, sum, last; } s_load;
static inline uint32_t clock_stamp(void);
static inline void load_end(uint32_t now) { if (s_load.open) { s_load.sum += now - s_load.began; s_load.open = 0; } }
static inline void vif1_kick(void)               /* (interrupts off, or in a handler) */
{
    if (s_flip_pending || (D1_CHCR & 0x100) || s_started == s_sent) return;
    const uint32_t k = s_started % QUEUE;
#ifdef AC3_NATIVE_PS2
    const uint32_t now = clock_stamp();
    load_end(now);
    if (!s_queue[k].at) {                        /* (asked again in the blank, and by whoever waits) */
        if (!(*GS_REG_CSR & 2)) return;
        *GS_REG_CSR = 2;
        s_started++; s_flips--;
        s_load.last = s_load.sum; s_load.sum = 0;
        flip_ready(s_queue[k].fb);
        return;
    }
#endif
    if (s_queue[k].pass) world_move(s_queue[k].pass);
    D1_QWC = 0;
    D1_TADR = (uint32_t)(uintptr_t)s_queue[k].at & 0x1FFFFFFF;
    s_started++;
#ifdef AC3_NATIVE_PS2
    s_load.began = now; s_load.open = 1;
#endif
#ifdef HOST_GS
    dma_channel_send_chain(DMA_CHANNEL_VIF1, (void *)s_queue[k].at, s_queue[k].n, DMA_FLAG_TRANSFERTAG, 0);
#else
    __asm__ volatile("sync.l");
    D1_CHCR = 0x145;                             /* from memory, source chain, tags sent, start */
    __asm__ volatile("sync.l");
#endif
}
#include "gs_clock.h"
static inline void mpl_idle(uint32_t start);
static inline void mpl_idle_packet(uint32_t start, uint32_t seq);
/* The EE's time to spare: what the last picture spent waiting for a blank. Work
 * that can wait (the land's bake behind the flight, gs_display.c) takes its
 * share from there, and next to nothing when a picture had none. */
static struct { uint32_t now, last; } s_idle;
static inline int flight_reserve(uint32_t start);
uint32_t display_spare(uint32_t steady, uint32_t least, uint32_t most);
static inline uint32_t clock_stamp(void)
{
    uint32_t c;
    __asm__ volatile("mfc0 %0, $9" : "=r"(c) :: "memory");
    return c;
}
static int vif1_done(int channel)
{
    (void)channel;
    if (!(D1_CHCR & 0x100)) {
        s_clock.done = clock_stamp();
        load_end(s_clock.done);
        s_clock.seq = s_started;
        ++s_clock.serial;
    }
    vif1_kick();
    ExitHandler();
    return 0;
}
static uint32_t vif1_completed(void)
{
    /* A busy channel cannot take another chain. Sampling the sequence
     * FIRST gives a conservative lower bound if the ISR starts the next
     * chain in between. Only the idle/kick path needs the critical section. */
    const uint32_t started = s_started;
    if (D1_CHCR & 0x100) return started - 1;
    DIntr();
    vif1_kick();
    const uint32_t n = s_started - ((D1_CHCR & 0x100) != 0);
    EIntr();
    return n;
}
static void vif1_wait(uint32_t seq)
{
    const uint32_t start = prof_now();
    while ((int32_t)(vif1_completed() - seq) < 0)
        /* A timed-out channel still owns its source buffer. Stop before reuse. */
        if (prof_now() - start > 294912000u) rt_fatal("GS: VIF1 packet DMA timed out");
}
/* a finished chain of n qwords, in memory, behind those already queued;
 * pass: the kept world begins again with it, for that pass */
static inline void queue_packet(const qword *at, int n, int pass)
{
    const uint32_t k = s_sent % QUEUE;
    if (__builtin_expect((int32_t)(s_sent - s_started) >= QUEUE, 0)) vif1_wait(s_sent - QUEUE + 1);
    s_queue[k].at = at; s_queue[k].n = n; s_queue[k].pass = pass;
    DIntr();
    s_sent++;
    vif1_kick();
    EIntr();
}
/* Keep the existing VIF metric comparable across builds. Queue saturation,
 * REF retirement and replay have their own fences. */
static inline void vif1_submit_wait(uint32_t seq, int ring)
{
#ifdef AC3_NATIVE_PS2
    const uint32_t serial = s_clock.serial, flips = s_clock.flips;
    const int pending = s_flip_pending;
    const uint32_t start = prof_now();
#ifndef AC3_TEST_SCRIPT
    if (pending &&
        flight_reserve(start)) mpl_idle(start);
#endif
#endif
    vif1_wait(seq);
#ifdef AC3_NATIVE_PS2
    const uint32_t ticks = prof_now() - start;
    clock_wait(seq, pending, serial, flips, start, ticks);
    hw_stats.vif_ticks += ticks;
    if (pending) { hw_stats.vif_gate_ticks += ticks; s_idle.now += ticks; }
    if (ring) {
        hw_stats.vif_ring_ticks += ticks;
        ++hw_stats.packet_waits;
    }
#else
    (void)ring;
#endif
}
static void gs_dma_wait(void)
{
    if (!s_dma_busy) return;
    vif1_submit_wait(s_sent, 0);
    s_dma_busy = 0;
    s_ref_reading = 0;
}

static void close_tag(void)
{
    if (s_tag >= 0) {
        int n = s_n - s_tag - 1;
        s_pkt[s_cur][s_tag].lo = GIF_TAG(n, 0, 0, 0, 0, 1);
        s_pkt[s_cur][s_tag].hi = GIF_AD;
        s_tag = -1;
    }
}

/* GIF data follows: a DIRECT segment must be open */
static void world_direct_open(int kind), world_direct_again(int body, int qwords);
static inline void open_direct(void)
{
    if (__builtin_expect(s_dir < 0, 0)) {
        gsb_vu_close();
        if (__builtin_expect(s_dir_draws, 0)) world_direct_open(2);
        else s_dir = s_n++;
    }
}
/* A primitive is about to set up its state and go to the GS by the EE's own hand
 * (not through VU1): see world_direct, gs_samples.c */
static void world_direct(void);
static inline void draw_begin(void) { if (world_kept() && s_dir_draws != 1) world_direct(); }
static void close_direct(void)
{
    close_tag();
    if (s_dir < 0) { s_dir_draws = 0; return; }
    const int draws = s_dir_draws, body = s_dir + 1;
    s_dir_draws = 0;
    s_pkt[s_cur][s_n].lo = GIF_TAG(0, 1, 0, 0, 0, 0);    /* EOP: the GIF may change path now */
    s_pkt[s_cur][s_n].hi = 0;
    s_n++;
    vif_qword(&s_pkt[s_cur][s_dir], VIF_NOP, VIF_NOP, s_after_vu ? VIF_FLUSH : VIF_NOP, VIF_DIRECT(s_n - s_dir - 1));
    s_after_vu = 0;
    s_dir = -1;
    if (__builtin_expect(draws, 0)) world_direct_again(body, s_n - body);
}

static void world_single(void);
#ifdef AC3_TEST_SCRIPT
static void gs_packet_check(const qword *pkt, int n);   /* gs_check.c */
#endif
#ifdef AC3_NATIVE_PS2
static void flight_flip_commit(int block);
static int in_vblank(void);
#endif

/* (test builds: is an image transfer still short of data? Whatever comes next
 * would be taken for the rest of it) */
static int s_image_to;
static inline void image_check(void)
{
#ifdef AC3_TEST_SCRIPT
    if (s_image_to && s_n < s_image_to) rt_fatal("GS: an image transfer was cut, %d qwords short\n", s_image_to - s_n);
    s_image_to = 0;
#endif
}

void gsb_flush(void)
{
    ZONE(Z_G_FLUSH);
    image_check();
    gsb_vu_close();
    const int draws = s_dir >= 0 && s_dir_draws;
    close_direct();
    if (draws) s_dir_draws = 2;             /* (what comes next belongs to it: open_direct) */
    if (s_n <= 1 && s_cnt == 0) return;
    if (s_n == s_cnt + 1) --s_n;  /* trailing empty CNT becomes END */
    else cnt_close();
    s_pkt[s_cur][s_n].lo = DMA_TAG(DMA_END, 0, 0); s_pkt[s_cur][s_n].hi = 0;
    s_n++;
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_PROF_NATIVE) && !defined(AC3_NO_GS_CHECK)   /* (profiles measure the renderer, not its checker) */
    gs_packet_check(s_pkt[s_cur], s_n);
#endif
    /* Write back the new list while VIF1 consumes the immutable old
     * list. Arena ownership is still retired only by gs_dma_wait. */
#ifdef AC3_NATIVE_PS2
    const uint32_t ref_start = prof_now();
#endif
    ref_writeback();
#ifdef AC3_NATIVE_PS2
    const uint32_t ref_elapsed = prof_now() - ref_start;
    hw_stats.ref_ticks += ref_elapsed;
#endif
#ifdef AC3_NATIVE_PS2
    const uint32_t send_start = prof_now();
#endif
    if (s_pkt == s_pkt_memory) SyncDCache(s_pkt[s_cur], s_pkt[s_cur] + s_n);
    s_pkt_seq[s_cur] = s_sent + 1;
    if (s_world.state > 0) {
        if (s_world.packets == WORLD_PKTS) { ++g_samples_spoiled[SPOILT_SIZE]; world_single(); }
        else { s_world.buffer[s_world.packets] = s_cur; s_world.qwords[s_world.packets++] = s_n; }
    }
    queue_packet(s_pkt_memory[s_cur], s_n, 0);
#ifdef AC3_NATIVE_PS2
    hw_stats.send_ticks += ref_elapsed + (prof_now() - send_start);
    hw_stats.packets++;
    hw_stats.send_qwords += s_n;
    hw_stats.ref_qwords += s_ref_qw;
#endif
    s_stream_finished = 0;
    ref_submit();
    s_dma_busy = 1;
    s_pair_tail = 0;
    s_cur = (s_cur + 1) % PKTS;
    if ((int32_t)(vif1_completed() - s_pkt_seq[s_cur]) < 0)
        vif1_submit_wait(s_pkt_seq[s_cur], 1);
    s_n = 1; s_cnt = 0; s_ref_qw = 0;
}

/* qwc qwords at data (16-byte aligned, in EE memory, unchanged until the
 * stream has been sent: gs_dma_wait), read by the DMA controller in place,
 * after the two VIF codes v0, v1 (an UNPACK for them, say). The codes must
 * leave the VIF expecting no more data than qwc qwords hold. */
static inline __attribute__((always_inline)) void dma_ref(uint32_t arena_bit, const void *data, int qwc, uint32_t v0, uint32_t v1)
{
    if (s_n + 4 >= PKT_QW) gsb_flush();
    /* Adjacent REFs need no zero-length CNT or its two NOPs.
     * Reserve a fresh placeholder only after writing this tag. */
    if (s_n == s_cnt + 1) --s_n;
    else cnt_close();
    s_pkt[s_cur][s_n].lo = DMA_TAG(DMA_REF, qwc, (uint32_t)(uintptr_t)data & 0x7FFFFFF0u);
    s_pkt[s_cur][s_n].hi = (uint64_t)v0 | (uint64_t)v1 << 32;
    s_n++;
    s_cnt = s_n++;                                               /* the next CNT, open */
    s_ref_pending |= arena_bit;
    s_ref_qw += (uint32_t)qwc;
}

#define ROOM_AGAIN 20                           /* (what world_direct_again adds: a CNT and two tags a place) */
static inline void room(int qw)
{
#ifdef AC3_NATIVE_PS2
    if (s_flip_pending && in_vblank()) flight_flip_commit(0);
#endif
    if (s_n + qw + 4 + ROOM_AGAIN >= PKT_QW) gsb_flush();
}

/* The stream so far all the way to the GS, VU1 included: when it ends with
 * a VU1 batch, a VIF FLUSH (end of the microprogram and of its PATH1
 * transfers) goes last, so that the DMA's end means the GS has it all. A
 * readback turns the bus round; VU1 still kicking then would be cut off. */
static void gsb_drain(void)
{
    gsb_vu_close();
    close_direct();
    if (s_after_vu) {
        room(1);
        vif_qword(&s_pkt[s_cur][s_n++], VIF_NOP, VIF_NOP, VIF_NOP, VIF_FLUSH);
        s_after_vu = 0;
    }
    gsb_flush();
    gs_dma_wait();
}

/* REF reads EE memory asynchronously. Retire both the pending chain and
 * the previous submission before a map or replay patch recycles its data. */
void gsb_retire_geometry(void)
{
    if (s_ref_qw) gsb_drain();
    else gs_dma_wait();
}

/* Reclaim only a picture that the new build will overwrite. Pending
 * chains can contain both pictures. A disjoint open chain stays open. */
void gsb_acquire_picture(uint32_t bit)
{
    if (!((s_ref_pending | s_ref_reading) & bit)) return;
#ifdef AC3_NATIVE_PS2
    const uint32_t start = prof_now();
    ++hw_stats.arena_conflicts;
    if (s_ref_pending & bit) ++hw_stats.arena_drains;
#endif
    if (s_ref_pending & bit) gsb_drain();
    else {                              /* (no packet after the last that reads it: one may wait for a blank) */
#if defined(AC3_NATIVE_PS2) && !defined(AC3_TEST_SCRIPT)
        for (int i = 0; i < 8; ++i) if (bit >> i & 1 && flight_reserve(start)) mpl_idle_packet(start, s_ref_seq[i]);
#endif
        for (int i = 0; i < 8; ++i) if (bit >> i & 1) vif1_wait(s_ref_seq[i]);
        s_ref_reading &= ~bit;
    }
#ifdef AC3_NATIVE_PS2
    const uint32_t dt = prof_now() - start;
    hw_stats.arena_ticks += dt;
    s_idle.now += dt;
    ep_stats.list_wait += dt;
    if (dt > ep_stats.list_wait_peak) ep_stats.list_wait_peak = dt;
    hw_max(&hw_stats.arena_max, dt);
#endif
}

static inline void ad(uint64_t reg, uint64_t val)
{
    if (__builtin_expect(s_n + 5 + ROOM_AGAIN >= PKT_QW, 0)) gsb_flush();      /* closes the tag */
    open_direct();
    if (s_tag < 0) s_tag = s_n++;
    qword *q = &s_pkt[s_cur][s_n++];
    q->lo = val; q->hi = reg;
    if (s_n - s_tag - 1 >= 0x7000) close_tag();
}

/* room for k A+D register writes in the open tag; then ad_put() needs no checks */
static inline qword *ad_reserve(int k)
{
    if (__builtin_expect(s_n + k + 5 + ROOM_AGAIN >= PKT_QW, 0)) gsb_flush();
    open_direct();
    if (s_tag < 0) s_tag = s_n++;
    else if (__builtin_expect(s_n - s_tag - 1 + k >= 0x7000, 0)) { close_tag(); s_tag = s_n++; }
    qword *q = &s_pkt[s_cur][s_n];
    s_n += k;
    return q;
}
#define AD_PUT(q, reg, val) do { (q)->lo = (val); (q)->hi = (reg); (q)++; } while (0)

/* the bits of a float, for ST and Q */
static inline uint32_t fbits(float f) { union { float f; uint32_t u; } c = { f }; return c.u; }

int g_gs_output;                     /* VIDEO OUTPUT setting: 0 480i, 1 480p, 3 1080i (2 was 720p) */
int g_gs_wide;                       /* SCREEN setting: 16:9 (1080i draws 640 wide, else 480) */

/* ---- GS register state cache ---- */
static uint64_t s_tex0 = ~0ull, s_clamp = ~0ull, s_test = ~0ull, s_alpha = ~0ull, s_texclut = ~0ull;
/* The shadows above say what the GS is known to hold, ~0 when unknown (a
 * staging copy wrote over it, or a palette has to load again on the next
 * TEX0 write). What was last asked for is kept apart: a switch that edits
 * one field (the palette of TEX0, the Z bits of TEST) starts from that, never
 * from the "unknown" marker (TEX0 ~0 is texture block 16383, a format the GS
 * does not have: polygons drawn grey or with garbage). */
static uint64_t s_tex0_want, s_test_want;
/* DRAW PATH overlay (hidden setting `drawpath`, docs/PLATFORM.md): 1 tints
 * each primitive by the path that drew it, 2 by where its texels came from */
int g_gs_drawpath;
enum { DP_WORLD, DP_ENTRY, DP_GPU, DP_SPRITE };
static int s_tex_src;                         /* (tex_bind: 0 page, 1 replacement, 2 image) */
static inline void dp_tint(uint32_t *r, uint32_t *g, uint32_t *b, int path, int tex)
{
    static const uint32_t k_path[4] = { 0x40FF40, 0x4080FF, 0xFF4040, 0xFFE040 };
    static const uint32_t k_src[3] = { 0xFF5050, 0xFF40FF, 0x50FF50 };
    if (!g_gs_drawpath || (g_gs_drawpath == 2 && !tex)) return;
    const uint32_t t = g_gs_drawpath == 1 ? k_path[path] : k_src[s_tex_src];
    *r = ((*r * (t & 255)) >> 8) + ((t & 255) >> 3);
    *g = ((*g * ((t >> 8) & 255)) >> 8) + (((t >> 8) & 255) >> 3);
    *b = ((*b * (t >> 16)) >> 8) + ((t >> 16) >> 3);
}
/* the primitive tex_bind is binding for (its screen corners in PS1 pixels,
 * depths, whether ST and Q carry them): a mipmapped replacement's level
 * comes from them (gs_imgcache.c, tex_mip) */
static int s_bind_n, s_bind_persp;
static float s_bind_x[4], s_bind_y[4], s_bind_z[4];
static uint64_t s_tex1_base = ~0ull;          /* TEX1 as the filtering last set it (gsb_set_filter) */
static uint64_t s_miptbp = ~0ull;             /* MIPTBP1_2 shadow */
static int s_page_lazy;                       /* the state's page is not looked up yet (gs_imgcache.c, tex_page) */
static int s_lazy_tpx, s_lazy_tpy, s_lazy_depth;
static uint64_t s_page_clamp;                 /* the state's CLAMP (apply_state) */
static int s_fba = -1, s_dthe = -1, s_pabe = -1;

/* ---- render targets (gs_targets.c) ----
 * One per displayed PS1 framebuffer, scaled (s_sfx, s_sfy); every primitive
 * draws into the target its draw area falls in, through drawing context 2
 * (context 1 is not used for drawing). */
typedef struct { int valid, x, y, w, h, fbp; } HiresTarget;
static HiresTarget s_hr[2] = { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 80 } };
static uint8_t s_hr_drawn[2];   /* drawn into since its last scanlines (gs_post.c) */
/* Target scale per axis, 16.16: 2x (480 lines), 1x (RESOLUTION 240 LINES),
 * or 1080i: 640 / 480 across (16:9 / 4:3) by 540 lines down. */
static int32_t s_sfx = 2 << 16, s_sfy = 2 << 16;
static inline int sxp(int px) { return (int)(((int64_t)px * s_sfx) >> 16); }     /* PS1 pixels -> target pixels */
static inline int syp(int px) { return (int)(((int64_t)px * s_sfy) >> 16); }
static inline int sxp_up(int px) { return (int)(((int64_t)px * s_sfx + 0xFFFF) >> 16); }
static inline int syp_up(int px) { return (int)(((int64_t)px * s_sfy + 0xFFFF) >> 16); }
static inline int scale_whole(void) { return !(s_sfx & 0xFFFF) && !(s_sfy & 0xFFFF); }
static int s_hr_draw = -1;           /* target of the primitive being drawn, -1 = none (dropped) */
static int s_hr_off;                 /* no targets: a 24-bit screen (the movie frame is over them) */
extern int g_gs_hires;               /* the RESOLUTION setting (gs_targets.c) */
static int s_hr_cur = -1;            /* target context 2 is bound to */
static uint64_t s_scissor2 = ~0ull;
static void hires_select(int clip_x0, int clip_y0, int clip_x1, int clip_y1);
static void targets_load(int x, int y, int w, int h, const uint16_t *src, int stride);
static int target_readback(int x, int y, int w, int h);
/* a PS1 GS coordinate (12.4, offset 1024) into the targets' */
static inline int txx_far(int v) { return (int)(((int64_t)(v - (1024 << 4)) * s_sfx) >> 16) + (1024 << 4); }
static inline int txy_far(int v) { return (int)(((int64_t)(v - (1024 << 4)) * s_sfy) >> 16) + (1024 << 4); }
static inline int txx(int v) { return txx_far(v) & 0xFFFF; }
static inline int txy(int v) { return txy_far(v) & 0xFFFF; }
/* The GS counts to 4095 pixels and begins again. The PS1's coordinates go
 * 1023 past the picture on either side; at twice its size what lies 512 to
 * the left or above comes out at the far right: a line of the compass's ring,
 * both ends out of sight, ran through the whole picture (December 2026). So who
 * draws from game coordinates asks this for the box of what he draws (in PS1
 * pixels), and cuts it (gs_cut.c). */
static inline int past_reach(int x0, int y0, int x1, int y1)
{
    return (txx_far((x0 + 1024) << 4) | txy_far((y0 + 1024) << 4)) < 0 || txx_far((x1 + 1025) << 4) > 0xFFFF || txy_far((y1 + 1025) << 4) > 0xFFFF;
}

/* ---- Z buffer (the 3D world, context 2) ----
 * The 3D world's primitives whose vertices have a known depth are drawn with
 * a Z test (GREATER: nearer is larger, zval_sz) and, unless
 * semi-transparent, a Z write; everything else (sky, HUD, 2D, unknown depth)
 * with the test set to ALWAYS and no write, in the game's own order. Mode:
 * 0 no Z, 1 test and write, 2 test only. */
static int s_zmode_cur = -1;
static int s_world_z;                /* the list walk is inside the 3D world's entries */
/* (GREATER: of two surfaces at one depth the first drawn stays. It was meant
 * to be GREATER OR EQUAL, but s_test_want's own ALWAYS is or-ed to it, and
 * everything since was made to look right this way.) */
static inline uint64_t ztest_bits(int mode) { return (1ull << 16) | (uint64_t)(mode ? 3 : 1) << 17; }
static void z_apply(int mode)
{
    if (mode == s_zmode_cur) return;
    s_zmode_cur = mode;
    ad(GS_REG_TEST_2, s_test_want | ztest_bits(mode));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, Z_PSM, mode != 1));
}
/* Primitives in the world without depths of their own (sprites,
 * effect polygons: smoke, clouds, the engines' heat haze, flashes) are
 * tested against the Z buffer at the depth of the ordering-table entry they
 * are in (entry n holds depths 8n..8n+7, Z units are depth / 4), a little
 * nearer to stay on the surfaces they lie on, and write none. With the
 * opaque world drawn first as one batch, drawing them with no test put a
 * cloud or a far smoke trail over a nearer plane (the plane looked
 * see-through) and the heat haze over the plane's own body; the PS1 got
 * this from the order alone. */
static int s_entry = -1;
void gsb_set_entry(int slot) { s_entry = slot; }
#include "gs_depth.h"
uint32_t g_stands_cut;

/* Register writes through a shadow. Drawing state is context 2's (the
 * targets); TEST_2 also carries the Z test bits. */
static inline void set_reg(uint64_t reg, uint64_t val, uint64_t *shadow)
{
    if (shadow == &s_tex0) s_tex0_want = val;
    else if (shadow == &s_test) s_test_want = val;
#ifdef AC3_TEST_SCRIPT
    /* the shadows use ~0 as "unknown": no register here can hold it (every
     * one has reserved bits), which this checks */
    if (val == ~0ull) { static int n; if (n++ < 4) rt_log("gs check: register %d written as ~0 (the shadows' unknown)\n", (int)reg); }
#endif
    if (*shadow != val) {
        *shadow = val;
        if (reg == GS_REG_TEST_2) ad(reg, val | ztest_bits(s_zmode_cur > 0 ? s_zmode_cur : 0));
        else ad(reg, val);
        /* the CLUT buffer loads on a TEX0 write (CLD 1) from the row TEXCLUT
         * names: a new row needs TEX0 written again, even if unchanged */
        if (reg == GS_REG_TEXCLUT) s_tex0 = ~0ull;
    }
}
/* Texel alpha (TEXA): 40h for texels without the PS1's STP bit, 80h with it
 * (PABE then blends only those, as the PS1 does). A polygon fading out with
 * per-vertex alpha multiplies that alpha by the texel's: STP texels would
 * blend at twice their alpha (a bright band where the ground fades), so
 * while one draws, both are 40h. */
static uint64_t s_texa = ~0ull;
static inline void texa_fade(int on)
{
    set_reg(GS_REG_TEXA, on ? GS_SET_TEXA(0x40, 1, 0x40) : GS_SET_TEXA(0x40, 1, 0x80), &s_texa);
}
static inline void set_flag(uint64_t reg, int val, int *shadow)
{
    if (*shadow != val) {
        *shadow = val;
        ad(reg, (uint64_t)val);
    }
}

/* ---- VRAM tiles: 64x64 halfwords, 16 x 8. Versions bump on EE-side writes;
 * "drawn" marks tiles the GS rendered into since the last TEXFLUSH / ever. */
static uint32_t s_tile_ver[128];
static uint8_t  s_tile_gs[128] AC3_HOT;          /* 1 = GS rendered into it: EE copy stale */
/* Palettes are checked finer than tiles: a version per 16 halfwords of a
 * row (a 16-colour palette), bumped by the writes whose rectangle is known
 * (gsb_upload: CPU uploads and EE copies), and a coarse version per tile
 * bumped by every other change (draws, fills, GS-side copies). A palette is
 * unchanged while both are, so a palette uploaded into a tile no longer
 * makes the GS reload every other palette in that tile (the HUD's and the
 * terrain's share tiles; ~70 reloads a frame in flight before). */
static uint16_t s_seg_ver[512][64];
static uint32_t s_tile_coarse[128];
static int s_precise;                     /* in gsb_upload: segment versions cover the tile writes */
static void seg_bump(int x, int y, int w, int h)
{
    for (int j = 0; j < h; j++) {
        uint16_t *row = s_seg_ver[(y + j) & 511];
        for (int k = x >> 4; k <= (x + w - 1) >> 4; k++) row[k & 63]++;
    }
}
/* The 16 rows under each 240-line framebuffer (240..255, 496..511) share
 * their tiles with the bottom of the picture, drawn every frame, but the
 * game keeps data there (the sky strips it copies into the terrain's
 * palette per depth band, the radar's work area): bit tx = the GS drew in
 * those rows of tile column tx since its last readback. A copy from there
 * needs no readback while its bit is clear. */
static uint16_t s_strip_gs[2];
static inline uint16_t strip_cols(int x0, int y0, int x1, int y1, int s)
{
    const int r0 = 240 + 256 * s, r1 = r0 + 15;
    if (y1 < r0 || y0 > r1 || x1 < x0) return 0;
    if (x1 - x0 >= 1023) return 0xFFFF;
    const int t0 = (x0 & 1023) >> 6, t1 = (x1 & 1023) >> 6;
    uint16_t m = 0;
    for (int t = t0; ; t = (t + 1) & 15) { m |= (uint16_t)(1u << t); if (t == t1) break; }
    return m;
}
static inline void strip_mark(int x0, int y0, int x1, int y1)
{
    s_strip_gs[0] |= strip_cols(x0, y0, x1, y1, 0);
    s_strip_gs[1] |= strip_cols(x0, y0, x1, y1, 1);
}
typedef struct { uint32_t word[4]; } TileMask;
static TileMask s_drawn;  /* tiles drawn since the last TEXFLUSH (bitmask) */

static void tiles_rect(int x, int y, int w, int h, void (*fn)(int t, int full, void *), void *arg)
{
    if (w <= 0 || h <= 0) return;
    int tx0 = (x & 1023) >> 6, ty0 = (y & 511) >> 6;
    int tx1 = ((x + w - 1) & 1023) >> 6, ty1 = ((y + h - 1) & 511) >> 6;
    if (x + w > 1024) { tx0 = 0; tx1 = 15; }
    if (y + h > 512) { ty0 = 0; ty1 = 7; }
    for (int ty = ty0; ty <= ty1; ty++)
        for (int tx = tx0; tx <= tx1; tx++) {
            int full = x <= tx * 64 && x + w >= tx * 64 + 64 && y <= ty * 64 && y + h >= ty * 64 + 64;
            fn(ty * 16 + tx, full, arg);
        }
}
static inline void mark_tex_dirty(int t) { s_drawn.word[t >> 5] |= 1u << (t & 31); }
static inline int in_mask(int t, const TileMask *mask) { return (mask->word[t >> 5] >> (t & 31)) & 1; }

/* Per-polygon bookkeeping shortcuts. Each is dropped by any change to the
 * tiles it depends on:
 *  - s_marked: tiles already marked GS-drawn with nobody looking at their
 *    versions / drawn bits since (marking them again changes nothing visible);
 *  - the texture memo: the last page looked up and its slot;
 *  - the CLUT memo: the palette the GS last loaded is still current. */
static TileMask s_marked AC3_HOT;
/* texture pages recently looked up (terrain alternates between a few):
 * each entry is dropped when a tile of its page changes */
#define TMEMO_N 8
static struct { int valid, tpx, tpy, depth, slot, blk; TileMask mask; } s_tmemos[TMEMO_N] AC3_HOT;
static int s_tmemo_next;
/* palettes recently looked up: each entry is dropped when a tile of the
 * palette changes or its palette-area row is reloaded */
#define CMEMO_N 8
static struct { int valid, x, y, n, row; TileMask mask; } s_cmemos[CMEMO_N];
static int s_cmemo_next;

static uint32_t s_state_epoch;
/* Texture pages, their smaller levels and what they were made from: moves
 * when one is dropped or replaced, or a tile of the texture area changes. A
 * place in GS memory found under one value holds under it (vuf_batch). */
static uint32_t s_page_epoch;
static inline void tile_changed(int t)
{
    s_state_epoch++;
    s_page_epoch += (t & 15) >= 5;
    for (int m = 0; m < TMEMO_N; m++)
        if (s_tmemos[m].valid && in_mask(t, &s_tmemos[m].mask)) s_tmemos[m].valid = 0;
    for (int m = 0; m < CMEMO_N; m++)
        if (s_cmemos[m].valid && in_mask(t, &s_cmemos[m].mask)) s_cmemos[m].valid = 0;
}
/* written identically on the EE copy and the GS (uploads, fills, copies of EE-valid data) */
static void tile_ee_write(int t, int full, void *a)
{
    (void)a; s_tile_ver[t]++; if (full) s_tile_gs[t] = 0; mark_tex_dirty(t);
    if (!s_precise) s_tile_coarse[t]++;
    s_marked.word[t >> 5] &= ~(1u << (t & 31));
    tile_changed(t);
}
/* drawn by the GS only: the EE copy is stale there */
static void tile_gs_draw(int t, int full, void *a)
{
    (void)full; (void)a;
    s_tile_gs[t] = 1;
    s_tile_ver[t]++;
    s_tile_coarse[t]++;
    mark_tex_dirty(t);
    tile_changed(t);
}

/* ---- image transfers ---- */
static void image_begin(uint64_t bitbltbuf, int x, int y, int w, int h, int qwords)
{
    /* the setup and the data go in one DIRECT segment of the packet buffer;
     * a larger transfer must be split by the caller (none is: 2,048 qwords
     * at most) */
    image_check();
    if (qwords + 16 >= PKT_QW) rt_fatal("gs: image transfer of %d qwords is larger than the packet buffer", qwords);
    room(qwords + 12);                         /* the setup and the data in one DIRECT segment */
    ad(GS_REG_BITBLTBUF, bitbltbuf);
    ad(GS_REG_TRXPOS, GS_SET_TRXPOS(0, 0, x, y, 0));
    ad(GS_REG_TRXREG, GS_SET_TRXREG(w, h));
    ad(GS_REG_TRXDIR, 0);
    close_tag();
    room(qwords + 2);
    open_direct();
    s_pkt[s_cur][s_n].lo = GIF_TAG(qwords, 0, 0, 0, 2, 0);   /* IMAGE */
    s_pkt[s_cur][s_n].hi = 0;
    s_n++;
#ifdef AC3_TEST_SCRIPT
    s_image_to = s_n + qwords;
#endif
}

static int texcache_write_through_begin(int x, int y, int w, int h, uint64_t *slots);
static void texcache_write_through_end(int x, int y, int w, int h, uint64_t slots, const uint16_t *src, int stride);

static void targets_load(int x, int y, int w, int h, const uint16_t *src, int stride);
/* The CPU writes (x, y, w, h) of PS1 VRAM (LoadImage, an EE copy): the EE
 * side and the image (gs_vram.c), cached texture pages it lies in, the
 * targets (scaled), the versions. src rows, stride pixels apart (0: one
 * row for all). */
void vram_store(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    if (w <= 0 || h <= 0) return;
    {   /* (game/platform/ps2/texpack.c: images there are gone; weak, so the
         *  runtime's own tests link without it) */
        extern void texpack_forget(int, int, int, int) __attribute__((weak));
        if (texpack_forget) texpack_forget(x, y, w, h);
    }
    vram_store_init();
    if (s_fr_any && w == 1 && h == 1 && (unsigned)((x & 1023) - 320) < 16u && (unsigned)((y & 511) - 256) < 64u &&
        fogpal_pixel(x & 1023, y & 511, *src)) return;
    vs_put(x, y, w, h, src, stride);
    uint64_t through = 0;   /* cached pages that take these pixels directly (gs_texcache.c) */
    const int wt = x + w <= 1024 && y + h <= 512 && texcache_write_through_begin(x, y, w, h, &through);
    seg_bump(x, y, w, h);
    s_precise = 1;
    tiles_rect(x, y, w, h, tile_ee_write, NULL);
    s_precise = 0;
    if (wt) texcache_write_through_end(x, y, w, h, through, src, stride);
    targets_load(x, y, w, h, src, stride);
}

extern uint32_t g_gs_readbacks;
