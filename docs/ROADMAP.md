# AC3ext roadmap

The game logic runs as C (game/). The work ahead, in order.

## 1. Hardware pipelines (now)

Every device on PS2 hardware instead of a software model on the EE:

| Device | Today on the PS2 | Target |
| --- | --- | --- |
| Sound | done: everything on SPU2 core 0 through libsd/sdrdrv (platform/ps2/spu2.c): the 24 voices, and the CD audio as a PCM stream into the sound data input, where the game's CD volume and reverb send apply; no audsrv | — |
| Movies | done: IPU (platform/ps2/ipu.c, frames re-encoded as MPEG-2 intra) | — |
| Graphics | the GS draws everything (runtime/src/gs_backend.c), but into a PS1-sized copy of PS1 VRAM in GS memory | resolution-independent rendering: the display buffers as 2x render targets (sharing the movie framebuffer's GS pages), uploads and copies into them resolved with scaled sprites; then sub-pixel vertices from the GTE for the 3D scene |
| Geometry (GTE) | C model of the GTE | VU0 macro mode for transforms; VU1 microprograms for whole meshes |
| Timing | done: presented and paced on real vertical blanks | — |
| Pads / cards / disc | libpad, game-folder card images, fileXio | done; PS2 memory card saves (libmc) after review |

Each step keeps a host check: the game-visible state (RAM) must stay
identical to the reference; only the output path changes.

## 2. Graphics and timing improvements

- 60 frames per second: the game runs its logic at 30 Hz (two fields per
  frame in flight); render interpolated frames in between, or move the
  simulation to a fixed step with delta-time interpolation for drawing.
- 16:9 widescreen: wider projection and HUD layout, GS display at 640x448
  anamorphic or 854-wide progressive where the TV allows.
- Smooth rendering: no PS1 vertex snapping (sub-pixel GS coordinates from
  the GTE's full precision), perspective-correct texturing on the GS, no
  affine wobble.
- Longer view distance: draw terrain and objects beyond the PS1 far plane,
  with fog to blend.

## 3. Game-file builder (later)

One tool that takes only the user's own files and produces the finished PS2
game folder:

- checks and merges the two discs (done today by tools/prepare_gamefiles.py),
- applies the chosen translation patch (Load Word Team, Project NEMO),
- replaces the music with the 2024 remastered soundtrack when given (done as
  tools/music/match_remaster.py: 23 of the 43 tracks are found in the game's
  music channels; the others are not used in-game in that form),
- re-encodes data into native PS2 formats (textures for the GS, sound
  banks for SPU2, movies for the IPU),
- builds the memory card Browser icons from the user's own model export,
- writes the ready-to-run folder with the ELF.

Nothing derived from the game is ever committed to the repository; the tool
reproduces it from the user's files.

## Game fixes applied in every build

- Mission music (script command 37h): the track fix the Load Word Team patch
  introduced is applied for all translations and the original Japanese data
  (game/logic/mission.c).

## Exact sub-pixel vertices everywhere

The GTE note table finds the fraction of every vertex the game passes through
unchanged (86% of polygons in flight). Full coverage means the drawing code
that builds packets from projected values keeps them in 12.4 fixed point and
hands the fractions over with the packet instead of by value lookup:
about 30 files read SXY (103 sites), mostly effects, particles, trails, flames,
sky, terrain subdivision and model polygons. Plan: a packet side channel
(packet address -> per-vertex fractions) written where the game stores a
vertex, starting with terrain subdivision and model polygons, which carry most
of the visible geometry.
