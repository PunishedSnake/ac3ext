/*
 * smooth.c - upstream's in-between frame interpolation (PC only).
 *
 * Upstream AC3-decomp can draw interpolated frames between the game's 30 Hz
 * ticks for 60 FPS presentation on PC. It reads game state but never changes
 * it, and only runs when the player turns it on. The PS2 build keeps the
 * original 30 FPS; these entry points are inert.
 */
#include "logic/port.h"

void smooth_capture(u32 fn) { (void)fn; }       /* frame state for interpolation */
void smooth_reset(void) {}
bool smooth_ready(void) { return false; }
void smooth_blend(double t) { (void)t; }
bool smooth_draw(float t) { (void)t; return false; }
void smooth_read(SmoothPose *pose) { (void)pose; }
