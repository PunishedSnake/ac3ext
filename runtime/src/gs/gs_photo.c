/*
 * gs/gs_photo.c - part of the GS backend (runtime/src/gs_backend.c): PHOTO
 * MODE's colours and vignette, and the photo itself (logic/photo_mode.c).
 *
 * At the end of the 3D world, after the other post effects, on the target
 * being drawn. The GS blends all three channels by one factor; written one at
 * a time through FRAME's mask, each has its own: subtract, multiply (Cd x
 * FIX), add, three sprites a channel. The vignette is a shaded mesh.
 */
#include "logic/photo.h"
static const void *gs_read_raw_b(uint64_t bitbltbuf, int ax, int ly, int tw, int th, int bpp);   /* gs_display.c */

static void photo_channels(const HiresTarget *h, int W, int H)
{
    for (int c = 0; c < 3; ++c) {
        const uint32_t others = 0xFFFFFFFFu & ~(0xFFu << (8 * c));
        ad(GS_REG_FRAME_2, GS_SET_FRAME(h->fbp, target_fbw(), T_PSM, others));
        if (g_photo.cut[c]) {
            ad(GS_REG_ALPHA_2, GS_SET_ALPHA(1, 0, 2, 2, 128));            /* Cd - Cs */
            post_sprite(0, 1, (uint32_t)g_photo.cut[c] * 0x010101u, 0, 0, 0, 0, 0, 0, W, H);
        }
        if (g_photo.gain[c] != 128) {
            ad(GS_REG_ALPHA_2, GS_SET_ALPHA(1, 2, 2, 2, g_photo.gain[c]));   /* Cd x FIX */
            post_sprite(0, 1, 0, 0, 0, 0, 0, 0, 0, W, H);
        }
        if (g_photo.lift[c]) {
            ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 2, 2, 1, 128));            /* Cd + Cs */
            post_sprite(0, 1, (uint32_t)g_photo.lift[c] * 0x010101u, 0, 0, 0, 0, 0, 0, W, H);
        }
    }
    post_frame(h->fbp, target_fbw(), W, H);
}

/* Darker towards the corners, Cd (1 - As): strips of a grid, shaded between
 * its points; none within half the way to a corner, then with the square. */
static void photo_vignette(int W, int H)
{
    enum { COLUMNS = 20, ROWS = 14 };
    const float most = g_photo.vignette == 1 ? 44 : g_photo.vignette == 2 ? 80 : 118;       /* of 128 */
    ad(GS_REG_ALPHA_2, GS_SET_ALPHA(2, 1, 0, 1, 0));
    for (int r = 0; r < ROWS; ++r) {
        ad(GS_REG_PRIM, GS_SET_PRIM(4, 1, 0, 0, 1, 0, 1, 1, 0));
        for (int k = 0; k < 2 * (COLUMNS + 1); ++k) {
            const int x = W * (k / 2) / COLUMNS, y = H * (r + (k & 1)) / ROWS;
            const float dx = 2.0f * (float)x / (float)W - 1, dy = 2.0f * (float)y / (float)H - 1;
            float out = (sqrtf((dx * dx + dy * dy) * 0.5f) - 0.4f) / 0.6f;
            out = out < 0 ? 0 : out > 1 ? 1 : out;
            ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, (int)(most * out * out * (3 - 2 * out) + 0.5f), 0));
            ad(GS_REG_XYZ2, GS_SET_XYZ(x << 4, y << 4, 0));
        }
    }
}

/* The picture as it lies there, as a JPEG: a tenth of a BMP's size, for a USB
 * drive or, without one, the memory card (storage.c). */
#include "../jpeg.h"
static const uint16_t *gs_read_target16(int fbp, int ax, int ly, int tw, int th);   /* (gs_display.c) */
int photo_store(const uint8_t *data, uint32_t size, int *where);
static int photo_write(const HiresTarget *h, int W, int H)
{
    enum { BAND = 16, PART = 160, QUALITY = 90 };
    static uint8_t rows[BAND][3 * 640];
    if (W > 640) W = 640;
    Jpeg *const j = jpeg_begin(W, H, QUALITY);
    if (!j) return -1;
    for (int y = 0; y < H; y += BAND) {
        const int n = H - y < BAND ? H - y : BAND;
        for (int x = 0; x < W; x += PART) {
            const int w = W - x < PART ? W - x : PART;
            const uint16_t *src = gs_read_target16(h->fbp, x, y, w, n);
            for (int r = 0; r < n; ++r)
                for (int i = 0; i < w; ++i) {
                    uint8_t *to = &rows[r][3 * (x + i)];
                    const uint32_t v = src[r * w + i];
                    for (int c = 0; c < 3; ++c) { const uint32_t five = v >> (5 * c) & 31; to[c] = (uint8_t)(five << 3 | five >> 2); }
                }
        }
        jpeg_rows(j, rows[0], sizeof rows[0], n);
    }
    state_forget();
    uint32_t size;
    uint8_t *const data = jpeg_end(j, &size);
    const int number = data ? photo_store(data, size, &g_photo.where) : -1;
    free(data);
    return number;
}

static void gs_photo(const HiresTarget *h, int W, int H)
{
    photo_channels(h, W, H);
    if (g_photo.vignette) photo_vignette(W, H);
    if (!g_photo.save) return;
    post_end();
    g_photo.save = 0;
    g_photo.saved = photo_write(h, W, H);
    g_photo.told = 90;
    post_begin();
}
