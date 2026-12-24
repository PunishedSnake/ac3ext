/*
 * logic/photo.h - what PHOTO MODE (logic/photo_mode.c) asks of the renderer
 * (runtime/src/gs/gs_photo.c).
 */
#ifndef AC3_LOGIC_PHOTO_H
#define AC3_LOGIC_PHOTO_H

#include <stdint.h>

typedef struct PhotoLook {
    int on;
    uint8_t cut[3], gain[3], lift[3];   /* a channel becomes (it - cut) * gain / 128 + lift */
    uint8_t vignette;                   /* 0 to 3 */
    int save;                           /* 1: the next picture is written to the game's folder */
    int saved;                          /* the number it got; -1: it could not be */
    int told;                           /* ticks that is still shown */
} PhotoLook;
extern PhotoLook g_photo;
extern uint8_t g_pad_sticks[4];         /* left x, y, right x, y as the pad has them (pad.c) */
extern uint16_t g_pad_raw;              /* and its buttons (PS1 bits, held: 1) */

#endif
