/*
 * flow/scene.h - the scene record and the phase-function protocol.
 *
 * The game runs as a sequence of "phase functions". Each frame the main loop
 * calls the current phase function once; its return code (PHASE_RESULT_*)
 * tells the loop which phase runs next. Phases are organised in groups (one
 * group per screen or game mode); a group names the overlay it needs and the
 * heap base its data is loaded at. When the wanted overlay differs from the
 * loaded one, the overlay loader's phases run first.
 *
 * Field names follow what the code does with them; names marked "(inferred)"
 * are interpretations not yet confirmed by observing the game.
 */
#ifndef AC3_FLOW_SCENE_H
#define AC3_FLOW_SCENE_H

#include "ac3/types.h"
#include "core/guest.h"
#include "core/mem.h"

/* ---- scene record (guest address in G_SCENE) ---------------------------- */
#define SCENE_FLAGS            0    /* SCENE_FLAG_* */
#define SCENE_BUFFER_INDEX     4    /* display buffer being built: 0 or 1 */
#define SCENE_OT_MIDDLE        8    /* -> ordering table entry 1 of that buffer */
#define SCENE_OT_FRONT        12    /* -> entry 0: drawn last (overlay sprites) */
#define SCENE_OT_BACK         16    /* -> entry 2: list head, drawn first */
#define SCENE_PACKET_CURSOR   20    /* next free byte in the buffer's packet area */
#define SCENE_HEAP_CURSOR     24    /* scene heap: next free byte */
#define SCENE_HEAP_BASE       28    /* scene heap: start */
#define SCENE_VSYNC_COUNT     32    /* VSync(-1) at the end of the last frame */
#define SCENE_FRAME_COUNT     36    /* frames presented */
#define SCENE_GAME_FRAMES     40    /* frames counted while not paused (inferred) */
#define SCENE_GROUP           44    /* current phase group */
#define SCENE_PHASE           48    /* phase index within the group */
#define SCENE_OVERLAY_WANTED  52    /* overlay the group needs (-1: none) */
#define SCENE_OVERLAY_LOADED  56    /* overlay currently loaded */
#define SCENE_OVERLAY_ARG     60    /* the group's argument for the overlay loader */
#define SCENE_GROUP_HEAP      64    /* the group's heap base */
#define SCENE_RCNT_START      72    /* root counter samples taken at frame end */
#define SCENE_RCNT_START2     76
#define SCENE_PAD_RAW         80    /* pad state as read (input/) */
#define SCENE_PAD_INPUT      288    /* mapped game input */
#define SCENE_PAD_CONFIG     348    /* button configuration */

#define SCENE_FLAG_NO_DRAW        0x00000004u  /* skip DrawOTag this frame */
#define SCENE_FLAG_HEAP_RESET     0x00000008u  /* heap was reset by the last phase result */
#define SCENE_FLAG_HOLD_COUNT     0x02000000u  /* don't count this frame in SCENE_GAME_FRAMES (inferred) */
#define SCENE_FLAG_PAUSE_REQUEST  0x04000000u  /* becomes SCENE_FLAG_PAUSED at frame end (inferred) */
#define SCENE_FLAG_RESUME_REQUEST 0x08000000u  /* clears SCENE_FLAG_PAUSED at frame end (inferred) */
#define SCENE_FLAG_NO_PAUSE       0x10000000u  /* pausing disabled: state and requests dropped each frame (inferred) */
#define SCENE_FLAG_PAUSED         0x20000000u  /* simulation frozen (inferred) */

/* ---- phase function results ----------------------------------------------
 * A phase returns 0 to run again next frame, or a combination of: */
#define PHASE_RESULT_LOADED       0x02000000u  /* overlay loader: overlay is in place */
#define PHASE_RESULT_NEXT_PHASE   0x04000000u  /* advance to the next phase of the group */
#define PHASE_RESULT_NEXT_GROUP   0x08000000u  /* advance to the first phase of the next group */
#define PHASE_RESULT_GOTO_PHASE   0x10000000u  /* go to phase (result & 0xFF) of this group */
#define PHASE_RESULT_GOTO_GROUP   0x20000000u  /* go to group (result & 0xFF), phase 0 */
#define PHASE_RESULT_RESET_HEAP   0x40000000u  /* reset the scene heap to the group's base */
#define PHASE_RESULT_INDEX_MASK   0x000000FFu

/* ---- phase group table (G_PHASE_GROUPS) ---------------------------------- */
#define PHASE_GROUP_SIZE          16
#define PHASE_GROUP_PHASES         0   /* -> array of phase function addresses */
#define PHASE_GROUP_OVERLAY        4   /* overlay number (-1: none) */
#define PHASE_GROUP_OVERLAY_ARG    8
#define PHASE_GROUP_HEAP          12

/* ---- display buffers (G_DISPLAY_BUFFERS) ----------------------------------
 * Two buffers, one being drawn while the other is built. Each holds pointers
 * to its environments, a 3-entry ordering table and a 4 KB packet area. */
#define DISPLAY_BUFFER_SIZE     4116
#define DISPLAY_BUFFER_DRAWENV     0   /* -> DRAWENV */
#define DISPLAY_BUFFER_DISPENV     4   /* -> DISPENV */
#define DISPLAY_BUFFER_OT          8   /* u32 ot[3]; ClearOTagR order: ot[2] is the head */
#define DISPLAY_BUFFER_OT_ENTRIES  3
#define DISPLAY_BUFFER_PACKETS    20   /* 4096 bytes of primitives */

/* The scene record. */
AC3_INLINE u32 scene(void) { return mem_r32(G_SCENE); }

#endif
