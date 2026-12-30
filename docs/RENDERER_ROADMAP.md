# Renderer roadmap, stages S through Z

**Status, 30 December 2026.** S through Z have opt-in first experiments.
X only measures visibility. Z retains full resolution. The starting
point is [d2515b6](https://github.com/PunishedSnake/ac3ext/commit/d2515b645709967c2c462f911c5038a731b67a8d)
on [PR #12](https://github.com/PunishedSnake/ac3ext/pull/12).
See [Emotion Pool](EMOTION_POOL.md) for experimental switches. Release defaults are unchanged.
[RENDER_CONTRACT.md](RENDER_CONTRACT.md) governs implementation.
[HANDOFF.md](HANDOFF.md) records the current builds and outstanding tests.

The goal is sustained **30 FPS at 4× view distance on a retail PS2**,
including low city passes and canyon turns. Preserve the simulation clock,
flight behaviour, visibility of gameplay objects and the player's chosen
effects. At 30 FPS a picture has about 33.3 ms. Measure the critical path
and missed display intervals. EE submission, DMA, VU1 and GS work overlap.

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

Start with S, then T, then U. Measure each separately before combining
them. V supplies bounds and stable IDs for W and X. Y can use traces from
every earlier stage. Evaluate Z against the space and synchronization
costs measured in Y. Priorities express implementation order, not measured gains.

## What we know

* Pages (0) remains the default. Hybrid (1, legacy alias 2) admits stable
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
uses 11 instead of 13 primitive qwords. Sky reuse and lower-resolution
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

## Validation and rollback

1. **Establish the baseline.** Retain the d2515b6 ELFs, configuration,
   mission ID, input trace, camera and field range. Run the same route
   cold and warm. Start with Ghosts of the Past (ID 6), then the busy city
   (ID 8) without restarting. Include late flight and the first window
   after the mission switch. Record display mode, packs and post effects.
2. **Isolate one change.** Give each stage a selectable reference path and
   counters for attempts, successes, misses by cause, overflows and fallbacks.
   Choose settings and bits at implementation time. Check the current
   [mask table](RENDER_CONTRACT.md#native-batch) first. Preserve existing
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
   demand separately once T exists.
5. **Decide.** Compare retail hardware with PCSX2 captures. Include Bug Hunt,
   fire, dive, cockpit, water, menus, replay and mission transitions.
   Document regressions, affected modes and the off switch in the handoff.
   Keep an experiment opt-in until its benefit survives combined tests.
   Update the renderer contract alongside any change to a shared rule.

### Historical layout comparison on d2515b6

Follow [the harness setup](../tools/tests/harness/RENDER_AB.md). From the
repository root, point ELF at the scripted d2515b6 executable. Use a fresh
output directory for each run.

```sh
python3 tools/tests/harness/render_ab.py "$ELF" "$ELF" ab-city-hybrid \
  --scene start --mission-id 8 --native 159 31 --layers 15 15 \
  --cache 1 1 --sky 1 1 --recovery 0 0 --require-mip-room \
  --fields 6400,6600,6800
```

This compares the older layout, memo indexing and conversion policy with
the current ones in the same binary. It does not activate S through Z.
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
