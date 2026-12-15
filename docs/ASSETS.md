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
- **Stage 1b, drawing replacements (in):** a textured polygon whose texture
  coordinates all fall inside one recognised image is drawn from that
  image's replacement, with its coordinates moved to the image's corner
  and scaled. This works on both CPU drawing paths (the game's polygon
  list and the batched native polygons). Formats, chosen by the builder:
  - **PSMT4 or PSMT8 indices into the game's own palette** (formats 3 and
    4): used when every texel keeps its original colour, such as a plain
    upscale or a redraw in the original palette. These follow the game's
    palette swaps.
  - **PSMT4 or PSMT8 with a palette of their own** (median-cut quantised
    when there are more than 256 colours), or PSMCT16: drawn only while the
    polygon's palette in VRAM is the one the replacement was made with.

  **Limits** (the PS2's memory, not the format):
  - 12 texture slots (384 KB of GS memory) are taken from the page cache
    for replacements and their palettes. One replacement is at most 128 KB:
    512x512 PSMT4, 512x256 PSMT8 or 256x256 PSMCT16, so a 2x aircraft skin
    fits.
  - 2 MB of EE memory holds the replacements of the images in VRAM. The
    release ELF leaves about 5 MB of the 32 for heap and stack.
  - Terrain drawn by the VU1 terrain program uses whole 2x pages instead
    (below).

  **Tests** (headless, the test flight):
  - A pack of plain 2x upscales of every image replaces 97% of the textured
    polygons. Only 0.017% of pixels differ, by at most 7 levels: texel-edge
    sampling at the larger size.
  - A red-tinted pack turns the aircraft, the radar and the haze red.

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

## HD ground (December 2026: what stage 3 became)

The VU1 terrain program samples whole texture pages: its coordinates are
fractions of the page. So for it, a 4-bit page that holds 2x replacements
in the game's own palette (formats 3) becomes a 2x page
(`runtime/src/gs/gs_texrep.c`, `texrep_page`):
- the page's texels doubled, from the EE's VRAM copy;
- the replacements laid over them;
- uploaded as one 512x512 PSMT4 texture (four of the replacement slots)
  and drawn with the page's own palette. The game's palette swaps per depth
  band still apply.

Up to four such pages are kept. They are rebuilt when the page's pixels or
the set of loaded images change, and none used by the terrain batch being
built is evicted. The replacement area is 20 slots (640 KB) when a pack has
replacements.

**Tests** (headless):
- Plain 2x upscales: 0.022% of pixels differ, as for stage 1b.
- A pack with every index scrambled changes 82% of the ground's pixels,
  which shows the 2x pages are what is drawn.

The original stage 3 plan (a heightfield mesh of our own, atlases with
mipmaps) is not pursued:
- AC3's terrain is not a heightfield in the files: it is the game's own
  polygon tiles.
- The PS1's 4-bit textures cannot be averaged into mipmaps without leaving
  the game's palettes.
- The profile shows the terrain transform is not what limits the frame.

## Maps (December 2026)

`tools/assets/terrain_map.py` reads a mission map from the disc. Its
docstring has the format. `list` names the map entries (57 of them, BPH 6
to 63). For a map it writes a 16-bit height map and a colour map: the
average of each quad's texture area through its palette, times its vertex
colour.

How a map is built:
- **The grid:** 256 x 256 tiles, each 2048 units.
- **The tile models:** a few hundred reusable ones (Mission 1: 432, 394 of
  them used); the mountains are a handful of modules repeated.
- **The images:** placed in PS1 VRAM by their headers, as the game loads
  them.
- **In RAM:** the whole map is resident during a mission, so the game does
  not stream the map's geometry. The far terrain already draws any tile of
  it.

This is the ground work for a baked far mesh: a pack of low-polygon,
textured distant terrain per map, drawn in the fog behind the game's tiles.

## Mipmaps (MIPMAPS, default on)

Replacement images larger than the original (scale 2 or 4) get up to three
smaller levels when they are loaded (`runtime/src/gs/gs_texrep.c`): each
texel from the 2 x 2 above it, the mean colour of the opaque ones (two or
more transparent: transparent). Indexed images keep their palette: of the
four, the index whose colour is nearest the mean. The levels go in whole GS
pages after the image (four slots at most in all). Per polygon the level
offset K comes from the polygon itself (half log2 of texels per pixel, less
log2 of its mean depth for perspective-correct polygons); the GS adds
log2(depth).

The ground pages drawn by VU1 (gs_vu1_far.c: the tiles in front of the
camera since the terrain takeover, and the far tiles) get theirs from
`page_mips()` (gs_imgcache.c): three levels of the 4-bit page (128, 64 and
32 texels a side) through the page's palette, kept in the image-cache arena
and made again when the page's VRAM changes. Under a 2x page (HD ground) the
original page is level 1. The level offset is fixed per frame (a tile has 64
texels over 2048 units: K = -log2(32 h s), one more at 2x).
