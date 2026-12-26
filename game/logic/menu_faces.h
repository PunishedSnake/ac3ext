/*
 * logic/menu_faces.h - letters for the port's menu pages, one typeface like
 * that of each translation's pictures (menu_faces.c, made by tools/menu_faces.py).
 */
#ifndef AC3_LOGIC_MENU_FACES_H
#define AC3_LOGIC_MENU_FACES_H

#include "ac3/types.h"

enum { FACE_SAY_LWT, FACE_SAY_NEMO, FACE_SAY_JP, FACE_RING, FACE_HEAD, FACE_LABEL, FACE_CLASS, FACES };

typedef struct { u16 code; u8 x, line, wide, step; } FaceLetter;       /* step: how far the next one is */
typedef struct MenuFace {
    u8 high, middle, space;         /* a line's rows; the row the middle of its capitals is on; how wide a space is */
    u16 rows, count;                /* of the picture, 256 texels wide; letters, by their code */
    const FaceLetter *letters;
    const u8 (*picture)[128];       /* two texels a byte, 0..15 */
} MenuFace;
extern const MenuFace k_faces[FACES];

#endif
