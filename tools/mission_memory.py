"""What each mission took of the PS2's memory, from AC3LOG.TXT files.

    mission_memory.py AC3LOG.TXT [more logs]

One row a mission: the least memory free, the largest block at the worst
moment, the emotion pool's peak by owner, the pressure, and what was still
open from missions before. Land or mip storage in the last column is a leak;
the disc's shelves may stay. The logs are the game's own (docs/EMOTION_POOL.md).
"""
import re
import sys
from pathlib import Path

FREE = re.compile(r"memory: phase (\w+), mission (-?\d+): (\d+) KB of (\d+) free, (\d+) in one piece")
POOL = re.compile(r"memory: phase \w+, mission (-?\d+): pool KB work/mip/land/disc (\d+)/(\d+)/(\d+)/(\d+), of earlier missions (\d+)/(\d+)/(\d+)/(\d+)")
TOOK = re.compile(r"memory: mission (-?\d+) took: least free (\d+) KB, pool peak (\d+) KB, pressure (\d+), trims (\d+)")


def table(texts):
    """{mission: {free, piece, whole, pool, owners, old, pressure, trims}}"""
    rows = {}
    def row(m):
        return rows.setdefault(int(m), dict(free=10**9, piece=0, whole=0, pool=0, owners=[0] * 4, old=[0] * 4, pressure=0, trims=0))
    for text in texts:
        for line in text.splitlines():
            if m := FREE.search(line):
                r, free = row(m[2]), int(m[3])
                r["whole"] = int(m[4])
                if free < r["free"]:
                    r["free"], r["piece"] = free, int(m[5])
            elif m := POOL.search(line):
                r, v = row(m[1]), [int(x) for x in m.groups()[1:]]
                r["owners"] = [max(a, b) for a, b in zip(r["owners"], v[:4])]
                r["old"] = v[4:]                       # (the last look: a map lets go when the next one loads)
            elif m := TOOK.search(line):
                r = row(m[1])
                r["free"] = min(r["free"], int(m[2]))
                r["pool"] = max(r["pool"], int(m[3]))
                r["pressure"] = max(r["pressure"], int(m[4]))
                r["trims"] += int(m[5])
    return rows


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    rows = table(Path(p).read_text(errors="replace") for p in sys.argv[1:])
    print("mission  least free KB  in one piece  pool peak  work/mip/land/disc  pressure  trims  kept from before")
    for k, r in sorted(rows.items()):
        print(f"{k:7}  {r['free']:7} ({100 * r['free'] // max(r['whole'], 1):2} %)  {r['piece']:12}  {r['pool'] or sum(r['owners']):9}  "
              f"{'/'.join(map(str, r['owners'])):>18}  {r['pressure']:8}  {r['trims']:5}  {'/'.join(map(str, r['old']))}"
              + ("  LEAK" if k >= 0 and (r["old"][1] or r["old"][2]) else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
