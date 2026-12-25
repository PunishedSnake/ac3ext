/* canvas.h - a page of the port's own over a finished picture of the world
 * (gs/gs_canvas.c): flat and textured triangles, sprites and lines at the
 * screen's full size, with letters whose edges are smooth. The Mission
 * Builder's editor is drawn with it (game/logic/editor_kit.c).
 *
 * Whoever draws fills a Canvas and shows it; the picture is taken from what
 * was shown last, so the next is made in another one. */
#ifndef CANVAS_H
#define CANVAS_H
#include <stdint.h>

#define CANVAS_W 640
#define CANVAS_H_LINES 480
#define CANVAS_LETTERS  3               /* pages of letters: 256 x 256 texels of 16 greys (how much of the colour shows) */
#define CANVAS_PICTURES 16              /* pictures: 256 x 64 texels of 16 bits, bit 15: there is something */
#define CANVAS_RUNS     512

typedef struct CanvasVertex {
    int16_t  x, y;                      /* sixteenths of a pixel of 640 x 480 */
    uint16_t u, v;                      /* sixteenths of a texel */
    uint8_t  rgba[4];                   /* a: 128 all of it */
} CanvasVertex;
enum { CANVAS_TRIANGLES, CANVAS_SPRITES, CANVAS_LINES };       /* 3, 2, 2 vertices each */
enum { CANVAS_FLAT = 0, CANVAS_LETTER = 1, CANVAS_PICTURE = 1 + CANVAS_LETTERS };   /* CanvasRun.from: that, + which */
typedef struct CanvasRun { uint8_t what, from; uint16_t count; } CanvasRun;            /* count: vertices */

typedef struct Canvas {
    CanvasVertex *vertex;
    uint32_t vertices, most, runs;
    CanvasRun run[CANVAS_RUNS];
} Canvas;

typedef struct CanvasPages {
    const uint8_t  *letters[CANVAS_LETTERS];       /* 32,768 bytes, 16-byte aligned */
    const uint16_t *picture[CANVAS_PICTURES];      /* 32,768 bytes, 16-byte aligned */
    uint32_t version[CANVAS_PICTURES];             /* moves with its picture */
    uint8_t  square[CANVAS_PICTURES];              /* it is 128 x 128 texels */
} CanvasPages;
extern CanvasPages g_canvas_pages;
extern const Canvas *volatile g_canvas;            /* what lies over the world; NULL: nothing */
#endif
