# Where a picture's time goes, and what would take it away

Audit of the flight renderer after stage P (22 December 2026). It replaces
the order given in [SPEED_IDEAS.md](SPEED_IDEAS.md), whose list of
techniques stays a reference.

The budget: 33.3 ms a picture at 30 a second, 16.7 ms at 60. The EE's work,
VU1 and the GS overlap, so each has the whole budget to itself.

## How it was measured

Two measures, because neither is enough alone.

- **PCSX2**: the PC sampler on timing builds (docs/DEBUGGING.md), Fragile
  Cargo's city (fields 6600 to 7800) and the canyon of Ghosts of the Past
  (8400), 4x, 31/1, recovery 0. Real EE code, but no caches: a miss costs
  nothing there.
- **Console estimate**: `tools/tests/flight_cost.py`, new. The whole flight
  on the host under valgrind with caches of the EE's size and shape (16 KB
  code, 8 KB data, 2 ways), 40 cycles a miss. x86 instructions, no sound, no
  kernel. For ranking and for before and after, not for a frame rate.

**Half of the bill is cache misses.** The estimate for the EE, sound and
kernel (about 2.5 ms) not included:

| Scene | Before stage P | Now | of it waiting for memory |
|---|---|---|---|
| City, dense view | 29.1 ms | 26.9 ms | 13.9 ms |
| City, later | 19.2 ms | 17.5 ms | 8.2 ms |
| Canyon, rain | 22.6 ms | 19.3 ms | 9.1 ms |
| Combat, Mission 1 | 14.0 ms | 13.0 ms | 6.3 ms |

This is why PCSX2 shows idle time where a console drops pictures.

## Done with this audit: guest memory access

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
on both routes. The estimate above cannot show this gain (x86 never had the
problem). A console should gain more than PCSX2: a third less code for a
16 KB code cache, and no bytes stored just before a word is loaded over
them.

## The list

ms a picture. **P**: PCSX2, city / canyon. **C**: console estimate, city /
canyon. "Saves" is an estimate from C. Effort: S an evening, M a session,
L several.

| # | What | P | C | Saves | Effort | Same picture? |
|---|---|---|---|---|---|---|
| 1 | Fog palettes copied for every depth band | 3.3 / 1.4 | 4.4 / 1.8 | 3.8 / 1.6 | M | yes |
| 2 | VU1 calls set up again for every band | 3.2 / 1.1 | 5.9 / 1.1 | 4.5 / 0.7 | M, after 1 | yes |
| 3 | Near ground cut up on the EE | 0.4 / 1.9 | 2.8 / 1.4 | 2.3 / 1.1 | M | better |
| 4 | Projection by the exact GTE in C | 1.3 / 2.4 | 1.7 / 1.8 | 1.3 / 1.5 | S | to a pixel |
| 5 | Rain, flecks, dots one polygon at a time | - / 2.5 | - / 4.5 | - / 3.5 | S | with 4 |
| 6 | Terrain tiles picked and filed one by one | 3.6 / 1.9 | 3.6 / 1.1 | 1.7 / 0.4 | M | yes |
| 7 | Models lit and packed on the EE | 2.9 / 4.7 | 2.0 / 1.8 | 1.4 / 1.4 | L | to a pixel |
| 8 | Cliff faces projected every picture | 0.5 / 1.1 | 1.3 / 1.8 | 1.0 / 1.4 | M | to a pixel |
| 9 | Sound: resampling and mixing in C | 1.6 / 2.0 | not in it | 1.0 / 1.2 | S | yes |
| 10 | Code laid out by chance | none | 6.1 / 4.9 | 1.0 / 2.3 | S | yes |
| 11 | Sky bands under a band that hides them | GS | GS | GS: about 1, looking down | S | yes |
| 12 | Small things, below | 1 | 1.2 | 1 | S each | yes |

(4 and 5 share the flecks' projection, so their savings overlap. The canyon's
P of 7 holds the near ground's polygons too.)

Taken together, with sound and kernel counted, the dense city view goes from
about 29 ms to 12-14 on paper and the canyon from 22 to 9-11. That puts
16.7 ms within reach for the EE. VU1 and the GS are not measured yet
(below).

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
a call is two DMA references. `page_mips` (1.1 ms), `clut_ref` (0.8) and half
of `apply_state` (1.2) go with it.

### 3. Near ground

Tiles that touch the near plane or leave the GS's coordinate range still
take the PS1's way: subdivided into small polygons on the EE, because the
PS1 had neither perspective nor clipping. A handful of tiles a picture cost
as much as the other 500. A clipping microprogram on VU1 (or a near-plane cut
per quad on the EE, whole quads to VU1) draws them as they are, perspective
correct.

### 4. The exact GTE

`RTPT` in C costs some 1,600 cycles for three vertices, many times what VU0
needs. The canyon still asks for 330 of them a picture and 220 single
vertices, the city for 160 and 420, nearly all for drawing: clouds, rain and
flecks, the near ground, trails, glows. Each producer can take a group at a time from `gte_rtpt_group_fast`, which also
gives the true sub-pixel position. Game logic keeps the exact one. A cheaper
exact version (no 64-bit call for the widescreen squeeze, the note table
skipped where records carry notes) helps what is left.

### 5. Runs of sprites

A fleck, a rain streak or a star is a full polygon to the renderer: notes,
clipping, state compared, texture bound, 1,400 instructions each. In the rain
175 of them have the same state. One record kind "n quads, one state" (as
`GR_DOTS` already is for the producers) and one loop that writes vertices.

### 6. Terrain tiles

500 to 600 tiles a picture: model looked up, variety cache probed, bands of
each quad computed, record filled, then sorted. Nearly nothing of it changes
from one picture to the next except the tile's place. Keep the tile's record
between pictures (vertices, quads, table, mask, centre), 64 bytes each and
aligned, and compute only origin and band, in one VU0 loop.
`terrain_outline_grid` can add a constant per column instead of asking the
GTE for each area (0.2 to 0.4 ms, exact).

### 7. Models

Projection is on VU0, but culling, sorting, lighting and packing go polygon
by polygon through PS1 command words into a pool, and out of it again. On
VU1: vertices and normals by reference, light and fog in the microprogram, one
call a part. Largest job here, and it grows with the number of aircraft. A
first step without VU1: write the renderer's vertex format straight away
instead of command words.

### 8. Cliffs

`fl_patch` projects baked faces on the EE each picture. They are static:
the same bake can leave them as tiles for the terrain's VU1 program.

### 9. Sound

`xa_resample_out`, `dev_audio_submit`, `dev_spu_pump` and the reader: 5 to
6 % of the EE in every scene. The resampler works a sample at a time; the
EE's 128-bit integer instructions do eight. Same output, checked sample by
sample on the host.

### 10. Code layout

45,000 code lines are loaded a picture in the city; with a cache of the same
size and no conflicts 37,000, with one of twice the size 20,000. In the
canyon conflicts alone are half: 36,000 against 18,700. The linker places
functions in the order of the files. An order from the profile (hot
functions next to each other, `.text.<name>` sections already exist) costs
nothing at run time. PCSX2 cannot show it; the console estimate can, roughly.

### 11. Hidden sky

Looking down into the canyon the sky is six bands, each a full-screen
polygon, each covering the last: 1.5 million pixels drawn for nothing, about
a millisecond of the GS. Start with the last band that covers the screen.

### 12. Small things

- The table of notes by screen position (786 KB, four ways) is written for
  every vertex projected on the EE: two misses each. Records carry their own
  notes, so in a flight only the few that ask by position need it. (0.3)
- The HUD's templates are the last packets: parsed word by word. (0.4)
- Packets are written through the cache and flushed: the EE's uncached
  accelerated segment writes them without either. (0.5)
- `fl_faces` rounds through 64-bit integers, which the EE does in software
  doubles. Only while the land bakes, in a mission's first seconds. (S)
- Records are made, then read once. When 5 and 7 are done, producers could
  write the GS's packets themselves, linked by DMA tags in the draw list's
  order, and the second pass disappears.

## What is not known

**VU1 and the GS.** PCSX2's timing for both is a guess, and no tool here
replaces it. What the stream holds (city / canyon): 383 / 87 VU1 starts,
31,000 / 20,000 quadwords, 70 / 43 texture transfers. Pixels outside the
terrain: 1.1 / 2.9 million, of which screen effects and HUD blended 0.26 /
0.41. Terrain, its detail pass and big explosions come on top; those are
what fills a screen when a target blows up. Two numbers from a console would
settle it: the time from the last packet sent to the GS's FINISH, in a calm
picture and in one full of explosions. FINISH already ends every picture;
only the log line is missing.

**The estimate itself.** A miss may cost 30 cycles or 50, and DMA takes the
bus. The order of the list does not depend on it: 1 to 5 lead either way.

## Suggested order

1 and 2 together (one change: the palette's address), then 4 and 5 (small,
the canyon's worst), 3, 9, 10. Then 6, 8, 7. After each:
`flight_compare.py` for what is drawn, `flight_cost.py` for what it costs,
one PCSX2 run at the end.
