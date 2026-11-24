#!/bin/sh
# Run build/ac3ext.elf in PCSX2 (2.8.0 tested), headless under Xvfb, and capture the log.
#
#   tools/run_pcsx2.sh --bios BIOS.bin --files GAMEDIR [--elf build/ac3ext.elf]
#                      [--seconds 30] [--pcsx2 /path/to/AppRun] [--out build/pcsx2]
#                      [--shots 10,20,30]   (screenshots at those seconds: $OUT/shot_<s>.png)
#                      [--speed 1.0]        (emulation speed limit, 1.0 = real time)
#                      [--padscript TEXT]   (PADSCRIPT.TXT for scripted input)
#
# GAMEDIR holds the game files extracted from your disc (ACE3.BIN, ACE.BPB, ACE.BPH,
# ACE.SPB, ACE.SPH). They are copied next to the ELF so PCSX2's host: sees them.
set -eu

ELF=build/ac3ext.elf
SECONDS_RUN=30
PCSX2=${PCSX2:-pcsx2-qt}
OUT=build/pcsx2
BIOS=
FILES=
SHOTS=
SPEED=1.0
PADSCRIPT=
while [ $# -gt 0 ]; do
  case "$1" in
    --bios) BIOS=$2; shift 2 ;;
    --files) FILES=$2; shift 2 ;;
    --elf) ELF=$2; shift 2 ;;
    --seconds) SECONDS_RUN=$2; shift 2 ;;
    --pcsx2) PCSX2=$2; shift 2 ;;
    --out) OUT=$2; shift 2 ;;
    --shots) SHOTS=$2; shift 2 ;;
    --speed) SPEED=$2; shift 2 ;;
    --padscript) PADSCRIPT=$2; shift 2 ;;
    *) echo "unknown option $1" >&2; exit 2 ;;
  esac
done
[ -f "$BIOS" ] || { echo "need --bios <your PS2 BIOS dump>" >&2; exit 2; }
[ -f "$FILES/ACE3.BIN" ] || { echo "need --files <folder with ACE3.BIN etc.>" >&2; exit 2; }

# PCSX2 appends "PCSX2/" to -datapath
CFG="$OUT/data/PCSX2"
mkdir -p "$CFG/bios" "$CFG/inis" "$OUT/run"
cp "$BIOS" "$CFG/bios/bios.bin"
cp "$ELF" "$OUT/run/ac3ext.elf"
for f in "$FILES"/*; do ln -sf "$(cd "$(dirname "$f")" && pwd)/$(basename "$f")" "$OUT/run/"; done
rm -f "$OUT/run/PADSCRIPT.TXT"
[ -n "$PADSCRIPT" ] && printf '%s' "$PADSCRIPT" > "$OUT/run/PADSCRIPT.TXT"

cat > "$CFG/inis/PCSX2.ini" <<EOF
[UI]
SettingsVersion = 1
SetupWizardIncomplete = false
ConfirmShutdown = false
[Folders]
Bios = $(cd "$CFG/bios" && pwd)
[Filenames]
BIOS = bios.bin
[EmuCore]
HostFs = true
EnableFastBoot = true
[EmuCore/GS]
Renderer = 13
[Framerate]
NominalScalar = $SPEED
[SPU2/Output]
Backend = Null
[Logging]
EnableSystemConsole = true
EnableEEConsole = true
EnableIOPConsole = true
EnableFileLogging = true
EOF

mkdir -p "$OUT"
OUT=$(cd "$OUT" && pwd)
LOG="$OUT/pcsx2.log"
if [ -z "$SHOTS" ]; then
  timeout -s INT "$SECONDS_RUN" xvfb-run -a "$PCSX2" -nogui -batch \
    -datapath "$(cd "$OUT/data" && pwd)" -logfile "$LOG" \
    -elf "$(cd "$OUT/run" && pwd)/ac3ext.elf" >"$OUT/stdout.log" 2>&1 || true
else
  # GUI mode on a private X display so the game window can be captured with xwd
  DISP=:$((70 + $$ % 20))
  Xvfb $DISP -screen 0 1280x1024x24 >/dev/null 2>&1 &
  XPID=$!
  sleep 1
  DISPLAY=$DISP timeout -s INT "$SECONDS_RUN" "$PCSX2" -batch -fullscreen \
    -datapath "$(cd "$OUT/data" && pwd)" -logfile "$LOG" \
    -elf "$(cd "$OUT/run" && pwd)/ac3ext.elf" >"$OUT/stdout.log" 2>&1 &
  PPID_RUN=$!
  START=$(date +%s)
  for t in $(echo "$SHOTS" | tr ',' ' '); do
    while [ $(( $(date +%s) - START )) -lt "$t" ]; do sleep 0.5; done
    DISPLAY=$DISP xwd -root -silent | convert xwd:- "$OUT/shot_$t.png" 2>/dev/null || true
  done
  wait $PPID_RUN 2>/dev/null || true
  kill $XPID 2>/dev/null || true
fi
echo "log: $LOG"
grep -E "AC3ext|FATAL|BIOS |GTE:|IO |\[trace\]|loaded|game files" "$LOG" 2>/dev/null | head -80 || true
