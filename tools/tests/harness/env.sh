# tools/tests/harness/env.sh - where things are; override any of these in the
# environment before sourcing. Sourced by the other harness scripts.
: "${PS2DEV:=$HOME/ps2dev/ps2dev}"                    # ps2dev toolchain (ee-gcc, dvp-as)
: "${AC3_PCSX2:=$HOME/pcsx2/squashfs-root}"           # extracted PCSX2 AppImage (v2.x)
: "${AC3_GAME:=$HOME/ac3/gamefiles}"                  # a game folder made by resub_build.py (the user's own files)
AC3_HARNESS=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
: "${AC3_USERCFG:=$AC3_HARNESS/user.cfg}"   # settings every run starts from
export PS2DEV PS2SDK=$PS2DEV/ps2sdk GSKIT=$PS2DEV/gsKit PATH=$PATH:$PS2DEV/bin:$PS2DEV/ee/bin
AC3_REPO=$(cd "$AC3_HARNESS/../../.." && pwd)
AC3_SCRIPTS=$AC3_HARNESS/scripts
ac3_sets() {   # the user.cfg settings as --set arguments (the language menu left out)
    local k v out=""
    while IFS='=' read -r k v; do case "$k" in ''|\#*|language|language_menu) ;; *) out="$out --set $k=$v";; esac; done < "$AC3_USERCFG"
    echo "$out --set language=0 --set language_menu=0"
}
