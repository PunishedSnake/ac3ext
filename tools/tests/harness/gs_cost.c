/*
 * harness/gs_cost.c - what the pictures of a PCSX2 GS dump cost the GS.
 * gs_cost.py builds and runs it; the model and its limits are described there.
 *
 *   gs_cost DUMP.gs [SKIP [COUNT [LIST]]]      (the dump decompressed)
 *
 * LIST: a file for one 64-bit word a primitive, made of its corners (place,
 * depth, fog, colour, texture coordinates) and of all the state it is drawn
 * with, and a 0 after each field. Two builds that draw the same things in
 * another order have the same words in another order.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct { uint64_t tris, sprites, lines, kicks, pixels, tex_pixels, blend_pixels, cells, setup, clock, image, qwords; } Cost;
enum { KINDS = 6 };
static const char *const k_kind[KINDS] = { "world", "work target", "screen", "texture area", "depth only", "other" };
static Cost s_all, s_kind[KINDS];
static uint64_t s_reg[128];
static unsigned s_prim;
typedef struct { float x, y; uint64_t at[4]; } Vtx;      /* (at: XYZ with its fog, RGBAQ, ST, UV as they stood) */
static Vtx s_q[3];
static int s_n;
static double s_worst, s_now;
static float s_top, s_low;                              /* (chain_cost.c: the rows reached, */
static int s_row0, s_row1 = 1 << 30;                    /*  those that are drawn, */
static void (*s_on_triangle)(const Vtx *v, const uint64_t *z, int x0, int y0, int x1, int y1);      /* and who looks at each) */
static FILE *s_list;

static inline uint64_t rd64(const uint8_t *p) { uint64_t v; memcpy(&v, p, 8); return v; }
static inline uint32_t rd32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }

static void add(unsigned pixels, unsigned cells, unsigned setup, int textured, int blended, int kind)
{
    /* the rasterizer and the pixel pipes work at once: the slower decides */
    const unsigned clock = cells > setup ? cells : setup;
    Cost *const to[2] = { &s_all, &s_kind[kind] };
    for (int i = 0; i < 2; ++i) {
        to[i]->pixels += pixels; to[i]->cells += cells; to[i]->setup += setup; to[i]->clock += clock;
        if (textured) to[i]->tex_pixels += pixels;
        if (blended) to[i]->blend_pixels += pixels;
    }
    s_now += clock;
}

static void note(int n)
{
    /* What the pixels depend on besides the corners. Registers that this primitive does not use are
     * left out: they hold whatever was drawn before it, which another order changes. */
    const int c = (s_prim >> 9) & 1, textured = (s_prim >> 4) & 1, blended = (s_prim >> 6) & 1, fogged = (s_prim >> 5) & 1, uv = (s_prim >> 8) & 1, shaded = (s_prim >> 3) & 1;
    uint64_t h = 0xCBF29CE484222325ull;
    #define MIX(v) (h = (h ^ (uint64_t)(v)) * 0x9E3779B97F4A7C15ull, h ^= h >> 29)
    MIX(s_prim & 0x1FF);
    MIX(s_reg[0x18 + c]); MIX(s_reg[0x40 + c]); MIX(s_reg[0x47 + c]); MIX(s_reg[0x4A + c]); MIX(s_reg[0x4C + c]); MIX(s_reg[0x4E + c]);   /* XYOFFSET, SCISSOR, TEST, FBA, FRAME, ZBUF */
    MIX(s_reg[0x45]); MIX(s_reg[0x46]);                                     /* DTHE, COLCLAMP */
    if (blended) { MIX(s_reg[0x42 + c]); MIX(s_reg[0x49]); }                /* ALPHA, PABE */
    if (fogged) MIX(s_reg[0x3D]);
    if (textured) {
        const uint64_t tex0 = s_reg[0x06 + c] & 0x1FFFFFFFFFFFFFFFull, tex1 = s_reg[0x14 + c];      /* (without CLD: when to load the palette) */
        const unsigned psm = (unsigned)(tex0 >> 20) & 63, cpsm = (unsigned)(tex0 >> 51) & 15, levels = (unsigned)(tex1 >> 2) & 7;
        MIX(psm == 0x13 || psm == 0x14 || psm == 0x1B || psm == 0x24 || psm == 0x2C ? tex0 : tex0 & 0x1FFFFFFFFFull);
        MIX(tex1); MIX(s_reg[0x08 + c]);
        if (levels) MIX(s_reg[0x34 + c]);
        if (levels > 3) MIX(s_reg[0x36 + c]);
        if (tex0 >> 55 & 1) MIX(s_reg[0x1C]);                               /* TEXCLUT: only a palette that lies in lines */
        if (psm || cpsm) MIX(s_reg[0x3B]);                                  /* TEXA */
    }
    for (int i = 0; i < n; ++i) {
        MIX(fogged ? s_q[i].at[0] : s_q[i].at[0] & 0x00FFFFFFFFFFFFFFull);
        if (shaded || i == n - 1) MIX(s_q[i].at[1] & 0xFFFFFFFFu);            /* (flat: the last corner's colour) */
        if (textured && !uv) MIX(s_q[i].at[1] >> 32);
        if (textured) MIX(s_q[i].at[uv ? 3 : 2]);
    }
    if (!h) h = 1;
    fwrite(&h, sizeof h, 1, s_list);
}

static void draw(void)
{
    const int c = (s_prim >> 9) & 1, kind = s_prim & 7, textured = (s_prim >> 4) & 1, blended = (s_prim >> 6) & 1;
    const uint64_t sc = s_reg[0x40 + c], frame = s_reg[0x4C + c], off = s_reg[0x18 + c];
    const float ox = (float)(off & 0xFFFF) / 16.0f, oy = (float)((off >> 32) & 0xFFFF) / 16.0f;
    const int x0 = (int)(sc & 0x7FF), x1 = (int)((sc >> 16) & 0x7FF) + 1, top0 = (int)((sc >> 32) & 0x7FF), low1 = (int)((sc >> 48) & 0x7FF) + 1;
    const int wide = textured ? 4 : 8;                          /* pixels across a clock, two rows high */
    const unsigned fbw = (unsigned)(frame >> 16) & 63, mask = (unsigned)(frame >> 32), psm = (unsigned)(frame >> 24) & 63;
    const int where = mask == 0xFFFFFFFFu ? 4 : fbw >= 8 && (x1 - x0) >= 300 && !(s_reg[0x4E + c] >> 32 & 1) ? 0
                    : psm == 0 || psm == 1 ? 1 : fbw >= 8 ? 2 : 3;
    const int y0 = top0 > s_row0 ? top0 : s_row0, y1 = low1 < s_row1 ? low1 : s_row1;
    unsigned pixels = 0, cells = 0;
    Vtx v[3];
    const int n = kind >= 3 && kind <= 5 ? 3 : 2;
    if (s_list) note(n);
    for (int i = 0; i < n; ++i) { v[i].x = s_q[i].x - ox; v[i].y = s_q[i].y - oy; }
    for (int i = 0; i < n; ++i) { if (v[i].y < s_top) s_top = v[i].y; if (v[i].y > s_low) s_low = v[i].y; }
    if (kind == 1 || kind == 2) {
        const float dx = fabsf(v[1].x - v[0].x), dy = fabsf(v[1].y - v[0].y);
        pixels = cells = (unsigned)(dx > dy ? dx : dy) + 1;     /* (one pixel a clock) */
        ++s_all.lines; ++s_kind[where].lines;
    } else if (kind == 6) {
        int l = (int)ceilf(fminf(v[0].x, v[1].x)), r = (int)ceilf(fmaxf(v[0].x, v[1].x)), t = (int)ceilf(fminf(v[0].y, v[1].y)), b = (int)ceilf(fmaxf(v[0].y, v[1].y));
        if (l < x0) l = x0;
        if (r > x1) r = x1;
        if (t < y0) t = y0;
        if (b > y1) b = y1;
        if (r > l && b > t) {
            pixels = (unsigned)((r - l) * (b - t));
            cells = (unsigned)(((r - 1) / wide - l / wide + 1) * ((b - 1) / 2 - t / 2 + 1));
        }
        ++s_all.sprites; ++s_kind[where].sprites;
    } else if (n == 3) {
        float top = fminf(v[0].y, fminf(v[1].y, v[2].y)), low = fmaxf(v[0].y, fmaxf(v[1].y, v[2].y));
        int t = (int)ceilf(top), b = (int)ceilf(low);
        if (t < y0) t = y0;
        if (b > y1) b = y1;
        int band = -1, bl = 0, br = 0;
        for (int y = t; y < b; ++y) {
            float l = 1e9f, r = -1e9f;
            for (int i = 0; i < 3; ++i) {
                const Vtx *p = &v[i], *q = &v[(i + 1) % 3];
                if (p->y > q->y) { const Vtx *k = p; p = q; q = k; }
                if (p->y == q->y || (float)y < p->y || (float)y > q->y) continue;
                const float x = p->x + (q->x - p->x) * ((float)y - p->y) / (q->y - p->y);
                if (x < l) l = x;
                if (x > r) r = x;
            }
            if (r < l) continue;
            int a = l <= (float)x0 ? x0 : (int)ceilf(l), z = r >= (float)x1 ? x1 : (int)ceilf(r);
            if (z <= a) continue;
            pixels += (unsigned)(z - a);
            if (y / 2 != band) {
                if (band >= 0) cells += (unsigned)(br / wide - bl / wide + 1);
                band = y / 2; bl = a; br = z - 1;
            } else { if (a < bl) bl = a; if (z - 1 > br) br = z - 1; }
        }
        if (band >= 0) cells += (unsigned)(br / wide - bl / wide + 1);
        ++s_all.tris; ++s_kind[where].tris;
        if (s_on_triangle) {
            uint64_t z[3];
            for (int i = 0; i < 3; ++i) z[i] = s_q[i].at[0] >> 32 & ((s_prim >> 5 & 1) ? 0xFFFFFFu : 0xFFFFFFFFu);
            s_on_triangle(v, z, x0, y0, x1, y1);
        }
    } else { ++s_all.kicks; return; }
    /* a vertex: two clocks, a textured or shaded one four */
    const unsigned corners = kind == 4 || kind == 5 || kind == 2 ? 1 : (unsigned)n;
    add(pixels, cells, corners * (textured ? 4 : 2), textured, blended, where);
}

static void vertex(uint64_t v, int kick)
{
    const Vtx at = { (float)(v & 0xFFFF) / 16.0f, (float)((v >> 16) & 0xFFFF) / 16.0f, { v, s_reg[1], s_reg[2], s_reg[3] } };
    const int kind = s_prim & 7;
    static const int k_need[8] = { 1, 2, 2, 3, 3, 3, 2, 99 };
    s_q[s_n < 3 ? s_n : 2] = at;
    if (++s_n < k_need[kind]) return;
    if (kick) draw();
    if (kind == 4) { s_q[0] = s_q[1]; s_q[1] = s_q[2]; s_n = 2; }
    else if (kind == 5) { s_q[1] = s_q[2]; s_n = 2; }
    else if (kind == 2) { s_q[0] = s_q[1]; s_n = 1; }
    else s_n = 0;
}

static void put(unsigned r, uint64_t v)
{
    if (r == 0) { s_prim = (unsigned)v & 0x7FF; s_n = 0; }
    else if (r == 4 || r == 5) vertex(v, 1);
    else if (r == 12 || r == 13) vertex(v, 0);
    else if (r < 128) s_reg[r] = v;
}

static uint32_t s_packed_q = 0x3F800000u;                       /* (ST in a packed run brings the Q of the next RGBAQ) */
static uint64_t s_left[4], s_regs[4];
static unsigned s_flag[4], s_nreg[4], s_at[4];
static void transfer(int path, const uint8_t *d, size_t n)
{
    if (path < 0 || path > 3) path = 3;
    s_all.qwords += n / 16;
    for (size_t at = 0; at + 16 <= n;) {
        if (!s_left[path]) {
            const uint64_t lo = rd64(d + at);
            s_regs[path] = rd64(d + at + 8); at += 16;
            s_flag[path] = (unsigned)(lo >> 58) & 3; s_nreg[path] = (unsigned)(lo >> 60) ? (unsigned)(lo >> 60) : 16; s_at[path] = 0;
            const uint64_t loops = lo & 0x7FFF;
            if (!loops) continue;
            if (s_flag[path] == 0 && (lo >> 46 & 1)) put(0, lo >> 47 & 0x7FF);
            s_left[path] = s_flag[path] >= 2 ? loops : loops * s_nreg[path];
            continue;
        }
        if (s_flag[path] >= 2) {
            uint64_t q = (n - at) / 16;
            if (q > s_left[path]) q = s_left[path];
            s_left[path] -= q; at += q * 16; s_all.image += q * 16; s_now += (double)q * 2;
            continue;
        }
        if (s_flag[path] == 1) {
            for (int i = 0; i < 2 && s_left[path]; ++i, --s_left[path]) { put(s_regs[path] >> (4 * s_at[path]) & 15, rd64(d + at + 8 * i)); s_at[path] = (s_at[path] + 1) % s_nreg[path]; }
            at += 16;
            continue;
        }
        const unsigned r = (unsigned)(s_regs[path] >> (4 * s_at[path])) & 15;
        const uint64_t a = rd64(d + at), b = rd64(d + at + 8);
        at += 16; s_at[path] = (s_at[path] + 1) % s_nreg[path]; --s_left[path];
        if (r == 14) put((unsigned)b & 0x7F, a);
        else if (r == 4) vertex((a & 0xFFFF) | (a >> 32 & 0xFFFF) << 16 | (b >> 4 & 0xFFFFFF) << 32 | (b >> 36 & 0xFF) << 56, !(b >> 47 & 1));
        else if (r == 5) vertex((a & 0xFFFF) | (a >> 32 & 0xFFFF) << 16 | (b & 0xFFFFFFFF) << 32, !(b >> 47 & 1));
        else if (r == 1) put(1, (a & 0xFF) | (a >> 32 & 0xFF) << 8 | (b & 0xFF) << 16 | (b >> 32 & 0xFF) << 24 | (uint64_t)s_packed_q << 32);
        else if (r == 2) { put(2, a); s_packed_q = (uint32_t)b; }
        else if (r == 3) put(3, (a & 0x3FFF) | (a >> 32 & 0x3FFF) << 16);
        else if (r == 0) put(0, a);
        else if (r > 5) put(r, a);
    }
}

int main(int argc, char **argv)
{
    FILE *f = argc > 1 ? fopen(argv[1], "rb") : NULL;
    if (!f) return 2;
    fseek(f, 0, SEEK_END); const size_t n = (size_t)ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *d = malloc(n);
    if (!d || fread(d, 1, n, f) != n || rd32(d) != 0xFFFFFFFFu) return 2;
    const int skip = argc > 2 ? atoi(argv[2]) : 1, count = argc > 3 ? atoi(argv[3]) : 1 << 30;
    const size_t head = 8 + (size_t)rd32(d + 4), state = rd32(d + 12);
    FILE *const list = argc > 4 ? fopen(argv[4], "wb") : NULL;
    int fields = 0, seen = 0;
    for (size_t at = head + state + 8192; at < n && seen < count;) {
        const unsigned id = d[at++];
        if (id == 0) { const unsigned size = rd32(d + at + 1); transfer(d[at], d + at + 5, size); at += 5 + size; }
        else if (id == 1) {
            ++at;
            if (++fields == skip) { memset(&s_all, 0, sizeof s_all); memset(s_kind, 0, sizeof s_kind); s_worst = 0; }
            else if (fields > skip) { ++seen; if (s_now > s_worst) s_worst = s_now; }
            s_now = 0;
            if (s_list) { const uint64_t end = 0; fwrite(&end, sizeof end, 1, s_list); }
            s_list = fields >= skip && seen < count ? list : NULL;
        } else if (id == 2) at += 4;
        else if (id == 3) at += 8192;
        else { fprintf(stderr, "not a packet: %u at %zu\n", id, at); return 2; }
    }
    if (!seen) return 3;
    if (list) fclose(list);
    const double per = 1.0 / seen, ms = per / 147456.0;
    printf("fields %d gs_ms %.3f worst_ms %.3f fill_ms %.3f image_ms %.3f pixels %.0f textured %.0f blended %.0f tris %.0f sprites %.0f qwords %.0f image_bytes %.0f\n",
           seen, ((double)s_all.clock + (double)s_all.image / 8) * ms, s_worst / 147456.0, (double)s_all.clock * ms, (double)s_all.image / 8 * ms,
           s_all.pixels * per, s_all.tex_pixels * per, s_all.blend_pixels * per, s_all.tris * per, s_all.sprites * per, s_all.qwords * per, s_all.image * per);
    for (int i = 0; i < KINDS; ++i)
        if (s_kind[i].clock)
            printf("  %-13s ms %.3f pixels %.0f textured %.0f tris %.0f sprites %.0f\n", k_kind[i], s_kind[i].clock * ms,
                   s_kind[i].pixels * per, s_kind[i].tex_pixels * per, s_kind[i].tris * per, s_kind[i].sprites * per);
    return 0;
}
