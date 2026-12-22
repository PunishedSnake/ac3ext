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

## Removing the PS1 layer (plan, December 2026)

Rules for every stage: docs/RENDER_CONTRACT.md (one renderer: name what a
change touches, one source for shared rules, loud limits, old paths
selectable, exact A/B, combinations of switches).

**Qualification of the native renderer** (`d1ac352` reference against
`a6c7180`, `render_ab.py`, turn/dive/fire at 4x and 8x plus legacy): with
the game taken off real time in test builds (far reach and CD catch-up,
see the contract), turn, dive and fire match exactly in RAM, VRAM and both
targets at 4x and 8x. Legacy matches in RAM and differs in two pixels by
one step: the VU1 model path (`g_native_vu_models`) against EE emission, a
thin textured object (stage 3). With the texture cache on (the normal
settings) the VU1 model path never runs: every model polygon goes the EE
way (stage 3).

**Where the EE time goes** in combat (Mission 1 `fire`, VIEW DISTANCE 2 at
full reach, test build with the checks off, PCSX2, PC-sampled, before
stage 1): waiting for the vertical blank 36% (`wait_vsync` 22% and the
pacing loop inlined in `gsb_present` 13%); terrain page mip levels 15%
(`mip_down`) plus 3.5% reading their pages back (`vram_read`); CD audio
about 9% (`xa_resample_out` 3.4, `dev_audio_submit` 2.9, `read_next` 1.6,
`dev_spu_pump` 0.7, `stream_fill` 0.5); the view distance's own work about
16% (`tv_quad` 7.7, `far_terrain` 4.5, `vuf_batch` 2, `haze_slot_of` 1.8);
EE polygon emission about 4% (`native_draw_list_body`, `tex_bind`).
Earlier figures (70% idle) came from test builds whose far reach had
shrunk to about half: this is the first measurement at full reach.

Stages, largest measured first:

1. **Terrain page mip levels.** The levels of a 4-bit terrain page are
   made per page and palette position; per 300 frames ~400 are new and
   250-580 rebuilt after eviction (the `terrain mips` heartbeat line), each
   three reductions of a 256x256 page read back from PS1 VRAM.
   - 1a, done: `mip_down4` (gs_mip.h) gives `mip_down`'s bytes from a table
     per palette (a 2x2 block's result depends only on its four indices);
     16x faster on the host, exact (host test, and the `mip check` in test
     builds). In PCSX2 the frame is then limited by VU1/VIF at full reach,
     so the time moves to waiting (`vuf_batch`); the tail shortens: OT
     p99 25 to 19 ms, worst frame 25.4 to 19.5 ms. `g_mip_table` /
     `AC3_MIP_TABLE=0` is the old path.
   - 1b, done: the levels stay. Per window the terrain asks for only 34-40
     page and palette pairs, but the one LRU over pages, images and levels
     (41 slots, 192 records, a little over capacity at 8x) evicted exactly
     the levels the next frame needed. Levels drawn with in the last two
     frames are now kept while anything else can go (`g_mip_keep`), the
     record table holds 512 (`IMGC_N`, record numbers in 16 bits), and the
     levels' version includes a hash of the palette's colours (they stand
     for the colours, not the palette's position). Builds per window: 650-
     1,000 down to 0-18; `vram_read` left the profile. The A/B differs in
     ~0.2% of pixels at 8x, by up to 4 steps: the old thrash drew 21% of
     terrain material requests without their levels (5,567 of 26,303 in a
     heavy window, the `drawn without levels` counter; a build with the old
     policy matches the reference exactly and shows them). The levels
     themselves are proven unchanged: a check in test builds remakes kept
     levels from the current page and palette (2,560 checked, 0 stale).
     Intended: the MIPMAPS setting now applies everywhere it asks to. A/B
     at 8x: turn 0.18% of pixels (up to 4 steps), dive 0.07% (a distant
     band and one tile edge, up to 40 steps), fire and legacy a pixel or
     two; with the old policy turn matches exactly and dive to 3 pixels
     (stage 3's).
   - 1c, done in part (22 December 2026): the pages go to their slots while
     the map loads, and each page has one set of levels for all palettes
     that show different parts of it (gs_mip_cells.c): 9 sets for a city's
     125 page and palette pairs, resident for good. The pages are still
     copies of the PS1 VRAM image.
2. **CD audio** (~9%): XA voices and CD music as SPU2 ADPCM streams the IOP
   reads from the disc (the builder transcodes; ADPCM quality agreed), the
   EE only keeping the sector accounting the game observes (voice ends that
   scripts wait for) on the logical clock.
3. **Models on VU1 with the texture cache on**, done: `vu1_tris` takes S
   and T per texel from its constant row (su, sv), and a cached image's
   coordinates go moved to its corner (scale 1, so still bytes); HD
   replacements stay on the EE. With the normal settings, model polygons
   on VU1 went from 0 to all (90,148 of 90,148 in a turn window).
   `g_vu_images` 0 puts images back on the EE. Open: one projection and
   division rule for the EE and VU1 (a few pixels a scene differ by a step:
   3 in dive, 1 in fire, the legacy two), next.
4. **No guest ordering tables, then no PS1 packets.** Step 1, in progress:
   native links (`display_link_chain`, gpu_hooks.c). `ot_link` and a new
   `ot_link_chain` (a chain linked through its packets' tags) keep the
   link outside guest RAM, per node, newest first, retired when the game
   clears the table (`gpu_clear_otag_r`) or relinks the packet; chains
   that join ordering tables stay in guest RAM; anything else falls back
   to guest linking. 79 hand-written links in 50 files now go through
   them (the AddPrim, AddPrim-with-length and chain idioms). With
   `g_native_links` 0 the build matches the reference (the rewrites are
   sound). On (the default): every link in flight goes native (~6,000 per
   600 fields, 0 left to guest RAM). A node's links run after its hooks
   (after a world entry's native polygons, after the HUD marker leaves the
   world): with that the HUD is right. Known, open: fire differs in 0.73%
   of the picture, all effects: the sun's glow is missing, a missile trail
   and a lens ring differ, some sky sprites. Those producers (flashes.c and
   others) also overwrite an entry (`mem_w32(ot, packet & 0xFFFFFF)`),
   which on the PS1 drops what was linked there before; native links do not
   model that yet. (Since then: every in-mission producer converted, the
   walk's hooks see natively linked packets, `fx_record` steps by packet
   length, the table guard needs a zero-length tag; fire with links off
   against on: 0.002%, four pixels of the altitude gauge. The debug trace
   lists the walk: two builds' traces diffed find the first difference.)

   Step 2, started: **draw records** (`ac3/gs_rec.h`). A record is a
   primitive's own values (corners, colours, UVs, CLUT, page; or a drawing
   state word), filled by the producer in EE memory, in a ring
   (gpu_hooks.c, 8,192, a run found overwritten when drawn is skipped and
   counted). `display_link_records` links a run to a node like a packet
   chain; the walk draws it there (`draw_records`, gpu.c) through the same
   emission as parsed packets: the backend's `gsb_polygon` and `gsb_rect`
   are now decode plus `gsb_poly` / `gsb_rect_rec` (proven an identity:
   fire matches exactly, RAM included). Where the node is in no known table
   or native links are off, `gr_link` (logic/draw_records.c) writes the run
   out as packets and links them as before.
   - The sky, done (`g_sky_records`, 0 the packets): `draw_sky`,
     `horizon_draw`'s bands and fill, the stars, the cloud cylinder. The
     functions keep one geometry and branch only where they emit
     (`g_sky_emit`). Test builds run the packet way too, every frame, into
     the packet area the records leave unused (not linked), read the
     packets back as records and compare (`gr_check_packets`): 600 of 600
     frames the same; fire A/B against the packet build: both targets and
     VRAM exact (RAM differs only where later packets now start: the sky no
     longer takes room).
   - **The flight frame, staged** (`g_fx_records`, 0: packets in guest RAM
     as before). Rewriting ~45 producers' write sites one by one was not the
     way: their packet code stays, but `draw_passes` opens a *stage* for the
     whole frame. The frame's packet cursor (`G_WORLD + 20`) starts at
     `GR_STAGE_BASE` (0x80200000), EE memory right behind the guest's 2 MB (the
     inline accessors of game/core/mem.h reach both with one compare). Every packet the effects, segments, models,
     world, sky, offsets and bars build lands there, never in guest RAM.
     `ot_link` / `ot_link_chain` of staged packets: to a table's node, a
     native link of its own kind (`display_link_staged`: the node's order
     and the native polygons' keys see it at once); to anything else (a
     scratch bucket, a staged packet, a staged table's entry) linked in that
     memory as the PS1 links. When the stage closes (`gr_stage_close`) each
     staged link's chain is read once into records (lines and polylines as
     segments, VRAM copies, uploads and fills as their words for the GPU:
     stage 6's, an entry of a staged table as a marker for the hooks keyed
     to it), each record keeping its packet's address for the walk's hooks
     (far land, keyed polygons). The PS1 command layout survives only as the
     producers' scratch format, read once; no guest packets, no links in
     guest RAM, no parsing in the walk for those passes.
     - Sub-pixel notes: a record's own `frac` (gte_poly_notes_given); staged
       packets' notes in their own table, one slot per 16 bytes of the stage
       and stamped per stage (the 64 KB-periodic table let packets 64 KB
       apart take each other's notes).
     - Checked with the draw trace: the debug trace now logs every polygon,
       rectangle and line fully decoded with its fractions (`poly`, `rect`,
       `line`), whatever it came from. Fire, fields 7896-7903, packets
       against records: 1,389 draws, identical but one quad's fractions. That
       one is the old path's fault: its notes table accepts a note two lists
       old, so a packet at a reused address took a stale note (one quad of a
       glow group with fractions where fx_record noted none of the group).
       A/B against the packet build: one target differs in 6 pixels (that
       quad), the rest exact.
     - Loud: a staged chain met again ends (the PS1 would loop), counted;
       chains that go on outside the stage, unknown commands, staged
       packets linked raw into guest RAM, an overflowing stage: logged.
       Stage use in fire: under 10 KB of 256 KB.
     - Retained flight markers and brackets now snapshot into ordered
       runs at the two original link sites (g_hud_records). Their source
       blocks stay double buffered. Scale and attitude patches still use
       the original addresses. A failed preflight falls back as a unit.
       Front end and movies still have separate loops.
     - Complete staged fills, copies and uploads are typed records
       (g_transfer_records). The parser and records share GS ownership
       functions. Split transfers still need a stream and the original
       VRAM model remains. See the latest entry in HANDOFF.md for tests.
5. **The GTE's general handler** for the remaining dynamic operations
   (~33,000 per 300 frames): drawing users to VU0/VU1; logic users keep
   exact native functions.
6. **PS1 VRAM as the store**: once 1c and 4 are done, the VRAM image only
   for what the game reads back (menus, captures, the radar).

Not in this plan: the guest RAM model (the game's data in a 2 MB PS1
address space, `mem_r32`). That is the game's data layout, not a device:
replacing it means rewriting the game's structures, a separate project.
