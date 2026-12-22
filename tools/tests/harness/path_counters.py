#!/usr/bin/env python3
"""Does a run exercise the renderer's promoted paths, and do its checks hold?

    python3 tools/tests/harness/path_counters.py AC3LOG.TXT [--native 31]

Reads the heartbeat of a flight (game/platform/ps2/main.c). Counters that
say something went wrong must be 0 at every heartbeat. A path that is on by
default must have run at least once: a picture that matches because the new
path never ran proves nothing. Exit code 1 if either fails."""
import argparse
import re
import sys

N = r"(\d+)"
# what must stay 0: name, pattern, group
WRONG = [
    ("remapped VIF words", rf"VU remap checked {N} bad {N}", 2),
    ("terrain textures", rf"terrain texture scans cumulative {N} bad {N}", 2),
    ("near tile cache", rf"near cumulative hits {N} fills {N} pinned {N} local materials {N} model rejects {N} bad {N}", 6),
    ("detail tile cache", rf"terrain detail cumulative hits {N} fills {N} tail {N} checks {N} bad {N}", 5),
    ("HUD runs", rf"HUD cumulative runs {N} fallback {N}", 2),
    ("HUD transfers lost", rf"transfers native {N} streamed {N} lost {N}", 3),
    ("draw list items lost", rf"draw list cumulative .*? lost {N} raw links", 1),
    ("links written past the draw list", rf"raw links {N};", 1),
    ("draw records lost", rf"records lost {N}", 1),
    ("polygon depths full", rf"notes full {N}", 1),
]
# what must run: name, pattern, group, the native_batch bit that turns it off (0: none), the bit that turns it on
PATHS = [
    ("draw list: records", rf"draw list cumulative pictures {N} items records {N}", 2, 16384, 0),
    ("draw list: aircraft tables", rf"draw list cumulative .*? aircraft {N}", 1, 16384, 0),
    ("material tables", rf"alone; calls {N} for {N} tiles", 2, 4096, 0),
    ("shared mip layers", rf"terrain mip layers of the map {N} for {N}", 1, 2048, 0),
    ("mip levels made", rf"built new/page or palette changed/evicted {N}/", 1, 0, 1),
    ("subdivided ground without packets", rf"subdivided ground without packets {N}", 1, 1024, 0),
    ("polygons with their own depth", rf"polygon depths cumulative own {N}", 1, 128, 0),
    ("far land patches", rf"land cumulative patches {N}", 1, 0, 0),
    ("window baked first", rf"land banks: view baked in ticks {N}", 1, 256, 0),
    ("inline uploads", rf"inline cumulative uploads/single/stream {N}/", 1, 8192, 8),
    ("ordered state", rf"ordered state {N}", 1, 0, 8),
    ("VU1 polygons", rf"native VU1/EE polygons {N}/", 1, 0, 0),
    ("light list cache", rf"model normal cache cumulative hits/misses {N}/", 1, 0, 0),
]


def check(text, native=31):
    """(problems, lines): what failed, and a line for each counter"""
    problems, lines = [], []
    for name, pattern, group in WRONG:
        found = [int(m.group(group)) for m in re.finditer(pattern, text)]
        if not found:
            lines.append(f"  -       {name}: not in the log")
            continue
        worst = max(found)
        lines.append(f"  {'ok' if not worst else 'WRONG':7} {name}: {worst}")
        if worst:
            problems.append(f"{name}: {worst}")
    for name, pattern, group, off, on in PATHS:
        if native & off or (on and not native & on):
            lines.append(f"  off     {name}")
            continue
        found = [int(m.group(group)) for m in re.finditer(pattern, text)]
        most = max(found, default=0)
        lines.append(f"  {'ran' if most else 'NOT RUN':7} {name}: {most}")
        if not most:
            problems.append(f"{name} never ran")
    return problems, lines


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("log")
    p.add_argument("--native", type=int, default=31, help="the run's native_batch")
    a = p.parse_args()
    with open(a.log, encoding="utf-8", errors="replace") as f:
        bad, report = check(f.read(), a.native)
    print("\n".join(report))
    sys.exit("; ".join(bad) if bad else 0)
