/*
 * flow/phase.h - running phase functions.
 */
#ifndef AC3_FLOW_PHASE_H
#define AC3_FLOW_PHASE_H

#include "ac3/types.h"

/* Run phase function `fn` for one frame. Its result is left in
 * g_ac3.phase_result. Returns false when nothing implements `fn`. */
bool phase_run(u32 fn);

/* Is `fn` one of the overlay loader's phases? */
bool phase_is_loader(u32 fn);

#endif
