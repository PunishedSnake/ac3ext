#ifndef AC3_PS2_HARDWARE_STATS_H
#define AC3_PS2_HARDWARE_STATS_H

#include <stdint.h>

/* Each measurement has one EE-thread writer. No RPC, serial or file I/O in
 * the sampling path. Reset the window after the existing field heartbeat. */
/* Millisecond buckets, last bin includes everything at or above 32 ms. */
typedef struct { uint32_t bins[33], peak, count; } FlightCost;
static inline void flight_sample(FlightCost *cost, uint32_t elapsed)
{
    const unsigned bin = elapsed / 295000u;
    ++cost->bins[bin < 32 ? bin : 32];
    ++cost->count;
    if (elapsed > cost->peak) cost->peak = elapsed;
}
/* Inclusive time on one tick picture. The gate column is the subset of
 * VIF waits entered with a pending flip, not a second time to add. */
typedef struct {
    uint32_t picture, submit, idle, terrain, vif, ring, gate, send, bytes, reads, pressure;
} FlightTrace;
struct hardware_stats {
    FlightTrace submit_trace, vif_trace;
    uint32_t vif_ring_ticks, vif_gate_ticks;
    uint32_t trail_lines[3]; /* tested, missing depth/world, legacy */
    uint32_t world_mark[3], world_peak[4];
    uint32_t mark[5], build_peak_parts[6];
    FlightCost sim, build, submit, setup, ot, vuf, vif, send, active, idle;
    uint32_t deferred_flips, overlapped_flips;
    uint32_t mats_kept, mats_found;      /* VU materials whose page and levels were known, or looked up */
    uint32_t table_calls, table_tiles;   /* (far_vu.h: the map's material tables) */
    uint32_t far_vertices, far_quads, ref_ticks, packed_saved;
    uint32_t vuf_ticks, vif_ticks, send_ticks, packet_waits;
    uint32_t arena_conflicts, arena_drains, arena_ticks, arena_max;
    uint32_t detail_setups, detail_reuse, detail_neutral;
    uint32_t remap_joins, remap_splits;
#ifdef AC3_TEST_SCRIPT
    uint32_t remap_checked, remap_bad;
#endif
    uint32_t mip_priority_wait, mip_pressure, mixed_joins, wide_joins, local_joins, material_unchanged;
    uint32_t material_sent, material_saved, far_groups, far_tiles, snapshots;
    uint32_t fb_changes, fb_same_blank;
    uint32_t paced_fields, extra_cd_ticks, regular_pairs, short_pairs, late_pairs;
    uint32_t debt_fields, vblank_waits, display_flips, flips_in_blank, fences, reused_fences, fence_ticks;
    uint32_t missed_vblanks, vsync_ticks, read_dma_ticks, read_guest, read_page, read_clut;
    uint32_t tex_uploads[3], tex_bytes;
    uint32_t packets, send_qwords, ref_qwords, reads, read_bytes, read_max;   /* (ref_qwords: read by DMA REF tags, gs_core.c) */
    uint32_t audio_polls, audio_errors, audio_gap, audio_refill;
    uint32_t audio_stale, audio_relock, audio_status, audio_dma;
    uint32_t xa_sector_dry, xa_service_dry, xa_full, xa_deficit, xa_cushion;
    uint32_t disc_misses, disc_errors, disc_max, pcm_max, card_max;
    uint32_t shelf_hits;                 /* records read from memory (disc.c, disc_shelf) */
    uint32_t prefetch_queued, prefetch_hits, prefetch_late, prefetch_errors, prefetch_max;
    uint32_t model_ee, strip_quads, palette_moves, page_hits, page_misses;
    uint32_t model_vu, native_peak, native_in, native_drawn;
    uint32_t mip_memo_hits, mip_pressure_repeats, mip_pending, mip_pinned, mip_early, mip_conv_wide;
    uint32_t mip_asks, mip_builds[3], mip_pairs, mip_pages, mip_kept_lost, mip_missing, mip_deferred;
    /* (Stage M attribution, gs_imgcache.c: why mip levels went; readbacks and
     * raw image tile reads made while building levels, by the read that made
     * them; base pages turned into mip slots) */
    uint32_t mip_free[5];             /* cold lane taken, slot dropped for a base page, image allocation, reset/other, invalidated */
    uint32_t mip_conv_pages, mip_rb_palette, mip_rb_page, mip_vt_palette, mip_vt_page, vt_reads, vt_fb_reads;   /* terrain page mip levels asked for; built: new, page or palette changed, evicted (gs_imgcache.c) */
};
extern struct hardware_stats hw_stats;
uint32_t prof_now(void);

static inline void flight_trace(struct hardware_stats *h, FlightTrace t)
{
    t.picture = h->submit.count + 1;
    if (!h->submit.count || t.submit > h->submit.peak) h->submit_trace = t;
    if (!h->vif.count || t.vif > h->vif.peak) h->vif_trace = t;
    flight_sample(&h->submit, t.submit);
    flight_sample(&h->vif, t.vif);
}

static inline void hw_max(uint32_t *peak, uint32_t value)
{
    if (value > *peak) *peak = value;
}
#endif
