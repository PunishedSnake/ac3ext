"""Aircraft from the player's own Ace Combat 2 disc, for UNITS.BIN
(docs/AIRCRAFT_IMPORT.md).

Ace Combat 2 is Ace Combat 3's elder sister: its models are of the same size
(a unit of it is a quarter of one of Ace Combat 3's), have as many points and
polygons, and a polygon's record is the same but for one word. So nothing is
reduced or redrawn; what this does is find them, put the words in Ace Combat
3's order and the texture into a page of its own.

It never ships anything: the player's disc is read on his own computer, as the
Ace Combat 3 discs are, and what comes out stays there.

ACE2.DAT: u32 1, u32 files, then for each u32 length in words (bit 29: a
program), u32 first sector. File 30 + n is the aircraft n of the hangar:
    u32 offset of its texture (a TIM: four palettes, 256 x 256 texels of 4
    bits); at 156 three u16, its far, middle and near model as others see it
Files 78 to 179 are the missions, three to a mission: u32 length, u32 parts,
offsets; part 1 has its units: u32 count, offsets, far, middle and near model of
each; the TIMs further on are loaded to where their heads say.

model: u8 triangles, u8 quads, u8 kind, u8 0x59; u8 points, u8 polygons (the
low eight bits), u16 offset of the polygons; points of 8 bytes, s16 x, y (down), z,
0. Polygons: the points' numbers in a word; colour and GPU command, one for all
(kind 0x20) or one each (0x30); u, v and palette, u, v and page, u, v each in a
word, of a quad one more. Triangles first.
"""
import os
import re
import struct

from . import disc, unitset

SERIALS = {'SLUS_004.04': 'USA'}
HANGAR, LAST = 30, 53
FIRST_TYPE = 128                                # (Ace Combat 3's own end at 85)
FIGHTERS, ATTACKERS, LARGE = 1, 2, 3            # own_mission.h, UnitGroup, + 1

# name, group, the type of Ace Combat 3's it flies and fights as
_HANGAR = [
    ('A-4 SKYHAWK', ATTACKERS, 2), ('F-4E PHANTOM II', FIGHTERS, 4), ('KFIR C7', FIGHTERS, 2), ('A-6E INTRUDER', ATTACKERS, 7),
    ('F-16C FIGHTING FALCON', FIGHTERS, 2), ('X-29A', FIGHTERS, 2), ('A-10A THUNDERBOLT II', ATTACKERS, 7), ('MIG-29A FULCRUM', FIGHTERS, 11),
    ('F-14D TOMCAT', FIGHTERS, 4), ('F-117A NIGHTHAWK', ATTACKERS, 5), ('RAFALE M', FIGHTERS, 10), ('EF-2000 TYPHOON', FIGHTERS, 10),
    ('F/A-18E SUPER HORNET', FIGHTERS, 1), ('SU-35 SUPER FLANKER', FIGHTERS, 0), ('YF-23A', FIGHTERS, 6), ('F-22 RAPTOR', FIGHTERS, 6),
    ('MIG-21BIS FISHBED', FIGHTERS, 2), ('SF-35 DRAKEN', FIGHTERS, 2), ('SU-25 FROGFOOT', ATTACKERS, 7), ('TORNADO F.3', FIGHTERS, 10),
    ('MIG-31 FOXHOUND', FIGHTERS, 4), ('SF-39 GRIPEN', FIGHTERS, 2), ('F-15S/MTD', FIGHTERS, 4), ('XFA-27', FIGHTERS, 8),
]
# mission file, unit in it, name, group, like
_MISSIONS = [
    (117, 5, 'F-14 Z.O.E.', FIGHTERS, 4), (165, 2, 'F/A-18 Z.O.E.', FIGHTERS, 1), (165, 3, 'YF-22 Z.O.E.', FIGHTERS, 6),
    (165, 4, 'F-15S Z.O.E.', FIGHTERS, 4), (165, 5, 'ADF-01 FALKEN', FIGHTERS, 17),
    (99, 1, 'MIRAGE 2000', FIGHTERS, 2), (102, 1, 'SF-37 VIGGEN', FIGHTERS, 2), (105, 2, 'X-29A SPLINTER', FIGHTERS, 2), (117, 2, 'AV-8B HARRIER II', ATTACKERS, 7),
    (126, 1, 'YAK-141 FREESTYLE', FIGHTERS, 11), (114, 3, 'F-2A', FIGHTERS, 3), (132, 0, 'A-7E CORSAIR II', ATTACKERS, 7), (132, 3, 'F-15E STRIKE EAGLE', FIGHTERS, 4),
    (105, 0, 'SR-71A BLACKBIRD', FIGHTERS, 9), (105, 1, 'XB-70 VALKYRIE', LARGE, 9),
    (78, 2, 'B-1B LANCER', LARGE, 34), (78, 3, 'B-52H STRATOFORTRESS', LARGE, 34), (138, 7, 'B-2A SPIRIT', LARGE, 34),
    (81, 2, 'C-17A GLOBEMASTER III', LARGE, 33), (87, 3, 'C-5B GALAXY', LARGE, 33), (81, 3, 'E-767', LARGE, 31),
]


def names():
    return [n for n, _, _ in _HANGAR] + [m[2] for m in _MISSIONS]


class Archive:
    def __init__(self, path):
        d = disc.Disc(path)
        self.serial = d.boot_exe()
        if self.serial not in SERIALS or 'ACE2.DAT' not in d.files:
            raise ValueError('not the American Ace Combat 2 (SLUS-00404)' + (': it says %s' % self.serial if self.serial else ''))
        self.disc, (self.at, _) = d, d.extent('ACE2.DAT')
        head = b''.join(d.user(self.at + i) for i in range(2))
        n, = struct.unpack_from('<I', head, 4)
        self.files = [struct.unpack_from('<2I', head, 8 + 8 * i) for i in range(n)]

    def file(self, i):
        words, first = self.files[i]
        size = 4 * (words & 0xFFFFFF)
        return b''.join(self.disc.user(self.at + first + k) for k in range(-(-size // 2048)))[:size]


def _tims(data):
    for m in re.finditer(rb'\x10\0\0\0[\x08\x09\x00\x01\x02]\0\0\0', data):
        at = m.start()
        if at % 4:
            continue
        p, blocks = at + 8, []
        for _ in range(2 if data[at + 4] & 8 else 1):
            if p + 12 > len(data):
                break
            n, x, y, w, h = struct.unpack_from('<I4H', data, p)
            if not w or not h or x + w > 1024 or y + h > 512 or n != 12 + 2 * w * h or p + n > len(data):
                break
            blocks.append((x, y, w, h, p + 12))
            p += n
        else:
            yield blocks


def _vram(data):
    """the console's video memory, 2048 bytes a row, with the file's pictures in it"""
    v = bytearray(2048 * 512)
    for blocks in _tims(data):
        for x, y, w, h, at in blocks:
            for r in range(h):
                v[2048 * (y + r) + 2 * x:2048 * (y + r) + 2 * (x + w)] = data[at + 2 * w * r:at + 2 * w * (r + 1)]
    return v


def _stream(points, scale):
    """points as Ace Combat 3 has them: three to a group of 20 bytes"""
    out, p = struct.pack('<I', len(points)), [tuple(round(c * scale) for c in q) for q in points]
    p += [(0, 0, 0)] * (-len(p) % 3)
    for i in range(0, len(p), 3):
        a, b, c = p[i:i + 3]
        out += struct.pack('<10h', a[0], a[1], b[0], b[1], c[0], c[1], a[2], b[2], c[2], 0)
    return out


DAYLIGHT = 100                                  # what the corners' colours are on average in its missions by day


def _by_day(lists):
    """Its models have their mission's light in their corners: orange at dusk, next to nothing
    at night. The same aircraft in anybody's sky: each colour to the average of the others."""
    colours = [struct.unpack_from('<%dI' % n, q, 8) for n, some in zip((3, 4), lists) for q in some]
    many = sum(len(c) for c in colours)
    mean = [sum(v >> s & 255 for c in colours for v in c) / many for s in (0, 8, 16)]
    if all(.85 * DAYLIGHT < m < 1.2 * DAYLIGHT for m in mean):
        return lists
    out = []
    for n, some in zip((3, 4), lists):
        out.append([])
        for q in some:
            new = [v & 0xFF000000 | sum(min(255, round((v >> s & 255) * DAYLIGHT / max(1, m))) << s for s, m in zip((0, 8, 16), mean))
                   for v in struct.unpack_from('<%dI' % n, q, 8)]
            out[-1].append(q[:8] + struct.pack('<%dI' % n, *new) + q[8 + 4 * n:])
    return out


def model(data, at):
    """one of its models as one of Ace Combat 3's flying units"""
    tris, quads, kind, magic, npoints, _, polys = struct.unpack_from('<6BH', data, at)
    if magic != 0x59 or kind not in (0x20, 0x30) or not 8 <= npoints <= 165 or polys != 8 + 8 * npoints:
        raise ValueError('no model at %X' % at)
    points = [struct.unpack_from('<3h', data, at + 8 + 8 * i) for i in range(npoints)]
    p, lists = at + polys, [[], []]
    for i in range(tris + quads):
        n = 3 if i < tris else 4
        which, = struct.unpack_from('<I', data, p)
        p += 4
        first, = struct.unpack_from('<I', data, p)
        colours = struct.unpack_from('<%dI' % n, data, p) if kind == 0x30 else (first,) * n
        p += 4 * (n if kind == 0x30 else 1)
        uv = struct.unpack_from('<%dI' % n, data, p)
        p += 4 * n
        code = (0x34 if n == 3 else 0x3C) | first >> 24 & 2             # shaded, textured, and see-through where it was
        colours = [c & 0xFFFFFF | code << 24 for c in colours]
        words = [0, which & (0xFFFFFF if n == 3 else 0xFFFFFFFF), *colours, uv[0], uv[1], uv[2] & 0xFFFF | (uv[3] & 0xFFFF) << 16 if n == 4 else uv[2] & 0xFFFF]
        lists[n - 3].append(struct.pack('<%dI' % len(words), *words))
    lists = _by_day(lists)
    body, head = b'', []
    for scale in (.25, .5, 1):
        head.append(28 + len(body))
        body += _stream(points, scale)
    for part in lists:
        head.append(28 + len(body))
        body += struct.pack('<I', len(part)) + b''.join(part)
    radius = max(abs(c) for q in points for c in q)
    return struct.pack('<7I', radius << 16, *head[:3], 0, *head[3:]) + body


def aircraft(path, log=None):
    """[(name, group, like, (models near to far, squares, texels, palettes))]"""
    a, out, kept = Archive(path), [], {}

    def take(name, group, like, data, offsets, vram):
        try:
            models = [model(data, o) for o in reversed(offsets)]
            packed = unitset._pack(models, True, vram)
        except (ValueError, struct.error) as e:
            packed, models = None, str(e)
        if packed:
            out.append((name, group, like, packed))
        elif log:
            log('  %s: %s' % (name, models if isinstance(models, str) else 'its texture is not of the usual kind'))
    for n, (name, group, like) in enumerate(_HANGAR):
        data = a.file(HANGAR + n)
        take(name, group, like, data, struct.unpack_from('<3H', data, 156), _vram(data))
    for number, unit, name, group, like in _MISSIONS:
        if number not in kept:
            data = a.file(number)
            kept[number] = data, _vram(data)
        data, vram = kept[number]
        units, = struct.unpack_from('<I', data, 12)
        take(name, group, like, data, [units + o for o in struct.unpack_from('<3I', data, units + 4 + 12 * unit)], vram)
    return out


def add(units, path, log=None):
    """UNITS.BIN (bytes) with the aircraft of the disc at `path` behind its own; (bytes, how many)"""
    magic, version, count, _ = struct.unpack_from('<4s3I', units, 0)
    if magic != b'AC3U' or version != 1:
        raise ValueError('not a UNITS.BIN')
    size = unitset.RECORD
    records = [bytearray(units[16 + size * i:16 + size * (i + 1)]) for i in range(count)]
    records = [r for r in records if r[1] < FIRST_TYPE]                 # (added before: they are made anew)
    ends = [struct.unpack_from('<I', r, 16)[0] + 32 * r[3] for r in records]
    old = 16 + size * count
    data = bytearray(units[old:max(ends)])
    planes = aircraft(path, log)
    base = 16 + size * (len(records) + len(planes))
    for r in records:
        for k in (4, 12, 16):
            struct.pack_into('<I', r, k, struct.unpack_from('<I', r, k)[0] - old + base)
    like = {r[1]: r for r in records if r[0] == 0}
    for n, (name, group, kind, (models, squares, texels, palettes)) in enumerate(planes):
        details, blob = [], b''
        for m in models:
            details.append(len(blob))
            blob += m
        data += bytes(-len(data) % 64)
        r = bytearray(like[kind])                                       # how it flies, fights and thinks
        at = base + len(data)
        struct.pack_into('<4B4I', r, 0, 0, FIRST_TYPE + n, squares, len(palettes) // 32, at, len(blob), at + len(blob), at + len(blob) + len(texels))
        struct.pack_into('<H2B4I', r, 20, unitset._radius(models[0], True), len(models), 0, *(details + [details[-1]] * 4)[:4])
        struct.pack_into('<B30s', r, 225, group, name.encode()[:29])
        records.append(r)
        data += blob + texels + palettes
    out = struct.pack('<4s3I', b'AC3U', 1, len(records), base + len(data)) + b''.join(records) + data
    return out, len(planes)


def add_to_file(path, disc_path, log=print):
    with open(path, 'rb') as f:
        units = f.read()
    units, n = add(units, disc_path, log)
    with open(path + '.new', 'wb') as f:
        f.write(units)
    os.replace(path + '.new', path)
    log('Ace Combat 2: %d aircraft joined UNITS.BIN (%.1f MB)' % (n, len(units) / 1e6))
