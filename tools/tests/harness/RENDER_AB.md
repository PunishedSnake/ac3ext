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

For [Emotion Pool](../../../docs/EMOTION_POOL.md) compare the same new
scripted ELF on both sides. Use a fresh directory per run. Both sides
must log the selected mask. A missing activity log, invalid handle or
forced eviction fails validation. Run without `--pictures` for full checks.

```sh
python3 tools/tests/harness/render_ab.py candidate.elf candidate.elf owners --pool 0 1 --cache 1 1
python3 tools/tests/harness/render_ab.py candidate.elf candidate.elf eviction --pool 1 3 --cache 1 1 --scene turn
python3 tools/tests/harness/render_ab.py candidate.elf candidate.elf demand --pool 3 15 --cache 1 1 --scene dive --mips 1 1
```

Use `--stages BASE CANDIDATE` for the independent [renderer switches](../../../docs/EMOTION_POOL.md#renderer-experiments).
W and X require allocator ownership on the corresponding side. Test each
bit independently before combining them.

```sh
python3 tools/tests/harness/render_ab.py candidate.elf candidate.elf bounds --pool 15 15 --stages 0 4 --cache 1 1 --scene dive --mips 1 1
python3 tools/tests/harness/render_ab.py candidate.elf candidate.elf bloom --pool 1 1 --stages 0 32 --cache 1 1 --scene turn --require-post-reuse
```

The second command forces 480 lines, 2× smoothing, detail, bloom and
shafts. Expect 512×128 staging and 21 slots on the control, 256×64 and
24 slots on Y. Require at least one successful reuse, zero busy conflicts
and verified mip memo activity. A pass cannot prove sun visibility. Review
a separate sun-facing route and the final post-processed framebuffer.

Record low-water free bytes and peak service, ranking and observation
times. Repeat with Pages and include a mission restart. For timing use
the same scene and input without dump overhead, then verify on hardware.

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

## Stage Y on 63eb3bd

Use the same scripted build twice. Set `ELF` to its path. Run from the
repository root with the environment above and a fresh output directory.

```sh
python3 tools/tests/harness/render_ab.py "$ELF" "$ELF" ab-city-y \
  --scene city --mission-id 8 --fields 6100,6400,6600 \
  --pool 15 15 --stages 0 32 --native 31 31 --layers 15 15 \
  --cache 1 1 --sky 1 1 --recovery 0 0 --require-post-reuse
```

Check the logged layout after subtracting reservations. With no texture
pack, motion blur off and ground detail on, expect 20 available slots on
the control and 23 on Y. A positive reuse count confirms that the borrowed
pages were exercised. An inactive comparison needs a different scene or
field window. Do not waive a missing counter or an image difference.
Repeat for ID 6 and Pages with new directories. For late pressure, visual
checks and timing follow the [manual flight plan](../../../docs/HANDOFF.md#next-flight-tests).

## Comparing renderer settings with one build

Pass the same new scripted ELF twice. This works independently of the
pre-migration reference, which predates the switches.

```sh
python3 tools/tests/harness/render_ab.py ac3native.elf ac3native.elf results4 --batch 0 127
python3 tools/tests/harness/render_ab.py ac3native.elf ac3native.elf results-normal --batch 0 127 --distance normal
```

The pair uses Pages and disables the optional sky change. Enhanced scenes
enable mipmaps, terrain variety, far and ground detail. The legacy
`terrain_draw` key in the script no longer selects a game setting. Each
side must log the requested mask and zero sky switch. A missing settings
line or a nonzero sampled terrain mismatch fails the run. See
[the rendering contract](../../../docs/RENDER_CONTRACT.md#testing) for current masks. To isolate
material reuse with the rest enabled, use `--batch 95 127`.

Both `native_batch` and `--native` accept values through 16777215.
Pairs differing only in unused bits are rejected. Verify activity separately.

### Canyon comparison

Use one scene with up to 64 increasing field labels. The following example
selects internal mission 6 (`research_mission=7`). Adjust the labels to the
recorded route. Manual play and scripted startup have different field origins.

```sh
python3 tools/tests/harness/render_ab.py base.elf candidate.elf canyon --scene start --mission-id 6 --fields 6800,7200,8396,8400,8404 --native 31 31 --mips 1 1 --cache 0 0 --recovery 0 0
python3 tools/tests/harness/render_routes.py --terrain AC3LOG.TXT > terrain.csv
```

Record a route through the low bends as well as the opening. Use the same
build on both sides to isolate old banks (`--native 31 287`) or sampling
(`--mips 1 0`) separately. Changes are reported even when intended.
Each requested field needs full RAM, VRAM and at least one valid target.
Compare successive images *within* a run for flicker. Equal builds can
both flicker. Check the last camera and phase in each heartbeat. Columns
ending in `_total` are cumulative, and a blank means unavailable.

## Emotion Trace

Use `renderer_stages=2175` for the T through Z reference plus AC. Read
one log stream per run. Wait for the complete report before stopping.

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
bounds under that model. Exact Pages, Hybrid and S replay still needs
mixed block placement, pins, retirement, transfer costs and initial state.
Do not use these estimates to change admission or evict live resources.

### Pinned level comparison

With `6a82df9`, enable trace and level measurement (the defaults suffice).
From the repository root run

```sh
python3 tools/tests/harness/emotion_trace.py AC3LOG.TXT --audit --slots 3
```

An optional `trace levels` record before a v1 sample carries its frame
and one hexadecimal digit per dictionary key. Bits 0 through 3 indicate
the base and L1 through L3. Base is implicit in both comparisons. A
shared layer uses the union of estimated levels in this picture. Unknown
or paused observations default to F. Missing masks in earlier logs
produce a full-chain report only. The decoder rejects a mismatched
frame, count, malformed mask or an orphaned mask at EOF.

`--slots 3` models three initially empty 32 KiB slots. Each has three
available regions of each size, 32, 8 and 2 GS blocks. A key obtains
all its required levels together or none. Each admitted region stays
pinned to picture end. Only the split model can assign the three sizes
independently. `--chains` is the separate equal-size cache budget.
Compare payload bytes, refused unique keys and missed events. Unidentified
early fog requests are counted separately. The model omits live base
pages, transfer time, GS sample validation and prior residency. Treat
savings as a candidate for testing, never as observed game performance.

### Policy and offline profiles

Use `--stages 8191 8191 --pool 15 15 --cache 1 1 --policy 0 1` on
the same new scripted ELF to isolate queued swaps. Repeat with
`--policy 1 255`. Manual paced runs establish cadence. A scripted run
checks rendering and tile promotion against GS readback.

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
