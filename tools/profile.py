#!/usr/bin/env python3
"""The counts GCC lays the program out by (development tool).

    make -f Makefile.native PROFILE=gen BUILD=build/count
    (fly with it; it writes PROFILE_<field>.BIN, see docs/BUILDING.md)
    python3 tools/profile.py build/count PROFILE_*.BIN

Adds the streams of several flights up and puts one .gcda file a source into
game/platform/ps2/profile, which every build uses from then on. Counts only:
nothing of the game's data is in them. GCC takes a function's counts as long
as its flow is the one they were made with, and warns nobody when it is not
(-w): make new ones before a release that is about speed.
Needs ps2dev's EE tools."""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "game/platform/ps2/profile"
TOOL = "mips64r5900el-ps2-elf-gcov-tool"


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
    shutil.rmtree(OUT, ignore_errors=True)
    made = 0
    for counts in sorted(build.rglob("*.gcda")):
        to = OUT / counts.relative_to(build)
        to.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(counts, to)
        made += 1
    if not made:
        sys.exit("no counts in " + " ".join(map(str, args.streams)))
    head = subprocess.run(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT, stdout=subprocess.PIPE, text=True).stdout.strip()
    (OUT / "made").write_text(f"{made} sources, {len(args.streams)} flights, after {head}\n")
    print((OUT / "made").read_text(), end="")


if __name__ == "__main__":
    main()
