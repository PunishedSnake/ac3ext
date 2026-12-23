#!/usr/bin/env python3
"""Two builds of the flight, compared by every word they send the GS and VU1.

    flight_packets.py REVISION RAM.BIN VRAM.BIN [RAM.BIN VRAM.BIN ...]
                      [--pictures 300] [--set KEY=VALUE ...]

The working tree and a git revision are built as flight_cost.py builds them
(the game's code, the GPU front end and the GS backend on the host), fly on
from the same dumps with the same buttons, and each picture's VIF1 chain,
with the data it reads in place, is hashed. For changes that must not change
anything: the renderer's order, a cache, arithmetic written another way. The
first picture that differs is written out by both and the first words that
differ are shown with what VIF1 and the GIF take them for.

The figures of VU0 and of the EE's FPU are the host's floats in both builds.
The dumps are game data and stay out of the repository. Needs what
flight_cost.py needs, but for valgrind."""
import argparse
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import flight_cost as fc

GS = {0x00: "PRIM", 0x01: "RGBAQ", 0x02: "ST", 0x03: "UV", 0x04: "XYZF2", 0x05: "XYZ2", 0x06: "TEX0_1", 0x07: "TEX0_2", 0x08: "CLAMP_1", 0x09: "CLAMP_2",
      0x0C: "XYZF3", 0x0D: "XYZ3", 0x14: "TEX1_1", 0x15: "TEX1_2", 0x18: "XYOFFSET_1", 0x19: "XYOFFSET_2", 0x1C: "TEXCLUT", 0x34: "MIPTBP1_1",
      0x35: "MIPTBP1_2", 0x36: "MIPTBP2_1", 0x37: "MIPTBP2_2", 0x3B: "TEXA", 0x3D: "FOGCOL", 0x3F: "TEXFLUSH", 0x40: "SCISSOR_1", 0x41: "SCISSOR_2",
      0x42: "ALPHA_1", 0x43: "ALPHA_2", 0x45: "DTHE", 0x46: "COLCLAMP", 0x47: "TEST_1", 0x48: "TEST_2", 0x49: "PABE", 0x4A: "FBA_1", 0x4B: "FBA_2",
      0x4C: "FRAME_1", 0x4D: "FRAME_2", 0x4E: "ZBUF_1", 0x4F: "ZBUF_2", 0x50: "BITBLTBUF", 0x51: "TRXPOS", 0x52: "TRXREG", 0x53: "TRXDIR",
      0x54: "HWREG", 0x60: "SIGNAL", 0x61: "FINISH", 0x62: "LABEL"}


def fly(exe, cfg, ram, vram, warm, pictures, dump=None, to=None):
    env = dict(os.environ, CFG=str(cfg), PACKETS=str(-1 if dump is None else dump))
    if to:
        env["PACKETS_TO"] = str(to)
    run = subprocess.run(["setarch", "-R", str(exe), str(ram), str(vram), str(warm), str(pictures)], env=env, stdout=subprocess.PIPE, text=True)
    if run.returncode:
        sys.exit(f"the flight stopped: {run.returncode}\n{run.stdout[-400:]}")
    return [line.split()[2:] for line in run.stdout.splitlines() if line.startswith("picture ")]


def words(path):
    data = path.read_bytes()
    return memoryview(data).cast("I")


def tell(w, at):
    """The VIF command and, in a GIF packet, the register that word `at` belongs to."""
    i, last = 0, ("start", 0)
    while i < len(w):
        v = w[i]
        cmd, num, imm = v >> 24 & 0x7F, v >> 16 & 255, v & 0xFFFF
        size = 1
        if cmd == 0x4A:
            size += 2 * (num or 256)
        elif cmd in (0x50, 0x51):
            size += 4 * (imm or 65536)
        elif cmd == 0x20:
            size += 1
        elif cmd in (0x30, 0x31):
            size += 4
        elif cmd >= 0x60:
            vn, vl = cmd >> 2 & 3, cmd & 3
            size += ((num or 256) * (vn + 1) * (32 >> vl if vl < 3 else 4) + 31) // 32
        if at < i + size:
            if cmd in (0x50, 0x51):
                q, end = i + 1, i + size
                while q < end:
                    nloop, flg, nreg = w[q] & 0x7FFF, w[q + 1] >> 26 & 3, w[q + 1] >> 28 or 16
                    regs = w[q + 2] | w[q + 3] << 32
                    n = 4 * nloop * (nreg if flg == 0 else 1) if flg != 1 else 4 * ((nloop * nreg + 1) // 2)
                    if at < q + 4 + n:
                        if at < q + 4:
                            return f"a GIF tag, {nloop} x {nreg} registers"
                        k = (at - q - 4) // 4
                        if flg == 0:
                            reg = regs >> 4 * (k % nreg) & 15
                            row = q + 4 + 4 * k
                            return f"GIF loop {k // nreg}: " + (GS.get(w[row + 2] & 255, hex(w[row + 2] & 255)) + f" = {w[row] | w[row + 1] << 32:016x}" if reg == 14 else f"packed {GS.get(reg, reg)}")
                        return "image data"
                    q += 4 + n
            return f"VIF {'UNPACK' if cmd >= 0x60 else {0: 'NOP', 0x14: 'MSCAL', 0x17: 'MSCNT', 0x4A: 'MPG'}.get(cmd, hex(cmd))} to {imm & 1023} x {num}, word {at - i}"
        i += size
    return str(last)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("revision")
    p.add_argument("dumps", type=Path, nargs="+", metavar="RAM.BIN VRAM.BIN")
    p.add_argument("--pictures", type=int, default=300)
    p.add_argument("--warm", type=int, default=0, help="pictures flown before the comparison")
    p.add_argument("--show", type=int, default=12, help="words shown that differ")
    p.add_argument("--set", action="append", default=[], metavar="KEY=VALUE", help="a setting (AC3EXT.CFG)")
    a = p.parse_args()
    if len(a.dumps) % 2:
        p.error("pairs of a RAM and a VRAM dump")
    bad = 0
    with tempfile.TemporaryDirectory() as tmp:
        tmp, exe = Path(tmp), []
        for name, revision in (("a", a.revision), ("b", None)):
            (tmp / name / "src").mkdir(parents=True)
            (tmp / name / "out").mkdir()
            fc.tree(revision, tmp / name / "src")
            exe.append(fc.build(tmp / name / "src", tmp / name / "out"))
        cfg = tmp / "cfg"
        cfg.write_text("".join(f"{k}={v}\n" for k, v in {**fc.SETTINGS, **dict(s.split("=", 1) for s in a.set)}.items()))
        with ThreadPoolExecutor(2) as pool:
            for ram, vram in zip(a.dumps[::2], a.dumps[1::2]):
                old, new = pool.map(lambda e: fly(e, cfg, ram.resolve(), vram.resolve(), a.warm, a.pictures), exe)
                differ = [i for i, (x, y) in enumerate(zip(old, new)) if x != y]
                total = sum(int(x[1]) for x in new)
                print(f"{ram}: {len(new)} pictures, {total} words, {len(differ)} differ" + (f", first {differ[0]}" if differ else ""))
                if not differ:
                    continue
                bad = 1
                first = differ[0]
                out = [tmp / "words_a", tmp / "words_b"]
                list(pool.map(lambda j: fly(exe[j], cfg, ram.resolve(), vram.resolve(), a.warm, a.pictures if first + 1 > a.pictures else first + 1, first, out[j]), (0, 1)))
                x, y = words(out[0]), words(out[1])
                shown, count = 0, abs(len(x) - len(y))
                print(f"  picture {first}: {len(x)} words before, {len(y)} now")
                for i in range(min(len(x), len(y))):
                    if x[i] != y[i]:
                        count += 1
                        if shown < a.show:
                            shown += 1
                            print(f"  word {i}: {x[i]:08x} -> {y[i]:08x}  {tell(y, i)}")
                print(f"  {count} words differ")
    return bad


if __name__ == "__main__":
    sys.exit(main())
