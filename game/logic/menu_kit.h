/*
 * logic/menu_kit.h - what the port's own menu pages are drawn with: the
 * game's letters, buttons and shapes (menu_kit.c).
 */
#ifndef AC3_LOGIC_MENU_KIT_H
#define AC3_LOGIC_MENU_KIT_H

#include "logic/screen_draw.h"
#include "logic/menu_faces.h"

enum { KIT_SOLID = -1, KIT_MIX, KIT_ADD, KIT_SUBTRACT };        /* how a picture goes on what lies under it */

#define KIT_BLACK  0x000000u
#define KIT_CREAM  0xF8F8E8u
#define KIT_ORANGE 0xF89818u            /* a chosen button's ring and letters */
#define KIT_GREY   0x787878u            /* any other's ring */
#define KIT_WHITE  0xF8F8F8u

/* The system's letters, taken while the title's pictures are loaded (load_tim). */
void kit_letters_take(u32 image, u32 place, u32 bits);
/* They and the buttons' corners are in the texture memory: asked in every
 * picture before anything is drawn. art: the options dialog's own pictures
 * too. False: there are none, and nothing can be drawn. */
bool kit_ready(bool art);

s32  kit_width(const char *text);
/* The system's letters, 13 lines high. rgb: 0xRRGGBB; black ones darken what is under them. */
void kit_text(s32 x, s32 y, const char *text, u32 rgb);
void kit_text_in(s32 x, s32 w, s32 y, const char *text, u32 rgb);    /* in the middle of x .. x + w, narrower if they have to be */
void kit_text_run(s32 x, s32 w, s32 y, const char *text, u32 rgb, u32 clock);  /* the same, but too long a text runs through; clock: pictures since it is there */
/* Letters like those of the pictures the player's language has: UTF-8, from x
 * on, at most w wide, the middle of their capitals on the line given. */
void kit_say(s32 x, s32 middle, s32 w, const char *text, u32 rgb);
/* those of another typeface (menu_faces.h): FACE_RING, FACE_HEAD, and FACE_LABEL where menu_english_art() says no */
void kit_face(u32 face, s32 x, s32 middle, s32 w, const char *text, u32 rgb);
s32  kit_face_width(u32 face, const char *text);
void kit_face_tall(u32 face, s32 x, s32 middle, s32 w, s32 tall, const char *text, u32 rgb);      /* so many times as high */
u32  kit_say_face(void);                                                        /* the one kit_say has */

/* A picture of the game's where it lies in the texture memory: x in texels of
 * its four bits, and where its palette is. */
typedef struct { u16 x, y, w, h, clut_x, clut_y; } KitPiece;
void kit_piece(const KitPiece *p, s32 x, s32 y, s32 w, s32 h, u32 rgb, s32 blend);

/* One of sixteen bits a texel that lies at px, py: no palette, 0 a hole. */
void kit_picture(u32 px, u32 py, u32 w, u32 h, s32 x, s32 y);

void kit_box(s32 x, s32 y, s32 w, s32 h, u32 rgb);
void kit_frame(s32 x, s32 y, s32 w, s32 h, u32 rgb);                            /* its outline */
void kit_button(s32 x, s32 y, s32 w, s32 h, u32 ring);                          /* black, with a ring in it (h: 30 and more) */
void kit_arrow(s32 x, s32 y, bool down, bool held);                             /* 12 x 19 */
void kit_footer(void);                                                          /* "O button to decide" */

/* a page as the game's own settings have it: the title's box (as kit_say has
 * it), the page's name on the right, the black column with its arrows; first what lies on it */
void kit_page(const char *title, const char *name, s32 arrows);                 /* arrows: 1 up, 2 down is held; 4: none */

#endif
