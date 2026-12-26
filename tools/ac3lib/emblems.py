"""EMBLEMS.BIN: pictures of the player's own for the aces' wings, fins and noses

The game brings no emblems of other games: this makes them from pictures the
player has (docs/ACES.md, "Emblems"). A folder with PNG files, each named by the
ace and the place: "PIXY WING.png", "MOBIUS 1 FIN.png", "TRIGGER NOSE.png".

    header  "AC3E", u32 how many
    each    name (16 bytes, "PIXY WING"), 3 colours (u32 RRGGBB), 24 x 24 texels
            (a byte each: 0 nothing, 1 to 3 the colours)
"""
import os
import re
import struct

from .texpack import read_png

SIDE, COLOURS = 24, 3
PLACES = ('WING', 'FIN', 'NOSE')


def shrink(w, h, rgba):
    """SIDE x SIDE of (r, g, b) or None, the picture in the middle of a square"""
    whole = max(w, h)
    left, top = (whole - w) / 2, (whole - h) / 2
    out = []
    for y in range(SIDE):
        for x in range(SIDE):
            x0, x1 = x * whole / SIDE - left, (x + 1) * whole / SIDE - left
            y0, y1 = y * whole / SIDE - top, (y + 1) * whole / SIDE - top
            xs, ys = range(int(x0 // 1), max(int(x0 // 1) + 1, int(-(-x1 // 1)))), range(int(y0 // 1), max(int(y0 // 1) + 1, int(-(-y1 // 1))))
            total, many = [0, 0, 0, 0], 0
            for j in ys:
                for i in xs:
                    many += 1
                    if 0 <= i < w and 0 <= j < h:
                        r, g, b, a = rgba[4 * (w * j + i):4 * (w * j + i) + 4]
                        for k, v in enumerate((r * a, g * a, b * a, a)):
                            total[k] += v
            out.append(tuple(v // total[3] for v in total[:3]) if total[3] * 2 >= 255 * many else None)
    return out


def three(texels):
    """the three colours that say most of it, and each texel's (0: nothing)"""
    there = [t for t in texels if t]
    far = lambda a, b: sum((p - q) ** 2 for p, q in zip(a, b))  # noqa: E731
    means = [max(there, key=there.count)] if there else [(0, 0, 0)]
    while len(means) < COLOURS:                 # the one that is least like those there are
        means.append(max(there or means, key=lambda t: min(far(t, m) for m in means)))
    for _ in range(8):
        groups = [[] for _ in means]
        for t in there:
            groups[min(range(COLOURS), key=lambda k: far(t, means[k]))].append(t)
        means = [tuple(sum(c) // len(g) for c in zip(*g)) if g else m for g, m in zip(groups, means)]
    return means, bytes(1 + min(range(COLOURS), key=lambda k: far(t, means[k])) if t else 0 for t in texels)


def build(folder, out, log=print):
    records = []
    for file in sorted(os.listdir(folder)):
        name = re.sub(r'[\s_]+', ' ', os.path.splitext(file)[0]).strip().upper()
        if not file.lower().endswith('.png') or name.split(' ')[-1] not in PLACES or not 6 <= len(name) <= 15:
            continue
        means, texels = three(shrink(*read_png(os.path.join(folder, file))))
        records.append(name.encode('ascii', 'replace').ljust(16, b'\0') +
                       struct.pack('<3I', *(r << 16 | g << 8 | b for r, g, b in means)) + texels)
    if not records:
        raise ValueError('no pictures in it with a name like "PIXY WING.png" (WING, FIN or NOSE)')
    with open(out, 'wb') as f:
        f.write(b'AC3E' + struct.pack('<I', len(records)) + b''.join(records))
    log(f'wrote EMBLEMS.BIN: {len(records)} pictures for the aces')
