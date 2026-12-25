/*
 * logic/editor_kit.h - what the Mission Builder's editor is drawn with, over
 * the picture of the land (editor_kit.c, runtime/include/canvas.h): 640 x 480
 * points whatever the picture has. Letters: editor_letters.c.
 */
#ifndef AC3_LOGIC_EDITOR_KIT_H
#define AC3_LOGIC_EDITOR_KIT_H

#include "ac3/types.h"

/* the colours of the game's own menus (menu_kit.h), 0xRRGGBB */
#define EK_BLACK  0x000000u
#define EK_CREAM  0xF8F8E8u
#define EK_ORANGE 0xF89818u
#define EK_GREY   0x8C8C84u
#define EK_DARK   0x34342Eu
#define EK_GREEN  0x70E860u
#define EK_RED    0xF04830u
#define EK_BLUE   0x58A8F8u

typedef struct EditorLetter { u16 code; u8 page, x, y, w, step; } EditorLetter;
typedef struct EditorFace { u8 high, middle, space; u16 count; const EditorLetter *letters; } EditorFace;     /* (by their code) */
enum { EF_TEXT, EF_HEAD, EF_BIG, EDITOR_FACES };        /* (HEAD and BIG: capitals; what they lack comes from TEXT) */
extern const EditorFace k_editor_faces[EDITOR_FACES];
extern const u8 k_editor_letters[3][32768];

/* Signs in a text, as the pad has them */
#define S_TRIANGLE "\x01"
#define S_CIRCLE   "\x02"
#define S_CROSS    "\x03"
#define S_SQUARE   "\x04"
#define S_L1       "\x05"
#define S_R1       "\x06"
#define S_L2       "\x07"
#define S_R2       "\x08"
#define S_L3       "\x0B"
#define S_R3       "\x0C"
#define S_START    "\x0E"
#define S_SELECT   "\x0F"
#define S_PAD      "\x10"
#define S_LEFT     "\x11"               /* the left stick */
#define S_RIGHT    "\x12"

void ek_most(u32 vertices);             /* room for so many on a page made from now on; 0: the usual */
bool ek_begin(void);                    /* a new page; false: no memory */
void ek_squeeze(float share);           /* all after it narrower about the middle (16:9); 1 at a page's begin */
void ek_widen(float share, float about);        /* and before that wider about x = about: what has to be round */
void ek_end(void);                      /* it is shown from now on */
void ek_close(void);                    /* nothing lies over the picture any more */

void ek_box(s32 x, s32 y, s32 w, s32 h, u32 rgb, u32 much);                    /* much: 128 all of it */
void ek_shade(s32 x, s32 y, s32 w, s32 h, u32 rgb, u32 top, u32 bottom);       /* much of it above, and below */
void ek_frame(s32 x, s32 y, s32 w, s32 h, u32 rgb);
void ek_line(float x0, float y0, float x1, float y1, u32 rgb, u32 much);
void ek_triangle(const float at[3][2], u32 rgb, u32 much);
/* smooth edges: a box with round corners, a ring (from 0: a disc) */
void ek_round(float x, float y, float w, float h, float r, u32 rgb, u32 much);
void ek_ring(float x, float y, float inner, float outer, u32 rgb, u32 much);
void ek_panel(s32 x, s32 y, s32 w, s32 h, const char *title);                  /* the menus' black with a thin edge */
/* from x on, at most w wide (narrower if it has to be; 0: as it comes); how wide it came out */
s32  ek_say(u32 face, s32 x, s32 middle, s32 w, const char *text, u32 rgb);
s32  ek_width(u32 face, const char *text);
void ek_middle(u32 face, s32 x, s32 w, s32 middle, const char *text, u32 rgb);
void ek_right(u32 face, s32 right, s32 middle, const char *text, u32 rgb);
/* a picture: 256 x 64 texels of sixteen bits each (bit 15: something is there) */
u16 *ek_picture_room(u32 n);            /* to be drawn into; NULL: no memory */
void ek_picture_done(u32 n);
/* 128 x 128 texels instead; a triangle of it, u and v in sixteenths of a texel */
void ek_picture_square(u32 n, bool square);
void ek_textured(u32 n, const float at[3][2], const u16 uv[3][2], const u32 rgb[3]);
void ek_picture(u32 n, s32 u, s32 v, s32 tw, s32 th, s32 x, s32 y, s32 w, s32 h, u32 much);

/* what the editor says, in the player's language (editor_words.c) */
const char *ew(const char *english);

#endif
