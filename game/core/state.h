/*
 * core/state.h - game state that lives outside guest RAM.
 *
 * Almost all of the game's state is in its PS1 data structures (core/mem.h).
 * What remains is the machine context the original code kept in CPU
 * registers across phase functions: the stack pointer, the phase function
 * that is running and its result, and a few registers the flight tick hands
 * from one part to the next.
 */
#ifndef AC3_CORE_STATE_H
#define AC3_CORE_STATE_H

#include "ac3/types.h"

struct ac3_state {
    u32 sp;             /* guest stack pointer; frames live in guest RAM (core/stack.h) */
    u32 phase_fn;       /* guest address of the phase function running this frame */
    u32 phase_result;   /* its return code (flow/scene.h, PHASE_RESULT_*) */
    u32 saved_s0;       /* flight tick: registers carried between its parts */
    u32 saved_ra;
    u32 saved_s4;
    u32 cop0[16];       /* the few COP0 registers the game reads back */
};

extern struct ac3_state g_ac3;

#endif
