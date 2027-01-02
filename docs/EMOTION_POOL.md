# Emotion Pool

Emotion Pool takes its name from the PS2's Emotion Engine. It hands out the EE
memory that the renderer and the platform need for a while, on the game's own
thread, and takes it back. GS memory, the scratchpad, the IOP's memory and the
game's fixed addresses are not part of it.

It is always on. There are no boot masks any more: `emotion_pool`,
`renderer_stages` and `renderer_policy` in an old `AC3EXT.CFG` do nothing. What
became of each stage is in the [roadmap](RENDERER_ROADMAP.md).

## Who owns what

| Owner | What | Safe to return |
|---|---|---|
| Work | Clean GS tiles kept aside on demand: 64, 128 or 256 KiB with 868 bytes of tags | On elevated pressure, after four quiet samples, or at the next service after a flight begins |
| Work | The pairs and the packing of the shared mip layers | When packing is complete, before mip storage is asked for. An interrupted begin reuses it |
| Work | The movie player's two macroblock lists, 1 MiB | When the movie ends. Without them the C decoder plays the movie |
| Mip | One 10,752-byte chain for each shared layer | At the next map, after construction is cancelled. Uploads copy the bytes into packets |
| Land | The cliffs' planes and their quads for VU1 (256 KiB) | On a change of map, after the geometry is drained, replay included |
| Land | The 8,064-byte table of whole and empty cells | Grid repair, map change or high pressure, at the next use |
| Shelf | Raw disc records | When a shelf goes, or between game steps for a complete cold record. No client keeps a sector's address across steps |

A handle that is zero takes a region aligned to 64 bytes. `ep_take` cuts aligned
slices from it without another heap call. A group tries one region and then one
for each piece if the heap is in pieces. A failure rolls back every piece. Nothing
is reserved for a mission's worst case. The heap behind it still decides how long
an allocation takes and how scattered the free memory is.

Six bits select one of 64 descriptors. The generation protects against recycled
handles. A reader keeps its own ticket from before the owner's release. Pin before
storage is retired and unpin only after the actual last reader. The final unpin
returns retired storage. A field counter cannot stand in for the end of a DMA. Nothing
is moved, freed in an interrupt or swept up by address.

## Pressure

The main loop samples the free heap between game steps, at most once in 60 logical
fields. The sample does not know the largest hole; the log's `memory:` lines do (below).
The test for a contiguous 3 MiB before a disc shelf opens stays. Below 25 %, 15 % and 8 % free, new shelves get half,
a quarter and none of their allowance. Recovery needs two more percentage points at
each boundary. At high or critical pressure one service call can drop one complete shelf
record, or look at up to 16 words of a replacement image's bitmap that is not in use.

## What the log says

Counters are cumulative across maps unless noted. Use differences within one boot.

| Line | Read it for |
|---|---|
| `emotion pool: heap` | Free, capacity, lowest free, pressure now, time of the service |
| `emotion pool: live` | Bytes by owner now, peak, regions, failed and split allocations. `bad` must be 0 |
| `pool census` | Peak by owner, the combinations of owners that were alive together (bit N of `sets`: work 1, mip 2, land 4, disc 8), the largest region |
| `tile victims` | Loans of GS tiles kept aside, tiles saved and found again. `bad` must be 0 |
| `emotion cache` | How often the price of a slot changed the choice. `forced` must be 0 |
| `emotion clock` | Waits for the gate, what the interrupt released, timed mip work |
| `emotion clock: flips in the queue` | Flips that waited in the DMA queue, and what the EE still waited for: a flip, lists that a picture on its way reads, a kept world. Milliseconds since the last such line, then the longest single wait of the first two in µs |
| `emotion clock: the chain at work` | µs a picture that DMA, VU1 and GS had work for, mean and longest since the last such line. At 60 pictures 16,683 is all there is, and from 12,500 on a late picture costs a step of smoothing. PCSX2 says almost nothing here: its VU1 takes no time |
| `edge smoothing ... fewer samples` | How often a step went down, how often up again, and pictures that had one sample although more were asked for |
| `memory: phase` | At each change of phase: free, the largest block, the pool by owner, and what is still open from **earlier missions**. Land or mip storage there is a leak; the disc's shelves may stay |
| `memory: mission N took` | At a mission's end: its least free memory, the pool's peak, the pressure, trims. `tools/mission_memory.py` makes a table of any number of logs |
| `render stages` | Model bounds accepted, whole chains left out near the camera, post buffers borrowed |
| `stage work` | Material quadwords left out, tiles of empty groups skipped, shared cells, colours shared by puffs |
| `land hides` | Pictures with walls about, walls, tiles asked for and tiles left out |

`XA starvation` gives the **window's** worst value, not a total. A missing or cut
heartbeat is unknown, not zero.

## Changing it

Run `python3 tools/tests/ps2_runtime_regression.py`. In the game, alternate a map
with cliffs, a city, the menu, a movie and a map without layers, with a restart,
packs, smoothing and a fast turn. Deferred owners must drain and the lowest free
amount must settle. Do not trade missed blanks for a better average.
