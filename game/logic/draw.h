/*
 * logic/draw.h - what the game draws with.
 *
 *     const u32 run = gr_pos();
 *     GsPoly *q = dr_poly(0x2E838383u);        (the PS1 command word: code and first colour)
 *     dr_xy4(q, a, b, c, d);
 *     dr_tex4(q, clut, page, uv0, uv1, uv2, uv3);
 *     packet = dr_link(bucket, run, packet);
 *
 * The records since run are drawn at the ordering-table entry bucket, in the
 * order written; runs at one entry the newest first, as AddPrim did
 * (gpu/draw_tables.c). packet is the frame's packet cursor, which only the
 * menus' screens still need: it comes back as it was.
 *
 * Order within a run is the order of the packets of a chain. A producer that
 * linked its packets one by one to one entry drew them last to first: it
 * links as many runs.
 */
#ifndef AC3_LOGIC_DRAW_H
#define AC3_LOGIC_DRAW_H

#include "logic/port.h"
#include "ac3/gs_rec.h"

AC3_INLINE u32 dr_link(u32 ot, u32 run, u32 packet) { display_link_records(ot, run); return packet; }

/* A polygon from its command word (0x20-0x3F in the top byte): every corner
 * in the word's colour until the producer says otherwise, no texture, whole
 * pixels, the depth of the entry it is linked to. */
AC3_INLINE GsPoly *dr_poly(u32 word)
{
    GsRec *r = gr_add();
    GsPoly *q = &r->poly;
    r->kind = GR_POLY;
    q->op = (u8)(word >> 24);
    q->n = (word & 0x08000000u) ? 4 : 3;
    q->clut = q->tpage = 0;
    q->notes = q->zs = 0;
    q->rgb[0] = q->rgb[1] = q->rgb[2] = q->rgb[3] = word & 0xFFFFFFu;
    return q;
}
AC3_INLINE u32 dr_pt(u32 x, u32 y) { return (x & 0xFFFFu) | (y << 16); }
AC3_INLINE void dr_xy3(GsPoly *q, u32 a, u32 b, u32 c) { q->xy[0] = a; q->xy[1] = b; q->xy[2] = c; }
AC3_INLINE void dr_xy4(GsPoly *q, u32 a, u32 b, u32 c, u32 d) { q->xy[0] = a; q->xy[1] = b; q->xy[2] = c; q->xy[3] = d; }
AC3_INLINE void dr_rgb3(GsPoly *q, u32 b, u32 c) { q->rgb[1] = b & 0xFFFFFFu; q->rgb[2] = c & 0xFFFFFFu; }
AC3_INLINE void dr_rgb4(GsPoly *q, u32 b, u32 c, u32 d) { dr_rgb3(q, b, c); q->rgb[3] = d & 0xFFFFFFu; }
/* a flat polygon's colour, once it is known */
AC3_INLINE void dr_tint(GsPoly *q, u32 c) { q->rgb[0] = q->rgb[1] = q->rgb[2] = q->rgb[3] = c & 0xFFFFFFu; }
/* texture from the words a packet has them in: uv | CLUT << 16 with the
 * first corner, uv | page << 16 with the second */
AC3_INLINE void dr_tex(GsPoly *q, u32 uv0_clut, u32 uv1_page, u32 uv2, u32 uv3)
{
    q->uv[0] = (u16)uv0_clut; q->clut = (u16)(uv0_clut >> 16);
    q->uv[1] = (u16)uv1_page; q->tpage = (u16)(uv1_page >> 16);
    q->uv[2] = (u16)uv2; q->uv[3] = (u16)uv3;
}
/* A flat textured quad of the world, projected by its producer
 * (logic/view_proj.h). */
AC3_INLINE GsWorldQuad *dr_world_quad(u32 word, u32 tpage, u32 clut)
{
    GsRec *r = gr_add();
    r->kind = GR_WORLD_QUAD;
    r->quad.op = (u8)(word >> 24); r->quad.rgb = word & 0xFFFFFFu;
    r->quad.tpage = (u16)tpage; r->quad.clut = (u16)clut;
    return &r->quad;
}
/* A rectangle of its own size (0x60, 0x62: flat; 0x64-0x67 textured) or of
 * a fixed one (0x68 a dot, 0x70 8x8, 0x78 16x16). wh: h << 16 | w. */
AC3_INLINE GsRect *dr_rect(u32 word, u32 xy, u32 wh)
{
    GsRec *r = gr_add();
    GsRect *t = &r->rect;
    r->kind = GR_RECT;
    t->op = (u8)(word >> 24); t->pad = 0; t->clut = 0; t->uv = 0; t->z = 0;
    t->rgb = word & 0xFFFFFFu; t->xy = xy;
    t->w = (u16)(wh & 0x3FFu); t->h = (u16)((wh >> 16) & 0x1FFu);
    return t;
}
/* 0x40 flat, 0x50 from c0 to c1; 0x42, 0x52 half transparent */
AC3_INLINE GsLine *dr_line(u32 word, u32 xy0, u32 c1, u32 xy1)
{
    GsRec *r = gr_add();
    r->kind = GR_LINE;
    r->line.op = (u8)((word >> 24) & ~0x08u);
    r->line.trail = r->line.zs[0] = r->line.zs[1] = 0;
    r->line.z[0] = r->line.z[1] = 0;
    r->line.rgb[0] = word & 0xFFFFFFu;
    r->line.rgb[1] = ((word & 0x10000000u) ? c1 : word) & 0xFFFFFFu;
    r->line.xy[0] = xy0; r->line.xy[1] = xy1;
    return &r->line;
}
/* A drawing register, by its PS1 word (0xE1 page and blend, 0xE2 window,
 * 0xE3-0xE4 area, 0xE5 offset, 0xE6 mask) */
AC3_INLINE void dr_state(u32 word)
{
    GsRec *r = gr_add();
    r->kind = GR_STATE;
    r->state = gs_state_decode(word);
}
/* the page and blend word of E1 (libgpu's SetDrawMode): dither and "draws
 * into the picture shown" are its flags */
AC3_INLINE void dr_mode(u32 dither, u32 display, u32 page)
{
    dr_state(0xE1000000u | (page & 0x9FFu) | (display ? 0x200u : 0u) | (dither ? 0x400u : 0u));
}
/* Each independently sorted light run must select additive blending.
 * A black edge in half-blend mode darkens the scene underneath it. */
AC3_INLINE void dr_additive(void) { dr_mode(0, 1, 0x20u); }
/* a texture page's word from a place in it, its depth (0-2: 4, 8, 16 bits) and blend; a palette's from its place */
AC3_INLINE u32 dr_page(u32 x, u32 y, u32 depth, u32 blend)
{
    return (depth & 3u) << 7 | (blend & 3u) << 5 | (y & 0x100u) >> 4 | (x & 0x3FFu) >> 6 | (y & 0x200u) << 2;
}
AC3_INLINE u32 dr_clut(u32 x, u32 y) { return y << 6 | (x >> 4 & 0x3Fu); }
/* the area drawn into (libgpu's SetDrawArea; rect: four halfwords) */
AC3_INLINE void dr_area(s32 x, s32 y, s32 w, s32 h)
{
    const s32 x1 = AC3_MIN(AC3_MAX(x + w - 1, 0), 1023), y1 = AC3_MIN(AC3_MAX(y + h - 1, 0), 511);
    x = AC3_MIN(AC3_MAX(x, 0), 1023); y = AC3_MIN(AC3_MAX(y, 0), 511);
    dr_state(0xE3000000u | (u32)y << 10 | (u32)x);
    dr_state(0xE4000000u | (u32)y1 << 10 | (u32)x1);
}
AC3_INLINE void dr_area_at(u32 rect) { dr_area(mem_r16s(rect), mem_r16s(rect + 2), mem_r16s(rect + 4), mem_r16s(rect + 6)); }
/* a textured rectangle; uv_clut: v << 8 | u with the palette above */
AC3_INLINE void dr_sprite(u32 word, u32 xy, u32 uv_clut, u32 wh)
{
    GsRect *t = dr_rect(word, xy, wh);
    t->uv = (u16)uv_clut; t->clut = (u16)(uv_clut >> 16);
}
AC3_INLINE u32 dr_uv(u32 u, u32 v) { return (u & 255u) | (v & 255u) << 8; }
AC3_INLINE void dr_corners(GsPoly *q, u32 x0, u32 y0, u32 x1, u32 y1) { dr_xy4(q, dr_pt(x0, y0), dr_pt(x1, y0), dr_pt(x0, y1), dr_pt(x1, y1)); }
/* an image: texels u0..u1, v0..v1 at the corners */
AC3_INLINE void dr_image(GsPoly *q, u32 u0, u32 v0, u32 u1, u32 v1, u32 clut, u32 page)
{
    dr_tex(q, dr_uv(u0, v0) | clut << 16, dr_uv(u1, v0) | page << 16, dr_uv(u0, v1), dr_uv(u1, v1));
}
/* three bytes of the game's as a colour; a grey */
AC3_INLINE u32 dr_rgb_at(u32 at) { return mem_r8(at) | mem_r8(at + 1) << 8 | mem_r8(at + 2) << 16; }
AC3_INLINE u32 dr_grey(u32 v) { return (v & 255u) * 0x010101u; }
/* a point as the game keeps it: two halfwords */
AC3_INLINE u32 dr_pt_at(u32 at) { return mem_r16(at) | mem_r16(at + 2) << 16; }
AC3_INLINE void dr_put(u32 ot, u32 run) { display_link_records(ot, run); }
AC3_INLINE void dr_copy(u32 source, u32 dest, u32 size)
{
    GsRec *r = gr_add();
    r->kind = GR_COPY;
    r->transfer = (GsTransfer){ .source = source, .dest = dest, .size = size };
}
/* size texels at dest: room for them (two to a word), or NULL */
AC3_INLINE uint32_t *dr_upload(u32 dest, u32 size)
{
    uint32_t at = 0;
    uint32_t *w = gr_words((gs_upload_pixels(size) + 1) / 2, &at);
    if (!w) return NULL;
    GsRec *r = gr_add();
    r->kind = GR_UPLOAD;
    r->transfer = (GsTransfer){ .dest = dest, .size = size, .at = at };
    return w;
}
/* Dots: a record of them, then one after another (no other record's words
 * between: an upload starts a new one) */
AC3_INLINE GsRec *dr_dots(void)
{
    GsRec *r = gr_add();
    r->kind = GR_DOTS;
    r->dots = (GsDots){ 0, 0 };
    return r;
}
AC3_INLINE void dr_dot(GsRec *r, u32 word, u32 xy)
{
    uint32_t at;
    uint32_t *w = gr_words(2, &at);
    if (!r->dots.n) r->dots.at = at;
    if (at != r->dots.at + 2 * r->dots.n) return;   /* (no room: gr_words counted it) */
    w[0] = word; w[1] = xy;
    r->dots.n++;
}
/* n of them at once: their words, a colour and a place each, to be filled in
 * (none, without room for them) */
AC3_INLINE uint32_t *dr_dots_room(GsRec *r, u32 n)
{
    uint32_t at;
    uint32_t *w = gr_words(2 * n, &at);
    if (at == ~0u) return 0;
    r->dots = (GsDots){ n, at };
    return w;
}
/* n lumps of cloud, to be filled in (none, without room for them) */
AC3_INLINE GsPuff *dr_puffs(u32 n)
{
    uint32_t at;
    uint32_t *w = gr_words(n * (sizeof(GsPuff) / 4), &at);
    if (at == ~0u) return 0;
    GsRec *r = gr_add();
    r->kind = GR_PUFFS;
    r->dots = (GsDots){ n, at };
    return (GsPuff *)(void *)w;
}
/* A corner as it was projected: its whole pixel, the sixteenths below it
 * (fx | fy << 4), its depth, 2^zs times as the terrain's are counted. */
typedef struct { u32 xy; u16 z; u8 frac, zs; } Corner;
/* The range switch between consecutive samples can change the projection scale. */
AC3_INLINE void dr_trail_line(u32 rgb0, Corner a, u32 rgb1, Corner b)
{
    GsLine *l = dr_line(rgb0 | 0x52000000u, a.xy, rgb1, b.xy);
    l->trail = 1;
    l->z[0] = a.z; l->zs[0] = a.zs;
    l->z[1] = b.z; l->zs[1] = b.zs;
}
/* a model drawn 2^shift times as large as the terrain is as many times as deep */
AC3_INLINE Corner corner_at(const Spot *p, u32 shift)
{
    if (shift > 15) return (Corner){ p->xy, (u16)(p->z ? 1 : 0), (u8)(p->ex >> 8 & 15) | (p->ey >> 8 & 15) << 4, 0 };   /* (never: a guard for the shift) */
    return (Corner){ p->xy, (u16)p->z, (u8)(p->ex >> 8 & 15) | (p->ey >> 8 & 15) << 4, (u8)shift };
}
/* the same corner with its depth 2^zs times the terrain's (zs: no more than it has) */
AC3_INLINE Corner corner_scaled(Corner c, u32 zs)
{
    const u32 z = c.z >> (c.zs - zs);
    return (Corner){ c.xy, (u16)(c.z && !z ? 1u : z), c.frac, (u8)zs };
}
/* at a place in 4096ths of a pixel */
AC3_INLINE Corner corner_on(s32 ex, s32 ey, u32 z)
{
    return (Corner){ dr_pt((u32)(ex >> 12), (u32)(ey >> 12)), (u16)z, (u8)(ex >> 8 & 15) | (ey >> 8 & 15) << 4, 0 };
}
/* k / 4096 of the way from a to b, to the sixteenth */
AC3_INLINE Corner corner_between(Corner a, Corner b, s32 k)
{
    const s32 ax = (s16)a.xy * 16 + (a.frac & 15), ay = ((s32)a.xy >> 16) * 16 + (a.frac >> 4);
    const s32 bx = (s16)b.xy * 16 + (b.frac & 15), by = ((s32)b.xy >> 16) * 16 + (b.frac >> 4);
    if (a.zs != b.zs) { const u32 zs = AC3_MIN(a.zs, b.zs); a = corner_scaled(a, zs); b = corner_scaled(b, zs); }
    Corner c = corner_on((ax + ((bx - ax) * k >> 12)) * 256, (ay + ((by - ay) * k >> 12)) * 256, (u32)(a.z + ((b.z - a.z) * k >> 12)));
    c.zs = a.zs;
    return c;
}
/* a polygon's corners, with what notes says of them (NOTE_*, ac3/gs_rec.h) */
AC3_INLINE void dr_corner(GsPoly *q, u32 i, Corner c)
{
    if (c.zs != q->zs) c = corner_scaled(c, q->zs);
    q->xy[i] = c.xy; q->frac[i] = c.frac; q->z[i] = c.z;
}
AC3_INLINE void dr_at3(GsPoly *q, u32 notes, Corner a, Corner b, Corner c)
{
    q->notes = (u8)notes; q->zs = AC3_MIN(a.zs, AC3_MIN(b.zs, c.zs));
    dr_corner(q, 0, a); dr_corner(q, 1, b); dr_corner(q, 2, c);
}
AC3_INLINE void dr_at4(GsPoly *q, u32 notes, Corner a, Corner b, Corner c, Corner d)
{
    q->notes = (u8)notes; q->zs = AC3_MIN(AC3_MIN(a.zs, d.zs), AC3_MIN(b.zs, c.zs));
    dr_corner(q, 0, a); dr_corner(q, 1, b); dr_corner(q, 2, c); dr_corner(q, 3, d);
}
/* corners at whole-pixel steps around a projected point: all as far into their pixels as it */
AC3_INLINE void dr_fine(GsPoly *q, u8 frac)
{
    q->notes = NOTE_FRACTIONS;
    q->frac[0] = q->frac[1] = q->frac[2] = q->frac[3] = frac;
}
/* the corner of the record at a scratchpad address, kept beside it (mesh_helpers.c) */
extern Corner g_corner_beside[256];
AC3_INLINE Corner *corner_beside(u32 at) { return &g_corner_beside[(at & 0x3FFu) >> 2]; }

/* Corners at whole-pixel steps around one projected centre, exactly
 * (ports/exe_c/fx_exact.c): between fx_begin and fx_end, the polygons of the
 * records from run to the newest. */
void fx_records(u32 run);

#endif
