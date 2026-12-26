/*
 * logic/plane_picture.h - an aircraft of the unit library as a picture, in any
 * colours and from any side (plane_picture.c): the page of aces.
 */
#ifndef AC3_LOGIC_PLANE_PICTURE_H
#define AC3_LOGIC_PLANE_PICTURE_H

#include "logic/paint.h"

bool plane_picture_open(u32 id, const Paint *paint);    /* read from the disc: by the lists' numbers (wing_planes.h); false: there is none */
void plane_picture_close(void);
/* w x h texels of 16 bits, 0 where nothing is; turn and tilt in radians; a texel is so many times as wide as high */
void plane_picture(u16 *to, u32 w, u32 h, float turn, float tilt, float wide);
#endif
