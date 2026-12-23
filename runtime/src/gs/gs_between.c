/*
 * gs/gs_between.c - part of the GS backend (runtime/src/gs_backend.c): the
 * pictures between the game's (FRAME RATE: 60).
 *
 * The game draws 30 pictures a second and no console finishes twice as many.
 * Most of a flight's picture is far away, though, and from one picture to the
 * next it only turns and slides with the camera. So the world is drawn once,
 * into a buffer of its own (W), and shown twice:
 *
 *   1. as it is: copied, with the player's aircraft and the HUD on top;
 *   2. a sixtieth of a second later: turned to where the camera will be by
 *      then (half of its last step on), the aircraft and the HUD again.
 *
 * The turned picture is exact for what is far. Below the horizon the ground
 * is taken for a plane at the height of the land under the camera, so it
 * comes nearer as it should. What stands on it is off by a little for that
 * one field; what comes in at the edge is the edge's last pixel.
 *
 * GS memory (k_map60, 480 lines only): two shown buffers of 80 pages, W, a
 * 16-bit Z buffer, 21 texture slots. The shown pictures alternate between
 * the two buffers whatever framebuffer the game means: the game's two are
 * W while their picture is made.
 *
 * Nobody waits. Each shown picture ends with a LABEL that carries its
 * number; the vertical blank's handler shows the next picture once the GS has
 * passed its label, one a field. A packet that draws into a buffer still on
 * the screen is held in the queue until the picture after it is up
 * (gs_core.c, vif1_kick: s_hold).
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
#include "between_view.h"
int g_gs_between;                       /* FRAME RATE 60 asked for */
int g_gs_flight;                        /* the game is in a flight (flow/frame.c) */

static struct {
    int target;                         /* the game's framebuffer whose picture is being made, -1: none */
    int world;                          /* it is still drawn into W */
    int turned;                         /* the camera's step is known: a picture between is worth it */
    BetweenMaps maps;                   /* from a pixel of the picture between to W */
} s_mid = { .target = -1 };
uint32_t g_mid_pictures, g_mid_between; /* (heartbeat) */

int gsb_mid_on(void) { return s_map.mid; }

/* the end of a shown picture */
static void mid_queue(void)
{
    gsb_vu_close();
    s_hr_drawn[s_mid.target] = 1;
    gs_post_present(s_mid.target, s_vis_h);     /* (SCANLINES) */
    ad(GS_REG_LABEL, (uint64_t)(uint32_t)(s_mid_made + 1) | 0xFFFFFFFFull << 32);
    gsb_flush();
    ++s_mid_made;
    ++g_mid_pictures;
}

/* What comes next goes to the shown buffer whose turn it is, once the
 * picture in the other one is on the screen. */
static int mid_next_buffer(void)
{
    gsb_flush();
    s_hold_next = s_mid_made;
    const int fbp = s_mid_made & 1 ? TARGET_FBP1 : TARGET_FBP0;
    s_hr[s_mid.target].fbp = fbp;
    s_hr_cur = -1;
    return fbp;
}

/* The world is complete: the picture goes on in a shown buffer. */
void gsb_mid_world_done(void)
{
    if (!s_map.mid || !s_mid.world || s_mid.target < 0) return;
    const HiresTarget *r = &s_hr[s_mid.target];
    gsb_vu_close();
    s_mid.world = 0;
    const int fbp = mid_next_buffer();
    w_blit(MID_W, fbp, 0, 0, 0, 0, sxp(r->w), syp(r->h) < 480 ? syp(r->h) : 480, 0);
    s_state_epoch++;
}

/* W turned to the picture between, as 64-pixel columns (the GS works a page
 * at a time), each cut at the horizon. */
static void mid_turn(int fbp, int w, int h)
{
    const int psm = psm_at(MID_W);
    ad(GS_REG_TEXFLUSH, 0);
    s_detail_valid = 0;
    ad(GS_REG_FRAME_1, GS_SET_FRAME(fbp, target_fbw(), psm_at(fbp), 0));
    ad(GS_REG_ZBUF_1, GS_SET_ZBUF(ZBUF_FBP, zpsm(), 1));
    ad(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_FBA_1, 0);
    ad(GS_REG_XYOFFSET_1, GS_SET_XYOFFSET(0, 0));
    ad(GS_REG_SCISSOR_1, GS_SET_SCISSOR(0, w - 1, 0, h - 1));
    ad(GS_REG_TEX0_1, GS_SET_TEX0(MID_W * 32, target_fbw(), psm, 10, 10, 1, 1, 0, 0, 0, 0, 0));
    ad(GS_REG_TEX1_1, GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    ad(GS_REG_CLAMP_1, GS_SET_CLAMP(2, 2, 0, w - 1, 0, h - 1));
    ad(GS_REG_TEXA, GS_SET_TEXA(0x00, 0, 0x80)); s_texa = ~0ull;
    union { float f[2]; uint64_t u; } st;
    union { float f; uint32_t u; } q;
    void corner(const float *m, float x, float y) {
        q.f = m[6] * x + m[7] * y + m[8];
        st.f[0] = m[0] * x + m[1] * y + m[2]; st.f[1] = m[3] * x + m[4] * y + m[5];
        ad(GS_REG_RGBAQ, (uint64_t)q.u << 32 | 0x80808080u);
        ad(GS_REG_ST, st.u);
        ad(GS_REG_XYZ2, GS_SET_XYZ((int)(x * 16.0f), (int)(y * 16.0f), 0));
    }
    void column(const float *m, float x0, float x1, float a0, float a1, float b0, float b1) {
        if (a0 >= b0 && a1 >= b1) return;
        ad(GS_REG_PRIM, GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0));      /* strip, textured (ST), context 1 */
        corner(m, x0, a0); corner(m, x1, a1); corner(m, x0, b0); corner(m, x1, b1);
    }
    const float *g = s_mid.maps.horizon, H = (float)h;
    float edge(float x) {
        const float y = -(g[0] * x + g[2]) / g[1];
        return y < 0.0f ? 0.0f : y > H ? H : y;
    }
    for (int x = 0; x < w; x += 64) {
        const float x0 = (float)x, x1 = (float)(x + 64 < w ? x + 64 : w);
        const float e0 = edge(x0), e1 = edge(x1);
        column(g[1] > 0.0f ? s_mid.maps.sky : s_mid.maps.ground, x0, x1, 0.0f, 0.0f, e0, e1);
        column(g[1] > 0.0f ? s_mid.maps.ground : s_mid.maps.sky, x0, x1, e0, e1, H, H);
    }
    ad(GS_REG_TEXFLUSH, 0);
    s_state_epoch++;
}

/* The picture is complete. 1: the one between was begun (W turned); what
 * lies over the world is to be drawn again, then gsb_mid_end once more. */
int gsb_mid_end(int between)
{
    if (!s_map.mid || s_mid.target < 0) return 0;
    if (s_mid.world) gsb_mid_world_done();
    mid_queue();
    if (!between || !s_mid.turned) {
        /* (what reads the framebuffers now finds the last two shown) */
        s_hr[s_mid.target].fbp = s_mid_made & 1 ? TARGET_FBP1 : TARGET_FBP0;
        s_hr[1 - s_mid.target].fbp = s_mid_made & 1 ? TARGET_FBP0 : TARGET_FBP1;
        s_hr_cur = -1;
        return 0;
    }
    s_mid.turned = 0;
    const HiresTarget *r = &s_hr[s_mid.target];
    const int fbp = mid_next_buffer();
    mid_turn(fbp, sxp(r->w), syp(r->h) < 480 ? syp(r->h) : 480);
    ++g_mid_between;
    return 1;
}

/* (after a change of the GS map, the stream drained) */
static void mid_reset(void)
{
    s_mid.target = -1;
    s_mid.world = s_mid.turned = 0;
    s_mid_shown = s_hold_next = s_mid_made;
}

/* The game shows framebuffer t and goes on with the other. */
static void mid_picture(int t)
{
    if (s_mid.target >= 0 && s_mid.world && s_hr_drawn[s_mid.target]) {     /* (a picture without a flight's world) */
        gsb_mid_world_done();
        mid_queue();
    }
    s_mid.target = 1 - t;
    s_mid.world = 1;
    if (s_hr[1 - t].valid) s_hr[1 - t].fbp = MID_W;
    s_hr_drawn[1 - t] = 0;
    s_hr_cur = -1;
}

/* Where the camera is in the picture about to be drawn (between_view.h);
 * cut: another view than the picture's before. */
void gsb_mid_view(const float r[9], const float eye[3], float h, float cx, float cy, float squeeze, float ground, int cut)
{
    static BetweenView last;
    static int have;
    BetweenView now = { .h = h, .cx = cx, .cy = cy, .squeeze = squeeze, .ground = ground }, ahead;
    memcpy(now.r, r, sizeof now.r); memcpy(now.eye, eye, sizeof now.eye);
    s_mid.turned = s_map.mid;
    if (s_map.mid) {
        between_ahead(&now, &last, !have || cut, &ahead);
        between_maps(&now, &ahead, (float)s_sfx / 65536.0f, (float)s_sfy / 65536.0f, 1024.0f, 1024.0f, &s_mid.maps);
    }
    last = now; have = 1;
}
