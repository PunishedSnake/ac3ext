/*
 * flow/frame.h - the main loop.
 */
#ifndef AC3_FLOW_FRAME_H
#define AC3_FLOW_FRAME_H

#include "ac3/types.h"

/* Finish the frame whose phase function returned `result` (apply it, present,
 * start the next frame). Returns the next phase function's guest address. */
u32 main_loop_step(u32 result);

/* Start a frame; returns the phase function to run. */
u32 frame_begin(void);

/* Present the buffer just built. */
void frame_present(void);

/* Scene flow helpers. */
void scene_apply_phase_result(u32 result);
void scene_heap_reset(u32 base);
u32  scene_next_phase(void);
u32  scene_loader_phase(void);

#endif
