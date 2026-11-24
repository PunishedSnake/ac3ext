#!/bin/sh
# Run build/ac3ext.elf in PCSX2 (2.8.0 tested), headless under Xvfb, and capture the log.
#
#   tools/run_pcsx2.sh --bios BIOS.bin --files GAMEDIR [--elf build/ac3ext.elf]
#                      [--seconds 30] [--pcsx2 /path/to/AppRun] [--out build/pcsx2]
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
while [ $# -gt 0 ]; do
  case "$1" in
    --bios) BIOS=$2; shift 2 ;;
    --files) FILES=$2; shift 2 ;;
    --elf) ELF=$2; shift 2 ;;
    --seconds) SECONDS_RUN=$2; shift 2 ;;
    --pcsx2) PCSX2=$2; shift 2 ;;
    --out) OUT=$2; shift 2 ;;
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
[SPU2/Output]
Backend = Null
[Logging]
EnableSystemConsole = true
EnableEEConsole = true
EnableIOPConsole = true
EnableFileLogging = true
EOF

LOG="$OUT/pcsx2.log"
timeout -s INT "$SECONDS_RUN" xvfb-run -a "$PCSX2" -nogui -batch \
  -datapath "$(cd "$OUT/data" && pwd)" -logfile "$(pwd)/$LOG" \
  -elf "$(cd "$OUT/run" && pwd)/ac3ext.elf" >"$OUT/stdout.log" 2>&1 || true
echo "log: $LOG"
grep -E "AC3ext|FATAL|BIOS |GTE:|IO |\[trace\]|loaded|game files" "$LOG" 2>/dev/null | head -80 || true
