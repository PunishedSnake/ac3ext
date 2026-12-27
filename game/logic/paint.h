/*
 * logic/paint.h - an aircraft of the player's disc in another paint (paint.c).
 */
#ifndef AC3_LOGIC_PAINT_H
#define AC3_LOGIC_PAINT_H

#include "ac3/types.h"

/* A paint is a line of layers, each over the ones before it, with a semicolon
 * between them:  [where ...] what COLOUR numbers.  docs/ACES.md, "The paint". */
typedef struct Paint { const char *layers, *whose; } Paint;      /* whose: a name the player's own pictures can have (emblem) */

enum { PAINTED_PAGE = 32768, PAINTED_PALETTES = 8 };
/* model: as UNITS.BIN has it, offsets for pointers and numbers for palettes. type:
 * the library's number of it. Its corners get other texels, palettes and light.
 * page: 256 x 256 texels of 16 colours, and its palettes: the new texture.
 * false: there was no memory, and nothing has changed. */
bool paint_model(const Paint *paint, u32 type, u8 *model, u32 details, const u32 detail_at[4],
                 const u8 *texels, u32 row, const u8 *palettes, u32 many, u8 *page, u16 colours[PAINTED_PALETTES][16]);
/* The same aircraft as the player has it, twelve models in a pack (docs/AIRCRAFT_IMPORT.md,
 * "Flying them"), gets the texture that paint_model has made last. page, palettes:
 * the words its polygons name them by. Its glass and its engines stay as they are. */
void paint_player(u8 *pack, u32 page, u32 palettes);

/* A picture of the player's own for a wing or a fin (EMBLEMS.BIN, docs/ACES.md):
 * SIDE x SIDE of numbers, 0 where nothing is, 1 to 3 its colours. NULL: he has none of that name. */
enum { EMBLEM_SIDE = 24, EMBLEM_COLOURS = 3 };
typedef struct Emblem { char name[16]; u32 colour[EMBLEM_COLOURS]; u8 texel[EMBLEM_SIDE * EMBLEM_SIDE]; } Emblem;
const Emblem *emblem(const char *name, u32 length);
#endif
