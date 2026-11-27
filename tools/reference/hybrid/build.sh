#!/bin/sh
# Host build of AC3ext's native C game (game/) on upstream AC3-decomp's machine
# model, with upstream filling in functions not yet ported (bridge.cpp).
#   tools/reference/hybrid/build.sh <AC3-decomp checkout> [out dir]
# Needs the upstream objects from tools/reference/build.sh in the same out dir.
set -e
UP=$(cd "$1" && pwd); OUT=${2:-build/reference}; ROOT=$(cd "$(dirname "$0")/../../.." && pwd)
mkdir -p "$OUT/game"
CFLAGS="-std=gnu11 -O2 -fwrapv -g -Wall -Wextra -Werror -I$ROOT/game -I$ROOT/game/include"
for f in $(cd "$ROOT/game" && find . -name '*.c'); do
  gcc $CFLAGS -c "$ROOT/game/$f" -o "$OUT/game/$(echo "$f" | sed 's|^\./||; s|/|_|g; s|\.c$|.o|')"
done
CXX="g++ -std=c++20 -O2 -fwrapv -w -D_fseeki64=fseeko64 -D_ftelli64=ftello64 -D_FILE_OFFSET_BITS=64 -I$UP/engine -I$ROOT/game -I$ROOT/game/include"
$CXX -fno-access-control -c "$ROOT/tools/reference/hybrid/bridge.cpp" -o "$OUT/bridge.o"
$CXX -DAC3_HYBRID -c "$ROOT/tools/reference/ref_main.cpp" -o "$OUT/hybrid_main.o"
g++ -o "$OUT/ac3hybrid" "$OUT/hybrid_main.o" "$OUT/bridge.o" "$OUT"/game/*.o "$OUT"/obj/*.o -lpthread
echo "built $OUT/ac3hybrid"
