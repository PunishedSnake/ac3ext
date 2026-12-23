/*
 * logic/draw.h - what the flight's producers draw with.
 *
 *     const u32 run = gr_pos();
 *     GsPoly *q = dr_poly(0x2E838383u);        (the PS1 command word: code and first colour)
 *     dr_xy4(q, a, b, c, d);
 *     dr_tex4(q, clut, page, uv0, uv1, uv2, uv3);
 *     packet = dr_link(bucket, run, packet);
 *
 * The records since run are drawn at the ordering-table entry bucket, in the
 * order written; runs at one entry the newest first, as AddPrim did. packet
 * is the frame's packet cursor: it moves only when the picture has no draw
 * list (g_draw_list 0, native_batch +16384), where the run is written into
 * guest RAM as packets and linked there.
 *
 * Order within a run is the order of the packets of a chain. A producer that
 * linked its packets one by one to one entry drew them last to first: it
 * links as many runs.
 */
#ifndef AC3_LOGIC_DRAW_H
#define AC3_LOGIC_DRAW_H

#include "logic/port.h"
#include "ac3/gs_rec.h"

u32 dr_link(u32 ot, u32 run, u32 packet);

/* A polygon from its command word (0x20-0x3F in the top byte): every corner
 * in the word's colour until the producer says otherwise, no texture, its
 * corners' fractions and depths found by position. */
AC3_INLINE GsPoly *dr_poly(u32 word)
{
    GsRec *r = gr_add();
    GsPoly *q = &r->poly;
    r->kind = GR_POLY;
    q->op = (u8)(word >> 24);
    q->n = (word & 0x08000000u) ? 4 : 3;
    q->clut = q->tpage = 0;
    q->notes = q->pad = 0;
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
 * (logic/view_proj.h); only with the picture's draw list (world_quads()). */
AC3_INLINE GsWorldQuad *dr_world_quad(u32 word, u32 tpage, u32 clut)
{
    GsRec *r = gr_add();
    r->kind = GR_WORLD_QUAD;
    r->quad.op = (u8)(word >> 24); r->quad.rgb = word & 0xFFFFFFu;
    r->quad.tpage = (u16)tpage; r->quad.clut = (u16)clut;
    return &r->quad;
}
extern int g_world_quads_on;   /* 0 (native_batch +524288): these effects through the exact GTE and general polygons, as before */
AC3_INLINE bool world_quads(void) { return g_world_quads_on && g_draw_list && g_own_depth && gte_fast_on; }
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
AC3_INLINE void dr_line(u32 word, u32 xy0, u32 c1, u32 xy1)
{
    GsRec *r = gr_add();
    r->kind = GR_LINE;
    r->line.op = (u8)((word >> 24) & ~0x08u);
    r->line.pad[0] = r->line.pad[1] = r->line.pad[2] = 0;
    r->line.rgb[0] = word & 0xFFFFFFu;
    r->line.rgb[1] = ((word & 0x10000000u) ? c1 : word) & 0xFFFFFFu;
    r->line.xy[0] = xy0; r->line.xy[1] = xy1;
}
/* A drawing register, by its PS1 word (0xE1 page and blend, 0xE2 window,
 * 0xE3-0xE4 area, 0xE5 offset, 0xE6 mask) */
AC3_INLINE void dr_state(u32 word)
{
    GsRec *r = gr_add();
    r->kind = GR_STATE;
    r->state = gs_state_decode(word);
}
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
/* What the producer knows of a polygon's corners (NOTE_*, ac3/gs_rec.h):
 * their sub-pixel fractions (frac, each 0x100 | fx | fy << 4; all or none
 * count) and depths (z, or NOTE_DEPTH_ENTRY for corners placed around a
 * projected point). */
void dr_notes(GsPoly *q, const u16 *frac, const u16 *z, int kind);

/* Corners at whole-pixel steps around one projected centre, exactly
 * (ports/exe_c/fx_exact.c): between fx_begin and fx_end, the polygons of the
 * records from run to the newest. */
void fx_records(u32 run);

#endif
