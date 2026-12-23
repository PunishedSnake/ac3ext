/* The EE's 16 KB of scratchpad (0x70000000): one cycle away, not in the data
 * cache, and not in reach of a DMA channel by its address.
 *
 *   0000-03FF   the PlayStation's scratchpad (mem.h: 1F800000h)
 *   0400-24FF   the terrain walk's lists, for the walk only (far_terrain.c)
 *   2500-       every variable and constant of up to 8 bytes, then the
 *               tables marked AC3_HOT (game/platform/ps2/ac3.ld; the link
 *               stops when they do not fit)
 *
 * AC3_HOT is for a small table (some hundred bytes) that a picture reads
 * often and that nothing hands to a DMA channel, the IOP or a system call.
 * AC3_HOT_INIT is the same for one with a start value. */
#ifndef AC3_SCRATCHPAD_H
#define AC3_SCRATCHPAD_H

#define SPR_TERRAIN       0x70000400u
#define SPR_TERRAIN_BYTES 0x2100

#if defined(_EE) && !defined(AC3_DEBUG)   /* (the debug build's counters need the room) */
#define AC3_HOT      __attribute__((section(".sbss")))
#define AC3_HOT_INIT __attribute__((section(".sdata")))
#else
#define AC3_HOT
#define AC3_HOT_INIT
#endif

#endif
