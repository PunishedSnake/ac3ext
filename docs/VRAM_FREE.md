# PS1 VRAM without the EE copy

Status (2026-12): done for the EE GS build. The 1 MB `g_vram` the EE used to
hold PS1 VRAM in is gone; host builds (and the AC3_SWRAST build) keep it,
behind the same calls, so the host hash check is unchanged.

## Where PS1 VRAM lives now

| Area | Where | Notes |
|---|---|---|
| texture area, x 320..1023 | a CT16 image in GS memory, pages 424..511 | the truth: uploads, fills and EE copies go into it in the GS stream |
| framebuffer area, x 0..319 | the render targets (2x / 720p / 1080i scale) | uploads are scaled into them, as before |
| 24-bit screens (movies) | two CT24 frames, pages 300 and 340 | written as the game uploads its MDEC columns; copied (1x) or scaled (HD) to the scanout slot at each present |
| what the CPU side reads | an EE cache of 64x64 tiles (32 x 8 KB) | fetched from the image or the target on a miss, written through on stores |

Code: `runtime/src/gs/gs_vram.c` (the store), `runtime/include/gpu_internal.h`
(the calls everything uses: `vram_px`, `vram_px_w`, `vram_read`,
`vram_store`, `vram_fill`).

- **Palettes** are read from the image directly (TEXCLUT, CSM2, CBW 11): no
  lookups, no uploads. The palette cache only serves palettes in the
  framebuffer area (none in the scripted run).
- **Textures** go into the texture cache from the EE tile cache (32 KB
  slots: a 4-bit page in one, 8-bit in two, 15-bit in four). A cached tile
  is current: every store writes through it, and where the GS drew (the tile
  flags) it is read back first, as before.
- **Software draws** (the radar's work area, outside every target) change
  cached tiles on the EE; gpu.c calls `gsb_vram_written` after each one,
  which sends them into the image.
- **Framebuffer tiles nothing holds** (written before the first frame is
  shown) stay in the tile cache, pinned, until a target is made from them.
  When the targets are dropped for a scale change (the briefing's 480-line
  screens, a VIDEO OUTPUT change) only what the EE has cached survives; the
  game redraws those screens.

## Numbers (PCSX2, scripted run: boot, menus, movie, briefing, mission 1)

- EE: the program ends at 23.55 MB (was 24.21 MB): **679 KB more free**
  (1 MB of `g_vram` out, the 256 KB tile cache and ~80 KB of transfer
  buffers in).
- Test builds compare cached tiles with the image every other frame:
  4 700 tiles, 0 differences. Tiles read back: ~460 over the run, about one
  a second in flight; none lost.
- Flight profile: idle 50.7% (palettes from the image, `g_vram` still
  there) -> 49.8% now at 480 lines; game time per 60 fields 583-600 ms at
  480 lines, 720p and 1080i (all three checked).

## GS memory

The image takes the top 88 pages in every map; the texture cache uses
32 KB slots (one 4-bit page each) so the small maps still hold a frame's
pages: 41 slots at 480 lines, 11 at 720p, 33 at 1080i. A VU1 batch whose
pages do not fit replaces one in use (logged) instead of stopping.

## Left

- 15-bit pages could be sampled in place from the image (TEX0 at its page,
  TBW 11) instead of taking four slots.
- The framebuffer area could keep a GS holding copy across scale changes,
  so a static screen survives one.
- The far mesh's texel colours (`display_texel`) read through the tile
  cache at map load (a few readbacks then).
