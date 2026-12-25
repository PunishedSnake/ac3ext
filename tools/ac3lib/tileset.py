"""TILES.BIN: the game's ground as a library of tiles (docs/MAP_FORMAT.md).

Each mission map of the disc becomes a tile set: its tile models, the 16-colour
texture pages and palettes they are drawn with, and the map itself. A map of
the Mission Builder takes its tiles from any of them, several at once, which
the mission packs cannot do: there every map has the same ten places in the
PS1's video memory and the same 64 palettes.

Made from the player's own discs by the builder, like TEXPACK.BIN: it never
ships with the project.

File (little-endian; offsets from the file's start):
    0   'AC3G', u32 version (2), u32 sets, u32 pages, u32 level sets,
        u32 offsets of: the set records, the pages, the level sets; u32 file size
    a set, 128 bytes:
        0   u32 id (CRC-32 of its tiles and palettes: maps name it by this)
        4   u8 missions[8]: who flies over it (255: nobody)
        12  u16 tiles, u16 pages
        16  u8 haze[4]: the colour its distance fades to
        20  u32 tiles_at, u32 tiles_size, u32 grid_at, u32 palettes_at
        36  u32 normals_at, u16 normals, u16 lights
        44  u32 quads, u32 vertices
        52  u16 page[16] (which of the file's pages), u16 levels[16]
        116 u16 sea[4]: the tiles its open sea is laid with, for an even and an
            odd x in an even row, then in an odd one (0: it has no sea)
        124 s16 level: how high (y down) its sea lies, or what is mostly its
            lowest ground; so that tiles of two sets can meet
    tiles: a record of 16 bytes each, then their data. The first record is
        tile 1 of the grid: 0 there is no tile at all
        record  u32 at (from tiles_at), u16 quads, u8 vertices, u8 water (how
                much of it, 255: all),
                s16 top, s16 foot (heights, y down), u8 rgb[3] (its mean
                colour from above), u8 pages used
        data    vertices, 8 bytes: s16 x, y, z (-1024..1024 in the tile,
                y down), 0; quads, 36 bytes: u8 corner[4], u8 uv[4][2],
                u8 page (of the set), u8 palette (of the set), u8 kind (1:
                texels as they are, 2: half transparent, 4: a colour for
                each corner), u8 surface (what is hit there, 0..15; 10h: a
                triangle, 20h: two planes), u16 normal[2],
                u8 colour[4][4] (r, g, b, 0; 128 is 1.0)
    grid: 256 x 256 u16, row by row along z: the tile's number (9 bits) and
        the game's own flags above it
    palettes: 64 of 16 colours (15 bits, red lowest; bit 15 as the disc has it),
        then the lights that pulse, 16 of 12 bytes, as the game has them: u16
        palette << 4 | colour, s16 speed, s16 where it begins, u16 0 (one
        colour is the palette's), u8[3] the other, 0; then the set's guide
        (tile_guide.py)
    normals: s16 x, y, z, 0 (4096: 1.0)
    pages: 32,768 bytes each, 256 x 256 texels, the left one in the low half
    level sets: 10,752 bytes each: the page at 128, 64 and 32 texels a side,
        each texel the index that comes nearest the mean of the four above it
        under the palette that shows there
"""
import struct
import zlib

from . import packs, tile_guide

GRID = 131072
PAGE = 32768
LEVELS = 8192 + 2048 + 512
SET = 128
TILES_MAX = 512
FLAG_BITS = 0x30F            # what the game's surface word holds: kind 0..15, a triangle (100h), two planes (200h)


def _entry(bpb, e):
    out = {}

    def visit(path, k, b):
        out[path[len(str(e['index'])):]] = b
    packs.walk(bpb[e['offset']:e['offset'] + e['size']], str(e['index']), visit)
    return out


def _sizes(bpb, e):
    sizes = {}

    def visit(path, k, b):
        if path.count('/') == 1:
            sizes[path.split('/')[1]] = len(b)
    packs.walk(bpb[e['offset']:e['offset'] + e['size']], str(e['index']), visit)
    return sizes


def _vram(leaves):
    """PS1 VRAM (1024 x 512 halfwords) as the pack's images leave it."""
    vram = bytearray(2048 * 512)
    for b in leaves.values():
        if len(b) < 20 or struct.unpack_from('<I', b, 0)[0] != 0x10:
            continue
        flags, = struct.unpack_from('<I', b, 4)
        at = 8
        blocks = []
        if flags & 8:
            blocks.append(at)
            at += struct.unpack_from('<I', b, at)[0]
        blocks.append(at)
        for bl in blocks:
            if bl + 12 > len(b):
                continue
            size, x, y, w, h = struct.unpack_from('<I4H', b, bl)
            for r in range(h):
                row = b[bl + 12 + 2 * w * r:bl + 12 + 2 * w * (r + 1)]
                if y + r < 512 and x + w <= 1024 and len(row) == 2 * w:
                    vram[2048 * (y + r) + 2 * x:2048 * (y + r) + 2 * (x + w)] = row
    return vram


def _page(vram, tpage):
    x, y = (tpage & 15) * 128, (tpage >> 4 & 1) * 256
    return b''.join(bytes(vram[2048 * (y + r) + x:2048 * (y + r) + x + 128]) for r in range(256))


def _lights(head):
    """The lights of a map's descriptor (palette_animate)."""
    n, = struct.unpack_from('<I', head, 116)
    return bytes(head[120:120 + 12 * min(n, 16)])


def _sea(models, grid):
    """(the four tiles of the open sea, its height); see the set's record."""
    at = [n & 511 for n in struct.unpack('<65536H', grid)]
    flat, foot = {}, {}
    for n, (verts, quads, _) in enumerate(models, 1):
        heights = {v[1] for v in verts}
        if quads:
            foot[n] = max(heights)
        if len(heights) == 1 and all(q[5] & 15 == 1 for q in quads):
            flat[n] = heights.pop()
    count = [{}, {}, {}, {}]
    level, ground = {}, {}
    for i, n in enumerate(at):
        if n in flat:
            c = count[i >> 7 & 2 | i & 1]
            c[n] = c.get(n, 0) + 1
            level[flat[n]] = level.get(flat[n], 0) + 1
        if n in foot:
            ground[foot[n]] = ground.get(foot[n], 0) + 1
    if not level:
        return (0, 0, 0, 0), max(ground, key=lambda y: (ground[y], y), default=0)
    y = max(level, key=level.get)
    best = [max((n for n in c if flat[n] == y), key=c.get, default=0) for c in count]
    some = next(n for n in best if n)
    return tuple(n or some for n in best), y


def _models(blob):
    """(vertices, quads, top) of each tile; a quad: corners, uvs, texture
    page word, palette word, drawing code, surface word, normals, colours."""
    n, = struct.unpack_from('<I', blob, 0)
    out = []
    for o in struct.unpack_from('<%dI' % n, blob, 4):
        _, vs, _, flat, gour = struct.unpack_from('<5I', blob, o)
        top, = struct.unpack_from('<h', blob, o + 22)
        nv, = struct.unpack_from('<i', blob, o + vs)
        verts = []
        for k in range(max(nv, 0)):
            g = o + vs + 4 + 20 * (k // 3)
            x, y = struct.unpack_from('<2h', blob, g + 4 * (k % 3))
            z, = struct.unpack_from('<h', blob, g + 12 + 2 * (k % 3))
            verts.append((x, y, z))
        quads = []
        for at, stride in ((flat, 36), (gour, 48)):
            if not at:
                continue
            cnt, = struct.unpack_from('<i', blob, o + at)
            for i in range(max(cnt, 0)):
                q = o + at + 4 + stride * i
                surface, na, nb = struct.unpack_from('<IHH', blob, q)
                idx = tuple(blob[q + 16:q + 20])
                uv0, uv1, uv23 = struct.unpack_from('<3I', blob, q + 20)
                cols = [bytes(blob[q + 32:q + 35])] * 4
                if stride == 48:
                    cols = [bytes(blob[q + 32 + 4 * k:q + 35 + 4 * k]) for k in range(4)]
                uv = struct.pack('<HHI', uv0 & 0xFFFF, uv1 & 0xFFFF, uv23)
                if max(idx) < len(verts):
                    quads.append((idx, uv, uv1 >> 16, uv0 >> 16, blob[q + 35] & 3 | (4 if stride == 48 else 0), surface, (na, nb), cols))
        out.append((verts, quads, top))
    return out


def _pick(key, pal, memo):
    """gs_mip.h, mip_pick4: which of four indices stands for them."""
    at = memo.get(key)
    if at is not None:
        return at
    idx = [key >> (4 * k) & 15 for k in range(4)]
    col = [pal[i] for i in idx]
    seen = [c for c in col if c]
    if len(seen) < 3:
        pick = next(k for k in range(4) if not col[k])
    else:
        mean = [sum(c >> s & 31 for c in seen) // len(seen) for s in (0, 5, 10)]
        pick = min((k for k in range(4) if col[k]),
                   key=lambda k: (sum(((col[k] >> s & 31) - m) ** 2 for s, m in zip((0, 5, 10), mean)), k))
    memo[key] = idx[pick]
    return idx[pick]


def _levels(page, cells, pals, memos):
    """The three smaller levels; cells: the palette of each 8 x 8 texels."""
    out, src, size = [], page, 256
    for level in range(3):
        half = size // 2
        dst = bytearray(half * half // 2)
        cell = half // 32                          # texels of the new level a cell is wide
        for y in range(half):
            a, b = size // 2 * (2 * y), size // 2 * (2 * y + 1)
            row = half // 2 * y
            line = 32 * (y // cell)
            for x in range(half):
                p = cells[line + x // cell]
                v = _pick(src[a + x] | src[b + x] << 8, pals[p], memos[p])
                dst[row + (x >> 1)] |= v << 4 * (x & 1)
        out.append(bytes(dst))
        src, size = dst, half
    return b''.join(out)


def _texel(page, u, v):
    return page[128 * v + (u >> 1)] >> 4 * (u & 1) & 15


def _shade(c):
    return (c & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c >> 10 & 31) * 255 // 31


def _quad_colour(q, page, pal):
    """Mean of the texels at 4 x 4 points times the corners' colours, and the
    points that show anything (far_mesh.c, quad_colour)."""
    uv, cols = q[1], q[7]
    total, hits = [0.0] * 3, 0
    for sy in (1, 3, 5, 7):
        for sx in (1, 3, 5, 7):
            w = ((8 - sx) * (8 - sy), sx * (8 - sy), (8 - sx) * sy, sx * sy)
            u = sum(w[k] * uv[2 * k] for k in range(4)) >> 6
            v = sum(w[k] * uv[2 * k + 1] for k in range(4)) >> 6
            c = pal[_texel(page, u, v)]
            if not c:
                continue
            hits += 1
            for i, t in enumerate(_shade(c)):
                total[i] += min(255.0, t * sum(w[k] * cols[k][i] for k in range(4)) / 64.0 / 128.0)
    return total, hits


class Library:
    def __init__(self):
        self.pages, self.page_at = [], {}
        self.levels, self.level_at = [], {}
        self.sets, self.grids, self.grid_at = [], [], {}

    def page(self, b):
        if b not in self.page_at:
            self.page_at[b] = len(self.pages)
            self.pages.append(b)
        return self.page_at[b]

    def level(self, page, cells, pals, memos):
        key = (page, bytes(cells), tuple(pals[p] for p in sorted(set(cells))))
        if key not in self.level_at:
            self.level_at[key] = len(self.levels)
            self.levels.append(_levels(self.pages[page], cells, pals, memos))
        return self.level_at[key]

    def add(self, leaves, missions):
        models = _models(leaves['/2'])
        if not any(q for _, q, _ in models):
            return False
        vram = _vram(leaves)
        raw = b''.join(bytes(vram[2048 * (256 + r) + 640:2048 * (256 + r) + 672]) for r in range(64))
        pals = [struct.unpack_from('<16H', raw, 32 * r) for r in range(64)]
        words = sorted({q[2] for _, quads, _ in models for q in quads})
        for _, quads, _ in models:
            for q in quads:
                if q[2] >> 7 & 3 or q[3] & 63 != 20 or not 256 <= q[3] >> 6 < 320:
                    raise ValueError('a tile with texture page %04x, palette %04x' % (q[2], q[3]))
        if len(words) > 16 or len(models) >= TILES_MAX:
            raise ValueError('%d pages, %d tiles' % (len(words), len(models)))
        local = {w: i for i, w in enumerate(words)}
        pages = [self.page(_page(vram, w)) for w in words]

        # which palette shows each 8 x 8 texels of each page: the one with most quads there
        votes = [[{} for _ in range(1024)] for _ in words]
        for _, quads, _ in models:
            for q in quads:
                us, vs = q[1][0::2], q[1][1::2]
                p = (q[3] >> 6) - 256
                for y in range(min(vs) >> 3, (max(vs) >> 3) + 1):
                    for x in range(min(us) >> 3, (max(us) >> 3) + 1):
                        c = votes[local[q[2]]][32 * y + x]
                        c[p] = c.get(p, 0) + 1
        memos = [{} for _ in range(64)]
        levels = []
        for i in range(len(words)):
            seen = {}
            for c in votes[i]:
                for p, n in c.items():
                    seen[p] = seen.get(p, 0) + n
            usual = max(seen, key=lambda p: (seen[p], -p))
            cells = bytearray(max(c, key=lambda p: (c[p], -p)) if c else usual for c in votes[i])
            levels.append(self.level(pages[i], cells, pals, memos))

        source = leaves['/6']
        normals, normal_at = [], {}

        def normal(ref):
            n = bytes(source[ref:ref + 6]) if ref + 6 <= len(source) else b'\0\0\0\xf0\0\0'
            if n not in normal_at:
                normal_at[n] = len(normals)
                normals.append(n + b'\0\0')
            return normal_at[n]

        records, data = bytearray(), bytearray()
        nq = nv = 0
        look = []                                  # (tile_guide.py)
        for verts, quads, top in models:
            at = 16 * len(models) + len(data)
            data += b''.join(struct.pack('<4h', *v, 0) for v in verts)
            total, weight, used = [0.0] * 3, 0.0, 0
            whole = water = 0.0
            for idx, uv, tpage, clut, kind, surface, refs, cols in quads:
                if surface & ~FLAG_BITS:
                    raise ValueError('a surface word %x' % surface)
                page, pal = local[tpage], (clut >> 6) - 256
                refs = [normal(refs[0]), normal(refs[1] if surface & 0x200 else refs[0])]
                data += bytes(idx) + uv + struct.pack('<4B2H', page, pal, kind, surface & 15 | surface >> 4 & 0x30, *refs)
                data += b''.join(c + b'\0' for c in cols)
                used |= 1 << page
                p = [verts[i] for i in idx]
                area = abs((p[3][0] - p[0][0]) * (p[2][2] - p[1][2]) - (p[3][2] - p[0][2]) * (p[2][0] - p[1][0])) * 0.5 + 1
                whole += area
                water += area if surface & 15 == 1 else 0
                got, hits = _quad_colour((idx, uv, tpage, clut, kind, surface, refs, cols), self.pages[pages[page]], pals[pal])
                if hits:
                    total = [t + g / hits * area for t, g in zip(total, got)]
                    weight += area
            rgb = [min(255, int(t / weight)) if weight else 0 for t in total]
            foot = max((v[1] for v in verts), default=0)
            records += struct.pack('<IHBBhh3BB', at, len(quads), len(verts), int(255 * water / whole) if whole else 0, top, foot, *rgb, min(255, bin(used).count('1')))
            nq += len(quads)
            nv += len(verts)
            corner = [None] * 4
            for x, y, z in verts:
                if abs(x) == 1024 and abs(z) == 1024:
                    c = (x > 0) + 2 * (z > 0)
                    corner[c] = y if corner[c] is None else max(corner[c], y)
            look.append(dict(texels=[(pages[local[q[2]]], q[1]) for q in quads], water=int(255 * water / whole) if whole else 0,
                             top=top, foot=foot, rgb=rgb, corner=corner))
        tiles = bytes(records + data)
        ids = zlib.crc32(raw, zlib.crc32(tiles))
        for s in self.sets:
            if s['id'] == ids and s['grid'] == leaves['/1']:
                s['missions'] += missions
                return True
        self.sets.append(dict(id=ids, missions=list(missions), tiles=tiles, ntiles=len(models), grid=leaves['/1'], palettes=raw,
                              normals=b''.join(normals), haze=bytes(leaves['/0'][8:11]) + b'\0', pages=pages, levels=levels,
                              lights=_lights(leaves['/0']), quads=nq, verts=nv, sea=_sea(models, leaves['/1']), look=look, sky=bytes(leaves['/0'])))
        self.sets[-1]['level'] = self.sets[-1]['sea'][1]
        return True

    def write(self, path):
        head = struct.Struct('<4s8I')
        blobs, at = [], 64 + SET * len(self.sets)
        placed = {}

        def put(b):
            nonlocal at
            if b in placed:
                return placed[b]
            pad = -at % 64
            blobs.append(b'\0' * pad + b)
            at += pad + len(b)
            placed[b] = at - len(b)
            return at - len(b)
        self.unknown = tile_guide.make(self.sets)
        recs = bytearray()
        for s in self.sets:
            m = (s['missions'] + [255] * 8)[:8]
            rec = struct.pack('<I8B2H4s', s['id'], *m, s['ntiles'], len(s['pages']), s['haze'])
            rec += struct.pack('<4I', put(s['tiles']), len(s['tiles']), put(s['grid']), put(s['palettes'] + s['lights'].ljust(192, b'\0') + s['guide']))
            rec += struct.pack('<IHHII', put(s['normals']), len(s['normals']) // 8, len(s['lights']) // 12, s['quads'], s['verts'])
            for k in ('pages', 'levels'):
                rec += struct.pack('<16H', *(s[k] + [0xFFFF] * 16)[:16])
            rec += struct.pack('<4Hh', *s['sea'][0], s['sea'][1])
            recs += rec.ljust(SET, b'\0')
        pages = put(b''.join(self.pages))
        levels = put(b''.join(self.levels))
        with open(path, 'wb') as f:
            f.write(head.pack(b'AC3G', 2, len(self.sets), len(self.pages), len(self.levels), 64, pages, levels, at).ljust(64, b'\0'))
            f.write(recs)
            for b in blobs:
                f.write(b)
        return at


def mission_entries(exe):
    """The pack of each of the 60 missions (800B0B08h of the game's program)."""
    base, = struct.unpack_from('<I', exe, 0x18)
    return struct.unpack_from('<60h', exe, 0x800 + 0x800B0B08 - base)


def build(bph, bpb, exe, path, log=None):
    """Writes TILES.BIN; returns (sets, pages, bytes)."""
    lib = Library()
    entries = {e['index']: e for e in packs.bph_entries(bph)}
    flown = {}
    for m, i in enumerate(mission_entries(exe)):
        if i > 0:
            flown.setdefault(i, []).append(m)
    for i in sorted(entries):
        try:
            sizes = _sizes(bpb, entries[i])
        except Exception:
            continue
        if sizes.get('0') != 312 or sizes.get('1') != GRID or '2' not in sizes or '6' not in sizes or i not in flown:
            continue
        ok = lib.add(_entry(bpb, entries[i]), flown[i])
        if log:
            log('  map %d (mission %s): %s' % (i, ', '.join(map(str, flown[i])), 'taken' if ok else 'no ground'))
    size = lib.write(path)
    return len(lib.sets), len(lib.pages), size
