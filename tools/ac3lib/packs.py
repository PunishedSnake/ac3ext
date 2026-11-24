"""Ace Combat 3 pack formats: ACE.BPH/ACE.BPB (data) and ACE.SPH (stream index)."""
import struct

from . import ulz

MAGIC = 0x45334341  # 'ACE3'


def bph_entries(bph):
    """ACE.BPH: 'ACE3', 3, ?, ?, count, then {u32 flags<<24 | size_in_words, u32 sector_offset}."""
    magic, kind, _, _, count = struct.unpack_from('<5I', bph)
    if magic != MAGIC or kind != 3:
        raise ValueError('not an ACE.BPH index')
    out = []
    for i in range(count):
        a, sector = struct.unpack_from('<II', bph, 20 + 8 * i)
        out.append(dict(index=i, flags=a >> 24, size=(a & 0xFFFFFF) * 4, offset=sector * 2048))
    return out


def bpb_entry(bph, bpb, index):
    e = bph_entries(bph)[index]
    return bpb[e['offset']:e['offset'] + e['size']]


def sph_entries(sph):
    """ACE.SPH: 'ACE3', disc#, build date, 0, count, then {u32 flags|len_sectors, u32 sector_offset}.
    Flag bit 31 = on this disc, bit 30 = on disc 2, bit 29 = on disc 1, bits 24-28 = stream type."""
    magic, disc, date, _, count = struct.unpack_from('<5I', sph)
    if magic != MAGIC:
        raise ValueError('not an ACE.SPH index')
    out = []
    for i in range(count):
        a, sector = struct.unpack_from('<II', sph, 20 + 8 * i)
        out.append(dict(index=i, here=bool(a >> 31), on_disc2=bool(a >> 30 & 1), on_disc1=bool(a >> 29 & 1),
                        type=(a >> 24) & 0x1F, field=(a >> 16) & 0xFF, sectors=a & 0xFFFF, offset=sector))
    return dict(disc=disc, date=f'{date:08x}', entries=out)


def is_container(b):
    """Nested container: u32 n, u32 offsets[n], first offset == 4 + 4n, offsets non-decreasing."""
    if len(b) < 8:
        return False
    n = struct.unpack_from('<I', b)[0]
    if not 1 <= n <= 512 or len(b) < 4 + 4 * n:
        return False
    offs = struct.unpack_from('<%dI' % n, b, 4)
    return offs[0] == 4 + 4 * n and all(offs[i] <= offs[i + 1] for i in range(n - 1)) and offs[-1] <= len(b)


def walk(b, path, visit):
    """Depth-first walk; calls visit(path, kind, bytes) for 'ulz' blobs (decoded) and raw leaves."""
    if b[:4] == ulz.MAGIC:
        data, info = ulz.decompress(b)
        if len(data) != info['size']:
            raise ValueError(f'{path}: Ulz size mismatch')
        visit(path, 'ulz', data)
        if is_container(data):
            _children(data, path + '/u', visit)
        return
    if is_container(b):
        _children(b, path, visit)
        return
    visit(path, 'raw', b)


def _children(b, path, visit):
    n = struct.unpack_from('<I', b)[0]
    offs = list(struct.unpack_from('<%dI' % n, b, 4)) + [len(b)]
    for i in range(n):
        walk(b[offs[i]:offs[i + 1]], f'{path}/{i}', visit)
