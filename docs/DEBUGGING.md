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
| `zdump=1` | At each `VRAMDUMP.TXT` field: the Z buffer as the 3D world finished (`ZBUF_<field>.BIN`) |
| `flush=256` | Frame-log lines held in memory between writes (the host file is slow) |

## Tools

- `tools/tests/golden_frames.py run --debug ...`: writes `DEBUG.CFG` for the run
  and brings back the frame log and the dumps, the Z buffer as a PNG.
- `tools/tests/dbg_report.py DBGFRAMES.CSV [--compare OTHER.CSV]`: frame pacing
  (game frames at two fields, slower ones) and each column's median, 95th and
  99th percentile and maximum; with `--compare`, the change in the medians.
- `tools/tests/dbg_view.py ZBUF_<n>.BIN`: a dump as a PNG (Z as a grey ramp,
  nearer brighter, 0 the cleared far end black).

## Notes

- The Z buffer is cleared at the start of every list walk, so it is dumped
  at the end of the 3D world (`gsb_post_world`), the same frame as the
  picture's dump.
- 24-bit formats travel packed (three bytes a pixel) when read back, so a
  Z24 buffer is read as PSMZ32 (same layout, whole words) and masked.
- PCSX2 does not model the EE's caches or GS fill time: the frame log's
  times are for comparisons between builds, not absolute.
