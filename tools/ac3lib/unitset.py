"""UNITS.BIN: the game's aircraft and ground units, each for itself
(docs/MAP_FORMAT.md, "Units").

A mission's pack has the few units that mission needs, with their textures
where that pack has room. The Mission Builder puts any of them into any
mission, so here each type stands alone: its model, its texture moved to the
corner of a page, its palettes, and the records one mission flies it with
(hit points, flight performance, weapons, behaviour). The type numbers are the
game's own; which is which was seen from the models' shapes.

Made from the player's own discs by the builder; it never ships with the
project.

File (little-endian): 'AC3U', u32 version (1), u32 units, u32 file size; then
a record of 256 bytes for each unit:
    0   u8 kind (0 flies, 1 on the ground, 2 on the ground but drawn as an
        aircraft: a helicopter), u8 type, u8 squares (1: a texture of 128 x
        128 texels, 4: of 256 x 256), u8 palettes
    4   u32 model_at, u32 model_size, u32 texture_at, u32 palettes_at
    20  u16 radius, u8 details (models, near to far), u8 0
    24  u32 detail_at[4] (in the model's data)
    40  the definition: 44 bytes, of a ground unit 36
    84  unit type, 16 bytes; 100 flight performance, 40 (a ground unit's
        route, 48); 148 the 24, 172 the 12, 184 the 8 bytes its definition
        names beside those (a ground unit: its weapon, 24, and area, 16);
        192 its behaviour, 32 bytes; 224 u8 which of those there are (1 the
        24, 2 the 12, 4 the 8 or 16)
model: the pack's bytes, its pointers from the model's own start, texture page
0 and palettes 0.. in the polygons, texels from the texture's corner; texture:
4 bits a texel, 64 or 128 bytes a row
"""
import struct

from . import packs, tileset

RECORD = 256


def _missions(bph, bpb, exe):
    entries = {e['index']: e for e in packs.bph_entries(bph)}
    for m, i in enumerate(tileset.mission_entries(exe)):
        if i <= 0 or i not in entries:
            continue
        leaves = tileset._entry(bpb, entries[i])
        if '/7' in leaves and '/3' in leaves:
            yield m, leaves


def _tables(f):
    """The unit tables of a mission file, of each of its variants."""
    first, = struct.unpack_from('<I', f, 0)
    for base in struct.unpack_from('<3I', f, 4) if first == 3 else (0,):
        t = base + struct.unpack_from('<I', f, base + 4)[0]
        words = struct.unpack_from('<18I', f, t)
        yield (t, words, base + struct.unpack_from('<I', f, base + 8)[0])


def _units(f):
    for t, w, perf in _tables(f):
        def at(k):
            return t + 4 * w[k // 4]
        for i in range(2, w[2]):
            d = f[at(0x18) + 44 * i:at(0x18) + 44 * i + 44]
            if d[2] == 255 or d[2] > 31:
                continue
            blobs = [f[at(0x1C) + 16 * d[32]:][:16], f[perf + 40 * d[3]:][:40], f[at(0x24) + 24 * d[33]:][:24],
                     f[at(0x28) + 12 * d[34]:][:12] if d[34] != 255 else b'', f[at(0x2C) + 8 * d[35]:][:8] if d[35] != 255 else b'',
                     f[at(0x20) + 32 * d[36]:][:32]]
            yield 0, d[1], d[2], bytes(d), blobs
        for i in range(w[3]):
            d = f[at(0x30) + 36 * i:at(0x30) + 36 * i + 36]
            if d[2] == 255:
                continue
            blobs = [f[at(0x1C) + 16 * d[32]:][:16], f[at(0x38) + 48 * d[34]:][:48], f[at(0x34) + 24 * d[33]:][:24] if d[33] != 255 else b'',
                     b'', f[at(0x3C) + 16 * d[35]:][:16] if d[35] != 255 else b'', b'']
            yield 2 if d[31] == 1 else 1, d[1], d[2], bytes(d), blobs


def _model(leaves, flies, number):
    """(its models' offsets, end, the pack's bytes) of one unit."""
    b = leaves['/3' if flies else '/5']
    n, = struct.unpack_from('<I', b, 0)
    if flies:
        at = struct.unpack_from('<4I', b, 4 + 16 * number)
        every = sorted(set(struct.unpack_from('<%dI' % n, b, 4)) | {len(b)})
    else:
        if number >= n:
            return None
        at = struct.unpack_from('<I', b, 4 + 4 * number) * 4
        every = sorted(set(struct.unpack_from('<%dI' % n, b, 4)) | {len(b)})
    out = []
    for a in at:
        if a not in [o[0] for o in out]:
            end = next((e for e in every if e > a), len(b))
            out.append((a, end))
    return [bytes(b[a:e]) for a, e in out]


def _lists(model, flies):
    """The polygons of a model: (offset, corners, offset of its texture words)."""
    w = struct.unpack_from('<7I', model, 0)
    if flies:
        kinds = ((w[5], 32, 3, 20), (w[6], 36, 4, 24))
    else:
        kinds = ((w[3], 36, 4, 20), (w[4], 48, 4, 20))
    for at, stride, corners, uv in kinds:
        if not at or at + 4 > len(model):
            continue
        n, = struct.unpack_from('<I', model, at)
        for i in range(n):
            q = at + 4 + stride * i
            if q + stride <= len(model):
                yield q, corners, q + uv


def _corners(model, uv, corners):
    a, b, c = struct.unpack_from('<3I', model, uv)
    out = [(a & 255, a >> 8 & 255), (b & 255, b >> 8 & 255), (c & 255, c >> 8 & 255)]
    if corners == 4:
        out.append((c >> 16 & 255, c >> 24))
    return b >> 16, a >> 16, out


def _pack(models, flies, vram):
    """Moves the textures the models show into one square: (models, squares, texels, palettes) or None."""
    boxes, cluts = {}, []
    for m in models:
        for _, corners, uv in _lists(m, flies):
            page, clut, at = _corners(m, uv, corners)
            if page >> 7 & 3:
                return None                         # (not of 16 colours)
            b = boxes.setdefault(page & 31, [255, 255, 0, 0])
            for u, v in at:
                b[0], b[1], b[2], b[3] = min(b[0], u), min(b[1], v), max(b[2], u), max(b[3], v)
            if clut not in cluts:
                cluts.append(clut)
    if len(cluts) > 8 or not boxes:
        return None
    for side in (128, 256):
        place, x, y, row = {}, 0, 0, 0
        for page, (u0, v0, u1, v1) in sorted(boxes.items(), key=lambda b: -(b[1][3] - b[1][1])):
            u0 &= ~1
            w, h = u1 - u0 + 1, v1 - v0 + 1
            if x + w > side:
                x, y, row = 0, y + row, 0
            if x + w > side or y + h > side:
                break
            place[page] = (x - u0, y - v0, u0, v0, w, h)
            x, row = x + (w + 1 & ~1), max(row, h)
        else:
            break
    else:
        return None
    texels = bytearray(side * side // 2)
    for page, (du, dv, u0, v0, w, h) in place.items():
        px, py = (page & 15) * 128, (page >> 4) * 256
        for v in range(h):
            src = 2048 * (py + v0 + v) + px + u0 // 2
            dst = side // 2 * (v0 + v + dv) + (u0 + du) // 2
            texels[dst:dst + (w + 1) // 2] = vram[src:src + (w + 1) // 2]
    pals = b''.join(bytes(vram[2048 * (c >> 6) + 2 * 16 * (c & 63):][:32]) for c in cluts)
    out = []
    for m in models:
        m = bytearray(m)
        for _, corners, uv in _lists(m, flies):
            page, clut, _ = _corners(m, uv, corners)
            du, dv = place[page & 31][:2]
            a, b, c = struct.unpack_from('<3I', m, uv)

            def moved(half):
                return (half & 255) + du & 255 | ((half >> 8) + dv & 255) << 8
            struct.pack_into('<3I', m, uv, moved(a & 0xFFFF) | cluts.index(clut) << 16, moved(b & 0xFFFF),
                             moved(c & 0xFFFF) | (moved(c >> 16) << 16 if corners == 4 else c & 0xFFFF0000))
        out.append(bytes(m))
    return out, 1 if side == 128 else 4, bytes(texels), pals


def _radius(model, flies):
    w = struct.unpack_from('<4I', model, 0)
    at = w[3] if flies else w[1]
    n, = struct.unpack_from('<I', model, at)
    most = 0
    for k in range(n):
        g = at + 4 + 20 * (k // 3)
        x, y = struct.unpack_from('<2h', model, g + 4 * (k % 3))
        z, = struct.unpack_from('<h', model, g + 12 + 2 * (k % 3))
        most = max(most, abs(x), abs(y), abs(z))
    return most


def build(bph, bpb, exe, path, log=None):
    """Writes UNITS.BIN; returns (units, bytes)."""
    found = {}
    for m, leaves in _missions(bph, bpb, exe):
        seen = {}
        for kind, kind_of, number, d, blobs in _units(leaves['/7']):
            key = (kind, kind_of)
            # an enemy with weapons (of an aircraft: missiles, and a gun) says most about its type
            arms = bool(blobs[2]) * 2 if kind else bool(blobs[3]) * 2 + bool(blobs[4])
            seen.setdefault((key, number), []).append(((d[0] == 1) * 4 + arms, d, blobs))
        for (key, number), all_ in seen.items():
            score = max(s for s, _, _ in all_)
            d, blobs = next((d, b) for s, d, b in all_ if s == score)
            if key not in found or found[key][0] < score:
                found[key] = (score, m, number, d, blobs, leaves)
    records, data = [], bytearray()
    for (kind, kind_of), (_, m, number, d, blobs, leaves) in sorted(found.items()):
        flies = kind != 1
        models = _model(leaves, flies, number)
        if not models:
            continue
        vram = tileset._vram(leaves)
        try:
            packed = _pack(models, flies, vram)
        except struct.error:
            packed = None
        if not packed:
            if log:
                log('  type %d of mission %d: its texture is not of the usual kind' % (kind_of, m))
            continue
        models, squares, texels, pals = packed
        details, blob = [], b''
        for model in models:
            details.append(len(blob))
            blob += model.ljust(-(-len(model) // 4) * 4, b'\0')
        model_at = len(data)
        data += blob
        texture_at = len(data)
        data += texels
        palettes_at = len(data)
        data += pals
        rec = struct.pack('<4B4I', kind, kind_of, squares, len(pals) // 32, model_at, len(blob), texture_at, palettes_at)
        rec += struct.pack('<H2B4I', _radius(models[0], flies), len(models), 0, *(details + [details[-1]] * 4)[:4])
        rec += d.ljust(44, b'\0') + blobs[0].ljust(16, b'\0') + blobs[1].ljust(48, b'\0')
        rec += blobs[2].ljust(24, b'\0') + (blobs[3].ljust(12, b'\0') + blobs[4].ljust(8, b'\0') if kind == 0 else blobs[4].ljust(20, b'\0'))
        rec += blobs[5].ljust(32, b'\0') + bytes([bool(blobs[2]) | bool(blobs[3]) << 1 | bool(blobs[4]) << 2])
        records.append(rec.ljust(RECORD, b'\0'))
    base = 16 + RECORD * len(records)
    out = bytearray(struct.pack('<4s3I', b'AC3U', 1, len(records), base + len(data)))
    for r in records:
        r = bytearray(r)
        for k in (4, 12, 16):
            struct.pack_into('<I', r, k, struct.unpack_from('<I', r, k)[0] + base)
        out += r
    out += data
    with open(path, 'wb') as f:
        f.write(out)
    return len(records), len(out)
