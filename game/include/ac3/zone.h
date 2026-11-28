/*
 * ac3/zone.h - per-frame timing zones for the native profiler (PROF_NATIVE=1).
 *
 *   ZONE(Z_WORLD);   at the start of a block: the block's EE cycles go to that
 *                    zone (inclusive of anything it calls). Reported every 600
 *                    fields as milliseconds per field (game/platform/ps2/pcprof.c).
 *
 * Without PROF_NATIVE a zone is nothing at all.
 */
#ifndef AC3_ZONE_H
#define AC3_ZONE_H

#include "ac3/types.h"

enum {
    Z_TICK, Z_DRAW, Z_EFFECTS, Z_SEGMENTS, Z_MODELS, Z_WORLD, Z_TERRAIN, Z_FAR, Z_SKY,
    Z_HUD, Z_MESSAGES, Z_FACE, Z_COCKPIT, Z_GPU_LIST, Z_GTE, Z_SPU, Z_PRESENT, Z_VIEW,
    Z_T_LIST, Z_T_PROJECT, Z_T_POLYS, Z_T_PATCH,
    Z_G_POLY, Z_G_STATE, Z_G_TEX, Z_G_SYNC, Z_G_FLUSH, Z_G_RECT, Z_G_EXEC, Z_G_LOOK, Z_G_EMIT, Z_G_MARK, Z_G_NATIVE, Z_G_CLUT, Z_N_PRE, Z_N_EMIT, Z_N_PAGE, Z_G_HOOK, Z_G_WALK, Z_G_VUT, Z_G_VUF, Z_COUNT
};

#if defined(_EE) && defined(AC3_PROF_NATIVE)
extern u64 g_zone_cycles[Z_COUNT];
extern u32 g_zone_calls[Z_COUNT];
typedef struct { u32 start, zone; } ZoneMark;
static inline u32 zone_now(void) { u32 c; __asm__ volatile("mfc0 %0, $9" : "=r"(c)); return c; }
static inline void zone_end(ZoneMark *m) { g_zone_cycles[m->zone] += zone_now() - m->start; g_zone_calls[m->zone]++; }
#define ZONE_CAT2(a, b) a##b
#define ZONE_CAT(a, b) ZONE_CAT2(a, b)
#define ZONE(z) ZoneMark ZONE_CAT(zone_mark_, __LINE__) __attribute__((cleanup(zone_end))) = { zone_now(), (z) }
/* PS1 packet bytes each pass leaves in guest RAM (the cursor at world + 20) */
extern u32 g_zone_packet_bytes[Z_COUNT];
extern u32 g_zone_packet_range[Z_COUNT][2];   /* this frame's packets of each pass */
#define ZONE_PACKETS(z, before, after) (g_zone_packet_bytes[z] += (after) - (before), \
    g_zone_packet_range[z][0] = (before) & 0xFFFFFF, g_zone_packet_range[z][1] = (after) & 0xFFFFFF)
#else
#define ZONE(z) do { } while (0)
#define ZONE_PACKETS(z, before, after) do { } while (0)
#endif

#endif
