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

static inline uint16_t vget(int x, int y) { return vram_px(x, y); }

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
    uint16_t *dst = vram_px_w(x, y);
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

/* Triangle setup: 32-bit edge functions stepped incrementally, attributes as
 * single-precision plane equations (the EE FPU is fast in single precision;
 * there are no per-pixel divisions and no 64-bit arithmetic). */
static void triangle(const RasterState *rs, Vtx a, Vtx b, Vtx c, int gouraud, int textured, int semi)
{
    int32_t area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (area == 0) return;
    if (area < 0) { Vtx t = b; b = c; c = t; area = -area; }
    int minx = a.x, maxx = a.x, miny = a.y, maxy = a.y;
    if (b.x < minx) minx = b.x;
    if (c.x < minx) minx = c.x;
    if (b.x > maxx) maxx = b.x;
    if (c.x > maxx) maxx = c.x;
    if (b.y < miny) miny = b.y;
    if (c.y < miny) miny = c.y;
    if (b.y > maxy) maxy = b.y;
    if (c.y > maxy) maxy = c.y;
    if (maxx - minx > 1023 || maxy - miny > 511) return;   /* PS1 drops oversized polygons */
    if (minx < rs->clip_x0) minx = rs->clip_x0;
    if (miny < rs->clip_y0) miny = rs->clip_y0;
    if (maxx > rs->clip_x1 + 1) maxx = rs->clip_x1 + 1;
    if (maxy > rs->clip_y1 + 1) maxy = rs->clip_y1 + 1;
    if (minx >= maxx || miny >= maxy) return;

    /* edge k: E(x,y) = A*x + B*y + C (the reference's w0/w1/w2), >= 0 inside;
     * pixels exactly on a non top-left edge are excluded via a -1 bias */
    int32_t A0 = b.y - c.y, B0 = c.x - b.x, C0 = b.x * c.y - b.y * c.x;
    int32_t A1 = c.y - a.y, B1 = a.x - c.x, C1 = c.x * a.y - c.y * a.x;
    int32_t A2 = a.y - b.y, B2 = b.x - a.x, C2 = a.x * b.y - a.y * b.x;
    int32_t bias0 = ((c.y == b.y && c.x < b.x) || c.y < b.y) ? 0 : -1;
    int32_t bias1 = ((a.y == c.y && a.x < c.x) || a.y < c.y) ? 0 : -1;
    int32_t bias2 = ((b.y == a.y && b.x < a.x) || b.y < a.y) ? 0 : -1;

    float inv = 1.0f / (float)area;
    float fr[3] = { (float)a.r, (float)b.r, (float)c.r }, fg[3] = { (float)a.g, (float)b.g, (float)c.g };
    float fb[3] = { (float)a.b, (float)b.b, (float)c.b }, fu[3] = { (float)a.u, (float)b.u, (float)c.u };
    float fv[3] = { (float)a.v, (float)b.v, (float)c.v };
#define GRAD(f, dx, dy) float dx = ((f[1] - f[0]) * (float)(c.y - a.y) - (f[2] - f[0]) * (float)(b.y - a.y)) * inv; \
                        float dy = ((f[2] - f[0]) * (float)(b.x - a.x) - (f[1] - f[0]) * (float)(c.x - a.x)) * inv;
    GRAD(fr, drdx, drdy) GRAD(fg, dgdx, dgdy) GRAD(fb, dbdx, dbdy) GRAD(fu, dudx, dudy) GRAD(fv, dvdx, dvdy)
#undef GRAD
    float ox = (float)(minx - a.x), oy = (float)(miny - a.y);
    float rr = fr[0] + drdx * ox + drdy * oy, gg = fg[0] + dgdx * ox + dgdy * oy, bb = fb[0] + dbdx * ox + dbdy * oy;
    float uu = fu[0] + dudx * ox + dudy * oy, vv = fv[0] + dvdx * ox + dvdy * oy;

    int32_t e0r = A0 * minx + B0 * miny + C0, e1r = A1 * minx + B1 * miny + C1, e2r = A2 * minx + B2 * miny + C2;
    for (int y = miny; y < maxy; y++) {
        int32_t e0 = e0r, e1 = e1r, e2 = e2r;
        float r = rr, g = gg, bl = bb, u = uu, v = vv;
        for (int x = minx; x < maxx; x++) {
            if ((e0 + bias0) >= 0 && (e1 + bias1) >= 0 && (e2 + bias2) >= 0) {
                uint16_t t = textured ? texel(rs, (int)u, (int)v) : 0;
                if (gouraud) plot(rs, x, y, (int)r, (int)g, (int)bl, t, textured, semi);
                else plot(rs, x, y, a.r, a.g, a.b, t, textured, semi);
            }
            e0 += A0; e1 += A1; e2 += A2;
            r += drdx; g += dgdx; bl += dbdx; u += dudx; v += dvdx;
        }
        e0r += B0; e1r += B1; e2r += B2;
        rr += drdy; gg += dgdy; bb += dbdy; uu += dudy; vv += dvdy;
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
    if (!tex && !semi && !rs->mask_check) {
        /* Flat opaque rectangle: one colour, clipped, row by row (as plot()
         * would write it pixel by pixel; a 480x240 one took 26 ms that way). */
        const int x0 = x > rs->clip_x0 ? x : rs->clip_x0, y0 = y > rs->clip_y0 ? y : rs->clip_y0;
        const int x1 = x + w - 1 < rs->clip_x1 ? x + w - 1 : rs->clip_x1;
        const int y1 = y + h - 1 < rs->clip_y1 ? y + h - 1 : rs->clip_y1;
        const uint16_t px = (uint16_t)((r >> 3) | (g >> 3) << 5 | (b >> 3) << 10 | (rs->mask_set ? 0x8000 : 0));
#ifdef AC3_VRAM_GS
        if (x1 >= x0 && y1 >= y0) {                        /* (one row for all) */
            static uint16_t row[1024];
            for (int xx = 0; xx <= x1 - x0 && xx < 1024; xx++) row[xx] = px;
            vram_store(x0, y0, x1 - x0 + 1, y1 - y0 + 1, row, 0);
        }
#else
        for (int yy = y0; yy <= y1; yy++) {
            uint16_t *row = &g_vram[(yy & 511) * 1024];
            for (int xx = x0; xx <= x1; xx++) row[xx & 1023] = px;
        }
#endif
        return;
    }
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
