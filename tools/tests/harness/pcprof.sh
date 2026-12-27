#!/bin/bash
# pcprof.sh: the PC-sampled profile of combat (Mission 1 `fire` flight,
# VIEW DISTANCE 2), checkers left out; prints the top N functions of the last
# full sample window. to_vblank is idle time (the frame wait).
# Environment: N (default 20), SCRIPT, PEXTRA (extra flags), SETS (extra --set).
source "$(dirname "$0")/env.sh"
B=${BUILD_DIR:-/tmp/ac3_pcprof}
cd "$AC3_REPO"
make -f Makefile.native TEST_SCRIPT=1 BUILD="$B" EXTRA="-DAC3_NO_SPU_CHECK -DAC3_NO_VRAM_CHECK -DAC3_NO_GS_CHECK -DAC3_NO_MIP_CHECK $PEXTRA" -j"$(nproc)" >"$B.log" 2>&1 || { grep -m3 error "$B.log"; exit 1; }
O=$B.run
if [ -e "$O" ]; then echo "Use a fresh build path: $O exists" >&2; exit 1; fi
if [ ! -e "$AC3_GAME/PCPROF.CFG" ]; then
    touch "$AC3_GAME/PCPROF.CFG" || exit 1
    trap 'rm -f "$AC3_GAME/PCPROF.CFG"' EXIT
fi
python3 tools/tests/golden_frames.py run --elf "$B/ac3native.elf" --pcsx2 "$AC3_PCSX2" --game "$AC3_GAME" \
  --script "${SCRIPT:-$AC3_SCRIPTS/TESTPAD_fire.txt}" --fields 7900 $(ac3_sets) --set view_distance=2 $SETS --out "$O" >/dev/null 2>&1
python3 tools/prof/symbolize.py "$B/ac3native.elf" "$(ls "$O"/PCPROF_*.BIN | tail -1)" -n "${N:-20}"
