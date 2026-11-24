"""ACE3.BIN module table and overlay code extents.

The resident program keeps a table of 16-byte records at 0x800B0154:
    {u32 export_table, s32 module_id, u32 start, u32 end}
module_id -1 = resident image; ids 1..4 = ACE.BPB entries 1..4, stored raw (not Ulz)
and all loaded at OVERLAY_SLOT. The table ends at the first record whose first
word is not a KSEG0 pointer (7 records on SLPS-02020/1 Rev 1).
"""
import hashlib
import struct

from . import packs

EXE_HEADER = 0x800
RESIDENT_BASE = 0x80010000
MODULE_TABLE = 0x800B0154
OVERLAY_SLOT = 0x800CBFE8
JR_RA = 0x03E00008


def exe_word(ace3, addr):
    return struct.unpack_from('<I', ace3, addr - RESIDENT_BASE + EXE_HEADER)[0]


def module_table(ace3):
    if ace3[:8] != b'PS-X EXE':
        raise ValueError('ACE3.BIN is not a PS-X EXE')
    load = struct.unpack_from('<I', ace3, 0x18)[0]
    if load != RESIDENT_BASE:
        raise ValueError(f'unexpected ACE3.BIN load address {load:#x}')
    recs = []
    addr = MODULE_TABLE
    while True:
        exports, mid, start, end = struct.unpack_from('<IiII', ace3, addr - RESIDENT_BASE + EXE_HEADER)
        if not 0x80000000 <= exports < 0x80200000:
            break
        recs.append(dict(addr=addr, exports=exports, id=mid, start=start, end=end))
        addr += 16
    return recs


def _fn_start(W, i):
    if i < 0 or i >= len(W):
        return False
    w = W[i]
    return (w >> 16 == 0x27BD and w & 0x8000) or (i >= 2 and W[i - 2] == JR_RA)


def overlay_code_extent(image, export_table, export_count=64):
    """Code-only run of an overlay image: lowest proven function entry .. its export table.
    A proven entry is a jal target, an export or an in-module function pointer that lands
    after 'jr ra; delay' or on a stack prologue."""
    B = OVERLAY_SLOT
    n = len(image) // 4
    W = struct.unpack_from('<%dI' % n, image)
    ex = export_table
    cands = set()
    for w in W:
        if w >> 26 == 3:
            t = 0x80000000 | ((w & 0x03FFFFFF) << 2)
            if B <= t < ex:
                cands.add(t)
        elif B <= w < ex and w % 4 == 0 and _fn_start(W, (w - B) // 4):
            cands.add(w)
    exi = (ex - B) // 4
    exports = []
    for k in range(export_count):
        if exi + k >= n:
            break
        v = W[exi + k]
        if not 0x80000000 <= v < 0x80200000:
            break
        exports.append(v)
    proven = sorted({x for x in exports if B <= x < ex and _fn_start(W, (x - B) // 4)})
    start = min(c for c in cands if _fn_start(W, (c - B) // 4))
    return dict(address=start, size=ex - start, exports=proven,
                sha256=hashlib.sha256(image[start - B:ex - B]).hexdigest())


def resident_code_end(ace3):
    """Address just past the last 'jr ra; delay' in the resident image (start of its data tail)."""
    body = ace3[EXE_HEADER:]
    n = len(body) // 4
    W = struct.unpack_from('<%dI' % n, body)
    last = max(i for i, w in enumerate(W) if w == JR_RA)
    return RESIDENT_BASE + (last + 2) * 4


def inventory(disc):
    """Resident + overlay facts for one disc image."""
    ace3 = disc.read('ACE3.BIN')
    bph, bpb = disc.read('ACE.BPH'), disc.read('ACE.BPB')
    entries = packs.bph_entries(bph)
    recs = module_table(ace3)
    overlays = []
    for r in recs:
        if r['id'] < 0:
            continue
        e = entries[r['id']]
        image = bpb[e['offset']:e['offset'] + e['size']]
        if r['start'] != OVERLAY_SLOT or not r['start'] + len(image) <= r['end'] <= r['start'] + len(image) + 4:
            raise ValueError(f"module {r['id']}: table range {r['start']:#x}-{r['end']:#x} "
                             f"does not match BPB entry size {len(image)}")
        ext = overlay_code_extent(image, r['exports'])
        overlays.append(dict(id=r['id'], bpb_offset=e['offset'], image_size=len(image),
                             image_sha256=hashlib.sha256(image).hexdigest(), **ext))
    code_end = resident_code_end(ace3)
    exe_end = RESIDENT_BASE + len(ace3) - EXE_HEADER
    tail = ace3[code_end - RESIDENT_BASE + EXE_HEADER:]
    return dict(module_table=recs, overlays=overlays, resident_code_end=code_end, resident_end=exe_end,
                resident_data_sha256=hashlib.sha256(tail).hexdigest(), ace3=ace3)
