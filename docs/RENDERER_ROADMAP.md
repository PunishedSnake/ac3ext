# Renderer roadmap, stages S through AJ

**31 December 2026.** [PR #12](https://github.com/PunishedSnake/ac3ext/pull/12)
uses Hybrid, pool 15, stages 8191 and policy 255 by default. The runtime
checkpoint is `6a82df9`. Use `eb4b73d` as its code comparison. No matching
before/after flight is available. The [stage ledger](#stage-ledger)
supersedes older status notes. Keep the lower-priority experiments.

Start with the [handoff](HANDOFF.md#next-flight-tests), [available switches](EMOTION_POOL.md#boot-settings)
and [renderer contract](RENDER_CONTRACT.md). Check saved overrides before comparing.

The goal is sustained **30 FPS at 4× view distance on a retail PS2**,
including low city passes and canyon turns. Preserve the simulation clock,
flight behaviour, visibility of gameplay objects and the player's chosen
effects. At 30 FPS a picture has about 33.3 ms. Measure the critical path
and missed display intervals. EE submission, DMA, VU1 and GS work overlap.

## Five phase plan

All five phases have an initial implementation or measurement tool.
The target still needs retail validation. Begin with the
[account creation issue](TRANSLATED_LOGIC_AUDIT.md#new-game-card-formatting)
and [boot checks](HANDOFF.md#start-here-31-december-2026).

1. **Consistency and correctness.** Record the ELF hash, emulator version,
   backend, resolution, settings and route. Reproduce the same cold city
   entry (mission 8), canyon river pass (6) and restart with aircraft 26.
   Keep the backend fixed during each timed run. Compare new and previous
   manual ELFs. Separate map entry from complete 600-field flight windows.
   Count pending versus quota and pressure, holds versus cuts, late flips,
   XA sector/service starvation and the new worst deficit. Check menu,
   hangar and flight transitions in PCSX2 software and hardware at native
   and upscaled resolutions. Check canyon water, seams, cliff reflections,
   cloud edges, lights, HUD and cockpit. Recheck Modern on both physical
   pad ports before changing its attack limit again.
2. **EE scheduling and submission.** Run the [paired flight protocol](HANDOFF.md#next-flight-tests)
   with 255 and 251. Compare U ranking and AA jobs together, then compare
   AE sharing with 253, AD with 223 and AG with 191 against 255. Those comparisons
   have shared dependencies in the [policy table](EMOTION_POOL.md#renderer-policy).
   For example, 223 disables AD alignment and trimming, including trimming
   in captured worlds. 191 disables replay measurement as well as trimming
   during capture. Use independent packet captures for that comparison.
   Require no new deadline crossings, duplicate work or late reservations.
   Compare p95/p99 active submit, VIF wait, total packet cost, skipped
   intermediates and worst audio gap. Verify image equality before
   expanding the jobs or compressing additional replay state.
3. **Geometry and terrain.** Verify paired and unpaired selection across
   split maps, revisions, replay undo, repairs and both map borders.
   Compare V/W with original scalar results before adding projected-error
   refinement. Run X/AF with and without policy bit 16 (255 and 239).
   Collect candidate IDs and compare against a full-depth reference.
   Keep drawing all candidates until there are zero false rejections and a
   measured net gain. Inspect turns, crest crossings, tunnels, water and fog.
4. **Memory architecture.** Compare 255 and 247 for real AB loans versus
   shadow tags. Exercise repeated mission, hangar, FMV, pack and split-view
   transitions, including low-memory cases. Record AI owner sets, peaks,
   pending releases, failed loans and actual heap recovery. Replay T/AC
   traces, then evaluate AH equality and Y layout changes. Require no
   stale reads, leaks, bad handles or lost mandatory base pages. Never
   reclaim a live DMA, display or replay resource.
5. **Retail qualification and graphics budget.** Use the regular console
   ELF first on a retail PS2. Capture output cadence externally. Compare
   a separate `make -f Makefile.native CONSOLE=1 RETAIL_LOG=1` build on
   writable media to attribute stalls, then repeat without logging.
   The instrumented retail variant is opt-in and was not in the checked
   artifacts. Include cold boot, save/reload, busy low city, canyon,
   combat effects, menus, movie return and extended play. Report missed
   fields, 30 Hz simulation stability, worst-case frame times, memory
   low-water mark and image differences at 4× distance. Only spend
   repeatable headroom on new visual work. Start with one Z pass and
   include its resolve, blending and synchronization costs.

## Stage ledger

This table describes `6a82df9`. Detailed design sections below include
unimplemented proposals. Use [the counters](EMOTION_POOL.md#reading-stage-work)
and [the contract](RENDER_CONTRACT.md) when comparing builds.

| Stage | What runs now | Next decision or test |
|---|---|---|
| T | The first cold pump can see the visible batch's shared layer requests. Near-only proofs remain. AC records estimated layer unions. | Compare pending first draws and split demand. Runtime still binds full chains. Validate filtering and adjacency before partial allocation. |
| U | Pending draws rank first after any active job. Current requests, previous requests and six-picture history break ties in that order. | Measure first-publication time and prediction waste across cuts, restarts and map changes. No speculative I/O. |
| V | Bounds plus lazy eight-column occupancy masks skip provably empty terrain groups under AE sharing. | Check selected coordinates on edits, reflections and wraps. Actual opaque vertex clusters, cones and VU fit tests remain open. |
| W | Four stable child classifications can supply a larger cell. Incomplete groups scan tiles. | Measure reuse on the river route. Add projected-error and ring retention trials without changing patch order or opening seams. |
| X | The 6 KiB diagnostic grid alternates full view and a central 2× crop with spans enabled. | Separate sampled areas and validate candidate depth against the reference. No draw removal. |
| Y | Post scratch selection checks alignment, stage capacity and buffer boundaries before using the installed layout. | Verify post reuse through layout switches and compare peak GS block lifetimes and fences before expanding aliases. |
| Z | Consecutive cloud puffs can reuse identical RGBAQ in the same open packet and tag. | Compare colors, Q and depth at splits and at 2×/4× replay. Sky reuse and low-resolution smoke remain proposals. |
| AA | Pending swap is reserved. CPU-only mip work uses existing waits and reserves the observed peak slice time with a 30 µs minimum. | Measure completed cells, missed windows and peak overshoot. Keep one-use jobs, no extra delay and no re-entry into GS work. |
| AB | The pixel loan holds 8, 16 or 32 tiles according to available memory at the time of demand. It can return after four quiet service samples. | Measure saved readbacks against copy cost and reserve pressure. Check version mismatch, zero bad restores and allocation refusal. |
| AC | Optional per-key level masks and `--slots` support a cold, pinned per-picture comparison. | Add initial owners, actual pin lifetimes, mixed-size placement, retirement and transfer costs. Verify replay against live outcomes. |
| AD | Sparse delta packing trims equal qwords at outer edges of dirty runs. Constants and UNPACK count are preserved. | Compare packet qwords against EE comparison cost. Test table order, fades, short tables and changes of VU program. |
| AE | Both poses may share static row occupancy and compatible model extents. Each still runs its own selection. | Verify pair fallback on camera cuts, generation changes and split views. Evaluate shared candidate generation only after matching both lists. |
| AF | Alongside the connected horizon, one disconnected interval per column records extra potential coverage. | Capture false positives and coverage per microsecond. Never connect gaps or use diagnostic hits to cull. |
| AG | Replayable worlds may use the AD trim under the Z/replay gates. The original captured chain still replays. | Validate packet state and output per pass. A separate compressed chain needs a dependency trace and REF lifetime proof. |
| AH | Same-page complete-chain equality is counted. | Measure actual equal bytes over versions and independent palettes before considering shared storage. |
| AI | Owner census, pressure and leases govern the AB trial. | Trace acquire, final consumer, release and transition overlap before borrowing across other owners. |
| AJ | Host profiles rank observed keys. | Train and test on separate routes with matching map, pack and build identities. Keep hints advisory and reject mismatches. |

### What the trials did on two routes, 1 January 2027

`--scene city --mission-id 8` and `--scene gorge --mission-id 6`, aircraft 26, scripted build, PCSX2,
[all pictures the same](HANDOFF.md#start-here-1-january-2027-claude-opus-56) with everything off. Totals of the last
report, in flight at field 6600. A zero is a zero on these routes only.

| Stage | City | Canyon |
|---|---|---|
| V, AE: empty groups | 0 tiles skipped, the map has no empty group in reach | 361,748 tiles skipped |
| W: shared edge cells | not asked, no map edge near | not asked |
| X: near land | 873 views, **all ended by the time limit**, 207 us at most, 61 writes, 0 candidates | not run |
| AF: horizon | 1,049 views, 1,135 faces, 0 candidates, 213 us at most | not run |
| Z: puffs | 202,986 quadwords saved on 101,613 puffs | no clouds |
| AD, AG: trimmed tables | 153,517 quadwords | 47,757 |
| AB: borrowed tiles | 6 loans, 6 returns, 76 saves, 7 hits, 0 bad | 6, 6, 52, 0 hits, 0 bad |
| U: first builds | 12 layers ready, 8 votes, 0 pending in flight | 6, 3, 0 |
| AA: timed jobs | skipped by scripted builds | the same |

**X and AF only measure**, and cost up to 0.4 ms of each view over the city, in every build, the silent
console build too, where nobody can read the result. That is about 1 % of a picture at 30 FPS. They stay
on because the owner wants the trials kept. A console build without them would lose nothing.

### Comparison baseline

The 123127 capture predates this pass and has no embedded commit ID.
At the first boot's last report the clock had completed five jobs and
117 cells, with no crossing or overrun. Both X and AF reported zero
writes and zero candidates. AB recorded 125 saves and 28 hits with zero
bad restores. U at lead six recorded 48,103 useful, 439 unused and 446
missed predictions. These observations motivated the trials. They do
not establish improvements in this build. See the [handoff](HANDOFF.md)
for warmup, audio and cadence totals. The second boot ends mid-report.

## Flight timing and logging

### Combined flight on d23fb7c

The 231835 manual log confirms policy 255, stages 8191, Hybrid, pool 15,
aircraft 26 and missions 8 and 6. Exclude city timing from comparisons
because the renderer changed temporarily. The last of 27 reports ends
at field 16200. Counters below exclude the unreported tail.

* 6,760 queued reservations landed in the next field. No late or pending
  reservations. The 16 gap-zero writes across the boot all occurred in
  mixed or nonflight windows. The nine 300-pair canyon windows had
  5,395 writes, no gap-zero writes, five two-field gaps, four camera cuts,
  one held picture and zero missed blanks. The counters do not identify
  the individual pictures.
* Across all windows, 448,718 mip requests included 717 pending uses
  (662 at city entry, 35 at canyon entry and 20 in a later mixed
  window), one budget deferral and no chain pressure. Of 11,774 gated
  waits, 11,658 lasted at least 150 µs. No background job ran. Wait
  length alone does not establish that a layer was ready at that time.
* The new nine-layer synthetic burst had 156 pending requests under
  circular priority and 76 with weighted priority, also 76 with simulated
  pacing slices. All 96,768 generated bytes matched. Verify on a fresh
  flight before attributing any real speedup.
* Heap low was 5,799,416 bytes. Two victim loans were returned, with 27
  restores from 124 saves. The manual build did not verify pixel data.
  W recorded 25,997 hits. X and AF again had no writes. No geometry
  culling is enabled. Keep the probes for other maps.
* Twelve generic audio errors appeared in six partial or nonflight windows.
  Two XA restarts and zero dropped sectors were reported. The previous
  counters cannot attribute a cause. See [audio recovery](PLATFORM.md#xa-voices-and-the-picture).

### Combined flight on a5df443

December 30, 193033 manual PCSX2 log on a5df443, stages 8191, pool 15,
Hybrid, aircraft 26, shafts on and bloom and motion blur off. Compare
only matching steady windows with 190620 (stages 127).

| Route and field boundaries | Writes | Gap 0 | Identical on gap 0 | Gap 2 |
|---|---:|---:|---:|---:|
| City 8, 3600 to 5400 | 2399 | 47 | 0 | 47 |
| Canyon 6, 8400 to 10200 | 2400 | 214 | 0 | 214 |

The four matched windows per route had no missed blank from lag and
one held picture combined. Across all ten full flight windows there was
one miss, two holds and one budget deferral in 222,477 mip requests.
The minimum reported free heap was 6,072,456 bytes. Peak heartbeat size
was 9,124 bytes with no recorded drops. Verify logging headroom again.

Of 2,918 gated waits, 2,866 met the 150 µs sampling criterion. This does
not guarantee that a job is ready. Across 3,760 paired views the selected
tile intersection was 98.97% of the union. Shadow capacities of 16, 32,
64 and 88 tiles predicted 123, 180, 189 and 189 hits in 419 eligible
reads, mainly outside flight. Try 32 first. X and AF produced no depth
writes over 74,958 and 21,044 faces respectively. W had no hits. Retain
them and measure coverage on other routes. The 14 AC samples contain
542 requests, insufficient to reconstruct unsampled frames.

December 30, same aircraft (26), Hybrid, pool 15, stage mask 127,
light shafts on, bloom and motion blur off. In the 182538 log use **only
the second boot**. The first repeats the 145755 mask 15 capture. The
183621 run used the reduced diagnostic, with eight report lines instead
of 86. Neither file identifies the executable by hash. These are manual
flights with different inputs, not synchronized picture comparisons.

Select every complete 600-field window with 300 regular flight pairs.
Exclude loads, transitions and partial windows. Holds are differences
of the cumulative missing intermediate picture count. The audio column
is the longest interval between polls, not time spent handling audio.

| Log | Mission | Ending fields, step 600 | Physical blanks missed | New holds | Max audio gap | Same-blank writes / writes |
|---|---|---|---:|---:|---:|---:|
| 182538 | 8 | 6600–9000 | 25 | 26 | 100.711 ms | 108 / 2974 |
| 183621 | 8 | 3600–5400 | 1 | 1 | 27.703 ms | 93 / 2399 |
| 182538 | 6 | 12000–14400 | 25 | 20 | 100.626 ms | 295 / 2980 |
| 183621 | 6 | 8400–9000 | 0 | 0 | 21.784 ms | 118 / 1200 |
| 190620 | 8 | 3600–5400 | 1 | 2 | 27.767 ms | 97 / 2398 |
| 190620 | 6 | 8400–10200 | 0 | 0 | 21.788 ms | 217 / 2398 |

The 190620 log starts at field 1800. Its association with the paced
6dbb751 build and mask 127 comes from the test sequence, without a boot
header. All 14 checkable report sizes matched the following heartbeat.
Zero drops, peak snapshot 1945 µs, worst send 1594 µs. Across eight full
flight windows there was one budget deferral in 151728 requests including
memo hits, zero pressure and no steady audio errors. Keep the 662 and 35
warm-up pending requests separate. Minimum EE free was 6087672 bytes,
peak managed 2914064, service peak 11 µs. X found no candidates among
68119 faces. Y recorded 858 reuses without conflicts.

The periodic loss tracked report volume. A missed blank counts new
schedule lag, not necessarily a distinct visible hitch. Same-blank
writes persisted even in zero-lag windows. Instrument presentation
intervals before changing flip timing. The last partial interval at
9600 changed phase, added two misses and 15 holds and needs separate
attribution. Do not mix it into the steady flight figures.

In the first five complete city windows mask 15 recorded 3249 fallback
requests in 169367 including positive memo hits. Mask 127 recorded one
budget deferral in 175069 and zero chain pressure. Y had 23 available
slots with detail and 624 post reuses without a busy refusal by the end
of the run. X had zero candidates in 2169 probe views. Isolate Y on
identical inputs before attributing the difference. The reduced log
contains no detailed mip or probe counters.

## Order of work

| Stage | Priority | Risk | First experiment | Decision metric |
|---|---|---|---|---|
| [S](#s-eviction) | P0 | Low | Replay texture requests through two eviction policies | Reloads, readback time and EE cost |
| [T](#t-mip-residency) | P0 | Medium | Estimate required levels before allocating them | Missing levels by cause, actual GS blocks |
| [U](#u-prediction) | P0 | Medium | Predict requests without issuing transfers | Useful lead time, wasted work, first-flight stalls |
| [V](#v-geometry-clusters) | P1 | Medium | Cluster static opaque map geometry | EE time, vertices and VIF traffic |
| [W](#w-terrain-refinement) | P1 | High | Retain camera-relative rings and bound projected error | Rebuilt cells, visible transitions and seams |
| [X](#x-occlusion) | P1 | High | Record would-be rejections without dropping draws | False rejections and net time saved |
| [Y](#y-gs-memory-lifetimes) | P2 | Very high | Trace lifetimes and validate predefined layouts | Peak live blocks, reloads and synchronization |
| [Z](#z-selective-sampling) | P2 | Very high | Evaluate one low-frequency pass at a time | Total pass cost, edge quality and replay failures |

The original sequence started with S, then T and U. Use the five phases above for current work. V supplies bounds and stable IDs for W and X. Y can use traces from
every earlier stage. Evaluate Z against the space and synchronization
costs measured in Y. Priorities express implementation order, not measured gains.

## What we know

* Pages (0) remains available. Hybrid (1, default, legacy alias 2) admits stable
  128×128 indexed quadrants under pressure. Both share GS space with terrain
  levels. Full pages, ordinary CLUT binding and replacement packs remain available.
* In the December 29 log, mission ID 8 had 11,401 base-only responses in
  50,200 requests outside the positive memo. The historical 22.71% excludes
  memo hits. Compare like denominators. A repeated refusal can be cheap in
  CPU time while still leaving a visible surface without filtered levels.
* With smoothed 480-line output, mip lanes enabled, bloom and shafts off,
  256×64 staging leaves 24 slots instead of 21. Ground detail takes one.
  Motion blur and texture packs can reserve more. In the nine-chain host
  fixture, 18 occupied base slots gave 36/108 misses with 20 usable slots
  and 0/108 with 23. At 21 occupied base slots the latter still gave 36/108.
* At d2515b6, a synthetic 108,000-draw Hybrid run reduced ownership probes
  inside adaptive_space from 89,208 to 15,663 with unchanged compact draw
  and upload counts. These tests establish capacity and operation counts.
  The corresponding city frame time and visual result remain unmeasured.

## Flight measurements after 719c67e

The December 30 08:33 log has one boot with `emotion_pool=15`,
`native_batch=31`, Hybrid, mipmaps, detail, extended distance and 2× edge
smoothing. The accompanying captures identify 719c67e. The log carries
no commit hash. Sum windows containing flight submissions only.

| ID | Ending fields | Asks outside memo | Positive memo | Base only | Outside memo | Including memo | Peak submit |
|---|---|---:|---:|---:|---:|---:|---:|
| 8 | 4200–10200 | 66,958 | 337,453 | 11,718 | 17.50% | 2.90% | 20,734 µs |
| 6 | 14400–16800 | 6,934 | 17,934 | 46 | 0.66% | 0.18% | 14,010 µs |

City misses include 897 first pressure refusals, 10,157 repeats, 662
pending and two budget deferrals. The last two windows account for 10,088.
All 46 canyon misses were pending. The 2,975 and 1,132 regular flight pairs
had no short or late pairs. The windows still include 89 and 30 missed
physical vblanks respectively. They include transitions. These figures
cannot establish sustained hardware FPS.

The low-water mark was 6,340,472 free bytes, with peak ownership of
2,907,920 bytes and 280 services peaking at 10 µs. No failures, bad
handles, pressure changes or trims appeared. S changed none of 114 choices.
No compact uploads or compact hits were logged in these flight windows.
The trial gives no measured gain for S or compact quadrants. At field
10200 the level probe retained 547 pictures and paused 5,303 times.
Discarding those pictures biased the old forecast toward quiet scenes.

The console ELF load segments grew by 20,480 bytes from d2515b6 to
719c67e. The hot section had 240 then 304 bytes left. There is no paired
d2515b6 flight log. The historical December 29 run used a different build
and route. Do not treat its miss rate as a controlled speed comparison.

## S. Eviction

**First implementation.** Set `emotion_pool=3` to test the allocator plus
cost-aware page eviction. Compare with `1` for the allocator alone, or
`2` against `0` to isolate the policy. A 128-entry table counts recent
canonical requests, including memo hits, and observed page readbacks. Counts
decay with gaps in use. Credit expires at 64 clock ticks. A shared image
slot gets extra protection against repeatedly destroying compact quadrants
and mip lanes. Empty, previous-picture and replay-safe runs take precedence
over credits. If no unpinned run exists the mandatory page fallback remains.

The host regression compares the same 108,000 draws on a four-slot arena.
The first weighting increased traffic, so the revised test gates on total
bytes as well as correctness. In this fixture, 3,818,504 KiB fell to
3,453,592 KiB. The burst test fell from 320 to 313 uploads. These are
synthetic transfer counts. Recheck on the EE with real cache sizes.

**Question.** Can we keep expensive pages through a burst of one-off draws?
Start in [gs_texcache.c](../runtime/src/gs/gs_texcache.c) and
[gs_adaptive_bind.h](../runtime/src/gs/gs_adaptive_bind.h).

Compare the current recency policy with a small probationary queue,
protected repeat users, saturating counters and a bounded history of
evicted identities. History carries no usable addresses. Age the counters
so a previous mission or camera direction cannot monopolize the cache.
Use measured recovery cost to break ties between otherwise similar candidates.
Prefer dropping a cheap one-off upload before a recurrent GS readback.

Rank only legal aligned spans. Account for all owners touched by a wide
allocation. Preserve pins, page invalidation, same-picture replay and the
existing mandatory base-page fallback. Trace cold starts, looping working
sets, fast streams and turns. Reject a policy that improves hit rate by
increasing stalls, starving base pages or spending more EE time than it saves.

## T. Mip residency

**First measurement.** Bit 4 of the Emotion Pool mask observes VU1 terrain
materials after binding, including memo hits. It uses the batch view-depth
range, target scale and the standard 64 texels per tile. The range includes
both potential filter neighbours with a margin for quantization. It can
overestimate demand, particularly for sparse batches. Each shared layer
contributes one union per picture. Base-only counts layers with at least
one missing estimated level range. A clipped or over-budget batch takes
the full interval. HD pages and independent palette chains are excluded.
This pass does not measure actual GS samples or allocate partial chains.

**First trial.** Renderer bit 1 skips just the shared chain lookup in
proven near batches. See the [contract](RENDER_CONTRACT.md). Count these
separately from asks, positive memo hits and actual misses. Packing partial
chains into lanes is still open.

**Question.** Which levels does a visible surface actually need?
Start in [gs_imgcache.c](../runtime/src/gs/gs_imgcache.c) and
[gs_mip_cells.c](../runtime/src/gs/gs_mip_cells.c). The current allocator
publishes three related records in one slot. Keep it as the reference.

Estimate a conservative LOD interval from projected UV footprint, perspective,
filter mode and bias. Combine demand across draws, fog variants, views and
sampling passes. Compare estimates with the existing complete-chain choice
before changing allocation. These are candidate classes for a 256×256
4-bit page. Sizes exclude the original 32 KiB page and allocation padding.

| Demand | Additional levels | Payload |
|---|---|---:|
| Near only | None | 0 |
| Moderate minification | L1 | 8 KiB |
| Distant | L2 and L3 | 2.5 KiB |
| Horizon | L3 | 0.5 KiB |
| Broad or uncertain | L1 through L3 | 10.5 KiB |

Nine complete chains cost 94.5 KiB of payload. Three complete, three
distant and three horizon chains would cost 40.5 KiB. The existing fixed
lane layout cannot automatically reclaim that difference. Prototype a
packing scheme and report **allocated** blocks, alignment waste and largest
free span alongside bytes. Preserve the full-chain path for HD replacements
until their distinct level numbering is validated.

Start with contiguous prefixes and a clamped maximum level. For distant-only
ranges, bind the first available level as the effective base and reconcile
TEX0, TEX1, MIPTBP, coordinates, pitch, wrapping and LOD bias. Preserve both
levels when filtering crosses a boundary. Promote before switching, delay
demotion across oscillating distances, and pin every referenced slot.
Invalidate cached bindings on generation, layout or level-range changes.
Check palette animation, long oblique polygons, rapid dives and transitions
in motion. Count underestimates separately from allocator failures.

## U. Prediction

**First measurement.** Bit 8 uses the same layer identities for a persistence
baseline. Compare what was submitted 3, 6 and 15 pictures ago with what was
submitted now. Useful means intersection, unused means predicted only,
missed means requested only. The history is reset on a new map or high
pressure. The current mask includes late bindings after a level probe stops.
All views currently contribute to the same set. Renderer bit 2 can prioritize
unpublished EE layers requested this picture or the previous one during
warm-up. No speculative transfers or camera extrapolation yet.

Extend the one-frame deferred-demand hint in recovery bit 4. Use camera
direction, velocity and angular change to predict swept view regions.
At 30 FPS, trial horizons of 3, 6 and 15 pictures correspond to roughly
100, 200 and 500 ms. Track the camera separately from the aircraft.

First log predictions against later requests. Then prepare likely geometry
and levels in bounded EE work slices. Consider speculative GS transfers
only with spare capacity and bandwidth. Never displace live demand.
Cancel stale work on map changes, cuts, teleports, replay seeks and view
changes. Keep independent histories for split views. Measure useful,
late and unused work, displaced demand and worst-frame cost during
straight flight, high-G reversals and the first seconds of a mission.

## V. Geometry clusters

Renderer bit 4 adds whole-model bounds for terrain detail rejection and
LOD estimation. It leaves geometry grouping unchanged. Compare accepted
bounds with fallback scans before changing the cluster size.

Build on existing VU1 batches, map material tables and retained geometry.
At map preparation, group compatible static opaque primitives. Trial 16,
32 and 64 vertices per cluster. Store local indices, bounds, material IDs,
generation and an optional normal cone. Include a conservative error bound
for quantized coordinates. Fit code, input, working space and output within
the actual VU1 layout before choosing a size.

Reject outside the frustum first. Use cone rejection only for proven
one-sided geometry. Preserve clipping, winding, fog and ordering boundaries.
Reuse immutable DMA payloads across pictures while rebuilding view-dependent
state. Validate addresses and generations until DMA consumption completes.
Keep dynamic, transparent, screen-reading and uncertain draws on their
existing path. Compare emitted geometry, material switches, VIF qwords,
waits and packet rebuilds. Extend to rigid aircraft parts after static maps.

## W. Terrain refinement

Renderer bit 8 caches repeated coarse edge cells on demand after the
bake. It reuses classifications while the view moves. It leaves height,
seams, local edits and the retention policy for the interior grids alone.
Projected-error refinement remains a separate experiment.

The current far mesh already has rings, incremental baking, retained ranges,
mixed-cell patches and a direction deadband. Extend it with persistent
camera-relative grids. On ordinary movement refill entering rows and columns.
On large jumps rebuild a bounded window. Keep a valid coarser parent visible
until all required child data and seam geometry are ready.

Trial five bands from original detail through cached detailed tiles,
simplified land with preserved cliffs, coarse land with landmark clusters,
and the fogged horizon. Keep water, bridges, vertical banks, multiple
heights and reflection geometry separate from the regular heightfield.

For perspective views estimate projected deviation in pixels as
`world_error * viewport_height / (2 * depth * tan(vertical_fov / 2))`.
Use a conservative nearest positive view depth and refine near-plane
intersections. Apply separate split and merge thresholds. Preserve shared
edges, diagonal continuity, the existing near guard and per-view history.
Test screen edges, canyon reversals, sea seams, runway approaches and tall
silhouettes. Track rebuild work, fallback rates and worst projected deviation.

Together V and W provide a path toward hierarchical, demand-driven geometry
for denser imported maps. An offline hierarchy with local quantization and
EE-selected VU1 batches can use the existing GS rasterizer. Imported data
and a new asset format are outside the first experiment.

## X. Occlusion

Renderer bit 16 measures completed far-land patch runs in reverse draw
order in a fresh 64×48 grid. It excludes split views, reflection maps,
fading faces, non-convex faces and near-plane uncertainty. Bounds expand
and coverage shrinks by 1.25 game pixels. A sample ends after 96 faces,
1,024 cell visits or about 0.2 ms checked between faces. The last candidate
ID is local to the logged tick and list. This sample covers only part of
the draw stream. No GPU work is skipped.

Rasterize conservative interior proxies for selected opaque walls,
buildings and mountains into a small software depth grid. Trial 64×48,
80×60 and 128×96 at 16 bits (6, 9.375 and 24 KiB respectively, excluding
coverage and hierarchy). Start on EE. Profile VU0 availability before
moving any work. Avoid GS depth readbacks.

Use the current view. Require full coverage and a conservative farthest
occluder depth closer than the nearest possible point of the tested bounds,
allowing for quantization and sample offsets. Underestimate occluder coverage
and expand tested bounds. Draw on any doubt. Exclude transparent surfaces,
water, near-plane ambiguity and gameplay markers. Prior results may order
tests but cannot establish current visibility.

Record rejected IDs in a diagnostic pass and verify against unculled
reference pictures before suppressing any submission. Require zero false
rejections. Compare the city and canyon with ocean and high-altitude controls.
Bypass the pass when measured savings fail to cover its cost.

## Y. GS memory lifetimes

Renderer bit 32 borrows 16 pages from W for bloom and shafts after
resolve, recovering three texture slots relative to full staging. The
18-base-slot host fixture reproduced 36/108 misses without reuse and
0/108 with reuse. This is a capacity test. Verify effect pixels on target.

Extend the staging layout experiment to the 4 MiB GS address space.
Trace producers, readers, last hardware consumption and required barriers
for uploads, palette rows, replacement slots, W accumulation, depth,
scanout, screen copies, bloom, shafts and motion history. Include all
sampling passes, deferred packets and the next picture's readers.

Begin with static, validated maps for specific effect combinations.
Only overlap compatible regions with proven disjoint hardware lifetimes.
CPU submission alone cannot release a resource. Preserve scanout, guest
VRAM semantics, texture flushes, framebuffer feedback and replay validity.
A hypothetical 128 KiB saving yields four 32 KiB slots only if the resulting
space supports those aligned allocations. Compare extra fences and reloads
against the recovered capacity. Switch layouts at a safe boundary, retire
old handles and fall back to the existing map on conflicts. Test live setting
changes, FMV transitions, motion history, split views and replacement packs.

## Z. Selective sampling

Renderer bit 64 starts with native cloud puffs. It removes redundant
colour words and primitives whose alpha test must fail, and measures how
many puffs are replayed. A two-colour puff with identical horizontal pairs
uses 11 primitive qwords before any cross-puff saving, down from 13. Sky reuse and lower-resolution
compositing still need independent depth, mask and blend validation.

Start with a pass that can be isolated without changing depth or blending.
Evaluate one sky sample outside repeated world work, retaining full coverage
on aircraft, terrain silhouettes and HUD resolution. Preserve the existing
HUD order. Trace every dependency on W, depth, screen copies and replay.

Separately trial half-width, half-height smoke or cloud buffers. Include
clear, depth handling, resolve, compositing, VRAM and state transitions
in the cost. Check soft edges against nearby aircraft and buildings.
Keep thin trails, additive glows, cockpit glass and depth-sensitive
effects on the original path until ordering and coverage are proven.
Use full resolution for unsupported cases and small effects where the
extra pass costs more than it saves. This is pass-level sampling on GS.
It requires no per-fragment shading-rate hardware.

## Proposed stages AA through AJ

[Policy bits](EMOTION_POOL.md#renderer-policy) now cover AA scheduling,
AB and AI lending, AE sharing, AD slot alignment, AF spans, AG replay
accounting and AH equality checks. [AC and AJ tools](../tools/tests/harness/RENDER_AB.md#emotion-trace)
audit placements and rank offline hints. The designs below include future
work. Difficulty estimates describe implementation
effort. Priorities reflect what we need to learn first.

| Stage | Priority | Difficulty | First decision |
|---|---|---|---|
| [AA. Cooperative EE scheduler](#aa-cooperative-ee-scheduler) | P0 | High | How much independent work fits before a blocked submission can resume? |
| [AB. Elastic tile cache](#ab-elastic-tile-cache) | P1 | Medium | Which evicted EE tiles would avoid a later GS readback? |
| [AC. Offline cache simulator](#ac-offline-cache-simulator) | P0 | Medium | Which refusals could another legal placement have avoided? |
| [AD. Material packing](#ad-material-packing) | P1 | Medium | Do materials visible together cost less in the same VU table? |
| [AE. Paired views](#ae-paired-views) | P0 | High | How much terrain preparation can both pictures of a tick share? |
| [AF. Horizon occlusion](#af-horizon-occlusion) | P1 | Medium | Can a terrain horizon reduce the work of X without false rejections? |
| [AG. DMA replay compression](#ag-dma-replay-compression) | P2 | High | Which uploads can safely run once per world? |
| [AH. Palette-equivalent mipmaps](#ah-palette-equivalent-mipmaps) | P2 | Medium | Do identical index results free usable GS space? |
| [AI. Memory borrowing](#ai-memory-borrowing) | P0 | High | Which EE owners have demonstrably disjoint lifetimes? |
| [AJ. Mission profiles](#aj-mission-profiles) | P1 | Medium | Do offline hints help on routes excluded from training? |

Begin with the [paired flight tests](HANDOFF.md#next-flight-tests). Collect
AC traces and an AI lifetime inventory before changing policy. Measure AA
wait sites and AE overlap independently. Try AB where tile reads recur,
AD where table traffic dominates, and AF on continuous land. Use AC to
evaluate AH alongside T. Leave a second AG chain until replay dependencies are recorded.
AJ needs representative traces and separate validation routes.

**Resource management.** [Emotion Pool](EMOTION_POOL.md) already manages
EE storage. **Emotion Clock** (AA) estimates a time budget.
**Emotion Trace** (AC) samples mip requests for host analysis. Each must work with the others disabled. None
owns the simulation clock, GS address space or display timing.

### Evidence for the first trials

The busy city in the [December 30 run](#flight-measurements-after-719c67e)
used 21 GS slots with one reserved, leaving 20 available. Its nine shared
chains need three full slots. The last two flight windows lost 18 and 9
individual mip levels to base-page eviction. They recorded 32 and 18
image tile reads respectively. Those are different counters. More EE
tile storage cannot by itself create free GS lanes.

The following rows come from each window's **peak submission picture**.
Times are in microseconds. The VIF wait includes the time counted in
the last column.

| Ending field | Picture in window | Submit | VIF wait | Wait entered with flip pending |
|---:|---:|---:|---:|---:|
| 5400 | 283 | 18,754 | 12,661 | 12,646 |
| 6000 | 140 | 20,734 | 13,551 | 13,536 |
| 9600 | 154 | 20,591 | 13,119 | 12,961 |

[The wait counter](../runtime/src/gs/gs_core.c) samples the flip flag on
entry and charges the entire wait if set. It cannot establish when the
flip cleared or how much scheduling time was available. All three rows
show zero ring time and zero mip pressure on the peak picture. Measure
presentation stalls separately from the missing levels elsewhere in the
same window. Recheck both on hardware.

### AA. Cooperative EE scheduler

The first version counts VIF submit waits and the subset entered with a
pending flip. A release must fall inside that wait. `fit150` counts those
with at least 50 µs of hypothetical work plus 100 µs reserve. A DMA
interrupt must match the requested sequence inside the same interval.
Polling can beat the handler. Missing stamps are unknown. Gate, residual
DMA and resume peaks need not describe the same wait. Display gaps count
physical blanks between register writes, including identical rewrites.
Their histogram alone cannot identify the visible picture or event order.

Instrument wait entry, flip release, DMA completion and actual resume.
First run a dry schedule against a trace. Use bounded main-thread jobs
with a deadline, cost estimate, data dependencies, scratch requirement
and cancellation generation. Candidates include mip construction, terrain
preparation, visibility, texture conversion, decompression, cache upkeep,
disc prefetch preparation and optional visual work.

Start with a single interruptible unit of CPU-only mip preparation at a
safe boundary. Reserve time to resume, recheck readiness between units and
charge the worst overrun. Never start a nested GS submission, block on I/O,
run jobs in an interrupt or touch in-flight data. Keep mandatory work first.
Cancel stale jobs and release their storage on mode or map changes. Publish
only complete results at deterministic boundaries. Compare completion
latency, useful work, wasted work, p99 submission, missed blanks and audio
service gaps against the original loop. Disable on deadline regressions.

### AB. Elastic tile cache

[The EE tile cache](../runtime/src/gs/gs_vram.c) holds 32 tiles of 8 KiB.
First record identities and versions of evicted texture tiles and count
later reads that would hit. Simulate 16, 32, 64 and 88 extra tiles
(128, 256, 512 and 704 KiB of payload). The last size covers the entire
704×512 CT16 texture area. Use it as a comparison ceiling.

The current AB trial borrows space for clean victims through AI. Check the
primary EE cache first, then validate the secondary entry before a GS
readback. Invalidate on writes, copies, target overlap and layout changes.
Never move a pinned framebuffer tile or let a stale copy override the GS.
Test load, hangar, packs, menus and flight separately. Compare readback
stalls saved against copy cost, peak bytes and trims. Fall back to the
existing tile fetch whenever a lease or version check fails.

### AC. Offline cache simulator

Capture ordered requests **before** memo shortcuts. Record picture, view,
pass, page and palette generations, layer, requested levels, format, span,
alignment, pins, releases, invalidations, reservations, layout changes and
the real decision. Include transfers, stall attribution and the distinction
between a first refusal and a repeated one. A bounded diagnostic buffer
must count dropped events. Discard incomplete segments or restart at a
complete cache snapshot. Aggregate heartbeat logs cannot reconstruct order.

First reproduce the recorded decisions and totals exactly. On the host,
replay Pages, Hybrid, S, a frequency policy, farthest-next-use and unlimited
capacity. Keep source changes, compulsory base pages, replay lifetimes and
the eight-frame protection rule explicit. Separate compulsory, invalidated,
capacity, alignment, pin and policy misses. Report bytes, lane occupancy,
readbacks, fallback pictures and time as well as hit rates.

Farthest-next-use gives an optimum in the equal-size, uniform-cost model.
With mixed sizes, overlapping spans and pinning it is a comparator. Check
small traces by enumerating legal placements. If every legal placement
fails, investigate T, Y or AH. If legal alternatives often succeed, test S
or AD. Keep future knowledge entirely on the host.

### AD. Material packing

[Map preparation](../game/logic/ports/exe_a/far_terrain.c) already packs
models by material overlap. The city recorded 405 models and 167 material
entries across 21 eight-entry tables. At field 9600 the window sent
787,833 material qwords. Count repeated uploads and switches before trying
to reduce the table count.

Use AC traces to weight pairs of materials visible together, including fog
variants and transitions between batches. Compare alternative table and
slot assignments offline, preserving the eight-entry limit, material IDs
after remapping, fade order and local or blended runs. Score VIF qwords,
table changes, page churn and draw calls on unseen routes. Rebuild with
the existing planner for edited or unknown maps, invalid plans or overflow.

### AE. Paired views

First probe uses a 2 KiB bitmap centred on the first camera tile. It
rejects samples outside that 128×128 area, split views, unmatched ticks,
changed worlds, grid edits, discontinuities over two cells per axis and
forward-vector dot products at or below 0.98. Coordinates are compared
after selection. Equal coordinates do not imply equal material or fade.

In [60-picture mode](../game/logic/smooth.c), a normal simulation tick
can supply both the interpolated and current poses. Count the intersection
of their independently selected terrain candidates first. Then test one
conservative traversal of the union, with a two-bit mask per candidate.
`00` means neither view, `01` interpolated only, `10` current only and
`11` both. Keep each view's exact clipping, LOD, ordering, transforms, depth
and drawing. Share immutable lookup work and demand hints only.

Do not advance the game or read future mutations to obtain a second pose.
Use independent preparation for cuts, jumps, rapid reversals, split views,
replay seeks, missing interpolation or excessive union growth. Compare
per-view lists and final targets with two complete traversals. Measure
extra candidates, peak temporary bytes and total time per **pair**,
including the high-G case that defeated a wide fixed visibility margin.

### AF. Horizon occlusion

The initial 160-column diagnostic visits at most 96 grid quads in
reverse strip order with a 0.2 ms soft deadline checked between faces.
It skips uncertain morphs, patch runs, nonconvex projections, near clips
and fading faces. A column needs a continuous span to the screen bottom
with 1.25 game pixels of edge margin. Every column of an expanded test
rectangle needs nearer coverage. This is a geometric estimate without
raster or material proof. No culling decision consumes it.

Try a conservative screen-column horizon ahead of X on connected opaque
terrain. A 16-bit height per column costs 320, 640 or 1,280 bytes at
160, 320 or 640 columns. Budget validity, coverage and depth separately.
Process near to far for the test only. Require continuous coverage to the
bottom of each affected column and a proven nearer occluder throughout.
Expand tested bounds for camera roll, rounding and all smoothing offsets.

Log hypothetical rejections without skipping draws. Bypass holes, water,
bridges, overhangs, buildings, uncertain near-plane intersections and
invalid columns. Test inverted flight, canyon walls, low passes, open sea
and high altitude. Compare with X alone and an unculled reference.
Require zero false rejections and a net saving before proposing draw removal.

### AG. DMA replay compression

Trace the state required at every read in [world replay](../runtime/src/gs/gs_samples.c).
Count repeated immutable texture uploads, unchanged palettes and VU
constants whose original data survives every intervening writer. Prototype
a second chain that omits only proven redundant operations. Keep geometry,
offsets, clears, mutable transfers, ordering and required synchronization
per pass. Preserve REF ownership and offset patch locations through the
last consumer. Never edit a submitted chain.

Use full replay on uncertainty, chain overflow or dependency changes.
Retain existing single-pass recovery when replay itself is unsafe. Compare
per-pass state, targets, final output, qwords, EE construction cost and
spoiled replays at both 2× and 4×. Reject savings that introduce stalls.

### AH. Palette-equivalent mipmaps

[Layer packing](../runtime/src/gs/gs_mip_cells.c) separates overlapping
8×8 cells assigned to different palettes. Compare the generated index
bytes of every overlapping cell at every retained level, including filter
neighbours. Use hashes to find candidates and exact byte comparison to
authorize sharing. Keep each draw's own CLUT. Revalidate on page, palette,
layout or level changes and split before publishing divergent results.

Nine full chains and eight both occupy three slots. Six fit in two. Report
actual freed slots, aligned spans and upload work, including any interaction
with T's proposed partial chains. Test palette animation, fog, edits and
rapid dives. Revert to independent layers on uncertainty or no useful gain.

### AI. Memory borrowing

Inventory the peak live ranges of hangar, editor, terrain, mip work,
movie buffers and caches across transitions. Classify each owner using
[the proposed lifetime rules](EMOTION_POOL.md#proposed-memory-borrowing).
Measure simultaneous peaks and fragmentation before moving any static array.
Use AB as the first disposable owner with explicit release and a zero-budget path.
A free heap sample gives no guarantee that a contiguous lease will succeed.

Stress menu → hangar → flight → replay → movie → menu, interrupted loads,
restarts, split views and low-memory failures. Compare peak and minimum
free bytes, largest successful request, failed groups, pending pins,
reclamation cost and reload stalls. Require bounded growth and no lost
readers. Restore the original owner independently of other trials.

### AJ. Mission profiles

Use AC traces from several routes to build optional host-generated hints
for visible material groups, texture protection, repeated models, density,
expensive view directions and preparation budgets. A 64×64 grid with
eight bytes per region costs 32 KiB before headers and any shared tables.
Version against renderer, map content and format. Validate sizes, bounds
and compatibility before allocating or applying anything.

Start with priorities only. Live requests override predictions. Profiles
cannot suppress draws, alter gameplay, change simulation timing or force
evictions. Use ordinary runtime decisions when absent, incompatible, corrupt
or under memory pressure. Test unseen routes, reverse directions, new camera
modes and custom maps. Count cold-start gains, unused work, displaced
requests, added load time and worst-frame changes.

## Validation and rollback

1. **Establish the baseline.** Keep d2515b6 for historical comparisons. For current
   tests use 63eb3bd on both sides. Save the ELFs, configuration,
   mission ID, input trace, camera and field range. Run the same route
   cold and warm. Match the December 30 order, city (ID 8) then Ghosts of
   the Past (ID 6). Repeat in reverse order without a restart between
   missions. Include late flight and the first window
   after the mission switch. Record display mode, packs and post effects.
2. **Isolate one change.** Give each stage a selectable reference path and
   counters for attempts, successes, misses by cause, overflows and fallbacks.
   Choose settings and bits at implementation time. Check the current
   [mask table](RENDER_CONTRACT.md#testing) first. Preserve existing
   config meanings. Disable each stage independently and verify rollback.
3. **Check correctness.** Run host regressions including allocation failure,
   stale generations, pinning and interrupted builds. Compare scripted RAM,
   VRAM and every target exactly per the renderer contract. Investigate
   every difference. For intentional quality changes, document the affected
   pixels and review motion before accepting a new reference. Retain the
   old reference. Require zero corrupt ownership, dropped draws and stale
   reuse. Exercise Pages and Hybrid, mipmaps off and on, 1× and 4× distance,
   smoothing off and on, then combined stages and effects.
4. **Measure separately.** Use regular builds for timing. Report median,
   p95, p99 and worst picture time, missed vblanks, EE submission, VIF
   waits, uploads, readbacks, GS occupancy and EE memory. Pair timings
   from the same picture. Report memo-excluded and memo-inclusive mip
   ratios separately as `missing / asks` and `missing / (asks + memo_hits)`
   when denominators are nonzero. Record complete, partial and base-only
   demand separately when partial chains are available.
5. **Decide.** Compare retail hardware with PCSX2 captures. Include Bug Hunt,
   fire, dive, cockpit, water, menus, replay and mission transitions.
   Document regressions, affected modes and the off switch in the handoff.
   Keep each path independently reversible during combined tests.
   Update the renderer contract alongside any change to a shared rule.

### Historical layout comparison on d2515b6

Follow [the harness setup](../tools/tests/harness/RENDER_AB.md). From the
repository root, point ELF at the scripted d2515b6 executable. Use a fresh
output directory for each run.

```sh
python3 tools/tests/harness/render_ab.py "$ELF" "$ELF" ab-city-hybrid \
  --scene start --mission-id 8 --native 159 31 --layers 15 15 \
  --cache 1 1 --sky 1 1 --recovery 0 0 --require-mip-room \
  --stages 0 0 --policy 0 0 --pool 0 0 --fields 6400,6600,6800
```

This compares the older layout, memo indexing and conversion policy with
their replacements in d2515b6. It does not activate S through Z.
Repeat with ID 6 and with `--cache 0 0` for Pages. Confirm 512×128/21
versus 256×64/24 and nonzero memo checks with zero bad addresses.
The opening script cannot measure prolonged city pressure.

## Design references

These sources motivate individual experiments. The PS2 adaptations and
trial parameters above are project proposals.

| Stage | Source and idea |
|---|---|
| S | [S3-FIFO, SOSP 2023](https://yazhuozhang.com/assets/publication/sosp23-s3fifo.pdf) for filtering one-use entries |
| T, U | [Streaming virtual texturing](https://dev.epicgames.com/documentation/unreal-engine/streaming-virtual-texturing-in-unreal-engine) and [sampler feedback](https://learn.microsoft.com/en-us/windows/win32/api/d3d12/ne-d3d12-d3d12_sampler_feedback_tier) for demand and residency |
| V | [Meshlet size tradeoffs](https://zeux.io/2023/01/16/meshlet-size-tradeoffs/) for cluster bounds, cone tests and batch size |
| W | [Geometry clipmaps](https://developer.nvidia.com/gpugems/gpugems2/part-i-geometric-complexity/chapter-2-terrain-rendering-using-gpu-based-geometry) and [Cesium tile selection](https://cesium.com/learn/cesium-native/ref-doc/selection-algorithm-details.html) for incremental grids and projected error |
| X | [Guerrilla, Practical Occlusion Culling on PS3](https://www.guerrilla-games.com/read/practical-occlusion-culling-on-ps3) for software visibility tests |
| Y | [Unreal Render Dependency Graph](https://dev.epicgames.com/documentation/unreal-engine/render-dependency-graph-in-unreal-engine) for transient resource lifetimes |
| Z | [GPU Gems 3, High-Speed, Off-Screen Particles](https://developer.nvidia.com/gpugems/gpugems3/part-iv-image-effects/chapter-23-high-speed-screen-particles) for reduced-resolution effects |
| AB | [Jouppi, Improving Direct-Mapped Cache Performance (1990)](https://eecs.umich.edu/eecs/courses/eecs470/papers/VictimCache_Jouppi.pdf) for retaining evicted entries |
| AC | [Caching with Delayed Hits (2020)](https://www.pdl.cmu.edu/ftp/Storage/sigcomm2020-natre.pdf) for the limits of hit-rate comparisons and the classical Bélády model |
| AF | [Horizon Occlusion Culling for Real-time Rendering of Hierarchical Terrains](https://scholarsarchive.byu.edu/facpub/1070/) for terrain visibility |
