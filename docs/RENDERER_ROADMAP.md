# The renderer's stages, S to AJ

**1 January 2027.** All of them are finished: each is built in, or measured and closed because there is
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

## Next

1. **The retail console.** Everything above is an estimate until then. After larger changes to the flight's code, count and
   order again ([BUILDING.md](BUILDING.md#the-profile)): by these estimates it was worth about as much as all stages together. `make -f Makefile.native CONSOLE=1 RETAIL_LOG=1`
   writes the log on a writable device. Read `missed physical vblanks`, `emotion clock` and the flight times.
2. What the time left is spent on is the owner's choice. At 2× smoothing the GS has room for more than the EE has.
