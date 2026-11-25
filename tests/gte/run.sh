#!/bin/sh
# Randomized differential test of runtime/src/gte.c (and the GTE paths inlined
# into generated code via ac3_fast.h) against gte.c from another revision.
#   tests/gte/run.sh [REV]      (default REV: fba0c2b, before the GTE speed work)
# Needs the psxrecomp headers: PSXRECOMP=/path/to/psxrecomp, GEN_DIR=/path/to/generated
set -e
REV=${1:-fba0c2b}
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
T=$(mktemp -d)
INC="-I$ROOT/runtime/include -I$PSXRECOMP/runtime/include -I$PSXRECOMP/recompiler/build -I$GEN_DIR -DPSX_NO_DEBUG_TOOLS"
git -C "$ROOT" show "$REV:runtime/src/gte.c" > "$T/gte_ref.c"
gcc -O2 -fno-stack-protector -c $INC "$T/gte_ref.c" -o "$T/r0.o"
D=$(nm "$T/r0.o" | awk '$2 ~ /[TDBC]/ {printf "-D%s=old_%s ", $3, $3}')
gcc -O2 -fno-stack-protector $D -c $INC "$T/gte_ref.c" -o "$T/ref.o"
gcc -O2 -c $INC "$ROOT/runtime/src/gte.c" -o "$T/new.o"
for t in gte_diff gte_inline_diff; do
  gcc -O2 -c $INC "$ROOT/tests/gte/$t.c" -o "$T/$t.o"
  gcc -o "$T/$t" "$T/$t.o" "$T/new.o" "$T/ref.o" "$ROOT/tests/gte/stubs.c"
  "$T/$t"
done
rm -rf "$T"
