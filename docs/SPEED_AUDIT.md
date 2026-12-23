# Where a picture's time goes, and what would take it away

Full audit of the flight, 22 December 2026, on c8eefdd. It takes the place
of the renderer-only audit of the same day and corrects it (last section).
[SPEED_IDEAS.md](SPEED_IDEAS.md) stays a reference for techniques.

**The short version.** The largest loss is not in the renderer's code: the
EE stands still while VU1 and the GS draw, and again while it waits for a
vertical blank or for the sound chip. That is 4 to 6 ms a picture before the
GS is counted, and up to 10 more in a picture that just misses a blank. It
needs no change to what is drawn, and a prototype already removes most of it
(A and B). After that the old list holds: fog palettes, VU1 calls, near
ground, the exact GTE.

## What became of it (23 December 2026)

Everything on the list is done or answered. The text below the next two
tables is the audit as it was written, for the reasons.

| | Done | By | Way back (native_batch) |
|---|---|---|---|
| A | packets queue behind VIF1's interrupt, the flip is in the blank's | `gs_core.c`, `gs_display.c` | 65536 |
| B | sound uploads are not waited for; the thread for the rest is not done (0.8 at most) | `spu2.c` | 131072 |
| 1 | palettes noted, not copied | `gs_fogpal.c` | 262144 |
| 2 | a material's page and levels found once a picture; the near ground of all bands in one list; tiles table by table with fading and whole ones in one call: 80 calls to 23, canyon 23 to 11 | `gs_vu1_far.c`, `gpu_hooks.c`, `far_vu.h` | 1048576, 4194304 |
| 3 | cut on VU1 | `vu1_clip.vsm` | 32768 |
| 4, 5 | clouds, flecks, rain: floating point, runs with one state | `view_proj.h`, `gs_polygon.c` | 524288 |
| 6 | a tile inside one band goes out whole, origins without the GTE, one sort | `far_terrain.c` | |
| 7 | the six polygon lists as plain C, each normal lit once; polygons with the state of the one before go straight to VU1's batch. Not moved to VU1: what is left is 0.9 ms with everything around it | `model_native.c`, `gs_native.c` | 2097152 |
| 8 | the faces' corners stay where they were baked: a picture names runs of them, the VIF adds the tile's place while it unpacks | `far_mesh.c`, `gs_far_mesh.c` | 256 |
| 9 | all small data and ten tables | `ac3.ld`, `ac3/scratchpad.h` | |
| 10 | an order found by annealing in a model of the EE's code cache | `tools/tests/code_layout.py`, `text_order.ld` | |
| 11 | the loops overlap: 127 to 36 cycles a vertex, 170 to 51 | `tools/vu_loop.py` | |
| 12 | `memcpy`, `memset`, `memcmp` 16 bytes at a time (`memory.S`). Not done: the far land's bake in the builder, the HUD's templates (they are parsed as they were), a profile-guided build (the host's compiler is another version than the EE's) | | |

What it is worth, by the same estimate (ms a picture, waits not counted; the
last three rows are not in `flight_cost.py`, whose cache model has neither a
scratchpad nor the EE's code):

| | City | Canyon |
|---|---|---|
| `flight_cost.py`, 63009f2 | 27.1 | 22.8 |
| 7bbcd9b (later figures: HANDOFF.md) | 14.4 | 11.1 |
| scratchpad (data misses 39,100 to 24,200 and 24,000 to 14,600) | -2.0 | -1.3 |
| code order (misses 24,600 to 16,800 and 20,400 to 15,100, at 40 cycles) | -1.1 | -0.7 |
| VU1's cliffs and far land | 4.7 to 1.1 | 3.0 to 0.6 |

**None of it is measured on a console yet.** The estimate ranks changes; it
is not a prediction of a frame rate.

### Techniques that were not on the list

- **The small data in the scratchpad.** `-G8` already put 900 variables and
  constants side by side for `$gp`. With the section linked at 7000_2500h
  they cost one cycle and never a cache line, and no source line changed.
  The ELF keeps a RAM load address; ten instructions copy it up.
- **The VIF as an adder.** Its ROW registers are added to what it unpacks
  (STMOD 1). Baked corners in 16-bit model coordinates become places
  relative to the camera on their way to VU1, without the EE.
- **One blend for a batch that is partly fading.** With alpha FFh a blended
  polygon covers to 127/128, so whole and fading tiles share a call.
- **Uncached accelerated packets, chosen at the start.** Whether the window
  at 3010_0000h beats the cache depends on how the machine merges stores.
  64 KB are written both ways at boot and the faster is taken.
- **The Z buffer's unseen lines.** Two texture slots out of 32 lines that
  the targets have and the picture does not.
- **Software pipelining for VU1** as a small tool: the operations of one
  vertex go in, the overlapped loop comes out.

### Looked at and left

| Idea | Why |
|---|---|
| The renderer's stack in the scratchpad | 0.5 / 0.3 ms in the x86's model, less on the EE, which spills less. Interrupted threads save their registers there: a deep call would write over the guest's own scratchpad without a sign |
| Variables placed against conflicts in the data cache | a cache without conflicts would miss 11 and 19 % less; the big arrays cannot all be kept apart |
| Mip levels in the spare byte of the 24-bit Z buffer (PSMT4HL/HH) | 300 KB for free on a console, but PCSX2's hardware renderer would read them out of a depth target |
| The guest's RAM mapped by the TLB so that an access needs no test | looked at again since, and it is the best idea left: [SPEED_IDEAS.md](SPEED_IDEAS.md), N1 |
| `-Os` for the game's logic | 15 % less code gone through, but as many misses in the city (9 % fewer in the canyon) and more instructions |

## What a picture costs on a console (estimate, ms)

| | City, dense | City, later | Canyon, rain | Combat, Mission 1 |
|---|---|---|---|---|
| EE: game and renderer | 28.8 | 19.4 | 23.8 | 15.1 |
| EE: sound, its waits not counted | 0.7 | 0.7 | 0.7 | 0.7 |
| EE waiting for sound round trips | 2.4 | 2.4 | 2.4 | 2.4 |
| EE waiting for VU1 | 1.8 | 3.3 | 3.0 | 2.3 |
| ... worst picture | 5.7 | 4.0 | 3.7 | 2.8 |
| EE waiting for the GS and for blanks | ? | ? | ? | ? |
| Sum, without the last | 34 | 26 | 30 | 21 |
| VU1's own work, for comparison | 6.3 | 3.3 | 3.0 | 2.3 |

A picture has 33.3 ms at 30 a second. The dense city is already over it with
no effect on screen. A full-screen explosion costs the EE next to nothing,
but the EE waits until the GS has painted it: this is the likely cause of the
slowdowns when a target blows up.

## How it was measured

- **P, PCSX2**: PC sampler and counters on timing builds, Fragile Cargo's
  city (fields 6600 to 7800) and the canyon of Ghosts of the Past (8100 to
  8700), 4x, 31/1. Real EE code, but no caches, and VU1 takes no time
  unless `vu1Instant = false` is set (docs/DEBUGGING.md).
- **C, console estimate**: `tools/tests/flight_cost.py`. The flight on the
  host under valgrind with caches of the EE's size, 40 cycles a miss. For
  ranking and for before and after.
- **VU1**: the five microprograms run cycle by cycle on the flight's real
  stream, with the units' latencies, and the pixels counted. A scratch tool,
  not in the repository.
- **Data cache**: the flight's loads and stores through a model of the
  cache, by variable. Also a scratch tool.

## The list

ms a picture, city / canyon. Effort: S an evening, M a session, L several.
"Saves" is an estimate from C unless it says measured.

| # | What | P | C | Saves | Effort | Same picture? |
|---|---|---|---|---|---|---|
| A | EE waits for VU1, the GS and the blank | up to 2.2 / 2.2 | 1.8 / 3.0 + GS | nearly all | S, prototype runs | yes, checked |
| B | EE waits for the sound chip | 2.4 / 2.4 | not in it | 1.6 measured, 0.8 more | S, prototype runs | sound: to be heard |
| 1 | Fog palettes copied for every depth band | 3.3 / 1.4 | 4.4 / 2.0 | 3.8 / 1.7 | M | yes |
| 2 | VU1 calls set up again for every band | 3.2 / 1.1 | 5.9 / 1.8 | 4.5 / 1.3 | M, after 1 | yes |
| 3 | Near ground cut up on the EE | 0.4 / 1.9 | 2.7 / 4.4 | 2.3 / 3.5 | M | better |
| 4 | Projection by the exact GTE in C | 1.3 / 2.4 | 1.7 / 2.1 | 1.3 / 1.7 | S | to a pixel |
| 5 | Rain, flecks, dots one polygon at a time | - / 2.5 | - / 2.6 | - / 2.0 | S | with 4 |
| 6 | Terrain tiles picked and filed one by one | 3.6 / 1.9 | 3.7 / 1.7 | 1.7 / 0.7 | M | yes |
| 7 | Models lit and packed on the EE | 2.9 / 4.7 | 2.0 / 2.1 | 1.4 / 1.5 | L | to a pixel |
| 8 | Cliff faces built every picture | 0.5 / 1.1 | 1.3 / 1.0 | 1.0 / 0.8 | M | to a pixel |
| 9 | 15 KB of scratchpad nearly unused | none | data misses 8.6 / 5.5 | up to 2.3 / 0.9, more with the stack | M | yes |
| 10 | Code laid out by chance | none | code misses 6.4 / 6.4 | up to 1.0 / 1.5 | S | yes |
| 11 | Two VU1 loops never scheduled | VU1 | VU1 3.3 / 1.5 | VU1: 2.2 / 1.0 | S | yes |
| 12 | Small things, below | 1.5 | 1.5 | 1 | S each | yes |

3, 4 and 5 overlap in the canyon (the same projections), and 9 overlaps
with 1 and 2 (they remove much of what misses).

### A. The EE stands still while the picture is drawn

What happens today, in order: the EE walks the picture's draw list and
builds the packet. The packet then **lies there** through the whole next
tick and the next draw passes. Only at the next vertical blank it is sent,
and the EE spins until VU1 and the GS are done. All three could work at
once; they work in turns. If the packet is larger than 16,384 quadwords
(the dense city, most of the time), its first part goes out early and the EE
waits only for the last: from 0.1 to 5.7 ms, by where the cut falls.

Then the flip: if the blank has just passed, the walk stops at its first
send until the next one, up to 10.7 ms (p95: 4 to 7 ms in both scenes).

The prototype (about 120 lines in `gs_core.c` and `gs_display.c`, not in
the repository yet):

1. The packet is sent when the walk ends.
2. Packets queue. The end of one starts the next from the DMA interrupt,
   with three buffers instead of two (256 KB more).
3. The vertical blank's interrupt changes the displayed buffer and releases
   the queue, so nothing draws into a buffer that is still on screen.

Measured in PCSX2 with VU1 timed, against c8eefdd:

| | c8eefdd | Prototype |
|---|---|---|
| Wait for VU1 at the end, city 7800 | 2.2 ms | 0.03 ms |
| Wait for VU1 at the end, canyon 8400 | 2.2 ms | 0.01 ms |
| Longest stop for a blank inside a submission | 8.8 / 10.7 ms | 0 |
| Blanks missed, city, first ten seconds | 63 | 6 |
| EE time free, more a picture (city, by window) | | 0.3, 0.9, 2.1 ms |
| EE time free, more a picture (canyon) | | 1.2, 1.5, 1.7, 2.2 ms |

RAM, VRAM and both targets are the same byte for byte on both routes, and on a
third with A and B together (Mission 3 from the front end, cockpit view). Step 1
alone is not enough: in the dense city it was slower than today, because the
EE then waited for the first part instead. With all three, a few pictures a
minute still wait for a free buffer (6 ms at worst). PCSX2 does not time the
GS, and its VU1 comes out shorter than the cycle count above, so a console
should gain more.

This also decides what the rest is worth. Once the three overlap, VU1 has 27
of its 33 ms free, and work moved from the EE to VU1 (3, 7, 8) is won in
full.

### B. The EE waits for the sound chip

On a repacked disc (what the builder makes) CD audio goes to SPU2 voices, a
few sectors at a time. Every upload is followed by the question "finished
yet?", asked over and over: 10,500 round trips to the IOP in ten seconds,
50 us each: 1.8 ms a picture on average, 3 ms in one piece for every sector. Nobody needs the answer. In PCSX2, ten seconds of city:

| | Round trips | Time a picture |
|---|---|---|
| Now | 14,900 | 2.4 ms |
| Prototype: sector and guard in one upload, no waiting | 4,800 | 0.8 ms |

The rest (status of the stream, position of the voice, the batch of
registers) can move to a thread of its own that sleeps through the round
trips: another 0.8 ms at most. On such a disc the resamplers do not run;
what is left of the sound code is 0.7 ms (the model of the PS1's voices 0.4,
decoding the sector for the model 0.2).

### 1. Fog palettes

The PS1 has one place for the terrain's 64 palettes and rewrites it for each
of 16 depth bands: 32 copies of 16 x 64 pixels a picture, plus up to 256
one-pixel uploads for blinking lights. Each goes through the VRAM model: read
into a buffer, written to the cached tile, sent to the GS image, versions of
tiles, segments and targets bumped. Then every palette is looked up again by
its colours.

The sources never move during a mission and already lie in the GS's image.
So: remember for each row of the destination where it was copied *from*
(16 bands x 64 rows of addresses), and let `clut_ref` hand out the source's
address. No pixels move. Rows the game changes afterwards (the lights) get a
place per band and one upload a picture. Any other reader of the destination
(a texture page over it, StoreImage) makes the copy real first.

### 2. VU1 calls

`vuf_batch` is the most expensive function of the city: 80 calls a picture,
74 us each on a console, nearly all of it finding pages, palettes and mip
levels for eight materials and writing their registers. It runs again for
every band only because the palettes change under it. With 1, a material's
registers are the same all mission: build them once per band and table, and
a call is two DMA references. `page_mips` (1.1 ms), `clut_ref` (1.0) and half
of `apply_state` (1.3) go with it.

### 3. Near ground

Tiles that touch the near plane or leave the GS's coordinate range still
take the PS1's way: subdivided into small polygons on the EE, because the
PS1 had neither perspective nor clipping. A handful of tiles a picture cost
as much as the other 500, and in the canyon, with a wall on either side, this
is now the largest single item. A clipping microprogram on VU1 (or a
near-plane cut per quad on the EE, whole quads to VU1) draws them as they
are, perspective correct.

### 4. The exact GTE

`RTPT` in C costs some 1,600 cycles for three vertices, many times what VU0
needs. The canyon still asks for 330 of them a picture and 220 single
vertices, the city for 160 and 420, nearly all for drawing: clouds, rain and
flecks, the near ground, trails, glows. Each producer can take a group at a
time from `gte_rtpt_group_fast`, which also gives the true sub-pixel
position. Game logic keeps the exact one.

### 5. Runs of sprites

A fleck, a rain streak or a star is a full polygon to the renderer: notes,
clipping, state compared, texture bound. In the rain 175 of them have the
same state. One record kind "n quads, one state" (as `GR_DOTS` already is
for the producers) and one loop that writes vertices.

### 6. Terrain tiles

500 to 600 tiles a picture: model looked up, variety cache probed, bands of
each quad computed, record filled, then sorted. Nearly nothing of it changes
from one picture to the next except the tile's place. Keep the tile's record
between pictures (64 bytes each, aligned) and compute only origin and band,
in one VU0 loop. `terrain_outline_grid` can add a constant per column instead
of asking the GTE for each area (0.2 to 0.4 ms, exact).

### 7. Models

Projection is on VU0, but culling, sorting, lighting and packing go polygon
by polygon through PS1 command words into a pool, and out of it again. On
VU1: vertices and normals by reference, light and fog in the microprogram, one
call a part. Largest job here, and it grows with the number of aircraft. A
first step without VU1: write the renderer's vertex format straight away
instead of command words.

### 8. Cliffs

`fl_patch` builds the visible cliff faces from the baked ones each picture:
six vertices for four corners, because every face is stitched to the last
with two repeats. In the city 3,750 of the 5,100 triangles VU1 gets for them
have no area or lie off the screen. The faces are static: the bake can leave them as
tiles for the terrain's program. A smaller first step: the GS's "no kick"
bit instead of the repeats, a third less to write, send and transform.

### 9. The scratchpad

The EE has 16 KB of memory as fast as a cache hit. The game's own scratchpad
takes 1 KB of it and the far terrain's work area 8 KB for part of the
picture. Meanwhile the data cache misses 61,000 times a picture in the
city. By variable, the small tables that everything asks (texture slots, tile
versions, the state last sent, palette memos, stream cursors: 11 KB together)
are a fifth of all misses in the city and a seventh in the canyon. In the
scratchpad they never miss, and leave the cache to the rest.

The stack is the other candidate: 10,000 to 16,000 misses in this model. But
the model is an x86, which keeps far less in registers. Measure on a console
before moving it.

### 10. Code layout

47,000 code lines are loaded a picture in both scenes. Without conflicts
between functions 40,000 in the city and 36,000 in the canyon, with a cache
twice the size 20,000 and 22,000. The linker places functions in the order of the
files. An order from the profile (hot functions next to each other,
`.text.<name>` sections already exist) costs nothing at run time. The large
functions themselves are the bigger half: `far_mesh` is 19 KB, `far_terrain`
18.8, `vuf_batch` 13, `native_draw_list_body` 11, all against a cache of 16.
1, 2 and 6 shrink the first three.

### 11. VU1's loops

| Program | City | Canyon | Stalled |
|---|---|---|---|
| Terrain tiles | 2.6 ms | 1.1 ms | 4 % |
| Cliffs (`vu1_mesh`) | 2.2 ms | 1.5 ms | 61 % |
| Far land (`vu1_land`) | 1.0 ms | none | 61 % |
| Models | 0.1 ms | 0.1 ms | 4 % |

`vu1_mesh` and `vu1_land` were written one step after the other: each waits
for the one before, 127 and 170 cycles a vertex where about 45 would do.
Interleaving two or three vertices is an evening's work. Until A is in, this
is EE time too.

### 12. Small things

- `memcpy`, `memset` and `memcmp` of the toolchain move four bytes at a time
  (one at a time when unaligned): 0.6 ms a picture in PCSX2. The EE moves
  sixteen. (0.4)
- The table of notes by screen position (786 KB, four ways) is written for
  every vertex projected on the EE. Records carry their own notes, so in a
  flight only the few that ask by position need it. (0.3)
- The HUD's templates are the last packets: parsed word by word. (0.4)
- **A mission's first seconds:** the far land is baked while flying, 3 ms a
  tick and then 1 ms, for 13 s in the city and 7 s in the canyon, on top of
  the coarse land drawn meanwhile. The builder could bake each map once and
  put the grids on the disc.
- `fl_faces` rounds through 64-bit integers, which the EE does in software.
  Only while the land bakes. (S)
- A build guided by a profile (`-fprofile-use`) saves about 3 % of the
  estimate. Worth it last, when the code stands still. (0.7)
- Records are made, then read once. When 5 and 7 are done, producers could
  write the GS's packets themselves and the second pass disappears.

## Tried, and not worth it

| Idea | Result (city / canyon, console estimate) |
|---|---|
| `-Os` for everything | 1.0 / 0.3 ms slower |
| `-O3` | 1.2 / 0.3 ms slower: 5 % fewer instructions, more code misses |
| Less inlining | 1.4 ms slower / the same |
| Packets written past the cache | 0.3 faster / 0.2 slower |
| Two buffers in VU1's memory (load one, draw the other) | At most 0.2 ms: loading is 0.1 to 0.2 ms, the rest is computing |
| The game's simulation | 1.0 to 1.3 ms a tick in all four scenes, no hot spot |

## What is not known

**The GS.** Calm scenes draw 1.4 to 1.6 million pixels a picture, 0.8 to
0.9 ms at the GS's peak rate; a real GS reaches a half to a third of that.
Explosions come on top and are not in any scene here.

A console can answer it today: the debug build's log has a line every ten
seconds, `FINISH sent/reused 300/600, fence time N us`. N / 300 is what the
EE waited for VU1 and the GS per picture. `missed physical vblanks` is next
to it. One log of Fragile Cargo with targets blowing up settles how much A
is worth.

**The estimate itself.** A miss may cost 30 cycles or 50, and DMA takes the
bus: with A, the EE's misses and VU1's stream compete for it. The order of
the list does not depend on it.

## Suggested order

A and B first: small, and they change what everything else is worth. Then 1
and 2 together (one change: the palette's address), then 4 and 5, 3, 11, 9,
10. Then 6, 8, 7. After each: `flight_compare.py` for what is drawn,
`flight_cost.py` for what it costs, one PCSX2 run with VU1 timed at the end.

On paper the dense city goes from 34 ms to about 30 with A and B and to
about 22 with 1 and 2. The canyon goes from 30 to 25, to 22 with 1 and 2 and
to about 16 with 3, 4 and 5. 16.7 ms stays the goal for the EE in calm scenes; the
dense city needs the whole list.

## Already done: guest memory access (c8eefdd)

Every read or write of the game's RAM (`mem_r32` and its kin, 28,000 places)
copied four bytes one by one through the stack: the compiler could not
assume an aligned address, so `memcpy` of a word became four byte loads,
four byte stores and a word load. Now one test and one aligned access, with
the RAM image's address a constant (`game/core/mem.h`). An unaligned address
still takes the slow way, so nothing can crash; in flight there is none.

| | Before | Now |
|---|---|---|
| Program code | 8.0 MB | 5.5 MB |
| View and draw, city 7200 (p50/p95/worst) | 12/13/15.8 ms | 10/11/13.6 ms |
| View and draw, canyon 8400 | 13/14/17.4 ms | 11/12/15.0 ms |
| Blanks missed, city 6600 and 7200 | 93, 52 | 67, 7 |

RAM, VRAM and both targets are the same byte for byte in the four scenes and
on both routes.

## Corrections to the first audit

- **"VU1 and the GS overlap" the EE: wrong.** They take turns (A).
- **The focal length was missing** in both host tools: the PS1's projection
  registers are not in a RAM dump, so parts of each flight, and all of the
  canyon, collapsed into one point. Fixed. The canyon's figures changed most
  (near ground 1.4 to 4.4 ms, rain 4.5 to 2.6, total 19.3 to 23.8).
  `flight_compare.py` had the same hole: stage P has been compared again
  with it closed, 6,000 pictures against a8a6d0c, no difference.
- **"Six hidden sky bands" in the canyon:** the same mistake. There are none.
- **Sound** was measured with a disc that had not been repacked. The
  resamplers it named do not run on the builder's discs; waiting does (B).
- **Packets past the cache (0.5 ms):** measured, nothing.
- Stage P is worth 3.4 ms a picture in the dense city by the estimate, 2.6
  in the canyon and 1.4 in combat (it said 2.2, 3.3 and 1).
