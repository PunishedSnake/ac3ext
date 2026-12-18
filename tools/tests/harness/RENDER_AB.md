# Renderer comparison on Linux

Use two TEST_SCRIPT=1 builds from the same toolchain. A manual CI run or a push
with [render-ab] in the commit message builds ac3native-reference (d1ac352)
and ac3native-scripted (candidate). Extract their ELFs as baseline.elf and
candidate.elf respectively. The ready-made comparison bundle includes both.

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
Use --distance 8x to reproduce the handoff stress setting (view_distance=2)
or --distance 16x for maximum distance. The legacy run always uses 0.
Each process gets its own game copy. Inspect pcsx2.log and PNG previews for
each scene. Each pair must match exactly in RAM, VRAM and all saved targets.
A difference needs review and may reflect intended changes. A pass cannot
establish frame pacing or catch everything in the final GS output. Measure
frame times separately with the regular build on the same flight path.
