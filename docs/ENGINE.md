# How the port works, and what its renderer is

State of 26 December 2026. This is the technical overview: what
runs on which chip, how a picture is made, what is our own and what is not.
Rules for changing any of it are in [RENDER_CONTRACT.md](RENDER_CONTRACT.md),
the services around it in [PLATFORM.md](PLATFORM.md), the known faults in
[AUDIT.md](AUDIT.md), what could come next in [ROADMAP.md](ROADMAP.md).

## In short

- **It is a native PS2 program, not an emulator.** The game's code is C,
  compiled for the EE. No PS1 processor is interpreted or recompiled, and of the
  PS1's chips none is imitated: not the GPU, not the GTE, not the SPU.
- **The renderer is written from scratch for the PS2.** It builds the DMA
  chains, the VIF and GIF packets, the GS's memory map and the VU programs
  itself. There is no gsKit, no libdraw, no packet library and no engine in
  it.
- **The game underneath is still the original.** Its rules, its numbers, its
  30 steps a second and the layout of its data in memory are those of 1999.
  That is on purpose: missions, replays and aiming depend on them.
- **What is left of the PS1 is a data format, not a machine**: see "What still
  has the PS1's shape".
- **Nothing here has a frame time from a real console yet.** The figures below
  are counts, estimates on a PC, or PCSX2's, and say which.

## Who does what

| Chip | Its work |
|---|---|
| EE core | the game (30 steps a second), choosing what is in view, effects, HUD, building the DMA chain |
| VU0 | whole streams of vertices for aircraft and ground objects (`game/platform/points.c`), parts of the far land and the ground's colour variety |
| VU1 | all ground, the far land and its cliffs, textured polygons of models: projection, clipping, haze, texture coordinates, and the GS packets for them |
| GS | drawing at 640 x 480 (640 x 540 for 1080i), Z buffer, supersampling, post effects, clouds, reading palettes and textures |
| IPU | film pictures |
| IOP and SPU2 | sound through a module of our own (`runtime/iop/ac3snd.c`), disc, pads, cards, USB |

## The size of it

Lines as they stand in the repository, comments included.

| Part | Files | Lines |
|---|---|---|
| The game's logic, with everything added to it (`game/logic`, `flow`, `core`) | 380 | 87,400 |
| PS2 platform layer (`game/platform`) | 36 | 9,700 |
| Renderer: GS side (`runtime/src/gs/*.c`) | 26 | 9,500 |
| Renderer: its front end (`gpu.c`, `runtime/src/gpu/*.c`) | 4 | 1,600 |
| Renderer: VU1 programs (`runtime/src/vu/*.vsm`) | 5 | 1,600 |
| Ground and far land on the EE (`far_terrain.c`, `far_mesh.c`; in the first row) | 2 | 3,800 |

In memory the program takes 2.2 MB of code, 0.4 MB of constants and 16.5 MB of
variables and buffers. About 10.7 of the 32 MB are left as heap.

## How custom is the renderer?

| Layer | Whose |
|---|---|
| Scene: what is drawn, and in which order | the original game's code in C, with our own ground, far land, clouds, vapour, flares and TLS |
| Records of what to draw (`ac3/gs_rec.h`) | ours |
| Drawing list (`runtime/src/gpu/`) | ours; it keeps the original's idea of an ordering table with numbered entries |
| DMA chain, VIF codes, GIF tags, packet queue (`gs_core.c`) | ours, down to the DMA channel's registers |
| VU1 programs | ours, in assembly |
| GS memory map, texture cache, palettes, mip levels | ours |
| Video modes | the kernel's `SetGsCrt`, then the display's registers by us |
| Reading pictures back from the GS | ours, with a few calls of ps2sdk's `libdma` |
| Register and constant names | ps2sdk's headers (`gs_gp.h`, `gs_psm.h`, `gs_privileged.h`) |

`Makefile.native` still names `-lgskit -ldmakit`. That is a leftover: no
source calls them, and the finished program holds no symbol of either.

Outside the renderer the port relies on ps2sdk as any homebrew does: the
kernel's interrupts and RPC, `libpad`, `libmc`, `libcdvd`, `fileXio`, the USB
drivers, `libsd` under our sound module.

**What it is not.** It is not a general engine. It knows this game: its tiles,
its models, its depth-banded fog palettes, its painter's order. Another
PS1 game would find the lower half useful (packets, memory, VU batches, 2D)
and the upper half not.

## How a picture is made

```
 game step (30 a second, unchanged)
     |
 draw passes ---- camera, visible tiles, models, effects, HUD
     |                 records (gs_rec.h) + tiles and polygons by depth entry
 drawing list ---- one list a picture, entries from far to near
     |
 GS backend ------ state, textures, VU1 batches  -> one DMA chain
     |
 VIF1 --- DIRECT ---------------------> GS   registers, images, 2D   (PATH2)
      \-- UNPACK, MSCAL -> VU1 -XGKICK-> GS   ground, land, models   (PATH1)
     |
 vertical blank interrupt: show it, let the queue go on
```

### 1. Records instead of packets

The original wrote GPU packets into its RAM and linked them into tables that
the PS1's DMA walked. Here a producer writes typed records: polygon, rectangle,
line, state, fill, copy, upload, dots, a world quad, cloud puffs. A record
carries what a PS1 packet could not: the place of each corner inside its pixel
and its true depth. The address of a table entry is only its name now; nothing
is written there.

One picture may have 4,096 records, 4,096 list items and 192 tables. Whatever
does not fit is counted and logged, never dropped in silence.

### 2. One stream, in order

Everything for the GS goes down one DMA channel, VIF1, as a source chain. Small
packets from the EE and batches for VU1 stand in it in drawing order, so nothing
has to be synchronised by hand. Data that already lies in memory (a tile's
vertices, a strip of far land) is not copied: a REF tag lets the DMA read it
where it is.

There are five packet buffers of 256 KB. The EE fills one while an earlier one
is still being drawn; the interrupt at the end of one starts the next, and the
interrupt of the vertical blank shows the finished picture. The EE does not wait
for either. At start the program times two ways of writing packets, through the
data cache or past it, and keeps the faster.

### 3. The ground

The ground is the largest part of most pictures, and the EE never touches its
vertices. It chooses tiles, groups them by material and sends their addresses;
VU1 does the rest.

| Program | Work | Instructions |
|---|---|---|
| `vu1_far.vsm` | whole ground tiles, near and far | 420 |
| `vu1_clip.vsm` | tiles that reach behind the camera: cut on VU1 | 602 |
| `vu1_land.vsm` | far land from grids baked when the map loads | 82 |
| `vu1_mesh.vsm` | the far land's cliffs and odd pieces | 62 |
| `vu1_tris.vsm` | batches of triangles (models) | 66 |

All five stay in VU1's memory together (1,232 of 2,048 instructions). The two
loops for the far land are overlapped by a tool of our own (`tools/vu_loop.py`):
36 cycles a vertex instead of 127, and 51 instead of 170, by count.

The far land did not exist on the PS1. It is a height field made from the
game's own map, with four sizes of cell that blend into each other, out to four
times the original distance.

### 4. Depth

The PS1 had no Z buffer; it drew from far to near. Here opaque things are tested
by depth, translucent ones keep the original's order.

The buffer has 16 bits. To make them last, depth is stored as a function of 1/z
with two slopes that meet at a distance of 2,048 (`zval_sz`, gs_core.c). 1/z is
the one quantity the GS interpolates correctly over a polygon. A ground polygon
that crosses the meeting point is cut there by VU1.

### 5. Textures and palettes

The game thinks of textures as places in the PS1's 1 MB of video memory. That
memory exists as an image inside the GS's own 4 MB; the EE keeps only a small
cache of what the game reads back. In front of it lies a texture cache of up to
41 slots of 32 KB, which holds the parts of pages that are in use, in the GS's
native 4- and 8-bit formats.

Pages is the default. [Hybrid](RENDER_CONTRACT.md#adaptive-pages) can
admit stable 128×128 indexed quadrants under pressure. Both modes use
the same terrain mip lanes.

- **Fog.** The original made haze by copying another set of palettes for each
  of 16 depth bands, 40 copies a picture. The port only notes which set is meant
  (`gs_fogpal.c`).
- **Mip levels** of paletted ground textures use shared layers. Pairs on
  a page can share a layer when their cell footprints do not overlap and
  the palette limits allow it (`gs_mip_cells.c`).
- **Replacement textures** and maps with pages of their own go through the same
  slots.

### 6. GS memory

4 MB, in pages of 8 KB, at 480 lines:

| Pages | Use | With EDGE SMOOTHING |
|---|---|---|
| 0 to 159 | two pictures, 640 x 512, 16 bits, dithered | the same |
| 160 to 239 | Z buffer, 16 bits | the same |
| 240 to 319 | staging area, palettes, texture slots | the buffer the passes are added up in |
| 320 to 423 | texture slots | staging area, palettes, texture slots |
| 424 to 511 | the texture memory's image, 704 x 512 | the same |

At 480 lines, single sampling leaves 41 slots of 32 KiB. EDGE SMOOTHING
leaves 21 or 24 depending on staging. 1080i has 576-line buffers and
33 slots. See [layout and reservations](VRAM_FREE.md#gs-memory).

### 7. What the GS alone does

- **EDGE SMOOTHING**: the finished packets of the 3D world are sent two or four
  times with the picture moved by part of a pixel, and averaged in a third
  buffer. The EE does its work once. The HUD is drawn afterwards, once.
- **Bloom, motion blur, light shafts, scanlines**: scaled copies and blends.
- **Clouds**: textured puffs with their own alpha, tested against depth.
- **The canvas**: a 640 x 480 page over the picture for the port's own menus and
  the Mission Builder.

### 8. 60 pictures from 30 steps

The game still moves 30 times a second. For the picture between two steps, the
camera, aircraft, missiles, shots, trails and sparks are put half-way in the
game's memory, the whole scene is drawn again from there, and everything is put
back before the step's own picture (`game/logic/smooth.c`). It is a real picture,
not a blend of two. When a step begins late, EDGE SMOOTHING gives way first; then
the picture between is left out, and after four such steps the game stays at 30
for two seconds or more (`display_room_between`, gs_display.c).

## Under the game: memory

[Emotion Pool](EMOTION_POOL.md) optionally manages EE regions and deferred
release on the main thread. The scheduler, offline simulator and memory
borrowing described in the [renderer roadmap](RENDERER_ROADMAP.md#proposed-stages-aa-through-aj)
are proposals.

The game's 2 MB of data keep their PS1 addresses, because its data files,
saves and tables are full of pointers. Three entries of the EE's TLB map them
(and an extra 2 MB for the port's own maps), so an access is one addition and
one load. An address outside of them raises an exception that a handler answers
as the original machine would have (`guest_map.c`).

The EE's 16 KB of scratchpad hold the PS1's 1 KB, the ground's work lists, and
the program's small and most used variables.

## Sound, films, disc

- **Sound**: the PS1's samples and envelopes are what the SPU2 plays by itself, so
  voices are only set up, once a field, by our own IOP module. Which voices still
  sound is asked of the chip.
- **Films**: the game undoes its own compression; each picture is then rewritten
  as a simple MPEG-2 picture that the IPU can decode (`ipu.c`).
- **Disc**: read ahead by the IOP without the EE waiting. FAST LOADING reads as
  fast as the medium can.

## What still has the PS1's shape

| What | Why it stayed |
|---|---|
| The layout of the game's data in a 2 MB image | the game's structures would all have to be rewritten; saves and replays depend on them |
| Texture pages and palettes named by their place in PS1 video memory | the game computes with these coordinates and reads some back |
| Screen positions and depths the game itself uses, exact to the PS1's rounding (`geom.c`) | aiming, culling and collisions were tuned on them; only the picture uses finer ones |
| Interfaces named after the PS1's libraries (disc, cards, pads, films) | names only; behind them are PS2 services |
| Painter's order for translucent things | it is how the game's artists arranged them |

## What it costs

An estimate for the EE, made on a PC with caches of the EE's size and 40 cycles
for each miss (`tools/tests/flight_cost.py`, waiting not counted). One game step
takes 33.4 ms; with FRAME RATE 60 it holds the step itself and two whole
pictures:

| Place (26 December 2026) | EE per step, two pictures |
|---|---|
| Dense city (mission 8), first mission over the coast | 25 ms |
| Canyon and mountains (missions 25, 30, 46) | 14 to 17 ms |

So both pictures fit, by this estimate, with 8 ms to spare in the worst place
measured. PCSX2 does not model the EE's caches or the GS's memory, and VU1 and
the GS have their own time, which runs beside the EE's. The estimate ranks
changes; it does not promise a frame rate. The line to look for in a console's
log is `pictures between` (docs/DEBUGGING.md).

## How it is kept right

- `tools/tests/selftest.py`: the tools, the VU loops, the host tests.
- `tools/tests/host_gs`: the real GS backend on a PC; its stream is decoded and
  compared.
- `tools/tests/harness`: scripted flights in PCSX2, pictures and memory compared.
- Test builds (`TEST_SCRIPT=1`) check fast paths against the plain ones while the
  game runs (docs/DEBUGGING.md).

## Where to look

| Question | File |
|---|---|
| The DMA chain, memory map, depth rule | `runtime/src/gs/gs_core.c` |
| Records | `game/include/ac3/gs_rec.h` |
| The drawing list | `runtime/src/gpu/draw_tables.c`, `draw_list.c`, `gpu_hooks.c` |
| Ground tiles to VU1 | `runtime/src/gs/gs_vu1_far.c`, `game/logic/ports/exe_a/far_terrain.c` |
| Far land | `game/logic/ports/exe_a/far_mesh.c`, `runtime/src/gs/gs_far_mesh.c` |
| Models | `game/logic/ports/**/model_native.c`, `runtime/src/gs/gs_native.c` |
| 2D | `runtime/src/gs/gs_prims2d.c`, `gs_canvas.c` |
| Textures | `gs_texcache.c`, `gs_imgcache.c`, `gs_mip_cells.c`, `gs_texrep.c`, `gs_vram.c` |
| Supersampling, post effects | `gs_samples.c`, `gs_post.c` |
| The picture between | `game/logic/smooth.c`, `game/logic/frame.c` |

## How it came to be

November 2026: a static recompilation of the PS1 program with its GPU imitated on
the GS. Then the game's code became C (from
[AC3-decomp](https://github.com/sal063/AC3-decomp)). In December the imitation went
piece by piece: the ground to VU1, packets to records, the GTE, the command
parser, the sound chip's model. The steps and their reasons are in
[NATIVE_RENDER.md](NATIVE_RENDER.md), [SPEED_AUDIT.md](SPEED_AUDIT.md) and
[HANDOFF.md](HANDOFF.md).
