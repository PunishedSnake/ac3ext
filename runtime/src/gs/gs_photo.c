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
        ad(GS_REG_FRAME_2, GS_SET_FRAME(h->fbp, target_fbw(), psm_at(h->fbp), others));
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

/* The picture as it lies there, as a BMP of 24 bits: rows from the bottom. */
static int photo_write(const HiresTarget *h, int W, int H)
{
    FILE *storage_open_mode(const char *name, const char *mode);
    static int number;
    char name[16];
    FILE *f = NULL;
    while (number < 999) {
        snprintf(name, sizeof name, "PHOTO%03d.BMP", ++number);
        FILE *there = storage_open_mode(name, "rb");
        if (!there) { f = storage_open_mode(name, "wb"); break; }
        fclose(there);
    }
    if (!f) return -1;
    const uint32_t line = (uint32_t)(3 * W + 3) & ~3u, size = 54 + line * (uint32_t)H;
    uint8_t head[54] = { 'B', 'M', (uint8_t)size, (uint8_t)(size >> 8), (uint8_t)(size >> 16), (uint8_t)(size >> 24), 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0,
                         (uint8_t)W, (uint8_t)(W >> 8), 0, 0, (uint8_t)H, (uint8_t)(H >> 8), 0, 0, 1, 0, 24, 0 };
    int ok = fwrite(head, 1, sizeof head, f) == sizeof head;
    const int psm = psm_at(h->fbp), wide = psm == GS_PSM_32;
    enum { BAND = 32, PART = 160 };
    static uint8_t rows[BAND][3 * 640 + 4];
    if (W > 640) W = 640;
    for (int y = (H - 1) / BAND * BAND; ok && y >= 0; y -= BAND) {
        const int n = H - y < BAND ? H - y : BAND;
        for (int x = 0; x < W; x += PART) {
            const int w = W - x < PART ? W - x : PART;
            const void *src = gs_read_raw_b(GS_SET_BITBLTBUF(h->fbp * 32, target_fbw(), psm, 0, 0, 0), x, y, w, n, wide ? 4 : 2);
            for (int j = 0; j < n; ++j)
                for (int i = 0; i < w; ++i) {
                    uint8_t *to = &rows[j][3 * (x + i)];
                    if (wide) {
                        const uint32_t v = ((const uint32_t *)src)[j * w + i];
                        to[2] = (uint8_t)v; to[1] = (uint8_t)(v >> 8); to[0] = (uint8_t)(v >> 16);
                    } else {
                        const uint32_t v = ((const uint16_t *)src)[j * w + i];
                        for (int c = 0; c < 3; ++c) { const uint32_t five = v >> (5 * c) & 31; to[2 - c] = (uint8_t)(five << 3 | five >> 2); }
                    }
                }
        }
        for (int j = n - 1; ok && j >= 0; --j) ok = fwrite(rows[j], 1, line, f) == line;
    }
    fclose(f);
    state_forget();
    return ok ? number : -1;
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
