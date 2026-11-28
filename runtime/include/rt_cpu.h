/* CPUState: psxrecomp's guest CPU state, for the recompiled build.
 *
 * The native game (Makefile.native, AC3_NATIVE_PS2) shares the runtime
 * headers but never runs the recompiler: CPUState only appears there in
 * prototypes of the recompiled build's functions, as a pointer, so the name
 * is all it needs and psxrecomp is not part of that build. */
#ifndef AC3_RT_CPU_H
#define AC3_RT_CPU_H
#ifdef AC3_NATIVE_PS2
typedef struct CPUState CPUState;
#else
#include "cpu_state.h"
#endif
#endif
