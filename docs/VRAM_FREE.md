# PS1 VRAM without the EE copy

Status (2026-12): done for the EE GS build. The 1 MB `g_vram` the EE used to
hold PS1 VRAM in is gone; the host tests of the front end have an array behind
the same calls. The PS1's GPU in C (`gpu_raster.c`) is gone too (23 December):
the only thing the game ever drew outside the render targets is a plain
rectangle that clears a place in the texture store (`draw_outside`, gpu.c).

## Where PS1 VRAM lives now

| Area | Where | Notes |
|---|---|---|
| texture area, x 320..1023 | a CT16 image in GS memory, pages 424..511 | the truth: uploads, fills and EE copies go into it in the GS stream |
| framebuffer area, x 0..319 | the render targets (2x / 1080i scale) | uploads are scaled into them, as before |
| 24-bit screens (movies) | two CT24 frames, pages 300 and 340 | written as the game uploads its MDEC columns; copied (1x) or scaled (HD) to the scanout slot at each present |
| what the CPU side reads | an EE cache of 64x64 tiles (32 x 8 KB) | fetched from the image or the target on a miss, written through on stores |

Code: `runtime/src/gs/gs_vram.c` (the store), `runtime/include/gpu_internal.h`
(the calls everything uses: `vram_px`, `vram_read`,
`vram_store`, `vram_fill`).

- **Palettes** are read from the image directly (TEXCLUT, CSM2, CBW 11): no
  lookups, no uploads. The palette cache only serves palettes in the
  framebuffer area (none in the scripted run).
- **Textures** go into the texture cache from the EE tile cache (32 KB
  slots: a 4-bit page in one, 8-bit in two, 15-bit in four). A cached tile
  is current: every store writes through it, and where the GS drew (the tile
  flags) it is read back first, as before.
- **Framebuffer tiles nothing holds** (written before the first frame is
  shown) stay in the tile cache, pinned, until a target is made from them.
  When the targets are dropped for a scale change (the briefing's 480-line
  screens, a VIDEO OUTPUT change) only what the EE has cached survives; the
  game redraws those screens.

## Optional second tile cache

The default [renderer policy](EMOTION_POOL.md#renderer-policy) can borrow
another 256 KiB for 32 clean, versioned image tiles. The primary cache
still has 32 slots. A promotion consumes the secondary entry. An upload
invalidates it, and a layout reset drops all entries. Never admit pinned
tiles, movie data or framebuffer reads. Scripted builds reread the GS
image and compare every restored tile before use. Flight suspends the
cache immediately. The next service call returns the storage.

## Historical numbers (PCSX2, scripted run before the second cache)

- EE: the program ends at 23.55 MB (was 24.21 MB): **679 KB more free**
  (1 MB of `g_vram` out, the 256 KB tile cache and ~80 KB of transfer
  buffers in).
- Test builds compare cached tiles with the image every other frame:
  4 700 tiles, 0 differences. Tiles read back: ~460 over the run, about one
  a second in flight; none lost.
- Flight profile: idle 50.7% (palettes from the image, `g_vram` still
  there) -> 49.8% now at 480 lines; game time per 60 fields 583-600 ms at
  480 lines and 1080i (720p, since dropped, was checked too).

## GS memory

The canonical image uses GS pages 424 through 511. Each texture slot
occupies 32 KiB. These totals precede reservations.

| Mode | Slots | Condition |
|---|---:|---|
| 480 lines | 41 | Single sample |
| 480 lines, smoothed | 21 | Full 512×128 staging |
| 480 lines, smoothed | 24 | Compact 256×64 staging |
| 1080i | 33 | No smoothing buffer |

Compact staging requires the current mip layout, mipmaps and mip lanes.
With bloom or shafts enabled, it also requires [Y](RENDERER_ROADMAP.md#y-gs-memory-lifetimes)
to reuse accumulation pages after resolve. Subtract one slot for ground
detail, two for motion blur and any texture pack reservation. See
[the contract](RENDER_CONTRACT.md#native-batch) for ownership and replay.
Mandatory base pages retain their logged fallback when a batch cannot fit.

**Current cache modes.** Pages is the default. [Hybrid](RENDER_CONTRACT.md#adaptive-pages)
can retain eligible indexed quadrants. Both use the same GS space.
[Stage AB](RENDERER_ROADMAP.md#ab-elastic-tile-cache) would retain clean
evictions from the EE tile cache separately. It is still a proposal.

### Historical Images experiment

The following measurements and implementation notes describe the retired
Images path and 720p mode. They predate Hybrid.

At 720p 11 slots were not enough for a flight's pages: Mission 1 reloaded
about a page a field (587 page loads, 19 MB in 600 fields). The game loads
most model and effect textures as whole-page atlases, and a frame samples
only parts of them. The old `runtime/src/gs/gs_imgcache.c` drew a polygon or
sprite from just its part of the page:

- the part: the smaller of the aligned 64/128/256-texel block of the page
  holding its texels and the largest upload or VRAM copy holding them (gpu.c
  notes every upload); one already cached that holds it is used as it is;
- kept in slots borrowed from the page cache (one LRU over pages and
  images), packed in power-of-two runs of GS blocks, each run a texture of
  the shape the GS's block order gives it (PSMT4: 32x16 up to 128x128);
- reloaded when its 64x64 VRAM tiles change, as the pages are.

The page cache keeps texture windows, the screen as a texture, sprites that
wrap past the page's edge, the VU1 terrain's materials (whole pages), parts
larger than a slot, and anything rewritten several times in half a second
(the sky's strips, which the page cache writes through).

Mission 1 at 720p, 600 fields of flight: 70 texture loads, 0.4 MB (was 587,
19 MB). At 480 lines the cache never ran short; images change 0.01% of the
pixels there (their edges are clamped, so with FILTERING on they no longer
blend in the neighbouring texture's texels). The 720p golden runs land in one
of two game states from run to run (an emulator timing race, the same with
either setting); within one state IMAGES and PAGES differ by 0.08%.

## Left

- 15-bit pages could be sampled in place from the image (TEX0 at its page,
  TBW 11) instead of taking four slots.
- The framebuffer area could keep a GS holding copy across scale changes,
  so a static screen survives one.
- The far mesh's texel colours (`display_texel`) read through the tile
  cache at map load (a few readbacks then).
