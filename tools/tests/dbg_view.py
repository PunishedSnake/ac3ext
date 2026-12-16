#!/usr/bin/env python3
"""Debug-build dumps (runtime/src/gs/gs_debug.c) as PNGs.

    python3 tools/tests/dbg_view.py ZBUF_6700.BIN [out.png]

A dump: a 16-byte header (magic "AC3Z" Z buffer / "AC3W" 32-bit work
target, width, height, GS pixel format, bytes per pixel, 0, 0 as 16-bit)
then the pixels, read back linear by the GS in that format.
- Z: a grey ramp over the values present (0, the cleared far end, black;
  nearer brighter), stretched between the 1st and 99.9th percentiles of
  the non-zero values so the ground's gradient shows.
- Work target: RGB as stored (alpha dropped); a 16-bit one (2 bytes a
  pixel) expanded from 5 bits a channel.
Pure Python (zlib), no extra modules: dumps are made from the game's data,
keep them and their PNGs on your own machine.
"""
import struct
import sys
import zlib


def write_png(path, w, h, rows):
    """rows: list of bytes, 3 bytes a pixel"""
    raw = b''.join(b'\x00' + r for r in rows)
    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
                + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


def read_dump(path):
    data = open(path, 'rb').read()
    magic = data[:4]
    w, h, psm, bpp = struct.unpack('<4H', data[4:12])
    px = data[16:]
    fmt = '<%d%s' % (w * h, 'H' if bpp == 2 else 'I')
    vals = list(struct.unpack(fmt, px[:w * h * bpp]))
    return magic, w, h, psm, bpp, vals


def dump_png(src, dst):
    magic, w, h, psm, bpp, vals = read_dump(src)
    rows = []
    if magic == b'AC3Z':
        mask = 0xFFFFFF if bpp == 4 else 0xFFFF
        nz = sorted(v & mask for v in vals if v & mask)
        lo = nz[len(nz) // 100] if nz else 0
        hi = nz[min(len(nz) - 1, len(nz) * 999 // 1000)] if nz else 1
        span = max(1, hi - lo)
        for y in range(h):
            r = bytearray()
            for v in vals[y * w:(y + 1) * w]:
                v &= mask
                g = 0 if not v else max(16, min(255, 16 + (v - lo) * 239 // span))
                r += bytes((g, g, g))
            rows.append(bytes(r))
    elif bpp == 2:
        for y in range(h):
            r = bytearray()
            for v in vals[y * w:(y + 1) * w]:
                r += bytes(((v & 31) << 3, ((v >> 5) & 31) << 3, ((v >> 10) & 31) << 3))
            rows.append(bytes(r))
    else:
        for y in range(h):
            r = bytearray()
            for v in vals[y * w:(y + 1) * w]:
                r += bytes((v & 255, (v >> 8) & 255, (v >> 16) & 255))
            rows.append(bytes(r))
    write_png(dst, w, h, rows)


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    dump_png(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else sys.argv[1][:-4] + '.png')
