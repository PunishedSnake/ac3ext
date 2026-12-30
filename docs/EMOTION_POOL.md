# Emotion Pool

Emotion Pool takes its name from the PS2 Emotion Engine. It manages short-lived
EE RAM allocations on the game thread. GS memory, scratchpad, IOP memory and
the simulation's fixed addresses stay separate.

Set `emotion_pool=1` in the boot settings to enable the allocator. Restart
after changing it. The default `0` keeps the legacy owners. Compare the same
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
probe with the allocator. Use 15 for all four. Release settings default to 0.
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
Its default is 0. Sum the desired rows. For example, with `emotion_pool=15`,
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
| 128 | AA | Emotion Clock measures submission waits, flip releases, matched DMA interrupts and display gaps. No jobs run. |
| 256 | AE | Terrain pairs count the intersection and both differences of signed tile coordinates after selection. Use interpolated flight. |
| 512 | AF | Horizon tests continuous grid terrain. Inspect faces, bottom-connected writes, candidates, budget stops and peak time. No draw is removed. |
| 1024 | AI | With pool bit 1, record peak bytes per owner, combinations of live owners and largest successful region. |
| 2048 | AC | Sample one nonempty mip picture per report. Decode it with [Emotion Trace](../tools/tests/harness/RENDER_AB.md#emotion-trace). |
| 4096 | AB | With pool bit 1, borrow 868 bytes of tag storage at normal pressure. Count version-matched clean tile reads for four exclusive victim lists. |

The combined mask is at most 8191. Only AB needs a new lease. At each
service check it returns the entire loan on elevated or worse pressure.
If allocation fails it waits ten service intervals before retrying.
No image data moves. AI encodes the four owners as work 1, mip 2,
land 4 and disc 8. Bit N of `sets` means the combination summing to
N was live after an open or final reclaim. A retired region with a
reader stays live. An unseen combination does not prove disjointness.

Except for AC, probe counters are cumulative across maps. `pictures` counts pictures requesting
shared layers. `sampled` counts those with level estimates, even if partial.
`paused` can overlap either count. Never add them to estimate frames.
Compare the same switch settings, route and effect activity using the
[comparison procedure](../tools/tests/harness/RENDER_AB.md).

## Who owns what

| Owner | Acquired | Safe to return |
|---|---|---|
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

[AA, Emotion Clock](RENDERER_ROADMAP.md#aa-cooperative-ee-scheduler) would
schedule work against those leases. [AC, Emotion Trace](RENDERER_ROADMAP.md#ac-offline-cache-simulator)
would record ownership changes for offline analysis. Neither is implemented
or selected by the current boot masks.
