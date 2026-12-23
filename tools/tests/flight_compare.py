#!/usr/bin/env python3
"""Does the flight still draw what it drew? On the host, in seconds.

    flight_compare.py REVISION RAM.BIN... [--pictures N] [--fuzz N] [--units N]

Builds the game's own code (game/, no renderer) of a git revision and of the
working tree as two host libraries, runs both on from the same RAM images
with the same buttons, and compares every primitive of every picture in
order: its words, the drawing state it meets, the sub-pixel fractions and
depths the renderer finds for its corners (tools/tests/flight_compare/
driver.c). The working tree is run three ways: as it flies, with terrain and
models on the renderer's own paths (not compared), and without the native
build's projection. --fuzz: the same with random skies, weather and effects, which no
one mission has together. --units: each effect's producer called on random
state, both ways.

The images are 2 MB dumps of the game's RAM taken in flight (golden_frames.py
writes them as RAM_<field>.BIN): game data, kept out of the repository.
"""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent / "flight_compare"
INCLUDES = ["-Igame", "-Igame/include", "-Iruntime/include"]
FLAGS = ["-std=gnu11", "-O1", "-g", "-fPIC", "-w", "-ffunction-sections", "-fdata-sections", "-fno-strict-aliasing"]


def packet_notes(tree):
    """The notes that travel beside a packet are found through small tables:
    two packets can take each other's, and one of an older picture at the
    same address can be found again. A draw record carries its own. For the
    comparison no two packets share a slot, and nothing outlives its picture."""
    path = tree / "game/platform/gte/gte_native.c"
    text = path.read_text()
    for old, new in (("#define PKT_BITS 14", "#define PKT_BITS 19"),
                     ("#define GUEST_NOTES 2048", "#define GUEST_NOTES 524288"),
                     ("(a >> 4) & (GUEST_NOTES - 1)", "(a >> 2) & (GUEST_NOTES - 1)")):
        if old not in text:
            sys.exit(f"{path}: no \"{old}\" (tools/tests/flight_compare.py)")
        text = text.replace(old, new)
    path.write_text(text + "\nvoid gte_notes_clear(void) { memset(s_pkt_frac, 0, sizeof s_pkt_frac); memset(s_guest_note, 0, sizeof s_guest_note); }\n")


def build(tree, out, cc, extra):
    packet_notes(tree)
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
    p.add_argument("--way", type=int, choices=(1, 2, 3), help="only one of the three ways (3 for menus: the sub-pixel notes mean nothing there)")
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
        # (a negative number shifted left: the game does, and gcc defines it)
        san = ["-fsanitize=address,undefined", "-fno-sanitize=shift", "-fno-sanitize-recover=all"] if args.sanitize else []
        build(old, tmp / "a.so", cc, [])
        build(new, tmp / "b.so", cc, san + ["-DAC3_WATCH_TABLES"])
        driver = tmp / "driver"
        subprocess.run(cc + ["-std=gnu11", "-O2", "-g", "-w", "-rdynamic"] + san + INCLUDES +
                       [str(HERE / "driver.c"), str(HERE / "host.c"), "-ldl", "-lm", "-o", str(driver)], cwd=ROOT, check=True)

        def run(title, what, ways, count, seed, files, **env):
            nonlocal failed
            print(f"{title}:", end=" ", flush=True)
            done = subprocess.run([str(driver.resolve()), str(tmp / "a.so"), str(tmp / "b.so"), what] + ways + [str(count), str(seed)] + files,
                                  env={**os.environ, "ASAN_OPTIONS": "detect_leaks=0:handle_segv=0", **env}, stdout=subprocess.PIPE, text=True,
                                  cwd=tmp)            # (the game's memory cards are files there)
            failed += done.returncode != 0
            lines = done.stdout.strip().split("\n")
            print(lines[-1] if what == "pictures" and not done.returncode else
                  f"{len(lines)} producers the same" if not done.returncode else "\n" + done.stdout)

        # (NATIVE, FAST: driver.c)
        ways = (("all of it", ["0", "1"]), ("terrain and models native", ["1", "1"]), ("the PS1's projection", ["0", "0"]))
        for title, flags in ways[args.way - 1:args.way] if args.way else ways:
            run(title, "pictures", flags, args.pictures, 1, images)
        for n in range(args.fuzz):
            title, flags = ways[n % len(ways)]
            run(f"{title}, environment {n + 1}", "pictures", flags, args.pictures, n + 2, images, FUZZ="1")
        if args.units:
            for title, flags in ways[:1]:
                run(f"{title}, effects one by one", "units", flags, args.units, 1, images[:1])
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
