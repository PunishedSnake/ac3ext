# Handoff: taking over AC3ext development

Written December 16, 2026 for the next assistant working on this repository
(it was last worked on with Claude). Read this first, then
[ROADMAP.md](ROADMAP.md) and the document for whatever area you touch.

## What the project is

AC3ext ("Ace Combat 3: Electrosphere Re-Sublimation") is a native PlayStation 2
edition of the Japanese Ace Combat 3. The game logic is C (`game/`), rewritten
from [sal063's AC3-decomp](https://github.com/sal063/AC3-decomp) and the
original code; it runs on the EE against models of the PS1 devices the game
expects (`game/platform/`), and draws through a native GS/VU backend
(`runtime/src/gs/`, `runtime/src/vu/`). `tools/resub_build.py` builds the
game folder or a disc image from the user's own discs (the user supplies
everything: the repository holds no game data).

Repository: `PunishedSnake/ac3ext`, branch `main` (commit directly; pushes
go straight to main).

## Rules the owner has set (keep to them)

1. **Never commit anything derived from the game**: game data, patched
   images, generated C from the game's code, memory card images, audio made
   from the user's files, `TEXPACK.BIN`, RAM/VRAM dumps, golden frames or
   their PNGs, debug dumps (ZBUF/WORK/DBGFRAMES/DBGTRACE). Build and test
   locally only.
2. **sal063's permission** covers using AC3-decomp on the condition that
   the code is rewritten as documented native PS2 C. Do not paste upstream
   code; do not modify a local AC3-decomp checkout.
3. **Do not recreate the game's HUD art or logo.**
4. **Legacy features stay, disabled**: a new path becomes the default, the
   old one stays selectable (a setting or a variable such as
   `g_far_land`, `g_far_mesh_vu`, `g_ring_morph`).
5. Never force-push; do not delete remote branches.
6. Commit messages: a short title, then what changed and why, and how it
   was checked and measured (see `git log` for the style). Add your own
   attribution trailer if your setup uses one.
7. Documents are written in plain British/international English, short
   declarative sentences, measured numbers with how they were measured.

## Building

ps2dev toolchain (`ee-gcc`, `dvp-as` for the VU programs), then:

    make -f Makefile.native BUILD=build/native -j          # release (PCSX2)
    make -f Makefile.native CONSOLE=1 BUILD=build/console  # for real hardware
    make -f Makefile.native TEST_SCRIPT=1 BUILD=/tmp/gt    # test build (checks on)
    make -f Makefile.native DEBUG=1 BUILD=/tmp/gd          # debug build (docs/DEBUGGING.md)

`EXTRA="-D..."` adds compiler flags (test switches). The flags stamp
rebuilds everything when switches change. `tools/package_release.py ELF OUT`
packs a release (ELF, the builder tools zip, SHA256SUMS). Releases for the
owner's console tests should be `CONSOLE=1` builds (no serial/file logging).

Memory: the release ELF's static size is ~27.4 MiB of the 32 MiB (loaded at
1 MiB), leaving ~3.6 MiB for heap and stack; `TEXPACK.BIN` replacements use
up to 2 MiB of heap (`game/platform/ps2/texpack.c`). Test builds carry
~1.5 MiB more (sound checks). Check `size` after adding tables.

## Testing

`tools/tests/harness/` (README there): scripted PCSX2 runs from the title
screen into Mission 1 that dump frames, RAM and VRAM at chosen fields;
`golden_frames.py compare A B --tolerance 0` compares runs. Set `PS2DEV`,
`AC3_PCSX2`, `AC3_GAME` (a game folder made from the owner's discs).

What every change gets:

1. **The checks in test builds** (docs/DEBUGGING.md, "Checks in test
   builds"): GS packet checker, GTE, sound model, CD input, XA decoders, PCM
   stream. A new fast path that must give the same results as an old one
   gets a check of the same kind (run both, compare, log the count).
2. **Pictures**: the scenes the change touches (`turn` at 7300 for the sun
   and far land, `dive`, `fire` at 7900 for combat, at VIEW DISTANCE 2 when
   the far land matters), compared with the previous commit. Differences
   from game timing (HUD numbers, flames, flare) are expected when the EE
   gets faster; differences in what is drawn are not.
3. **Legacy check**: every enhancement with a legacy path off (command in
   the harness README) against the reference run. Legacy mode runs close to
   its field budget, so a speed-up in code it shares moves its frames by a
   field; then record the reference again, from a build verified by the
   checks. The current reference was recorded at `c547b70`.
4. **Measure** with `pcprof.sh` (PC-sampled; `to_vblank` = idle) and the
   zone profile (`MODE=prof`). PCSX2 models neither the EE's caches and
   memory bandwidth nor GS time: say so when a gain should show only on a
   console.

## Where things are

- `game/logic/` the game; `game/logic/ports/exe_*` ported overlays;
  `game/logic/port.h` the GTE register access and `gte_op` dispatch.
- `game/platform/` PS1 device models: `gte.c` (+ `gte/`), `spu.c`, `cd.c`;
  `game/platform/ps2/` PS2 glue: SPU2, IPU, disc, storage, logging (glue.c).
- `runtime/src/gpu.c`, `runtime/src/gpu/gpu_hooks.c` the GPU front end and
  the game's hooks into the renderer; `runtime/src/gs_backend.c` includes the
  `runtime/src/gs/*.c` parts (one translation unit).
- VU1 programs: `runtime/src/vu/*.vsm` (tris, terrain, far = the ground
  tiles, mesh = the far land's older path, land = the far land from grids),
  uploaded by `gs_vu1.c` at fixed micro-memory addresses (0, 256, 512, 1024,
  1152).
- Far land: `game/logic/ports/exe_a/far_mesh.c`; far and near ground tiles:
  `far_terrain.c`; terrain variety: `game/logic/terrain_variety.c`.
- Docs: ROADMAP (plan and the December speed work), ENHANCEMENTS (every
  feature and its status), FPS60_AUDIT (60 fps), NATIVE_RENDER,
  DEBUGGING, SPEED_IDEAS, PS2_HARDWARE_NOTES, BUILDING.

## State at handoff

Done in the last stretch (ROADMAP, "Speed work, December 2026"): the GS
stream as a DMA chain with REF tags; the far land fully on VU1 from baked
grids; terrain variety on VU0 and cached per tile; VU tiles by reference in
one call each; the native GTE; the CD audio worked out only where the game
reads it; a CONSOLE=1 build. In Mission 1 combat (PCSX2, PC-sampled) the EE
is idle ~70% of the time, up from 33%.

The owner is now testing the `CONSOLE=1` build on a real PS2. Their numbers
decide the next step.

## Next steps, in order

1. **Console measurements** of combat with the CONSOLE=1 build (the owner):
   whether the headroom PCSX2 shows is there on hardware.
2. **60 fps** (docs/FPS60_AUDIT.md): an in-between frame between the
   game's 30 Hz frames, re-running the draw passes and the list walk with an
   interpolated camera and positions (upstream's `smooth_capture` design;
   `audit=`/`audit_frames=` in the debug build list what the draw side
   writes). Estimated ~55% EE busy in combat. Nothing of it is written yet.
3. Remaining EE costs in combat: the far tiles' VU1 packet building
   (`gsb_vu_far`, ~4.5%: batching several small tiles per VU1 call would
   need per-quad tile origins in `vu1_far.vsm`) and picking (`far_terrain`
   ~3%), texture binding (`tex_bind` ~3%), model lighting (`nc` ~2%), the
   native draw list (~2%).
4. Drawing-only GTE users (cloud layers `ports/exe_e/weather.c`, model
   lighting in `model_polygons.c`, effects, trails) on VU0/VU1: ~2% left.
   Logic users (raycast, flight model, player, replays) must stay exact.
5. **Mission Builder** (docs/MISSION_BUILDER.md): an in-game editor the
   owner asked for; the research tool is in test builds (`msn:` lines).
   Order there: research, Free Flight finished, the loader, the editor.
6. The remastered music as SPU ADPCM: the owner agreed to ADPCM quality,
   but its PCM path measured under 1% of EE time, so it was left as PCM;
   ask before doing it.

## Things learned the hard way

- **PCSX2 is not the console**: no EE cache, no memory bandwidth, no GS
  time. Its cycle counts make some code look 3-4x costlier than its
  instruction count; compare builds against each other, not to the clock.
- **Profile builds and checks change timing**; the GS packet checker once
  inflated every profile by ~0.7 ms a field. Profile with the checks off
  (`pcprof.sh` does).
- **The EE has no 64-bit multiply**: GCC turns a division by a constant on
  32-bit values into a long run of 64-bit shifts and adds. Use MULTU/MFHI
  with a checked reciprocal (`divr_u` in spu.c) or `mul32` (gte.c).
- `uint32_t` is `unsigned long` on the EE toolchain, `u32` is `unsigned int`:
  pointers to them are incompatible (`-Werror=incompatible-pointer-types`).
- **Inlining traps**: a function whose rare slow path is inlined can save
  and restore every callee-saved register on the fast path too (it happened
  with the far mesh's `corner()`: 16 registers on every lookup). Keep slow
  paths `noinline` and look at the disassembly of hot functions.
- **VU0 macro mode** registers are not preserved between functions: every
  user loads what it needs (the GTE fast path reloads at each stream).
  vf20-vf28 are the GTE's within one stream call.
- **DMA REF**: data must start on 16 bytes and be read in whole qwords; the
  VIF reads any words left in the last qword as VIF codes, so make an
  UNPACK consume whole qwords (round the count up). Data the EE wrote must
  be written back from the data cache before the DMA reads it: call
  `display_far_written()` (game side) or `gsb_ref_written()`; the flush then
  happens once before the next send. Data the DMA may still be reading from
  the previous frame must not be overwritten (double buffers, or the
  `used` stamp in far_terrain.c's NvCache).
- **VIF write cycles** (STCYCL CL>WL) interleave separate arrays into VU
  memory for free (the far land's six REFs per strip).
- **VU memory budgets** are tight (1024 qwords): each `.vsm` header comment
  lists its layout; keep it updated.
- Legacy-mode golden frames move with EE speed (see Testing, 3).
- Disk space on the build machine runs low: clean `/tmp` build and run
  folders you make.
