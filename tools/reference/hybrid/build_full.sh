#!/bin/sh
# Host build of the all-C game: AC3ext's game/ for every game function, upstream
# AC3-decomp only for the PS1 machine model, GTE and file system. No upstream
# game code is linked.
#   tools/reference/hybrid/build_full.sh <AC3-decomp checkout> [out dir]
# Needs the upstream objects from tools/reference/build.sh in the same out dir.
set -e
UP=$(cd "$1" && pwd); OUT=${2:-build/reference}; ROOT=$(cd "$(dirname "$0")/../../.." && pwd)
mkdir -p "$OUT/gamefull"
STRICT="-Werror=implicit-function-declaration -Werror=implicit-int -Werror=incompatible-pointer-types -Werror=int-conversion"
# game/platform/ holds the native platform layer; PLATFORM names the pieces
# that replace upstream's machine model here (e.g. PLATFORM="gte").
PLATFORM=${PLATFORM:-}
PDEFS=""
for p in $PLATFORM; do PDEFS="$PDEFS -DAC3_OWN_$(echo $p | tr a-z A-Z)"; done
(cd "$ROOT/game" && find . -name '*.c' -not -path './platform/*'; for p in $PLATFORM; do echo "./platform/$p.c"; done) | xargs -P "$(nproc)" -I{} sh -c '
  f={}; o="'"$OUT"'/gamefull/$(echo "$f" | sed "s|^\./||; s|/|_|g; s|\.c$|.o|")"
  gcc -std=gnu11 -O1 -g -fwrapv -w '"$STRICT"' -I"'"$ROOT"'/game" -I"'"$ROOT"'/game/include" -c "'"$ROOT"'/game/$f" -o "$o"'
CXX="g++ -std=c++20 -O2 -g -fwrapv -w -D_fseeki64=fseeko64 -D_ftelli64=ftello64 -D_FILE_OFFSET_BITS=64 -I$UP/engine -I$ROOT/game -I$ROOT/game/include"
rm -f "$OUT"/gamefull/platform_*.o
for p in $PLATFORM; do gcc -std=gnu11 -O1 -g -fwrapv -Wall $PLATFORM_CFLAGS -I"$ROOT/game" -I"$ROOT/game/include" -c "$ROOT/game/platform/$p.c" -o "$OUT/gamefull/platform_$p.o"; done
$CXX $PDEFS -c "$ROOT/tools/reference/hybrid/bridge_full.cpp" -I"$ROOT/tools/reference/hybrid" -o "$OUT/bridge_full.o"
$CXX -DAC3_FULL_C -c "$ROOT/tools/reference/ref_main.cpp" -o "$OUT/full_main.o"
UPOBJ=$(ls "$OUT"/obj/*.o | grep -v "/sim_game_")
g++ -o "$OUT/ac3full" "$OUT/full_main.o" "$OUT/bridge_full.o" "$OUT"/gamefull/*.o $UPOBJ -lpthread -lm
echo "built $OUT/ac3full"
