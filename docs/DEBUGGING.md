# The debug build

A separate build for diagnosis, never shipped: `make -f Makefile.native
DEBUG=1 BUILD=build/debug`. It turns on everything the test builds have
(scripted pad input, zone counters, the GS packet checker, the golden-frame
dumps) and adds the diagnostics in `runtime/src/gs/gs_debug.c`. Release
builds compile none of it (`AC3_DEBUG`).

## At run time: DEBUG.CFG

A text file in the game folder, `key=value` per line:

| Key | What it does |
| --- | --- |
| `frames=1` | The frame log, `DBGFRAMES.CSV`: one line per present with EE time, zones, GS traffic, texture bytes, missed vertical blanks, native polygons, the memory map and texture slots |
| `zdump=1` | At each `VRAMDUMP.TXT` field: the Z buffer as the 3D world finished (`ZBUF_<field>.BIN`) and the picture at the same moment, before the HUD (`WORK_<field>.BIN`, in the target's own format: modes compare frame for frame there, the targets' dumps are a moment later) |
| `flush=256` | Frame-log lines held in memory between writes (the host file is slow) |
| `audit=<field>`, `audit_frames=300` | The 60 fps audit (`docs/FPS60_AUDIT.md`) into the log: what one flight frame's tick, view, draw passes and tail write in guest RAM (address ranges), then the union of what the view, draw and tail write over the frames that follow (256-byte blocks) |
| `trace=<field>` | The draw trace, `DBGTRACE.TXT`: everything the backend is asked to do over one frame (two fields) from the first present at or past the field: each primitive's target, its pages, texture page, blending and mask bits; copies, uploads, fills, readbacks, Z clears, display starts, and with PRECISION 32-BIT the takes, resolves and band swaps |

## Tools

- `tools/tests/golden_frames.py run --debug [--trace FIELD] ...`: writes
  `DEBUG.CFG` for the run and brings back the frame log, the trace and the
  dumps (as PNGs too).
- `tools/tests/dbg_report.py DBGFRAMES.CSV [--compare OTHER.CSV]`: frame pacing
  (game frames at two fields, slower ones) and each column's median, 95th and
  99th percentile and maximum; with `--compare`, the change in the medians.
- `tools/tests/dbg_view.py ZBUF_<n>.BIN`: a dump as a PNG (Z as a grey ramp,
  nearer brighter, 0 the cleared far end black).

## Test variants

Compile-time switches (`EXTRA=-D...`) that keep a mode's memory map and
timing but take one difference away, for A/B runs:

- `Z24_AS_Z16`: PRECISION 24-BIT Z's map with a 16-bit Z (PSMZ16S).
- `W32_AS_16`: PRECISION 32-BIT's map, takes and copies with a 16-bit W.

How the band below the shown lines was found: the 32-bit world drew the
far ground as flat grey facets. `W32_AS_16` did too, so it was not the
format; the trace of one frame showed the game copying palettes from
lines 240..255 of both framebuffers every frame, which W and F had been
sharing.

## Notes

- The Z buffer is cleared at the start of every list walk, so it is dumped
  at the end of the 3D world (`gsb_post_world`), the same frame as the
  picture's dump.
- 24-bit formats travel packed (three bytes a pixel) when read back, so a
  Z24 buffer is read as PSMZ32 (same layout, whole words) and masked.
- PCSX2 does not model the EE's caches or GS fill time: the frame log's
  times are for comparisons between builds, not absolute.
