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

/* Draw the queued marker sprites into ordering table entry `ot` using packet
 * memory from `packet`; returns the next free packet address. */
u32 display_add_overlay_sprites(u32 ot, u32 packet);

/* Prepare the GPU packet of the DRAWENV at guest address `env`. */
void display_build_draw_env_packet(u32 env);

/* libgpu ClearOTagR: initialise an ordering table of `entries` entries. */
void gpu_clear_otag_r(u32 ot, u32 entries);

#endif
