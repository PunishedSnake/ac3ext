/*
 * gs/gs_samples.c - part of the GS backend (runtime/src/gs_backend.c):
 * EDGE SMOOTHING, the 3D world drawn at two or four places, a part of a pixel
 * apart, and averaged.
 *
 * The GS's own antialiasing (AA1) blends a polygon's edge with whatever was
 * drawn before it, so it needs everything sorted and shows dark seams between
 * neighbours (docs/ENHANCEMENTS.md). What a PS2 has to spare is fill rate. So
 * the EE makes the world once, VU1 works out its corners once, and every
 * packet that comes out of it goes to the GS at once for every sample: between
 * the kicks a short packet moves the drawing offset, a part of a
 * pixel for the sample, and to a part of the buffer of its own.
 *
 * Each sample needs a colour and a depth buffer, and there is room for one of
 * each beside the targets. So the screen is drawn in bands, as the Xbox 360 did
 * with its 10 MB: a band of half the picture with two samples, or a quarter with
 * four, takes as much as the whole picture with one. The samples lie under one
 * another in W (and in the depth buffer); when a band is done they are averaged
 * into the picture, and the world's packets are queued again for the next band.
 * What lies outside a band VU1 drops. After the last band the HUD is drawn over
 * the average, as sharp as ever.
 *
 *   world, band 1 | its samples to T | world, band 2 | its samples to T | ... | HUD
 *
 * Until 2 January 2027 the whole world went through VU1 once for every sample.
 * In an emulator it still does (s_world.turns). To a GS a packet that says where
 * to draw is four registers; to one made of a PC's graphics card it is another
 * picture to draw in, and a city seen through two samples went from one to
 * another 1,200 to 2,500 times a picture: slower than drawing without the card.
 * So there the bands' place is taken by the samples: each is drawn whole, in W,
 * with the same packets, and then averaged into the picture (the last of two
 * straight there). The picture is the same; the changes are down to a handful.
 *
 * The place of a sample is in VU1's memory (VU_PLACES: every program reads it
 * there, runtime/src/vu) and, the same words, in s_places for what the EE gives
 * the GS itself (world_direct). Both are written for the next band when its
 * first packet starts (world_move).
 *
 * What makes the same packets draw the same thing again:
 *  - they begin with nothing taken for granted (gsb_world_begin: every
 *    register shadow and what VU1's memory holds is forgotten first);
 *  - GS memory is as it was when they began. A texture or a palette read by
 *    the world and replaced later in the same world would be the new one from
 *    the start the second time. Slots go by age, so it hardly happens, but
 *    whoever overwrites one asks world_reuses() before: then what there is of
 *    the world is drawn whole and once (world_give_up), and the rest after it;
 *  - the packets and what they read in place stay as they are until the last
 *    band has gone: their buffers and arenas are given the last packet's number.
 *
 * W takes 80 pages. The 480-line map has 21 or 24 texture slots
 * with sampling enabled. The other modes omit W.
 */
extern int g_gs_detail;                  /* (gs_detail.c) */
uint32_t g_samples_pictures, g_samples_spoiled[5], g_samples_late, g_samples_held;    /* (heartbeat; steps down, pictures without for want of time) */
uint32_t g_samples_bands, g_samples_again;      /* (cumulative: bands drawn; quadwords the EE's own packets were read again) */

/* the samples' places, 1/16 pixel: every one another row and another column */
static const uint8_t k_samples[2][4][2] = { { { 0, 0 }, { 8, 8 } }, { { 0, 4 }, { 4, 12 }, { 8, 0 }, { 12, 8 } } };
#ifdef HOST_GS
int g_samples_test;                     /* (flight_passes.py: every sample and every band the whole picture, in the same place) */
#define UNCACHED(p) (p)
#else
#define UNCACHED(p) ((__typeof__(p))(((uintptr_t)(p) & 0x1FFFFFFFu) | 0x20000000u))
#endif

/* ---- the places ----
 * A quadword with the address behind the last place and the band's bit (gs_bands.h), then
 * each sample's place: a GIF tag and the registers that say where it is drawn (s_world.place
 * quadwords; VU1 finds the next one by an address in the tag), and the
 * picture's bounds for the programs that drop what lies outside (VU 1022).
 * Behind them, for the EE's own packets alone, each sample's picture as a texture
 * of context 1, and the offset that brings its row under what looks at it (world_screen). */
enum { PLACES_QW = 21, SCREEN_QW = 5, SCREENS = PLACES_QW + 2, TABLE_QW = SCREENS + 4 * SCREEN_QW, BANDS = 4, SINGLE = BANDS, VIEWS = 3 };
static qword s_places[2][VIEWS][(TABLE_QW + 3) & ~3] __attribute__((aligned(64)));
#define PLACES (s_places[s_moves_at ^ 1][s_world.view])      /* of the world being written, where it is drawing */
/* Two worlds: one is drawn while the EE writes the next. */
static struct {
    uint32_t last;                              /* the last packet that is one of its bands */
    qword table[BANDS + 1][VIEWS][TABLE_QW];    /* each band's; the last: the whole picture, once */
    uint64_t view[VIEWS];                       /* the parts of the picture it draws in, as scissors: the first is all of it */
    int views, frames;
    uint64_t frame[2];                          /* W's, and the target's */
    struct { volatile uint64_t *at; uint64_t mask; } f[WORLD_FRAMES];
} s_moves[2];
static int s_moves_at;                          /* the one whose world was queued last */

static void places_table(qword *q, int places, uint32_t bits, int direct, const uint64_t (*place)[6], const float *bounds)
{
    const int size = s_world.place;
    vif_qword(&q[0], (uint32_t)(VU_PLACES + 1 + size * places), bits, 0, 0);
    for (int s = 0; s < s_world.places; ++s) {
        qword *const p = &q[1 + size * s];
        p[0].lo = GIF_TAG(size - 1, 1, 0, 0, 0, 1) | (uint64_t)(VU_PLACES + 1 + size * (s + 1)) << 32; p[0].hi = GIF_AD;     /* (bits the GIF does not read: where VU1 finds the next place) */
        qword *r = p + 1;
        for (int c = 0; r < p + size; ++c) {
            r->lo = place[s][0]; r++->hi = c ? GS_REG_XYOFFSET_1 : GS_REG_XYOFFSET_2;
            r->lo = place[s][1]; r++->hi = c ? GS_REG_SCISSOR_1 : GS_REG_SCISSOR_2;
            if (direct) { r->lo = c ? place[s][4] | DETAIL_MASK : place[s][4]; r++->hi = c ? GS_REG_FRAME_1 : GS_REG_FRAME_2; }
        }
    }
    memcpy(&q[PLACES_QW], bounds, 2 * sizeof *q);
    for (int s = 0; s < s_world.places; ++s) {
        qword *const p = &q[SCREENS + SCREEN_QW * s];
        p[0].lo = GIF_TAG(SCREEN_QW - 1, 1, 0, 0, 0, 1); p[0].hi = GIF_AD;
        p[1].lo = 0; p[1].hi = GS_REG_TEXFLUSH;
        p[2].lo = place[s][2]; p[2].hi = GS_REG_TEX0_1;
        p[3].lo = place[s][3]; p[3].hi = GS_REG_CLAMP_1;
        p[4].lo = place[s][5]; p[4].hi = GS_REG_XYOFFSET_1;
    }
}

/* a band is about to be drawn, and nothing reads the one before it now: its
 * places, past the cache (pass: 1 + the band, + 256 for the second world) */
static void world_move(int pass)
{
    __typeof__(s_moves[0]) *const m = &s_moves[pass >> 8];
    const int band = (pass & 255) - 1;
    for (int v = 0; v < m->views; ++v) {
        const uint64_t *from = &m->table[band][v][0].lo;
        volatile uint64_t *to = &UNCACHED(&s_places[pass >> 8][v][0])->lo;
        for (int i = 0; i < 2 * TABLE_QW; ++i) to[i] = from[i];
    }
    if (band == SINGLE) for (int i = 0; i < m->frames; ++i) *m->f[i].at = m->frame[1] | m->f[i].mask;
}

/* no smoothing: a program gives what it made to the GS once, where it is */
static int s_places_set = 1;                    /* VU1's memory says something else */
static void places_none(void)
{
    s_places_set = 0;
    close_direct();
    room(3);
    qword *const q = &s_pkt[s_cur][s_n];
    vif_qword(&q[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(2, VU_PLACES));
    vif_qword(&q[1], VU_PLACES + 2, BANDS_ALL, 0, 0);
    q[2].lo = GIF_TAG(0, 1, 0, 0, 0, 0) | (uint64_t)(VU_PLACES + 2) << 32; q[2].hi = 0;
    s_n += 3;
}

/* ---- what the EE gives the GS itself ----
 * Sprites, lines, clouds and polygons that do not go through VU1 lie in the
 * packet as they are (DIRECT). Such a piece of the packet is read once for every
 * sample, by reference, each time behind that sample's place. So it has to hold
 * all the state its primitives need: what it changes at its end is there when it
 * is read again. Whoever draws that way asks draw_begin() before it looks at the
 * state; then nothing counts as known. */
static int s_dir_screen;                        /* ... with the sample's picture so far as context 1's texture */
static void world_direct_open(int kind)
{
    s_dir_draws = 0;
    if (world_kept()) {
        dma_ref(0, &PLACES[1], s_world.place, s_after_vu ? VIF_FLUSH : VIF_NOP, VIF_DIRECT(s_world.place));
        if (s_dir_screen) dma_ref(0, &PLACES[SCREENS], SCREEN_QW, VIF_NOP, VIF_DIRECT(SCREEN_QW));
        s_after_vu = 0;
        s_dir_draws = kind;
    }
    s_dir = s_n++;
}
/* What is drawn next looks at the picture so far (the engines' heat haze: gs_vram.c,
 * img_from_target). Each sample has one of its own, so looking and drawing make
 * one piece. Context 1 is free for the looking: nothing else here draws with it but
 * the ground's detail, which sets it up again.
 * Whoever looks draws a sprite whose line SCREEN_ROW shows the row it wants of the
 * picture, a row a line, and that with ST: what lies above may be less than 0. The
 * sample's XYOFFSET then brings up the line with that row of its own. (Not by a TEX0
 * further down in W: PCSX2's hardware renderers find nothing there, average_step.) */
enum { SCREEN_ROW = 512 };
static void world_screen(void)
{
    gsb_vu_close();
    close_direct();
    s_dir_screen = 1;
    world_direct();
    s_detail_valid = 0;
}
static void world_direct(void)
{
    gsb_vu_close();
    close_direct();
    s_dir_draws = 0;
    state_forget();
    s_texclut = s_texa = ~0ull;
    world_direct_open(1);
}
/* the piece is complete: again for the other samples */
static void world_direct_again(int body, int qwords)
{
    const int screen = s_dir_screen;
    s_dir_screen = 0;
    if (!world_kept() || qwords < 2) return;
    for (int s = 1; s < s_world.places; ++s) {
        dma_ref(0, &PLACES[1 + s_world.place * s], s_world.place, VIF_NOP, VIF_DIRECT(s_world.place));
        if (screen) dma_ref(0, &PLACES[SCREENS + SCREEN_QW * s], SCREEN_QW, VIF_NOP, VIF_DIRECT(SCREEN_QW));
        dma_ref(0, &s_pkt_memory[s_cur][body], qwords, VIF_NOP, VIF_DIRECT(qwords));
    }
    g_samples_again += (unsigned)qwords * (unsigned)(s_world.places - 1);
}

/* FRAME of the kept world: W's, and a note of where the packet has it (c: the context) */
static void world_frame(int c, uint64_t mask)
{
    __typeof__(s_moves[0]) *const m = &s_moves[s_moves_at ^ 1];
    if (s_world.direct) return;                 /* (every place brings it) */
    if (m->frames == WORLD_FRAMES) world_spoilt(SPOILT_SIZE);
    const int kept = world_kept();
    ad(c ? GS_REG_FRAME_1 : GS_REG_FRAME_2, m->frame[!kept] | mask);
    if (!kept) return;
    m->f[m->frames].at = &UNCACHED(&s_pkt_memory[s_cur][s_n - 1])->lo;
    m->f[m->frames++].mask = mask;
}

/* ---- the average ---- */
/* a sprite over everything, in columns a page wide: the scissor says what of it */
enum { COLUMNS_QW = 1 + 4 * 10, STEP_QW = 2 + 1 + 19 + 1, AVERAGE_QW = 4 * STEP_QW + 7 };
static qword s_columns[COLUMNS_QW] __attribute__((aligned(64)));
static qword s_average[2][BANDS][(AVERAGE_QW + 3) & ~3] __attribute__((aligned(64)));

static int s_columns_made;
static void columns_make(void)
{
    volatile qword *const q = UNCACHED(&s_columns[0]);
    int n = 1;
    for (int x = 0; x < 640; x += 64) {
        q[n].lo = GS_SET_UV(x << 4, 0); q[n++].hi = GS_REG_UV;
        q[n].lo = GS_SET_XYZ((1024 + x) << 4, 1024 << 4, 0); q[n++].hi = GS_REG_XYZ2;
        q[n].lo = GS_SET_UV((x + 64) << 4, 512 << 4); q[n++].hi = GS_REG_UV;
        q[n].lo = GS_SET_XYZ((1024 + x + 64) << 4, (1024 + 512) << 4, 0); q[n++].hi = GS_REG_XYZ2;
    }
    q[0].lo = GIF_TAG(n - 1, 1, 0, 0, 0, 1); q[0].hi = GIF_AD;
}

/* Page src, from its row `down` on, over page dst, from its row `row` to `to`: at
 * fix / 128, or 128: a copy. The sprite is moved up until src's row lies on dst's,
 * and TEX0 names the page where the buffer begins: PCSX2's hardware renderers know a
 * picture that was drawn by that page alone, and read one that begins further down
 * from memory where it never was. A 16-bit buffer cuts what does not fit in its five
 * bits a colour, so averages would
 * all come out a little dark: 3 of a step's 8 are added first (a dither matrix
 * of nothing but 3, the most it can hold), and the shares are such that no
 * average lies right between two steps. What is the same in every sample stays
 * the same. */
static int average_step(volatile qword *const q, int n, int first, int src, int down, int dst, int row, int to, int fix)
{
    const int tag = n;
    n += 3;                                     /* (the DMA tag, the VIF codes, the GIF tag) */
#define STEP(reg, val) do { q[n].lo = (val); q[n].hi = (reg); ++n; } while (0)
    STEP(GS_REG_TEXFLUSH, 0);
    STEP(GS_REG_FRAME_2, GS_SET_FRAME(dst, target_fbw(), T_PSM, fix < 128 ? 0x80000000u : 0));   /* (the mask bits are the copied sample's) */
    STEP(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(1024 << 4, (1024 + down - row) << 4));
    STEP(GS_REG_SCISSOR_2, GS_SET_SCISSOR(s_world.x0, s_world.x1, row, to));
    STEP(GS_REG_TEX0_2, GS_SET_TEX0(src * 32, target_fbw(), T_PSM, 10, 10, 1, 1, 0, 0, 0, 0, 0));
    STEP(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 2, 1, fix));                  /* (Cs - Cd) x fix / 128 + Cd */
    STEP(GS_REG_DTHE, fix < 128);
    if (s_world.turns) STEP(GS_REG_COLCLAMP, fix == 128);                 /* (nothing here goes past 255 or under 0; but so PCSX2 works an average out itself, with the 3, and does not leave it to the card, which takes 3 off) */
    STEP(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, fix < 128, 0, 1, 1, 0));    /* sprite, textured (UV), context 2 */
    if (first) {
        STEP(GS_REG_TEXA, GS_SET_TEXA(0, 0, 0x80));
        STEP(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, Z_PSM, 1));
        STEP(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
        STEP(GS_REG_FBA_2, 0);
        STEP(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
        STEP(GS_REG_CLAMP_2, GS_SET_CLAMP(0, 0, 0, 0, 0, 0));
        STEP(GS_REG_PABE, 0);
        STEP(GS_REG_DIMX, GS_SET_DIMX(3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3));
        STEP(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
    }
#undef STEP
    q[tag].lo = DMA_TAG(DMA_CNT, n - tag - 1, 0); q[tag].hi = 0;
    q[tag + 1].lo = 0;                                                    /* (after VU1 and its last kick) */
    q[tag + 1].hi = (uint64_t)VIF_FLUSH | (uint64_t)VIF_DIRECT(n - tag - 2) << 32;
    q[tag + 2].lo = GIF_TAG(n - tag - 3, 1, 0, 0, 0, 1); q[tag + 2].hi = GIF_AD;
    q[n].lo = DMA_TAG(DMA_REF, COLUMNS_QW, (uint32_t)(uintptr_t)s_columns & 0x7FFFFFF0u);
    q[n++].hi = (uint64_t)VIF_DIRECT(COLUMNS_QW) << 32;
    return n;
}

/* Where sample s lies in W in band b, if the last one goes straight into the picture.
 * That one has the band's rows there and in the depth buffer, so nobody else has those. */
static inline int sample_slot(int s, int b) { return s + (s >= b); }
/* band b's samples, under one another in W, to the picture of page t */
static int average_make(volatile qword *q, int b, int t)
{
    const int w = s_map.samples, step = s_world.rows, row = s_world.y0 + b * s_world.rows;
    const int to = row + s_world.rows > s_world.y1 ? s_world.y1 : row + s_world.rows - 1;
    int n = 0;
    if (s_world.turns) {                        /* (sample b, whole) */
        static const uint8_t share[3] = { 128, 80, 43 };                   /* (the first is copied; about 1/2, 1/3) */
        const int y0 = s_world.y0, y1 = s_world.y1;
        if (s_world.samples == 2) { if (b) n = average_step(q, 0, 1, w, y0, t, y0, y1, 80); }
        else if (b < 3) n = average_step(q, 0, 1, w, y0, t, y0, y1, share[b]);
        else {                                                            /* (the three over the last at 3/4, as the bands have it; and back) */
            n = average_step(q, 0, 1, t, y0, w, y0, y1, 96);
            n = average_step(q, n, 0, w, y0, t, y0, y1, 128);
        }
    } else if (s_world.direct) {                       /* (the last sample is there: the others at the same shares) */
        int at[3];
        for (int s = 0; s < s_world.samples - 1; ++s) at[s] = sample_slot(s, b) * step;
        if (s_world.samples == 2) n = average_step(q, 0, 1, w, at[0], t, row, to, 80);
        else {
            n = average_step(q, 0, 1, w, at[1], w, at[0], at[0] + to - row, 80);
            n = average_step(q, n, 0, w, at[2], w, at[0], at[0] + to - row, 43);
            n = average_step(q, n, 0, w, at[0], t, row, to, 96);
        }
    } else if (s_world.samples == 2) {
        n = average_step(q, 0, 1, w, step, t, row, to, 128);             /* the second; the first at about 1/2 */
        n = average_step(q, n, 0, w, 0, t, row, to, 80);
    } else {                                                              /* (about 1/2, 1/3; then the last, and the three at 3/4) */
        n = average_step(q, 0, 1, w, step, w, 0, to - row, 80);
        n = average_step(q, n, 0, w, 2 * step, w, 0, to - row, 43);
        n = average_step(q, n, 0, w, 3 * step, t, row, to, 128);
        n = average_step(q, n, 0, w, 0, t, row, to, 96);
    }
    q[n].lo = DMA_TAG(DMA_END, 6, 0); q[n].hi = 0;                        /* what the packets count on */
    q[n + 1].lo = 0; q[n + 1].hi = (uint64_t)VIF_FLUSH | (uint64_t)VIF_DIRECT(5) << 32;
    q[n + 2].lo = GIF_TAG(4, 1, 0, 0, 0, 1); q[n + 2].hi = GIF_AD;
    q[n + 3].lo = 0; q[n + 3].hi = GS_REG_TEXFLUSH;
    q[n + 4].lo = 0; q[n + 4].hi = GS_REG_DTHE;
    q[n + 5].lo = K_DIMX; q[n + 5].hi = GS_REG_DIMX;
    q[n + 6].lo = 1; q[n + 6].hi = GS_REG_COLCLAMP;
    return n + 7;
}

/* ---- is there time ---- */
#include "gs_quality.h"
static Quality s_quality = QUALITY_NEW;
static int s_samples_drawn, s_samples_heavy;    /* a world was begun; the last picture's chain had most of its time to work */
uint32_t g_samples_up, g_load_peak, g_load_sum, g_load_pictures;    /* (heartbeat: steps up; the chain's work, EE clocks, in 64ths for the sum) */
static int samples_now(void) { return s_map.samples && !s_hr_off ? quality_samples(&s_quality, g_gs_samples) : 1; }
/* a picture is shown, so many fields behind: it was late if that is more than before.
 * (Test builds are slow, and what they draw must not depend on it.) */
static void samples_shown(int behind, int fields)
{
    static int was;
    const int late = behind > was;
    was = behind > 0 ? behind : 0;
    if (!s_samples_drawn) return;
    s_samples_drawn = 0;
#if defined(AC3_NATIVE_PS2) && !defined(HOST_GS)
    const uint32_t load = s_load.last;
    s_samples_heavy = quality_heavy(load, fields);
    if (load > g_load_peak) g_load_peak = load;
    g_load_sum += load / 64; ++g_load_pictures;
#ifndef AC3_TEST_SCRIPT
    const int step = quality_shown(&s_quality, g_gs_samples, load, fields, late);
    g_samples_late += step < 0; g_samples_up += step > 0;
#endif
#endif
    (void)late; (void)fields;
}

/* View v's places in each band, and in the whole picture */
static void world_tables(int v)
{
    __typeof__(s_moves[0]) *const m = &s_moves[s_moves_at ^ 1];
    const HiresTarget *r = &s_hr[s_world.t];
    const uint64_t view = m->view[v];
    const int n = s_world.samples, turns = s_world.turns, top0 = s_world.y0;
    const int x0 = (int)(view & 2047), x1 = (int)(view >> 16 & 2047), y0 = (int)(view >> 32 & 2047), y1 = (int)(view >> 48 & 2047);
    const int ox = txx((1024 + r->x) << 4), oy = txy((1024 + r->y) << 4);
    for (int b = 0; b <= s_world.bands; ++b) {
        int whole = b == s_world.bands;
        const int single = whole;
#ifdef HOST_GS
        whole |= g_samples_test;
#endif
        const int top = whole || turns ? 0 : top0 + b * s_world.rows;                   /* (its first row in W) */
        const int first = top > y0 ? top : y0, last = whole || turns || top + s_world.rows > y1 ? y1 : top + s_world.rows - 1;
        const int empty = first > last;         /* (nothing of the view in this band) */
        uint64_t place[4][6];
        for (int s = 0; s < 4; ++s) {
            const uint8_t *const to = k_samples[n > 2][turns ? b & 3 : s];
            const int sx = to[0], sy = to[1];
            const int here = turns ? n == 2 && b == 1 : s_world.direct && s == n - 1;     /* straight into the picture: its rows are the band's own */
            const int slot = s_world.direct ? sample_slot(s, b) : s, down = turns ? 0 : here ? top : slot * s_world.rows;
            place[s][4] = m->frame[whole || here];
            if (whole && (!s || !single)) {     /* (drawn once: the picture where it is) */
                place[s][0] = GS_SET_XYOFFSET(ox, oy); place[s][1] = view;
            } else if (whole || s >= s_world.places || empty) {  /* (and nowhere else) */
                place[s][0] = 0; place[s][1] = GS_SET_SCISSOR(0, 0, 0, 0);
            } else {
                place[s][0] = GS_SET_XYOFFSET(ox + sx, oy + sy + (top - down) * 16);
                place[s][1] = GS_SET_SCISSOR(x0, x1, down + first - top, down + last - top);
            }
            /* its own picture as a texture, no further than the view reaches */
            const int own = whole || here, lower = own ? 0 : down - top;
            place[s][2] = GS_SET_TEX0((own ? r->fbp : s_map.samples) * 32, target_fbw(), T_PSM, 10, 10, 1, 1, 0, 0, 0, 0, 0);
            place[s][3] = GS_SET_CLAMP(2, 2, x0, x1, first + lower, last + lower);
            place[s][5] = GS_SET_XYOFFSET(0, (SCREEN_ROW + lower) << 4);
        }
        const float bounds[8] = { (float)(ox + 16 * x0 - 16), (float)(oy + 16 * first - 16), 0, 0,
                                  (float)(ox + 16 * x1 + 32), (float)(oy + 16 * last + 32), 0, 0 };
        places_table(m->table[single ? SINGLE : b][v], single ? 1 : s_world.places, whole || turns ? BANDS_ALL : 0x100u << b, s_world.direct, (const uint64_t (*)[6])place, bounds);
    }
}

/* the places and the bounds into VU1's memory, when it has come to this */
static void world_places(void)
{
    close_direct();
    vif_qword(&s_pkt[s_cur][s_n++], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_NOP);
    dma_ref(0, PLACES, PLACES_QW, VIF_NOP, VIF_UNPACK_V4_32(PLACES_QW, VU_PLACES));
    dma_ref(0, &PLACES[PLACES_QW], 2, VIF_NOP, VIF_UNPACK_V4_32(2, 1022));
    s_after_vu = 0;
}

static void world_leave(void);
/* A picture with a 3D world begins (gpu.c, before its draw environment
 * clears anything), in the rectangle x, y, w, h: from here on its packets are
 * kept. */
void gsb_world_begin(int x, int y, int w, int h)
{
    world_leave();
    ep_stats.cloud_pending = 0;
    s_samples_drawn = 1;                        /* (a world, however often) */
    const int n = samples_now();
    if (n < 2) { if (s_map.samples && quality_most(g_gs_samples)) ++g_samples_held; return; }
    const int t = hires_target_of(x, y, x + w - 1, y + h - 1);
    if (t < 0) return;
    gsb_flush();
#ifdef AC3_NATIVE_PS2
    const uint32_t start = prof_now();
#endif
    const int k = s_moves_at ^ 1;
    vif1_submit_wait(s_moves[k].last, 0);       /* (the world before the last: its place is taken now) */
#ifdef AC3_NATIVE_PS2
    ep_stats.world_wait += prof_now() - start;
#endif
    state_forget();
    s_texclut = ~0ull;
    s_texa = ~0ull; texa_fade(0);
    s_far_material_qw = 0;
    s_detail_valid = 0;
    memset(s_img_read, 0, sizeof s_img_read);
    /* the bands: W's rows shared among the samples */
    const uint64_t view = hires_scissor(t, x, y, x + w - 1, y + h - 1);
    s_world.samples = n;
    s_world.t = t; s_world.scissor = view;
    s_world.x0 = (int)(view & 2047); s_world.x1 = (int)(view >> 16 & 2047);
    s_world.y0 = (int)(view >> 32 & 2047); s_world.y1 = (int)(view >> 48 & 2047);
    s_world.turns = g_gs_turns; s_world.places = s_world.turns ? 1 : n;
    s_world.rows = 512 / s_world.places;
    s_world.bands = s_world.turns ? n : (s_world.y1 - s_world.y0 + s_world.rows) / s_world.rows;
    s_world.packets = s_world.view = s_world.drawn = 0;
    /* a place: a tag, XYOFFSET, SCISSOR, and FRAME if the last sample goes straight into the
     * picture; of context 1 too if GROUND DETAIL draws with it. Four of those find no room. */
    const int contexts = g_gs_detail ? 2 : 1;
    s_world.direct = s_world.turns || (!(s_world.y0 % s_world.rows) && 1 + n * (1 + 3 * contexts) <= PLACES_QW);
    s_world.place = 1 + (2 + s_world.direct) * contexts;
    s_world.arenas = s_world.fog_sets = 0;
    s_world.clock = s_use_clock;
    __typeof__(s_moves[0]) *const m = &s_moves[k];
    m->frames = 0;
    m->view[0] = view; m->views = 1;
    m->frame[0] = GS_SET_FRAME(s_map.samples, target_fbw(), T_PSM, 0);
    m->frame[1] = GS_SET_FRAME(s_hr[t].fbp, target_fbw(), T_PSM, 0);
    world_tables(0);
    world_move(1 | k << 8);                     /* (nobody reads them yet) */
    s_world.state = s_places_set = 1;
    /* every band's first: the blending the average leaves another (a call that
     * blends nothing does not set it), VU1 idle, the places and the bounds into its memory */
    set_reg(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
    world_places();
}

/* the kept packets once more, for band b (SINGLE: the whole picture) */
static void world_queue(int b)
{
    const int k = s_moves_at ^ 1;
    for (int i = 0; i < s_world.packets; ++i)
        queue_packet(s_pkt_memory[s_world.buffer[i]], s_world.qwords[i], i ? 0 : (1 + b) | k << 8);
}
/* their last user is queued: whoever wants the memory waits for it */
static void world_end(void)
{
    s_moves_at ^= 1;
    s_moves[s_moves_at].last = s_sent;
    for (int i = 0; i < s_world.packets; ++i) s_pkt_seq[s_world.buffer[i]] = s_sent;
    for (int i = 0; i < 8; ++i) if (s_world.arenas >> i & 1) s_ref_seq[i] = s_sent;
    s_ref_reading |= s_world.arenas;
    s_dma_busy = 1;
    s_stream_finished = 0;
    s_after_vu = 0;
}

/* It cannot be repeated from here on: what there is of it goes to the picture
 * itself, once, and so does what follows. (What a primitive has set up already
 * stays as it is: the packets leave it so.) */
static void world_single(void)
{
    world_queue(SINGLE);
    world_end();
    s_world.state = -1;
}
static void world_give_up(void)
{
    gsb_flush();
    if (s_world.state > 0) world_single();
}
/* What follows is drawn in another part of the picture (a scene between bars, and what is
 * written over it): with places of its own. 0: it cannot be. */
static int world_view(uint64_t scissor)
{
    const int k = s_moves_at ^ 1;
    __typeof__(s_moves[0]) *const m = &s_moves[k];
    int v = 0;
    while (v < m->views && m->view[v] != scissor) ++v;
    if (v == VIEWS || (int)(scissor & 2047) < s_world.x0 || (int)(scissor >> 16 & 2047) > s_world.x1 ||
        (int)(scissor >> 32 & 2047) < s_world.y0 || (int)(scissor >> 48) > s_world.y1) return 0;
    if (v == m->views) {
        m->view[v] = scissor;
        world_tables(v);
        const uint64_t *from = &m->table[0][v][0].lo;       /* (the first band's: it is being drawn, and nobody reads these yet) */
        volatile uint64_t *to = &UNCACHED(&s_places[k][v][0])->lo;
        for (int i = 0; i < 2 * TABLE_QW; ++i) to[i] = from[i];
        ++m->views;
    }
    gsb_vu_close();
    close_direct();
    s_world.view = v; s_world.scissor = scissor;
    world_places();
    world_direct();                             /* (whoever asks may have begun a piece in the old places) */
    return 1;
}
/* rows of the PS1's screen, both ends included, as a call's bands */
static uint32_t band_rows(int from, int to)
{
    if (s_world.turns) return BANDS_ALL;
    const int y = s_hr[s_world.t].y, a = syp(from - y) - 2 - s_world.y0, b = syp(to + 1 - y) + 2 - s_world.y0;
    const int last = s_world.bands - 1, first = a > 0 ? a / s_world.rows : 0, end = b / s_world.rows < last ? b / s_world.rows : last;
    return b < 0 || first > last ? 0 : ((2u << end) - (1u << first)) << 8;
}
/* nobody draws on it any more */
static void world_over(void)
{
    s_world.state = 0;
    if (s_places_set) places_none();
}

/* The world's last primitive is written: its samples' average, and the other
 * bands. What follows is drawn on it. */
void gsb_world_again(void)
{
    if (s_world.state < 0) ++ep_stats.replay_skips;
    if (s_world.state > 0) gsb_flush();
    if (s_world.state > 0 && !s_world.drawn) {
        /* Nobody drew a world: the picture is another one's, to be shown again
         * (a flight that is left darkens the last it had, in both buffers by
         * turns). Averaged all the same, what the samples' buffer still held
         * came over one of the two, and the screen went dark every other field. */
        world_end();
        world_over();
        state_forget();
        s_texclut = ~0ull;
        s_texa = ~0ull; texa_fade(0);
        s_detail_valid = 0;
        return;
    }
    if (s_world.state <= 0) { world_over(); return; }
    const int k = s_moves_at ^ 1, n = s_world.bands;
    if (!s_columns_made) { s_columns_made = 1; columns_make(); }
    /* Count repeated packet storage only. REF payloads remain live and
     * the per-band setup packets are deliberately excluded. */
    ++ep_stats.replay_worlds;
    ep_stats.replay_packets += s_world.packets * (n - 1);
    ep_stats.replay_ref += s_world.arenas != 0;
    for (int i = 0; i < s_world.packets; ++i)
        ep_stats.replay_qw += (unsigned)s_world.qwords[i] * (n - 1);
    for (int b = 0; b < n; ++b) {
        if (b) world_queue(b);
        const int length = average_make(UNCACHED(&s_average[k][b][0]), b, s_hr[s_world.t].fbp);
        __asm__ volatile("" : : : "memory");
        queue_packet(s_average[k][b], length, 0);
    }
    world_end();
    s_dir_draws = 0;                            /* (a piece the flush cut is over too: it would go on in the next world's places) */
    world_over();
    state_forget();
    s_texclut = ~0ull;
    s_texa = ~0ull; texa_fade(0);
    s_detail_valid = 0;
    ep_stats.cloud_replayed += ep_stats.cloud_pending * (unsigned)(n - 1);
    ++g_samples_pictures;
    g_samples_bands += (unsigned)n;
}

/* A world that nobody finished (its HUD never came): finished now. Left as it was, its
 * picture had only the first band, and the next world wrote its places over the
 * ones that packets still waiting in the queue were going to read. */
static void world_leave(void)
{
    if (s_world.state > 0) gsb_world_again(); else world_over();
}
