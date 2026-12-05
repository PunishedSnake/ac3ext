# Textures without the EE's copy of PS1 VRAM: findings and plan

Status (2026-12): stage 1 and the palette half of stage 2 are built
(`runtime/src/gs/gs_vram.c`, `GS_VRAM=1`, the default, 480-line output):

- PS1 VRAM's texture area (x 320..1023, all 512 lines; the framebuffers left
  of it are the render targets already) is a CT16 image in GS memory, pages
  260..347, written in the GS stream wherever g_vram is written (uploads, EE
  copies, fills, the software draws outside the targets). A tile whose
  version moves without such a write is stale and uploaded at the frame's
  end (none in the scripted run after the first frame).
- **Every palette comes from it**: TEXCLUT (CSM2) points into the image,
  CBW 11; the palette cache (hash lookups, row uploads from g_vram) only
  serves palettes whose tiles are not current there (none in the scripted
  run: 870 000 palette loads from the image, 0 from the cache). PCSX2 flight
  profile: idle 51.9% -> 53.1% (game 618 -> 594 ms per 60 fields).
- Test builds read two image tiles back a frame and compare them with
  g_vram: 19 200 tiles, 0 differences over boot, menus, briefing and
  mission 1.
- Cost: the texture cache has 20 slots instead of 31 at 480 lines. 720p
  and 1080i keep the old map (no room for the image beside their larger
  targets yet) and the palette cache.

Test builds also log what the game reads back (`vram read:` lines,
`game/platform/ps2/gpu.c`, `runtime/src/gpu.c`).

## What holds PS1 VRAM today

`g_vram` (1 MB, `runtime/src/gpu.c`) is the PS1's VRAM on the EE. CPU uploads,
fills and copies land there, the texture cache (`gs_texcache.c`) uploads
texture pages and palettes from it into GS memory (PSMT4/PSMT8/CT16 pages,
CT16 palette rows: the PS1's bytes as they are), and framebuffer areas the
game reads are read back into it from the GS targets first.

## What the game reads back (scripted run: boot, menus, briefing, mission 1)

| Read | Where | What it is |
|---|---|---|
| StoreImage 320,0 160x496 | mission load | a texture region (half of a 320-wide strip) saved to RAM |
| StoreImage 320,256 16x64 | mission load | the terrain's palette area, the source of the fog palettes (`palette_fades`) |
| StoreImage 1008,209 16x1, 1008,248 16x8 | menus, flight | palettes saved before fades and restored after |
| StoreImage 832,256 64x256 x7 | briefing | a panel image saved and restored |
| MoveImage 704,256 64x256 -> 832,256 x7 | briefing | the same panel, copied |
| copies 320..368,448 16x64, 192..240,240/496 16x16 -> 320,256.. | flight (missions with sky bands) | the fog palettes copied over the palette area per depth band (`sky_copy_strips`) |
| copies 0,0 <-> 0,256 320x240 | transitions | framebuffer to framebuffer |
| software draw 320,256-335,319 | flight | a fill over the palette area (fog colour, mask bit set) |

So the game reads textures, palettes and image buffers back itself; the
reads are rare (loads, menu changes) but their results go into guest RAM.

## Consequence

An EE copy of only "what the game reads" is most of VRAM (texture and palette
areas), so a sparse EE copy frees little. Freeing the 1 MB means keeping PS1
VRAM in **GS memory** instead and serving the rare reads from there.

## Design

1. **PS1 VRAM as a CT16 image in GS memory** (1024x512, 128 of the GS's 512
   pages). Uploads go straight there (GIF image transfer from the game's RAM,
   no EE copy); fills are GS sprites; copies are GS local transfers (or
   sprites when they overlap).
2. **Textures from it on the GS**: 15-bit pages are sampled in place (CT16 is
   the PS1 pixel). 4- and 8-bit pages are indexed data inside CT16 memory,
   which the GS cannot sample as PSMT4/PSMT8 directly (different block
   swizzles): convert per page on the GS with a texture shuffle (draw the CT16
   page into a PSMT8/PSMT4-compatible buffer channel by channel, the technique
   PS2 titles use for palette tricks), cached per page and version as today.
3. **Palettes** are already CT16 rows: CSM2 can point TEXCLUT straight into the
   VRAM image (no palette cache at all).
4. **Reads** (StoreImage, the palette fades at load, copies the EE must see):
   GS -> EE transfers of just the rectangle (`target_readback` does this for
   targets today). All measured reads are at loads and menu changes.
5. **The software rasterizer** (draws outside the targets, 24-bit screens)
   becomes GS drawing into the VRAM image; 24-bit movie screens already go to
   their own CT24 buffer.

GS budget: targets 160 pages, Z 80, the VRAM image 128, converted 4/8-bit
pages and the movie frame share the remaining 144 (today's 31 texture slots
need 248: fewer converted pages fit, so conversions must be cheap and the
cache LRU).

Gains: 1 MB of EE RAM, the EE-side upload/copy/fill work and the texture
cache's tile bookkeeping. Risks: every texture and palette effect of the game
(depth-band palettes, palette fades, the radar composited in VRAM) moves to GS
paths; the 4/8-bit conversion has to be exact.

## Order of work

1. **Done.** GS-resident VRAM image kept in step with `g_vram` (both
   written), with a test-build compare (GS readback of tiles vs `g_vram`).
2. **Palettes: done.** 15-bit textures sampled in place (TEX0 at the image's
   page, TBW 11; frees two slots per 15-bit page); 4/8-bit pages converted
   on the GS from the image (the texture-shuffle draw), checked against the
   uploads from `g_vram` in test builds before they replace them.
3. The EE-side consumers moved: the far mesh's texel colours
   (`display_texel`, at map load: read back once), the movie frame, the
   StoreImage reads and the palette fades (GS readback of the rectangle),
   the targets' fills from g_vram (from the image instead), the software
   rasteriser (GS draws into the image).
4. `g_vram` removed (1 MB); 720p and 1080i get the image with a smaller
   texture cache (stage 2 frees most of the slots' need).
