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

AC3_PCSX2 can also point to an extracted AppImage directory with AppRun.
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

The game accepts `native_batch` up to 16777215. The driver caps `--native`
at 32767. For example, comparing 31 with 65567 needs two scripted runs with
explicit `--set native_batch=...` arguments to `gold.sh`. Use a disposable
game directory, distinct fresh output directories and identical scripts.
Verify the selected values in both logs and compare file lists and bytes.
See [test limitations](../../../docs/AUDIT_2517e5f.md#test-reliability).
