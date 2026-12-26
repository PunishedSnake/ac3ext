/*
 * logic/paint.h - an aircraft of the player's disc in other colours (paint.c).
 */
#ifndef AC3_LOGIC_PAINT_H
#define AC3_LOGIC_PAINT_H

#include "ac3/types.h"

/* A colour: four bits each of red, green and blue; NO_PAINT: as what lies under it. */
enum { NO_PAINT = 0xF000 };
/* Which parts have one of their own. The later ones lie over the earlier. */
enum PaintPart { PAINT_BASE, PAINT_SECOND, PAINT_THIRD, PAINT_UNDER, PAINT_BAND, PAINT_NOSE, PAINT_TIPS, PAINT_FINS, PAINT_SPINE, PAINT_LEFT, PAINT_RIGHT, PAINT_PARTS };
/* What the second and the third are laid over the first as */
enum PaintPattern { PATTERN_NONE, PATTERN_CAMOUFLAGE, PATTERN_STRIPES, PATTERN_CHECKED, PATTERN_REAR, PATTERN_HALF };
typedef struct Paint { u8 pattern, size; u16 colour[PAINT_PARTS]; } Paint;      /* size: of the pattern, 0 to 255 of the aircraft's length */

/* model: as UNITS.BIN has it, offsets for pointers and numbers for palettes; its
 * corners' colours and its palettes are changed. row: bytes of a row of texels. */
void paint_model(const Paint *paint, u8 *model, u32 details, const u32 detail_at[4], const u8 *texels, u32 row, u8 *palettes, u32 many);
#endif
