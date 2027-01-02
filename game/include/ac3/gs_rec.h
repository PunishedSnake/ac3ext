/*
 * ac3/gs_rec.h - draw records: primitives handed to the renderer decoded,
 * without PS1 command words, packets or ordering-table links.
 *
 * The renderer's input used to be the PS1 GPU's command words only: game
 * code wrote packets into guest RAM, linked them into ordering tables, and
 * the list walk parsed them again (gpu.c, gp0). A flight's producers fill
 * these structures in EE memory instead (logic/draw.h) and put the run of
 * them at an entry of the picture's draw list (display_link_records,
 * gpu/draw_list.c). They are drawn there, in their order, through the same
 * emission as parsed packets (gsb_poly, gsb_rect_rec: one source for every
 * drawing rule).
 *
 * The fields are the primitive's own values, as the PS1 commands carry them
 * (so both ways meet in the one emission): positions before the drawing
 * offset, 24-bit colours, texel coordinates in the page. See
 * docs/NATIVE_RENDER.md.
 */
#ifndef AC3_GS_REC_H
#define AC3_GS_REC_H

#include <stdint.h>

/* What a polygon's producer says of its corners beyond their whole pixels.
 * Without NOTE_DEPTHS or NOTE_SPRITE_Z it has the depth of its ordering-table entry. */
enum {
    NOTE_FRACTIONS = 1,         /* frac[]: where in their pixels */
    NOTE_DEPTHS = 2,            /* z[]: their own depths, for the Z buffer and the texture's perspective */
    NOTE_SPRITE_Z = 8,          /* z[0]: test one projected centre, keep affine UVs */
    NOTE_PERSPECTIVE = 4        /* z[]: for the texture's perspective alone */
};

/* op: the primitive's kind and flags (the PS1 command's code: polygons
 * 0x20-0x3F, rectangles 0x60-0x7F). Bits for polygons: 0x10 Gouraud, 0x08
 * quad, 0x04 textured, 0x02 semi-transparent, 0x01 raw texture. */
typedef struct {
    uint8_t op, n;          /* n: 3 or 4 corners */
    uint16_t clut, tpage;   /* (textured) the CLUT's position (x/16 | y << 6) and the page's bits */
    uint8_t notes, zs;      /* NOTE_*; z[] is 2^zs times the terrain's scale */
    uint32_t rgb[4];        /* per corner (one for all unless Gouraud) */
    uint32_t xy[4];         /* y << 16 | x, 11-bit signed, before the drawing offset */
    uint16_t uv[4];         /* (textured) v << 8 | u */
    uint8_t frac[4];        /* (NOTE_FRACTIONS) sub-pixel offsets, fx | fy << 4 (1/16 px) per corner */
    uint16_t z[4];          /* (NOTE_DEPTHS, NOTE_PERSPECTIVE) depth per corner */
} GsPoly;

typedef struct {
    uint8_t op;             /* 0x60-0x7F: size in bits 3-4 (0 free, 1 1x1, 2 8x8, 3 16x16), textured 0x04, semi 0x02, raw 0x01 */
    uint8_t pad;
    uint16_t clut;
    uint32_t rgb, xy;
    uint16_t uv, w, h;      /* (free size) */
    uint16_t z;             /* its SZ, in the terrain's scale; 0: its ordering-table entry's depth */
} GsRect;

typedef struct {
    uint8_t op;             /* 0x40 flat, 0x50 Gouraud; 0x02 semi-transparent (one segment: a polyline is several) */
    uint8_t trail, zs[2];    /* only the two distant aircraft strips own endpoint depths */
    uint32_t rgb[2], xy[2];
    uint16_t z[2];           /* projected SZ, each in its own 2^zs scale */
} GsLine;

static inline uint32_t gs_upload_pixels(uint32_t wh)
{
    return (((wh - 1) & 1023u) + 1) * ((((wh >> 16) - 1) & 511u) + 1);
}

/* A complete transfer: source (a copy's), dest, size as the PS1 commands
 * give them. An upload's pixels are at gr_words_at(at). */
typedef struct { uint32_t color, source, dest, size, at; } GsTransfer;

/* Images, at once: guest RAM (argument: its address) to VRAM and back, a
 * copy (argument: where to), a rectangle in one colour (argument: which). */
typedef enum { GI_LOAD, GI_STORE, GI_MOVE, GI_CLEAR } GsImageOp;
void gpu_image(GsImageOp op, uint32_t xy, uint32_t wh, uint32_t argument);

/* What a picture starts with: the area drawn into, the place of its corner
 * (0, 0), page and window (as GsDrawState has them), and a colour it is
 * cleared to first. */
typedef struct { int32_t x, y, w, h, off_x, off_y; uint32_t page, window; int clear; uint32_t rgb; } GsDrawEnv;
void gpu_draw_env(const GsDrawEnv *e);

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

/* Rectangles of one texel (stars, debris): n pairs of words, colour (its top
 * byte the command, 0x68 or 0x6A half transparent) and position, at
 * gr_words_at(at). */
typedef struct { uint32_t n, at; } GsDots;

/* A flat textured quad of the world whose producer projected it itself:
 * places in sixteenths of a pixel (before the drawing offset) and depths are
 * known, so the renderer has nothing to look up. Runs with one page, palette
 * and op draw without setting anything up again (gsb_world_quad). */
typedef struct {
    uint32_t rgb;
    uint16_t tpage, clut;
    int16_t x[4], y[4];
    uint16_t z[4], uv[4];   /* SZ in the terrain's scale; v << 8 | u */
    uint8_t op;             /* 0x2C, 0x2E */
} GsWorldQuad;

/* A lump of cloud (gs_clouds.c): two corners above, two below, in sixteenths
 * of a pixel before the drawing offset; its SZ; at each a colour and how much
 * of it shows (128: all), and where in the picture. A
 * GR_PUFFS record has n of them at gr_words_at(at). */
typedef struct {
    int16_t x[4], y[4];
    float z;
    uint32_t rgba[4];
    int16_t u[4], v[4];             /* 16ths of a texel in its own picture of 64 x 64, and past its ends */
    uint32_t kind;                  /* which picture */
} GsPuff;

#define AC3_GS_PUFFS 1                  /* (flight_compare: older revisions have none) */
enum { GR_POLY = 1, GR_RECT, GR_STATE, GR_LINE, GR_FILL, GR_COPY, GR_UPLOAD, GR_DOTS, GR_WORLD_QUAD, GR_PUFFS };
typedef struct {
    uint8_t kind;
    union { GsPoly poly; GsRect rect; GsLine line; GsTransfer transfer; GsDrawState state; GsDots dots; GsWorldQuad quad; };
} GsRec;

/* a world quad as the general record */
static inline void gs_world_quad_poly(const GsWorldQuad *w, GsPoly *q)
{
    q->op = w->op; q->n = 4; q->clut = w->clut; q->tpage = w->tpage;
    q->notes = NOTE_DEPTHS | NOTE_FRACTIONS; q->zs = 0;
    for (int i = 0; i < 4; i++) {
        q->rgb[i] = w->rgb; q->uv[i] = w->uv[i]; q->z[i] = w->z[i];
        q->xy[i] = ((uint32_t)(w->x[i] >> 4) & 0xFFFFu) | (uint32_t)(w->y[i] >> 4) << 16;
        q->frac[i] = (uint8_t)((w->x[i] & 15) | (w->y[i] & 15) << 4);
    }
}

/* a primitive as words (what the tests compare) */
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
        r->kind = GR_POLY; q->op = (uint8_t)op; q->n = (op & 0x08) ? 4 : 3; q->clut = q->tpage = 0; q->notes = q->zs = 0;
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
        r->kind = GR_RECT; t->op = (uint8_t)op; t->pad = 0; t->z = 0; t->rgb = w[0] & 0xFFFFFF; t->xy = w[1];
        int k = 2;
        t->uv = t->clut = 0;
        if (op & 0x04) { t->uv = (uint16_t)w[k]; t->clut = (uint16_t)(w[k] >> 16); k++; }
        t->w = t->h = 0;
        if (!(op & 0x18)) { t->w = (uint16_t)(w[k] & 0x3FF); t->h = (uint16_t)((w[k] >> 16) & 0x1FF); }
        return 1;
    }
    if (op >= 0xE1 && op <= 0xE6) { r->kind = GR_STATE; r->state = gs_state_decode(w[0]); return 1; }
    return 0;
}
/* equal as drawn (the fields a primitive of this kind uses) */
static inline int gs_rec_same(const GsRec *a, const GsRec *b)
{
    uint32_t wa[16], wb[16];
    if (a->kind != b->kind) return 0;
    if (a->kind == GR_LINE) {
        const GsLine *x = &a->line, *y = &b->line;
        if (x->op != y->op || x->trail != y->trail) return 0;
        for (int i = 0; i < 2; ++i) {
            if (x->xy[i] != y->xy[i] || x->rgb[i] != y->rgb[i]) return 0;
            if (x->trail && (x->z[i] != y->z[i] || x->zs[i] != y->zs[i])) return 0;
        }
        return 1;
    }
    if (a->kind == GR_STATE) return a->state.reg == b->state.reg && a->state.value == b->state.value;
    const int na = a->kind == GR_POLY ? gs_poly_words(&a->poly, wa) : gs_rect_words(&a->rect, wa);
    const int nb = b->kind == GR_POLY ? gs_poly_words(&b->poly, wb) : gs_rect_words(&b->rect, wb);
    if (na != nb) return 0;
    for (int i = 0; i < na; i++) if (wa[i] != wb[i]) return 0;
    return 1;
}

/* One picture's records (runtime/src/gpu/gpu_hooks.c), written while the
 * picture is built. */
GsRec *gr_add(void);                         /* the next record, not cleared (never NULL; full: a spare one, loudly) */
uint32_t gr_pos(void);                       /* the next record's number (a run's start) */
GsRec *gr_at(uint32_t n);
void gr_drop(uint32_t n);                    /* take back the records from n on */
uint32_t *gr_words(uint32_t n, uint32_t *at);          /* room for n words of an upload's pixels or dots (at: their place) */
const uint32_t *gr_words_at(uint32_t at, uint32_t n);

/* The picture's tables (runtime/src/gpu/draw_tables.c): what is linked to an
 * entry later is drawn first there, and entries from the last to the first.
 * A node is an entry by the guest address the game computes for it (table +
 * 4 * n); nothing is written there. The links return 1, or 0 when no table
 * has such an entry. */
void display_picture_begin(void);                                     /* all of the last picture's are gone */
void draw_table_open(uint32_t addr, uint32_t n);                      /* a table of n entries, empty */
void draw_world_open(uint32_t addr);                                  /* the flight's, of 4096 */
void display_list_close(void);
int display_link_records(uint32_t node, uint32_t start);              /* the records from start on */
int display_link_table(uint32_t node, uint32_t addr);                 /* all of another table */
int display_tick_noted(void);                                        /* what is linked so far, the tick drew itself */
/* ... and has again in its second picture: its tables, then; how far below the other buffer this one lies */
void display_tick_again(const uint32_t from[2], const uint32_t to[2], int lines);
void gpu_draw_table(uint32_t addr);                                   /* from the entry at addr down */
void gpu_draw_now(uint32_t start);                                    /* the records from start on, now */

#endif
