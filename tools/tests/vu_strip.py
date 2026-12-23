"""Check the lane arithmetic of one vu1_tris.vsm loop on synthetic pairs.

This checks the actual source operands and masks. It does not model VU
latency, VIF decoding, DMA, float rounding or GS rasterisation.
"""
from pathlib import Path
import math
import random
import re


def instructions():
    source = (Path(__file__).resolve().parents[2] / "runtime/src/vu/vu1_tris.vsm").read_text()
    body = source.split("loop:", 1)[1].split("ibgtz", 1)[0]
    for line in body.splitlines():
        for ins in re.split(r"\s{2,}", line.partition(";")[0].strip()):
            if ins in ("", "NOP", "waitq"):
                continue
            head, args = ins.split(None, 1)
            op, _, mask = head.partition(".")
            yield op, mask or "xyzw", args.split(", ")


def pair(program, data, scale, offset, su, sv):
    regs = {"VF%02d" % i: dict.fromkeys("xyzw", None) for i in range(32)}
    acc = {"x": su * scale[3], "y": sv * scale[3]}   # (set before the loop: mulaw.xy ACC, VF12, VF10w)
    for reg, values in (("VF00", (0, 0, 0, 1)), ("VF10", scale),
                        ("VF11", offset), ("VF12", (su, sv, 16, 16384))):
        regs[reg].update(zip("xyzw", values))
    output = [[None]*4 for _ in range(6)]
    q = None

    def read(name, lane):
        if name == "Q":
            return q
        return regs[name[:4]][name[4:] or lane]

    for op, mask, args in program:
        dst, src = args[:2]
        if op == "lq":
            regs[dst].update(zip(mask, data[int(src.split("(")[0])]))
        elif op == "sq":
            word = output[int(src.split("(")[0])]
            for lane in mask:
                word["xyzw".index(lane)] = read(dst, lane)
        elif op == "div":
            q = read(src, "") / read(args[2], "")
        elif op in ("isubiu", "iaddiu"):
            continue
        else:
            for lane in mask:
                a = read(src, lane)
                if op.startswith("madd"):
                    v = acc[lane] + a * read(args[2], lane)
                elif op.startswith("mul"):
                    v = a * read(args[2], lane)
                elif op.startswith("add"):
                    v = a + read(args[2], lane)
                elif op in ("move", "itof0"):
                    v = a
                elif op == "ftoi0":
                    v = int(a)
                else:
                    raise ValueError(op)
                regs[dst][lane] = v
    return output


def main():
    program = list(instructions())
    rng = random.Random(0xac3)
    for i in range(4096):
        sx, sy = rng.choice((1, 1.5, 2)), rng.choice((1, 2, 2.5))
        half = rng.choice((0, 0.5))
        scale = (sx, sy, 256, half)
        su, sv = 1/(8 << (i%6)), 1/(8 << ((i//6)%6))
        offset = (16384*(1-sx), 16384*(1-sy), 0, 2)
        data, expected = [], []
        for j in range(2):
            rgba = [rng.randrange(256) for _ in range(4)]
            x, y = rng.randrange(-400, 400), rng.randrange(-240, 240)
            u, v = rng.randrange(256), rng.randrange(256)
            z = (0, 0xffffff)[j] if i == 0 else rng.randrange(1 << 24)
            d = rng.randrange(1, 65536)
            fx, fy = rng.randrange(16), rng.randrange(16)
            adc = 32768 if i & (1 << j) else 0
            data.extend([rgba, [x, y, 0, 0], [u, v, z & 255, fx], [d, z >> 8, fy, adc]])
            expected.extend([[(u+half)*su/d, (v+half)*sv/d, 1/d], rgba,
                             [int(16384+(16*x+fx)*sx), int(16384+(16*y+fy)*sy), z, adc]])
        for n, (got, want) in enumerate(zip(pair(program, data, scale, offset, su, sv), expected)):
            if n % 3:
                assert got == want, (i, n, got, want)
            else:
                assert all(math.isclose(a, b) for a, b in zip(got, want))
    print("VU1 source arithmetic passed for 8192 vertices")


if __name__ == "__main__":
    main()
