/*
 * flow/display.h - display buffers, ordering tables and display changes.
 */
#ifndef AC3_FLOW_DISPLAY_H
#define AC3_FLOW_DISPLAY_H

#include "ac3/types.h"

/* Apply the display change requests posted by the running screen: buffering
 * mode, custom environments, screen position, background clear. */
void display_apply_requests(void);

/* VSync(mode) argument the current screen asked for: 1 = 60 Hz, 2 = 30 Hz. */
s32 display_vsync_interval(void);

/* Switch to the other display buffer and reset its ordering table and
 * packet cursor in the scene record. */
void display_flip_buffers(void);

/* Draw the queued marker sprites at table entry `ot`. */
void display_add_overlay_sprites(u32 ot);

#endif
