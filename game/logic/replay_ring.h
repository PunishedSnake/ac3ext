/* The writer reserves 64 bytes after the wrap point for one last record.
 * Limit a reader to one lap even when the frame terminator is missing. */
#ifndef AC3_REPLAY_RING_H
#define AC3_REPLAY_RING_H
#include "logic/port.h"

typedef struct { u32 first, end, left; } ReplayRing;

static inline ReplayRing replay_ring(u32 recorder)
{
    const u32 first = mem_r32(recorder + 4), end = mem_r32(recorder + 8);
    if (!first || end <= first || ((first | end) & 3) || end - first > MEM_RAM_SIZE)
        return (ReplayRing){0};
    return (ReplayRing){first, end, (end - first) / 4};
}

static inline bool replay_next(ReplayRing *ring, u32 *at)
{
    if (!ring->left || *at < ring->first || (*at & 3)) return false;
    if (*at >= ring->end) {
        if (*at - ring->end >= 64) return false;
        *at = ring->first;
    }
    const u32 n = mem_r32(*at) & 15u;
    if (!n) return false;
    ring->left -= AC3_MIN(ring->left, n);
    return true;
}
#endif
