# Emotion Pool

Emotion Pool takes its name from the PS2 Emotion Engine. It manages short-lived
EE RAM allocations on the game thread. GS memory, scratchpad, IOP memory and
the simulation's fixed addresses stay separate.

The boot default is `emotion_pool=15`. Use `1` for ownership alone and
`0` for legacy owners. Restart after changing it. Compare the same
mission, camera, pack and renderer settings in both runs. Console releases
suppress routine logs. Use the logged build for attribution.

## Boot settings

The hidden `emotion_pool` entry in `AC3EXT.CFG` is a mask. Add the values
for the experiments you want. The setting is independent of `texcache`.

| Value | Feature | Counter |
|---|---|---|
| 1 | EE regions, deferred release and pressure policy | `emotion pool` |
| 2 | Stage S page selection | `emotion cache` |
| 4 | Stage T terrain level estimates | `emotion levels` |
| 8 | Stage U layer persistence baseline | `emotion forecast` |

For allocator testing use 1. Add S for 3. Use 5 or 9 to isolate each terrain
probe with the allocator. The default 15 enables all four.
The real PS2 build applies the same options with routine logging suppressed.

Watch the worst total ranking time per picture and the peak observation
time alongside frame timing. These measurements exclude the ensuing uploads.
The terrain probes inspect at most 2,048 vertices per picture. They stop
between batches at 256 batches, about 0.4 ms of timed work or high pool
pressure. The time limit can overshoot by one batch. In 719c67e a pause
discarded the whole sample and reset the forecast. Now only the level scan
stops. The layer request mask is independent of the scan budget. A map
change or high pressure clears history. All views share the forecast.

## Renderer experiments

Set the separate boot mask `renderer_stages` in `AC3EXT.CFG` and restart.
Its default is 8191. Sum the desired rows. For example, with `emotion_pool=15`,
compare `renderer_stages=0` with `32` first with bloom on. Return to `0`
before testing `7` for T/U/V and `15` to add W. Run X separately because
it spends EE time measuring faces. See [the flight plan](HANDOFF.md#next-flight-tests).

| Bit | Stage | What to check in the logged build |
|---:|---|---|
| 1 | T | `near` counts skipped full-chain requests for proven near batches. Inspect detail, screen edges and horizon transitions. |
| 2 | U | `priority` counts changes to first publication order at map warm-up. Check pending layers in the first flight windows. |
| 4 | V | `bounds hits/scans` counts model bounds accepted and vertex scans used. Compare `sampled`, `paused` and peak time with the level probe on. |
| 8 | W | With allocator bit 1, `terrain edge` reports repeated cell hits, fills and skips. Use a route past a map edge. |
| 16 | X | With allocator bit 1, `land probe` reports candidate faces, last local ID, budget stops and peak time. All faces still draw. |
| 32 | Y | Enable bloom in smoothed 480-line mode with mip lanes. Require 24 slots and positive `post reuse` with zero busy. |
| 64 | Z | `cloud samples` reports puffs, invisible puffs, primary packet qwords saved and extra puff draws in completed replays. |
| 128 | AA | Emotion Clock measures submission waits, flip releases, matched DMA interrupts and display gaps. Policy bit 4 enables timed mip jobs during eligible waits. |
| 256 | AE | Terrain pairs count the intersection and both differences of signed tile coordinates after selection. Use interpolated flight. |
| 512 | AF | Horizon tests continuous grid terrain. Inspect faces, bottom-connected writes, candidates, budget stops and peak time. No draw is removed. |
| 1024 | AI | With pool bit 1, record peak bytes per owner, combinations of live owners and largest successful region. |
| 2048 | AC | Sample one nonempty mip picture per report. Decode it with [Emotion Trace](../tools/tests/harness/RENDER_AB.md#emotion-trace). |
| 4096 | AB | With pool bit 1, borrow 868 bytes of tag storage at normal pressure. Count version-matched clean tile reads for four exclusive victim lists. |

The combined mask is at most 8191. AB can request distinct tag and pixel leases. At each
service check it returns the entire loan on elevated or worse pressure.
If allocation fails it waits ten service intervals before retrying.
With policy bit 8 clear only tags move. AI encodes the four owners as work 1, mip 2,
land 4 and disc 8. Bit N of `sets` means the combination summing to
N was live after an open or final reclaim. A retired region with a
reader stays live. An unseen combination does not prove disjointness.

Except for AC, probe counters are cumulative across maps. `pictures` counts pictures requesting
shared layers. `sampled` counts those with level estimates, even if partial.
`paused` can overlap either count. Never add them to estimate frames.
Compare the same switch settings, route and effect activity using the
[comparison procedure](../tools/tests/harness/RENDER_AB.md).

## Renderer policy

`renderer_policy` is a third boot mask, default 255. Zero retains the earlier
stage behaviour for comparison. Stage bits still gate their own refinements.
Enhanced defaults to `texcache=1`. Explicit zeros in existing configurations
are intentional overrides. See [flight tests](HANDOFF.md#next-flight-tests).

| Bit | Parent | Behaviour |
|---:|---|---|
| 1 | AA | Reserve a second completed queued flight swap for the next field. Keep the existing DMA gate until DISPFB changes. |
| 2 | AE | With stage V, share static occupancy of eight-column groups. Share model extents for consecutive paired views with equal projection scales, bounds mode and model generation. Select tiles and validate addresses again. |
| 4 | AA / U | AA may use one four-cell slice at VIF retirement or up to 16 slices during an existing field wait. U ranks unfinished first builds by outstanding fallback requests. |
| 8 | AB + pool ownership | Borrow 8, 16 or 32 clean 8 KiB tiles on demand. Leave a quarter of the sampled heap plus 4 KiB. Return on elevated pressure, four idle samples or service after flight entry. Scripted builds compare each restored tile against GS pixels. |
| 16 | W / X / AF | Compose stable edge classes, alternate the X crop, combine coplanar AF runs and measure one disconnected span per column. All faces draw. |
| 32 | AE | Align identical key and operation pairs in adjacent opaque material tables before assigning model indices. Trim unchanged qwords at the ends of dirty runs. Replay recording also requires stage Z and policy 64. |
| 64 | Z | Audit replay and allow AD trim during recording when AE and policy 32 are enabled. Preserve the submitted chain and REF ownership. |
| 128 | AC | Compare complete generated levels with published layers on the same page generation. Equal bytes measure potential reuse. Palette and lifetime ownership remain separate. |

During warmup a partial layer stays first. Each request that misses an
unpublished shared layer votes, including repeated negative memo hits.
Prefer higher counts. Break ties with the current request mask, then the previous one, then the mask six pictures back if forecasting is enabled. Discard
votes at publication or map reset. Keep the foreground budget unchanged.
A pressure warning disables timed jobs. High pressure also disables ranking.

A timed job owns only the current unpublished snapshot. Check the gate
or field and elapsed cycles per cell. Stop before a palette reset, after
four cells at a VIF wait or 64 cells at a pacing wait. Within the 320 µs wait budget, reserve the larger of 30 µs
and the measured peak slice before starting another. Stop starting cells
at 30 µs per slice. A slice over 50 µs or a
crossing disables jobs for the boot. The foreground rechecks versions
before publication. Scripted checks run the deterministic ranking only.

The AA swap uses the existing single pending target and VBlank callback.
The EE can prepare the next packet while the displayed buffer is protected.
No added sleep, timing loop or simulation tick. Menus, movies, single-buffer
paths and nonqueued submissions retain their own presentation rules.

## Reading stage work

`6a82df9` emits one `stage work` line per manual snapshot when stages
are enabled and logging is available. Compare differences within the
same boot. The loan size is a gauge. All other fields are cumulative.

| Field | Meaning |
|---|---|
| `forecast` | Six-picture history changed first choice relative to the starting layer on an otherwise tied score. |
| `trim qw` | Qwords omitted from existing sparse material packets, counted once when built. |
| `clusters` | Candidate tile positions skipped in empty aligned groups, including positions the scalar frustum test might have rejected. |
| `edges` | Parent edge classifications derived from four stable children. |
| `intervals` and `hits` | Detached AF interval writes and extra candidate faces. No actual culls. |
| `puffs` | Cross-puff RGBAQ writes omitted. Already part of cloud qword savings. |
| `loan` and `idle` | Current pixel capacity in tiles and returns after four samples without new ghost reads. |

By contrast the `XA starvation` line reports a **window** maximum when
nonzero. It gives the worst deficit in ADPCM blocks and cushion in
fields before recovery. Use `audio recovery` for the number of incidents.
A missing or truncated heartbeat is unknown.

## Who owns what

| Owner | Acquired | Safe to return |
|---|---|---|
| Work | 868 bytes of shadow tags and a separate 64, 128 or 256 KiB clean tile loan | Both return on pressure. Pixels also return after four quiet samples or on service after flight entry. |
| Work | Terrain pair collection and layer packing | At packing completion, before requesting mip storage. An interrupted begin reuses the workspace. |
| Mip | One 10,752-byte chain per packed layer | Next map begin, after cancelling construction. Uploads copy the bytes into packets. |
| Land | The four cliff arrays on first use (368 KiB) | On a change of map generation, after the existing geometry drain, including replay. |
| Land | Optional 8,064-byte edge table after baking | Grid repair, map reset or high pressure on next use. CPU readers finish at the call site. |
| Work | Optional 6,144-byte diagnostic depth grid | Clear per view. Release on grid repair, map reset or high pressure on next use. |
| Shelf | Optional raw disc records | At ordinary shelf removal or between game steps for a complete cold record. No client may keep a sector pointer across steps. |

A zero-initialized owner handle acquires a 64-byte-aligned region. Use
`ep_take` for linear, aligned slices without separate heap calls. A group
tries one arena and then one allocation per piece if the heap is fragmented.
Failure rolls back every piece. No permanent mission-sized reservation is
needed. The backing heap still determines allocation latency and fragmentation.

Six bits select one of 64 descriptors. The generation protects against
recycled handles. A reader keeps its own ticket from before owner release.
Pin before retiring storage and unpin only after the actual last reader.
The final unpin returns retired storage. A field counter cannot stand in for
DMA completion. No relocation, interrupt-time free or sweep of unknown pointers.

## Pressure and validation

The main loop samples free heap bytes between game steps at most once per 60
logical fields. This includes returned blocks and the unused heap tail. It
does not measure the largest hole. The existing contiguous 3 MiB shelf reserve
test remains in force. Below 25%, 15% and 8% free, new shelf admissions get
half, quarter and zero of the normal allowance. Recovery needs two additional
percentage points at each boundary. At high or critical pressure one service
call can drop one completed shelf record, or examine up to 16 replacement
bitmap words for one non-live image. Live image protection is additional work.

Read the two `emotion pool` heartbeat lines together. Compare minimum free
heap, peak owned bytes, pending releases, split attempts, failed allocations,
descriptor exhaustion, refusals and reclaimed bytes. A failed whole allocation
can be followed by a successful split. Any nonzero `bad` needs investigation.
Service timing covers sampling and trimming only. Measure total frame cost,
including allocations and changed cache misses, separately.

Run `python3 tools/tests/ps2_runtime_regression.py`. On target, alternate a
cliff-heavy map, a city, the menu and a map with no layers. Include a mission
restart, replacement packs, smoothing and a rapid turn. Check that deferred
owners drain, the low-water mark stabilizes and reference captures agree.
Reject a change that trades a higher average for missed display intervals.

## Proposed memory borrowing

[Stage AI](RENDERER_ROADMAP.md#ai-memory-borrowing) would let inactive
owners return EE capacity for use by other subsystems. These are proposed
lifetime classes, separate from today's Work, Mip, Land and Shelf tags.

| Lifetime | Example | Release condition |
|---|---|---|
| Permanent | Simulation state and required engine storage | Excluded from lending |
| Resident | Map geometry, published mip levels, active movie workspace | Owner has ended the mode and the last reader has retired |
| Disposable | Regenerable derived data or AB's clean evicted tiles | Owner can rebuild it, invalidates lookups and releases the final pin |

Begin with a lifetime trace. Include the old and new modes while a transition
is in progress. Count only storage actually returned to the heap. A dormant
static array contributes nothing until its owner is migrated. Keep the
existing reserve, pressure thresholds and refusal paths. A failed loan must
leave mandatory owners usable. Do not retain borrowed pointers in a job,
DMA chain or replay after their ticket expires.

[AA, Emotion Clock](RENDERER_ROADMAP.md#aa-cooperative-ee-scheduler)
currently schedules unpublished mip work. [AC, Emotion Trace](RENDERER_ROADMAP.md#ac-offline-cache-simulator)
currently records sampled mip events. General cross-owner scheduling
and a continuous allocation and retirement trace remain open.
