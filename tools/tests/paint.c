/* logic/paint.c: a box is painted, and its texture says what the layers said */
#include "logic/paint.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static u8 model[2048], texels[8192], page[PAINTED_PAGE];
static u16 colours[PAINTED_PALETTES][16];

static void word_to(u32 at, u32 v) { memcpy(model + at, &v, 4); }
static void half_to(u32 at, s32 v) { const s16 h = (s16)v; memcpy(model + at, &h, 2); }

/* a box, 200 long (the nose at high z), 100 wide, 40 high (y is down): 8 points, 6 polygons of four */
static void box(void)
{
    static const u8 k_quad[6][4] = { { 0, 1, 2, 3 }, { 6, 7, 4, 5 }, { 4, 5, 0, 1 }, { 2, 3, 6, 7 }, { 4, 0, 6, 2 }, { 1, 5, 3, 7 } };
    const u32 points = 28, quads = 160;
    memset(model, 0, sizeof model);
    word_to(12, points); word_to(24, quads);
    word_to(points, 8);
    for (u32 i = 0; i < 8; ++i) {
        const u32 g = points + 4 + 20 * (i / 3), k = i % 3;
        half_to(g + 4 * k, i & 1 ? 50 : -50); half_to(g + 4 * k + 2, i & 2 ? 20 : -20); half_to(g + 12 + 2 * k, i & 4 ? 100 : -100);
    }
    word_to(quads, 6);
    for (u32 q = 0; q < 6; ++q) {
        const u32 at = quads + 4 + 36 * q;
        for (u32 k = 0; k < 4; ++k) { model[at + 4 + k] = k_quad[q][k]; memset(model + at + 8 + 4 * k, 100, 3); }
        word_to(at + 24, 0x0000); word_to(at + 28, 0x007F); word_to(at + 32, 0x7F7F7F00u);
    }
}

static u32 seen(const u8 *q, const float part[4])       /* the colour at a place of a polygon */
{
    u32 w[3];
    float u = 0, v = 0;
    memcpy(w, q + 24, 12);
    const u32 uv[4] = { w[0] & 0xFFFF, w[1] & 0xFFFF, w[2] & 0xFFFF, w[2] >> 16 };
    for (u32 k = 0; k < 4; ++k) { u += part[k] * (float)(uv[k] & 255); v += part[k] * (float)(uv[k] >> 8); }
    const u32 x = (u32)(u + 0.5f), y = (u32)(v + 0.5f), i = page[128 * y + x / 2] >> 4 * (x & 1) & 15;
    assert(w[0] >> 16 < 6 && i);                        /* (nothing on it is clear) */
    return colours[w[0] >> 16][i];
}

/* Like the loader, a record can exist even if all its pixels are clear. */
static Emblem custom = { "PIXY WING", { 0x00FF00, 0, 0 }, { 0 } };
const Emblem *emblem(const char *name, u32 length)
{
    return length == strlen(custom.name) && !memcmp(name, custom.name, length) ? &custom : NULL;
}

static void check_custom(const u16 *grey, const u32 *detail)
{
    const Paint guest = { "all 808080", "PIXY" };
    for (u32 pass = 0; pass < 4; ++pass) {
        if (pass == 1) memset(custom.texel, 1, sizeof custom.texel);
        if (pass == 2) strcpy(custom.name, "PIXY NOSE");
        if (pass == 3) strcpy(custom.name, "PIXY FIN");
        box();
        assert(paint_model(&guest, 200, model, 1, detail, texels, 64, (const u8 *)grey, 1, page, colours));
        u32 green = 0, red = 0;
        for (u32 k = 1; k < 16; ++k) {
            const u16 c = colours[0][k];
            if (c == 0x83E0) ++green;
            else if ((c & 31) > (c >> 5 & 31)) ++red;
        }
        assert((green != 0) == (pass == 1));
        assert((red != 0) == (pass >= 2));
    }
}

int main(void)
{
    static const u16 k_grey[16] = { 0x8000, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210, 0xC210 };
    static const u32 k_detail[4] = { 0 };
    const Paint paint = { "all 808080; top x50-200 starboard all FF0000; under all 0000FF; sides num 000000 88 50 50 7; ends all 00FF00", "NOBODY" };
    memset(texels, 0x11, sizeof texels);
    box();
    assert(paint_model(&paint, 200, model, 1, k_detail, texels, 64, (const u8 *)k_grey, 1, page, colours));
    u32 found[3] = { 0 };
    const u16 red = 0x801F, blue = 0xFC00, green = 0x83E0;
    for (u32 q = 0; q < 6; ++q) {
        const u8 *const at = model + 164 + 36 * q;
        const bool top = at[4] < 2 || at[5] < 2 ? (at[4] & 2) == 0 && (at[5] & 2) == 0 && (at[6] & 2) == 0 && (at[7] & 2) == 0 : (at[4] & 2) == 0 && (at[6] & 2) == 0 && (at[7] & 2) == 0;
        const bool under = (at[4] & 2) && (at[5] & 2) && (at[6] & 2) && (at[7] & 2), rear = !((at[4] | at[5] | at[6] | at[7]) & 4), ahead = (at[4] & at[5] & at[6] & at[7] & 4) != 0;
        if (top) {
            float right[4], left[4];
            for (u32 k = 0; k < 4; ++k) { right[k] = (at[4 + k] & 1 ? 0.9f : 0.1f) / 2; left[k] = 0.5f - right[k]; }
            assert(seen(at, right) == red && seen(at, left) != red);
            ++found[0];
        }
        const float middle[4] = { 0.25f, 0.25f, 0.25f, 0.25f };
        if (under) { assert(seen(at, middle) == blue); ++found[1]; }
        if (rear || ahead) { assert(seen(at, middle) == green); ++found[2]; }
    }
    assert(found[0] == 1 && found[1] == 1 && found[2] == 2);
    check_custom(k_grey, k_detail);
    puts("paint ok");
    return 0;
}
