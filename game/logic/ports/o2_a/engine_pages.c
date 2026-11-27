/*
 * ports/o2_a/engine_pages.c - upstream's PC settings pages (not in the game).
 *
 * Upstream AC3-decomp adds extra pages to the Data Swallow options dialog
 * (page numbers from K_ENGINE_PAGE) to edit its PC settings: resolution,
 * widescreen, view distance and so on. They are only reachable when a PC
 * settings object exists, which the PS2 game never has; the entry points stay
 * so that the menu code's checks link.
 */
#include "logic/port.h"

void o2x_rect(s32 x, s32 y, s32 w, s32 h, u32 rgb) { (void)x; (void)y; (void)w; (void)h; (void)rgb; }
void o2x_box(s32 x, s32 y, s32 w, s32 h, u32 border, u32 fill) { (void)x; (void)y; (void)w; (void)h; (void)border; (void)fill; }
s32 o2x_text_width(const char *s, u32 font) { (void)s; (void)font; return 0; }
void o2x_text(s32 x, s32 y, const char *s, u32 rgb, u32 font, s32 scale) { (void)x; (void)y; (void)s; (void)rgb; (void)font; (void)scale; }
void o2x_options_buttons(void) {}
void o2x_page_tick(void) {}
