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


_SPECIAL_OK = {0x00, 0x02, 0x03, 0x04, 0x06, 0x07, 0x08, 0x09, 0x0C, 0x0D, 0x10, 0x11, 0x12, 0x13,
               0x18, 0x19, 0x1A, 0x1B, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2A, 0x2B}
_PRIMARY_OK = set(range(0x02, 0x10)) | {0x10, 0x12, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26,
                                         0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x32, 0x3A}


def _valid_insn(w):
    """Strict R3000A decode: unused fields must be zero, as compilers emit them."""
    op = w >> 26
    if op == 0x00:
        f, shamt = w & 0x3F, (w >> 6) & 31
        if f not in _SPECIAL_OK:
            return False
        if f in (0x00, 0x02, 0x03):
            return (w >> 21) & 31 == 0                       # sll/srl/sra: rs = 0
        if shamt:
            return False
        if f == 0x08:
            return (w >> 11) & 0x3FF == 0                    # jr: rt = rd = 0
        if f in (0x10, 0x12):
            return (w >> 16) & 0x3FF == 0 and (w >> 21) & 31 == 0   # mfhi/mflo
        if f in (0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B):
            return (w >> 11) & 31 == 0                       # mthi/mtlo/mult/div: rd = 0
        return True
    if op == 0x01:
        return (w >> 16) & 31 in (0x00, 0x01, 0x10, 0x11)
    return op in _PRIMARY_OK


def _plausible_code(W, i, n=4):
    return all(i + k < len(W) and _valid_insn(W[i + k]) for k in range(n))


def _boundary(W, i, lo, hi):
    """Function boundary: a stack prologue, 'jr ra; delay' before it, or the end of a
    switch jump table (a code address in [lo, hi)) right before it."""
    if not _plausible_code(W, i):
        return False
    return _fn_start(W, i) or (1 <= i <= len(W) and lo <= W[i - 1] < hi)


def address_constants(W):
    """Addresses a module materialises: literal words plus lui/addiu and lui/ori pairs
    (the pair may be up to 8 instructions apart, the usual scheduling window)."""
    out = set(w for w in W if 0x80000000 <= w < 0x80200000 and w % 4 == 0)
    for i, w in enumerate(W):
        if w >> 26 != 0x0F:                         # lui rt, imm
            continue
        rt, hi = (w >> 16) & 31, (w & 0xFFFF) << 16
        for j in range(i + 1, min(i + 9, len(W))):
            v = W[j]
            op, rs, rd = v >> 26, (v >> 21) & 31, (v >> 16) & 31
            if rs == rt and op in (0x09, 0x0D):     # addiu / ori from the lui register
                lo = v & 0xFFFF
                a = (hi + (lo - 0x10000 if op == 0x09 and lo & 0x8000 else lo)) & 0xFFFFFFFF
                out.add(a)
            if rd == rt and op not in (0x2B, 0x29, 0x28, 0x04, 0x05):   # rt overwritten (stores/branches don't write)
                break
    return out


def jump_table_targets(W, base, lo, hi):
    """Case labels of switch jump tables: runs of 2+ consecutive words pointing into
    [lo, hi) where at least one target is no function boundary. Function-pointer
    tables (every target a boundary) are not jump tables."""
    out, i, n = set(), 0, len(W)
    while i < n:
        j = i
        while j < n and lo <= W[j] < hi and W[j] % 4 == 0:
            j += 1
        if j - i >= 2:
            run = W[i:j]
            if not all(_boundary(W, (t - base) // 4, lo, hi) for t in run):
                out.update(run)
        i = j + 1 if j == i else j
    return out


def pointer_entries(W, base, lo, hi, also=()):
    """Function entries reached only through pointers: address constants in this module
    (and in `also`, other word lists) that land inside [lo, hi) on a function boundary.
    Switch case labels are excluded: they belong to the function that owns the table."""
    cases = jump_table_targets(W, base, lo, hi)
    found = set()
    for words in (W, *also):
        for a in address_constants(words):
            if a not in cases and lo <= a < hi and _boundary(W, (a - base) // 4, lo, hi):
                found.add(a)
    return sorted(found)


def _branch_target(w, pc):
    op = w >> 26
    if op in (0x04, 0x05, 0x06, 0x07) or (op == 0x01 and (w >> 16) & 31 in (0x00, 0x01, 0x10, 0x11)):
        off = w & 0xFFFF
        return (pc + 4 + ((off - 0x10000 if off & 0x8000 else off) << 2)) & 0xFFFFFFFF
    if op == 0x02:                                   # j (not jal: calls return)
        return (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
    return None


def cross_span_targets(W, base, lo, hi, entries):
    """Branch targets that leave the branch's own function span. Spans run from one
    known entry to the next; GCC cross-jumping makes one function branch into
    another's tail, and such targets must be dispatchable."""
    import bisect
    starts = sorted(e for e in entries if lo <= e < hi)
    if not starts:
        return []
    out = set()
    for i in range((lo - base) // 4, (hi - base) // 4):
        pc, w = base + 4 * i, W[i]
        t = _branch_target(w, pc)
        if t is None or not lo <= t < hi or t in starts or not _valid_insn(w):
            continue
        if bisect.bisect_right(starts, pc) != bisect.bisect_right(starts, t) and _plausible_code(W, (t - base) // 4, 2):
            out.add(t)
    return sorted(out)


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
        elif B <= w < ex and w % 4 == 0 and _boundary(W, (w - B) // 4, B, ex):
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
    start = min(c for c in cands if _boundary(W, (c - B) // 4, B, ex))
    ptr = [a for a in pointer_entries(W, B, start, ex) if a not in proven]
    known = set(proven) | set(ptr) | {c for c in cands if start <= c < ex}
    known |= {B + 4 * i for i in range((start - B) // 4, (ex - B) // 4) if (W[i] >> 16) == 0x27BD and W[i] & 0x8000}
    return dict(address=start, size=ex - start, exports=proven, pointer_entries=ptr,
                dispatch_entries=cross_span_targets(W, B, start, ex, known),
                sha256=hashlib.sha256(image[start - B:ex - B]).hexdigest())


ULZ_DISPATCH = 0x800AFD08     # lbu t6,7(a0) ... jr t0 through the table below
ULZ_JUMP_TABLE = 0x800AFD30   # 3 words: decoder entries for Ulz versions 0, 1, 2


def ulz_jump_table(ace3):
    """Entries of the Ulz decoder jump table, verified: the dispatcher loads the table
    address 0x800AFD30 (lui 0x800B; addiu -0x2D0) and every entry is a code address
    right after the table, inside the resident image."""
    if exe_word(ace3, ULZ_DISPATCH + 8) != 0x3C03800B or exe_word(ace3, ULZ_DISPATCH + 12) != 0x2463FD30:
        raise ValueError('Ulz dispatcher not found where expected')
    entries = [exe_word(ace3, ULZ_JUMP_TABLE + 4 * i) for i in range(3)]
    if not all(ULZ_JUMP_TABLE + 12 <= e < ULZ_JUMP_TABLE + 0x400 and e % 4 == 0 for e in entries):
        raise ValueError(f'unexpected Ulz jump table {entries}')
    return entries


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
    jt = ulz_jump_table(ace3)
    jt_bytes = ace3[ULZ_JUMP_TABLE - RESIDENT_BASE + EXE_HEADER:ULZ_JUMP_TABLE - RESIDENT_BASE + EXE_HEADER + 12]
    return dict(module_table=recs, overlays=overlays, resident_code_end=code_end, resident_end=exe_end,
                ulz_entries=jt, ulz_table_sha256=hashlib.sha256(jt_bytes).hexdigest(),
                resident_data_sha256=hashlib.sha256(tail).hexdigest(), ace3=ace3)
