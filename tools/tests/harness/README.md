# Test harness

Scripted PCSX2 runs of the native build, as used for every change since
December 2026. Needs the ps2dev toolchain, a PCSX2 2.x AppImage (extracted),
and a game folder made by `tools/resub_build.py` from your own discs; set the
paths in the environment (see `env.sh`). Nothing here contains game data.

- `gold.sh BUILD OUT [--set k=v ...]`: build and run; dumps the targets, RAM
  and VRAM at FIELDS into OUT (`golden_frames.py compare A B --tolerance 0`
  compares two runs). `MODE=prof` for the zone profile (`zones.py
  OUT/pcsx2.log` averages it), `MODE=debug` for the debug build.
- `pcprof.sh`: the PC-sampled combat profile (the honest one: see
  docs/DEBUGGING.md).
- `scripts/TESTPAD_*.txt`: pad scripts (field, buttons hex) from the title
  screen into Mission 1: `thr2` calm flight (the default; fields 6500-7100),
  `dive`, `turn` (sun on screen at 7300), `turn2`, `fire` (firing from 6450,
  combat at 7900).
- `user.cfg`: the settings every run starts from (view distance off).

The legacy check (the old paths, every enhancement that has a legacy path
turned off):

    ./gold.sh /tmp/gt OUT --set texcache=0 --set terrain_variety=0 \
        --set mipmaps=0 --set terrain_draw=0 --set far_detail=0

compared with a reference run of the same build config. Legacy mode keeps
the EE near its field budget, so a speed-up in code it shares (sound, the
GTE) moves its frames by a field or so: record the reference again after
such a change, from a build checked by other means.
