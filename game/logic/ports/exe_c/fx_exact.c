/*
 * ports/exe_c/fx_exact.c - exact effect vertices for upstream's PC renderer.
 *
 * Upstream records sub-pixel positions of effect primitives so its Vulkan
 * renderer can redraw them at high resolution. Recording only happens in
 * the renderer's precise mode and never changes game state; on the PS2 it is
 * off.
 */
#include "logic/port.h"

void fx_begin(u32 word, const Exact *centre, double ratio) { (void)word; (void)centre; (void)ratio; }
void fx_record(u32 from, u32 to) { (void)from; (void)to; }
void fx_end(void) {}   /* closes an fx_begin recording */
