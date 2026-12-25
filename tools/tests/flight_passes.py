#!/usr/bin/env python3
"""EDGE SMOOTHING on the host: does every pass of a picture draw the same?

    flight_passes.py RAM.BIN VRAM.BIN [RAM.BIN VRAM.BIN ...]
                     [--pictures 300] [--set KEY=VALUE ...] [--sanitize]

The renderer makes the 3D world's packets once and queues them again for the
other passes (runtime/src/gs/gs_samples.c). That is right only if nothing in
them leans on what came before them, and if nothing they read in GS memory
was replaced meanwhile. This builds the flight as flight_cost.py does, flies
on from the dumps with the passes all in one place, takes VIF1's stream apart
and compares everything drawn with all it depends on (host_gs/passes.h).

It also says how often the renderer found that a picture could not be
repeated. What it cannot see: a VU1 program that reads VU1 memory nobody
filled in the pass; pictures from PCSX2 (native_batch +512 against +1024) can.
And one false alarm: only register 43 (ALPHA_2) different at a VU1 program's
start, in a picture with nearly nothing in it. A batch of several materials
sets it from VU1's memory, which is compared, but not followed into the GS.

The dumps are game data and stay out of the repository. Needs what
flight_cost.py needs, but for valgrind."""
import argparse
import os
import subprocess
import sys
import tempfile
from pathlib import Path

import flight_cost as fc

if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("dumps", type=Path, nargs="+", metavar="RAM.BIN VRAM.BIN")
    p.add_argument("--pictures", type=int, default=300)
    p.add_argument("--set", action="append", default=[], metavar="KEY=VALUE", help="a setting (AC3EXT.CFG)")
    p.add_argument("--sanitize", action="store_true", help="with UBSan")
    a = p.parse_args()
    if len(a.dumps) % 2:
        p.error("pairs of a RAM and a VRAM dump")
    if a.sanitize:
        fc.FLAGS += ["-fsanitize=undefined", "-fno-sanitize=alignment,shift", "-fno-sanitize-recover=undefined"]
    bad = 0
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        (tmp / "src").mkdir()
        (tmp / "out").mkdir()
        fc.tree(None, tmp / "src")
        exe = fc.build(tmp / "src", tmp / "out")
        for samples in (1, 2):
            settings = {**fc.SETTINGS, "edge_smoothing": samples, "native_batch": 31 + 512, **dict(s.split("=", 1) for s in a.set)}
            (tmp / "cfg").write_text("".join(f"{k}={v}\n" for k, v in settings.items()))
            for ram, vram in zip(a.dumps[::2], a.dumps[1::2]):
                run = subprocess.run(["setarch", "-R", str(exe), str(ram.resolve()), str(vram.resolve()), "0", str(a.pictures)],
                                     env=dict(os.environ, CFG=str(tmp / "cfg"), PASSES="1"), stdout=subprocess.PIPE, text=True)
                print(f"== {ram}, {2 * samples}X\n{run.stdout.strip()[-1500:]}")
                bad |= run.returncode != 0
    sys.exit(bad)
