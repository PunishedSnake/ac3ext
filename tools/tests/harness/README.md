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
  combat at 7900; with `research_mission=9` the night city of Mission 8,
  its CHIMNEY targets in view from 6300), `mesa` (`research_mission=29`:
  Mission 28's mesas, unpaused at 6050, a dive into them 6100-6230,
  level until a crash at ~6900), `start` (Mission 1's start, then level
  flight: with STARTPOS.TXT anywhere on any map), `river` (missions that
  load before 5900, e.g. 3, `research_mission=4`: unpaused at 6050, then
  straight on; Mission 3's rivers run north-south near tile x 70-75,
  84-88, 119-124, 155-160 and 180-190, so `-13312 -1400 -57344` follows
  one at ~870 ft).
- `STARTPOS.TXT` in the game folder (test builds): `x y z` in world units
  where a mission starts the player (a tile is 2048, the map's centre 0,
  y down: `-8192 -4000 45056` is Mission 1's southern valleys at ~1,900
  ft), so a scripted route reaches any part of a map. Take it out after.
- `user.cfg`: the settings every run starts from (view distance off).

The legacy check (the old paths, every enhancement that has a legacy path
turned off):

    ./gold.sh /tmp/gt OUT --set texcache=0 --set terrain_variety=0 \
        --set mipmaps=0 --set terrain_draw=0 --set far_detail=0

compared with a reference run of the same build config. Legacy mode keeps
the EE near its field budget, so a speed-up in code it shares (sound, the
GTE) moves its frames by a field or so: record the reference again after
such a change, from a build checked by other means.
