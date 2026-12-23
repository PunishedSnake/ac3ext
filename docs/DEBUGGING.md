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
| `trace=<field>` | The draw trace, `DBGTRACE.TXT`: everything the backend is asked to do over 14 fields (several frames) from the first present at or past the field: each primitive's target, its pages, texture page, blending and mask bits; copies, uploads, fills, readbacks, Z clears, display starts, and with PRECISION 32-BIT the takes, resolves and band swaps. Also the list walk: every packet executed (`pkt` address, length, first command; `(link)` when reached through a native link), native polygon batches (`native at`, `native keyed before`), VU1 terrain flushes, each polygon's sub-pixel note lookup (`notes`), and `# the dump` where the test build wrote its frame dumps. Two builds' traces diffed (minus the `links at` lines and the `(link)` marks) show the first packet drawn differently |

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

## Checks in test builds (TEST_SCRIPT=1)

Every faster path that has to give the same results as the one it replaced
is checked against it while the game runs, and reports in the log:

| Check | Compares | Log line | Leave out with |
| --- | --- | --- | --- |
| GS packet checker, kept terrain quads, shared material ids | every VIF1 chain, walked in place (REF data must be UNPACK/MPG data); a share of the kept quads made again; every joined batch's ids | `DMA:`/`VIF:` reports | `AC3_NO_GS_CHECK` (profile builds never run it) |
| GTE | each native command (`gte_k_*`) against the general path on a copy of the 64 registers | `GTE check: N commands, M differ` | `AC3_NO_GTE_CHECK` |
| Sound model | `mix_state` against the frame-by-frame mixer every 16th field | `spu: state mixer checks` | `AC3_NO_SPU_CHECK` (all sound checks) |
| CD input | frames worked out from runs against the old frame queue | `CD input check` | `AC3_NO_SPU_CHECK` |
| XA decoders | each sector against the old decoders | `XA decode check` | `AC3_NO_SPU_CHECK` |
| XA resampler | the phase the run path sets against the frame loop's | `XA resampler check` | `AC3_NO_SPU_CHECK` |
| PCM stream | each half buffer against the old frame-by-frame fill | `stream check` | (always in test builds) |
| VRAM image | the EE's image of PS1 VRAM against the GS | `vram store:` | `AC3_NO_VRAM_CHECK` |
| Terrain page mip levels | each level made by table (`mip_down4`) against `mip_down` (gs_mip.h) | `mip check: N levels, M differ` | `AC3_NO_MIP_CHECK` |
| Kept mip levels | every 16th reuse: level 1 remade from the page and palette as they are now, against what was made | `mip reuse check: N checked, M stale` | `AC3_NO_MIP_CHECK` |

The checks cost EE time, which moves the frame pacing of a mode running
near its field budget (legacy mode): compare runs of the same build
configuration.

Test-script builds also take the game off real time, so the game state and
the picture at a field do not depend on how fast the build runs (the full
list: docs/RENDER_CONTRACT.md, "Time"): the far terrain keeps its full
reach (`AC3_ADAPTIVE_REACH` brings back the reach that shrinks when frames
run long) and the CD does not stream on for fields the game fell behind
(`AC3_REALTIME_CD` brings that back). Normal and console builds keep both.

Host tests (no PS2): `tools/tests/mip_lut.c` (the mip table against the
rule over 1,800 random levels; build line at its top), and the ones in
docs/HANDOFF.md.

`tools/tests/host_gs/run.py RAM.BIN VRAM.BIN` runs the GS backend itself on
the host with a map's terrain from a scripted build's dumps: `--compare
tables` decodes the VIF1 stream both ways and compares every quad with its
origin, corners, words and material registers, `--textures 1500` checks the
pages, palettes and levels handed out over random uploads and copies, and
`--profile` counts the EE's instructions by function without its caches.
Minutes of PCSX2 become seconds. The dumps hold game data: keep them out of
the repository.

`tools/tests/flight_compare.py REVISION RAM_<field>.BIN...` answers "does
the flight still draw what it drew?" for any change to the game's code: it
builds a git revision and the working tree as host libraries, flies both on
from the same RAM dumps with the same buttons, and compares every primitive
of every picture (words, drawing state, fractions, depths), then with random
weather and effects, then each effect's producer on its own. Three minutes,
no PCSX2. It names the first primitive that differs. It covers what the
game asks to be drawn, not the renderer behind it: `tools/tests/render_list.c`
(the draw list's order against the ordering table's), `host_gs` and one
PCSX2 run at the end cover that.

## Profiling

- Whether a change changes nothing: `tools/tests/flight_packets.py REV
  RAM.BIN VRAM.BIN`. The flight on the host from the working tree and from a
  revision, the same buttons, and every word that goes down VIF1 compared
  picture by picture, the data read in place included; the first that differs
  is named (VIF code, GS register). A minute for two builds and 300 pictures.
  Differences in the last word of an `UNPACK to 397` are what lies behind a
  tile's last quad: nothing reads it.
- What a console pays that PCSX2 does not show: `tools/tests/flight_cost.py
  RAM.BIN VRAM.BIN`. The whole flight on the host under valgrind with caches
  of the EE's size, a table by function (instructions, code and data
  misses, ms). `--revision REV` for before and after, `--flags="-Os"` to try
  compiler flags. An estimate, for ranking: its header says what it leaves
  out.
- Zone profile: `PROF_NATIVE=1` (`tools/tests/harness/gold.sh` with
  `MODE=prof`; `zones.py` averages the `zones (ms/field)` lines). Its own
  bookkeeping inflates the GPU list walk; use it for comparisons.
- PC sampler: an empty `PCPROF.CFG` in the game folder, a TEST_SCRIPT build
  with the checks left out (`tools/tests/harness/pcprof.sh` does it all);
  `tools/prof/symbolize.py ELF PCPROF_nn.BIN...` sums the samples of one or
  more windows (600 fields each, written to the game folder) by function,
  with `--files --objects BUILD` by source file. `wait_vsync` and
  `gsb_present` are the frame wait, i.e. idle time. This is the measure the December 2026 work
  used.
- Test builds count GTE commands per calling function (`prof: GTE site`
  lines in profile builds).
- **VU1's time in PCSX2:** by default a VU1 program takes none, so the wait
  for VU1 does not show at all. For any timing of the frame's end set
  `vu1Instant = false` under `[EmuCore/Speedhacks]` in PCSX2.ini and put it
  back afterwards. What to read in the log: `fence time` (the EE waiting for
  VU1 and the GS, total of 600 fields), `VIF1 wait`, `submit blank wait`,
  `missed physical vblanks`, `vblank wait` (free time).
- PCSX2 models neither the EE's caches and memory bandwidth nor GS time:
  gains from reading data in place (REF) or fewer cache misses show on a
  console only.

## Builds

- default: what the PCSX2 harness runs (log to serial and AC3LOG.TXT,
  `host:` probe);
- `CONSOLE=1`: for real hardware: no log (rt_fatal still reports), no
  `host:`; it cannot read the game folder through PCSX2's host:.
