/*
 * logic/menu_kit.h - what the port's own menu pages are drawn with: the
 * game's letters, buttons and shapes (menu_kit.c).
 */
#ifndef AC3_LOGIC_MENU_KIT_H
#define AC3_LOGIC_MENU_KIT_H

#include "logic/screen_draw.h"

enum { KIT_SMALL, KIT_LARGE };          /* 13 lines high, as on the buttons; 18, as in the title boxes */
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

s32  kit_width(const char *text, u32 font);
/* rgb: 0xRRGGBB; black letters darken what is under them */
void kit_text(s32 x, s32 y, const char *text, u32 rgb, u32 font);
void kit_text_in(s32 x, s32 w, s32 y, const char *text, u32 rgb, u32 font);    /* in the middle of x .. x + w, narrower if they have to be */

/* A picture of the game's where it lies in the texture memory: x in texels of
 * its four bits, and where its palette is. */
typedef struct { u16 x, y, w, h, clut_x, clut_y; } KitPiece;
void kit_piece(const KitPiece *p, s32 x, s32 y, s32 w, s32 h, u32 rgb, s32 blend);

void kit_box(s32 x, s32 y, s32 w, s32 h, u32 rgb);
void kit_frame(s32 x, s32 y, s32 w, s32 h, u32 rgb);                            /* its outline */
void kit_button(s32 x, s32 y, s32 w, s32 h, u32 ring);                          /* black, with a ring in it (h: 30 and more) */
void kit_arrow(s32 x, s32 y, bool down, bool held);                             /* 12 x 19 */
void kit_footer(void);                                                          /* "O button to decide" */

/* a page as the game's own settings have it: the title's box, the page's name
 * on the right, the black column with its arrows; first what lies on it */
void kit_page(const char *title, const char *name, s32 arrows);                 /* arrows: 1 up, 2 down is held; 4: none */

#endif
