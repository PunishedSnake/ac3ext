#!/usr/bin/env python3
"""Does the DMA controller read what the EE wrote? A check PCSX2 cannot make.

    flight_dcache.py RAM.BIN VRAM.BIN [RAM.BIN VRAM.BIN ...] [--pictures 600] [--set KEY=VALUE ...]

The EE's writes stay in its data cache until a line is written back. A chain
that reads a block in place (a REF tag) gets what main memory holds: old words,
now and then, if nobody wrote the line back. PCSX2 has no such cache, so nothing
looks wrong there. This flies on from the dumps as flight_cost.py does, keeps a
second image of memory with only what SyncDCache and FlushCache have written
back, and compares every block that a chain reads in place with it.
It also keeps what each chain read in place until the EE waits for that picture,
and looks whether anybody wrote there meanwhile.

It exits with 1 when a block differs, and names the place. --break leaves one
written range out now and then, to see that the check notices.
The dumps are game data and stay out of the repository.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import flight_cost as fc


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("dumps", type=Path, nargs="+", metavar="RAM.BIN VRAM.BIN")
    p.add_argument("--pictures", type=int, default=600)
    p.add_argument("--set", action="append", default=[], metavar="KEY=VALUE", help="a setting (AC3EXT.CFG)")
    p.add_argument("--break", dest="spoil", action="store_true", help="leave a range out: the check must fail")
    a = p.parse_args()
    if len(a.dumps) % 2:
        p.error("pairs of a RAM and a VRAM dump")
    bad = 0
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        (tmp / "src").mkdir()
        (tmp / "out").mkdir()
        fc.tree(None, tmp / "src")
        if a.spoil:
            core = tmp / "src/runtime/src/gs/gs_core.c"
            text = core.read_text()
            line = "            SyncDCache((void *)s_ranges[i].lo, (void *)s_ranges[i].hi);"
            if line not in text:
                sys.exit("ref_writeback has changed: --break finds nothing to leave out")
            core.write_text(text.replace(line, "            if (i || g_ref_range_syncs % 7) " + line.strip()))
        fc.FLAGS.append("-DHOST_DCACHE")
        exe = fc.build(tmp / "src", tmp / "out")
        names = sorted((int(at, 16), name) for at, kind, name in re.findall(r"^(\w+) (\w) (\S+)$", subprocess.run(["nm", str(exe)], check=True, capture_output=True, text=True).stdout, re.M))
        cfg = tmp / "cfg"
        cfg.write_text("".join(f"{k}={v}\n" for k, v in {**fc.SETTINGS, **dict(s.split("=", 1) for s in a.set)}.items()))
        for ram, vram in zip(a.dumps[::2], a.dumps[1::2]):
            run = subprocess.run(["setarch", "-R", str(exe), str(ram.resolve()), str(vram.resolve()), "0", str(a.pictures)],
                                 env=dict(os.environ, CFG=str(cfg)), stdout=subprocess.PIPE, text=True)
            if run.returncode:
                sys.exit(f"the flight stopped: {run.returncode}")
            print(f"{ram}: " + re.search(r"^read in place: (.*)$", run.stdout, re.M)[1])
            def place(at):
                near = [n for n in names if n[0] <= at]
                return f"{near[-1][1]} + {at - near[-1][0]:#x}" if near and at - near[-1][0] < 1 << 24 else f"{at:#x}"
            for at, rest in re.findall(r"^lent (\w+): (.*)$", run.stdout, re.M):
                bad = 1
                print(f"  written while a picture reads it: {place(int(at, 16))}, {rest}")
            for at, rest in re.findall(r"^stale (\w+): (.*)$", run.stdout, re.M):
                bad = 1
                print(f"  not written back: {place(int(at, 16))}, {rest}")
    return bad


if __name__ == "__main__":
    sys.exit(main())
