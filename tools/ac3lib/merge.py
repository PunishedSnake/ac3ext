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

The patched SPH and directory sectors keep their old EDC/ECC: AC3ext's CD
model reads user data only. (A disc burner would need them recomputed.)
"""
import struct

from .disc import Disc, SECTOR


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


def merge_discs(disc1, disc2, out, log=print):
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
    with open(out, 'wb') as o:
        d1.f.seek(0)
        for chunk in iter(lambda: d1.f.read(SECTOR * 4096), b''):
            o.write(chunk)
        d2.f.seek(spb2_lba * SECTOR)
        left = n2 * SECTOR
        while left:
            chunk = d2.f.read(min(left, SECTOR * 4096))
            if not chunk:
                raise ValueError('disc 2 ACE.SPB runs past the image end')
            o.write(chunk)
            left -= len(chunk)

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
    new_spb_size = (total - spb1_lba) * 2048
    rec_lba, rec_off = _find_dir_record(d1, 'ACE.SPB')
    with open(out, 'r+b') as o:
        _patch_user(o, sph1_lba, 0, bytes(sph1))
        _patch_user(o, rec_lba, rec_off + 10, struct.pack('<I', new_spb_size) + struct.pack('>I', new_spb_size))
        _patch_user(o, 16, 80, struct.pack('<I', total) + struct.pack('>I', total))   # PVD volume space size
    log(f'{out}: {total} sectors, ACE.SPB {new_spb_size} bytes')
    return dict(sectors=total, moved=moved, missing=missing)
