# AC3ext roadmap

The game logic runs as C (game/). The work ahead, in order.

## 1. Hardware pipelines (now)

Every device on PS2 hardware instead of a software model on the EE:

| Device | Today on the PS2 | Target |
| --- | --- | --- |
| Sound | software mixer (platform/spu.c) on the EE → audsrv | the 24 voices on SPU2 core 0 through libsd/sdrdrv (same ADPCM format, same ADSR); XA music into SPU2's PCM input |
| Movies | software MDEC (single precision) | the IPU (MPEG-1 style DCT/colour conversion in hardware) |
| Graphics | PS1 command stream → runtime GPU emulation → GS | the game's draw calls straight to GS packets over PATH3/VIF1, no PS1 VRAM emulation |
| Geometry (GTE) | C model of the GTE | VU0 macro mode for transforms; VU1 microprograms for whole meshes |
| Timing | game clock runs as fast as frames present | real vertical-blank pacing (60 Hz NTSC fields) |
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
- replaces the music with the higher-quality AppenDisc tracks when given,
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
