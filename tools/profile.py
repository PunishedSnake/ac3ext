#!/usr/bin/env python3
"""The counts GCC lays the program out by (development tool).

    make -f Makefile.native PROFILE=gen BUILD=build/count
    (fly with it; it writes PROFILE_<field>.BIN, see docs/BUILDING.md)
    python3 tools/profile.py build/count PROFILE_*.BIN

Adds the streams of several flights up and puts one .gcda file a source into
game/platform/ps2/profile, which every build uses from then on. Counts only:
nothing of the game's data is in them. A function whose flow is no longer the
one they were made with is built as if it had none, and nobody is told (-w):
make new ones before a release that is about speed.
Needs ps2dev's EE tools."""
import argparse
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "game/platform/ps2/profile"
TOOL = "mips64r5900el-ps2-elf-gcov-tool"
SUMMARY = 0xA1000000            # GCOV_TAG_OBJECT_SUMMARY, behind the file's four words


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("build", type=Path, help="the build folder of the program that counted")
    p.add_argument("streams", type=Path, nargs="+", metavar="PROFILE.BIN")
    args = p.parse_args()
    build = args.build.resolve()
    for old in build.rglob("*.gcda"):
        old.unlink()
    for stream in args.streams:              # (each is added to what is there)
        subprocess.run([TOOL, "merge-stream", str(stream.resolve())], cwd=ROOT, check=True)
    # What the program cannot know: GCC calls a block hot that runs at least a
    # ten-thousandth as often as the hottest. That would be a wait of the idle
    # loop: say instead what makes it "once in 16 fields" (8 pictures).
    fields = sum(int(re.search(r"(\d+)\.BIN$", s.name)[1]) for s in args.streams)
    summary = struct.pack("<II", len(args.streams), fields // 16 * 10000)
    shutil.rmtree(OUT, ignore_errors=True)
    made = 0
    for counts in sorted(build.rglob("*.gcda")):
        to = OUT / counts.relative_to(build)
        to.parent.mkdir(parents=True, exist_ok=True)
        data = bytearray(counts.read_bytes())
        if struct.unpack_from("<II", data, 16) != (SUMMARY, 8):
            sys.exit(f"{counts}: not the form of file expected")
        data[24:32] = summary
        to.write_bytes(data)
        made += 1
    if not made:
        sys.exit("no counts in " + " ".join(map(str, args.streams)))
    head = subprocess.run(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT, stdout=subprocess.PIPE, text=True).stdout.strip()
    (OUT / "made").write_text(f"{made} sources, {len(args.streams)} flights, after {head}\n")
    print((OUT / "made").read_text(), end="")


if __name__ == "__main__":
    main()
