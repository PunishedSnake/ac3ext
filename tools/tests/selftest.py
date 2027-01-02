#!/usr/bin/env python3
"""Self-test of the builder's pure-Python parts, with synthetic data only
(no game files needed). CI runs it on Linux and Windows.

    python3 tools/tests/selftest.py

  - ac3lib/vcdiff.py: an xdelta3 patch (LZMA secondary compression, several
    windows) applies byte for byte, and is refused for a wrong source;
  - ac3lib/iso.py: a disc image of a small folder reads back, with the path
    table at sector 257 (the BIOS's DVD rule) and the boot ELF realigned;
  - music/match_remaster.py: the numpy XA decoder matches a plain per-sample
    decoder (skipped without numpy);
  - ac3resub.py: parses its options and reports its status;
  - resub_build.py: a translation patch's language, from its target file
    name or a Delta Patcher description;
  - ac3lib/ac2.py: a made-up Ace Combat 2 disc: its aircraft join UNITS.BIN.
"""
import hashlib
import os
import random
import re
import struct
import subprocess
import sys
import tempfile
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TOOLS = os.path.dirname(HERE)
REPO = os.path.dirname(TOOLS)
sys.path.insert(0, TOOLS)
sys.path.insert(0, HERE)

from ac3lib import iso, vcdiff  # noqa: E402
import synthetic  # noqa: E402

failed = []


def check(name, ok, detail=''):
    print(f'{"ok  " if ok else "FAIL"} {name}{": " + detail if detail and not ok else ""}', flush=True)
    if not ok:
        failed.append(name)


def test_vcdiff(tmp):
    patch = os.path.join(HERE, 'data', 'synthetic.xdelta')
    src = os.path.join(tmp, 'src.bin')
    with open(src, 'wb') as f:
        f.write(synthetic.source())
    out = os.path.join(tmp, 'out.bin')
    check('vcdiff: target name', vcdiff.target_name(patch) == 'vt_tgt.bin', vcdiff.target_name(patch))
    check('vcdiff: applies', vcdiff.apply(patch, src, out))
    with open(out, 'rb') as f:
        md5 = hashlib.md5(f.read()).hexdigest()
    check('vcdiff: output matches xdelta3', md5 == synthetic.TARGET_MD5, md5)
    bad = bytearray(synthetic.source())
    bad[500] ^= 0xFF
    with open(src, 'wb') as f:
        f.write(bad)
    os.remove(out)
    check('vcdiff: wrong source refused', vcdiff.apply(patch, src, out) is False and not os.path.exists(out))


def tiny_elf(path):
    """A MIPS ELF with an ABI-flags segment and one PT_LOAD at offset 0x80,
    laid out like this project's link."""
    code = bytes(random.Random(5).getrandbits(8) for _ in range(5000))
    ehdr = struct.pack('<4sBBBB8xHHIIIIIHHHHHH', b'\x7fELF', 1, 1, 1, 0, 2, 8, 1, 0x100000, 52, 0, 0,
                       52, 32, 2, 40, 0, 0)
    abiflags = struct.pack('<8I', 0x70000003, 0x200, 0, 0, 24, 24, 4, 8)
    load = struct.pack('<8I', 1, 0x80, 0x100000, 0x100000, len(code), len(code) + 4096, 7, 0x80)
    data = (ehdr + abiflags + load).ljust(0x80, b'\0') + code
    with open(path, 'wb') as f:
        f.write(data)
    return code


def test_iso(tmp):
    folder = os.path.join(tmp, 'GAME')
    os.makedirs(os.path.join(folder, 'LANG'))
    files = {'ACE3.BIN': b'A' * 70000, 'DISC1.BIN': bytes(range(256)) * 9000, 'LANG/LANGS.TXT': b'ENG|ENGLISH\n',
             'notes.md': b'left out', 'MEMCARD1.MCR': b'left out', 'read me first.txt': b'left out (not 8.3)'}
    for name, data in files.items():
        with open(os.path.join(folder, name), 'wb') as f:
            f.write(data)
    elf = os.path.join(tmp, 'game.elf')
    code = tiny_elf(elf)
    base = os.path.join(tmp, 'IMG')
    iso.write_disc_image(folder, base, elf, log=lambda m: None)
    got = iso.read_back(base + '.iso')
    want = {'ACE3.BIN', 'DISC1.BIN', 'LANG/LANGS.TXT', 'SYSTEM.CNF', iso.BOOT_ID}
    check('iso: files on the disc', set(got) == want, str(sorted(got)))
    with open(base + '.iso', 'rb') as f:
        img = f.read()
    for name in ('ACE3.BIN', 'DISC1.BIN', 'LANG/LANGS.TXT'):
        lba, size = got[name]
        check(f'iso: {name} contents', img[lba * 2048:lba * 2048 + size] == files[name])
    lba, size = got['SYSTEM.CNF']
    cnf = img[lba * 2048:lba * 2048 + size]
    check('iso: SYSTEM.CNF boots the ELF', f'cdrom0:\\{iso.BOOT_ID};1'.encode() in cnf, cnf.decode('latin-1'))
    pvd = img[16 * 2048:17 * 2048]
    check('iso: L path table at sector 257', struct.unpack_from('<I', pvd, 140)[0] == 257)
    lba, size = got[iso.BOOT_ID]
    belf = img[lba * 2048:lba * 2048 + size]
    phoff, phnum = struct.unpack_from('<I', belf, 28)[0], struct.unpack_from('<H', belf, 44)[0]
    ph = struct.unpack_from('<8I', belf, phoff)
    check('iso: boot ELF has one 64 KB-aligned PT_LOAD',
          phnum == 1 and ph[0] == 1 and ph[1] % 0x10000 == 0 and belf[ph[1]:ph[1] + len(code)] == code)
    check('iso: no cue sheet (PCSX2 cannot open a DVD image through one)', not os.path.exists(base + '.cue'))


def xa_reference(sectors):
    """xa_dump.c, sample by sample (stereo 4-bit)."""
    k0, k1 = (0, 60, 115, 98), (0, 0, -52, -55)
    hist = [[0, 0], [0, 0]]
    out = []
    for s in sectors:
        pcm = [[], []]
        for g in range(18):
            params, data = s[24 + g * 128:], s[24 + g * 128 + 16:]
            for u in range(8):
                p = params[4 + u]
                shift, filt, ch = p & 15, p >> 4 & 3, u & 1
                h = hist[ch]
                for k in range(28):
                    byte = data[k * 4 + (u >> 1)]
                    nib = (byte >> 4 & 15) if u & 1 else (byte & 15)
                    sample = ((nib << 12) ^ 0x8000) - 0x8000
                    v = max(-32768, min(32767, (sample >> shift) + ((k0[filt] * h[0] + k1[filt] * h[1] + 32) >> 6)))
                    h[1], h[0] = h[0], v
                    pcm[ch].append(v)
        out += list(zip(pcm[0], pcm[1]))
    return out


def test_xa(tmp):
    try:
        import numpy as np
    except ImportError:
        print('skip music: no numpy')
        return
    sys.path.insert(0, os.path.join(TOOLS, 'music'))
    import match_remaster as m
    r = random.Random(7)
    sectors = []
    for _ in range(6):
        s = bytearray(r.getrandbits(8) for _ in range(2352))
        s[16:20] = bytes([1, 0, 0x64, 0x01])       # file 1, channel 0, audio, stereo 37.8 kHz 4-bit
        for g in range(18):                        # music-like levels: no clipping, which the
            for u in range(8):                     # float decoder only approximates
                s[24 + g * 128 + 4 + u] = (r.randrange(4) << 4) | r.randrange(10, 13)
        sectors.append(bytes(s))
    img = os.path.join(tmp, 'xa.bin')
    with open(img, 'wb') as f:
        f.write(b''.join(sectors))
    got = m.xa_decode_numpy(img, 1, 0, 0, len(sectors) - 1, 1)
    ref = np.array(xa_reference(sectors), dtype=np.float64)
    corr = np.corrcoef(got.reshape(-1), ref.reshape(-1))[0, 1]
    check('music: numpy XA decoder', got.shape == ref.shape and corr > 0.999, f'shape {got.shape} corr {corr:.5f}')


def test_xa_spu(tmp):
    """The builder's XA -> SPU ADPCM repack keeps every sample."""
    sys.path.insert(0, TOOLS)
    from ac3lib import xa_spu as x
    r = random.Random(11)
    sync = b'\x00' + b'\xff' * 10 + b'\x00'
    secs = []
    for coding in (0x01, 0x05, 0x04, 0x01, 0x11):        # stereo 37.8k, stereo 18.9k, mono, again, 8-bit
        s = bytearray(r.getrandbits(8) for _ in range(2352))
        s[0:12], s[15] = sync, 2
        s[16:24] = bytes([1, 0, 0x64, coding]) * 2
        for g in range(18):
            for u in range(8):
                s[24 + g * 128 + 4 + u] = (r.randrange(4) << 4) | r.randrange(13)
        secs.append(bytes(s))
    data = bytearray(r.getrandbits(8) for _ in range(2352))   # a data sector: left alone
    data[0:12], data[15], data[18] = sync, 2, 0x08
    img = os.path.join(tmp, 'xa.bin')
    with open(img, 'wb') as f:
        f.write(b''.join(secs) + bytes(data))
    done, eight = x.repack_image(img, log=None)
    again = x.repack_image(img, log=None)
    with open(img, 'rb') as f:
        out = f.read()
    ok = done == 4 and eight == 1 and again == (0, 1) and out[-2352:] == bytes(data) and out[4 * 2352:5 * 2352] == secs[4]
    hx, hs = [[0, 0], [0, 0]], [[0, 0], [0, 0]]
    for i in range(4):
        o, n = secs[i], out[i * 2352:(i + 1) * 2352]
        st = (o[19] & 3) == 1
        if n[19] != o[19] | 0x80 or n[23] != o[23] | 0x80 or n[2348:2352] != bytes(4):
            ok = False
        if x.decode_xa(o[24:24 + 2304], st, hx) != x.decode_spu(n[24:24 + 2304], st, hs):
            ok = False
    check('xa: SPU ADPCM repack is lossless', ok, f'done {done} eight {eight} again {again}')


def test_delta(tmp):
    """A language in few large pieces (ac3lib/delta.py): the disc comes out the
    same, a built folder is joined, the sound is DISC1.BIN's kind."""
    from ac3lib import delta, xa_spu
    from ac3lib.disc import SECTOR
    import random
    rng = random.Random(5)

    def sector(i, body, sound=False):
        bcd = [(v // 10) << 4 | v % 10 for v in (i // 4500, i // 75 % 60, i % 75)]
        sub = bytes((1, 0, 0x64, 1) if sound else (0, 0, 8, 0)) * 2
        return bytearray(b'\0' + b'\xff' * 10 + b'\0' + bytes(bcd) + b'\2' + sub + body + bytes(4))

    n = 11000
    bodies = [rng.randbytes(2324) for _ in range(n)]
    sound = {i for i in range(300, 700) if i % 8 == 7} | {10500}
    base = [sector(i, b, i in sound) for i, b in enumerate(bodies)]
    # the translation: scattered changes, a film but for its sound, three sectors more in the middle
    new = [rng.randbytes(2324) if i in range(100, 900, 3) or (300 <= i < 700 and i not in sound) or i == 10000 else b for i, b in enumerate(bodies)]
    order = [(new[i], i in sound) for i in range(4000)] + [(rng.randbytes(2324), False)] * 3 + [(new[i], i in sound) for i in range(4000, n)]
    lang = [sector(i, b, s) for i, (b, s) in enumerate(order)]
    folder = os.path.join(tmp, 'delta')
    os.makedirs(os.path.join(folder, 'LANG'))
    a, b, c = os.path.join(folder, 'DISC1.BIN'), os.path.join(tmp, 'lang.bin'), os.path.join(folder, 'LANG', 'ENG_T.DLT')
    for path, sectors in ((a, base), (b, lang)):
        with open(path, 'wb') as f:
            f.writelines(sectors)
    quiet = lambda *_: None  # noqa: E731
    near, delta.NEAR = delta.NEAR, 0
    joined = delta.dense
    delta.dense = lambda runs, near=0: (runs, [])      # as folders were built before
    try:
        runs, _, changed = delta.write(a, b, c, quiet)
        whole = delta.check(a, b, c)
    finally:
        delta.NEAR, delta.dense = near, joined
    check('delta: a translation in small pieces is the same disc', whole and runs > 2 * delta.SCATTERED and changed > 450, f'{runs} runs, {changed}')
    with open(c, 'rb') as f:
        small = f.read()
    delta.write(a, b, c, quiet)
    d = delta.Delta(a, c)
    pieces = d.pieces()
    where = all(base[b][24:-4] == lang[a][24:-4] for a, _, b in d.places)
    d.close()
    check('delta: in large pieces too', delta.check(a, b, c) and pieces == 2 and where and d.places == [(101, 3899, 101)], f'{pieces} pieces, {d.places}')
    with open(c, 'r+b') as f:                           # (a wrong sector is noticed)
        f.seek(-1000, 2)
        f.write(b'?')
    check('delta: a wrong byte is found', not delta.check(a, b, c))
    delta.write(a, b, c, quiet)
    xa_spu.repack_image(a, log=None)
    sounds, _ = delta.repack(c)
    with open(c, 'rb') as f:
        built = f.read()
    with open(c, 'wb') as f:
        f.write(small)
    delta.join(folder, quiet)
    with open(c, 'rb') as f:
        after = f.read()
    check('delta: a folder built before is joined into what is built now', after == built and sounds == 50, f'{sounds} sound sectors')
    xa_spu.repack_image(b, log=None)
    check('delta: with the sound for the SPU2', delta.check(a, b, c))


def test_movie_pictures(tmp):
    """A frame of flat blocks, as version 2 (the DC itself) and 3 (its difference)."""
    from ac3lib import movie_pictures as mp
    want = [-40, 0, 100, 50, -100, 0]                       # Cr, Cb, Y1 to Y4 (a step is a quarter of a level)

    def packed(version, bits):
        bits += '0' * (-len(bits) % 16)
        return struct.pack('<4H', 0, 0x3800, 1, version) + b''.join(struct.pack('<H', int(bits[k:k + 16], 2)) for k in range(0, len(bits), 16))

    def difference(table, d):
        size = abs(d).bit_length()
        return mp._DC[table][size] + (format(d if d > 0 else d + (1 << size) - 1, f'0{size}b') if size else '')
    two = ''.join(format(v & 1023, '010b') + '10' for v in want)
    three, last = '', [0, 0, 0]
    for b, v in enumerate(want):
        three += difference(1 if b < 2 else 0, v // 4 - last[min(b, 2)]) + '10'
        last[min(b, 2)] = v // 4
    for version, bits, scale in ((2, two, 1), (3, three, 1)):
        rows = mp.frame(packed(version, bits), 16, 16)
        values = [v // 4 * 4 if version == 3 else v for v in want]
        ok = True
        for k, (x, y) in enumerate(((2, 2), (10, 2), (2, 10), (10, 10))):
            light, cr, cb = values[2 + k] / 4 + 128, values[0] / 4, values[1] / 4
            expect = (light + 1.402 * cr, light - 0.3437 * cb - 0.7143 * cr, light + 1.772 * cb)
            ok &= all(abs(a - b) < 0.6 for a, b in zip(rows[y][x], expect))
        check(f'movie frame: version {version}, the order of its blocks', ok)
    picture = mp.shrink([[(255, 0, 0)] * 320] * 176)
    check('movie picture: size and colour', picture == struct.pack('<H', 31) * (mp.WIDE * mp.HIGH))


def test_aircraft(tmp):
    """a made-up jet of boxes and plates -> within the game's budget, both sides alike, faces outwards"""
    try:
        import numpy as np
        import scipy                                # noqa: F401
        import skimage                              # noqa: F401
        from PIL import Image                       # noqa: F401
    except ImportError:
        print('skip aircraft: no numpy, scipy, scikit-image or Pillow')
        return
    import shutil
    if os.name == 'nt' or not shutil.which(os.environ.get('CC', 'cc')):
        print('skip aircraft: no C compiler')
        return
    sys.path.insert(0, os.path.join(TOOLS, 'aircraft'))
    import make
    text, n = [], 0

    def solid(name, corners):                       # eight corners: a box, however bent
        nonlocal n
        text.append('o ' + name)
        text.extend('v %g %g %g' % c for c in corners)
        for f in ((0, 1, 3, 2), (4, 6, 7, 5), (0, 4, 5, 1), (2, 3, 7, 6), (0, 2, 6, 4), (1, 5, 7, 3)):
            text.append('f ' + ' '.join(str(n + 1 + k) for k in f))
        n += 8

    def box(name, x0, x1, y0, y1, z0, z1, sweep=0.):
        solid(name, [(x + (sweep if z == (z1 if abs(z1) > abs(z0) else z0) else 0), y, z) for x in (x0, x1) for y in (y0, y1) for z in (z0, z1)])
    box('body', -8, 8, -.8, .8, -.7, .7)
    for side in (1, -1):
        box('wing', 0, 4, -.08, .08, .5 * side, 6 * side, 2.)
        box('fin', 5, 7.5, .5, 3, .55 * side, .7 * side)
    box('gear', -4, -3.8, -3, -.5, -.1, .1)
    path = os.path.join(tmp, 'jet.obj')
    with open(path, 'w') as f:
        f.write('\n'.join(text))
    said = []
    models, texels, palettes = make.make(path, log=said.append)
    ok = texels.shape == (128, 128) and texels.max() < 16 and palettes.shape == (3, 16, 3)
    for (a, b, uv, face), (tris, points) in zip(models, make.BUDGET):
        half = {tuple(p) for p in np.round(a, 6).tolist()}
        ok = ok and 8 < len(b) <= tris and len(a) <= points and uv.min() >= 0 and uv.max() < 128
        ok = ok and all((x, y, -z) in half or z == 0 for x, y, z in half)
        ok = ok and np.einsum('ij,ij->', a[b[:, 0]], np.cross(a[b[:, 1]], a[b[:, 2]])) > 0
    a = models[0][0]
    size = np.ptp(a, axis=0)
    ok = ok and abs(size[0] - 16) < .4 and abs(size[2] - 12) < .5 and a[:, 1].min() > -1.1     # (the gear is gone)
    model, radius = make.packed(*models[0])
    count, = struct.unpack_from('<I', model, struct.unpack_from('<I', model, 20)[0])
    units = struct.pack('<4sIII', b'AC3U', 1, 1, 16 + 256) + bytes([0, 4]) + bytes(254)
    done = make.into_units(units, 4, [make.packed(*m) for m in models], texels, palettes)
    at, long = struct.unpack_from('<2I', done, 20)
    ok = ok and count == len(models[0][1]) and struct.unpack_from('<I', done, 12)[0] == len(done) and done[at:at + len(model)] == model and long >= len(model)
    check('aircraft: a model down to the game\'s size', bool(ok), '; '.join(said) + ' size %s radius %d' % (size.round(2), radius))


def test_ac2(tmp):
    """a made-up Ace Combat 2 -> its aircraft behind the units there are, their texture in a square of its own"""
    from ac3lib import ac2, unitset

    def model(size, page):                          # a tetrahedron in one colour, with a quad in four
        pts = [(0, 0, size), (size, 0, 0), (-size, 0, 0), (0, -size, 0), (8, 8, 8), (16, 8, 8), (16, 16, 8), (8, 16, 8)]
        uv = [(4, 6, 0x7A80), (20, 6, page), (4, 40, 0x200), (20, 40, 0)]
        t = b''.join(struct.pack('<4BI', a, b, c, 0, 0x26646464) + b''.join(struct.pack('<2BH', *x) for x in uv[:3]) for a, b, c in ((0, 1, 2), (0, 1, 3), (1, 2, 3)))
        q = struct.pack('<4B4I', 4, 5, 7, 6, 0x3C505050, 0x787878, 0x5A5A5A, 0x6E6E6E) + b''.join(struct.pack('<2BH', *x) for x in uv)
        points = b''.join(struct.pack('<4h', *a, 0) for a in pts)
        return [struct.pack('<4B2BH', 3, 0, 0x20, 0x59, len(pts), 3, 8 + len(points)) + points + t,
                struct.pack('<4B2BH', 0, 1, 0x30, 0x59, len(pts), 1, 8 + len(points)) + points + q]

    def tim(page):                                  # one page of 4 bits, every texel its u + v
        x, y = (page & 15) * 64, (page >> 4) * 256
        texels = bytes((u + v & 15) | (u + 1 + v & 15) << 4 for v in range(256) for u in range(0, 256, 2))
        return struct.pack('<2I', 0x10, 8) + struct.pack('<I4H', 12 + 128, 0, 490, 64, 1) + bytes(range(128)) \
            + struct.pack('<I4H', 12 + len(texels), x, y, 64, 256) + texels
    page = 0x1B
    a, b = model(400, page)
    def lit(points, tris):                          # as the hangar has them, one normal for all
        p = b''.join(struct.pack('<4h', *x, 0) for x in points)
        f = b''.join(struct.pack('<4B4B', *t, 0, 0, 0, 0, 0) + b''.join(struct.pack('<2BH', *x) for x in uv) for t in tris)
        uv_at = 12 + len(p)
        return struct.pack('<6B3H', len(tris), 0, 0x40, 0x59, len(points), 1, len(tris), uv_at, uv_at + 8) + p + struct.pack('<4h', 0, -4096, 0, 0) + f
    uv = [(4, 6, 0x7A80), (20, 6, page), (4, 40, 0x200)]
    hangar = bytearray(164)
    offsets = [len(hangar), len(hangar), len(hangar) + len(a)]      # far, middle, near
    hangar += a + b
    hull = lit([(0, 0, 240), (60, 0, -100), (-60, 0, -100), (0, -50, -90)], [(0, 1, 3), (0, 3, 2)])
    tail, fin = lit([(0, 0, 0), (30, 0, -20), (0, 0, -20)], [(0, 1, 2)]), lit([(0, 0, 0), (0, -30, -20), (0, 0, -20)], [(0, 1, 2)])
    for k, part, hinge in ((21, hull, None), (24, tail, (-60, 0, 40)), (28, tail, (-10, 0, 80)), (26, fin, (0, 5, 70)), (23, tail, (0, 9, 30))):
        struct.pack_into('<H', hangar, 2 * k, len(hangar))
        if hinge:
            struct.pack_into('<3h', hangar, 2 * (36 + 3 * (k - 23)), *hinge)
        hangar += part
    struct.pack_into('<5h', hangar, 16, 9, 2, -100, 6, 6)          # two engines
    struct.pack_into('<I', hangar, 0, len(hangar))
    struct.pack_into('<3H', hangar, 156, *offsets)
    hangar += tim(page)
    many = 8                                        # units in each of the missions
    units = struct.pack('<I', many) + b''.join(struct.pack('<3I', *(4 + 12 * many + k for k in (0, 0, len(a)))) for _ in range(many)) + a + b
    mission = struct.pack('<5I', 0, 2, 0, 20, 20 + len(units)) + units
    mission = mission[:8] + struct.pack('<I', 20) + struct.pack('<I', 20) + mission[16:] + tim(page)
    files = [bytes(hangar) if ac2.HANGAR <= i <= ac2.LAST else mission for i in range(180)]
    head, body = b'', b''
    for f in files:
        f += bytes(-len(f) % 4)
        head += struct.pack('<2I', len(f) // 4, 1 + len(body) // 2048)
        body += f + bytes(-len(f) % 2048)
    dat = (struct.pack('<2I', 1, len(files)) + head).ljust(2048, b'\0') + body

    def image(path, serial, dat):
        cnf = b'BOOT = cdrom:\\' + serial + b';1\r\n'
        rows = b''
        for name, lba, size in ((b'\0', 18, 2048), (b'\1', 18, 2048), (b'ACE2.DAT;1', 20, len(dat)), (b'SYSTEM.CNF;1', 19, len(cnf))):
            row = bytes([33 + len(name) + (len(name) + 1) % 2, 0]) + struct.pack('<I', lba) + struct.pack('>I', lba) + struct.pack('<I', size) + struct.pack('>I', size)
            rows += (row + bytes(7) + bytes([2 if len(name) == 1 else 0]) + bytes(6) + bytes([len(name)]) + name).ljust(row[0], b'\0')
        root = bytearray(34)
        struct.pack_into('<I', root, 2, 18)
        struct.pack_into('<I', root, 10, 2048)
        pvd = (b'\1CD001'.ljust(156, b'\0') + root).ljust(2048, b'\0')
        plain = bytes(16 * 2048) + pvd + bytes(2048) + rows.ljust(2048, b'\0') + cnf.ljust(2048, b'\0') + dat
        with open(path, 'wb') as f:
            for i in range(0, len(plain), 2048):
                f.write(bytes(24) + plain[i:i + 2048].ljust(2048, b'\0') + bytes(280))
    disc, other = os.path.join(tmp, 'two.bin'), os.path.join(tmp, 'other.bin')
    image(disc, b'SLUS_004.04', dat)
    image(other, b'SLUS_009.72', dat)
    own = b''                                       # the units there are: aircraft 0 to 39, one ship
    n = 41
    for k in range(n):
        at = 16 + unitset.RECORD * n + 1024 * k
        r = bytearray(unitset.RECORD)
        struct.pack_into('<4B4I', r, 0, 2 if k == 40 else 0, k, 1, 2, at, 64, at + 64, at + 960)
        r[40:84] = bytes([k]) * 44
        own += r
    own = struct.pack('<4s3I', b'AC3U', 1, n, len(own) + 16 + 1024 * n) + own + b''.join(bytes([k]) * 1024 for k in range(n))
    said = []
    got, many = ac2.add(own, disc, said.append)
    size, records = unitset.RECORD, struct.unpack_from('<I', got, 8)[0]
    ok = many == len(ac2.names()) == records - n and not said and struct.unpack_from('<I', got, 12)[0] == len(got)
    for k in range(n):                              # its own units: where they are now, what they were
        r = got[16 + size * k:][:size]
        model_at, length, texels_at, palettes_at = struct.unpack_from('<4I', r, 4)
        ok = ok and r[1] == k and got[model_at:model_at + length] == bytes([k]) * 64 and got[texels_at] == got[palettes_at + 63] == k
    for k, name in enumerate(ac2.names()):
        r = got[16 + size * (n + k):][:size]
        model_at, length, texels_at, palettes_at = struct.unpack_from('<4I', r, 4)
        details = struct.unpack_from('<4I', r, 24)
        ok = ok and r[:4] == bytes([0, ac2.FIRST_TYPE + k, 1, 1]) and r[23] == 0 and r[225] in (1, 2, 3) and r[226:].split(b'\0')[0].decode() == name
        ok = ok and r[40:84] == bytes([r[40]]) * 44 and r[40] < 40 and got[palettes_at:palettes_at + 32] == bytes(range(32))
        near, far = got[model_at:model_at + length], got[model_at + details[2]:model_at + length]
        w = struct.unpack_from('<7I', near)
        quad = struct.unpack_from('<9I', near, w[6] + 4)
        ok = ok and w[0] == 400 << 16 and struct.unpack_from('<2I', near, w[5])[0] == 0 and struct.unpack_from('<I', near, w[6])[0] == 1
        ok = ok and struct.unpack_from('<I2h', near, w[1]) == (8, 0, 0) and struct.unpack_from('<h', near, w[3] + 4 + 12)[0] == 400
        ok = ok and quad[1] == 0x06070504 and quad[2:6] == (0x3C505050, 0x3C787878, 0x3C5A5A5A, 0x3C6E6E6E) and quad[6] >> 16 == 0 and quad[7] >> 16 == 0
        u, v = quad[6] & 255, quad[6] >> 8 & 255
        ok = ok and got[texels_at + 64 * v + u // 2] == (4 + 6 & 15) | (5 + 6 & 15) << 4       # the texel it had
        w = struct.unpack_from('<7I', far)
        ok = ok and struct.unpack_from('<I', far, w[5])[0] == 3 and struct.unpack_from('<3I', far, w[5] + 12) == (0x36646464,) * 3
    check('ac2: its aircraft join the units', ok, '; '.join(said))
    check('ac2: joined again, the same', ac2.add(got, disc)[0] == got)
    # a face at dusk: each colour to the average by day
    dusk = ac2._by_day([[struct.pack('<8I', 0, 0, *(0x34C86432,) * 3, 1, 2, 3)], []])[0][0]
    check('ac2: dusk is taken out of the colours', struct.unpack_from('<3I', dusk, 8) == (0x34646464,) * 3 and struct.unpack_from('<3I', dusk, 20) == (1, 2, 3))

    # the same aircraft to fly: the game's program has the tables of its own ones
    from ac3lib import planes
    exe = bytearray(0x800 + 0x95000)
    struct.pack_into('<I', exe, 0x18, 0x80020000)
    for k in range(38):
        exe[0x800 + 0x34F8 + k] = k if k < 31 else 4
    for k in range(24):
        struct.pack_into('<I', exe, 0x800 + 0x93AC8 + 4 * k, 0x800B2000 + 140 * k)
        exe[0x800 + 0x92000 + 140 * k:0x800 + 0x92000 + 140 * (k + 1)] = bytes([k + 1]) * 140
    said, out = [], os.path.join(tmp, 'PLANES.BIN')
    many = planes.build(disc, bytes(exe), out, log=said.append)
    with open(out, 'rb') as f:
        got = f.read()
    ok = many == 27 and struct.unpack_from('<I', got, 12)[0] == len(got) and len(said) == 12        # (11 want a tail or canards, which are not there)
    for k in range(many):
        r = got[16 + planes.RECORD * k:][:planes.RECORD]
        blobs = struct.unpack_from('<8I', r, 444)
        m = got[blobs[6]:blobs[6] + blobs[7]]
        o = struct.unpack_from('<I12I', m, 0)
        ok = ok and o[0] == 12 and r[72] in range(1, 37) and all(1 <= c <= 15 for c in r[97:102])

        def ends(part):                             # its fine points
            at = o[1 + part] + struct.unpack_from('<I', m, o[1 + part] + 12)[0]
            n, = struct.unpack_from('<I', m, at)
            g = [struct.unpack_from('<9h', m, at + 4 + 20 * (i // 3)) for i in range(n)]
            return [(g[i][2 * (i % 3)], g[i][2 * (i % 3) + 1], g[i][6 + i % 3]) for i in range(n)]
        if len(ends(1)) == 8:                       # (one of the three of the missions that have nothing to move)
            continue
        still, right, left, up, down = (ends(p) for p in range(2, 7))
        ok = ok and len(ends(1)) == 4 and still[1][0] == 90 and still[4] == (40, 0, -100)
        ok = ok and right[1][1] < 0 < left[1][1] and up[1][1] == 0 and up[4][1] < 0 < down[4][1]     # the aileron rolls, the tail pulls
        ok = ok and ends(8)[1][1] < ends(7)[1][1] and ends(10)[1][0] > 0 > ends(11)[1][0]             # the brake opens, the rudder turns
        bullet, missile = struct.unpack_from('<2h', r, 256)
        ok = ok and (bullet, missile) in ((3, 29), (2, 24), (2, 19), (1, 17), (1, 16)) and struct.unpack_from('<h', r, 260 + 12)[0] & 255 in (0, 2)
        for at, length in zip(blobs[::2], blobs[1::2]):
            ok = ok and at + length <= len(got)
    check('planes: aircraft to fly, with rudders that move', ok, '; '.join(said[:3]))
    falken = planes._performance(planes._BOOK['ADF-01'], bytes(140), 2600)[1]
    check('planes: ratings stay on the chart, in order', planes._performance(planes._BOOK['A-10'], bytes(140), 1200)[1] == (1, 6, 15, 6, 10) and falken[1] > 12 < falken[4] + 1, str(falken))

    try:
        ac2.add(own, other)
        refused = ''
    except ValueError as e:
        refused = str(e)
    check('ac2: another disc is refused', 'SLUS_009.72' in refused, refused)


def test_music_beside_film(tmp):
    """The soundtrack step reads a disc that has the AppenDisc's film in it, whose
    sound is repacked already, and refuses one whose own songs are."""
    try:
        import numpy  # noqa: F401
    except ImportError:
        return check('soundtrack: needs numpy, not tried', True)
    code = ("import sys; sys.path.insert(0, sys.argv[1]); import match_remaster as m; "
            "print(len(m.music_segments(sys.argv[2])))")

    def disc(name, plain, repacked):
        path = os.path.join(tmp, name)
        with open(path, 'wb') as f:
            for coding, n in ((1, plain), (0x81, repacked)):
                for _ in range(n):
                    f.write(b'\0' * 16 + bytes([1, 4, 0x64, coding]) * 2 + b'\0' * (2352 - 24))
        return path
    for name, plain, repacked, works in (('songs.bin', 4000, 40, True), ('done.bin', 0, 4000, False)):
        r = subprocess.run([sys.executable, '-c', code, os.path.join(REPO, 'tools', 'music'), disc(name, plain, repacked)],
                           capture_output=True, text=True)
        check('soundtrack: a disc with the film' if works else 'soundtrack: a disc already repacked is refused',
              (r.returncode == 0) == works and ('Traceback' not in r.stderr), r.stdout + r.stderr)


def test_launcher(tmp):
    env = dict(os.environ, AC3RESUB_HOME=os.path.join(tmp, 'home'))
    r = subprocess.run([sys.executable, os.path.join(REPO, 'ac3resub.py'), 'status'], capture_output=True, text=True,
                       env=env)
    check('launcher: status', r.returncode == 0 and 'folder:' in r.stdout, r.stdout + r.stderr)
    r = subprocess.run([sys.executable, os.path.join(REPO, 'ac3resub.py'), '--bogus'], capture_output=True, text=True,
                       env=env)
    check('launcher: rejects unknown options', r.returncode != 0)
    r = subprocess.run([sys.executable, os.path.join(REPO, 'tools', 'resub_build.py'), 'a', 'b', '-o', tmp,
                        '--name', 'missing-separator'], capture_output=True, text=True, env=env)
    check('builder: invalid patch names are usage errors', r.returncode == 2 and 'KEY=NAME' in r.stderr and 'Traceback' not in r.stderr)
    # the complete package: the game beside the launcher is used, nothing is looked for
    pack = os.path.join(tmp, 'package')
    os.makedirs(pack, exist_ok=True)
    elf = os.path.join(pack, 'some.elf')
    with open(elf, 'wb') as f:
        f.write(b'\x7fELF\x01\x01\x01' + bytes(9) + b'\x02\0\x08\0' + bytes(32))
    subprocess.run([sys.executable, os.path.join(REPO, 'tools', 'package_release.py'), elf, pack], check=True, capture_output=True)
    with zipfile.ZipFile(os.path.join(pack, 'ac3resub-complete.zip')) as z:
        z.extractall(pack)
    r = subprocess.run([sys.executable, os.path.join(pack, 'ac3resub', 'ac3resub.py'), '--offline', 'fetch'], capture_output=True, text=True,
                       env={**os.environ, 'AC3RESUB_HOME': os.path.join(tmp, 'home2')})
    check('launcher: the complete package brings its game', r.returncode == 0 and 'beside this file' in r.stdout, r.stdout + r.stderr)
    # the tools alone, no network and no compiler: the window needs no game, a
    # given one is used, and one that is put beside the launcher is found
    alone = os.path.join(tmp, 'alone')
    with zipfile.ZipFile(os.path.join(pack, 'ac3resub-tools.zip')) as z:
        z.extractall(alone)
    code = """if 1:
        import os, sys
        sys.path.insert(0, sys.argv[1])
        import ac3resub as a
        def no(*x, **k): raise AssertionError('the network')
        a.http = a.build_elf = no
        def ask(*words):
            tools, elf, what = a.get_what_there_is(a.parse(list(words)), a.State())
            assert os.path.isfile(os.path.join(tools, 'resub_gui.py'))
            return elf and os.path.basename(elf)
        import tempfile, hashlib
        with tempfile.TemporaryDirectory() as d:
            assets = (a.ELF_ASSET, a.TOOLS_ASSET)
            lines = []
            for name in assets:
                data = name.encode()
                with open(os.path.join(d, name), 'wb') as f:
                    f.write(data)
                lines.append(hashlib.sha256(data).hexdigest() + '  ' + name)
            def manifest(rows):
                with open(os.path.join(d, a.SUMS_ASSET), 'w') as f:
                    print(*rows, sep=chr(10), file=f)
            def rejected():
                try: a.verify_release(d)
                except a.Stop: return
                raise AssertionError('unverified release')
            rejected()
            for rows in (lines[:1], lines + lines, ['invalid']):
                manifest(rows)
                rejected()
            manifest(lines)
            a.verify_release(d)
            with open(os.path.join(d, assets[0]), 'ab') as f:
                f.write(b'x')
            rejected()
        given = sys.argv[2]
        assert ask() is None
        assert ask('--elf', given) == ask('build', '1', '2', '--elf', given) == ask('image', 'x', '--elf=' + given) == 'some.elf'
        assert ask('--offline', 'build', '1', '2') is None
        for words in (('--offline', 'build', '1', '2', '--image', 'x'), ('--elf', given + 'x')):
            try: ask(*words)
            except a.Stop: pass
            else: raise AssertionError(words)
        data = open(given, 'rb').read()
        for name in ('AC3ext_1_console.elf', 'AC3ext_1_pcsx2.elf', 'AC3ext_2_debug.elf'):
            open(os.path.join(sys.argv[1], name), 'wb').write(data)
        open(os.path.join(sys.argv[1], 'other.elf'), 'wb').write(b'not one')
        assert ask() == ask('build', '1', '2') == 'AC3ext_1_pcsx2.elf'
        """
    r = subprocess.run([sys.executable, '-c', code, os.path.join(alone, 'ac3resub'), elf], capture_output=True, text=True,
                       env={**os.environ, 'AC3RESUB_HOME': os.path.join(tmp, 'home3')})
    check('launcher: local files are enough', r.returncode == 0, r.stdout + r.stderr)


def synthetic_aircraft():
    """An ACE.BPB aircraft record in the game's layout: one textured, lit
    triangle and one quad per part, a 4-bit texture with two CLUT rows."""
    def container(items):
        offs, at = [], 4 + 4 * len(items)
        for b in items:
            offs.append(at)
            at += len(b)
        return struct.pack('<I%dI' % len(items), len(items), *offs) + b''.join(items)

    def part(k):
        verts = [(0, 0, 100 + k), (-80, 10, -60), (80, 10, -60), (0, -40, -70)]
        stream = struct.pack('<I', len(verts))
        for g in range(0, 6, 3):
            v = (verts + [(0, 0, 0)] * 2)[g:g + 3]
            stream += struct.pack('<10h', v[0][0], v[0][1], v[1][0], v[1][1], v[2][0], v[2][1],
                                  v[0][2], v[1][2], v[2][2], 0)
        normals = struct.pack('<4h', 0, -4096, 0, 0) * 2
        tri = struct.pack('<I', 1) + struct.pack('<6I', 0, 0x020100, 0x000100, (480 << 22) | 0x0000, (59 << 16) | 0x00FF, 0xFF00)
        quad = struct.pack('<I', 1) + struct.pack('<6I', 0, 0x03020100, 0x01000100, (481 << 22) | 0x1010, (59 << 16) | 0x1020, 0x20202010)
        at = 28
        offs = [at, at + len(stream), at + 2 * len(stream)]
        at += 3 * len(stream)
        offs += [at, at + len(normals), at + len(normals) + len(tri)]
        return struct.pack('<2H6i', 0, 120, *offs) + stream * 3 + normals + tri + quad

    tim = struct.pack('<II', 0x10, 8) + struct.pack('<IHHHH', 12 + 64, 0, 480, 16, 2)
    tim += struct.pack('<16H', *range(16)) + struct.pack('<16H', *(0x7C00 | i for i in range(16)))
    tim += struct.pack('<IHHHH', 12 + 64 * 256 * 2, 704, 256, 64, 256) + bytes(range(256)) * 128
    return container([container([part(k) for k in range(12)]), b'\0' * 8, container([tim]), b'\0' * 4])


def test_card_icon(tmp):
    from ac3lib import card_icon
    icn = card_icon.aircraft_icn(synthetic_aircraft())
    magic, shapes, kind, _, count = struct.unpack_from('<IIIfI', icn)
    check('card icon: aircraft ICN header', (magic, shapes, kind) == (0x10000, 1, 7) and count == 4 * 9,
          f'{magic:x} {shapes} {kind} {count}')
    check('card icon: ICN size', len(icn) == 20 + count * 24 + 20 + 16 + 128 * 128 * 2, str(len(icn)))
    ys = [struct.unpack_from('<h', icn, 22 + 24 * i)[0] / 4096 for i in range(count)]
    check('card icon: stands on y = 0, HEIGHT tall',
          abs(max(ys)) < 0.01 and min(ys) >= -card_icon.HEIGHT - 0.01 and min(ys) < -1, f'{min(ys)} {max(ys)}')
    copy = card_icon.aircraft_icn(synthetic_aircraft(), poses=card_icon.COPY_POSES)
    shapes, count = struct.unpack_from('<I', copy, 4)[0], struct.unpack_from('<I', copy, 16)[0]
    at = 20 + count * (8 * shapes + 16)
    tag, frames, _speed, _play, frame_count = struct.unpack_from('<IIfII', copy, at)
    weights_ok = True
    at += 20
    keys = []
    for k in range(frame_count):
        shape, n = struct.unpack_from('<II', copy, at)
        keys.append([struct.unpack_from('<ff', copy, at + 8 + 8 * j) for j in range(n)])
        at += 8 + 8 * n
    for j in range(len(keys[0])):   # the shape weights sum to 1 at every key
        weights_ok &= abs(sum(k[j][1] for k in keys) - 1) < 1e-6 and keys[0][j][0] == keys[-1][j][0]
    check('card icon: copy icon morphs through its shapes',
          shapes == len(card_icon.COPY_POSES) == frame_count and tag == 1 and weights_ok and at + 2 * 128 * 128 == len(copy),
          f'{shapes} shapes, {frame_count} frames, {len(copy) - at} bytes left')
    card_icon.write_assets(tmp, log=lambda m: None)
    names = [n for s in card_icon.ICON_SETS for n in s[3]]
    sys_ = open(os.path.join(tmp, 'icon.sys'), 'rb').read()
    check('card icon: emblem without game data, icon.sys names list/copy/delete',
          all(os.path.getsize(os.path.join(tmp, n)) > 0 for n in names)
          and all(sys_[o:o + len(n)] == n.encode() for o, n in zip((260, 324, 388), card_icon.CARD_ICONS)))


def test_patch_language(tmp):
    import base64
    import resub_build

    def patch_with_app(app):
        path = os.path.join(tmp, 'p.xdelta')
        n = len(app)
        size = bytes([0x80 | (n >> 7), n & 0x7F]) if n >= 128 else bytes([n])
        with open(path, 'wb') as f:                      # a VCDIFF header with an application header, no windows
            f.write(vcdiff.MAGIC + b'\x00' + bytes([vcdiff.VCD_APPHEADER]) + size + app)
        return path

    text = 'Patch ver 9.99 (ITA) for a test game - DISC 1.'
    p = patch_with_app(b'^*' + base64.b64encode(text.encode()))
    check('patch language: Delta Patcher description read', vcdiff.description(p) == text and vcdiff.target_name(p) == '',
          repr(vcdiff.description(p)))
    check('patch language: from the description', resub_build.patch_language('', vcdiff.description(p)) == 'ITA')
    p = patch_with_app(b'AC3ES1-ENG.BIN//AC3_1.BIN/')
    check('patch language: from the target name', vcdiff.target_name(p) == 'AC3ES1-ENG.BIN'
          and resub_build.patch_language(vcdiff.target_name(p), vcdiff.description(p)) == 'ENG')
    check('patch language: words, or nothing said',
          resub_build.patch_language('', 'Traduzione italiana') == 'ITA' and resub_build.patch_language('', '') is None)


def test_aces(tmp):
    """Every ace's paint has layers that paint.c knows, and a picture of the player's own gets into EMBLEMS.BIN."""
    with open(os.path.join(ROOT, 'game', 'logic', 'paint.c'), encoding='utf-8') as f:
        source = f.read()
    shapes = re.findall(r'"(\w+)"', re.search(r'k_shapes\[SHAPES\] = \{(.*?)\}', source).group(1))
    where = set(re.findall(r'is_word\(at, n, "(\w+)"\)', source))
    with open(os.path.join(ROOT, 'game', 'logic', 'aces.c'), encoding='utf-8') as f:
        table = re.search(r'k_ace\[\] = \{(.*?)\n\};', f.read(), re.S).group(1)
    paints = re.findall(r'\{ ((?:"[^"]*"\s*)+), "([^"]+)" \}, \{ ((?:-?\d(?:, )?){5}) \} \},', table)
    wrong = [] if len(paints) == len(re.findall(r'\bWHEN_\w+,', table)) > 60 else ['the table']
    with open(os.path.join(ROOT, 'game', 'logic', 'free_flight.c'), encoding='utf-8') as f:
        aircraft = {re.sub(r'(-\d)?( [A-Z])?$', '', n).upper() for n in re.findall(r'\{ "[^"]*", "([^"]+)", MAKER_', f.read())}
    check('the aces: nobody is called like an aircraft', len(aircraft) > 12 and not aircraft & {name for _, name, _ in paints}, ', '.join(aircraft & {name for _, name, _ in paints}))
    for text, name, better in paints:
        steps = [int(n) for n in better.split(',')]
        if not 1 <= sum(steps) <= 3 or max(map(abs, steps)) > 2:        # (his aircraft for the player: a little better, not another one)
            wrong.append(f'{name}: {better}')
        layers = ''.join(re.findall(r'"([^"]*)"', text)).split(';')
        for layer in layers:
            words = layer.split()
            at = next((k for k, w in enumerate(words) if w in shapes), None)
            if (at is None or any(w not in where and not re.fullmatch(r'[xyz][\d.]+-[\d.]+', w) for w in words[:at]) or
                    not re.fullmatch('[0-9A-F]{6}', words[at + 1]) or not all(re.fullmatch(r'-?[\d.]+', w) for w in words[at + 2:])):
                wrong.append(f'{name}: {layer.strip()}')
        if len(layers) > 18:                    # (the player's own pictures need four more; paint.c has room for 24)
            wrong.append(f'{name}: too many layers')
    check('the aces\' paint', not wrong, '; '.join(wrong[:4]))
    from ac3lib import emblems, texpack
    red, clear = b'\xe0\x20\x20\xff', b'\0\0\0\0'
    texpack.write_png(os.path.join(tmp, 'Mobius_1 wing.png'), 48, 48, b''.join(red if 12 <= x < 36 and 12 <= y < 36 else clear for y in range(48) for x in range(48)))
    texpack.write_png(os.path.join(tmp, 'holiday.png'), 2, 2, red * 4)
    out = os.path.join(tmp, 'EMBLEMS.BIN')
    emblems.build(tmp, out, log=lambda m: None)
    with open(out, 'rb') as f:
        made = f.read()
    texels = made[8 + 28:]
    check('EMBLEMS.BIN: one picture, by its name', made[:8] == b'AC3E\1\0\0\0' and made[8:24] == b'MOBIUS 1 WING\0\0\0' and
          struct.unpack_from('<I', made, 24)[0] == 0xE02020 and len(texels) == 576 and texels[0] == 0 and texels[24 * 12 + 12] == 1 and
          sum(t != 0 for t in texels) == 144)


def test_render_hosts():
    """The programs the build job runs first (.github/workflows/build.yml)."""
    flags = '-std=gnu11 -O2 -w -ffunction-sections -fdata-sections -fno-strict-aliasing -Igame -Igame/include -Iruntime/include -Wl,--gc-sections'.split()
    guest = ['game/platform/geom.c', 'game/platform/points.c', 'game/core/mem.c', '-lm']
    with tempfile.TemporaryDirectory() as tmp:
        for name, more in (('render_dense', guest), ('render_walk', []), ('render_depth', []), ('render_exhaust', guest), ('render_particles', guest), ('render_patch', guest), ('geom', ['-lm']), ('render_smooth', ['game/core/mem.c', '-lm']),
                           ('jpeg', ['-Iruntime/src', '-lm']), ('map_file', ['game/logic/map_file.c']),
                           ('controls', ['game/logic/main_loop.c', 'game/logic/flight.c', 'game/logic/ports/exe_c/controls.c',
                                         'game/logic/ports/exe_c/flight_model.c', 'game/core/mem.c', '-lm']),
                           ('translated', ['game/logic/' + f + '.c' for f in
                                           ('step2', 'step7', 'step8', 'targeting', 'replay', 'title', 'title_accounts',
                                            'ports/exe_a/text', 'ports/o2_c/sequence_draw')] + ['game/core/mem.c', '-lm']),
                           ('tile_bounds', ['-lm']),
                           ('roster', ['game/logic/skins.c', 'game/logic/ports/o2_c/free_hangar.c',
                                       'game/logic/ports/o2_c/aircraft_tables.c', 'game/logic/ports/o2_c/panel_camera.c',
                                       'game/core/mem.c', '-lm']),
                           ('libraries', ['game/logic/planes.c','game/logic/own_mission.c','-lm']),
                           ('guest_paint', ['game/logic/aces.c', '-lm']),
                           ('skin_preview', ['game/logic/skins.c', 'game/logic/ports/o2_c/selector_driver.c', 'game/core/mem.c', '-lm']),
                           ('sortie', ['game/logic/flares.c', '-lm']), ('cloud_lock', ['game/core/mem.c', '-lm']), ('enemy_flares', ['game/core/mem.c', '-lm']), ('site_sector', ['game/core/mem.c', '-lm']),
                           ('game_options', ['game/logic/settings.c', 'game/core/mem.c', '-lm']), ('paint', ['game/logic/paint.c', '-lm'])):
            exe = os.path.join(tmp, name)
            made = subprocess.run(['gcc', *flags, f'tools/tests/{name}.c', *more, '-o', exe], cwd=REPO)
            check(f'{name}.c', made.returncode == 0 and subprocess.run([exe], stdout=subprocess.DEVNULL).returncode == 0)


def test_mission_memory():
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import mission_memory
    log = ('memory: phase 800CDF40, mission 6: 9000 KB of 12924 free, 8000 in one piece\n'
           'memory: phase 800CDF40, mission 6: pool KB work/mip/land/disc 256/10/30/1000, of earlier missions 0/0/5/900\n'
           'memory: phase 800CDF40, mission 6: 7000 KB of 12924 free, 5000 in one piece\n'
           'memory: phase 800CDF40, mission 6: pool KB work/mip/land/disc 0/20/30/1000, of earlier missions 0/0/0/900\n'
           'memory: mission 6 took: least free 6900 KB, pool peak 1300 KB, pressure 1, trims 2\n')
    check('mission_memory.py', mission_memory.table([log]) == {6: dict(
        free=6900, piece=5000, whole=12924, pool=1300, owners=[256, 20, 30, 1000], old=[0, 0, 0, 900], pressure=1, trims=2)})


def main():
    for script in ('vu_strip.py', 'vu_depth.py', 'vu_model_test.py', 'tileset_test.py'):
        proc = subprocess.run([sys.executable, os.path.join(HERE, script)])
        check(script, proc.returncode == 0)
    proc = subprocess.run([sys.executable, '-m', 'unittest', 'discover', '-s', os.path.join(HERE,'harness')])
    check('capture and heartbeat harness', proc.returncode == 0)
    for name in ('mesh', 'land', 'far'):
        proc = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'vu_loop.py'), '--check',
                               os.path.join(ROOT, 'runtime', 'src', 'vu', f'vu1_{name}.vsm')], stdout=subprocess.DEVNULL)
        check(f'vu1_{name}.vsm: the loops its comments give', proc.returncode == 0)
    if sys.platform != 'win32':
        proc = subprocess.run([sys.executable, os.path.join(HERE, 'ps2_runtime_regression.py')])
        check('PS2 runtime regressions (host)', proc.returncode == 0)
    if sys.platform.startswith('linux'):
        test_render_hosts()
    test_mission_memory()
    with tempfile.TemporaryDirectory() as tmp:
        for t in (test_vcdiff, test_aces, test_patch_language, test_iso, test_xa, test_xa_spu, test_delta, test_aircraft, test_ac2, test_music_beside_film, test_card_icon, test_movie_pictures, test_launcher):
            d = os.path.join(tmp, t.__name__)
            os.makedirs(d)
            t(d)
    print(f'\n{"all passed" if not failed else str(len(failed)) + " failed"} ({sys.platform}, Python {sys.version.split()[0]})')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
