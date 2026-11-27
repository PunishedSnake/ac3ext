/*
 * core/guest.h - guest addresses of the game's global variables (ACE3.BIN,
 * Japanese release v1.1). Each holds a pointer to a larger structure unless
 * noted.
 */
#ifndef AC3_CORE_GUEST_H
#define AC3_CORE_GUEST_H

/* Program image */
#define EXE_BSS_START          0x800BCE40u  /* zeroed by crt0 */
#define EXE_BSS_END            0x800CBFE8u
#define EXE_STACK_TOP_WORD     0x800257DCu  /* crt0 literal: initial stack pointer */
#define EXE_CRT0_RETURN        0x800257D4u  /* where main() returns to in crt0 */

/* Frame flow */
#define G_DISPLAY_REQUESTS     0x800BCE48u  /* -> display change requests (flow/display.c) */
#define G_DISPLAY_BUFFERS      0x800BCE58u  /* -> the two display buffers (flow/display.c) */
#define G_SCENE                0x800BCE60u  /* -> scene record (flow/scene.h) */
#define G_OVERLAY_SPRITES      0x800BCB98u  /* -> queue of small sprites drawn over the frame */
#define G_PHASE_GROUPS         0x800B0134u  /* table of phase groups (flow/scene.h) */
#define G_LOADER_PHASES        0x800B4674u  /* phase functions of the overlay loader */
#define G_TEXPAGE_SCRATCH      0x800BCE68u  /* word set to 0x00100010 after the overlay sprites */

/* libgpu internal state */
#define LIBGPU_OT_TAIL         0x800BBA24u  /* terminator node linked after each ClearOTagR */
#define LIBGPU_OT_TAIL_NEXT    0x800BBA10u

#endif
