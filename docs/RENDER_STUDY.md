# What the renderer waits for, and what could still be taken away

1 January 2027, at a954107. Three questions: which part of EE, DMA, VU1 and GS
takes longest; what a fresh audit finds; and what the last twenty years of
rendering work offers this machine. Nothing has run on a console.

## What has become of it, the same evening

P1 and P4 are built, P5 is closed. Two things in this study were wrong; both are put
right here and below.

| ms a tick, 2X | Chain, before and now | VU1, before and now | EE stood still, before and now | The whole tick, before and now |
|---|---:|---:|---:|---:|
| City, 6600 | 21.3, **15.4** | 16.6, **10.6** | 9.7, **0.0** | 26.3, **19.0** |
| City in a fight, 6000 | 15.3, **11.5** | 10.9, **7.0** | 5.9, **0.0** | 30.3, **27.3** (1) |
| Canyon, 6180 | 8.5, **7.0** | 5.8, **4.3** | 0.0, 0.0 | 17.4, **17.1** |
| Mesa, 6500 | 8.3, **7.0** | 5.5, **4.3** | 0.7, **0.0** | 11.8, **11.1** |
| Dive, 6700 | 10.5, **9.0** | 5.9, **4.3** | not measured, 0.0 | not measured, 14.8 |

(1) 3.6 of it are a flight's first mip levels.

- **The wait was not where this study put it.** It blamed `gsb_world_begin`, which waits
  for the last pass of the world before. That wait cost nothing: `gsb_present` had
  already stood until the GS was done, with every picture, to flip. So a second `s_world` alone would have
  changed nothing. Now the flip itself waits, in the DMA queue, and the EE goes on. The
  second place for a kept world came with it, since now it is needed.
- **P5 does not pay.** The 30 % were of triangles in groups of eight. Asked tile by tile, as the game
  would have to, the walls hide 45 % in the one picture that stands close behind a wall (6600), and **nothing in
  six others** (5900, 6000, 6301, 6500, 6700, 6900), not even with every wall of the city as an occluder.
- **P4 gained more than assumed**: `vu1_far` at 0.53 of its cycles, not 0.6.
- **P3 was mostly in the plan already**: stage AE, paired views, of the [roadmap](RENDERER_ROADMAP.md),
  whose single walk for both cameras was measured there at 0.06 ms a tick. What is left of P3 is one
  *packet* for both. Counted since: 97 to 99 % of the tiles are in both pictures of a tick, in the same order.
  [Built the night after, in part: see below.]
- With 4X the chain is 30.5 ms in the city at 6600 (was 42.4), 22.8 at 6000 (was 30.5). That runs everywhere we
  measured but low in the dense city, where a third of the pictures would still miss their blank. P2 is what
  would close that.

**The EE is now the longest link in every scene**, by a third in the dense city and by twice elsewhere.

## 2 January 2027: smoothing in bands (P2)

Built, for 2X and 4X ([how](RENDER_CONTRACT.md), "A world that is drawn in bands"). ms a tick, two pictures,
means of 24 ticks; before is dff478c:

| | Chain, before and now | VU1, before and now | Pictures behind, of 144 |
|---|---:|---:|---:|
| City 6600, 2X | 16.6, **13.3** | 10.9, **8.3** | 0, 0 |
| City 6600, 4X | 33.0, **22.5** | 21.7, **13.5** | 47, **0** |
| City in a fight 6000, 2X | 12.8, **10.3** | 7.3, **5.7** | 0, 0 |
| City in a fight 6000, 4X | 25.3, **18.3** | 14.5, **10.1** | 0, 0 |
| Canyon 6180, 2X | 8.1, **7.5** | 4.3, **3.9** | 0, 0 |
| Canyon 6180, 4X | 15.9, **14.8** | 8.6, **7.9** | 0, 0 |
| Mesa 6500, 4X | 15.9, **15.1** | 8.7, **8.3** | 0, 0 |

- **4X runs in the dense city now.** With it every scene we have a dump of keeps its blanks, by the model.
- **Outside the city the GS is the longer half at 4X**: 9 to 10 ms of a chain of 15. Bands save VU1's time, so there is
  little left to save there.
- **The plan promised 27 for the densest picture; it is 24.9** (37.5 before). Clusters end where a tile reaches other bands
  than the one before; that is worth 0.8 of it.
- **The EE pays**: 0.4 to 0.8 ms a tick by its instructions, for asking 2,600 tiles which bands they reach. By the
  model with cache misses it is 0.7 to 1.8.
- **New counts and a new order of the code** the same night: misses of the instruction cache a picture, city 21,849 to 11,172
  and 16,838 to 10,674, canyon 18,163 to 9,985 and 14,771 to 9,199. At 40 cycles a miss that is 1.5 to 2.9 ms a tick, which
  none of the EE figures here hold, and two days of changes had cost it.
- **The harness had left something out**: the packets that average the samples. All "before" figures above have them,
  the ones further up do not (1 to 2 ms a tick at 4X).
- The pictures are the same: in 7 scenes 2X gives the same pixels or differs in up to 900 of 307,200 by one step of 31,
  4X in up to 1,500. One thing looks better than before: the heat behind the engines now bends each sample's own picture.
  It used to read the target, a mix of the samples drawn until then.

### Where the time goes now, and what is left

A tick has 33.4 ms, and the EE and the chain of DMA, VU1 and GS work side by side. By the models:

| ms a tick | EE | Chain at 2X | Chain at 4X | The chain's longer half |
|---|---:|---:|---:|---|
| City, 6600 | 18.6 | 13.3 | 22.5 | VU1 |
| City in a fight, 6000 | 21.0 | 10.3 | 18.3 | even |
| Canyon, 6180 | 17.1 | 7.5 | 14.8 | GS |
| Mesa, 6500 | 11.6 | 7.7 | 15.1 | GS |

The EE's 19.5 in the densest city: ground 8.7 (writing its packets 4.5, picking 3.5), the packets' frame and GS state 2.7,
models and polygons 1.7, clouds 1.0, copies of memory 1.0 (half of it the game's RAM put aside for the picture between),
projection 0.8, all else 3.6. VU0 does next to nothing.

Eight things could still be done. The first five were tried the same day; three of the five promises were too high:

| # | What | Promised | Measured | |
|---|---|---|---|---|
| Q1 | VU0 picks the ground | EE 2 to 3 | **at most 0.9** of it is arithmetic; the rest waits for memory or decides, and VU0 can do neither | built for the largest part, which bands a tile reaches (`band_sides`): 24 operations of VU0 instead of some 15 a line on the FPU |
| Q2 | Quads by direction: lists without those that face away, for 16 directions and 7 slopes a model | VU1 0.9 at 2X, 1.3 at 4X | chain 0.3 and 0.45; **EE 0.5 to 0.8 more** | taken out again. 17.7 of 24.6 % were found, but a quad that faces away has cost VU1 only some 18 cycles since P4, not 77 |
| Q3 | Far land with each strip's own heights | VU1 0.3 and 1.0 | 0.05 and 0.15 by the heights; with long strips halved where they reach several bands **0.16 and 0.44** | built (`fl_heights`, `band_strip`). A strip that runs away from the eye crosses the bands whatever its heights are |
| Q4 | The last sample straight into the picture | GS 0.5 | **0.5 to 0.6** of the chain | built, but for 4X with GROUND DETAIL: four places with both contexts' FRAME find no room in VU1's memory |
| Q5 | What the picture between must not change, kept and put back cheaper | EE 0.3 | by count **about 0.5**: 75 KB there and back by DMA, past the cache (`block_copy.c`) | built. Only a console can show it |
| Q6 | Bands skipped by the DMA, not by VU1 | at most 1.0 at 2X and 2.0 at 4X, with every byte on the bus for free | | no |
| Q7 | The depth buffer not cleared, each picture in its own slice of depth | GS 0.5 to 1.0 | | no: depth has 16 bits |
| Q8 | One packet for both pictures of a tick | EE 1.8 in the city, 0.4 elsewhere | | no, as before |

The densest picture's chain (city 6600), ms a tick, this morning and now:

| | 2X | 4X |
|---|---:|---:|
| GROUND DETAIL on (the benchmark's setting, and the owner's) | 15.0, **14.4** | 25.0, **24.6** |
| GROUND DETAIL off (the game's default) | about 13.4, **12.7** | about 22, **21.1** |
| Canyon 6180, on | 7.8, **7.3** | 15.3, 15.3 |
| Canyon 6180, off | 7.3, **6.7** | 14.3, **13.8** |

With new counts and a new order of the code once more, misses of the instruction cache a picture: city 20,798 to 11,458 and
17,929 to 11,112, canyon 19,299 to 9,994 and 16,192 to 9,366. One day's work undoes an order.

GROUND DETAIL costs 1.7 ms of chain at 2X and 3.5 at 4X there, more than anything left on this list could save.

None of it is needed to hold 60 pictures a second in these scenes, by the models. What a console says comes first: it
may put a bill on the table that no model has.

### The night after: one ground for both pictures (P3)

Built, in the EE's half. The picture between picks the near tiles, the far tiles, the far land and its cliffs for
both cameras, and works out both sets of places; the tick's own picture takes the lists. And a batch's materials are
kept whole instead of put together 51 times a tick.

| EE, ms a tick | Before | Now | |
|---|---:|---:|---:|
| City, 6600 | 19.4 | **17.2** | -11 % |
| City in a fight, 6000 | 20.7 | **19.3** | -7 % |
| Canyon, 6180 | 17.0 | **15.9** | -6 % |
| Gorge, 6600 | 12.5 | **11.5** | -8 % |
| Mesa, 6500 | 11.8 | **10.9** | -8 % |
| River, 6700 | 12.3 | **11.3** | -8 % |
| Dive, 6700 | 14.5 | **13.6** | -6 % |
| A hard turn, 6800 | 9.3 | **9.0** | -3 % |
| Explosions, 7300 | 10.4 | **10.0** | -4 % |

VU1 pays 0.0 to 0.2 ms for tiles at the edge that only the other camera sees.

- **The figures before this are a little wrong.** The host's flight never prepared the map's mip levels, as a mission's
  load does, and so took the slow way for pages that have none. The "before" above is measured anew; the
  EE columns further down are not, and the city in a fight loses its 3.6 ms of "first mip levels" for that reason.
- **The estimate of 5 ms in the city was too high**, by what it counted twice: a tile's packet is cheap (1.5 ms a tick
  for all tiles of both pictures). Dear was what stood around it: picking, and materials.
- **What one *packet* for both would still give**: at most 1.8 ms in the dense city, 0.4 in the canyon. It needs the origins
  on VU1, a CALL into the other picture's packets, and materials and palettes that stay where they are for both. Not built:
  the EE has 14 ms to spare in the city now, and the price is a second owner for every texture slot.
- **The code's order in memory was worth as much again, and none of the figures above hold it.** A day of changes had undone
  the order of 16:15: misses of the instruction cache a picture, `code_layout.py`'s model, with new counts and a new
  order: city 19,416 to 9,827 and 16,095 to 9,026, canyon 15,862 to 8,846 and 14,023 to 8,382. At the 40 cycles a miss
  that the rest of this study reckons with, 1.5 to 2.6 ms a tick. PCSX2 has no such cache: only a console can show it.
- **Two quads equally deep**, one in either fog band, change places when the band's edge goes between them. The
  tick's own picture now has the edge where the one before had it, so such a flicker stays for two pictures
  instead of one, and comes half as often (seen once: a strip 2 x 14 pixels in the gorge).

What follows is the study as it was written in the morning, at a954107, but for the notes in brackets.

## The answer

- **The ground is the bill, on both sides.** In the dense city it is 12 of the
  EE's 21.5 ms a tick, and nearly all of VU1's work.
- **VU1 is the longest link in the dense city**, not the EE: 16.6 ms of work in a
  chain of 21.3, against 20.2 on the EE. Everywhere else the EE is, by half as
  much again or twice.
- **The GS is never the limit**: 2.6 to 5.5 ms of a tick's 33.4 (a lower bound;
  page breaks and palette loads are not in it). Techniques that save pixels buy
  nothing here. Techniques that spend pixels to save vertices do.
- **In the city a third of VU1's work on the world ends in no pixel that is seen.**
  In canyons it is 5 to 18 %.
- **EDGE SMOOTHING 4X costs 42 ms in the dense city** and cannot run there. Drawn
  another way (P2) it would take 27.

SPEED_IDEAS.md said the near and far tiles cost VU1 2.0 ms a picture and that
nothing waits for it. That was one pass of one picture. There are two pictures a
tick and two passes each.

## The benchmark

`tools/tests/chain_cost.py` flies on from a RAM dump, writes down every DMA
chain with its data, and runs it through a VIF1 that unpacks, a VU1 that executes
our own microprograms instruction by instruction with their stalls, and the GS
model of `harness/gs_cost.py`, all on one clock. The EE's time up to each chain is
valgrind's, with the rule of `flight_cost.py` (40 cycles a miss).

ms a tick (two pictures), 24 ticks each, EDGE SMOOTHING 2X:

| Scene | EE | Chain | DMA | VIF1 | VU1 | GS | VU1 work that is seen |
|---|---|---|---|---|---|---|---|
| City, 6600 | 20.2 | **21.3** | 1.4 | 0.9 | 16.6 | 4.8 | 65 % |
| City in a fight, 6000 | **28.3** (1) | 15.3 | 0.9 | 0.7 | 10.9 | 4.8 | 68 % |
| Canyon, 6180 | **17.2** | 8.5 | 0.5 | 0.3 | 5.8 | 3.2 | 93 % |
| Gorge, 6600 | **12.6** | 8.1 | 0.4 | 0.3 | 5.7 | 2.9 | 95 % |
| Explosions, 7300 | **10.6** | 5.9 | 0.3 | 0.2 | 4.1 | 2.6 | 92 % |
| River, 6700 | **12.4** | 8.2 | 0.4 | 0.3 | 5.8 | 3.8 | 82 % |
| Mesa, 6500 | **11.9** | 8.3 | 0.4 | 0.2 | 5.5 | 3.9 | 83 % |
| A hard turn, 6800 | **9.4** | 5.3 | 0.2 | 0.2 | 3.6 | 2.9 | 90 % |
| A dive into an explosion, 6700 | **14.8** | 10.5 | 0.5 | 0.3 | 5.9 | 5.5 | 88 % |

(1) 3.6 of it are mip levels worked out in a flight's first seconds: a dump begins
with none.

The chain is not the sum of its parts: DMA and unpacking run beside VU1, and the GS
draws while VU1 works. It is the time from the list's start to the last pixel.
VU1 stands still for 4.2 ms of the city's 21.3, mostly while VIF1 unpacks.

With 4X: city 42.4 and 30.5, canyon 16.8, the others 10.6 to 20.2.

### Where the EE's time goes

| ms a tick | City, 6600 | City, 6000 | Canyon, 6180 |
|---|---|---|---|
| Ground: which tiles | 6.1 | 4.0 | 2.8 |
| Ground: their packets | 5.9 | 4.2 | 1.6 |
| Sprites, HUD, effects | 3.0 | 4.4 | 5.2 |
| Models | 0.6 | 3.3 | 3.6 |
| Textures, palettes | 1.5 | 1.8 | 0.9 |
| Clouds and sky | 1.3 | 0.8 | 0.2 |
| The game's own step, and the rest | 3.1 | 4.1 | 3.3 |
| Mip levels (start of a flight) | 0 | 3.6 | 0 |
| All (40 ticks) | 21.5 | 26.1 | 17.6 |

`vuf_batch`, which writes the tiles' packets, is the longest function of all: 4.1 ms.

### Where VU1's time goes (city, 6600)

| | ms | What it does |
|---|---|---|
| Near and far tiles (`vu1_far`) | 12.9 | 23,800 corners at 50 cycles; 12,700 quads looked at, at 77; 7,600 of them written, at 208 |
| Cliffs | 1.7 | |
| Far land | 1.2 | |
| Ground that is cut | 0.8 | |

Of 100 quads that VU1 looks at, 40 are dropped there: 20 lie outside the picture, 21
face away (some do both).

### On a television's clock

A picture that is done waits for the blank, and the next one's chains wait for it.
With that in the model the dense city falls **11 pictures behind in 142** at 2X; on
the console the game answers by leaving the smoothing out for a second or more. The
cause is not too much work but one wait: [not the one named here in the morning,
`gsb_world_begin`'s, but the flip's: see above] the EE stands until the GS is done.
Without that wait it is 0 in 144.

### How far to trust it

- VU1's model against PCSX2: 18.0 thousand triangles a picture against 18.8 in a GS
  dump of the same flight (other buttons, another HUD width). `vu_model_test.py` checks its
  stalls, its kicks and its watch over memory on a program made for that.
- Left out: EE and DMA in each other's way on the bus, GS page breaks, CLUT loads.
  All of them make a PS2 slower. The GS could take half as long again
  and still be nowhere near the limit.
- No figure for split screen: a dump does not hold the second player's models.

## What to do, in order

Each row was tried in the model, or measured as far as the last column says.

| # | What | From | Gain a tick | Work | How sure |
|---|---|---|---|---|---|
| **P1, built** | **Two kept worlds.** [As a flip that waits in the queue: see above.] The EE begins a world while the last one is still being replayed | triple buffering, frames in flight | city: EE waits 9 to 1.5 ms; 11 pictures behind become 1 | small: a second `s_world`, its buffers are there | modelled |
| **P2, built** | **Smoothing by kicks, in bands.** [See above for what it gave.] The screen in N bands; each band draws only the tiles that reach it, and VU1 gives every finished packet to the GS N times, each with its own offset and buffer | Xbox 360 predicated tiling [1, 2]; multipass kicks [3, 4] | city 2X: chain 21.3 to 16.3. **4X: 42.4 to 27.3.** Canyon 4X 16.8 to 11.7. At 2X also 40 pages of GS memory (320 KB) back | large | modelled with the real packets |
| **P3, built** (the EE's half) | **One ground for both pictures of a tick.** [See above for what it gave.] The list is built once for both cameras; only the camera's constants differ | VR's single-pass stereo [5] | EE: city about 5, canyon 1.7 | large: a tile's origin moves from the EE to VU1 | 89 % of what one picture reads in place the other reads too; the gain is an estimate |
| **P4, built** | **`vu1_far` again**: depth, fog and fade once a corner instead of once a quad's corner; its loops overlapped by `vu_loop.py` | meshlets [6]; modulo scheduling | city: VU1 16.6 to 11.5; with P2 chain 12.9 (4X: 22.5) | medium | a program at 0.6 of today's cycles assumed; its operations allow about 0.5 |
| **P5, closed** | **The 16 nearest big walls hide the city.** [They do not: see above.] A 40 x 30 depth buffer on the EE, tiles asked before their packets are made | Rainbow Six Siege's best occluders [7]; masked occlusion culling [8] | city 6600: 30 % of the triangles gone, 6000: 10 %. EE and VU1 both | medium, some 0.3 ms of EE | tried on the real triangles in groups of eight; canyon 1 %: a thing for cities |
| **P6** | **Dither that alternates.** Every second picture with the complementary matrix: the eye sees the average | spatiotemporal blue noise [9] | no time. Error of a pixel over two pictures 3.4 to 1.9 of 255 | tiny (one register) | computed; needs eyes on a television, and only worth it at 60 pictures |
| P7 | VIF1 unpacks while VU1 runs (two halves of its memory) | on the list since 2002 [SPEED_IDEAS 3] | city at most 1.7, canyon 0.5 | medium, fights P4 for memory | upper bound, modelled |

`chain_cost.py --fence` and `--plan N` show the old wait and P2 again; P3's share and
P5's walls were measured in changed copies that were not kept.

P2 is built too, since 2 January.

**P2 in detail.** EDGE SMOOTHING sends the whole world through VU1 again for every
sample, and the second run computes the same corners: only `XYOFFSET` differs. A
packet that VU1 has finished could go to the GS twice. The reason it does not is
memory: each sample needs its own colour and depth, and there is room for one depth
buffer. That was the Xbox 360's problem with multisampling in 10 MB, and its answer
was to draw the picture in bands. Half the screen with two samples is as large as
the whole screen with one. So: band 1 with sample 1 and 2, average; band 2 with
both, average. The depth buffer stays as it is; the third buffer W halves.

- Between the kicks goes a packet of five quadwords: `FRAME`, `ZBUF`, `XYOFFSET`,
  `SCISSOR`. Kicking a packet again with other state is an old PS2 habit for a
  second texture [3, 4]. For samples in bands we found no trace of it on a PS2,
  which is not proof that nobody did it.
- A tile that reaches two bands is transformed twice. In the city that is 31 %
  more, where today's second pass is 100 %. Clusters sorted by band would bring it down further.
- The bands end where GS pages end: 256 rows and 224, or three of 128 and one of 96.
  With that, two halves of a depth buffer are exactly as large as one.
- The HUD and the post effects are drawn over the average, as today.
- Two passes that are averaged once lose less than today's running average in
  16-bit W.

**P3 in detail.** FRAME RATE 60 draws two pictures a tick from two poses that are
both known when the tick begins. That is a headset's problem: two nearly equal
views. The view of both together picks the tiles (11 % more than one alone; those
only one of them needs can hang on its own list, so that VU1 does not pay).
The margin that settled N3 in SPEED_IDEAS.md is not needed, because nothing has to
be guessed. What stands in the way: a tile's origin comes out of the EE already
turned into the camera's axes. VU1 would have to do that, some ten cycles a tile.

## Looked at, and not for us

| Technique | Why not |
|---|---|
| Checkerboard rendering [7], variable rate shading, upsampling in time | They save pixels. The GS has 28 ms to spare |
| Visibility buffer, deferred texturing | The same, and they need shaders |
| Amortized supersampling [10], TAA | Needs reprojection for every pixel; without it, ghosts. Our cheap relative, one sample a picture in turn, shimmers by half a pixel at 30 Hz |
| The far field drawn once for both pictures [11] | The relative of N6, which looked wrong on the television. Turning it is exact for far land, but it needs 80 more pages of GS memory |
| Quads sorted by where they face, as in Assassin's Creed Unity [12] | 2,100 of 12,700 quads in the city, 885 of 3,000 in the canyon would never reach VU1: 0.6 and 0.2 ms. P4 makes dropping them cheaper still |
| The last picture's depth read back from the GS (two-pass occlusion) | Even with a perfect depth buffer, boxes around today's clusters remove 20 % of VU1's work (city 6600), 4 and 2 %. And the read-back stops the chain |
| The horizon test of `land_hide.h` also for the cliffs | Tried: not one cliff less in five of six scenes, 0.2 ms in a valley |
| Frame graph [13] | Good for memory that changes hands. We have two such loans, by hand, and they work |
| Nanite's clusters | The ground already is clusters with levels; what is missing is P5 |

## The audit

Static analysis of all 390 files (clang's analyzer, GCC's with every warning), the
address and undefined-behaviour sanitizers on 30 flights of 400 ticks (ten places,
three settings each), and two checks for what PCSX2 cannot show.

| # | Found | State |
|---|---|---|
| A1 | `squeeze_begin` (gs_texcache.c): the squeeze's centre was never set when the HUD is not squeezed, and the leftover word is part of what ends a run of sprites. Wrong pictures: none. Runs could break for nothing | **fixed** |
| A2 | The EE stands until the GS is done (P1) | **fixed** |
| A3 | `vu1_far` tints near ground and far tiles by the same path; for the far ones, which the GS fogs, the tint is a multiplication by zero: some 30 cycles of a quad's 208 | **fixed** (P4) |
| A4 | SPEED_IDEAS.md N7 called VU1 no limit, from a figure for one pass | corrected |
| A5 | The sampler of `pcprof.c` still reads the wrong program counter | known, open |
| A6 | The PS2 toolchain is pinned by checksum, but its download address rolls. Upstream put a new archive there on 1 January, 17:26 UTC, and since then a first build from source stops at "checksum mismatch", CI's too. An installed toolchain and the finished builds are not affected | **fixed**: new checksums after a test. It will happen again: the address still rolls (twice within the hour that day) |

Came out clean:

- **Data cache.** What the EE writes stays in its cache until a line is written
  back, and a list read in place would find old words. PCSX2 has no such cache.
  `tools/tests/flight_dcache.py` keeps a second memory with only what was written
  back: 26 million blocks over nine flights, none stale. With one write-back in
  seven left out it reports 422 in two seconds of flight.
- **VU1's memory.** [The model was too kind in one point: of two writes to a register in one
  cycle the hardware forgets the lower. No program had one; a first version of the new `vu1_far` did, and PCSX2 showed it.] PCSX2 hands a kick over at once; the hardware reads it while the
  program goes on. `chain_cost.py` looks for words written over too early, by a
  program or by VIF1: none in any flight. With the waits taken out it finds 1.4
  million.
- **Sanitizers.** No access out of bounds, no use after free. Only shifts of
  negative numbers, which GCC defines.
- **Analyzers.** Some fifty reports, read one by one: limits that the analyzers could
  not see. A1 came from the sanitizers, not from them.

Not covered: split screen and the second player's memory, the disc and memory card
on a console, the IOP's module.

## Sources

1. Microsoft, [Predicated Tiling](https://learn.microsoft.com/en-us/previous-versions/windows/xna/bb464139(v=xnagamestudio.10)), XNA Game Studio
2. Lee, *Advanced Xbox 360 Graphics Techniques Using Command Buffers and Predicated Tiling*, Gamefest
3. Beyond3D, [Handing out free advice for everyone making their own PlayStation 2 game engines](https://forum.beyond3d.com/threads/handing-out-free-advice-for-everyone-making-their-own-playstation-2-game-engines.62122)
4. Beyond3D, [on multipass with VU1](https://forum.beyond3d.com/goto/post?id=1956566)
5. Unity manual, [Single-pass instanced rendering](https://docs.unity3d.com/2018.3/Documentation/Manual/SinglePassInstancing.html)
6. Kapoulkine, [Meshlet size tradeoffs](https://zeux.io/2023/01/16/meshlet-size-tradeoffs/), 2023
7. El Mansouri, [Rendering Rainbow Six Siege](https://archive.org/download/GDC2016Mansouri/GDC2016-Mansouri.pdf), GDC 2016
8. Hasselgren, Andersson, Akenine-Möller, [Masked Software Occlusion Culling](https://diglib.eg.org/items/34c47f74-1362-489e-9abc-c9f6084d541a/full), HPG 2016
9. Wolfe et al., [Spatiotemporal Blue Noise Masks](https://research.nvidia.com/publication/2022-07_spatiotemporal-blue-noise-masks), EGSR 2022
10. Yang et al., [Amortized supersampling](https://hhoppe.com/proj/supersample/), SIGGRAPH Asia 2009
11. Palandri, Green, [Hybrid Mono Rendering](https://developers.meta.com/horizon/blog/hybrid-mono-rendering-in-ue4-and-unity/), Oculus 2016; Fink et al., IEEE VR 2019
12. Haar, Aaltonen, [GPU-Driven Rendering Pipelines](https://advances.realtimerendering.com/s2015/aaltonenhaar_siggraph2015_combined_final_footer_220dpi.pdf), SIGGRAPH 2015
13. O'Donnell, [FrameGraph](https://www.slideshare.net/DICEStudio/framegraph-extensible-rendering-architecture-in-frostbite), GDC 2017
