# Renderer comparison on Linux

Use two TEST_SCRIPT=1 builds from the same toolchain. A manual CI run or a push
with [render-ab] in the commit message builds ac3native-reference (d1ac352)
and ac3native-scripted (candidate). Extract their ELFs as baseline.elf and
candidate.elf respectively. Download the two artifacts separately. For a recent
regression, use the actual last good scripted build as your baseline instead.

Use Python 3.9+, Xvfb or an existing display, and PCSX2 with BIOS and host
filesystem access configured. Supply the prepared game directory with
ACE3.BIN, DISC1.BIN and the usual supporting files. Leave room for one
temporary copy and the captured dumps. Run from outside that directory.

```sh
export AC3_GAME=/absolute/path/to/game
export AC3_PCSX2=/absolute/path/to/pcsx2
python3 tools/tests/harness/render_ab.py baseline.elf candidate.elf results
```

The renderer has no switches, so the reference is the last good build, not a
setting. Builds from before 1 January 2027 still have the switches: the harness gives
both sides the values that are built in now (`RETIRED` in `render_ab.py`), and a newer
build ignores them. A setting that the player has can be compared with one build twice:

```sh
python3 tools/tests/harness/render_ab.py candidate.elf candidate.elf mips --set-base mipmaps=0 --set-candidate mipmaps=1
```

`--set key=value` goes to both sides. A run is rejected before its pictures are compared
when its log does not confirm the mission, or shows a wrong mip memo, a busy post buffer,
a bad pool handle, a lost draw or a bad compact texture.

AC3_PCSX2 can also point to an extracted AppImage directory with AppRun.
`--scene city` is for `--mission-id 8` and `--scene gorge` for `--mission-id 6`, fields 5700 to 6900 and 5700 to
6700. The other scenes are routes of mission 1: in mission 8 their press of Start at field 5600 is the pause menu.
Use a fresh output directory each time. Use --scene turn for a short check.
The default runs turn, dive and fire at 4x and a legacy control at 1x.
The accepted choices are `--distance extended` (4×) and `--distance normal`
(1×). The legacy scene always sets `view_distance=0`. Controls from
`user.cfg` and the per-scene overrides are layered on the copied game
configuration. Inspect `overrides.txt` and the resulting `AC3EXT.CFG`.
Use `--pictures` only if deliberately excluding RAM from equality checks.
Each process gets its own game copy. Inspect pcsx2.log and PNG previews for
each scene. Each pair must match exactly in RAM, VRAM and all saved targets.
A difference needs review and may reflect intended changes. A pass cannot
establish frame pacing or catch everything in the final GS output. Measure
frame times separately with the regular build on the same flight path.

## Same primitives, other order

When a change of order is what you expect, prove it: `gs_cost.py --prims A B` takes two GS
dumps of the same picture and compares what was drawn as a set, each primitive with all
of its state. A difference of order leaves nothing over. Everything else is a finding, however
few pixels it changes.

## Scenes

### Canyon comparison

Use one scene with up to 64 increasing field labels. The following example
selects internal mission 6 (`research_mission=7`). Adjust the labels to the
recorded route. Manual play and scripted startup have different field origins.

```sh
python3 tools/tests/harness/render_ab.py base.elf candidate.elf canyon --scene start --mission-id 6 --fields 6800,7200,8396,8400,8404
python3 tools/tests/harness/render_routes.py --terrain AC3LOG.TXT > terrain.csv
```

Record a route through the low bends as well as the opening. Changes are reported even
when intended.
Each requested field needs full RAM, VRAM and at least one valid target.
Compare successive images *within* a run for flicker. Equal builds can
both flicker. Check the last camera and phase in each heartbeat. Columns
ending in `_total` are cumulative, and a blank means unavailable.

## Emotion Trace

Test builds and logging builds record it. Read one log stream per run. Wait for the complete report before stopping.

```sh
python3 tools/tests/harness/emotion_trace.py AC3LOG.TXT --chains 6
```

V1 retains the first nonempty completed mip picture between reports,
up to 256 ordered events and 16 distinct keys. Each key stores packed
y/x, signed palette or layer key and five source stamps in hex. Events
use a key nibble, outcome nibble and slot byte (FF for no slot).
Early fog has no key and is excluded from replay. The decoder rejects
incomplete records, loss, gaps, invalid references and malformed outcomes.
A zero-event report is idle. Capture another run if the sample overflowed.

Observed counts include positive memo hits, builds, resident chains and
refusals with repeats separated. Model counts assume a cold equal-size
chain cache per picture, admit every request and compare LRU, LFU with
LRU ties, farthest future use and unlimited capacity. These are demand
bounds under that model. An exact replay still needs
mixed block placement, pins, retirement, transfer costs and initial state.
Do not use these estimates to change admission or evict live resources.

### Offline profiles

From this directory, train and evaluate on separate logs with the same
mission, map revision and layer ordering. Choose a map identifier that
includes the build, packs and map revision. The tool checks the supplied
label, it cannot infer a content digest from v1.

```sh
python3 emotion_trace.py train.txt --audit --mission 8 --map-id city-r1 --profile-out city.json
python3 emotion_trace.py holdout.txt --mission 8 --map-id city-r1 --compare-profile city.json
```

Audit reports observed slots, version changes, key moves, a lower bound
on turnover in three-lane slots, and bytes of chains built in sampled
pictures. It cannot infer mixed page ownership, pins or intervening
evictions. Ranking gives each page and palette/layer pair one vote per
picture. Coverage counts all identified requests, including memo hits.
Unknown early requests are excluded. The profile is advisory only.
