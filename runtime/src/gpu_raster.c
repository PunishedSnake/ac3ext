/* Reference software rasteriser for PS1 GPU primitives into the VRAM model.
 * Correctness first: used for host screenshots, as the reference for the GS
 * backend, and as the M1 display path (VRAM display area blitted to the GS).
 * Follows the psx-spx GPU notes: top-left fill rule (right/bottom edges
 * excluded), 15-bit colour, texture modulation (x * c / 128), semi-transparency
 * modes 0-3, mask bits, texture window, draw area clip and draw offset. */
#include <string.h>
#include "ac3rt.h"
#include "gpu_internal.h"

typedef struct { int32_t x, y; int32_t r, g, b; int32_t u, v; } Vtx;

static inline uint16_t vget(int x, int y) { return g_vram[((y & 511) * 1024) + (x & 1023)]; }

static uint16_t texel(const RasterState *rs, int u, int v)
{
    u = (u & ~(rs->tw_mask_x * 8)) | ((rs->tw_off_x & rs->tw_mask_x) * 8);
    v = (v & ~(rs->tw_mask_y * 8)) | ((rs->tw_off_y & rs->tw_mask_y) * 8);
    u &= 255; v &= 255;
    int bx = rs->tp_x, by = rs->tp_y;
    switch (rs->tp_depth) {
    case 0: {
        uint16_t w = vget(bx + (u >> 2), by + v);
        int idx = (w >> ((u & 3) * 4)) & 15;
        return vget(rs->clut_x + idx, rs->clut_y);
    }
    case 1: {
        uint16_t w = vget(bx + (u >> 1), by + v);
        int idx = (w >> ((u & 1) * 8)) & 255;
        return vget(rs->clut_x + idx, rs->clut_y);
    }
    default:
        return vget(bx + u, by + v);
    }
}

static void plot(const RasterState *rs, int x, int y, int r, int g, int b, uint16_t tex, int textured, int semi)
{
    if (x < rs->clip_x0 || x > rs->clip_x1 || y < rs->clip_y0 || y > rs->clip_y1) return;
    uint16_t *dst = &g_vram[(y & 511) * 1024 + (x & 1023)];
    if (rs->mask_check && (*dst & 0x8000)) return;
    int cr, cg, cb, st = semi;
    if (textured) {
        if (tex == 0) return;                                   /* fully transparent texel */
        cr = tex & 31; cg = (tex >> 5) & 31; cb = (tex >> 10) & 31;
        if (!rs->raw) {
            cr = cr * r / 128; cg = cg * g / 128; cb = cb * b / 128;
            if (cr > 31) cr = 31;
            if (cg > 31) cg = 31;
            if (cb > 31) cb = 31;
        }
        st = semi && (tex & 0x8000);
    } else {
        cr = r >> 3; cg = g >> 3; cb = b >> 3;
    }
    if (st) {
        int br = *dst & 31, bg = (*dst >> 5) & 31, bb = (*dst >> 10) & 31;
        switch (rs->semi_mode) {
        case 0: cr = (br + cr) >> 1; cg = (bg + cg) >> 1; cb = (bb + cb) >> 1; break;
        case 1: cr += br; cg += bg; cb += bb; break;
        case 2: cr = br - cr; cg = bg - cg; cb = bb - cb; break;
        case 3: cr = br + (cr >> 2); cg = bg + (cg >> 2); cb = bb + (cb >> 2); break;
        }
        cr = cr < 0 ? 0 : cr > 31 ? 31 : cr;
        cg = cg < 0 ? 0 : cg > 31 ? 31 : cg;
        cb = cb < 0 ? 0 : cb > 31 ? 31 : cb;
    }
    uint16_t m = (uint16_t)((textured ? (tex & 0x8000) : 0) | (rs->mask_set ? 0x8000 : 0));
    *dst = (uint16_t)(cr | cg << 5 | cb << 10 | m);
}

static int64_t edge(const Vtx *a, const Vtx *b, int32_t px, int32_t py)
{
    return (int64_t)(b->x - a->x) * (py - a->y) - (int64_t)(b->y - a->y) * (px - a->x);
}

static void triangle(const RasterState *rs, Vtx a, Vtx b, Vtx c, int gouraud, int textured, int semi)
{
    int64_t area = edge(&a, &b, c.x, c.y);
    if (area == 0) return;
    if (area < 0) { Vtx t = b; b = c; c = t; area = -area; }
    /* PS1 drops polygons larger than 1023 x 511 */
    int minx = a.x, maxx = a.x, miny = a.y, maxy = a.y;
    const Vtx *vs[3] = { &a, &b, &c };
    for (int i = 1; i < 3; i++) {
        if (vs[i]->x < minx) minx = vs[i]->x;
        if (vs[i]->x > maxx) maxx = vs[i]->x;
        if (vs[i]->y < miny) miny = vs[i]->y;
        if (vs[i]->y > maxy) maxy = vs[i]->y;
    }
    if (maxx - minx > 1023 || maxy - miny > 511) return;
    if (minx < rs->clip_x0) minx = rs->clip_x0;
    if (miny < rs->clip_y0) miny = rs->clip_y0;
    if (maxx > rs->clip_x1 + 1) maxx = rs->clip_x1 + 1;
    if (maxy > rs->clip_y1 + 1) maxy = rs->clip_y1 + 1;
    for (int y = miny; y < maxy; y++)
        for (int x = minx; x < maxx; x++) {
            int64_t w0 = edge(&b, &c, x, y), w1 = edge(&c, &a, x, y), w2 = edge(&a, &b, x, y);
            if (w0 < 0 || w1 < 0 || w2 < 0) continue;
            /* top-left rule: exclude pixels exactly on right/bottom edges */
            if ((w0 == 0 && !((c.y == b.y && c.x < b.x) || c.y < b.y)) ||
                (w1 == 0 && !((a.y == c.y && a.x < c.x) || a.y < c.y)) ||
                (w2 == 0 && !((b.y == a.y && b.x < a.x) || b.y < a.y)))
                continue;
            int r = a.r, g = a.g, bl = a.b;
            if (gouraud) {
                r = (int)((a.r * w0 + b.r * w1 + c.r * w2) / area);
                g = (int)((a.g * w0 + b.g * w1 + c.g * w2) / area);
                bl = (int)((a.b * w0 + b.b * w1 + c.b * w2) / area);
            }
            uint16_t t = 0;
            if (textured) {
                int u = (int)((a.u * w0 + b.u * w1 + c.u * w2) / area);
                int v = (int)((a.v * w0 + b.v * w1 + c.v * w2) / area);
                t = texel(rs, u, v);
            }
            plot(rs, x, y, r, g, bl, t, textured, semi);
        }
}

static int32_t sx(uint32_t w) { return (int32_t)(w << 21) >> 21; }

void raster_polygon(RasterState *rs, const uint32_t *cmd)
{
    uint32_t op = cmd[0] >> 24;
    int quad = (op & 0x08) != 0, tex = (op & 0x04) != 0, g = (op & 0x10) != 0;
    int n = quad ? 4 : 3, semi = (op & 0x02) != 0;
    Vtx v[4];
    int p = 1;
    for (int i = 0; i < n; i++) {
        uint32_t col = (i == 0) ? cmd[0] : (g ? cmd[p++] : cmd[0]);
        uint32_t xy = cmd[p++];
        v[i].r = (int32_t)(col & 0xFF); v[i].g = (int32_t)((col >> 8) & 0xFF); v[i].b = (int32_t)((col >> 16) & 0xFF);
        v[i].x = sx(xy) + rs->off_x; v[i].y = sx(xy >> 16) + rs->off_y;
        v[i].u = v[i].v = 0;
        if (tex) {
            uint32_t uv = cmd[p++];
            v[i].u = (int32_t)(uv & 0xFF); v[i].v = (int32_t)((uv >> 8) & 0xFF);
            if (i == 0) { rs->clut_x = (int)((uv >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv >> 22) & 0x1FF); }
            if (i == 1) gpu_set_texpage(rs, (uv >> 16) & 0xFFFF);
        }
    }
    rs->raw = tex && (op & 0x01);
    if (!g) for (int i = 1; i < n; i++) { v[i].r = v[0].r; v[i].g = v[0].g; v[i].b = v[0].b; }
    triangle(rs, v[0], v[1], v[2], g, tex, semi);
    if (quad) triangle(rs, v[1], v[2], v[3], g, tex, semi);
}

void raster_rect(RasterState *rs, const uint32_t *cmd)
{
    uint32_t op = cmd[0] >> 24;
    int tex = (op & 0x04) != 0, semi = (op & 0x02) != 0, size = (op >> 3) & 3;
    int r = (int)(cmd[0] & 0xFF), g = (int)((cmd[0] >> 8) & 0xFF), b = (int)((cmd[0] >> 16) & 0xFF);
    int x = sx(cmd[1]) + rs->off_x, y = sx(cmd[1] >> 16) + rs->off_y;
    int p = 2, u0 = 0, v0 = 0;
    if (tex) {
        uint32_t uv = cmd[p++];
        u0 = (int)(uv & 0xFF); v0 = (int)((uv >> 8) & 0xFF);
        rs->clut_x = (int)((uv >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv >> 22) & 0x1FF);
    }
    int w, h;
    switch (size) {
    case 1: w = h = 1; break;
    case 2: w = h = 8; break;
    case 3: w = h = 16; break;
    default: w = (int)(cmd[p] & 0x3FF); h = (int)((cmd[p] >> 16) & 0x1FF); break;
    }
    rs->raw = tex && (op & 0x01);
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) {
            uint16_t t = 0;
            if (tex) {
                int u = rs->flip_x ? u0 - i : u0 + i, v = rs->flip_y ? v0 - j : v0 + j;
                t = texel(rs, u, v);
            }
            plot(rs, x + i, y + j, r, g, b, t, tex, semi);
        }
}

void raster_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi)
{
    int x0 = sx(xy0) + rs->off_x, y0 = sx(xy0 >> 16) + rs->off_y;
    int x1 = sx(xy1) + rs->off_x, y1 = sx(xy1 >> 16) + rs->off_y;
    int dx = x1 > x0 ? x1 - x0 : x0 - x1, dy = y1 > y0 ? y1 - y0 : y0 - y1;
    int steps = dx > dy ? dx : dy;
    if (dx > 1023 || dy > 511) return;
    for (int s = 0; s <= steps; s++) {
        int x = steps ? x0 + (x1 - x0) * s / steps : x0, y = steps ? y0 + (y1 - y0) * s / steps : y0;
        uint32_t c = c0;
        int r = (int)(c & 0xFF), g = (int)((c >> 8) & 0xFF), b = (int)((c >> 16) & 0xFF);
        if (gouraud && steps) {
            r += ((int)(c1 & 0xFF) - r) * s / steps;
            g += ((int)((c1 >> 8) & 0xFF) - g) * s / steps;
            b += ((int)((c1 >> 16) & 0xFF) - b) * s / steps;
        }
        plot(rs, x, y, r, g, b, 0, 0, semi);
    }
}
