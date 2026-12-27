# Test harness

**Before capturing**, use a disposable copy for `AC3_GAME` and a fresh output
path outside it. The shell drivers refuse existing output paths. The Python
driver temporarily moves old dumps, test inputs and the test ELF into
`.gold-*` within the game folder and restores them on exit. After a hard
interruption, inspect that directory before running another capture.
For exact comparisons use [render_ab.py](RENDER_AB.md) without `--pictures`.
The host suite runs harness discovery, including the path-counter checks.

Scripted PCSX2 runs of the native build, as used for every change since
December 2026. Needs the ps2dev toolchain, a PCSX2 2.x AppImage (extracted),
and a game folder made by `tools/resub_build.py` from your own discs; set the
paths in the environment (see `env.sh`). Nothing here contains game data.

- `gold.sh BUILD OUT [--set k=v ...]`: build and run; dumps the targets, RAM
  and VRAM at FIELDS into OUT (`golden_frames.py compare A B --tolerance 0 --threshold 0`
  compares two runs). `MODE=prof` for the zone profile (`zones.py
  OUT/pcsx2.log` averages it), `MODE=debug` for the debug build.
- `pcprof.sh`: the PC-sampled combat profile (the honest one: see
  docs/DEBUGGING.md).
- `scripts/TESTPAD_*.txt`: pad scripts (field, buttons hex) from the title
  screen into Mission 1: `thr2` calm flight (the default; fields 6500-7100),
  `dive`, `turn` (sun on screen at 7300), `turn2`, `fire` (firing from 6450,
  combat at 7900; with `research_mission=9` the night city of Mission 8,
  its CHIMNEY targets in view from 6300), `mesa` (`research_mission=29`:
  Mission 28's mesas, unpaused at 6050, a dive into them 6100-6230,
  level until a crash at ~6900), `start` (Mission 1's start, then level
  flight: with STARTPOS.TXT anywhere on any map), `river` (missions that
  load before 5900, e.g. 3, `research_mission=4`: unpaused at 6050, then
  straight on; Mission 3's rivers run north-south near tile x 70-75,
  84-88, 119-124, 155-160 and 180-190, so `-13312 -1400 -57344` follows
  one at ~870 ft), `canyon` (`research_mission=7`, no
  STARTPOS.TXT: Ghosts of the Past through the river's bends, some 1,490
  ticks from field 6050, down to the water and up again).
- `path_counters.py LOG [--native N]`: fails a run in which a promoted path
  never ran or an error counter moved. Run it on every log: a picture that
  matches because the new path never ran proves nothing.
- `STARTPOS.TXT` in the game folder (test builds): `x y z` in world units
  where a mission starts the player (a tile is 2048, the map's centre 0,
  y down: `-8192 -4000 45056` is Mission 1's southern valleys at ~1,900
  ft), so a scripted route reaches any part of a map. Take it out after.
- `user.cfg` supplies overrides (view distance off for `gold.sh`). Other settings may persist from the copied game configuration. `render_ab.py` sets the distance per scene.

A control with normal distance, Pages and selected enhancements off (use
a fresh output path and check the remaining settings in `AC3EXT.CFG`):

    ./gold.sh /tmp/gt OUT --set texcache=0 --set terrain_variety=0 \
        --set mipmaps=0 --set far_detail=0

compared with a reference run of the same build config. Legacy mode keeps
the EE near its field budget, so a speed-up in code it shares (sound, the
GTE) moves its frames by a field or so: record the reference again after
such a change, from a build checked by other means.

## Recovery comparisons

Use the log from **Ghosts of the Past** in Mission Simulator to identify
the internal number printed as `renderer mission id`. Set MSN to that
number. The harness adds one for research_mission. An alternative mission
is only a control. A scripted load still needs the matching route and
a check of the camera at the radio cue. Ensure the private game folder
has no stale STARTPOS.TXT when comparing the normal start.

    python3 tools/tests/harness/render_ab.py "$ELF" "$ELF" /tmp/ac3-bank \
        --scene start --mission-id "$MSN" --native 30 30 --mips 0 0 --recovery 0 1

Use fresh output directories for each experiment. The additional scenes
start, river and mesa sample fields 6800, 6700 and 6500 respectively.
The four original scenes remain the default. The new mission and recovery
options require both builds to print the new log lines. Use the same
scripted ELF for the two settings. Leave the options out for older ELFs.
The comparison fails on any changed target, including an intended visual
change. Inspect the affected coordinates. A match with a zero activity
counter does not exercise the proposed path.

    python3 -m unittest discover -s tools/tests/harness
    python3 tools/tests/harness/render_routes.py AC3LOG.TXT > routes.csv

Use `--cache 0 1 --mips 0 0` for Pages versus Images without mip levels.
Use `--cache 1 1 --native 30 30 --mips 0 0 --recovery 0 4` for the Images budget
and resident hints. With native masks 31 the budget is already on. Test
`--cache 1 1 --native 31 31 --mips 1 1 --recovery 0 4` for resident hints
on the same flight. Select an enhanced scene. The legacy control always
uses Pages without levels. The log must confirm the cache on each side.

For palette traffic, record upload counts on the same route. Recovery bit 64
has no consumer at 2517e5f. For the fog palette reuse comparison use
`--native 31 262175` (31 plus 262144 on the candidate) with the same scripted ELF.
Verify that the route used fog palettes before interpreting differences.
A missing counter is unknown, even when no error was reported.

For Ghosts of the Past, capture the bends as well as `--scene start`.
The opening alone cannot establish water stability. Record consecutive
fields, camera and active settings for each problem section.
