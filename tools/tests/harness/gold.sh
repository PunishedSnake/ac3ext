#!/bin/bash
# gold.sh BUILD_DIR OUT_DIR [--set k=v ...]: a TEST_SCRIPT build (into
# BUILD_DIR), then a scripted run dumping the fields in FIELDS.
# Environment: SCRIPT (pad script, default scripts/TESTPAD_thr2.txt), FIELDS
# (default 6500,6860,7100), EXTRA (extra compiler flags), NOBUILD=1 (run only),
# MODE=debug|prof (DEBUG=1 or PROF_NATIVE=1 build), SRC (another source tree).
source "$(dirname "$0")/env.sh"
B=$1; O=$2; shift 2
cd "${SRC:-$AC3_REPO}"
if [ -e "$O" ]; then echo "Use a fresh output path: $O" >&2; exit 1; fi
case "$MODE" in debug) FLAGS="DEBUG=1"; RUNX="--debug";; prof) FLAGS="TEST_SCRIPT=1 PROF_NATIVE=1";; *) FLAGS="TEST_SCRIPT=1";; esac
if [ -z "$NOBUILD" ]; then
    make -f Makefile.native $FLAGS BUILD="$B" EXTRA="$EXTRA" -j"$(nproc)" >"$B.log" 2>&1 || { grep -m5 error "$B.log"; exit 1; }
fi
python3 tools/tests/golden_frames.py run --elf "$B/ac3native.elf" --pcsx2 "$AC3_PCSX2" --game "$AC3_GAME" \
  --script "${SCRIPT:-$AC3_SCRIPTS/TESTPAD_thr2.txt}" --fields "${FIELDS:-6500,6860,7100}" $(ac3_sets) $RUNX "$@" --out "$O"
