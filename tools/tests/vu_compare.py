"""A VU1 program against another version of it, on the packets of real flights.

    vu_compare.py far OLD.vsm --ram RAM_6600.BIN --vram VRAM_6600.BIN [--pictures 12] [key=value ...]

Flies on from a dump as chain_cost.py does and runs the same DMA chains twice,
through the tree's runtime/src/vu/vu1_<name>.vsm and through OLD. Every packet
either kicks must be the other's in all that the GS reads: of ST its S, T and Q,
of XYZF2 its 24 bits of Z and 8 of fog; nobody reads the rest. Then it says
what each costs.

Dumps hold game data: they stay on this machine. PS2DEV as for a build.
"""
import argparse
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

import chain_cost as cc
import flight_cost as fc

WORD = 0xFFFFFFFF
# what the GS takes of a PACKED quadword, by register descriptor
READ = {0: (0x7FF, 0, 0, 0), 1: (255, 255, 255, 255), 2: (WORD, WORD, WORD, 0), 4: (0xFFFF, 0xFFFF, 0x0FFFFFF0, 0x8FF0),
        5: (0xFFFF, 0xFFFF, WORD, 0x8000), 14: (WORD, WORD, 255, 0), 15: (0, 0, 0, 0)}


def kicks(path):
    data, at, out = path.read_bytes(), 0, []
    while at < len(data):
        n, = struct.unpack_from("I", data, at)
        out.append(data[at + 4:at + 4 + 16 * n])
        at += 4 + 16 * n
    return out


def read_of(packet):
    """the packet with what no one reads left out"""
    q, out, at = [struct.unpack_from("4I", packet, i) for i in range(0, len(packet), 16)], [], 0
    while at < len(q):
        tag = q[at]
        loops, flag, regs = tag[0] & 0x7FFF, tag[1] >> 26 & 3, tag[1] >> 28 or 16
        out.append(tag)
        at += 1
        if flag:
            out += q[at:]
            break
        names = tag[2] | tag[3] << 32
        for k in range(loops * regs):
            mask = READ.get(names >> 4 * (k % regs) & 15, (WORD,) * 4)
            out.append(tuple(a & b for a, b in zip(q[at + k], mask)))
        at += loops * regs
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", choices=sorted(cc.PLACES))
    ap.add_argument("old", type=Path)
    ap.add_argument("--ram", type=Path, required=True)
    ap.add_argument("--vram", type=Path, required=True)
    ap.add_argument("--warm", type=int, default=200)
    ap.add_argument("--pictures", type=int, default=12)
    ap.add_argument("--flight", type=Path, help="a flight program built before (flight_cost.py), not built again")
    ap.add_argument("setting", nargs="*")
    a = ap.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        exe, model, chain, cfg = a.flight, tmp / "chain_cost", tmp / "chain", tmp / "cfg"
        if not exe:
            (tmp / "src").mkdir(); (tmp / "out").mkdir()
            fc.tree(None, tmp / "src"); fc.build(tmp / "src", tmp / "out")
            exe = tmp / "out/flight"
        subprocess.run(["gcc", "-O2", "-o", str(model), str(fc.HOST / "chain_cost.c"), "-lm"], check=True)
        vu = cc.programs(tmp)
        cfg.write_text("".join(f"{k}={v}\n" for k, v in {**fc.SETTINGS, **dict(x.split("=") for x in a.setting)}.items()))
        run = ["setarch", "-R", str(exe), str(a.ram.resolve()), str(a.vram.resolve()), str(a.warm), str(a.pictures)]
        subprocess.run(run, env=dict(os.environ, CFG=str(cfg), CHAIN_TO=str(chain)), check=True, stdout=subprocess.DEVNULL)
        found = []
        for which in ("new", "old"):
            places = [f"{p}={at}" for p, at, _ in vu]
            if which == "old":
                blob = cc.assemble(a.old, tmp / f"before/vu1_{a.name}")
                places = [f"{blob if p.name == f'vu1_{a.name}.bin' else p}={at}" for p, at, _ in vu]
            out = subprocess.run([str(model), str(chain), *places, f"--kicks={tmp / which}"], check=True, capture_output=True, text=True).stdout
            row = [r for r in out.splitlines() if r.startswith(f"program vu1_{a.name}.bin ")][0]
            total = cc.figures([r for r in out.splitlines() if r.startswith("ticks ")][0])
            found.append(kicks(tmp / which))
            print(f"{which}: {len(found[-1])} packets, VU1 {total['vu']:.2f} ms a tick; " + row.split(" ", 2)[2][:150])
            print("".join(f"  {r}\n" for r in out.splitlines() if r.startswith("risk ") and ": 0 words" not in r), end="")
    new, old = found
    bad = [i for i, (x, y) in enumerate(zip(new, old)) if x != y and read_of(x) != read_of(y)]
    print(f"{len(bad)} packets differ" + (f", {len(new) - len(old):+d} packets" if len(new) != len(old) else ""))
    for i in bad[:2]:
        x, y = read_of(new[i]), read_of(old[i])
        at = [(k, [f"{v:08x}" for v in p], [f"{v:08x}" for v in q]) for k, (p, q) in enumerate(zip(x, y)) if p != q]
        print(f"packet {i}: {len(x)} and {len(y)} quadwords; {len(at)} differ: {at[:3]}")
    return 1 if bad or len(new) != len(old) else 0


if __name__ == "__main__":
    sys.exit(main())
