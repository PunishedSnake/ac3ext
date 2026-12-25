/*
 * logic/editor_kit.c - boxes, letters and pictures over the land (editor_kit.h).
 * Two pages take turns: one is shown while the next is made.
 */
#include "logic/editor_kit.h"
#include "logic/port.h"
#include "canvas.h"

#include <malloc.h>
#include <stdlib.h>

enum { MOST = 6144 };
static u32 s_most = MOST;
static Canvas *s_page[2];
static u32 s_at;
static Canvas *s_c;
static float s_squeeze = 1, s_widen = 1, s_about;
static u16 *s_picture[CANVAS_PICTURES];

bool ek_begin(void)
{
    for (u32 i = 0; i < 2; ++i) {
        if (s_page[i]) continue;
        Canvas *const c = calloc(1, sizeof *c);
        CanvasVertex *const v = malloc(s_most * sizeof *v);
        if (!c || !v) { free(c); free(v); return false; }
        c->vertex = v; c->most = s_most;
        s_page[i] = c;
    }
    for (u32 i = 0; i < CANVAS_LETTERS; ++i) g_canvas_pages.letters[i] = k_editor_letters[i];
    s_at ^= 1;
    s_c = s_page[s_at];
    s_c->vertices = s_c->runs = 0;
    s_squeeze = s_widen = 1;
    return true;
}
void ek_most(u32 vertices) { s_most = vertices ? vertices : MOST; }
void ek_squeeze(float share) { s_squeeze = share; }
void ek_widen(float share, float about) { s_widen = share; s_about = about; }
void ek_end(void) { if (s_c) g_canvas = s_c; }
void ek_close(void)
{
    if (!s_page[0] && !g_canvas) return;
    g_canvas = NULL;
    display_retire_geometry();                      /* (nothing on its way reads them any more) */
    for (u32 i = 0; i < 2; ++i) {
        if (s_page[i]) { free(s_page[i]->vertex); free(s_page[i]); }
        s_page[i] = NULL;
    }
    for (u32 i = 0; i < CANVAS_PICTURES; ++i) { free(s_picture[i]); s_picture[i] = NULL; g_canvas_pages.picture[i] = NULL; g_canvas_pages.square[i] = 0; ++g_canvas_pages.version[i]; }
    s_c = NULL;
}

/* room for n vertices more, of a kind; NULL: the page is full */
static CanvasVertex *add(u32 what, u32 from, u32 n)
{
    if (!s_c || s_c->vertices + n > s_c->most) return NULL;
    CanvasRun *r = s_c->runs ? &s_c->run[s_c->runs - 1] : NULL;
    if (!r || r->what != what || r->from != from || r->count + n > 60000u) {
        if (s_c->runs == CANVAS_RUNS) return NULL;
        r = &s_c->run[s_c->runs++];
        *r = (CanvasRun){ (u8)what, (u8)from, 0 };
    }
    r->count = (u16)(r->count + n);
    s_c->vertices += n;
    return &s_c->vertex[s_c->vertices - n];
}
static void put(CanvasVertex *v, float x, float y, u32 u, u32 t, u32 rgb, u32 much)
{
    if (s_widen != 1) x = s_about + (x - s_about) * s_widen;
    if (s_squeeze != 1) x = 320 + (x - 320) * s_squeeze;
    *v = (CanvasVertex){ (s16)(x * 16), (s16)(y * 16), (u16)u, (u16)t, { (u8)(rgb >> 16), (u8)(rgb >> 8), (u8)rgb, (u8)much } };
}

void ek_box(s32 x, s32 y, s32 w, s32 h, u32 rgb, u32 much)
{
    CanvasVertex *const v = w > 0 && h > 0 ? add(CANVAS_SPRITES, CANVAS_FLAT, 2) : NULL;
    if (!v) return;
    put(v, (float)x, (float)y, 0, 0, rgb, much); put(v + 1, (float)(x + w), (float)(y + h), 0, 0, rgb, much);
}
void ek_shade(s32 x, s32 y, s32 w, s32 h, u32 rgb, u32 top, u32 bottom)
{
    CanvasVertex *const v = add(CANVAS_TRIANGLES, CANVAS_FLAT, 6);
    if (!v) return;
    static const u8 k_x[6] = { 0, 1, 0, 1, 0, 1 }, k_y[6] = { 0, 0, 1, 0, 1, 1 };
    for (u32 i = 0; i < 6; ++i) put(v + i, (float)(x + k_x[i] * w), (float)(y + k_y[i] * h), 0, 0, rgb, k_y[i] ? bottom : top);
}
void ek_frame(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    ek_box(x, y, w, 1, rgb, 128); ek_box(x, y + h - 1, w, 1, rgb, 128);
    ek_box(x, y + 1, 1, h - 2, rgb, 128); ek_box(x + w - 1, y + 1, 1, h - 2, rgb, 128);
}
void ek_line(float x0, float y0, float x1, float y1, u32 rgb, u32 much)
{
    /* what is far outside the page is cut off: the GS's coordinates go round */
    const float d[2] = { x1 - x0, y1 - y0 }, p[2] = { x0, y0 }, lo[2] = { -100, -100 }, hi[2] = { 740, 580 };
    float from = 0, to = 1;
    for (u32 k = 0; k < 2; ++k) {
        if (fabsf(d[k]) < 0.001f) { if (p[k] < lo[k] || p[k] > hi[k]) return; continue; }
        const float a = (lo[k] - p[k]) / d[k], b = (hi[k] - p[k]) / d[k];
        from = fmaxf(from, fminf(a, b)); to = fminf(to, fmaxf(a, b));
    }
    if (from >= to) return;
    x1 = x0 + d[0] * to; y1 = y0 + d[1] * to; x0 += d[0] * from; y0 += d[1] * from;
    CanvasVertex *const v = add(CANVAS_LINES, CANVAS_FLAT, 2);
    if (!v) return;
    put(v, x0, y0, 0, 0, rgb, much); put(v + 1, x1, y1, 0, 0, rgb, much);
}
void ek_triangle(const float at[3][2], u32 rgb, u32 much)
{
    for (u32 i = 0; i < 3; ++i) if (fabsf(at[i][0]) > 1900 || fabsf(at[i][1]) > 1900) return;
    CanvasVertex *const v = add(CANVAS_TRIANGLES, CANVAS_FLAT, 3);
    if (v) for (u32 i = 0; i < 3; ++i) put(v + i, at[i][0], at[i][1], 0, 0, rgb, much);
}
/* a strip between two arcs round (x, y), and its two soft edges of a point each */
static void arc(float x, float y, float inner, float outer, float from, float turn, u32 steps, u32 rgb, u32 much)
{
    const float r[4] = { inner > 0 ? inner - 0.5f : 0, inner > 0 ? inner + 0.5f : 0, outer - 0.5f, outer + 0.5f };
    const u32 a[4] = { inner > 0 ? 0 : much, much, much, 0 };
    float was[2] = { cosf(from), sinf(from) };
    for (u32 s = 1; s <= steps; ++s) {
        const float at = from + turn * (float)s / (float)steps, now[2] = { cosf(at), sinf(at) };
        for (u32 k = inner > 0 ? 0 : 1; k < 3; ++k) {
            CanvasVertex *const v = add(CANVAS_TRIANGLES, CANVAS_FLAT, r[k] > 0 ? 6 : 3);
            if (!v) return;
            put(v, x + r[k + 1] * was[0], y + r[k + 1] * was[1], 0, 0, rgb, a[k + 1]);
            put(v + 1, x + r[k + 1] * now[0], y + r[k + 1] * now[1], 0, 0, rgb, a[k + 1]);
            put(v + 2, x + r[k] * was[0], y + r[k] * was[1], 0, 0, rgb, a[k]);
            if (r[k] <= 0) continue;
            v[3] = v[1]; v[4] = v[2];
            put(v + 5, x + r[k] * now[0], y + r[k] * now[1], 0, 0, rgb, a[k]);
        }
        was[0] = now[0]; was[1] = now[1];
    }
}
void ek_ring(float x, float y, float inner, float outer, u32 rgb, u32 much) { arc(x, y, inner, outer, 0, 6.2831853f, outer < 20 ? 16 : 40, rgb, much); }
static void soft_box(float x, float y, float w, float h, u32 rgb, u32 much)
{
    CanvasVertex *const v = add(CANVAS_SPRITES, CANVAS_FLAT, 2);
    if (v) { put(v, x, y, 0, 0, rgb, much); put(v + 1, x + w, y + h, 0, 0, rgb, much); }
}
void ek_round(float x, float y, float w, float h, float r, u32 rgb, u32 much)
{
    static const float k_from[4] = { 3.1415927f, 4.712389f, 1.5707963f, 0 };
    r = fminf(r, fminf(w, h) / 2);
    soft_box(x + r, y, w - 2 * r, h, rgb, much);
    soft_box(x, y + r, r, h - 2 * r, rgb, much); soft_box(x + w - r, y + r, r, h - 2 * r, rgb, much);
    for (u32 k = 0; k < 4; ++k) arc(k & 1 ? x + w - r : x + r, k & 2 ? y + h - r : y + r, 0, r, k_from[k], 1.5707963f, r < 12 ? 4 : 8, rgb, much);
}
void ek_panel(s32 x, s32 y, s32 w, s32 h, const char *title)
{
    ek_box(x, y, w, h, EK_BLACK, 98);
    ek_box(x, y, w, 1, EK_GREY, 110); ek_box(x, y + h - 1, w, 1, EK_GREY, 60);
    if (!title) return;
    ek_box(x, y + 1, 4, 21, EK_ORANGE, 128);
    ek_box(x + 4, y + 1, w - 4, 21, EK_DARK, 100);
    ek_say(EF_HEAD, x + 11, y + 12, w - 18, title, EK_CREAM);
}

/* ---- letters ---- */

static u32 next_code(const char **text)
{
    const u8 *s = (const u8 *)*text;
    u32 c = *s++;
    if (c >= 0xE0 && s[0] && s[1]) { c = (c & 15u) << 12 | (s[0] & 63u) << 6 | (s[1] & 63u); s += 2; }
    else if (c >= 0xC0 && s[0]) { c = (c & 31u) << 6 | (s[0] & 63u); s += 1; }
    *text = (const char *)s;
    return c;
}
static const EditorLetter *letter_of(const EditorFace *f, u32 code)
{
    s32 lo = 0, hi = (s32)f->count - 1;
    while (lo <= hi) {
        const s32 mid = (lo + hi) >> 1;
        const EditorLetter *const l = &f->letters[mid];
        if (l->code == code) return l;
        if (l->code < code) lo = mid + 1; else hi = mid - 1;
    }
    return NULL;
}
/* a headline's face has capitals only; what it lacks comes from the other */
static const EditorLetter *find(u32 *face, u32 code)
{
    const EditorLetter *l = letter_of(&k_editor_faces[*face], code);
    if (!l && *face != EF_TEXT) { *face = EF_TEXT; l = letter_of(&k_editor_faces[EF_TEXT], code); }
    return l;
}
s32 ek_width(u32 face, const char *text)
{
    s32 w = 0;
    while (*text) {
        const u32 c = next_code(&text);
        u32 f = face;
        const EditorLetter *const l = c == ' ' ? NULL : find(&f, c);
        w += l ? l->step : k_editor_faces[face].space;
    }
    return w;
}
s32 ek_say(u32 face, s32 x, s32 middle, s32 w, const char *text, u32 rgb)
{
    static const u32 k_sign[5] = { 0, 0x40D8A8u, 0xF86058u, 0x88A8F8u, 0xF090D0u };           /* (the pad's own colours) */
    const s32 wide = ek_width(face, text);
    const float share = w && wide > w ? (float)w / (float)wide : 1;
    float at = (float)x;
    while (*text) {
        const u32 c = next_code(&text);
        u32 f = face;
        const EditorLetter *const l = c == ' ' ? NULL : find(&f, c);
        if (l) {
            CanvasVertex *const v = add(CANVAS_SPRITES, CANVAS_LETTER + l->page, 2);
            const float y = (float)(middle - k_editor_faces[f].middle);
            if (v) {
                const u32 colour = c < 5 ? k_sign[c] : c < 32 ? EK_CREAM : rgb;
                put(v, at, y, 16u * l->x, 16u * l->y, colour, 128);
                put(v + 1, at + l->w * share, y + k_editor_faces[f].high, 16u * (l->x + l->w), 16u * (l->y + (u32)k_editor_faces[f].high), colour, 128);
            }
        }
        at += (l ? l->step : k_editor_faces[face].space) * share;
    }
    return (s32)(at + 0.99f) - x;
}
void ek_middle(u32 face, s32 x, s32 w, s32 middle, const char *text, u32 rgb)
{
    const s32 wide = AC3_MIN(w, ek_width(face, text));
    ek_say(face, x + (w - wide) / 2, middle, w, text, rgb);
}
void ek_right(u32 face, s32 right, s32 middle, const char *text, u32 rgb) { ek_say(face, right - ek_width(face, text), middle, 0, text, rgb); }

/* ---- pictures ---- */

u16 *ek_picture_room(u32 n)
{
    if (!s_picture[n]) s_picture[n] = memalign(64, 32768);
    return s_picture[n];
}
void ek_picture_square(u32 n, bool square) { g_canvas_pages.square[n] = square; }
void ek_textured(u32 n, const float at[3][2], const u16 uv[3][2], const u32 rgb[3])
{
    CanvasVertex *const v = s_picture[n] ? add(CANVAS_TRIANGLES, CANVAS_PICTURE + n, 3) : NULL;
    if (v) for (u32 i = 0; i < 3; ++i) put(v + i, at[i][0], at[i][1], uv[i][0], uv[i][1], rgb[i], 128);
}
void ek_picture_done(u32 n) { ++g_canvas_pages.version[n]; g_canvas_pages.picture[n] = s_picture[n]; }
void ek_picture(u32 n, s32 u, s32 v, s32 tw, s32 th, s32 x, s32 y, s32 w, s32 h, u32 much)
{
    CanvasVertex *const c = s_picture[n] ? add(CANVAS_SPRITES, CANVAS_PICTURE + n, 2) : NULL;
    if (!c) return;
    put(c, (float)x, (float)y, (u32)(16 * u), (u32)(16 * v), 0x808080u, much);
    put(c + 1, (float)(x + w), (float)(y + h), (u32)(16 * (u + tw)), (u32)(16 * (v + th)), 0x808080u, much);
}
