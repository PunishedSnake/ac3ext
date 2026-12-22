/*
 * ac3/gs_rec.h - draw records: primitives handed to the renderer decoded,
 * without PS1 command words, packets or ordering-table links.
 *
 * The renderer's input used to be the PS1 GPU's command words only: game
 * code wrote packets into guest RAM, linked them into ordering tables, and
 * the list walk parsed them again (gpu.c, gp0). A producer that writes
 * records instead fills these structures in EE memory and links the run of
 * them to an ordering-table node (display_link_records): the walk draws them
 * at that node, in their order, through the same emission as parsed packets
 * (gsb_poly, gsb_rect_rec: one source for every drawing rule).
 *
 * The fields are the primitive's own values, as the PS1 commands carry them
 * (so both ways meet in the one emission): positions before the drawing
 * offset, 24-bit colours, texel coordinates in the page. See
 * docs/NATIVE_RENDER.md, step 2.
 */
#ifndef AC3_GS_REC_H
#define AC3_GS_REC_H

#include <stdint.h>

/* What a polygon's producer knew about its corners. What it does not say is
 * found by the corner's whole-pixel screen position (gte_notes.c), which
 * gives whatever was projected there last: right for nearly every vertex,
 * another object's now and then. A producer that has the projection in hand
 * says so. */
enum {
    NOTE_DEPTH_BY_POSITION = 0,
    NOTE_DEPTH_OWN = 1,         /* z[]: the corners' own depths */
    NOTE_DEPTH_ENTRY = 2,       /* corners placed around a projected point: its ordering-table entry's depth */
    NOTE_DEPTH = 3,
    NOTE_FRACTIONS = 4,         /* frac[] */
    NOTE_TERRAIN = 8            /* the game's own terrain (the fade at its cut) */
};

/* op: the primitive's kind and flags (the PS1 command's code: polygons
 * 0x20-0x3F, rectangles 0x60-0x7F). Bits for polygons: 0x10 Gouraud, 0x08
 * quad, 0x04 textured, 0x02 semi-transparent, 0x01 raw texture. */
typedef struct {
    uint8_t op, n;          /* n: 3 or 4 corners */
    uint16_t clut, tpage;   /* (textured) the CLUT's position (x/16 | y << 6) and the page's bits */
    uint8_t notes, pad;     /* NOTE_*: which of frac and z are the producer's own */
    uint32_t rgb[4];        /* per corner (one for all unless Gouraud) */
    uint32_t xy[4];         /* y << 16 | x, 11-bit signed, before the drawing offset */
    uint16_t uv[4];         /* (textured) v << 8 | u */
    uint8_t frac[4];        /* (NOTE_FRACTIONS) sub-pixel offsets, fx | fy << 4 (1/16 px) per corner */
    uint16_t z[4];          /* (NOTE_DEPTH_OWN) SZ per corner, in the terrain's scale */
} GsPoly;

typedef struct {
    uint8_t op;             /* 0x60-0x7F: size in bits 3-4 (0 free, 1 1x1, 2 8x8, 3 16x16), textured 0x04, semi 0x02, raw 0x01 */
    uint8_t pad;
    uint16_t clut;
    uint32_t rgb, xy;
    uint16_t uv, w, h;      /* (free size) */
} GsRect;

typedef struct {
    uint8_t op;             /* 0x40 flat, 0x50 Gouraud; 0x02 semi-transparent (one segment: a polyline is several) */
    uint8_t pad[3];
    uint32_t rgb[2], xy[2];
} GsLine;

static inline uint32_t gs_upload_pixels(uint32_t wh)
{
    return (((wh - 1) & 1023u) + 1) * ((((wh >> 16) - 1) & 511u) + 1);
}

/* A complete transfer owns its parameters. Only image pixels occupy
 * the word ring. GR_CMD retains incomplete streams and unknown commands. */
typedef struct { uint32_t color, source, dest, size, at; } GsTransfer;
typedef struct { uint32_t at, n; } GsCmd;

/* Synchronous image calls. A false return leaves the command untouched
 * for the streaming path. No payload address survives the call. */
typedef enum { GI_LOAD, GI_STORE, GI_MOVE, GI_CLEAR } GsImageOp;
int gpu_immediate_image(GsImageOp op, uint32_t xy, uint32_t wh, uint32_t argument);

/* State records have a register identity independent of packet opcodes.
 * Preserve unused low bits for the diagnostic packet round trip. */
typedef enum {
    GS_DRAW_PAGE, GS_DRAW_WINDOW, GS_DRAW_MIN, GS_DRAW_MAX,
    GS_DRAW_OFFSET, GS_DRAW_MASK
} GsDrawRegister;
typedef struct { GsDrawRegister reg; uint32_t value; } GsDrawState;

static inline GsDrawState gs_state_decode(uint32_t word)
{
    GsDrawState s = { (GsDrawRegister)((word >> 24) - 0xe1u), word & 0xffffffu };
    return s;
}

static inline uint32_t gs_state_word(GsDrawState s)
{
    return ((0xe1u + (uint32_t)s.reg) << 24) | (s.value & 0xffffffu);
}

enum { GR_POLY = 1, GR_RECT, GR_STATE, GR_LINE, GR_CMD, GR_FILL, GR_COPY, GR_UPLOAD };
typedef struct {
    uint8_t kind;
    uint32_t src;           /* the packet it came from (staged producers), the walk's hooks keyed to it run first; 0 none */
    union { GsPoly poly; GsRect rect; GsLine line; GsCmd cmd; GsTransfer transfer; GsDrawState state; };
} GsRec;

/* the PS1 command words of a primitive, as packets carry them (the
 * software rasteriser's input, and the test builds' comparisons) */
static inline int gs_poly_words(const GsPoly *q, uint32_t *w)
{
    const int g = (q->op & 0x10) != 0, tex = (q->op & 0x04) != 0;
    int k = 0;
    for (int i = 0; i < q->n; i++) {
        if (i == 0) w[k++] = ((uint32_t)q->op << 24) | (q->rgb[0] & 0xFFFFFF);
        else if (g) w[k++] = q->rgb[i] & 0xFFFFFF;
        w[k++] = q->xy[i];
        if (tex) w[k++] = q->uv[i] | ((uint32_t)(i == 0 ? q->clut : i == 1 ? q->tpage : 0) << 16);
    }
    return k;
}
static inline int gs_rect_words(const GsRect *r, uint32_t *w)
{
    int k = 0;
    w[k++] = ((uint32_t)r->op << 24) | (r->rgb & 0xFFFFFF);
    w[k++] = r->xy;
    if (r->op & 0x04) w[k++] = r->uv | ((uint32_t)r->clut << 16);
    if (!(r->op & 0x18)) w[k++] = r->w | ((uint32_t)r->h << 16);
    return k;
}
/* and back: the words of one primitive command into a record (0: not a
 * primitive this knows) */
static inline int gs_rec_from_words(GsRec *r, const uint32_t *w)
{
    const uint32_t op = w[0] >> 24;
    if (op >= 0x20 && op < 0x40) {
        GsPoly *q = &r->poly;
        const int g = (op & 0x10) != 0, tex = (op & 0x04) != 0;
        r->kind = GR_POLY; r->src = 0; q->op = (uint8_t)op; q->n = (op & 0x08) ? 4 : 3; q->clut = q->tpage = 0; q->notes = q->pad = 0;
        int k = 0;
        for (int i = 0; i < 4; i++) { q->rgb[i] = 0; q->xy[i] = 0; q->uv[i] = 0; q->frac[i] = 0; q->z[i] = 0; }
        for (int i = 0; i < q->n; i++) {
            q->rgb[i] = (i == 0 || !g ? w[0] : w[k++]) & 0xFFFFFF;
            if (i == 0) k = 1;
            q->xy[i] = w[k++];
            if (tex) {
                const uint32_t uv = w[k++];
                q->uv[i] = (uint16_t)uv;
                if (i == 0) q->clut = (uint16_t)(uv >> 16);
                if (i == 1) q->tpage = (uint16_t)(uv >> 16);
            }
        }
        if (!g) for (int i = 1; i < q->n; i++) q->rgb[i] = q->rgb[0];
        return 1;
    }
    if (op >= 0x60 && op < 0x80) {
        GsRect *t = &r->rect;
        r->kind = GR_RECT; r->src = 0; t->op = (uint8_t)op; t->pad = 0; t->rgb = w[0] & 0xFFFFFF; t->xy = w[1];
        int k = 2;
        t->uv = t->clut = 0;
        if (op & 0x04) { t->uv = (uint16_t)w[k]; t->clut = (uint16_t)(w[k] >> 16); k++; }
        t->w = t->h = 0;
        if (!(op & 0x18)) { t->w = (uint16_t)(w[k] & 0x3FF); t->h = (uint16_t)((w[k] >> 16) & 0x1FF); }
        return 1;
    }
    if (op >= 0xE1 && op <= 0xE6) { r->kind = GR_STATE; r->src = 0; r->state = gs_state_decode(w[0]); return 1; }
    return 0;
}
/* equal as drawn (the fields a primitive of this kind uses) */
static inline int gs_rec_same(const GsRec *a, const GsRec *b)
{
    uint32_t wa[16], wb[16];
    if (a->kind != b->kind) return 0;
    if (a->kind == GR_STATE) return a->state.reg == b->state.reg && a->state.value == b->state.value;
    const int na = a->kind == GR_POLY ? gs_poly_words(&a->poly, wa) : gs_rect_words(&a->rect, wa);
    const int nb = b->kind == GR_POLY ? gs_poly_words(&b->poly, wb) : gs_rect_words(&b->rect, wb);
    if (na != nb) return 0;
    for (int i = 0; i < na; i++) if (wa[i] != wb[i]) return 0;
    return 1;
}

/* Game side (runtime/src/gpu/gpu_hooks.c): records go into a ring that
 * outlives the frame being built and the one being drawn. */
GsRec *gr_add(void);                         /* the next record (never NULL; the ring wraps, loudly) */
uint32_t gr_pos(void);                       /* the next record's number (a run's start) */
GsRec *gr_at(uint32_t n);
uint32_t *gr_words(uint32_t n, uint32_t *at); /* room for n words of a VRAM command (GsCmd.at) */

/* Staged packets: a producer's packets built in EE memory at these
 * addresses, right behind the guest's RAM (on the PS2 also in memory: the
 * inline accessors of core/mem.h reach both with one compare), never in
 * guest RAM; its links to
 * ordering-table nodes are native links of their own kind until the stage
 * closes, when each chain becomes records (logic/draw_records.c). */
#define GR_STAGE_BASE 0x80200000u
#define GR_STAGE_SIZE 0x40000u
int32_t display_link_staged(uint32_t node, uint32_t first, uint32_t last);   /* its link's number, or -1 */
uint32_t display_staged_first(int32_t link);
void display_staged_done(int32_t link, uint32_t start);   /* the chain is now the records start.. (to the ring's position) */
/* the records from start up to gr_pos() after node, as one link (1), or 0:
 * the node is in no ordering table the walk knows */
int display_link_records(uint32_t node, uint32_t start);

/* Ordered template spans. Only addresses survive to the walk. Colours,
 * positions and any late changes to the chain are read there. */
extern int g_ordered_queue;
enum { GS_ORDER_MAX = 116 };
void display_ordered_run(const uint32_t *order, uint32_t count);

#endif
