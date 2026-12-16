# Native rendering: what still goes through PS1 packets

The original game builds PS1 GPU packets in guest RAM and links them into
ordering tables; the GPU front end (runtime/src/gpu.c) walks those lists and
the GS backend (runtime/src/gs_backend.c) turns each command into GS
primitives. The native build replaces that round trip piece by piece with
**native polygons**: command words kept outside guest RAM with their exact
sub-pixel fractions and depth, handed to the front end per ordering-table
entry (`display_native_poly`) and drawn in batches (`gsb_native_polys`).

## Measured (PCSX2, flight, widescreen, PROF_NATIVE=1)

Per video field, mission 1 with the HUD on:

| Pass | PS1 packet bytes | Polygons with exact sub-pixel | Path |
|---|---|---|---|
| Terrain (game's tiles) | 0 | 100% | native polygons |
| Far terrain (view distance) | 0 | 100% | native polygons |
| World pass leftovers: sky, horizon, ground fill, near-ground subdivided patches | ~2.2 KB | 3-4 of 5 | PS1 packets |
| Effects: trails, glows, flashes, particles, clouds, muzzle flashes, beams | ~1.6 KB | 41-43 of 44 | PS1 packets + packet side channel |
| Models (aircraft, ground objects) | 0 | all | native polygons (2026-11-28) |
| HUD, radar, cockpit, messages | own buffers | (2D: not needed) | PS1 packets |

The **packet side channel** (`gte_packet_note`) attaches exact fractions to a
PS1 packet by its address, so those packets already draw with sub-pixel
vertices; what they still cost is the build-in-guest-RAM / parse-back round
trip.

## Files that still build PS1 packets

By the number of places that link packets (grep of `ot_link`, `link_area`,
tag writes), largest first:

- **HUD and 2D**: hud_radar (40), gauges (14), hud_panels, hud_packets,
  hud_lock_draw, hud_landing, text and kanji glyphs, menus (o134/, o2_*/),
  loading screens, title, mission flow screens.
- **Sky and horizon**: sky, sky_copy, sky_rings, night_sky, horizon,
  horizon_fan, ground_horizon.
- **Effects**: effects_draw, trails_draw, particle_triangles,
  particle_sprites, weather, weather_particles, engine_flames, flashes,
  beams, muzzle_draw, annular_glows, rounded_caps/segments, filters.
- **Models**: model_polygons (stored, lit and depth-cued paths), mesh_draw.
- **Terrain near the ground**: terrain_patch_0 (subdivision of close
  polygons) and terrain_triangle (clipping).
- **Movies and transitions**: movie_effects, movie_border, gmv.

## Order of work

1. ~~Models to native polygons~~ **done**: `model_polygon_list` builds the
   command words locally; ground objects go straight into their world
   entry, aircraft are held per model and handed over in their 39-entry
   local table's order (`model_native_flush`). Effects next: they also
   need draw-mode words (E1h) and sprites, so the native pool has to carry
   any GP0 command, not only polygons.
2. Sky and horizon: a native sky renderer (the sky dome is a fixed mesh: it
   can be drawn straight to the GS with a gradient and no packet parsing).
3. Near-ground terrain subdivision on VU0.
4. HUD: stays 2D; candidates for a native HUD layer drawn at 2x directly.

## The HUD and the PS1 VRAM (2026-12)

The HUD is retained-mode: hud_templates.c builds its packets once (shapes,
glyph sprites, gauges, radar marks) in guest RAM and the game patches only
coordinates, colours and counts every frame (hud_packets.c, hud_radar.c,
gauges.c ...). Those packets are the HUD's data model, not a by-product, so
a "native HUD" means either drawing from them (what the GPU front end
already does) or rewriting the HUD's drawing from the game's state, ~10
files, for a measured ceiling of 1.8% of EE time (AC3_HUD_SKIP drops every
HUD primitive: flight idle 49.8% -> 51.6%). Instead, the backend got
cheaper for everything still drawn from packets:

- **State runs** (gs_state.c): a primitive with the same environment, kind,
  texture page, palette and squeeze as the last one, with nothing else
  having touched the GS state since, skips the state setup (target,
  texture and palette lookup, Z, tile marking): ~90% of the HUD's,
  effects' and menus' primitives.
- **Palette cache** (gs_texcache.c): 16 sixteen-colour palettes per GS
  palette row (512 slots instead of 32), looked up by their colours when
  their VRAM changed. The terrain's fog uploads each depth band's palettes
  over the same place every frame with the same colours, which made the GS
  reload ~70 palettes a frame; now 0-1. Since the PS1 VRAM image in GS
  memory (below) only the fallback: at 480 lines every palette is read
  from the image (CSM2), nothing looked up or uploaded.

PS1 VRAM stays as the game's texture and palette store (the measured reads
and the plan to move it into GS memory: docs/VRAM_FREE.md): the game reads it
back itself (palette fades at mission load, the menus' palette save and
restore, the briefing and hangar captures, the ending, the radar it
composes in VRAM and samples). It lives in GS memory now
(docs/VRAM_FREE.md): the texture area as a CT16 image the palettes are
read from, the framebuffer area in the targets, movies in CT24 frames, and
a 256 KB EE cache of tiles for what the CPU side reads; the 1 MB EE copy is
gone (679 KB more free).

Memory (release ELF, 2026-12, after the far mesh and the VRAM move): the
program ends at 23.55 MB of the EE's 32, ~8.3 MB free. The largest blocks:
far terrain (view distance, far mesh) ~5 MB, guest RAM 2 MB, the movie
encoder's stream and frame buffers 2 MB (unused outside movies), memory
card staging ~1.3 MB, SPU RAM model 0.6 MB, the PS1 VRAM tile cache
0.25 MB (the 1 MB copy is gone).

## Terrain on VU1 (2026-12)

Tiles whose polygons are all past the game's subdivision depth go whole to
the far terrain's VU1 program (game/logic/ports/exe_c/terrain_tiles.c ->
far_terrain.c near_vu_*): no GTE, no per-polygon work on the EE. Their quads
are grouped by the depth band whose palettes the game swaps in as the list
walk goes, and handed to VU1 when the walk reaches each band's entry. Tiles
nearer than that (subdivided, clipped) stay on the game's path.


## The far land and the ground tiles on VU1 (2026-12)

- Far land (VIEW DISTANCE): far_mesh.c bakes, per map and per ring level
  (1, 2, 4, 8 tiles a cell), each vertex's height, colour and the ring
  morph's target (the coarser level's surface there), a few rows a frame
  after the map loads (level 1 is where the corners are kept; levels 2-8
  also transposed, so rows along z are read in place). A strip is two grid
  rows: six DMA REF tags (V2-16 heights, V4-8 colours and coarser colours,
  rows A and B) spread in VU memory by the VIF write cycle (STCYCL 6,1);
  `vu1_land.vsm` places each vertex from the strip's first one and two
  steps, morphs height and colour by view depth, projects and hazes it. The
  EE finds each row's runs of land cells from per-row bit masks. Until the
  grids are baked (and with `g_far_land = 0`) the previous path draws.
- Ground tiles (far and near): each tile's vertices and quads are read in
  place by REF tags (quads in whole qwords, the up to three words past the
  last quad unpacked where nothing reads them) and drawn in one VU1 call
  (`vu1_far.vsm` mode 2: transform, then the quads). Near tiles with terrain
  variety use their kept quads (NvCache in far_terrain.c).
