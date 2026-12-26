"""LANG/<ID>.DLT: a translated disc as pieces of DISC1.BIN and pieces of its own.

The format is the one game/platform/ps2/disc.c reads: "AC3DLT2\\0", four words
(sectors of the disc, runs, literal sectors, places), then the runs (first
sector, how many, where from, by how many frames the sector headers move), the
literal sectors themselves, 2352 bytes each, and the places. A run comes from
DISC1.BIN, or, with the top bit set, from the literal sectors of this file. A
place (first sector, how many, the first one's in DISC1.BIN) says where in
DISC1.BIN something lies that is in this file only because it lies between two
changes: the remastered music is found by DISC1.BIN's sectors.

A translation changes little, but everywhere: English over Japanese left some
3,000 literal pieces, most of them one to four sectors, and in a translated
film every eighth sector, its sound, was still DISC1.BIN's. From a folder that
costs nothing. From a disc each change of file is a seek there and back, a tenth
of a second on a DVD, and a film cannot be read that way at all. So what lies
between two changed places goes along (dense): the packs are one piece, a
film is one piece, and only what no translation touched stays in DISC1.BIN. A
language grows from some 35 MB to some 150 to 210 MB.
"""

import hashlib
import mmap
import os
import struct

from .disc import SECTOR

MAGIC = b'AC3DLT2\0'
LITERAL = 0x80000000
HEAD = 24
RUN = struct.Struct('<3Ii')
PLACE = struct.Struct('<3I')
# Two changed places with at most this many sectors between them become one
# piece. With 5,000 the packs are one in all three translations there are
# (Project NEMO's have 4,898 unchanged sectors in their middle), and six or
# seven pieces are left; twice as much saves one more and costs 15 MB.
NEAR = 5000
# more pieces than this: made before they were joined
SCATTERED = 64
# A place shorter than this is not written down: a song has some thousand sectors.
SONG = 1024

# Sectors are matched from the subheader on: the sync is the same everywhere,
# and the header only holds the sector's own address (BCD minute, second,
# frame), which changes wherever a translation moved data; Mode 2 EDC/ECC do
# not cover it. A run keeps the difference between the two addresses (in
# frames), and the game rewrites the header with it, so the rebuilt disc is
# the translated one byte for byte.
BODY = 16


def _bcd(v):
    return (v >> 4) * 10 + (v & 15)


def _frames(mm, i):
    o = i * SECTOR + 12
    return (_bcd(mm[o]) * 60 + _bcd(mm[o + 1])) * 75 + _bcd(mm[o + 2])


def _move(sectors, dmsf):
    """The header rewrite the game does."""
    if dmsf:
        for j in range(len(sectors) // SECTOR):
            t = _frames(sectors, j) + dmsf
            o = j * SECTOR + 12
            sectors[o:o + 3] = bytes(((v // 10) << 4 | v % 10) for v in (t // 4500, t // 75 % 60, t % 75))
    return sectors


def match(base, lang, log=print):
    """The runs of lang (both mapped): [first sector, count, base sector or -1, frames]."""
    nb, nl = len(base) // SECTOR, len(lang) // SECTOR
    log(f'  indexing {nb} base sectors ...')
    index = {}
    for i in range(nb):
        index.setdefault(hashlib.blake2b(base[i * SECTOR + BODY:(i + 1) * SECTOR], digest_size=8).digest(), i)

    def same(b, i):
        return base[b * SECTOR + BODY:(b + 1) * SECTOR] == lang[i * SECTOR + BODY:(i + 1) * SECTOR]

    runs = []
    for i in range(nl):
        if runs and runs[-1][2] >= 0:                   # continue a base run where the next sector follows
            _, count, src, dmsf = runs[-1]
            if src + count < nb and same(src + count, i) and _frames(lang, i) - _frames(base, src + count) == dmsf:
                runs[-1][1] += 1
                continue
        b = index.get(hashlib.blake2b(lang[i * SECTOR + BODY:(i + 1) * SECTOR], digest_size=8).digest())
        if b is not None and same(b, i):
            runs.append([i, 1, b, _frames(lang, i) - _frames(base, b)])
        elif runs and runs[-1][2] < 0:
            runs[-1][1] += 1
        else:
            runs.append([i, 1, -1, 0])
    return runs


def dense(runs, near=NEAR):
    """The same with everything between two near changed places changed too, and
    the places those things have in DISC1.BIN: [first sector, count, base sector]."""
    changed = [k for k, r in enumerate(runs) if r[2] < 0]
    joined = set(changed)
    for a, b in zip(changed, changed[1:]):
        if runs[b][0] - (runs[a][0] + runs[a][1]) <= near:
            joined.update(range(a, b))
    out, places = [], []
    for k, (lba, count, src, dmsf) in enumerate(runs):
        if k not in joined:
            out.append([lba, count, src, dmsf])
            continue
        if src >= 0:                    # (what is changed inside of a place is not looked for there)
            if places and places[-1][2] - places[-1][0] == src - lba and len(out) and out[-1][2] < 0 <= places[-1][0] - out[-1][0]:
                places[-1][1] = lba + count - places[-1][0]
            else:
                places.append([lba, count, src])
        if out and out[-1][2] < 0:
            out[-1][1] += count
        else:
            out.append([lba, count, -1, 0])
    return out, [r for r in places if r[1] >= SONG]


def _put(out_path, sectors, runs, places, piece):
    """Writes the file; piece(lba, count) gives a literal run's sectors in parts."""
    literal, table = 0, []
    for lba, count, src, dmsf in runs:
        table.append((lba, count, src, dmsf) if src >= 0 else (lba, count, LITERAL | literal, 0))
        literal += count if src < 0 else 0
    with open(out_path + '.tmp', 'wb') as f:
        f.write(MAGIC + struct.pack('<4I', sectors, len(runs), literal, len(places)))
        for r in table:
            f.write(RUN.pack(*r))
        for lba, count, src, _ in runs:
            if src < 0:
                for part in piece(lba, count):
                    f.write(part)
        for r in places:
            f.write(PLACE.pack(*r))
    os.replace(out_path + '.tmp', out_path)
    return len(runs), literal


PART = 1024             # sectors at a time


def write(base_path, lang_path, out_path, log=print):
    """Returns (runs, literal sectors, sectors the translation changed)."""
    with open(base_path, 'rb') as fb, open(lang_path, 'rb') as fl, \
            mmap.mmap(fb.fileno(), 0, access=mmap.ACCESS_READ) as base, \
            mmap.mmap(fl.fileno(), 0, access=mmap.ACCESS_READ) as lang:
        runs = match(base, lang, log)
        changed = sum(r[1] for r in runs if r[2] < 0)

        def piece(lba, count):
            for k in range(0, count, PART):
                yield lang[(lba + k) * SECTOR:(lba + min(k + PART, count)) * SECTOR]
        return (*_put(out_path, len(lang) // SECTOR, *dense(runs), piece), changed)


class Delta:
    """A .DLT and its DISC1.BIN, read as the game reads them."""

    def __init__(self, base_path, delta_path):
        self.base, self.file = open(base_path, 'rb'), open(delta_path, 'rb')
        head = self.file.read(HEAD)
        if len(head) != HEAD or head[:8] != MAGIC:
            raise ValueError(f'{delta_path}: not a language of this port')
        self.sectors, count, self.literal, places = struct.unpack_from('<4I', head, 8)
        self.runs = [RUN.unpack(self.file.read(RUN.size)) for _ in range(count)]
        self.at = HEAD + RUN.size * count
        self.file.seek(self.at + self.literal * SECTOR)
        self.places = [PLACE.unpack(self.file.read(PLACE.size)) for _ in range(places)]

    def close(self):
        self.base.close()
        self.file.close()

    def run(self, r, first, count):
        """Sectors first to first + count of the run r."""
        _, _, src, dmsf = r
        f, o = (self.file, self.at + (src & ~LITERAL) * SECTOR) if src & LITERAL else (self.base, src * SECTOR)
        f.seek(o + first * SECTOR)
        return _move(bytearray(f.read(count * SECTOR)), dmsf)

    def pieces(self):
        return sum(1 for r in self.runs if r[2] & LITERAL)


def check(base_path, lang_path, delta_path):
    """Rebuilds the translated image from the delta and compares (as the game reads it)."""
    d = Delta(base_path, delta_path)
    try:
        with open(lang_path, 'rb') as l:
            at = 0
            for r in d.runs:
                if r[0] != at:
                    return False
                at += r[1]
                for k in range(0, r[1], PART):
                    if bytes(d.run(r, k, min(PART, r[1] - k))) != l.read(min(PART, r[1] - k) * SECTOR):
                        return False
            return at == d.sectors and not l.read(1)
    finally:
        d.close()


def repack(delta_path, log=None):
    """The sound among the literal sectors for the SPU2, as DISC1.BIN's (xa_spu)."""
    from .xa_spu import repack_image
    with open(delta_path, 'rb') as f:
        _, runs, literal, _ = struct.unpack_from('<4I', f.read(HEAD), 8)
    return repack_image(delta_path, log=log, at=HEAD + RUN.size * runs, total=literal)


def join(folder, log=print):
    """The languages of a game folder that was built before the pieces were
    joined. DISC1.BIN is the folder's, its sound repacked already."""
    base, lang = os.path.join(folder, 'DISC1.BIN'), os.path.join(folder, 'LANG')
    for name in sorted(os.listdir(lang)) if os.path.isdir(lang) else ():
        path = os.path.join(lang, name)
        if not name.upper().endswith('.DLT'):
            continue
        d = Delta(base, path)
        try:
            if d.pieces() <= SCATTERED:
                continue
            old = d.runs
            runs, places = dense([[r[0], r[1], -1 if r[2] & LITERAL else r[2], r[3]] for r in old])
            starts = {r[0]: k for k, r in enumerate(old)}

            def piece(lba, count):
                k, end = starts[lba], lba + count
                while k < len(old) and old[k][0] < end:
                    for first in range(0, old[k][1], PART):
                        yield d.run(old[k], first, min(PART, old[k][1] - first))
                    k += 1
            n, literal = _put(path + '.new', d.sectors, runs, places, piece)
        finally:
            d.close()
        repack(path + '.new')
        os.replace(path + '.new', path)
        log(f'  LANG/{name}: joined into {n} runs ({os.path.getsize(path) / 1e6:.0f} MB)')
