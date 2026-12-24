"""Merge AC3's two discs into one image, so the game never asks for a disc swap.

Both discs carry the same executable and data packs; they differ in the stream
pack ACE.SPB (movies, XA music, voices) and its index ACE.SPH. Each SPH entry
says which disc(s) hold the stream and whether it is on *this* disc (bit 31);
the game prompts for the other disc when a stream it needs is not here.

The merged image is disc 1 with disc 2's ACE.SPB appended verbatim (raw 2352
byte sectors: XA subheaders and channel interleaving stay intact). Disc 1's
ACE.SPH is rewritten so every disc-2-only stream uses disc 2's entry (type,
channel and length fields included), points into the appended region and is
flagged "here"; ACE.SPB's directory record grows to cover the region.

Translations that changed ACE.BPB (the data pack) differently on the two
discs (Project NEMO translated disc 2's missions in disc 2's copy only) get
one pack holding both: merge_discs(..., orig=Japanese disc 1) takes each
entry from the disc that changed it, nested containers piece by piece, and
appends the result as the image's ACE.BPB (ACE.BPH rewritten in place).
Otherwise disc 2's missions showed disc 1's untranslated data.

The patched SPH and directory sectors keep their old EDC/ECC: AC3ext's CD
model reads user data only. (A disc burner would need them recomputed.)
"""
import struct

from .appendisc import FILM
from .disc import Disc, SECTOR
from .packs import bph_entries, is_container


def _sph_entries(sph):
    count = struct.unpack_from('<I', sph, 16)[0]
    return count, [struct.unpack_from('<II', sph, 20 + 8 * i) for i in range(count)]


def _find_dir_record(disc, name):
    """(lba, offset within the 2048-byte sector) of the ISO directory record for name."""
    pvd = disc.user(16)
    root = pvd[156:190]
    lba, size = struct.unpack('<I', root[2:6])[0], struct.unpack('<I', root[10:14])[0]
    want = name.upper().encode() + b';1'
    for s in range((size + 2047) // 2048):
        data = disc.user(lba + s)
        pos = 0
        while pos < 2048 and data[pos]:
            ln = data[pos]
            rec = data[pos:pos + ln]
            if rec[33:33 + rec[32]].upper() == want:
                return lba + s, pos
            pos += ln
    raise ValueError(f'{name}: no directory record in the root directory')


def _patch_user(f, lba, offset, data):
    """Overwrite user bytes of a Mode 2 Form 1 sector at offset (may span sectors)."""
    while data:
        n = min(len(data), 2048 - offset)
        f.seek(lba * SECTOR + 24 + offset)
        f.write(data[:n])
        data = data[n:]
        lba += 1
        offset = 0


def disc_number(disc):
    """1 or 2 from ACE.SPH (raises ValueError when the image is not an AC3 disc)."""
    if 'ACE.SPH' not in disc.files:
        raise ValueError(f'{disc.path}: no ACE.SPH - not an Ace Combat 3 disc')
    sph = disc.read('ACE.SPH')
    if sph[:4] != b'AC3E':
        raise ValueError(f'{disc.path}: ACE.SPH has no AC3E header')
    return struct.unpack_from('<I', sph, 4)[0]


def _merged_piece(j, a, b):
    """j: the Japanese bytes, a / b: disc 1's and disc 2's. The changed one;
    containers changed on both sides piece by piece; else disc 1's."""
    if a == b or b == j:
        return a, 0
    if a == j:
        return b, 1
    if is_container(j) and is_container(a) and is_container(b):
        n = struct.unpack_from('<I', j)[0]
        if struct.unpack_from('<I', a)[0] == n and struct.unpack_from('<I', b)[0] == n:
            def kids(x):
                offs = list(struct.unpack_from('<%dI' % n, x, 4)) + [len(x)]
                return [x[offs[i]:offs[i + 1]] for i in range(n)]
            parts, took = [], 0
            for cj, ca, cb in zip(kids(j), kids(a), kids(b)):
                piece, t = _merged_piece(cj, ca, cb)
                parts.append(piece)
                took += t
            offs, at = [], 4 + 4 * n
            for piece in parts:
                offs.append(at)
                at += len(piece)
            return struct.pack('<%dI' % (n + 1), n, *offs) + b''.join(parts), took
    return a, 0


def merged_bpb(d1, d2, orig):
    """(ACE.BPH, sectors, entries taken from disc 2) for a pack holding both
    discs' changes, or None when the discs' packs are the same. sectors: per
    2048 bytes of the pack, (disc, lba) of a raw sector to copy (an entry
    as one disc has it: its EDC/ECC stay, and the language delta finds it in
    the base image) or the 2048 bytes of a pack entry built here."""
    h1, h2 = d1.read('ACE.BPH'), d2.read('ACE.BPH')
    b1, b2 = d1.read('ACE.BPB'), d2.read('ACE.BPB')
    if h1 == h2 and b1 == b2:
        return None
    hj, bj = orig.read('ACE.BPH'), orig.read('ACE.BPB')
    ej, e1, e2 = bph_entries(hj), bph_entries(h1), bph_entries(h2)
    if not (len(ej) == len(e1) == len(e2)):
        return None
    l1, l2 = d1.extent('ACE.BPB')[0], d2.extent('ACE.BPB')[0]
    bph = bytearray(h1)
    sectors, from2 = [], 0
    for i, (xj, x1, x2) in enumerate(zip(ej, e1, e2)):
        p1 = b1[x1['offset']:x1['offset'] + x1['size']]
        p2 = b2[x2['offset']:x2['offset'] + x2['size']]
        piece, took = _merged_piece(bj[xj['offset']:xj['offset'] + xj['size']], p1, p2)
        from2 += took > 0
        n = (len(piece) + 2047) // 2048
        if piece == p1:
            flags = x1['flags']
            src = [(d1, l1 + x1['offset'] // 2048 + k) for k in range(n)]
        elif piece == p2:
            flags = x2['flags']
            src = [(d2, l2 + x2['offset'] // 2048 + k) for k in range(n)]
        else:
            flags = x1['flags']
            piece += b'\0' * (-len(piece) % 4)
            src = [piece[k * 2048:(k + 1) * 2048].ljust(2048, b'\0') for k in range(n)]
        struct.pack_into('<II', bph, 20 + 8 * i, flags << 24 | (len(piece) + 3) // 4, len(sectors))
        sectors += src
    return bytes(bph), sectors, from2


def _form1_sector(lba, subheader, user):
    t = lba + 150
    bcd = lambda v: (v // 10) << 4 | v % 10
    head = bytes([0] + [0xFF] * 10 + [0]) + bytes([bcd(t // 4500), bcd(t // 75 % 60), bcd(t % 75), 2])
    return head + subheader + user + b'\0' * 280


def _copy(src, dst, nbytes, progress, done, total):
    left = nbytes
    while left:
        chunk = src.read(min(left, SECTOR * 4096))
        if not chunk:
            raise ValueError('image ends early')
        dst.write(chunk)
        left -= len(chunk)
        done += len(chunk)
        if progress:
            progress(done, total)
    return done


def merge_discs(disc1, disc2, out, log=print, progress=None, orig=None, film=None):
    """film: (sectors, room), the AppenDisc's (appendisc.py): a stream behind disc
    2's, in room sectors, as many in each language, so that what follows lies
    in the same place."""
    d1, d2 = Disc(disc1), Disc(disc2)
    spb1_lba, spb1_size = d1.extent('ACE.SPB')
    spb2_lba, spb2_size = d2.extent('ACE.SPB')
    sph1_lba, _ = d1.extent('ACE.SPH')
    sph1, sph2 = bytearray(d1.read('ACE.SPH')), d2.read('ACE.SPH')
    if sph1[:4] != b'AC3E' or sph2[:4] != b'AC3E':
        raise ValueError('not AC3 discs')
    if struct.unpack_from('<I', sph1, 4)[0] != 1 or struct.unpack_from('<I', sph2, 4)[0] != 2:
        raise ValueError('give disc 1 first, then disc 2')

    n2 = (spb2_size + 2047) // 2048
    base = d1.sectors                                   # appended SPB starts here
    delta = base - spb1_lba

    log(f'copying disc 1 ({d1.sectors} sectors) and disc 2 ACE.SPB ({n2} sectors)')
    total_bytes = (d1.sectors + n2) * SECTOR
    with open(out, 'wb') as o:
        d1.f.seek(0)
        done = _copy(d1.f, o, d1.sectors * SECTOR, progress, 0, total_bytes)
        d2.f.seek(spb2_lba * SECTOR)
        _copy(d2.f, o, n2 * SECTOR, progress, done, total_bytes)

    count, e1 = _sph_entries(sph1)
    _, e2 = _sph_entries(sph2)
    moved = 0
    for i, ((a1, o1), (a2, o2)) in enumerate(zip(e1, e2)):
        if not (a1 >> 31) and (a2 >> 31):
            struct.pack_into('<II', sph1, 20 + 8 * i, a2 | 1 << 31, o2 + delta)
            moved += 1
    missing = sum(1 for (a, _) in _sph_entries(sph1)[1] if not (a >> 31))
    log(f'ACE.SPH: {moved} streams moved in from disc 2, {missing} not on either disc')

    total = base + n2
    if film:
        sectors, room = len(film[0]) // SECTOR, film[1]
        with open(out, 'ab') as o:
            o.write(film[0])
            for k in range(sectors, room):              # (sectors like any other: the language deltas compare headers)
                o.write(_form1_sector(total + k, b'\0\0\x08\0' * 2, bytes(2048)))
        flags = struct.unpack_from('<I', sph1, 20)[0] & ~0x7FFFF          # (as the first movie's)
        if count != FILM:
            raise ValueError(f'ACE.SPH: {count} streams, not {FILM}')
        sph1 += bytes(max(0, 20 + 8 * (FILM + 1) - len(sph1)))            # (its second sector has room for more)
        struct.pack_into('<II', sph1, 20 + 8 * FILM, flags | sectors, total - spb1_lba)
        struct.pack_into('<I', sph1, 16, FILM + 1)
        total += room
        log(f'the AppenDisc\'s film: {sectors} sectors, stream {FILM}')
    new_spb_size = (total - spb1_lba) * 2048
    rec_lba, rec_off = _find_dir_record(d1, 'ACE.SPB')
    bpb = merged_bpb(d1, d2, Disc(orig)) if orig else None
    if bpb:
        bph, sectors, from2 = bpb
        bpb_lba = total
        sub = d1.raw(d1.extent('ACE.BPB')[0])[16:24]
        with open(out, 'ab') as o:
            for k, src in enumerate(sectors):
                if isinstance(src, bytes):
                    o.write(_form1_sector(bpb_lba + k, sub, src))
                else:
                    raw = src[0].raw(src[1])
                    o.write(_form1_sector(bpb_lba + k, b'', b'')[:16] + raw[16:])
        total += len(sectors)
        size = len(sectors) * 2048
        brec_lba, brec_off = _find_dir_record(d1, 'ACE.BPB')
        hlba, _ = d1.extent('ACE.BPH')
        with open(out, 'r+b') as o:
            _patch_user(o, hlba, 0, bph)
            _patch_user(o, brec_lba, brec_off + 2, struct.pack('<I', bpb_lba) + struct.pack('>I', bpb_lba) +
                        struct.pack('<I', size) + struct.pack('>I', size))
        built = sum(isinstance(x, bytes) for x in sectors)
        log(f'ACE.BPB: the two discs differ: {from2} entries taken from disc 2, one pack of {size} bytes '
            f'({built} sectors merged here)')
    with open(out, 'r+b') as o:
        _patch_user(o, sph1_lba, 0, bytes(sph1))
        if film:
            srec_lba, srec_off = _find_dir_record(d1, 'ACE.SPH')
            _patch_user(o, srec_lba, srec_off + 10, struct.pack('<I', len(sph1)) + struct.pack('>I', len(sph1)))
        _patch_user(o, rec_lba, rec_off + 10, struct.pack('<I', new_spb_size) + struct.pack('>I', new_spb_size))
        _patch_user(o, 16, 80, struct.pack('<I', total) + struct.pack('>I', total))   # PVD volume space size
    log(f'{out}: {total} sectors, ACE.SPB {new_spb_size} bytes')
    return dict(sectors=total, moved=moved, missing=missing)


def verify_merged(disc1, disc2, merged, log=print):
    """Check a merged image: disc-1 streams unchanged, every moved stream
    byte-identical to its disc-2 sectors. Returns the number of bad streams."""
    d1, d2, m = Disc(disc1), Disc(disc2), Disc(merged)
    _, e1 = _sph_entries(d1.read('ACE.SPH'))
    _, e2 = _sph_entries(d2.read('ACE.SPH'))
    _, em = _sph_entries(m.read('ACE.SPH'))
    s1, s2, sm = d1.extent('ACE.SPB')[0], d2.extent('ACE.SPB')[0], m.extent('ACE.SPB')[0]
    ends2 = sorted(o for a, o in e2 if a >> 31) + [(d2.extent('ACE.SPB')[1] + 2047) // 2048]

    def raw(d, lba, n):
        d.f.seek(lba * SECTOR)
        return d.f.read(n * SECTOR)

    bad = moved = 0
    for i, ((a1, o1), (a2, o2), (am, om)) in enumerate(zip(e1, e2, em)):
        if a1 >> 31:
            if (am, om) != (a1, o1):
                bad += 1
                log(f'stream {i}: disc-1 entry changed')
            continue
        if not (a2 >> 31):
            continue
        n = min(x for x in ends2 if x > o2) - o2
        moved += 1
        if raw(d2, s2 + o2, n) != raw(m, sm + om, n):
            bad += 1
            log(f'stream {i}: data differs from disc 2')
    # the disc-1 part of the image itself
    d1.f.seek(0)
    m.f.seek(0)
    sph_lba, sph_size = d1.extent('ACE.SPH')
    patched = {16, _find_dir_record(d1, 'ACE.SPB')[0]} | set(range(sph_lba, sph_lba + (sph_size + 2047) // 2048))
    for lba in range(0, d1.sectors, 4096):
        n = min(4096, d1.sectors - lba)
        a, b = raw(d1, lba, n), raw(m, lba, n)
        if a != b:
            for k in range(n):       # only the patched sectors may differ (PVD, directory, SPH)
                if a[k * SECTOR:(k + 1) * SECTOR] != b[k * SECTOR:(k + 1) * SECTOR] and lba + k not in patched:
                    bad += 1
                    log(f'sector {lba + k}: differs from disc 1')
    log(f'verified: {moved} moved streams, {bad} problems')
    return bad
