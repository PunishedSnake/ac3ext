# AC3ext roadmap

The game logic runs as C (game/). The work ahead, in order.

## 1. Hardware pipelines (now)

Every device on PS2 hardware instead of a software model on the EE:

| Device | Today on the PS2 | Target |
| --- | --- | --- |
| Sound | done: everything on SPU2 core 0 through libsd/sdrdrv (platform/ps2/spu2.c): the 24 voices, and the CD audio as a PCM stream into the sound data input, where the game's CD volume and reverb send apply; no audsrv. Repacked XA plays from SPU2 voices. The PS1 sound model the game reads back (envelopes, positions, the decoded areas) stays exact; its CD input is worked out only where the game reads it (2026-12) | the remastered music as SPU ADPCM (measured under 1% of EE time as PCM: not worth its quality loss so far) |
| Movies | done: IPU (platform/ps2/ipu.c, frames re-encoded as MPEG-2 intra) | — |
| Graphics | done: the GS draws everything (runtime/src/gs_backend.c) into 2x render targets (RESOLUTION), uploads and copies resolved with scaled sprites; sub-pixel vertices from the GTE for terrain and models; VU1 for the far land and ground tiles | sub-pixel vertices for the remaining CPU-built effects (below); model meshes on VU1 |
| Geometry (GTE) | the exact GTE as native C, one function per command word the game uses (2026-12, checked against the general path in test builds); VU0 macro mode for terrain, far land and terrain variety maths; VU1 for the far land, the far and near ground tiles | the drawing-only GTE users (clouds, model lighting, effects) on VU0/VU1 (~2% of EE time left); VU1 microprograms for whole model meshes (the game reads model GTE results back: an exact path has to stay) |
| Timing | done: presented and paced on real vertical blanks | — |
| Pads / cards / disc | libpad, game-folder card images, fileXio | done; PS2 memory card saves (libmc) after review |

Each step keeps a host check: the game-visible state (RAM) must stay
identical to the reference; only the output path changes.

## 2. Graphics and timing improvements

- 60 frames per second: the game runs its logic at 30 Hz (two fields per
  frame in flight); render interpolated frames in between, or move the
  simulation to a fixed step with delta-time interpolation for drawing.
  Status (docs/FPS60_AUDIT.md): after the December 2026 speed work the EE
  is ~70% idle in combat (PCSX2, PC-sampled); an in-between frame would bring
  it to ~55% busy. Next: console measurements of the CONSOLE=1 build, then
  the in-between frame (upstream's smooth_capture design).
- Done (docs/ENHANCEMENTS.md): 16:9 widescreen (anamorphic, HUD WIDTH),
  2x resolution and 480p/1080i output, sub-pixel vertices, perspective-correct
  textures, a Z buffer, VIEW DISTANCE (the far land on VU1, FAR DETAIL).
  Edge antialiasing (GS AA1) was tested and dropped.
- Left: exact sub-pixel vertices for effects, particles, trails, flames and
  sky (below); model and object draw distance / LOD; a banding-free sky.

## 3. Game-file builder (tools/resub_build.py; in progress)

One tool that takes only the user's own files and produces the finished PS2
game folder:

- checks and merges the two discs, applies every translation patch given
  as its own language (done: tools/resub_build.py, language menu at boot),
- replaces the music with the 2024 remastered soundtrack when given (done:
  --music runs tools/music/match_remaster.py: 23 of the 43 tracks are found in the game's
  music channels; the others are not used in-game in that form),
- re-encodes data into native PS2 formats (textures for the GS, sound
  banks for SPU2, movies for the IPU),
- builds the memory card Browser icons from the game's own aircraft models
  (done: MiG-33, X-49 after every ending; list, copy and delete icons),
- writes the ready-to-run folder with the ELF.

Nothing derived from the game is ever committed to the repository; the tool
reproduces it from the user's files.

## 4. Native asset formats

What the game still loads in its PS1 form and converts while it runs, and
the PS2-native form each should take. Measured with the EE PC sampler
(PCPROF.CFG, TEST_SCRIPT flight with the disc's XA music, PCSX2, 2026-12):
the frame waits (gsb_present, to_vblank) are about 40% of EE time, i.e.
idle; the rest is ranked below where an asset is involved. Per 600-field
window: menus and briefings are ~75% idle, flight 23-36% idle, so flight
costs count most. (PROF_NATIVE builds' per-command zone bookkeeping inflates
exec_gp0; profile with PCPROF.CFG on a TEST_SCRIPT build without it.)

| # | Asset (PS1 form) | Converted at run time by | Cost measured | Native form | Status |
| --- | --- | --- | --- | --- | --- |
| 1 | Sound effects' play state (SPU ADPCM) | the PS1 SPU model in platform/spu.c, kept beside SPU2 for what the game reads back (envelopes, positions, flags, voices 1/3 capture) | 10.3% overall, 12-13% in flight (the largest cost there) | a state-only pass per voice (mix_state); later block-stepping and closed-form envelopes | **done**: mix_state per voice, and for the 22 voices whose output nobody reads, the frames between envelope steps in one stretch (samples a block at a time). Exact: test builds compare it with the frame mixer every 16th field (0 mismatches). In flight 12.3% -> 1.4%; flight idle 23-36% -> 40-43%. Then (2026-12): voices 1 and 3, whose output the game reads, work out their envelope rates once per envelope step instead of every frame (envelope_rates 1.5% -> gone), and the CD's frames go into the decoded areas in runs. Still checked: 0 mismatches in 576 checks. |
| 2 | 2D/UI and the remaining 3D (PS1 GPU command lists) | exec_gp0 and the GPU front end (runtime/src/gpu.c) | 7.1% overall, but mostly in menus and briefings (75% idle there); in flight it is below the top entries | GIF packets built directly (native 2D, native effects; NATIVE_RENDER.md) | **started**: frame clears fill whole 64x64 tiles inside render targets on the GS only, no EE copy (1.5 ms a clear); flat opaque rectangles the GS cannot take are filled row by row (a 480x240 one took 26 ms); the game's 2x1 copy-onto-itself GPU syncs are skipped (each read a GS tile back); GS read-back checks visit only the tiles touched; a texture page whose VRAM changed reloads only its changed 64x64 tiles (the sky recomposes a 16x64 strip of its page ~16 times a frame: 32 KB -> 8 KB each). exec_gp0 7.1% -> 3.4%; GPU list 4.1 -> 3.4 ms a field in flight. Then: small VRAM writes go straight into cached texture pages (the sky's strips: 2 KB each, the page stays valid); palettes inside one tile get a 64-entry version-checked table; idle ordering-table entries are skipped in a tight run (the walk 2.4% -> 0.5%); ClearOTagR stores straight into RAM (1.2% -> 0.3%). Measured on a TEST_SCRIPT build without PROF zones: the whole non-native 2D path is now ~2.5% of EE time in flight (palette lookups 1.0%, tile marking 0.6%, the walk 0.5%, texture pages 0.4%) — a HUD rewritten as GS sprites would save about 1%. Measured since (2026-12, AC3_HUD_SKIP test switch in runtime/src/gpu.c, which drops every HUD primitive): flight idle 49.8% -> 51.6%, so the HUD's whole draw cost is 1.8% of EE time, the ceiling for a native HUD. The HUD's packets are game state (guest RAM the game itself rewrites every frame, ports/exe_b/hud_packets.h), so a native HUD still builds them and only replaces the draw: about 1% to win for a rewrite of ~10 files. Parked behind the items with larger costs; the HUD stays on the PS1 packet path. Done instead (2026-12): state runs and the palette cache for everything still drawn from packets (docs/NATIVE_RENDER.md, 'The HUD and the PS1 VRAM'): flight idle 50.2% -> 51.5%. The sky's palette sets really change per band (~48 palette loads a field); a content-addressed palette cache was tried and cost more than it saved. |
| 3 | Textures (TIM 4/8/15-bit, CLUTs, in a PS1 VRAM copy) | the texture cache (gs_texcache.c): VRAM bookkeeping, slot conversion, palette rows | ~1% (texture_slot, mark_drawn, readback) | GS-ready PSMT4/PSMT8 pages and CSM1 palettes made by the builder, uploaded as-is | **native already**: checked 2026-12. The cache uploads a page's VRAM words as they are into PSMT4/PSMT8/CT16 (the formats line up bit for bit) and palettes as CT16 rows (PS1 15-bit colour is GS RGBA5551). Nothing is converted, so builder-made textures cannot save anything: what costs is the bookkeeping of a VRAM the game rewrites as it plays (palette per depth band, sky strips), handled by item 2. |
| 4 | Models (GTE fixed point, PS1 polygon packets) | the native renderer, per frame (gsb_polygon, gte_*) | ~4% | pre-built VU1 packets with float vertices | models are native polygons already (no PS1 packets, 2026-11-28); what is left is the GTE transform per vertex (RTPS/RTPT: gte_op_slow ~2%). VU1 would move it off the EE but the game reads the GTE's results back (screen positions, depths, flags) for culling, sorting and targeting, so the exact fixed-point GTE has to run anyway: renderer rebuild with a GTE-exact VU1 path, its own project. |
| 5 | XA music and voices (XA ADPCM in disc sectors) | xa_decode + xa_resample on the EE | ~1% | SPU ADPCM streamed by two SPU2 voices at the stream's own pitch: XA sound units and SPU blocks share the same 28-sample, 4-filter ADPCM, so the builder can repack them losslessly, no EE decode or resample at all. (Pre-decoded PCM was ruled out: about 2 GB for 2.9 h of XA.) | **done**: resub_build.py repacks the disc's 152,099 XA sectors in place as its last disc step (tools/ac3lib/xa_spu.py; bit 7 of the coding byte marks them; there are no 8-bit ones). spu2.c plays them with core 1's voices 0/1 from a 28-sector ring per channel at the stream's own pitch, keeping cd.c's volumes, mute and fades; the EE no longer mixes CD audio into the PCM stream. The game's sound model still decodes the sectors (it reads the decoded CD audio back for the radio's waveform), so xa_decode stays and costs the same; the gain is one resample less in the output path and SPU2-quality interpolation. MUSIC/ replacements and unrepacked images keep the PCM path. |
| 6 | Movies (STR: MDEC run-length blocks) | ipu.c re-encodes every frame as MPEG-2 intra on the EE | movies only | the builder writes the MPEG-2 intra frames (ipu.c's encoder, run once); the player feeds them to the IPU | **reconsidered** 2026-12: a movie keeps the EE ~56% idle, and the game's own code undoes the STR Huffman coding as it plays (that has to run for the game state), so pre-made frames would only remove the re-encode (~5% of EE during movies) for a disc's worth of extra data (escape-coded MPEG-2 is larger than STR). Done instead: ipu.c's bit writer writes whole bytes (escape, run and level in one 24-bit write), the same bitstream. |
| 7 | Disc image (raw 2352-byte sectors) | disc.c strips sector headers | <1% | 2048-byte sectors for data, XA kept in its own stream file | **not worth it**: measured <0.1% (disc_read) and loads wait on the PS1 CD timing the game expects, not on the EE. The game reads XA subheaders and Form 2 sectors through the CD model, so a split image needs a translation layer for no gain. A faster-loading option would change the CD model's timing instead (its own item, with the game's timing checked). |
| 8 | Data packs (ULZ-compressed) | ulz_decode at every load | loads only | measure load times first; store the hottest packs uncompressed if it pays | **measured, not worth it**: ulz_decode is 0.2-0.3% of EE time in load windows, which are otherwise idle waiting on the CD timing. |
| — | Sound effects' samples (SPU ADPCM) | nothing: SPU2 plays the PS1 format | — | — | native already |
| — | Saves (PS1 card image) | card_store.c stores it as files | — | — | fine as is |

Each conversion keeps the game-visible state identical (host check, or an
in-build comparison like item 1's) and is made only from the user's files.

## Mission Builder (design)

An in-game mission editor (DualShock 2, digital buttons): a tile set and an
empty sea or a game map, stamps of the set's maps, units with behaviour
presets, objective templates, saved as AC3M files on the memory card (in
the game's save folder), USB or the HDD. Design and the research so far:
docs/MISSION_BUILDER.md. First: finishing Free Flight (docs/FREE_FLIGHT.md).

## Game fixes applied in every build

- Mission music (script command 37h): the track fix the Load Word Team patch
  introduced is applied for all translations and the original Japanese data
  (game/logic/mission.c).

## Exact sub-pixel vertices everywhere

Done for terrain (native polygons) and stored-colour models (packet side
channel). Left: the CPU-computed vertices of effects, particles, trails,
flames and sky (about 25 files that read SXY and offset it), terrain patch
subdivision near the ground, and the lit and depth-cued model paths' own
packet layouts. Each needs its packet-building code to keep 12.4 coordinates
and note them with gte_packet_note.

## Frame budget

PROF_NATIVE zones in flight (PCSX2, widescreen, 1.6x view distance): terrain
3.5 ms, far terrain 1.5, GS state changes 1.6, effects 1.0. Next: cheaper
texture/palette switches in the GS backend (most native terrain batches change
palette every polygon) and native effects.

December 2026, Mission 1 combat (`fire` flight, VIEW DISTANCE 2), zones per
field: draw passes 3.85 ms (6.1 before the VU work: world 1.95, far land
0.80, models 1.08, effects 0.60), GPU list walk 3.47 (4.0), tick 0.56, GTE
0.68. PC-sampled (tools/tests/harness/pcprof.sh), the EE waits ~70% of the
time (33% before). Largest EE costs left: the far tiles' VU1 packets
(`gsb_vu_far` ~4.5%) and picking (`far_terrain` ~3%), texture binding
(`tex_bind` ~3%), model lighting (`nc` ~2%), the native draw list (~2%).

## Speed work, December 2026 (done)

Each item kept the game-visible state exact (a check in test builds where
one was possible) and the old path selectable. Measured as above.

| Change | Where | Combat EE |
| --- | --- | --- |
| GS stream as a DMA source chain; data already in EE memory read in place by REF tags (VU tiles, far land grids, kept quads); the cache written back once after such data changes | runtime/src/gs/gs_core.c, gs_vu1_far.c | ~1.4 MB a frame less copying (console) |
| Profile builds no longer run the GS packet checker (it was ~0.7 ms a field of every earlier profile); the checker walks the chain in place (2 MB less in test builds) | gs_core.c, gs_check.c | measurement fix |
| Ring morph on VU0; corner lookups without the bake's register saves | game/logic/ports/exe_a/far_mesh.c | far mesh 4.8 -> 3.0 ms a call |
| Far land on VU1 from baked grids (per ring level: height, colour, the morph's target; DMA REF + VIF write cycles; `vu1_land.vsm`) | far_mesh.c, gs_far_mesh.c, runtime/src/vu/vu1_land.vsm | 13.7% -> <0.5%; idle 33% -> 51% |
| Terrain variety on VU0 and kept per tile (corner factors, a near tile's changed quads) | game/logic/terrain_variety.c, far_terrain.c | 9.6% -> 1.3%; idle -> 58% |
| VU tiles' quads by REF whatever their count; single-band near tiles straight from the kept quads | gs_vu1_far.c, far_terrain.c | memcpy 3.6% gone; idle -> 60.5% |
| VU1 tile vertices and quads in one call (mode 2 of `vu1_far.vsm`) | vu1_far.vsm, gs_vu1_far.c | idle -> 65.6% |
| Far tiles read far_mesh's native grid | far_terrain.c | small |
| Native GTE: one function per command word (`ac3/gte_ks.h`, `gte_k_*`) | game/platform/gte.c, game/logic/port.h | ~3% gone; idle -> 68% |
| CD audio into the sound model by runs, worked out only where read; faster XA decoders; PCM stream filled in runs | game/platform/spu.c, cd.c, platform/ps2/spu2.c | ~4% gone; idle -> ~70% |
| CONSOLE=1 build: no log, no host: probe | Makefile.native, platform/ps2/glue.c | console only |

Not done, on purpose: the remastered music as SPU ADPCM (its PCM path is
under 1%); the drawing-only GTE users on VU (~2% left).

### Dense maps and view changes (16 December 2026)

The native model path now projects a part in one VU0 stream. A part of
165 vertices needs one matrix load instead of 55. This is a count from
the loop bounds. Test builds compare the two paths over screen positions,
depths, fractions and the 64 GTE registers. The host test exercises the
scalar version. The VU0 comparison still needs an EE run.

The model face test uses the same sixteenths of a pixel as the GS. A thin
face can have zero area at integer precision. The GTE keeps its integer
NCLIP result. Whole VU tiles now register their own world table so a
camera with no other geometry still starts Z drawing. The HUD drains
only that table's near tiles.

The near tile path used individual depth slots as palette groups and
lost quads beyond the first 17 distinct slots. The hook precedes the
palette upload at b, so the first slot using that palette is b-1.
There are at most 18 regions. A tile that cannot fit goes back to the
ordinary terrain path before any group is submitted.

Synthetic host comparison against dab23dd7c, using the 64 quads in
`tools/tests/render_dense.c` with 64 different depth slots:

| Palette regions touched | Previous records / quads sent | New records / quads sent |
| --- | --- | --- |
| 1 | 17 / 17 | 1 / 64 |
| 18 | 17 / 17 | 18 / 64 |

The single-region case reads the aligned model directly. Record counts
do not measure frame time. Build commands are at the top of
`tools/tests/render_dense.c` and `tools/tests/render_walk.c`.

For comparisons, set one of `g_model_stream`, `g_model_subpixel_cull` or
`g_near_bands` to zero. The old grouping still falls back on overflow.
Before enabling interpolated frames, compare the affected missions using
`research_mission=N+1` in the harness, cycle the camera in steep banks
and check terrain fog, decals and translucent geometry. Compare the
model and list zones and missed fields on console. Keep the existing
30 Hz simulation and presentation until those measurements are available.

### EE and graphics follow-up (16 December 2026)

- The two model lighting commands keep the first matrix result in local
  values. A signed 16-bit dot product of three terms fits the 44-bit MAC.
  The colour matrix still checks overflow. Set `g_gte_model_light=0` for
  the general implementation. The host test compared all 64 registers for
  50,000 inputs per command, including extreme signed values.
- VU0 starts the perspective division before the independent XY clamps.
  Its setup cache now compares each projection input separately.
- Aligned tiles larger than one chunk send the first chunk with the
  vertices. For 64 quads this changes four VU1 calls to three, or seven
  to six with detail. Set `g_vu_far_first_chunk=0` for the previous split.
  The host test checks the split for 1 to 8192 quads at both chunk sizes.
- The image cache protects mip blocks and records while preparing VU
  materials. Wrapped pages restore the base texture filter. Test with
  MIPMAPS, HD ground and GROUND DETAIL together and check the sky edges.
- Linux Actions runs the synthetic renderer checks and builds a separate
  `ac3native-console` artifact on non-tag runs. Verify its SHA256SUMS
  before deploying. Calls and register comparisons above are host checks.
  Frame timing, VU execution and picture comparisons still need a run.
