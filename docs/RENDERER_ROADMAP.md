# The renderer's stages, S to AJ

**1 January 2027.** (The second plan, phases 2 to 5: [below](#the-second-plan-phases-2-to-5).) All of them are finished: each is built in, or measured and closed because there is
nothing left for it to gain. None has a switch any more. The plan as it was, its trials and their
measurements are in this file at `c2e13f0`. The rules for changing any of it are in the
[contract](RENDER_CONTRACT.md).

The goal stays a steady **30 pictures a second at 4× view distance on a retail PS2**, with 60 where
there is time for it.

## What it gained

All figures compare `c2e13f0` with every trial on (stages 8191, policy 255, the way the owner has always
flown it) against the finished tree. **They are estimates and counts from a PC and PCSX2. Nothing here has run on
a real console yet.**

### The EE, a tick of the flight

Two pictures (60 a second) and the game's own step, `tools/tests/flight_cost.py`, budget 33.4 ms. 480
lines, 2× smoothing, 4× distance, shafts, clouds.

| | Before | Now | | Time left, before and now |
|---|---:|---:|---:|---:|
| City (mission 8), field 6000 | 23.7 ms | 21.6 ms | -9 % | 9.7, **11.8 ms** |
| City, field 6600 | 29.5 ms | 25.3 ms | -14 % | 3.9, **8.1 ms** |
| Canyon (mission 6), field 6180 | 18.4 ms | 17.2 ms | -7 % | 15.0, **16.2 ms** |
| Canyon, field 6600 | 14.3 ms | 13.4 ms | -6 % | 19.1, **20.0 ms** |

Averages of eight orders in which the program can be linked (`--orders 8`): where code and tables lie in the caches
moves a single figure by up to 0.7 ms either way. The model knows nothing of waits for VU1, the GS or the DMA.

**On top of that, where the code lies.** The compiler's counts and the order of the functions were of 24 December, and
both had lost their point. Counted again over eight scripted runs, ordered again. Misses of the EE's instruction
cache a picture, as the shipped console builds lie in memory (`code_layout.py`):

| | Before | Now | At 40 cycles a miss |
|---|---:|---:|---:|
| City, fields 6000 and 6600 | 25,460, 23,896 | 13,218, 13,332 | -1.7, -1.4 ms a picture |
| Canyon, fields 6180 and 6600 | 18,775, 16,238 | 10,681, 9,395 | -1.1, -0.9 ms a picture |

The two tables are two models. The first takes the code as a PC's compiler lays it, so the gains do not simply add up.

### Everything else

| | Before | Now |
|---|---:|---:|
| Free EE memory in the city | 4.48 MB | **7.51 MB** |
| Quadwords sent a picture, city | 14,570 | 11,460 (-21 %) |
| the same, canyon, river | 6,010, 5,550 | 4,610, 4,100 (-23 %, -26 %) |
| VU1 calls for the ground a tick, city and canyon | 76, 36 | 51, 26 |
| Draws without smaller levels in the city's first seconds | 399 | 337 |
| GS, lower bound a field, city | 1.6 to 1.9 ms | the same |
| Lines of renderer, tests and tools | | 1,900 fewer |

The GS is not what limits the picture at 2×: its lower bound is a tenth of a field.

### The pictures

Seven scenes of the harness, 33 fields each side, in PCSX2: canyon, river, mesa, turn, dive and fire are **the
same in every pixel and all of VRAM**. So is the game's memory but for two places that follow how the disc and the sound
chip keep up with a build: the frame counter of the radio portrait's film (`800C57E0`, one frame apart) and the sound
driver's table of voices (`800C5830`). One build run twice is the same to the last byte. The city differs in 0.07 % of its pixels, all but a handful by one step of
31. GS dumps say why (`gs_cost.py --prims`): both builds draw the same primitives, but opaque tiles that share a
VU1 call with fading ones go through the blend, whose full weight is 127/128. Giving them calls of their own is exact
and costs 0.5 to 0.8 ms a tick there, so they share. What is left are single pixels where tiles of two tables meet,
which are drawn in another order.

## Stage by stage

| Stage | What is built in |
|---|---|
| S, eviction | The price of a slot (its uses, what it took to read back) chooses the victim |
| T, levels | Batches wholly near the camera leave their chain of levels out |
| U, prediction; AJ, profiles | The first levels are made for the ground round the map's start, then for what draws went without most. The map itself is the profile, so there is no file to go stale |
| V, clusters | A tile's words go to VU1 by reference, several tiles in one call; VU1 adds each tile's vertex base. Empty groups of eight columns are skipped (361,748 tiles in the canyon run) |
| W, terrain detail | Cliffs are kept as planes of 16 bytes instead of faces of 40; whole and empty cells are remembered |
| X, occlusion; AF, horizon | One thing now, `land_hide.h`: 128 columns keep how high the near land stands, and far tiles wholly behind it are not picked |
| Y, GS memory | One layout with small staging. Bloom and shafts borrow the accumulation buffer, so they cost no texture slots |
| Z, sampling | Puffs share their colour; large ones are octagons round what their texture shows |
| AA, scheduler | Work that can wait fills the wait for the blank: mip cells are made in it, and the land's bake gets half of what the last picture waited, between two bounds |
| AB, borrowed tiles | Clean GS tiles are kept on loan while something reads them back, and given up under pressure |
| AC, traces | Test and logging builds record a sample of the levels' traffic, `emotion_trace.py` replays it. The console build has none of it |
| AD, material tables | 16 materials a table instead of 8; neighbouring tables are aligned, and only the quadwords that changed are sent |
| AE, paired views | One store of varied tiles for both pictures of a tick, made once |
| AG, replay | The passes of EDGE SMOOTHING replay one chain with only its offsets changed |
| AH, equal levels | Nothing: see below |
| AI, borrowed memory | The movie player takes its 1 MB only while a movie plays, and the near ground's quads lost 720 KB of room that nothing used |

## What was measured and closed

A part is closed when a count says that there is nothing for it to save.

* **Partial chains of levels (T).** 92 of 12,018 batches lie at one distance, and the GS has no way to skip a level
  within a batch.
* **Predicting with the camera (U).** In flight no draw goes without its levels (0 pending, 0 evictions in every window after
  the first). There is nothing to predict.
* **Fewer faces far off (W).** A wall of the far land counts from 512 units, 1.3 pixels at the horizon. There is no
  projected error left to coarsen by.
* **Clouds at half size (Z).** Two buffers of some 84 pages. The buffer that could lend them is in use between the
  smoothing passes, and fill is not the limit.
* **One walk for both pictures (AE).** 0.06 ms a tick, for two cameras in one loop.
* **A second, shorter chain for the replay (AG).** In steady flight a picture uploads no textures, so a replay has nothing to
  leave out.
* **Sharing equal levels (AH).** 54 chains compared, no two equal.
* **More GS room (Y).** No picture lacks a page. Noted for later: the lower half-pages of four buffers, 160 KB, hold nothing.

**Hidden land** depends on where one flies. Low in a valley of mission 1 it leaves out 85 % of the far tiles asked for
(140,377 of 165,785) and saves 0.5 ms a tick, among mission 18's plateaus 26 % and 1.4 ms. Over the city, in the canyon and above the river it
has found nothing to hide. With and without it the pictures are the same but for up to 12 pixels: pinholes along the seams
of near tiles, where a sliver of far ground showed through and now the haze behind it does. `render_dense.c` shoots rays at
243,000 hidden tiles of random land and hits none of them.

## The second plan: phases 2 to 5

Drawn up by the owner and the other assistant. Every row was held against the code on 1 January 2027: built, built
now, or closed with the number that closed it. Times are a tick (33.4 ms) in the models of
[RENDER_STUDY.md](RENDER_STUDY.md), not a console's.

### Phase 2, the Emotion Engine

| Row | State |
|---|---|
| Emotion Clock: use idle time | **built now.** The longest idle time was the wait for the GS before each flip: 9.7 ms in the dense city. It is gone, the flip stands in the DMA queue. What waits remain are counted, and the Clock's jobs run in them. Since 2 January it also says who gives way when a picture is late: a step of smoothing if VU1 and GS were busy, the picture between if the EE was ([rules](RENDER_CONTRACT.md)); map levels take more of a tick that has time and less of one that has none |
| Predictive mip generation | built (U, AJ): the ground round the start, then what draws went without |
| Texture prefetch by camera | closed (U): in flight 0 draws go without, 0 evictions |
| Geometry shared by the two pictures | **built now**: near and far tiles, far land and cliffs are picked once for both cameras, and a batch's materials are kept. EE -2.2 ms a tick in the dense city, about -1 elsewhere ([figures](RENDER_STUDY.md#the-night-after-one-ground-for-both-pictures-p3)). One *packet* for both would give 1.8 ms more in the city, 0.4 in a canyon, and is left: origins on VU1, and textures that two pictures own |
| Material clustering | tables of 16, aligned, trimmed (AD). Closed now: each tile's quads sorted by material make 22 % fewer changes in the city and save 0.03 to 0.27 ms of VU1, which waits for the EE anyway. Of two quads equally deep another one wins then (up to 38 pixels a picture there): on a map with markings on its ground that could be the wrong one |
| Replay compression | built (AG): one chain, only the offsets change. Nothing else to leave out |
| Borrowed memory | built (AB, AI) |

### Phase 3, geometry

| Row | State |
|---|---|
| Clusters of 16, 32, 64 vertices | built (V), up to 256 corners a call, and since now VU1 runs through a cluster without a break |
| Bounding volumes in levels | built: groups of eight columns, tiles by ball, quads on VU1 |
| Error in pixels; detail that adapts | built: levels by distance, the far land by pixels. Closed for cliffs (W): 1.3 pixels at the horizon |
| Occlusion by the land itself | built (X, AF). **Buildings closed now**: the 16 largest walls in a small depth buffer hide nothing in six of seven city pictures |
| Visibility in fast turns | closed (U): nothing is missing in a turn |
| Geometry kept from tick to tick | built: models, cliffs, varied tiles. The packets are not: see the two pictures above |
| The same on VU1 | **built now**: the ground's program overlaps its loops, 16.6 to 10.6 ms in the dense city |

### Phase 4, memory

| Row | State |
|---|---|
| Give back what a mission no longer needs | built: owners let go when the map changes, a stale handle is refused |
| Caches that grow and shrink; sizes by pressure | built: four levels, shelves at all, half, a quarter, none |
| Memory passed between passes that exclude each other | built (Y, AI) |
| Lifetimes across missions | **built now**: each region knows its mission; the log names what an earlier one left open |
| Fragmentation | **watched now**, in the log at each change of phase. From the menu to a mission's start the largest block was 98 % or more of what is free, in flight 78 %: 5.8 MB at the least. Nothing to cure |
| Budgets by mission | **`tools/mission_memory.py`, new,** makes the table from logs. Fixed budgets are not built: the pressure levels do it with what is really there, and the fullest mission measured leaves 7.3 MB |

Still never taken back: what a DMA reads, a replay's packets, the game's own state.

### Phase 5, what the time could buy

Nothing of this is built. **First a console has to confirm the time.** By the models the EE has 14 ms a tick left in
the dense city (6 in a fight there, in a flight's first seconds) and 16 to 24 elsewhere. The chain of VU1 and GS has 18 there and 24 or more elsewhere, at 2X smoothing. Prices are worked out from
what such work costs here today (a full screen of blended texture 0.25 ms of GS, a corner on VU1 20 cycles, a drawn
quad 62 to 75), for two pictures a tick and 2X smoothing. They are for choosing, not for promising.

| Wish | How, on this machine | Price a tick | Worth |
|---|---|---|---|
| Atmospheric scattering | The haze already warms toward the sun on the far land. The same for the ground in front of it: a glow in four slices of depth over the picture | GS 2 to 4 ms | high |
| Cloud light | Puffs have a lit and a shaded colour. Add how much cloud lies between a puff and the sun, worked out when a cloud is made | EE under 0.3 ms | high |
| Contact shadows on the ground | Darkened corners at the foot of cliffs and buildings, baked into the tiles' colours as the map loads | none in flight; a little loading | high |
| Water | A strip of sun glint over each water quad: 50 to 300 quads. A real reflection is the whole ground again: only where the game itself has one | VU1 0.2 ms, GS 0.5. (Reflection: 5 ms and up) | high |
| The aircraft's shadow on itself | A few balls for hull and wings, asked from each corner toward the sun, the player's aircraft only | EE 0.2 to 0.5 ms | middle |
| Sharper ground at flat angles | The GS has no such filter. Levels chosen sharper by slope cost nothing and shimmer; two lookups along the slope are a second strip a quad | VU1 2 to 3 ms, GS 1 | middle |
| Smoother silhouettes | **built, 2 January**: 4X in bands ([P2](RENDER_STUDY.md#2-january-2027-smoothing-in-bands-p2)) | dense city 33.0 to 22.5 ms of chain at 4X: it fits | done |
| Cockpit in higher resolution | New pictures through the texture pack; the drawing is at full resolution already | 1 or 2 of the GS's texture slots | needs the art |
| Exhaust and heat | A piece of the picture behind the nozzle copied and drawn again through a wavering grid | EE 0.1 ms, GS 0.2 | high |
| More objects to be seen | Their draw distance: a model is 0.05 to 0.2 ms of EE, most of it its matrices and lights | by number: 20 more, 2 to 3 ms | middle |

The cheapest three with the most to see: contact shadows, cloud light, the heat behind the engines.

## Next

1. **The retail console.** Everything above is an estimate until then. After larger changes to the flight's code, count and
   order again ([BUILDING.md](BUILDING.md#the-profile)): by these estimates it was worth about as much as all stages together. `make -f Makefile.native CONSOLE=1 RETAIL_LOG=1`
   writes the log on a writable device. Read `missed physical vblanks`, `emotion clock` and the flight times.
2. What the time left is spent on is the owner's choice: phase 5 above, or 60 pictures in more places.
