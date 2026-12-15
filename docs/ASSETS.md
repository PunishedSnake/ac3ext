# Game assets: inventory and migration to PS2-native formats

The game's graphics reach the GS today the PS1 way. The game loads TIM
images into the PS1's VRAM (an image of it in GS memory, `gs_vram.c`), and
the backend converts 256x256 texture pages from there into GS texture slots
when a polygon uses them (`gs_texcache.c`). Models are transformed by the
game's code on the GTE and become GPU polygons, which the backend redraws.
The migration moves each class of asset to a form the GS and VU1 take as
they are, prepared once by the image builder (`tools/resub_build.py`) from
your own discs.

Everything the builder makes from the discs stays on your machine, like the
disc image itself.

## Inventory

`tools/assets/inventory.py GAMEDIR [--csv OUT]` walks `ACE.BPB` (574 entries,
nested containers, Ulz-compressed blobs) and sorts its 50,073 leaves:

| Kind | Count | Size | What it is |
| --- | --- | --- | --- |
| TIM, 4-bit | 17,349 | 30.7 MB | Terrain tiles, model skins, HUD and menu art; 4,681 are 64x64 |
| TIM, 8-bit | 137 | 2.1 MB | Portraits, briefing and title art |
| TIM, 24-bit | 8 | 1.3 MB | Full-screen stills |
| Other data | 25,068 | 77.1 MB | 741 header kinds: terrain grids and outlines (19,814 small records), models, mission scripts, animation, sound banks |

The TIMs land at 3,915 different VRAM positions. The game re-uses the same
spots for different images from mission to mission, so an image has to be
recognised by its content, not by where it goes.

## Stages

### 1. Texture pack (first)

**Status (December 2026):** the builder half and recognition are in.
- `resub_build.py` writes `TEXPACK.BIN`: 6,655 distinct images out of 17,484
  TIMs. `--textures DIR` adds replacements, made from the `<hash>.png` files
  that `tools/assets/texpack.py dump` writes.
- The runtime (`game/platform/ps2/texpack.c`) recognises 98% of the
  game's image loads in a mission and tracks where each one sits in VRAM.
  With the pack, the pictures are identical to the ones without it.
- **Next (1b):** drawing a recognised image's replacement.

**Finding:** the runtime already uploads texture pages as native PSMT4,
PSMT8 and PSMCT16 (the GS swizzles on transfer). So the pack's value is
the replacement path, not a format conversion. Records hold replacements
only; the original pixels are not copied into the pack.

- **Builder:** every TIM becomes a record in `TEXPACK.BIN`, keyed by a 64-bit
  hash of its pixel block (and, separately, of its palette).
  - Pixels go in GS order: PSMT4, PSMT8 or PSMCT16.
  - A 4-bit palette stays a 16-entry CT16 row. An 8-bit palette is stored
    already in the GS's CSM1 order (entries 8..15 and 16..23 swapped in each
    group of 32), so it loads without CSM2 and TEXCLUT.
- **Runtime:** a LoadImage whose rectangle and hash match a record also
  notes the record in a small table per VRAM tile. A texture page made
  entirely of noted records is built in its slot from the records directly,
  with no PS1-format conversion. Pages that are not entirely records
  (render-to-texture, the sky's per-band rewrites) keep today's path.
- **What it opens up:** a record may carry a replacement image at 2x or 4x
  (a PSMCT16 or PSMCT32 texture of its own, sampled with UVs scaled to
  match). That is the way in for remastered and upscaled textures, with
  no change to the game's code.
- **Checks:** with the pack on and off, the golden-frame tests
  (`tools/tests/golden_frames.py`) must match pixel for pixel. Only the
  speed changes.

### 2. Model meshes for VU1

- **Builder:** each model in the pack becomes a VU1 mesh:
  - vertices as V4-16;
  - faces as strips per texture page;
  - UVs and per-vertex normals;
  - its parts and their attachment points, which the game animates.
- **Runtime:** `model_draw` hands VU1 the part's matrix and the mesh
  instead of transforming it on the GTE. The game's own bounding and
  visibility tests stay as they are.
- **LOD:** the mesh builder also writes 2 to 3 reduced levels
  (edge-collapse to about 50% and 20% of the triangles), picked by screen
  size. This is the LOD tool of the later renderer stage; it runs in the
  same pass.
- **Checks:** golden frames at three distances per aircraft type; LOD 0
  must match the GTE path.

### 3. Terrain

The terrain grids and tile textures feed the terrain takeover in the
roadmap. Each mission gets a chunked heightfield mesh with skirts, and a
16-bit texture atlas with mip levels baked by the builder. This replaces
the game's tile polygons for drawing only. Collision and ground targets
keep the game's data.

### 4. What stays as it is

HUD, fonts, menus and movies stay on the PS1 path. They are small, change
every frame, and are drawn as 2D sprites that the GS already takes cheaply.

## Order and size

| Stage | Work | Depends on |
| --- | --- | --- |
| 1. Texture pack | About 1 week | Golden-frame tests |
| 2. VU1 meshes and LOD | 2 to 3 weeks | Stage 1 (textures by record) |
| 3. Terrain takeover | About 3 weeks | Stage 1; reciprocal depth (done) |
