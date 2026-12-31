#ifndef AC3_EMOTION_POOL_H
#define AC3_EMOTION_POOL_H
#include <stdint.h>

/* Emotion Pool. Main EE thread only. No interrupt, RPC or IOP callbacks.
 * The owner has a lease until ep_release. A reader must pin before the
 * owner releases, and unpin only after its last CPU or DMA access. */
enum { EP_POOL = 1, EP_COST = 2, EP_LEVELS = 4, EP_FORECAST = 8 };
/* Boot policy in renderer_stages. Keep the experiment bits independent. */
enum { EP_NEAR = 1, EP_PRIORITY = 2, EP_BOUNDS = 4, EP_EDGE = 8, EP_PROBE = 16, EP_POST = 32, EP_CLOUD = 64,
       EP_CLOCK = 128, EP_PAIR = 256, EP_HORIZON = 512, EP_LIFETIME = 1024, EP_TRACE = 2048, EP_GHOST = 4096 };
/* Refinements require their parent stage too. policy=0 keeps its earlier behaviour. */
enum { EP_CADENCE=1, EP_SHARED=2, EP_JOBS=4, EP_VICTIM=8, EP_SPANS=16,
       EP_MATERIAL=32, EP_REPLAY=64, EP_EQUAL=128 };
enum EpOwner { EP_WORK, EP_MIP, EP_LAND, EP_SHELF, EP_OWNERS };
enum EpPressure { EP_NORMAL, EP_ELEVATED, EP_HIGH, EP_CRITICAL };
typedef uint32_t EpHandle;
enum { EP_SLOTS = 64 };
typedef struct {
    uint32_t live[EP_OWNERS], bytes, peak, count, peak_count, pending;
    uint32_t allocations, failed, exhausted, bad, split, refused;
    uint32_t available, capacity, minimum, samples, trimmed, trim_bytes;
    uint32_t cost_asks, cost_changed, cost_reads, cost_pins, cost_forced;
    uint32_t rank_ticks, rank_peak;
    uint32_t demand[5], absent, untracked, paused, demand_peak, pictures, broad;
    uint32_t useful[3], unused[3], missed[3];
    uint32_t service_peak, service_total, changes, pressure;
    uint32_t stages, sampled, bound_hits, bound_scans, near_only, priority, post_reuse, post_busy;
    uint32_t edge_hits, edge_fills, edge_skips;
    uint32_t probe_views, probe_faces, probe_cells, probe_hidden, probe_stops, probe_peak;
    uint32_t probe_strip, probe_run, probe_face, probe_tick;
    uint32_t clouds, clouds_empty, clouds_qw, cloud_pending, cloud_replayed;
    uint32_t owner_peak[EP_OWNERS], owner_sets, largest_open;
    uint32_t loans, returns, ghost_reads, ghost_hits[4], ghost_stale;
    uint32_t pairs, both, first_only, second_only, pair_reject;
    uint32_t horizon_views, horizon_faces, horizon_writes, horizon_hidden, horizon_stops, horizon_peak;
    uint32_t fb_delta[4], fb_repeat, waits, gated, released, gate_peak, gate_slices;
    uint32_t dma_stamps, dma_peak, resume_peak;
    uint32_t policy, queued_same, presented_next, queued_late, queued_pending;
    uint32_t paired_models, paired_tiles, pair_refresh;
    uint32_t jobs, job_cells, job_peak, job_over, job_crossed;
    uint32_t job_ready, job_paced, job_palette, job_missed, job_voted, job_cancelled;
    uint32_t victim_loans, victim_frees, victim_hits, victim_saves, victim_bad, victim_fail;
    uint32_t hz_merged, hz_gaps, hz_skipped, probe_thin;
    uint32_t material_runs, material_dirty, material_slots, material_moves;
    uint32_t replay_worlds, replay_packets, replay_qw, replay_ref, replay_skips;
    uint32_t victim_limit, victim_idle, predicted_first, trimmed_qw;
    uint32_t cluster_tiles, edge_shared, detached, detached_hits, puff_runs;
    uint32_t equal_checks, equal_matches, equal_bytes;
} EpStats;
extern EpStats ep_stats;
extern unsigned ep_mode;                 /* set at boot before opening the disc */
void *ep_open(EpHandle *owner, unsigned tag, uint32_t bytes);
void *ep_take(EpHandle owner, uint32_t bytes, unsigned alignment);
void *ep_pin(EpHandle owner);
int ep_unpin(EpHandle ticket);
int ep_release(EpHandle *owner);

/* A group lives and dies as a unit. Fast path: one linear arena.
 * On a fragmented heap retry with one region per piece. */
int ep_group(EpHandle *handles, void **parts, const uint32_t *sizes, unsigned count, unsigned tag);
void ep_group_release(EpHandle *handles, unsigned count);

/* Cache policy. Sample between phases, never probe the largest free
 * block by making allocations inside the renderer. */
void ep_ghost_reset(void);
void ep_victim_flight(void);
void ep_victim_drop(unsigned tile);
void ep_victim_save(unsigned tile, uint32_t version, const void *pixels, unsigned incoming);
int ep_victim_take(unsigned tile, uint32_t version, void *pixels);
void ep_ghost_tile(unsigned tile, uint32_t version, int evicted);
void ep_sample(uint32_t available, uint32_t capacity);
uint32_t ep_shelf_limit(uint32_t maximum);
int ep_tick(uint32_t field);
uint32_t ep_heap_available(uint32_t *capacity);
void ep_service(uint32_t available, uint32_t capacity);
uint32_t disc_trim_record(void);
uint32_t texpack_trim_one(void);
#endif
