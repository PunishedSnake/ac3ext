/*
 * pending.h - game functions not yet ported to C.
 *
 * Each is declared here with its final C name. Until it is ported, the host
 * test build provides it by calling the upstream AC3-decomp implementation
 * (tools/reference/hybrid/bridge.cpp); the PS2 build needs every one of them
 * ported. Porting a function means moving its declaration to its module's
 * header and deleting its bridge entry: a duplicate definition fails to link.
 */
#ifndef AC3_PENDING_H
#define AC3_PENDING_H

#include "ac3/types.h"

/* Start-up: libraries, heaps, first scene. */
void flow_init(void);                          /* 80025F68 */

/* Per frame, called by the main loop. */
void kcd_pump(void);                           /* background CD streaming */
void pad_poll(void);                           /* 80026E84: read the controllers */
void input_map(u32 pad, u32 input, u32 config);/* pad state -> game input */
void sound_driver_tick(void);                  /* the game's sound sequencer */

/* Overlay loader phases (8009B6B8 / 8009B7CC). */
u32 overlay_load_begin(u32 overlay, u32 arg);
u32 overlay_load_poll(void);

/* Phase functions of the resident executable. */
u32 mission_init(void);                        /* 80032754 */
u32 loading_frame(void);                       /* 800357C0 */
u32 request_mission(void);                     /* 800358F8 */
u32 unpack_mission(void);                      /* 80035A38 */
u32 request_briefing(void);                    /* 80035F18 */
u32 unpack_briefing(void);                     /* 80035F98 */
u32 gmv_phase(u32 fn);                         /* FMV playback phases (80057CD0 ...) */
u32 flight_phase_frame(u32 fn);                /* flight phases (80033EF0 ...) */

/* Phase functions of overlays. */
u32 title_phase(u32 fn);                       /* overlay 1: title and accounts */
u32 menu_phase(u32 fn);                        /* overlay 2: Data Swallow menus */

/* Upstream's own dispatch for overlay code it implements under ports/. */
bool ports_phase(u32 fn, bool run);

/* Upstream's table of functions callable by guest address (address_table.cpp).
 * Returns false when the function is not implemented at all. */
bool upstream_call_address(u32 fn, u32 *result);

#endif
