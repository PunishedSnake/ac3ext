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
pressure. The time limit can overshoot by one batch. Paused pictures break
forecast history and are not counted as complete. A zero count of observed
pictures provides no evidence of quality or savings. See the
[comparison procedure](../tools/tests/harness/RENDER_AB.md).

## Who owns what

| Owner | Acquired | Safe to return |
|---|---|---|
| Work | Terrain pair collection and layer packing | At packing completion, before requesting mip storage. An interrupted begin reuses the workspace. |
| Mip | One 10,752-byte chain per packed layer | Next map begin, after cancelling construction. Uploads copy the bytes into packets. |
| Land | The four cliff arrays on first use (368 KiB) | On a change of map generation, after the existing geometry drain, including replay. |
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
