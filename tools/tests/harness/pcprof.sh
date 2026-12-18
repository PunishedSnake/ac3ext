#!/bin/bash
# pcprof.sh: the PC-sampled profile of combat (Mission 1 `fire` flight,
# VIEW DISTANCE 2), checkers left out; prints the top N functions of the last
# full sample window. to_vblank is idle time (the frame wait).
# Environment: N (default 20), SCRIPT, PEXTRA (extra flags), SETS (extra --set).
source "$(dirname "$0")/env.sh"
B=${BUILD_DIR:-/tmp/ac3_pcprof}
cd "$AC3_REPO"
make -f Makefile.native TEST_SCRIPT=1 BUILD="$B" EXTRA="-DAC3_NO_SPU_CHECK -DAC3_NO_VRAM_CHECK -DAC3_NO_GS_CHECK -DAC3_NO_GTE_CHECK -DAC3_NO_MIP_CHECK $PEXTRA" -j"$(nproc)" >"$B.log" 2>&1 || { grep -m3 error "$B.log"; exit 1; }
touch "$AC3_GAME/PCPROF.CFG"
O=$B.run
rm -rf "$O"
python3 tools/tests/golden_frames.py run --elf "$B/ac3native.elf" --pcsx2 "$AC3_PCSX2" --game "$AC3_GAME" \
  --script "${SCRIPT:-$AC3_SCRIPTS/TESTPAD_fire.txt}" --fields 7900 $(ac3_sets) --set view_distance=2 $SETS --out "$O" >/dev/null 2>&1
rm -f "$AC3_GAME/PCPROF.CFG"
grep pcprof "$O/pcsx2.log" > "$B.pcprof"
python3 - "$B.pcprof" <<'PY'
import sys
s = open(sys.argv[1]).read().split('pcprof:')
open(sys.argv[1] + '.last', 'w').write(s[-2].split('\n', 1)[1] + 'pcprof:' + s[-1])
PY
python3 tools/prof/symbolize.py "$B/ac3native.elf" "$B.pcprof.last" 2>/dev/null | head -"${N:-20}"
