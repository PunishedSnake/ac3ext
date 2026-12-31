/*
 * platform/ps2/main.c - the native PS2 build's entry point.
 *
 * Start-up, in order (docs/PLATFORM.md):
 *   1. IOP reset and module loading from EE memory (runtime/src/iop.c), then
 *      the USB storage stack and the game folder (runtime/src/storage.c):
 *      mass:/AC3EXT/, or host: under PCSX2.
 *   2. SIO2MAN + PADMAN from the console ROM, libpad on both ports.
 *   3. The GS (runtime GPU front end + GS backend) and the SPU2 (libsd +
 *      ac3snd: the game's voices and the CD audio stream).
 *   4. DISC1.BIN opened as the game disc; ACE3.BIN loaded into guest RAM for
 *      its data (the code in it is not run: the game is our C).
 *   5. The game's frame loop: boot, then one phase step after another.
 *
 * Timing: the game advances the logical field clock itself (VSync in
 * platform/machine.c). At the end of each field the frame is presented and
 * the loop waits for the real vertical blank (runtime/src/gs_backend.c), so
 * the game runs at the PS1's speed; when a field overruns, the next ones
 * catch up instead of slowing the game down. Each field also flushes the
 * sound register batch and deferred memory card writes.
 */
#ifdef AC3_NATIVE_PS2
#include "ac3/emotion_pool.h"
#include "platform/ps2/hardware_stats.h"
#endif

#include "heartbeat.h"
#include "core/mem.h"
#include "core/state.h"
#include "flow/boot.h"
#include "flow/frame.h"
#include "flow/phase.h"
#include "platform/machine.h"

#include <kernel.h>
#include <loadfile.h>
#include <sifrpc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void iop_init(void);
const char *storage_init(const char *override, const char *boot);
int storage_read_only(void);   /* the game files are on a disc */
FILE *storage_open_mode(const char *name, const char *mode);
void gsb_report_cache(void);
void gsb_trace_report(void);
int gsb_init(void);           /* runtime/src/gs_backend.c */
void rt_log(const char *fmt, ...);
void rt_fatal(const char *fmt, ...);

int language_start(void);              /* language.c: menu, then the disc */
const char *language_executable(void);
void ps2_pad_init(void);
void ps2_pad_poll(u32 field, struct psx_pad pads[2]);
void card_store_tick(void);
void gpu_vblank(void);   /* runtime/src/gpu.c: present the field, wait for the real vblank */
int spu2_init(void);
void log_file_start(void);
int rt_logging(void);
void music_init(void);
void spu2_flush(void);
void spu2_service_stream(void);
void spu2_report(void);

extern u8 g_ram[];                 /* guest RAM, shared with the runtime GPU */
void guest_map_init(void), guest_map_report(void);   /* (guest_map.c) */
/* The PS1 scratchpad (1 KB of fast RAM at 0x1F800000) lives in the EE's own
 * 16 KB scratchpad RAM (0x70000000, one-cycle access, never in the data
 * cache's way). Far terrain uses the next 8448 bytes for CPU lists. */
#define EE_SCRATCHPAD ((u8 *)0x70000000u)

/* Once per field: deferred memory card writes, and a heartbeat in the log
 * every ten seconds of game time (field count and the running phase). */
struct hardware_stats hw_stats;
static u32 current_phase;
/* End of a field: show it and wait for the TV's vertical blank, which paces
 * the game at the PS1's 60 fields per second. */
extern int g_mc_type;   /* card_store.c: 1 XMCMAN, 0 MCMAN */
void settings_load(void);   /* settings_store.c: AC3EXT.CFG */

static void on_vblank(u32 field)
{
    (void)field;
    gpu_vblank();
}


void pcprof_init(void);
void pcprof_dump(void);

static unsigned flight_bin(const FlightCost *cost, unsigned percent)
{
    uint32_t sum = 0;
    for (unsigned i = 0; i <= 32; ++i) {
        sum += cost->bins[i];
        if (sum * 100 >= cost->count * percent) return i;
    }
    return 32;
}

static void report_trace(const char *peak, const FlightTrace *t)
{
    if (!t->picture) return;
    rt_log("peak %s picture %u us submit %u blank %u terrain %u VIF %u ring %u drain %u flip-pending %u send %u bytes %u reads %u mip pressure %u\n",
           peak, t->picture, t->submit/295, t->idle/295, t->terrain/295, t->vif/295, t->ring/295,
           (t->vif-t->ring)/295, t->gate/295, t->send/295, t->bytes, t->reads, t->pressure);
}

static void report_flight(const char *name, const FlightCost *cost)
{
    if (cost->count)
        rt_log("flight %s n=%u p50/95/99 floor ms (32+) %u/%u/%u peak us %u\n",
               name, cost->count, flight_bin(cost, 50), flight_bin(cost, 95),
               flight_bin(cost, 99), cost->peak / 295);
}

static void on_field(void)
{
    spu2_flush();   /* the field's sound register changes, in one RPC */
#ifdef AC3_TEST_SCRIPT
    { void watchdog_feed(void); watchdog_feed(); }
#endif
    uint32_t started = prof_now();
    card_store_tick();
    hw_max(&hw_stats.card_max, prof_now() - started);
    if (g_psx.field % 600 == 0)
    {
        /* Preserve the window reset without formatting a disabled report. */
        if (!rt_logging()) {
            memset(&hw_stats,0,sizeof hw_stats);
            return;
        }
        heartbeat_begin();
        rt_log("field %u, phase %08X\n", (unsigned)g_psx.field, (unsigned)current_phase);
        rt_log("GS packets %u qwords %u readbacks %u bytes %u worst %u us; polygons in %u processed %u peak %u\n",
               hw_stats.packets, hw_stats.send_qwords, hw_stats.reads, hw_stats.read_bytes, hw_stats.read_max / 295,
               hw_stats.native_in, hw_stats.native_drawn, hw_stats.native_peak);
        {   /* (the packets' queue, the fog's palettes, what is drawn at once: since the last line) */
            extern uint32_t g_near_once_tiles, g_near_once_left, g_clip_tiles, g_clip_quads, g_world_quads, g_packet_cycles[2];
            extern u32 g_model_lit, g_model_lit_kept;
            void gsb_fogpal_stats(uint32_t out[5]);
            static uint32_t was[13];
            uint32_t now[13] = { [5] = g_near_once_tiles, g_near_once_left, g_clip_tiles, g_clip_quads, g_world_quads, g_model_lit, g_model_lit_kept, hw_stats.packet_waits };
            gsb_fogpal_stats(now);
            #define SINCE(i) ((unsigned)(now[i] - was[i]))
            rt_log("packet queue waits %u (64 KB cached %u clocks, uncached %u); fog palettes: sets %u copied %u made real %u lights %u used %u; "
                   "near tiles at once %u left %u, cut %u (%u quads); world quads %u; materials kept/found %u/%u; normals lit/kept %u/%u\n",
                   (unsigned)now[12], (unsigned)g_packet_cycles[0], (unsigned)g_packet_cycles[1], SINCE(0), SINCE(1), SINCE(2), SINCE(3), SINCE(4),
                   SINCE(5), SINCE(6), SINCE(7), SINCE(8), SINCE(9), hw_stats.mats_kept, hw_stats.mats_found, SINCE(10), SINCE(11));
            #undef SINCE
            memcpy(was, now, sizeof was);
        }
        guest_map_report();
        extern unsigned g_rpc_twice;     /* (rpc.c) */
        rt_log("answers of the IOP that came twice %u; audio polls %u errors %u worst gap/refill %u/%u us; disc misses/errors %u/%u worst disc/PCM/card %u/%u/%u us\n",
               g_rpc_twice,
               hw_stats.audio_polls, hw_stats.audio_errors, hw_stats.audio_gap / 295, hw_stats.audio_refill / 295,
               hw_stats.disc_misses, hw_stats.disc_errors, hw_stats.disc_max / 295, hw_stats.pcm_max / 295, hw_stats.card_max / 295);
        rt_log("audio recovery: stale %u relock %u status %u dma %u XA sector/service/full %u/%u/%u\n",
               hw_stats.audio_stale, hw_stats.audio_relock, hw_stats.audio_status, hw_stats.audio_dma,
               hw_stats.xa_sector_dry, hw_stats.xa_service_dry, hw_stats.xa_full);
        if (hw_stats.xa_deficit)
            rt_log("XA starvation: worst blocks %u cushion fields %u\n", hw_stats.xa_deficit, hw_stats.xa_cushion);
        rt_log("CD debt fields %u, GP1 flips %u, display changes inside the blank %u, vblank waits %u, FINISH sent/reused %u/%u, fence time %u us\n",
               hw_stats.debt_fields, hw_stats.display_flips, hw_stats.flips_in_blank, hw_stats.vblank_waits, hw_stats.fences,
               hw_stats.reused_fences, hw_stats.fence_ticks / 295);
        rt_log("missed physical vblanks %u, vblank wait %u us; reverse DMA %u us, reads guest/page/CLUT %u/%u/%u\n",
               hw_stats.missed_vblanks, hw_stats.vsync_ticks / 295, hw_stats.read_dma_ticks / 295,
               hw_stats.read_guest, hw_stats.read_page, hw_stats.read_clut);
        rt_log("GS texture uploads 4/8/16-bit %u/%u/%u bytes %u\n",
               hw_stats.tex_uploads[0], hw_stats.tex_uploads[1], hw_stats.tex_uploads[2], hw_stats.tex_bytes);
        if (hw_stats.prefetch_queued || hw_stats.prefetch_hits || hw_stats.prefetch_late || hw_stats.prefetch_errors)
            rt_log("disc prefetch queued/hit/late/errors %u/%u/%u/%u, worst %u us; records from memory %u\n",
                   hw_stats.prefetch_queued, hw_stats.prefetch_hits, hw_stats.prefetch_late,
                   hw_stats.prefetch_errors, hw_stats.prefetch_max / 295, hw_stats.shelf_hits);
        rt_log("VU terrain tiles/groups %u/%u material qwords sent/reused %u/%u REF qwords %u snapshots %u\n",
               hw_stats.far_tiles, hw_stats.far_groups, hw_stats.material_sent, hw_stats.material_saved,
               hw_stats.ref_qwords, hw_stats.snapshots);
        rt_log("VU different vertex count joins %u\n", hw_stats.mixed_joins);
        rt_log("VU wide/local joins %u/%u unchanged tables %u detail setups/reused/neutral batches %u/%u/%u\n",
               hw_stats.wide_joins, hw_stats.local_joins, hw_stats.material_unchanged,
               hw_stats.detail_setups, hw_stats.detail_reuse, hw_stats.detail_neutral);
        {
            extern u32 g_tables, g_table_materials, g_table_models, g_table_alone;   /* (far_terrain.c) */
            rt_log("VU terrain tables of the map %u for %u materials, %u models, %u models alone; calls %u for %u tiles\n", (unsigned)g_tables, (unsigned)g_table_materials,
                   (unsigned)g_table_models, (unsigned)g_table_alone, hw_stats.table_calls, hw_stats.table_tiles);
        }
        rt_log("terrain arena conflicts/drains %u/%u total/peak us %u/%u\n",
               hw_stats.arena_conflicts, hw_stats.arena_drains, hw_stats.arena_ticks / 295, hw_stats.arena_max / 295);
        rt_log("terrain mips asked %u, built new/page or palette changed/evicted %u/%u/%u, pages %u, page+palette pairs %u, kept levels given up %u, drawn without levels %u\n", hw_stats.mip_asks,
               hw_stats.mip_builds[0], hw_stats.mip_builds[1], hw_stats.mip_builds[2], hw_stats.mip_pages, hw_stats.mip_pairs, hw_stats.mip_kept_lost, hw_stats.mip_missing);
#ifdef AC3_TEST_SCRIPT
        rt_log("VU remap checked %u bad %u\n", hw_stats.remap_checked, hw_stats.remap_bad);
#endif
        rt_log("VU tail remaps joined/split %u/%u\n", hw_stats.remap_joins, hw_stats.remap_splits);
        rt_log("mip priority postponements %u\n", hw_stats.mip_priority_wait);
        rt_log("terrain chain pressure %u\n", hw_stats.mip_pressure);
        rt_log("terrain mip memo hits %u, pressure repeats %u, pending %u, early fog %u, pinned %u, wide conversions %u\n",
               hw_stats.mip_memo_hits, hw_stats.mip_pressure_repeats, hw_stats.mip_pending, hw_stats.mip_early, hw_stats.mip_pinned, hw_stats.mip_conv_wide);
#ifndef AC3_TEST_SCRIPT
        gsb_report_cache();
#endif
        rt_log("terrain mip levels freed cold lane/page LRU/image/other/stale %u/%u/%u/%u/%u, base pages made lanes %u; while building: target readbacks palette/page %u/%u, image tile reads palette/page %u/%u; image tile reads %u framebuffer tile reads %u\n",
               hw_stats.mip_free[0], hw_stats.mip_free[1], hw_stats.mip_free[2], hw_stats.mip_free[3], hw_stats.mip_free[4], hw_stats.mip_conv_pages,
               hw_stats.mip_rb_palette, hw_stats.mip_rb_page, hw_stats.mip_vt_palette, hw_stats.mip_vt_page, hw_stats.vt_reads, hw_stats.vt_fb_reads);
        rt_log("terrain mip requests deferred by frame budget %u\n", hw_stats.mip_deferred);
        {   /* (gs_mip_cells.c) */
            extern uint32_t g_mip_layers, g_mip_layer_pairs, g_mip_pairs_alone, g_terrain_pages, g_mip_layers_made, g_clip_tiles, g_clip_quads;
            rt_log("terrain mip layers of the map %u for %u page and palette pairs, %u pairs without one, pages loaded with it %u; worked out so far %u\n",
                   g_mip_layers, g_mip_layer_pairs, g_mip_pairs_alone, g_terrain_pages, g_mip_layers_made);
            rt_log("terrain about the camera cut on VU1: tiles %u quads %u (cumulative)\n", g_clip_tiles, g_clip_quads);
        }
        rt_log("paced fields %u, extra CD ticks %u, flight pairs regular/short/late %u/%u/%u\n",
               hw_stats.paced_fields, hw_stats.extra_cd_ticks, hw_stats.regular_pairs,
               hw_stats.short_pairs, hw_stats.late_pairs);
        rt_log("DISPFB writes/same blank %u/%u\n", hw_stats.fb_changes, hw_stats.fb_same_blank);
        report_flight("tick", &hw_stats.sim);
        report_flight("view+draw", &hw_stats.build);
        if (hw_stats.build.count) {
            rt_log("trail lines: tested %u fallback %u legacy %u\n",
                   hw_stats.trail_lines[0], hw_stats.trail_lines[1], hw_stats.trail_lines[2]);
            extern u32 g_tv_scans, g_tv_bad;
            rt_log("terrain texture scans cumulative %u bad %u\n", g_tv_scans, g_tv_bad);
            extern u32 g_near_hit, g_near_miss, g_near_busy, g_near_local_tiles, g_near_retry, g_near_bad, g_tiles_lost;
            rt_log("near cumulative hits %u fills %u pinned %u local materials %u model rejects %u bad %u; tiles lost %u\n",
                   g_near_hit, g_near_miss, g_near_busy, g_near_local_tiles, g_near_retry, g_near_bad, g_tiles_lost);
            extern uint32_t g_dl_items[2], g_dl_lost, g_dl_raw, g_dl_pictures, g_dl_peak, g_gr_peak, g_gr_lost;
            rt_log("draw list cumulative pictures %u items records %u tables %u lost %u raw links %u; most in one: items %u records %u, records lost %u\n",
                   g_dl_pictures, g_dl_items[0], g_dl_items[1], g_dl_lost, g_dl_raw, g_dl_peak, g_gr_peak, g_gr_lost);
            extern u32 g_dl_heads_peak, g_dl_resize, g_tick_peak, g_tick_held, g_tick_lost;
            extern u32 g_native_lost, g_local_fallback, g_model_peak, g_model_full;
            rt_log("layers: heads peak %u resizes %u tick runs peak %u held %u lost %u native lost %u local fallback %u model peak %u full lists %u\n",
                   g_dl_heads_peak, g_dl_resize, g_tick_peak, g_tick_held, g_tick_lost,
                   g_native_lost, g_local_fallback, g_model_peak, g_model_full);
            extern u32 g_layer_stops, g_layer_runs, g_layer_deferred, g_layer_copies, g_near_overflow;
            rt_log("layer order: barriers reached %u advanced runs %u deferred %u copy guards %u excess tiles %u\n",
                   g_layer_stops, g_layer_runs, g_layer_deferred, g_layer_copies, g_near_overflow);
            extern u32 g_particle_exact, g_particle_fallback;
            rt_log("layer particles: projected %u entry fallback %u\n", g_particle_exact, g_particle_fallback);
            extern u32 g_quad_high, g_stands_cut, g_cut_shared, g_cut_hits, g_cut_tests;
            rt_log("layer depth: high quads %u clipped ground models %u\n", g_quad_high, g_stands_cut);
            rt_log("layer clip: corners saved %u reuse hits %u tests %u\n", g_cut_shared, g_cut_hits, g_cut_tests);
            extern u32 g_detail_hits, g_detail_fills, g_detail_tail, g_detail_checks, g_detail_bad;
            rt_log("terrain detail cumulative hits %u fills %u tail %u checks %u bad %u\n",
                   g_detail_hits, g_detail_fills, g_detail_tail, g_detail_checks, g_detail_bad);
            extern u32 g_prewarm_models, g_pre_ticks;
            rt_log("terrain cumulative bounds models %u loading us %u\n", g_prewarm_models, g_pre_ticks/295);
            extern u32 g_tail_reused, g_tail_saved;
            rt_log("terrain cumulative tail ranges reused %u quads saved %u\n",g_tail_reused,g_tail_saved);
            extern u32 g_compact_saved;
            rt_log("terrain cumulative four-quad cells avoided %u\n", g_compact_saved);
            extern u32 g_rescue_near, g_rescue_detail, g_rescue_busy, g_land_presplit;
            rt_log("terrain rescue cumulative near/detail/busy/patch bypass %u/%u/%u/%u\n",
                   g_rescue_near, g_rescue_detail, g_rescue_busy, g_land_presplit);
            extern u32 g_near_extra, g_detail_alt, g_tail_single, g_tail_multi, g_tail_large, g_tail_quads;
            rt_log("terrain cumulative secondary near hits %u alternate single slots %u tail single/multi/large %u/%u/%u quads copied %u\n",
                   g_near_extra, g_detail_alt, g_tail_single, g_tail_multi, g_tail_large, g_tail_quads);
            extern u32 g_land_special, g_land_full, g_land_fallback;
            rt_log("land cumulative patches %u coarse fallbacks %u capacity exits %u\n",
                   g_land_special,g_land_fallback,g_land_full);
            {   /* (this window's: the topology's work and the far land's EE time) */
                extern u32 g_land_restarts, g_land_budget, g_land_culled, g_land_patch_quads, g_land_calls;
                extern uint64_t g_land_cycles;
                static u32 pr, pb, pc, pq, pn, pp, pf; static uint64_t py;
                const u32 calls = g_land_calls - pn;
                extern s32 g_land_view[6];
                extern u32 g_land_tick;
                if (calls) rt_log("land last tick %u camera %d %d %d forward Q12 %d %d %d\n", g_land_tick,
                    g_land_view[0],g_land_view[1],g_land_view[2],g_land_view[3],g_land_view[4],g_land_view[5]);
                rt_log("land patches %u quads %u back faces left out %u budget cells %u fallbacks %u passes redone %u; far land %u us a frame (%u frames)\n",
                       g_land_special - pp, g_land_patch_quads - pq, g_land_culled - pc, g_land_budget - pb, g_land_fallback - pf,
                       g_land_restarts - pr, calls ? (u32)((g_land_cycles - py) / 295 / calls) : 0, calls);
                extern u32 g_land_ring_patches[4], g_land_ring_quads[4];
                extern uint64_t g_land_patch_cycles;
                static u32 rp[4], rq[4]; static uint64_t pz;
                extern u32 g_land_lower, g_land_hidden, g_land_fold_tests, g_land_fold_partial;
                extern u32 g_land_skirt, g_land_steep;
                rt_log("land cumulative lower corners %u hidden cells %u folded tests/partial %u/%u underground vertices raised %u steep models %u\n",
                       g_land_lower, g_land_hidden, g_land_fold_tests, g_land_fold_partial, g_land_skirt, g_land_steep);
                extern u32 g_land_bake_ticks, g_land_bake_peak, g_land_warmed;
                rt_log("land cumulative bake ticks %u peak bake us %u, other models summed up after %u\n", g_land_bake_ticks, g_land_bake_peak / 295, g_land_warmed);
                extern u32 g_land_window_ticks, g_land_limit_cuts, g_land_limited, g_land_outside, g_land_unseen, g_land_nodata;
                rt_log("land banks: view baked in ticks %u; cumulative limit cuts %u cells past it %u tiles out of view %u unseen faces %u cells without faces %u\n",
                       g_land_window_ticks, g_land_limit_cuts, g_land_limited, g_land_outside, g_land_unseen, g_land_nodata);
                extern u32 g_patch_polys;
                { extern u32 g_smooth_pictures, g_smooth_cuts, g_smooth_held;
                  extern uint32_t g_between_late, g_between_paused;
                  if (g_smooth_pictures) rt_log("pictures between cumulative %u, cuts %u, none for want of time %u (late %u, paused %u)\n",
                                                g_smooth_pictures, g_smooth_cuts, g_smooth_held, (unsigned)g_between_late, (unsigned)g_between_paused); }
                { extern uint32_t g_samples_pictures, g_samples_spoiled[4], g_samples_late, g_samples_held;
                  if (g_samples_pictures) rt_log("edge smoothing cumulative pictures %u, once only for a texture %u, a palette %u, the image %u, size %u, time %u (late %u)\n",
                                                 (unsigned)g_samples_pictures, (unsigned)g_samples_spoiled[0], (unsigned)g_samples_spoiled[1],
                                                 (unsigned)g_samples_spoiled[2], (unsigned)g_samples_spoiled[3], (unsigned)g_samples_held, (unsigned)g_samples_late); }
                rt_log("near objects cut up cumulative polygons %u\n", g_patch_polys);
                extern u32 g_land_bake_full, g_land_faces_baked;
                rt_log("land cliff faces baked %u of 4096, bake full or no memory %u\n", g_land_faces_baked, g_land_bake_full);
                rt_log("land patches by ring 0/1/2/3 %u/%u/%u/%u quads %u/%u/%u/%u; patching %u us a frame\n",
                       g_land_ring_patches[0] - rp[0], g_land_ring_patches[1] - rp[1], g_land_ring_patches[2] - rp[2], g_land_ring_patches[3] - rp[3],
                       g_land_ring_quads[0] - rq[0], g_land_ring_quads[1] - rq[1], g_land_ring_quads[2] - rq[2], g_land_ring_quads[3] - rq[3],
                       calls ? (u32)((g_land_patch_cycles - pz) / 295 / calls) : 0);
                for (int k = 0; k < 4; ++k) { rp[k] = g_land_ring_patches[k]; rq[k] = g_land_ring_quads[k]; }
                pz = g_land_patch_cycles;
                pr = g_land_restarts; pb = g_land_budget; pc = g_land_culled; pq = g_land_patch_quads; pn = g_land_calls;
                pp = g_land_special; pf = g_land_fallback; py = g_land_cycles;
            }
            extern u32 g_land_repairs, g_land_resets, g_land_edits, g_land_repair_peak;
            rt_log("land cumulative repairs %u tiles %u resets %u peak repair us %u\n",
                   g_land_repairs, g_land_edits, g_land_resets, g_land_repair_peak / 295);
            const uint32_t *p = hw_stats.build_peak_parts;
            const uint32_t *wp = hw_stats.world_peak;
            rt_log("world at build peak us setup+near %u far %u secondary+palette %u sky %u\n",
                   wp[0]/295, wp[1]/295, wp[2]/295, wp[3]/295);
            rt_log("build peak us view %u effects+setup %u models %u world %u HUD %u close %u\n",
                   p[0]/295, p[1]/295, p[2]/295, p[3]/295, p[4]/295, p[5]/295);
        }
        rt_log("terrain input vertices/quads %u/%u packed qwords saved %u REF writeback ticks %u\n",
               hw_stats.far_vertices, hw_stats.far_quads, hw_stats.packed_saved, hw_stats.ref_ticks);
        rt_log("native VU1/EE polygons %u/%u strip quads %u payload words saved %u palette moves %u page memo hit/miss %u/%u\n",
               hw_stats.model_vu, hw_stats.model_ee, hw_stats.strip_quads, hw_stats.strip_quads*10,
               hw_stats.palette_moves, hw_stats.page_hits, hw_stats.page_misses);
        extern u32 g_model_lit, g_model_lit_kept;
        rt_log("model normals cumulative lit %u found lit %u\n", g_model_lit, g_model_lit_kept);
        extern uint32_t g_outside[2], g_image_calls[4], g_transfer_lost;
        rt_log("render cumulative outside filled/lost %u/%u image load/store/move/clear/lost %u/%u/%u/%u/%u\n",
               g_outside[0], g_outside[1], g_image_calls[0], g_image_calls[1], g_image_calls[2], g_image_calls[3], g_transfer_lost);
        if (ep_mode & EP_POOL) {
            rt_log("emotion pool: heap %u/%u low %u pressure %u changes %u samples %u total/peak us %u/%u\n",
                   ep_stats.available, ep_stats.capacity, ep_stats.minimum, ep_stats.pressure,
                   ep_stats.changes, ep_stats.samples, ep_stats.service_total/295, ep_stats.service_peak/295);
            rt_log("emotion pool: live work/mip/land/disc %u/%u/%u/%u peak %u regions %u/%u opens %u pending %u split %u failed %u full %u refused %u trims %u bytes %u bad %u\n",
                   ep_stats.live[EP_WORK], ep_stats.live[EP_MIP], ep_stats.live[EP_LAND], ep_stats.live[EP_SHELF],
                   ep_stats.peak, ep_stats.count, ep_stats.peak_count, ep_stats.allocations, ep_stats.pending,
                   ep_stats.split, ep_stats.failed, ep_stats.exhausted, ep_stats.refused,
                   ep_stats.trimmed, ep_stats.trim_bytes, ep_stats.bad);
        }
        if (ep_stats.stages || (ep_mode & (EP_LEVELS | EP_FORECAST)))
            rt_log("render stages: sampled %u bounds hits/scans %u/%u near %u priority %u post reuse/busy %u/%u\n",
                   ep_stats.sampled, ep_stats.bound_hits, ep_stats.bound_scans, ep_stats.near_only,
                   ep_stats.priority, ep_stats.post_reuse, ep_stats.post_busy);
        if (ep_stats.stages & EP_TRACE) gsb_trace_report();
        if (ep_stats.stages & EP_CLOCK) {
            rt_log("emotion clock: waits %u gated %u release %u fit150 %u DMA stamps %u peak us gate/dma/resume %u/%u/%u\n",
                   ep_stats.waits, ep_stats.gated, ep_stats.released, ep_stats.gate_slices, ep_stats.dma_stamps,
                   ep_stats.gate_peak/295, ep_stats.dma_peak/295, ep_stats.resume_peak/295);
            rt_log("flip queue: same %u next %u late %u pending %u jobs %u cells %u peak us %u overruns %u crossed %u\n",
                   ep_stats.queued_same, ep_stats.presented_next, ep_stats.queued_late, ep_stats.queued_pending,
                   ep_stats.jobs, ep_stats.job_cells, ep_stats.job_peak/295, ep_stats.job_over, ep_stats.job_crossed);
            rt_log("mip work: ready %u paced %u palette stops %u no window %u voted %u cancelled %u\n",
                   ep_stats.job_ready, ep_stats.job_paced, ep_stats.job_palette, ep_stats.job_missed,
                   ep_stats.job_voted, ep_stats.job_cancelled);
            rt_log("display cadence: gap 0/1/2/3+ %u/%u/%u/%u same-blank identical %u\n",
                   ep_stats.fb_delta[0], ep_stats.fb_delta[1], ep_stats.fb_delta[2], ep_stats.fb_delta[3], ep_stats.fb_repeat);
        }
        if (ep_stats.stages & EP_PAIR)
            rt_log("terrain pair: pairs %u both %u interpolated/current only %u/%u rejected %u\n",
                   ep_stats.pairs, ep_stats.both, ep_stats.first_only, ep_stats.second_only, ep_stats.pair_reject);
        if (ep_stats.stages & EP_PAIR)
            rt_log("terrain sharing: models %u tiles %u fresh %u\n",
                   ep_stats.paired_models, ep_stats.paired_tiles, ep_stats.pair_refresh);
        if (ep_stats.stages & EP_HORIZON)
            rt_log("horizon: views %u faces %u writes %u candidates %u stops %u peak us %u\n",
                   ep_stats.horizon_views, ep_stats.horizon_faces, ep_stats.horizon_writes, ep_stats.horizon_hidden,
                   ep_stats.horizon_stops, ep_stats.horizon_peak/295);
        if (ep_stats.stages & EP_LIFETIME)
            rt_log("pool census: peaks work/mip/land/disc %u/%u/%u/%u sets %u largest open %u\n",
                   ep_stats.owner_peak[0], ep_stats.owner_peak[1], ep_stats.owner_peak[2], ep_stats.owner_peak[3],
                   ep_stats.owner_sets, ep_stats.largest_open);
        if (ep_stats.stages & EP_GHOST)
            rt_log("tile shadow: loans %u returns %u reads %u hits16/32/64/88 %u/%u/%u/%u stale %u\n",
                   ep_stats.loans, ep_stats.returns, ep_stats.ghost_reads, ep_stats.ghost_hits[0], ep_stats.ghost_hits[1],
                   ep_stats.ghost_hits[2], ep_stats.ghost_hits[3], ep_stats.ghost_stale);
        if (ep_stats.stages & EP_GHOST)
            rt_log("tile victims: loans %u frees %u saves %u hits %u bad %u denied %u\n",
                   ep_stats.victim_loans, ep_stats.victim_frees, ep_stats.victim_saves, ep_stats.victim_hits,
                   ep_stats.victim_bad, ep_stats.victim_fail);
        if (ep_stats.policy & EP_SPANS)
            rt_log("terrain spans: merged %u gaps %u skipped %u thin writes %u\n",
                   ep_stats.hz_merged, ep_stats.hz_gaps, ep_stats.hz_skipped, ep_stats.probe_thin);
        if (ep_stats.policy & EP_MATERIAL)
            rt_log("material slots: moves %u runs %u dirty %u live %u\n",
                   ep_stats.material_moves, ep_stats.material_runs, ep_stats.material_dirty, ep_stats.material_slots);
        if (ep_stats.policy & EP_REPLAY)
            rt_log("world replay: worlds %u skipped %u packets %u qw %u with REF %u\n",
                   ep_stats.replay_worlds, ep_stats.replay_skips, ep_stats.replay_packets, ep_stats.replay_qw, ep_stats.replay_ref);
        if (ep_stats.stages)
            rt_log("stage work: forecast %u trim qw %u clusters %u edges %u intervals %u hits %u puffs %u loan %u idle %u\n",
                   ep_stats.predicted_first, ep_stats.trimmed_qw, ep_stats.cluster_tiles, ep_stats.edge_shared,
                   ep_stats.detached, ep_stats.detached_hits, ep_stats.puff_runs, ep_stats.victim_limit, ep_stats.victim_idle);
        if (ep_stats.policy & EP_EQUAL)
            rt_log("mip equality: checks %u matches %u bytes %u\n",
                   ep_stats.equal_checks, ep_stats.equal_matches, ep_stats.equal_bytes);
        if (ep_stats.stages & EP_CLOUD)
            rt_log("cloud samples: puffs %u empty %u saved qwords %u replayed puffs %u\n",
                   ep_stats.clouds, ep_stats.clouds_empty, ep_stats.clouds_qw, ep_stats.cloud_replayed);
        if (ep_stats.stages & EP_PROBE)
            rt_log("land probe: views %u faces %u writes %u candidates %u stops %u peak us %u last tick/strip/run/quad %u/%u/%u/%u\n",
                   ep_stats.probe_views, ep_stats.probe_faces, ep_stats.probe_cells, ep_stats.probe_hidden,
                   ep_stats.probe_stops, ep_stats.probe_peak/295, ep_stats.probe_tick, ep_stats.probe_strip,
                   ep_stats.probe_run, ep_stats.probe_face);
        if (ep_stats.stages & EP_EDGE)
            rt_log("terrain edge: hits %u fills %u skips %u\n", ep_stats.edge_hits, ep_stats.edge_fills, ep_stats.edge_skips);
        if (ep_mode & EP_COST)
            rt_log("emotion cache: asks %u changed %u readbacks %u pinned spans %u forced %u peak us %u\n",
                   ep_stats.cost_asks, ep_stats.cost_changed, ep_stats.cost_reads,
                   ep_stats.cost_pins, ep_stats.cost_forced, ep_stats.rank_peak/295);
        if (ep_mode & (EP_LEVELS | EP_FORECAST))
            rt_log("emotion terrain: pictures %u paused %u untracked %u peak us %u\n",
                   ep_stats.pictures, ep_stats.paused, ep_stats.untracked, ep_stats.demand_peak/295);
        if (ep_mode & EP_LEVELS)
            rt_log("emotion levels: near/moderate/distant/horizon/mixed %u/%u/%u/%u/%u base-only %u broad batches %u\n",
                   ep_stats.demand[0], ep_stats.demand[1], ep_stats.demand[2], ep_stats.demand[3],
                   ep_stats.demand[4], ep_stats.absent, ep_stats.broad);
        if (ep_mode & EP_FORECAST)
            for (int i = 0; i < 3; ++i)
                rt_log("emotion forecast: lead %d useful %u unused %u missed %u\n", i == 2 ? 15 : 3*(i+1),
                       ep_stats.useful[i], ep_stats.unused[i], ep_stats.missed[i]);
        report_trace("submit", &hw_stats.submit_trace);
        report_trace("VIF", &hw_stats.vif_trace);
        report_flight("submit", &hw_stats.submit);
        report_flight("active submit", &hw_stats.active);
        report_flight("submit blank wait", &hw_stats.idle);
        rt_log("flight deferred flips %u completed without waiting %u\n", hw_stats.deferred_flips, hw_stats.overlapped_flips);
        report_flight("setup", &hw_stats.setup);
        report_flight("OT", &hw_stats.ot);
        report_flight("submit terrain incl DMA", &hw_stats.vuf);
        report_flight("submit VIF1 wait", &hw_stats.vif);
        report_flight("submit writeback+send", &hw_stats.send);
        /* Cumulative maxima and totals, independent of the window above. */
        extern u32 g_near_quad_peak, g_detail_quad_peak, g_quad_peak, g_quad_spills;
        extern uint32_t g_ref_full_flushes, g_ref_range_syncs, g_ref_fragmented, g_ref_large;
        extern uint32_t g_pack_bytes, g_pack_sequential, g_pack_opens;
        rt_log("pack opens/sequential/bytes %u/%u/%u\n", g_pack_opens, g_pack_sequential, g_pack_bytes);
        extern uint32_t g_pack_reads, g_pack_seeks, g_pack_slowest_ticks, g_pack_slowest_record;
        rt_log("terrain peak near/detail/total %u/%u/%u spills %u; REF full/range/fragmented/large %u/%u/%u/%u\n",
               g_near_quad_peak, g_detail_quad_peak, g_quad_peak, g_quad_spills,
               g_ref_full_flushes, g_ref_range_syncs, g_ref_fragmented, g_ref_large);
        rt_log("pack reads/seeks %u/%u slowest record %u ticks %u\n",
               g_pack_reads, g_pack_seeks, g_pack_slowest_record, g_pack_slowest_ticks);
        memset(&hw_stats, 0, sizeof hw_stats);
        heartbeat_end();
        pcprof_dump();
#ifdef AC3_TEST_SCRIPT
        spu2_report();
#endif
    } else {
        heartbeat_tick();
    }
}

/* Reads the executable (ACE3.BIN, or the chosen translation's) into guest RAM. */
static int load_executable(void)
{
    FILE *f = storage_open_mode(language_executable(), "rb");
    if (!f)
        return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    u8 *exe = size > 0 ? malloc((size_t)size) : NULL;
    int ok = exe && fread(exe, 1, (size_t)size, f) == (size_t)size && boot_load_executable(exe, (u32)size);
    free(exe);
    fclose(f);
    return ok;
}

int main(int argc, char **argv)
{
    memset(g_ram, 0, MEM_RAM_SIZE);
    guest_map_init();
    rt_log("AC3ext native\n");
    iop_init();
    const char *base = storage_init(argc > 1 ? argv[1] : NULL, argc > 0 ? argv[0] : NULL);
    if (!base)
        rt_fatal("game files not found (need ACE3.BIN and DISC1.BIN on the disc, in mass:/AC3EXT/ or host:)\n");
    log_file_start();   /* AC3LOG.TXT beside the game files (not on a disc) */
    rt_log("game files: %s\n", base);

    if (SifLoadModule("rom0:SIO2MAN", 0, NULL) < 0)
        rt_log("could not load SIO2MAN: no pads, no memory cards\n");
    /* XMCMAN/XMCSERV (newer BIOSes) can rename, which makes saving safe
     * against power cuts; MCMAN/MCSERV are the fallback */
    if (SifLoadModule("rom0:XMCMAN", 0, NULL) >= 0 && SifLoadModule("rom0:XMCSERV", 0, NULL) >= 0)
        g_mc_type = 1;
    else if (SifLoadModule("rom0:MCMAN", 0, NULL) < 0 || SifLoadModule("rom0:MCSERV", 0, NULL) < 0)
        rt_log("memcard: could not load MCMAN/MCSERV; saves will not be kept\n");
    if (SifLoadModule("rom0:PADMAN", 0, NULL) < 0)
        rt_log("pad: could not load PADMAN\n");
    else
        ps2_pad_init();
#ifdef AC3_TEST_SCRIPT
    { int memory_selftest(void), guest_map_selftest(void); memory_selftest(); g_mem_ram = g_ram; g_mem_scratch = EE_SCRATCHPAD; guest_map_selftest(); }
#endif
    settings_load();    /* Re-Sublimation settings (also in the game's OPTIONS) */
    gsb_init();
    if (!language_start())   /* language menu (if several are installed); opens the disc */
        rt_fatal("could not open DISC1.BIN or the language's LANG/*.DLT (run tools/resub_build.py)\n");
    spu2_init();   /* all sound: libsd + ac3snd, voices and CD stream on SPU2 */

    g_mem_ram = g_ram;
    g_mem_scratch = EE_SCRATCHPAD;
    memset(g_mem_scratch, 0, MEM_SCRATCH_SIZE);
    psx_machine_init();
    g_psx.poll_input = ps2_pad_poll;
    g_psx.on_vblank = on_vblank;
    g_psx.on_field = on_field;

    if (!load_executable())
        rt_fatal("could not load %s\n", language_executable());
    music_init();   /* remastered music, if MUSIC/ was prepared */
    pcprof_init();

#ifdef AC3_TEST_SCRIPT
    { void watchdog_start(void); watchdog_start(); }
#endif
    u32 phase = boot_game();
    for (;;) {
        current_phase = phase;
        if (!phase_run(phase))
            rt_fatal("phase %08X is not implemented\n", phase);
        phase = main_loop_step(g_ac3.phase_result);
        if (ep_tick(g_psx.field)) {
            const uint32_t t0 = prof_now();
            uint32_t capacity;
            const uint32_t available = ep_heap_available(&capacity);
            ep_service(available, capacity);
            const uint32_t elapsed = prof_now() - t0;
            ep_stats.service_total += elapsed;
            if (elapsed > ep_stats.service_peak) ep_stats.service_peak = elapsed;
        }
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
        void memory_watch(u32 phase, s32 mission);
        const u32 scene = mem_r32(0x800BCE60u);                         /* (G_SCENE; + 908 the mission) */
        memory_watch(phase, scene ? mem_r16s(scene + 908) : -1);
#endif
    }
    return 0;
}
