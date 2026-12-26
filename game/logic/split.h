/*
 * logic/split.h - two views in one picture, one above the other (split.c).
 */
#ifndef AC3_LOGIC_SPLIT_H
#define AC3_LOGIC_SPLIT_H

#include "logic/port.h"

enum { HALF_NONE, HALF_UPPER, HALF_LOWER };
extern int g_half;                      /* the part of the picture that is being drawn; HALF_NONE: all of it */
enum { HALF_LINES = 120 };

u32  picture_buffer(void);              /* which of the two pictures in video memory is drawn into: 0 at line 0, 1 at line 256 */
bool split_begin(u32 fn);               /* a tick's drawing begins (frame.c): the lower half is built and sent; false: there is one view */
void split_upper_done(void);            /* the player's passes are over */
void split_end(void);                   /* the upper half has been sent (flow/frame.c) */
u32  split_env(void);                   /* the drawing environment of the picture that is drawn into */

/* smooth.c: what the draw passes change in the game's memory is kept and put back */
bool smooth_keep(void);
void smooth_back(void);
/* flow/frame.c: the picture built so far goes to the renderer, a field before the tick's own */
void picture_between(void);
#endif
