#!/usr/bin/env python3
"""What the pictures in PCSX2 GS dumps cost the GS, as an estimate.

    gs_cost.py DUMP.gs.zst [DUMP.gs.zst ...] [--skip 1] [--fields 32]

PCSX2 doesn't time the GS, so a run there says nothing about fill. This adds
up what every primitive asks of it: 8 pixels a clock with a texture, 16
without, in cells of 4x2 and 8x2 as the GS takes them (a narrow triangle pays
for the cells it only touches), at least 2 clocks a corner and 4 with a
texture, and 8 bytes a clock of image transfers, at 147.456 MHz.

Page misses, the texture cache, CLUT loads, and the waits between the GS,
VU1 and the DMA controller are not in it: the figures are for before and
after, and a lower bound of the real time. Only a PS2 decides.

The dumps (a hotkey of PCSX2: GS Dump Multi Frame) hold the game's textures
and stay out of the repository."""
import argparse
import ctypes
import subprocess
import sys
import tempfile
from pathlib import Path


class Buffer(ctypes.Structure):
    _fields_ = [("at", ctypes.c_void_p), ("size", ctypes.c_size_t), ("pos", ctypes.c_size_t)]


def unpack(path, to):
    data = Path(path).read_bytes()
    if not str(path).endswith(".zst"):
        to.write_bytes(data)
        return
    z = ctypes.CDLL("libzstd.so.1")
    z.ZSTD_createDStream.restype = ctypes.c_void_p
    z.ZSTD_decompressStream.restype = ctypes.c_size_t
    stream = ctypes.c_void_p(z.ZSTD_createDStream())
    held, room = ctypes.create_string_buffer(data, len(data)), ctypes.create_string_buffer(1 << 20)
    src = Buffer(ctypes.cast(held, ctypes.c_void_p), len(data), 0)
    with to.open("wb") as f:
        while True:
            dst = Buffer(ctypes.cast(room, ctypes.c_void_p), 1 << 20, 0)
            left = z.ZSTD_decompressStream(stream, ctypes.byref(dst), ctypes.byref(src))
            if left > 1 << 60:
                sys.exit(f"{path}: not a whole dump")
            f.write(room.raw[:dst.pos])
            if src.pos == src.size and dst.pos < 1 << 20:
                return


def cost(path, skip=1, fields=1 << 30):
    """One dump's figures, a field each: {"gs_ms": ..., "pixels": ..., "world": {...}}"""
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        subprocess.run(["gcc", "-O2", "-o", str(tmp / "cost"), str(Path(__file__).with_suffix(".c")), "-lm"], check=True)
        unpack(path, tmp / "dump")
        text = subprocess.run([str(tmp / "cost"), str(tmp / "dump"), str(skip), str(fields)], check=True, capture_output=True, text=True).stdout
    pairs = lambda words: {k: float(v) for k, v in zip(words[::2], words[1::2])}
    rows = text.splitlines()
    out = pairs(rows[0].split())
    for row in rows[1:]:
        out[row[2:16].strip()] = pairs(row[16:].split())
    return out


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("dumps", type=Path, nargs="+")
    p.add_argument("--skip", type=int, default=1, help="fields before the count (the first is a part of one)")
    p.add_argument("--fields", type=int, default=1 << 30)
    a = p.parse_args()
    for path in a.dumps:
        r = cost(path, a.skip, a.fields)
        print(f"{path.name}: {r['fields']:.0f} fields, GS {r['gs_ms']:.2f} ms a field (worst {r['worst_ms']:.2f}), images {r['image_ms']:.2f} ms, "
              f"{r['pixels'] / 1e6:.2f}M pixels, {r['textured'] / 1e6:.2f}M textured, {r['tris']:.0f} triangles, {r['sprites']:.0f} sprites, {r['qwords']:.0f} qwords")
        for k, v in r.items():
            if isinstance(v, dict):
                print(f"    {k:13s} {v['ms']:6.2f} ms {v['pixels'] / 1e6:6.2f}M pixels {v['tris']:8.0f} triangles {v['sprites']:6.0f} sprites")
