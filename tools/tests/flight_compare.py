#!/usr/bin/env python3
"""Does the flight still draw what it drew? On the host, in seconds.

    flight_compare.py REVISION RAM.BIN... [--pictures N] [--fuzz N] [--units N]

Builds the game's own code (game/, no renderer) of a git revision and of the
working tree as two host libraries, runs both on from the same RAM images
with the same buttons, and compares every primitive of every picture in
order: its words, the drawing state it meets, the sub-pixel fractions and
depths the renderer finds for its corners (tools/tests/flight_compare/
driver.c). --fuzz: the same with random skies, weather and effects, which no
one mission has together. --units: each effect's producer called on random
state.

The images are 2 MB dumps of the game's RAM taken in flight (golden_frames.py
writes them as RAM_<field>.BIN): game data, kept out of the repository.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent / "flight_compare"
INCLUDES = ["-Igame", "-Igame/include", "-Iruntime/include"]
FLAGS = ["-DPOINTS_EXACT", "-std=gnu11", "-O1", "-g", "-fPIC", "-w", "-ffunction-sections", "-fdata-sections", "-fno-strict-aliasing"]


def native_polygons(tree):
    """The game's own stand-ins for the renderer's ways in are left out: the
    driver has them (driver.c)."""
    path = tree / "game/logic/game_vars.c"
    path.write_text(re.sub(r"__attribute__\(\(weak\)\) void display_(?:native_poly|native_local|near_vu|far_vu)\(.*?\n?\{.*?\}\n", "", path.read_text(), flags=re.S))


def build(tree, out, cc, extra):
    native_polygons(tree)
    objects = out.with_suffix(".o.d")
    objects.mkdir()
    sources = [s for s in sorted((tree / "game").rglob("*.c"))
               if not any(part in ("ps2", "gte") for part in s.relative_to(tree).parts[:-1])]

    def compile_one(source):
        name = source.relative_to(tree)
        obj = objects / ("_".join(name.parts) + ".o")
        subprocess.run(cc + FLAGS + extra + INCLUDES + ["-c", str(name), "-o", str(obj)], cwd=tree, check=True)
        return str(obj)

    with ThreadPoolExecutor(os.cpu_count()) as pool:
        compiled = list(pool.map(compile_one, sources))
    subprocess.run(cc + extra + ["-shared", "-Wl,-Bsymbolic", "-Wl,--gc-sections"] + compiled + ["-lm", "-o", str(out)], check=True)
    shutil.rmtree(objects)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("revision")
    p.add_argument("images", nargs="+", type=Path)
    p.add_argument("--pictures", type=int, default=300, help="for each image and way (default 300)")
    p.add_argument("--fuzz", type=int, default=8, metavar="N", help="random environments (default 8)")
    p.add_argument("--units", type=int, default=1000, metavar="N", help="calls of each producer (default 1000)")
    p.add_argument("--between", action="store_true", help="the working tree with FRAME RATE 60: its RAM and the ticks' own pictures must be as without")
    p.add_argument("--sanitize", action="store_true", help="the working tree with AddressSanitizer and UBSan")
    args = p.parse_args()
    cc = os.environ.get("CC", "gcc").split()
    images = [str(i.resolve()) for i in args.images]
    failed = 0
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        old, new = tmp / "old", tmp / "new"
        old.mkdir()
        archive = subprocess.run(["git", "archive", args.revision, "game", "runtime"], cwd=ROOT, check=True, stdout=subprocess.PIPE).stdout
        subprocess.run(["tar", "-x", "-C", str(old)], input=archive, check=True)
        for part in ("game", "runtime"):
            shutil.copytree(ROOT / part, new / part)
        if (old / "game/platform/gte").is_dir():
            # that revision's vertex streams had no places in the pixel on the
            # host, and its missile smoke took a depth the PS1 left behind
            points = new / "game/platform/points.c"
            points.write_text(points.read_text().replace("*frac = (u16)(0x100 | (x16 & 15) | (y16 & 15) << 4);", "*frac = 0;"))
            # (and its ground went to VU1 only where there is one)
            state = old / "game/logic/game_vars.c"
            state.write_text(state.read_text().replace("int display_far_vu_ok(void) { return 0; }", "int display_far_vu_ok(void) { return 1; }"))
            step7 = old / "game/logic/step7.c"
            load = "gte_mtc2(0, mem_r32(0x800B4124u + 8 * k));"
            step7.write_text(step7.read_text().replace(load, load + " gte_mtc2(1, mem_r32(0x800B4128u + 8 * k));"))
        # (a negative number shifted left: the game does, and gcc defines it)
        san = ["-fsanitize=address,undefined", "-fno-sanitize=shift", "-fno-sanitize-recover=all"] if args.sanitize else []
        build(old, tmp / "a.so", cc, [])
        build(new, tmp / "b.so", cc, san + ["-DAC3_WATCH_TABLES"])
        driver = tmp / "driver"
        subprocess.run(cc + ["-std=gnu11", "-O2", "-g", "-w", "-rdynamic"] + san + INCLUDES +
                       [str(HERE / "driver.c"), str(HERE / "host.c"), "-ldl", "-lm", "-o", str(driver)], cwd=ROOT, check=True)

        scaled = {"SCALED_DEPTHS": "1"} if "const u16 *vz, u32 zs)" in (old / "game/logic/port.h").read_text() else {}

        def run(title, what, count, seed, files, **env):
            nonlocal failed
            env.update(scaled)
            env.update({"BETWEEN": "1"} if args.between and "BETWEEN" not in env else {})
            print(f"{title}:", end=" ", flush=True)
            done = subprocess.run([str(driver.resolve()), str(tmp / "a.so"), str(tmp / "b.so"), what, str(count), str(seed)] + files,
                                  env={**os.environ, "ASAN_OPTIONS": "detect_leaks=0:handle_segv=0", **env}, stdout=subprocess.PIPE, text=True,
                                  cwd=tmp)            # (the game's memory cards are files there)
            failed += done.returncode != 0
            lines = done.stdout.strip().split("\n")
            print(lines[-1] if what == "pictures" and not done.returncode else
                  f"{len(lines)} producers the same" if not done.returncode else "\n" + done.stdout)

        run("as it flies", "pictures", args.pictures, 1, images)
        if args.between:                    # (the pictures between drawn from the tick's own poses: nothing may tell which was first)
            run("every tick drawn twice", "pictures", args.pictures, 1, images, BETWEEN="2")
        for n in range(args.fuzz):
            run(f"environment {n + 1}", "pictures", args.pictures, n + 2, images, FUZZ="1")
        if args.units:
            run("effects one by one", "units", args.units, 1, images[:1])
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
