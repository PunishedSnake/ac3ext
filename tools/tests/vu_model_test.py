"""chain_cost.c's VIF1 and VU1 on a chain of eight instructions made here.

A program loads a word, doubles it, stores it, kicks a packet of 101 quadwords
and writes over one of them while PATH1 still reads. Known: what it costs (each
result is used at once: two waits of three cycles), that the packet arrives, and
that the word written over is noticed. Needs gcc; no game data, no toolchain.
"""
from pathlib import Path
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
NOP_U, NOP_L, END = 0x000002FF, 0x8000033C, 1 << 30
XYZW = 15 << 21


def program():
    """(upper, lower) a cycle"""
    return [
        (NOP_U, XYZW | 1 << 16),                                    # lq VF01, 0(VI00)
        (XYZW | 1 << 16 | 1 << 11 | 2 << 6 | 0x28, NOP_L),          # add VF02, VF01, VF01
        (NOP_U, 0x01 << 25 | XYZW | 2 << 11 | 5),                   # sq VF02, 5(VI00)
        (NOP_U, 0x08 << 25 | 1 << 16 | 10),                         # iaddiu VI01, VI00, 10
        (NOP_U, 0x40 << 25 | 1 << 11 | 0x1B << 6 | 0x3C),           # xgkick VI01
        (NOP_U, 0x01 << 25 | XYZW | 2 << 11 | 60),                  # sq VF02, 60(VI00): in the packet
        (NOP_U | END, NOP_L),
        (NOP_U, NOP_L),
    ]


def chain():
    words = [0, 0, 0, 0x01000101]                                                       # STCYCL 1, 1
    words += [0x6C000000 | 1 << 16, *struct.unpack("4I", struct.pack("4f", 1, 2, 3, 4))]    # UNPACK V4-32 to 0
    words += [0x6C000000 | 101 << 16 | 10, 100 | 1 << 15, 1 << 28, 0xE, 0]                  # a GIF tag of 100 registers ...
    words += [0, 0, 0x3F, 0] * 100                                                          # ... all TEXFLUSH
    words += [0x14000000]                                                                   # MSCAL 0
    words += [0x11000000] + [0] * (-(len(words) + 1) % 4)                                   # FLUSH
    data = struct.pack(f"{len(words)}I", *words)
    return struct.pack("4I", ord("T"), 0, 0, 0) + struct.pack("5I", ord("C"), 0, 1, len(data), len(data)) + data


def main():
    if os.name == "nt" or not shutil.which("gcc"):
        print("vu_model_test: skipped (no gcc)")
        return False
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        exe = tmp / "chain_cost"
        subprocess.run(["gcc", "-O2", "-Wall", "-Wextra", "-Werror", "-o", str(exe), str(HERE / "host_gs/chain_cost.c"), "-lm"], check=True)
        (tmp / "test.bin").write_bytes(b"".join(struct.pack("2I", low, up) for up, low in program()))
        (tmp / "chain").write_bytes(chain())
        out = subprocess.run([str(exe), str(tmp / "chain"), f"{tmp / 'test.bin'}=0"], check=True, capture_output=True, text=True).stdout
    run = re.search(r"^program test.bin runs 1.0 busy (\S+) hazard (\S+) .* instructions 8$", out, re.M)
    cycles = [round(float(v) * 294912) for v in run.groups()]
    bad = []
    if cycles != [14, 6]:
        bad.append(f"{cycles} cycles, 14 and 6 expected")
    if " kicks 1 " not in out:
        bad.append("no kick")
    if "risk written over in a kick: 1 words, first with test.bin at 60" not in out:
        bad.append("the word written over was not noticed")
    print("vu_model_test: " + ("; ".join(bad) if bad else "ok"))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
