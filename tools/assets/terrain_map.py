#!/usr/bin/env python3
"""A mission map from the disc as a height map and a colour map.

    python3 tools/assets/terrain_map.py GAME_FOLDER list
    python3 tools/assets/terrain_map.py GAME_FOLDER ENTRY OUT_DIR [--res N]

GAME_FOLDER: the built folder (DISC1.BIN in it) or one with ACE.BPH/BPB.
`list` names the BPH entries that are maps. For a map it writes:
    map_<entry>_height.png   16-bit grey, N samples a tile (default 8)
    map_<entry>_colour.png   the ground's colour (texture average x vertex
                             colour), the same size
and prints the map's height range. Game data: the pictures stay with you.

The map format (an entry of ACE.BPB, each part ULZ-packed):
    /0   the header, 312 bytes (fog, colours, sun, weather: mission_init.c)
    /1   the grid: 256 x 256 s16, row-major by z; the low 9 bits the tile
         model (0: none), the bits above flags the renderer does not use
    /2   the tile models: a count, then offsets; each a header (+4 vertex
         stream, +12 flat quads, +16 Gouraud quads, offsets from the model)
         - vertices: a count, then groups of three in 20 bytes (x and y of
           each in a word, then the three z), coordinates within the tile
           (-1024..1024; y down, so heights are -y)
         - quads: a count, then 36 (flat) or 48 (Gouraud) bytes: vertex
           indices at +16, UVs with palette and texture page at +20/+24/+28,
           colour and code at +32, three more colours at +36 (Gouraud)
    /11.. the map's images (TIMs, placed in PS1 VRAM by their headers)
A tile is 2048 units; tile (x, z) sits at (x * 2048, z * 2048).
"""
import argparse
import os
import struct
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from ac3lib import packs  # noqa: E402


def load_packs(game):
    if os.path.exists(os.path.join(game, 'ACE.BPB')):
        return open(os.path.join(game, 'ACE.BPH'), 'rb').read(), open(os.path.join(game, 'ACE.BPB'), 'rb').read()
    from ac3lib.disc import Disc
    d = Disc(os.path.join(game, 'DISC1.BIN'))
    return d.read('ACE.BPH'), d.read('ACE.BPB')


def entry_leaves(bph, bpb, index):
    """{'/1': bytes, '/11/u/3': bytes, ...} of one entry."""
    out = {}
    e = next(x for x in packs.bph_entries(bph) if x['index'] == index)

    def visit(path, k, b):
        out[path[len(str(index)):]] = b
    packs.walk(bpb[e['offset']:e['offset'] + e['size']], str(index), visit)
    return out


def map_entries(bph, bpb):
    found = []
    for e in packs.bph_entries(bph):
        try:
            sizes = {}

            def visit(path, k, b):
                if path.count('/') == 1:
                    sizes[path.split('/')[1]] = len(b)
            packs.walk(bpb[e['offset']:e['offset'] + e['size']], str(e['index']), visit)
            if sizes.get('0') == 312 and sizes.get('1') == 131072 and '2' in sizes:
                found.append(e['index'])
        except Exception:
            pass
    return found


def s16(v):
    return v - 65536 if v & 0x8000 else v


def tile_models(blob):
    n, = struct.unpack_from('<I', blob, 0)
    offs = struct.unpack_from('<%dI' % n, blob, 4)
    models = []
    for o in offs:
        m = blob[o:]
        _, vs, _, flat, gour = struct.unpack_from('<5I', m, 0)
        nv, = struct.unpack_from('<i', m, vs)
        verts = []
        for g in range((max(nv, 0) + 2) // 3):
            a = struct.unpack_from('<5I', m, vs + 4 + 20 * g)
            zs = (a[3] & 0xFFFF, a[3] >> 16, a[4] & 0xFFFF)
            for k in range(3):
                verts.append((s16(a[k] & 0xFFFF), s16(a[k] >> 16), s16(zs[k])))
        quads = []
        for off, stride in ((flat, 36), (gour, 48)):
            if not off:
                continue
            cnt, = struct.unpack_from('<i', m, off)
            for i in range(max(cnt, 0)):
                q = m[off + 4 + stride * i:off + 4 + stride * (i + 1)]
                idx = list(q[16:20])
                uv0, uv1, uv23, rgbc = struct.unpack_from('<4I', q, 20)
                cols = [rgbc] + (list(struct.unpack_from('<3I', q, 36)) if stride == 48 else [rgbc] * 3)
                uvs = [(uv0 & 255, uv0 >> 8 & 255), (uv1 & 255, uv1 >> 8 & 255), (uv23 & 255, uv23 >> 8 & 255), (uv23 >> 16 & 255, uv23 >> 24)]
                if max(idx) < len(verts):
                    quads.append((idx, uv1 >> 16, uv0 >> 16, uvs, cols))
        models.append((verts, quads))
    return models


def vram_of(leaves):
    """A 1024x512 PS1 VRAM image (halfwords) with the map's images placed."""
    vram = [0] * (1024 * 512)
    for path, b in leaves.items():
        if len(b) < 20 or struct.unpack_from('<I', b, 0)[0] != 0x10:
            continue
        flags, = struct.unpack_from('<I', b, 4)
        at = 8
        try:
            blocks = []
            if flags & 8:
                size, = struct.unpack_from('<I', b, at)
                blocks.append(at)
                at += size
            blocks.append(at)
            for bl in blocks:
                size, x, y, w, h = struct.unpack_from('<I4H', b, bl)
                px = struct.unpack_from('<%dH' % (w * h), b, bl + 12)
                for r in range(h):
                    if y + r < 512:
                        vram[(y + r) * 1024 + x:(y + r) * 1024 + x + w] = px[r * w:(r + 1) * w]
        except struct.error:
            continue
    return vram


def quad_colour(vram, tpage, clut, uvs, cols, memo):
    """The average colour (0..255 RGB) of a quad's texture area x its colour."""
    key = (tpage, clut, tuple(uvs))
    if key not in memo:
        tx, ty, depth = (tpage & 15) * 64, (tpage >> 4 & 1) * 256, tpage >> 7 & 3
        cx, cy = (clut & 63) * 16, clut >> 6
        us, vs = [u for u, _ in uvs], [v for _, v in uvs]
        r = g = b = n = 0
        for v in range(min(vs), max(vs) + 1, 2):
            for u in range(min(us), max(us) + 1, 2):
                if depth == 0:
                    c = vram[(ty + v) * 1024 + tx + u // 4] >> (4 * (u & 3)) & 15
                    col = vram[cy * 1024 + cx + c]
                elif depth == 1:
                    c = vram[(ty + v) * 1024 + tx + u // 2] >> (8 * (u & 1)) & 255
                    col = vram[cy * 1024 + cx + c]
                else:
                    col = vram[(ty + v) * 1024 + tx + u]
                if col == 0:
                    continue
                r += col & 31; g += col >> 5 & 31; b += col >> 10 & 31; n += 1
        memo[key] = (r * 255 // (31 * n), g * 255 // (31 * n), b * 255 // (31 * n)) if n else (0, 0, 0)
    t = memo[key]
    c = cols[0]   # (the vertex colour, 128 = 1.0; Gouraud: the four averaged)
    cr = sum(c & 255 for c in cols) / 4.0 / 128.0
    cg = sum(c >> 8 & 255 for c in cols) / 4.0 / 128.0
    cb = sum(c >> 16 & 255 for c in cols) / 4.0 / 128.0
    return (min(255, int(t[0] * cr)), min(255, int(t[1] * cg)), min(255, int(t[2] * cb)))


def raster_model(verts, quads, res, vram, memo):
    """(heights, colours) of a tile at res x res: the highest surface over
    each sample, None where no quad covers it."""
    h = [None] * (res * res)
    col = [(0, 0, 0)] * (res * res)
    for idx, tpage, clut, uvs, cols in quads:
        rgb = quad_colour(vram, tpage, clut, uvs, cols, memo)
        p = [verts[i] for i in idx]
        for tri in ((0, 1, 2), (1, 3, 2)):
            (x0, y0, z0), (x1, y1, z1), (x2, y2, z2) = (p[t] for t in tri)
            den = (z1 - z2) * (x0 - x2) + (x2 - x1) * (z0 - z2)
            if not den:
                continue
            for sz in range(res):
                fz = -1024 + (sz + 0.5) * 2048 / res
                for sx in range(res):
                    fx = -1024 + (sx + 0.5) * 2048 / res
                    a = ((z1 - z2) * (fx - x2) + (x2 - x1) * (fz - z2)) / den
                    b = ((z2 - z0) * (fx - x2) + (x0 - x2) * (fz - z2)) / den
                    c = 1 - a - b
                    if a < -1e-6 or b < -1e-6 or c < -1e-6:
                        continue
                    height = -(a * y0 + b * y1 + c * y2)
                    k = sz * res + sx
                    if h[k] is None or height > h[k]:
                        h[k] = height
                        col[k] = rgb
    return h, col


def write_png(path, w, h, rows, mode):
    """mode 'grey16' (rows of ints 0..65535) or 'rgb' (rows of (r, g, b))."""
    raw = bytearray()
    for row in rows:
        raw.append(0)
        if mode == 'grey16':
            for v in row:
                raw += struct.pack('>H', v)
        else:
            for c in row:
                raw += bytes(c)

    def chunk(k, d):
        return struct.pack('>I', len(d)) + k + d + struct.pack('>I', zlib.crc32(k + d) & 0xffffffff)
    ihdr = struct.pack('>IIBBBBB', w, h, 16 if mode == 'grey16' else 8, 0 if mode == 'grey16' else 2, 0, 0, 0)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', ihdr) + chunk(b'IDAT', zlib.compress(bytes(raw), 6)) + chunk(b'IEND', b''))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('game')
    ap.add_argument('entry')
    ap.add_argument('out', nargs='?')
    ap.add_argument('--res', type=int, default=8, help='samples a tile, each way (default 8)')
    a = ap.parse_args()
    bph, bpb = load_packs(a.game)
    if a.entry == 'list':
        print('maps (BPH entries):', ' '.join(map(str, map_entries(bph, bpb))))
        return
    index = int(a.entry)
    leaves = entry_leaves(bph, bpb, index)
    grid = struct.unpack('<65536h', leaves['/1'])
    models = tile_models(leaves['/2'])
    vram = vram_of(leaves)
    memo, patches = {}, {}
    res = a.res
    used = sorted({g & 511 for g in grid if g & 511})
    for m in used:
        if m - 1 < len(models):   # (the grid's model numbers count from 1)
            patches[m] = raster_model(*models[m - 1], res, vram, memo)
    W = 256 * res
    heights = [0.0] * (W * W)
    colours = [(0, 0, 0)] * (W * W)
    lo, hi = 1e9, -1e9
    for tz in range(256):
        for tx in range(256):
            m = grid[tz * 256 + tx] & 511
            if m not in patches:
                continue
            ph, pc = patches[m]
            for sz in range(res):
                base = (tz * res + sz) * W + tx * res
                for sx in range(res):
                    v = ph[sz * res + sx]
                    if v is None:
                        continue
                    heights[base + sx] = v
                    colours[base + sx] = pc[sz * res + sx]
                    lo, hi = min(lo, v), max(hi, v)
    os.makedirs(a.out, exist_ok=True)
    span = max(1.0, hi - lo)
    write_png(os.path.join(a.out, 'map_%d_height.png' % index), W, W,
              ([int((heights[y * W + x] - lo) * 65535 / span) for x in range(W)] for y in range(W)), 'grey16')
    write_png(os.path.join(a.out, 'map_%d_colour.png' % index), W, W, (colours[y * W:(y + 1) * W] for y in range(W)), 'rgb')
    print('map %d: %d tile models (%d used), heights %d..%d units, %dx%d samples' % (index, len(models), len(used), lo, hi, W, W))


if __name__ == '__main__':
    main()
