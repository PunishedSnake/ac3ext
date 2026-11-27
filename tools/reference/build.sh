#!/bin/sh
# Build the headless reference runner (ac3ref) from a checkout of sal063's
# AC3-decomp (used with permission). Linux, g++ >= 13.
#   tools/reference/build.sh <AC3-decomp checkout> [out dir]
set -e
UP=$(cd "$1" && pwd); OUT=${2:-build/reference}; HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$OUT/obj"
# Upstream targets Windows; map its 64-bit stdio seeks to POSIX.
CXX="g++ -std=c++20 -O2 -fwrapv -w -D_fseeki64=fseeko64 -D_ftelli64=ftello64 -D_FILE_OFFSET_BITS=64 -I$UP/engine"
SRCS="core/log.cpp core/file.cpp core/png.cpp core/settings.cpp assets/tim.cpp assets/vram.cpp
$(cd "$UP/engine" && ls vfs/*.cpp sim/*.cpp sim/game/*.cpp sim/game/ports/*.cpp sim/game/ports/*/*.cpp machine/*.cpp)"
echo "$SRCS" | tr ' ' '\n' | grep . | xargs -P "$(nproc)" -I{} sh -c '
  o="'"$OUT"'/obj/$(echo {} | tr / _).o"
  [ -f "$o" ] && [ "$o" -nt "'"$UP"'/engine/{}" ] && exit 0
  '"$CXX"' -c "'"$UP"'/engine/{}" -o "$o"'
$CXX -c "$HERE/ref_main.cpp" -o "$OUT/ref_main.o"
g++ -o "$OUT/ac3ref" "$OUT/ref_main.o" "$OUT"/obj/*.o -lpthread
echo "built $OUT/ac3ref"
