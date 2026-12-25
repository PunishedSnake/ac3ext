"""TILES.BIN (tools/ac3lib/tileset.py) from a made-up map: every tile, texel,
palette, normal and grid word comes back from the file as its format says."""
import os
import struct
import sys
import tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from ac3lib import tile_guide, tileset


def tim(x, y, w, h, data):
    return struct.pack('<III4H', 0x10, 0, 12 + len(data), x, y, w, h) + data


def model(verts, quads):
    """quads: (corners, uvs, page word, palette row, code, surface, normals, colours)"""
    groups = b''
    padded = verts + [(0, 0, 0)] * (-len(verts) % 3)
    for k in range(0, len(padded), 3):
        a, b, c = padded[k:k + 3]
        groups += struct.pack('<6h', *a[:2], *b[:2], *c[:2]) + struct.pack('<4h', a[2], b[2], c[2], 0)
    lists = [b'', b'']
    for idx, uv, page, row, code, surface, refs, cols in quads:
        many = len(cols) == 4
        q = struct.pack('<I2HII4B', surface, *refs, 0, 0, *idx)
        q += struct.pack('<BBHBBHBBBB', uv[0], uv[1], (256 + row) << 6 | 20, uv[2], uv[3], page, *uv[4:])
        q += bytes(cols[0]) + bytes([code])
        for c in cols[1:]:
            q += bytes(c) + b'\0'
        lists[many] += q
    v = 24
    f = v + 4 + len(groups)
    g = f + 4 + len(lists[0])
    head = struct.pack('<5I2h', 0x11230000, v, 0, f, g, min(p[1] for p in verts), min(p[1] for p in verts))
    return head + struct.pack('<I', len(verts)) + groups + struct.pack('<I', len(lists[0]) // 36) + lists[0] + struct.pack('<I', len(lists[1]) // 48) + lists[1]


def main():
    square = [(-1024, 0, 1024), (1024, 0, 1024), (-1024, 0, -1024), (1024, 0, -1024)]
    hill = square + [(0, -500, 0)]
    grey, red = (128, 128, 128), (90, 10, 20)
    tiles = [
        (square, [((0, 1, 2, 3), (0, 0, 63, 0, 0, 63, 63, 63), 0x26, 3, 0x2C, 1, (8, 8), [grey])]),
        (hill, [((0, 1, 2, 4), (64, 64, 127, 64, 64, 127, 127, 127), 0x27, 9, 0x2C, 0x202, (8, 16), [red]),
                ((1, 3, 4, 2), (0, 64, 63, 64, 0, 127, 63, 127), 0x26, 3, 0x3C, 0x105, (16, 16), [grey, red, grey, red])]),
    ]
    blobs, at = [], 4 + 4 * len(tiles)
    offsets = []
    for t in tiles:
        b = model(*t)
        offsets.append(at)
        blobs.append(b)
        at += len(b)
    grid = [1] * 65536
    grid[256 * 9 + 5] = 2 | 0x200
    pages = [bytes((x * 7 + y * 3 + p) & 255 for y in range(256) for x in range(128)) for p in range(2)]
    palettes = struct.pack('<1024H', *((i * 37) & 0x7FFF for i in range(1024)))
    leaves = {
        '/0': bytes(8) + bytes([100, 110, 120]) + bytes(105) + struct.pack('<IHhhH4B', 1, 0x35, 9, 77, 0, 51, 25, 25, 0) + bytes(180), '/1': struct.pack('<65536H', *grid),
        '/2': struct.pack('<%dI' % (1 + len(tiles)), len(tiles), *offsets) + b''.join(blobs),
        '/3/0': tim((0x26 & 15) * 64, 0, 64, 256, pages[0]),
        '/3/1': tim((0x27 & 15) * 64, 0, 64, 256, pages[1]), '/3/2': tim(320, 256, 16, 64, palettes),
        '/6': struct.pack('<12h', 0, 0, 0, 0, 0, -4096, 0, 0, 100, -4000, 200, 0),
    }
    lib = tileset.Library()
    assert lib.add(leaves, [7])
    with tempfile.TemporaryDirectory() as tmp:
        path = os.path.join(tmp, 'T.BIN')
        size = lib.write(path)
        with open(path, 'rb') as f:
            b = f.read()
    assert size == len(b)
    magic, version, sets, npages, nlevels, sets_at, pages_at, levels_at, whole = struct.unpack_from('<4s8I', b)
    assert (magic, version, sets, npages, nlevels, whole) == (b'AC3G', 2, 1, 2, 2, size)
    r = struct.unpack_from('<I8B2H4B5I2H2I16H16H4Hh', b, sets_at)
    assert r[1] == 7 and r[2] == 255 and r[9:11] == (2, 2) and r[11:14] == (100, 110, 120)
    tiles_at, _, grid_at, palettes_at, normals_at, normals = r[15:21]
    assert b[grid_at:grid_at + 131072] == leaves['/1'] and b[palettes_at:palettes_at + 2048] == palettes
    assert r[21] == 1 and b[palettes_at + 2048:][:12] == leaves['/0'][120:132]
    assert r[56:61] == (1, 1, 1, 1, 0)                                      # (the water tile, at height 0)
    for k in range(2):
        assert b[pages_at + 32768 * r[24 + k]:][:32768] == pages[k]
    for k, (verts, quads) in enumerate(tiles):
        at, nq, nv, water, top, foot = struct.unpack_from('<IHBBhh', b, tiles_at + 16 * k)
        assert water == (255 if k == 0 else 0) and nv >= len(verts) and nq == len(quads) and top == min(v[1] for v in verts) and foot == 0
        for i, v in enumerate(verts):
            assert struct.unpack_from('<3h', b, tiles_at + at + 8 * i) == v
        flat_first = sorted(quads, key=lambda q: len(q[7]))
        for i, (idx, uv, page, row, code, surface, refs, cols) in enumerate(flat_first):
            q = b[tiles_at + at + 8 * nv + 36 * i:][:36]
            assert tuple(q[:4]) == idx and tuple(q[4:12]) == uv and q[12] == page - 0x26 and q[13] == row
            assert q[14] == (code & 3 | (4 if len(cols) == 4 else 0))
            assert q[15] == (surface & 15 | (0x10 if surface & 0x100 else 0) | (0x20 if surface & 0x200 else 0))
            n = struct.unpack_from('<2H', q, 16)
            want = [refs[0], refs[1] if surface & 0x200 else refs[0]]
            for a, ref in zip(n, want):
                assert a < normals and b[normals_at + 8 * a:][:6] == leaves['/6'][ref:ref + 6]
            for c in range(4):
                assert tuple(q[20 + 4 * c:][:3]) == cols[c if len(cols) == 4 else 0]
    # the guide: which kind of ground each tile is, and what it is for
    at = palettes_at + 2048 + 192
    kinds, stamps = b[at], b[at + 1]
    assert kinds <= tile_guide.KINDS and stamps <= tile_guide.STAMPS and b[at + 4:at + 12] == leaves['/0'][:8]
    notes = at + 4 + 312 + 32 * tile_guide.KINDS + 8 * tile_guide.STAMPS + 2 * tile_guide.KINDS * tile_guide.SWATCH ** 2
    assert notes - at == 1084 + 7168                                        # (sizeof(TileGuide), tile_sets.c)
    assert all(b[notes + 6 * k] < len(tile_guide.GROUPS) for k in range(2)) and b[notes] == tile_guide.SEA
    print('tileset: a made-up map comes back whole')


if __name__ == '__main__':
    main()
