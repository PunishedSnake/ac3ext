"""A bootable PS2 disc image of the Re-Sublimation game folder.

    write_disc_image(folder, out_base, elf, log=print, progress=None)

writes out_base.bin and out_base.cue: ISO9660 (Level 1) + UDF 1.02 in
2048-byte sectors, one MODE1/2048 data track. That is what a PS2 DVD holds,
and the .bin is byte for byte an .iso:

  - burn the .cue to a DVD-R (modded consoles);
  - install it on the internal HDD for OPL with hdl_dump / HDL Batch
    Installer (both take the .cue or the .bin renamed to .iso);
  - OPL on USB or SMB: rename the .bin to .iso and put it in DVD/.

The game data does not fit on a CD: the joined disc image alone (DISC1.BIN)
is about 1.3 GB, so a PS2 CD (MODE2/2352, at most ~870 MB) is not possible.

On the disc:
  SYSTEM.CNF     BOOT2 = cdrom0:\\RESB_030.03;1 (the PS2 boots that file; OPL
                 also takes the title's ID from it)
  RESB_030.03    the game (the ELF)
  ACE3.BIN, DISC1.BIN, AC3EXT.CFG, ICON.SYS, RESUB*.ICN, RAVEN*.ICN, LANG/, MUSIC/ ...
                 the folder's files under their ISO9660 names (8.3, upper
                 case); anything else (other ELFs, notes) is left out
The game finds its files on cdrom0: when it was booted from there
(runtime/src/storage.c) and keeps its settings on the memory card, since the
disc cannot be written.
"""
import datetime
import os
import re
import struct

SECTOR = 2048
BOOT_ID = 'RESB_030.03'
VOLUME_ID = 'AC3RESUB'
LEVEL1 = re.compile(r'^[A-Z0-9_]{1,8}(\.[A-Z0-9_]{1,3})?$')
DIR_NAME = re.compile(r'^[A-Z0-9_]{1,8}$')
# not for the disc: other ELFs, temporaries, memory card images (the disc
# build keeps saves on the console's card), logs, notes and pictures. (.TXT
# stays: LANG/LANGS.TXT and MUSIC/MAP.TXT are read from the disc.)
SKIP = re.compile(r'.*\.(ELF|TMP|PART|MCR|PS2|LOG|MD|PNG|JPG)$|^SYSTEM\.CNF$')


def both16(v):
    return struct.pack('<H', v) + struct.pack('>H', v)


def both32(v):
    return struct.pack('<I', v) + struct.pack('>I', v)


def sectors(n):
    return (n + SECTOR - 1) // SECTOR


def dir_date(t):
    return struct.pack('7B', t.year - 1900, t.month, t.day, t.hour, t.minute, t.second, 0)


def vol_date(t):
    return t.strftime('%Y%m%d%H%M%S00').encode() + b'\0'


def dir_record(ident, lba, size, is_dir, t):
    """One directory record (ident: bytes, b'\\0' for '.' and b'\\1' for '..')."""
    n = 33 + len(ident)
    rec = bytes([n + (n & 1), 0]) + both32(lba) + both32(size) + dir_date(t) + bytes([2 if is_dir else 0, 0, 0]) \
        + both16(1) + bytes([len(ident)]) + ident
    return rec + b'\0' * (n & 1)


class Node:
    def __init__(self, name, path=None, data=None, children=None):
        self.name, self.path, self.data = name, path, data
        self.children = children          # None for a file
        self.lba = 0
        self.size = 0

    @property
    def is_dir(self):
        return self.children is not None


ALIGN = 0x10000
# The files start well into the disc, SYSTEM.CNF first, where PS2 mastering
# tools place them (CDGenPS2 uses LBA 12231); it also leaves the UDF
# partition's metadata room to grow.
FIRST_FILE_LBA = 12231
CD_SECTORS = 360000   # (80-minute CD; past it the image is a DVD)


def boot_elf(path):
    """The game as the PS2 BIOS's disc loader wants it: an ELF with only its
    loadable segments, each at a 64 KB-aligned file offset. With the
    segment at 0x80 (this project's link) the loader never reaches the
    entry point; USB launchers and PCSX2's -elf do not mind. Newer
    toolchains also put a MIPS ABI-flags segment first, which is left out,
    as are the section headers (not used for loading)."""
    with open(path, 'rb') as f:
        data = f.read()
    if data[:4] != b'\x7fELF' or data[4] != 1 or data[5] != 1:
        raise SystemExit(f'error: {path} is not a 32-bit little-endian ELF')
    entry, phoff = struct.unpack_from('<II', data, 24)
    phentsize, phnum = struct.unpack_from('<HH', data, 42)
    loads = []
    for i in range(phnum):
        ph = struct.unpack_from('<8I', data, phoff + i * phentsize)
        if ph[0] == 1:   # PT_LOAD
            loads.append(ph)
    if not loads:
        raise SystemExit(f'error: {path} has nothing to load')
    head = 52 + 32 * len(loads)
    off = ALIGN   # (the disc loader wants each segment page-aligned in the file, as the toolchain's default
    #             link lays it out; this project links at 128 bytes, which USB launchers and PCSX2's -elf accept)
    phdrs, body = b'', b''
    for typ, o, vaddr, paddr, filesz, memsz, flags, align in loads:
        pad = (vaddr - off - len(body)) % ALIGN   # offset = address (mod ALIGN)
        body += b'\0' * pad
        phdrs += struct.pack('<8I', 1, off + len(body), vaddr, paddr, filesz, memsz, flags, ALIGN)
        body += data[o:o + filesz]
    ehdr = data[:16] + struct.pack('<HHIIIIIHHHHHH', 2, 8, 1, entry, 52, 0, struct.unpack_from('<I', data, 36)[0],
                                   52, 32, len(loads), 40, 0, 0)
    return ehdr + phdrs + b'\0' * (off - head) + body


def collect(folder, elf, log):
    """The disc's tree: (root Node, files skipped)."""
    skipped = []

    def scan(path, depth):
        kids = []
        for entry in sorted(os.listdir(path)):
            full = os.path.join(path, entry)
            name = entry.upper()
            if os.path.isdir(full):
                if depth == 0 and DIR_NAME.match(name):
                    sub = scan(full, depth + 1)
                    if sub:
                        kids.append(Node(name, children=sub))
                else:
                    skipped.append(os.path.relpath(full, folder) + '/')
                continue
            if SKIP.match(name) or not LEVEL1.match(name):
                skipped.append(os.path.relpath(full, folder))
                continue
            node = Node(name, path=full)
            node.size = os.path.getsize(full)
            kids.append(node)
        return kids

    kids = scan(folder, 0)
    names = {k.name for k in kids}
    for need in ('ACE3.BIN', 'DISC1.BIN'):
        if need not in names:
            raise SystemExit(f'error: {need} is not in {folder}: build the game folder first')
    cnf = f'BOOT2 = cdrom0:\\{BOOT_ID};1\r\nVER = 1.00\r\nVMODE = NTSC\r\n'.encode()
    kids.append(Node('SYSTEM.CNF', data=cnf))
    kids.append(Node(BOOT_ID, data=boot_elf(elf)))
    for k in kids:
        if k.data is not None:
            k.size = len(k.data)
    return Node('', children=kids), skipped


def file_ident(node):
    return (node.name if node.is_dir else node.name + ';1').encode('ascii')


def directory_bytes(node, parent, t):
    """The directory's records, none crossing a sector edge."""
    recs = [dir_record(b'\0', node.lba, node.size, True, t), dir_record(b'\1', parent.lba, parent.size, True, t)]
    for k in sorted(node.children, key=lambda c: file_ident(c)):
        recs.append(dir_record(file_ident(k), k.lba, k.size, k.is_dir, t))
    out = b''
    for r in recs:
        if len(out) % SECTOR + len(r) > SECTOR:
            out += b'\0' * (SECTOR - len(out) % SECTOR)
        out += r
    return out


# ---- UDF 1.02 (ECMA-167 with the OSTA UDF rules), bridged with the ISO9660 ----
# PS2 DVDs carry both file systems over the same file data; the BIOS and
# PCSX2 do not boot a DVD that only has ISO9660. Sector plan:
#   16 ISO PVD, 17 ISO terminator, 18-20 BEA01 NSR02 TEA01 (UDF recognition)
#   32-37 UDF main volume descriptors, 48-53 their reserve copy, 64-65 the
#   integrity descriptor, 256 the UDF anchor, 257 the ISO L path table, then
#   the M path table and the ISO directories, then the UDF partition (file
#   set, file entries, directories) and the files from FIRST_FILE_LBA on
#   (inside the partition).
# 257 is not a free choice: on DVD media the BIOS's cdvdman ignores the path
# table location in the PVD and reads sector 257 (CD_newmedia, "DVD Read
# mode"); the location is honoured on CDs only. It also reads one sector of
# each directory, so a directory's entries must fit in its first sector.
UDF_MVDS, UDF_RVDS, UDF_LVID, UDF_ANCHOR, ISO_META = 32, 48, 64, 256, 257


def crc_itu(data):
    crc = 0
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc


def udf_tag(ident, body, location):
    """body: the descriptor after its 16-byte tag."""
    t = bytearray(struct.pack('<HHBBHHHI', ident, 2, 0, 0, 0, crc_itu(body), len(body), location))
    t[4] = (sum(t[0:4]) + sum(t[5:16])) & 0xFF
    return bytes(t) + body


def charspec():
    return b'\0' + b'OSTA Compressed Unicode'.ljust(63, b'\0')


def dstring(s, n):
    raw = b'\x08' + s.encode('ascii')
    return raw[:n - 1].ljust(n - 1, b'\0') + bytes([min(len(raw), n - 1)])


def regid(ident, suffix=b''):
    return b'\0' + ident.encode().ljust(23, b'\0') + suffix.ljust(8, b'\0')


UDF_SUFFIX = struct.pack('<HB', 0x0102, 0)   # (domain: UDF 1.02)


def udf_time(t):
    return struct.pack('<HhBBBBBBBB', 0x1000, t.year, t.month, t.day, t.hour, t.minute, t.second, 0, 0, 0)


def long_ad(length, block):
    return struct.pack('<IIH', length, block, 0) + b'\0' * 6


def udf_structures(root, dirs, files, total, t, part):
    """{lba: bytes} of every UDF sector (the files' data is the ISO's)."""
    out = {}
    plen = total - part
    # the partition's metadata: file set, its terminator, then per directory
    # its entry and its identifiers, then per file its entry
    blk = 0
    fsd_blk = blk; blk += 2
    for d in dirs:
        d.udf_fe = blk; blk += 1
        d.udf_fid = blk; blk += 1
    for f in files:
        f.udf_fe = blk; blk += 1
    if part + blk > FIRST_FILE_LBA:
        raise SystemExit('error: too many files for the UDF area')
    uid = [16]

    def file_entry(node, length, extents, ftype, links, block):
        icb = struct.pack('<IHHHBB', 0, 4, 0, 1, 0, ftype) + b'\0' * 6 + struct.pack('<H', 0)   # short_ad
        ads = b''.join(struct.pack('<II', ln, pos) for ln, pos in extents)
        nblocks = sum(sectors(ln) for ln, _ in extents)
        u = 0 if node is root else uid[0]
        if node is not root:
            uid[0] += 1
        body = (icb + struct.pack('<IIIHBBI', 0xFFFFFFFF, 0xFFFFFFFF, 0x14A5, links, 0, 0, 0)
                + struct.pack('<QQ', length, nblocks) + udf_time(t) * 3 + struct.pack('<I', 1) + b'\0' * 16
                + regid('*AC3EXT RESUB_BUILD') + struct.pack('<QII', u, 0, len(ads)) + ads)
        return udf_tag(261, body, block)

    def fid(name, chars, icb_blk, block):
        ident = (b'\x08' + name.encode('ascii')) if name else b''
        body = struct.pack('<HBB', 1, chars, len(ident)) + long_ad(SECTOR, icb_blk) + struct.pack('<H', 0) + ident
        body += b'\0' * ((-(16 + len(body))) % 4)
        return udf_tag(257, body, block)

    def extents_of(node):
        if node.size == 0:
            return []
        out_e, pos, left = [], node.lba - part, node.size
        while left:
            ln = min(left, 0x3FFFF800)
            out_e.append((ln, pos))
            pos += sectors(ln)
            left -= ln
        return out_e

    for d in dirs:   # directory identifiers: the parent, then the entries
        parent = root
        data = fid('', 0x0A, parent.udf_fe, d.udf_fid)
        for k in sorted(d.children, key=lambda c: c.name):
            data += fid(k.name, 0x02 if k.is_dir else 0x00, k.udf_fe, d.udf_fid)
        if len(data) > SECTOR:
            raise SystemExit(f'error: directory {d.name or "/"} has too many entries for one UDF block')
        out[part + d.udf_fid] = data
        subdirs = sum(1 for k in d.children if k.is_dir)
        out[part + d.udf_fe] = file_entry(d, len(data), [(len(data), d.udf_fid)], 4, 1 + subdirs, d.udf_fe)
    for f in files:
        out[part + f.udf_fe] = file_entry(f, f.size, extents_of(f), 5, 1, f.udf_fe)

    # file set descriptor and its terminator
    fsd = (udf_time(t) + struct.pack('<HHIIII', 3, 3, 1, 1, 0, 0) + charspec() + dstring(VOLUME_ID, 128)
           + charspec() + dstring(VOLUME_ID, 32) + dstring('', 32) + dstring('', 32)
           + long_ad(SECTOR, root.udf_fe) + regid('*OSTA UDF Compliant', UDF_SUFFIX) + long_ad(0, 0) + b'\0' * 48)
    out[part + fsd_blk] = udf_tag(256, fsd, fsd_blk)
    out[part + fsd_blk + 1] = udf_tag(8, b'\0' * 496, fsd_blk + 1)

    # recognition sequence
    for i, ident in enumerate((b'BEA01', b'NSR02', b'TEA01')):
        out[18 + i] = b'\0' + ident + b'\x01'

    # volume descriptor sequence (main and reserve)
    def vds(base):
        seq = []
        pvd = (struct.pack('<II', 0, 0) + dstring(VOLUME_ID, 32) + struct.pack('<HHHHII', 1, 1, 2, 2, 1, 1)
               + dstring(VOLUME_ID + ' RESUB', 128) + charspec() + charspec() + b'\0' * 16
               + regid('*AC3EXT RESUB_BUILD') + udf_time(t) + regid('*AC3EXT RESUB_BUILD') + b'\0' * 64
               + struct.pack('<IH', 0, 0) + b'\0' * 22)
        seq.append((1, pvd))
        iuvd = (struct.pack('<I', 1) + regid('*UDF LV Info', UDF_SUFFIX) + charspec() + dstring(VOLUME_ID, 128)
                + dstring('', 36) * 3 + regid('*AC3EXT RESUB_BUILD') + b'\0' * 128)
        seq.append((4, iuvd))
        pd = (struct.pack('<IHH', 2, 1, 0) + regid('+NSR02') + b'\0' * 128 + struct.pack('<III', 1, part, plen)
              + regid('*AC3EXT RESUB_BUILD') + b'\0' * 128 + b'\0' * 156)
        seq.append((5, pd))
        lvd = (struct.pack('<I', 3) + charspec() + dstring(VOLUME_ID, 128) + struct.pack('<I', SECTOR)
               + regid('*OSTA UDF Compliant', UDF_SUFFIX) + long_ad(SECTOR, fsd_blk) + struct.pack('<II', 6, 1)
               + regid('*AC3EXT RESUB_BUILD') + b'\0' * 128 + struct.pack('<II', 2 * SECTOR, UDF_LVID)
               + struct.pack('<BBHH', 1, 6, 1, 0))
        seq.append((6, lvd))
        seq.append((7, struct.pack('<II', 4, 0)))
        seq.append((8, b'\0' * 496))
        for i, (ident, body) in enumerate(seq):
            out[base + i] = udf_tag(ident, body, base + i)
    vds(UDF_MVDS)
    vds(UDF_RVDS)

    # integrity: closed, with the file and directory counts
    impl = regid('*AC3EXT RESUB_BUILD') + struct.pack('<IIHHH', len(files), len(dirs), 0x0102, 0x0102, 0x0102)
    lvid = (udf_time(t) + struct.pack('<I', 1) + b'\0' * 8 + struct.pack('<Q', uid[0]) + b'\0' * 24
            + struct.pack('<IIII', 1, len(impl), 0, plen) + impl)
    out[UDF_LVID] = udf_tag(9, lvid, UDF_LVID)
    out[UDF_LVID + 1] = udf_tag(8, b'\0' * 496, UDF_LVID + 1)

    # anchor
    avdp = struct.pack('<IIII', 16 * SECTOR, UDF_MVDS, 16 * SECTOR, UDF_RVDS) + b'\0' * 480
    out[UDF_ANCHOR] = udf_tag(2, avdp, UDF_ANCHOR)
    return out


def write_disc_image(folder, out_base, elf, log=print, progress=None):
    t = datetime.datetime.now().replace(microsecond=0)
    root, skipped = collect(folder, elf, log)
    for s in skipped:
        log(f'image: left out {s} (not a disc file, or not an ISO9660 8.3 name)')
    dirs = [root] + [k for k in root.children if k.is_dir]   # (one level: LANG, MUSIC)
    parent_of = {id(root): root}
    for d in dirs[1:]:
        parent_of[id(d)] = root

    # ISO9660 layout: path tables and directories after the UDF anchor,
    # then the files (small ones first, DISC1.BIN last) from FIRST_FILE_LBA
    path_table_size = 10 + sum(8 + len(d.name) + (len(d.name) & 1) for d in dirs[1:])
    lba = ISO_META
    l_table, m_table = lba, lba + sectors(path_table_size)
    lba = m_table + sectors(path_table_size)
    for d in dirs:   # sizes first (records only depend on names), then places
        d.size = sectors(len(directory_bytes(d, parent_of[id(d)], t))) * SECTOR
    # DVD-sized: a root directory over one sector. PCSX2 takes an image with
    # a 2048-byte root directory for a CD and then reads a DVD wrongly;
    # DVD mastering tools write bigger ones.
    data_sectors = sum(max(1, sectors(f.size)) for d in dirs for f in d.children if not f.is_dir)
    if FIRST_FILE_LBA + data_sectors > CD_SECTORS:
        root.size = max(root.size, 2 * SECTOR)
    for d in dirs:
        d.lba = lba
        lba += d.size // SECTOR
    if max(len(directory_bytes(d, parent_of[id(d)], t)) for d in dirs) > SECTOR:
        raise SystemExit('error: a directory has too many entries for the BIOS (one sector)')
    udf_part = lba
    files = [k for d in dirs for k in d.children if not k.is_dir]
    files.sort(key=lambda f: (f.name == 'DISC1.BIN', f.name != 'SYSTEM.CNF', f.name != BOOT_ID, f.size))
    lba = FIRST_FILE_LBA
    for f in files:
        f.lba = lba
        lba += max(1, sectors(f.size))
    total = lba
    if total * SECTOR >= 4 << 30:
        raise SystemExit('error: over 4 GB: does not fit a single-layer DVD')

    # path tables (L little-endian, M big-endian): the root, then its subdirectories
    def path_table(fmt):
        out = struct.pack('<BB', 1, 0) + struct.pack(fmt + 'I', root.lba) + struct.pack(fmt + 'H', 1) + b'\0\0'
        for d in sorted(dirs[1:], key=lambda d: d.name):
            ident = d.name.encode()
            out += struct.pack('<BB', len(ident), 0) + struct.pack(fmt + 'I', d.lba) + struct.pack(fmt + 'H', 1) \
                + ident + b'\0' * (len(ident) & 1)
        return out

    def text(s, n):
        return s.upper().encode('ascii')[:n].ljust(n, b' ')

    pvd = (b'\x01CD001\x01\0' + text('PLAYSTATION', 32) + text(VOLUME_ID, 32) + b'\0' * 8 + both32(total)
           + b'\0' * 32 + both16(1) + both16(1) + both16(SECTOR) + both32(path_table_size)
           + struct.pack('<I', l_table) + b'\0' * 4 + struct.pack('>I', m_table) + b'\0' * 4
           + dir_record(b'\0', root.lba, root.size, True, t)
           + text('', 128) + text('', 128) + text('AC3EXT RESUB_BUILD', 128) + text('AC3EXT RE-SUBLIMATION', 128)
           + text('', 37) + text('', 37) + text('', 37)
           + vol_date(t) + vol_date(t) + b'0' * 16 + b'\0' + vol_date(t) + b'\x01\0')

    # every metadata sector, then the files streamed around them
    fixed = {16: pvd, 17: b'\xFFCD001\x01', l_table: path_table('<'), m_table: path_table('>')}
    for d in dirs:
        fixed[d.lba] = directory_bytes(d, parent_of[id(d)], t)
    for k, v in udf_structures(root, dirs, files, total, t, udf_part).items():
        assert k not in fixed
        fixed[k] = v
    for f in files:
        if f.data is not None:
            fixed[f.lba] = f.data or b'\0'

    bin_path, cue_path = out_base + '.bin', out_base + '.cue'
    zero = b'\0' * SECTOR
    with open(bin_path + '.tmp', 'wb') as out:
        def pad_to(lba):
            n = lba - out.tell() // SECTOR
            assert n >= 0, 'overlap'
            while n:
                k = min(n, 4096)
                out.write(zero * k)
                n -= k
        for lba in sorted(fixed):
            pad_to(lba)
            data = fixed[lba]
            out.write(data + b'\0' * ((-len(data)) % SECTOR))
            if lba >= FIRST_FILE_LBA:
                break
        for f in files:
            if out.tell() // SECTOR > f.lba:
                continue   # (written above)
            pad_to(f.lba)
            if f.data is not None:
                out.write(f.data + b'\0' * ((-len(f.data)) % SECTOR if f.data else SECTOR))
                continue
            with open(f.path, 'rb') as src:
                left = f.size
                while left:
                    chunk = src.read(min(left, 8 << 20))
                    if not chunk:
                        raise SystemExit(f'error: {f.path} shrank while it was copied')
                    out.write(chunk)
                    left -= len(chunk)
                    if progress:
                        progress(100 * out.tell() // (total * SECTOR))
            out.write(b'\0' * ((-f.size) % SECTOR if f.size else SECTOR))
        assert out.tell() == total * SECTOR, (out.tell(), total * SECTOR)
    os.replace(bin_path + '.tmp', bin_path)
    with open(cue_path, 'w', newline='\r\n') as c:
        c.write(f'FILE "{os.path.basename(bin_path)}" BINARY\n  TRACK 01 MODE1/2048\n    INDEX 01 00:00:00\n')
    log(f'image: {os.path.basename(bin_path)} + .cue, {total} sectors ({total * SECTOR / 1e9:.2f} GB), '
        f'{len(files)} files, ISO9660 + UDF 1.02, boots {BOOT_ID}')
    return bin_path, cue_path


def read_back(bin_path):
    """A small reader for checking an image: {path: (lba, size)} of every file."""
    with open(bin_path, 'rb') as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        assert pvd[1:6] == b'CD001', 'no ISO9660 volume'
        root = pvd[156:190]
        out = {}

        def walk(lba, size, prefix):
            f.seek(lba * SECTOR)
            data = f.read(size)
            i = 0
            while i < len(data):
                n = data[i]
                if n == 0:
                    i = (i // SECTOR + 1) * SECTOR
                    continue
                rec = data[i:i + n]
                ext, sz, flags, ln = struct.unpack_from('<I', rec, 2)[0], struct.unpack_from('<I', rec, 10)[0], rec[25], rec[32]
                ident = rec[33:33 + ln]
                if ident not in (b'\0', b'\1'):
                    name = ident.decode().split(';')[0]
                    if flags & 2:
                        walk(ext, sz, prefix + name + '/')
                    else:
                        out[prefix + name] = (ext, sz)
                i += n

        walk(struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0], '')
        return out
