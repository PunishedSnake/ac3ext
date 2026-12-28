"""The depth the ground's VU1 programs give a corner, against the renderer's rule.

Runs the depth's own instructions of vu1_far.vsm and vu1_clip.vsm (the z and w
lanes, in their order; no latency, no float rounding) on corners at many
depths, with the constants gs_vu1_far.c hands over, and compares with
min(Z_A + Z_B / SZ, Z_C / SZ) of gs_depth.h. Ground that lost the first half of
the rule stood in front of the player's own aircraft.
"""
from pathlib import Path
import random
import re

ROOT = Path(__file__).resolve().parents[2]


def constants():
    names = {}
    for name, value in re.findall(r"^#define (Z_[A-Z]+)\s+(.+?)\s*(?:/\*.*)?$", (ROOT / "runtime/src/gs/gs_depth.h").read_text(), re.M):
        try:
            names[name] = eval(re.sub(r"(\d)f\b", r"\1", value), {"__builtins__": {}}, names)
        except (NameError, SyntaxError):
            pass                                                        # (Z_ROWS and the like)
    return names


def upper(text):
    """the upper instructions of a stretch, in order"""
    for line in text.splitlines():
        ins = line.partition(";")[0].strip().split("\t")[0].strip()
        ins = re.split(r"\s{2,}", ins)[0]
        if ins and ins != "NOP" and not ins.endswith(":"):
            head, args = ins.split(None, 1)
            op, _, mask = head.partition(".")
            yield op, mask or "xyzw", args.split(", ")


def run(program, regs, q=None):
    """the lanes named in the masks; what nobody set counts as 0"""
    def read(name, lane):
        if name == "Q":
            return q
        return regs.get(name[:4], {}).get(name[4:] or lane, 0.0)
    for op, mask, args in program:
        kind = re.match(r"(mula|madda|madd|mul|add|sub|maxx?|mini|ftoi0|itof0|opmula|opmsub)", op)
        if not kind or args[0] == "ACC" or kind[0] in ("madd", "opmsub"):
            continue                                                    # (colours, texture coordinates)
        new = {}
        for lane in mask:
            a = read(args[1], lane)
            b = read(args[2], lane) if len(args) > 2 else 0.0
            new[lane] = (a * b if op.startswith("mul") else a + b if op.startswith("add") else a - b if op.startswith("sub")
                         else max(a, b) if op.startswith("max") else min(a, b) if op.startswith("mini") else a)
        regs.setdefault(args[0], {}).update(new)


def main():
    k = constants()
    a, b, c, ground, front = k["Z_A"], k["Z_B"], k["Z_C"], k["Z_GROUND"], k["Z_FRONT"]
    assert abs(a + b / k["Z_MEET"] - c / k["Z_MEET"]) < 1e-6 * k["Z_SPLIT"] and abs(a + b / front - 65535) < 1e-6 * 65535 and a > 0

    def rule(sz):
        return min(a + b / sz, c / sz, ground)

    # what is nearer is never behind, and the front is above the ground's limit
    depths = [front * 1.01 ** i for i in range(1000)]
    assert all(min(a + b / x, c / x) > min(a + b / y, c / y) for x, y in zip(depths, depths[1:])) and ground < 65535
    c9, c11 = dict(zip("xyzw", (b, a, 4096.0, 255.0))), dict(zip("xyzw", (128.0, 1 / 256, c, ground)))
    rng = random.Random(0xac3)
    far = (ROOT / "runtime/src/vu/vu1_far.vsm").read_text()
    ready = list(upper(far.split("\nquads:", 1)[1].split("\nqloop:", 1)[0]))
    body = list(upper(far.split("[sched begin]", 1)[1].split("[sched end]", 1)[0]))
    clip = (ROOT / "runtime/src/vu/vu1_clip.vsm").read_text()
    start = list(upper(clip.split("\nvu1_clip_start:", 1)[1].split("\ntloop:", 1)[0]))
    loop = list(upper(clip.split("\neloop:", 1)[1].split("; GROUND DETAIL", 1)[0]))
    for _ in range(4000):
        sz = [rng.choice((front, 100.0, 3000.0, 60000.0, 250000.0)) * rng.uniform(0.5, 1.5) for _ in range(4)]
        zero = {"VF00": dict(x=0.0, y=0.0, z=0.0, w=1.0)}
        # a quad: X, Y, depth and Q of its corners in VF02..VF05; the four depths leave in VF20, VF23, VF20 again, VF21
        regs = dict(zero, VF15=dict(c11), VF24=dict(c9))
        run(ready, regs)
        for n, z in enumerate(sz):
            regs["VF%02d" % (2 + n)] = dict(x=0.0, y=0.0, z=z, w=1.0 / z)
        got = []
        for ins in body:
            run([ins], regs)
            if ins[0] == "ftoi0" and ins[2][0] in ("VF20", "VF21", "VF23"):
                got.append(regs[ins[2][0]]["z"])
        assert len(got) == 4
        for g, z in zip(got, (sz[0], sz[1], sz[2], sz[3])):
            assert abs(g - rule(z)) < 1e-9 * 65536, ("vu1_far", sz, got)
        for z in sz:
            regs = dict(zero, VF06=dict(c9), VF07=dict(c11), VF31=dict(x=0.5, y=65520.0, z=-1.0, w=0.0))
            run(start, regs)
            regs["VF20"] = dict(x=0.0, y=0.0, z=z, w=0.0)
            run(loop, regs, 1.0 / z)
            assert abs(regs["VF29"]["z"] - rule(z)) < 1e-9 * 65536, ("vu1_clip", z, regs["VF29"], rule(z))
    print("the ground's VU1 programs give every corner the renderer's depth")


if __name__ == "__main__":
    main()
