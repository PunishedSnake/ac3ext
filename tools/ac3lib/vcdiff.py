"""Applies xdelta3 patches (VCDIFF, RFC 3284) without the xdelta3 program.

    apply(patch, source, out) -> bool     False: not a patch for this source
    target_name(patch) -> str             the output name stored in the patch
    description(patch) -> str             the text Delta Patcher stores instead

Covers what xdelta3 3.x writes: the default code table, the xdelta3 header
extensions (application header, a per-window Adler-32 of the output), and
its secondary compression of the sections (LZMA, which Python's lzma module
reads; DJW and FGK are not supported). Every window's Adler-32 is checked, as
xdelta3 does: that is what rejects a patch applied to the wrong disc.
"""
import base64
import binascii
import lzma
import mmap
import os
import zlib

MAGIC = b'\xd6\xc3\xc4'
# header indicator
VCD_SECONDARY, VCD_CODETABLE, VCD_APPHEADER = 1, 2, 4
# window indicator
VCD_SOURCE, VCD_TARGET, VCD_ADLER32 = 1, 2, 4
# delta indicator
VCD_DATACOMP, VCD_INSTCOMP, VCD_ADDRCOMP = 1, 2, 4
SECONDARY = {1: 'djw', 2: 'lzma', 16: 'fgk'}
NOOP, RUN, ADD, COPY = 0, 1, 2, 3
S_NEAR, S_SAME = 4, 3


class PatchError(Exception):
    pass


last_error = ''   # why the last apply() returned False
last_window = 0   # windows decoded before that (0: the first window failed, as for the other disc's patch)


def _code_table():
    """RFC 3284's default code table: 256 entries of (type1, size1, mode1, type2, size2, mode2)."""
    t = [(RUN, 0, 0, NOOP, 0, 0)]
    t += [(ADD, s, 0, NOOP, 0, 0) for s in range(0, 18)]
    for m in range(9):
        t.append((COPY, 0, m, NOOP, 0, 0))
        t += [(COPY, s, m, NOOP, 0, 0) for s in range(4, 19)]
    for m in range(6):
        t += [(ADD, a, 0, COPY, c, m) for a in range(1, 5) for c in range(4, 7)]
    for m in range(6, 9):
        t += [(ADD, a, 0, COPY, 4, m) for a in range(1, 5)]
    t += [(COPY, 4, m, ADD, 1, 0) for m in range(9)]
    assert len(t) == 256
    return t


CODE_TABLE = _code_table()


class _Reader:
    def __init__(self, data, pos=0):
        self.d, self.p = data, pos

    def byte(self):
        if self.p >= len(self.d):
            raise PatchError('truncated patch')
        b = self.d[self.p]
        self.p += 1
        return b

    def varint(self):
        v = 0
        while True:
            b = self.byte()
            v = (v << 7) | (b & 0x7F)
            if not b & 0x80:
                return v

    def take(self, n):
        if self.p + n > len(self.d):
            raise PatchError('truncated patch')
        out = self.d[self.p:self.p + n]
        self.p += n
        return out


def _header(r):
    if bytes(r.take(3)) != MAGIC:
        raise PatchError('not a VCDIFF / xdelta3 patch')
    r.byte()   # version
    ind = r.byte()
    secondary = None
    app = b''
    if ind & VCD_SECONDARY:
        sid = r.byte()
        secondary = SECONDARY.get(sid, f'id {sid}')
    if ind & VCD_CODETABLE:
        raise PatchError('patch uses its own code table (not supported)')
    if ind & VCD_APPHEADER:
        app = bytes(r.take(r.varint()))
    return secondary, app


def _app_header(patch):
    try:
        with open(patch, 'rb') as f:
            head = f.read(65536)
        _, app = _header(_Reader(head))
    except (OSError, PatchError):
        return b''
    return bytes(app)


def target_name(patch):
    """xdelta3's application header is "output/enc/source/enc"; '' if none
    (or if it holds a Delta Patcher description instead: see description)."""
    app = _app_header(patch)
    if app.startswith(b'^*'):
        return ''
    return app.decode('latin-1').split('/')[0]


def description(patch):
    """Delta Patcher (the Windows tool most fan patches are made with) puts
    "^*" and the patch's description in base64 where xdelta3 keeps the file
    names; '' for other patches."""
    app = _app_header(patch)
    if not app.startswith(b'^*'):
        return ''
    try:
        return base64.b64decode(app[2:], validate=False).decode('utf-8', 'replace')
    except (ValueError, binascii.Error):
        return ''


def _section(data, compressed, secondary, stream):
    if not compressed:
        return data
    if secondary != 'lzma':
        raise PatchError(f'secondary compression {secondary} is not supported (use xdelta3)')
    r = _Reader(data)
    size = r.varint()
    # xdelta3 runs one xz stream per section kind (data, instructions,
    # addresses) through the whole patch, flushed at the end of each window
    try:
        out = stream.decompress(bytes(data[r.p:]))
    except lzma.LZMAError as e:
        raise PatchError(f'bad compressed section: {e}')
    if len(out) != size:
        raise PatchError('bad compressed section')
    return out


def _decode_window(r, secondary, streams, src, out_so_far):
    wind = r.byte()
    src_len = src_pos = 0
    if wind & (VCD_SOURCE | VCD_TARGET):
        src_len, src_pos = r.varint(), r.varint()
        if wind & VCD_SOURCE:
            if src is None or src_pos + src_len > len(src):
                raise PatchError('the source is too short for this patch')
            segment = src[src_pos:src_pos + src_len]
        else:
            if src_pos + src_len > len(out_so_far):
                raise PatchError('bad target window reference')
            segment = bytes(out_so_far[src_pos:src_pos + src_len])
    else:
        segment = b''
    r.varint()   # length of the delta encoding
    tlen = r.varint()
    dind = r.byte()
    ldata, linst, laddr = r.varint(), r.varint(), r.varint()
    cksum = int.from_bytes(r.take(4), 'big') if wind & VCD_ADLER32 else None
    data = _section(r.take(ldata), dind & VCD_DATACOMP, secondary, streams[0])
    inst = _section(r.take(linst), dind & VCD_INSTCOMP, secondary, streams[1])
    addr = _section(r.take(laddr), dind & VCD_ADDRCOMP, secondary, streams[2])

    out = bytearray()
    dp = 0
    ir, ar = _Reader(inst), _Reader(addr)
    near = [0] * S_NEAR
    same = [0] * (S_SAME * 256)
    next_slot = 0
    table = CODE_TABLE
    while ir.p < len(inst):
        e = table[ir.byte()]
        for typ, size, mode in ((e[0], e[1], e[2]), (e[3], e[4], e[5])):
            if typ == NOOP:
                continue
            if size == 0:
                size = ir.varint()
            if typ == ADD:
                out += data[dp:dp + size]
                dp += size
            elif typ == RUN:
                out += bytes(data[dp:dp + 1]) * size
                dp += 1
            else:
                here = src_len + len(out)
                if mode == 0:
                    a = ar.varint()
                elif mode == 1:
                    a = here - ar.varint()
                elif mode < 2 + S_NEAR:
                    a = near[mode - 2] + ar.varint()
                else:
                    a = same[(mode - 2 - S_NEAR) * 256 + ar.byte()]
                near[next_slot] = a
                next_slot = (next_slot + 1) % S_NEAR
                same[a % (S_SAME * 256)] = a
                if a + size <= src_len:
                    out += segment[a:a + size]
                else:
                    if a < src_len:   # straddles the source and the target
                        k = src_len - a
                        out += segment[a:]
                        size -= k
                        a = src_len
                    t = a - src_len
                    if t + size <= len(out):
                        out += out[t:t + size]
                    else:   # overlapping: repeats the last (len - t) bytes
                        period = out[t:]
                        if not period:
                            raise PatchError('bad copy address')
                        reps = size // len(period) + 1
                        out += (period * reps)[:size]
    if len(out) != tlen or dp != len(data):
        raise PatchError('window does not decode to its length')
    if cksum is not None and zlib.adler32(out) != cksum:
        raise PatchError('checksum mismatch: not a patch for this source')
    return out


def apply(patch, source, out, progress=None):
    """Writes out from source + patch; False (and no out) when the patch does
    not fit this source. Raises PatchError for a patch it cannot read."""
    with open(patch, 'rb') as f:
        pdata = f.read()
    r = _Reader(memoryview(pdata))
    secondary, _ = _header(r)
    streams = [lzma.LZMADecompressor(lzma.FORMAT_XZ) for _ in range(3)]
    tmp = out + '.part'
    ok = False
    global last_error, last_window
    last_window = 0
    with open(source, 'rb') as sf:
        size = os.fstat(sf.fileno()).st_size
        mm = mmap.mmap(sf.fileno(), 0, access=mmap.ACCESS_READ) if size else None
        # (a view: a window's source segment, up to ~73 MB, is not copied)
        src = memoryview(mm) if mm is not None else b''
        try:
            with open(tmp, 'w+b') as of:
                written = 0
                while r.p < len(pdata):
                    try:
                        w = _decode_window(r, secondary, streams, src, _OutView(of, written))
                    except PatchError as e:
                        if 'not supported' in str(e) or 'not a VCDIFF' in str(e):
                            raise
                        last_error = f'{e} (window {last_window + 1}, patch byte {r.p})'
                        return False
                    of.write(w)
                    written += len(w)
                    last_window += 1
                    if progress:
                        progress(r.p * 100 // len(pdata))
            ok = True
        finally:
            if mm is not None:
                try:
                    src.release()
                    mm.close()
                except BufferError:   # (a view still held: closed when it goes)
                    pass
            if not ok and os.path.exists(tmp):
                os.remove(tmp)
    os.replace(tmp, out)
    return True


class _OutView:
    """Earlier output, for VCD_TARGET windows (xdelta3 does not write them,
    but the format allows it)."""

    def __init__(self, f, n):
        self.f, self.n = f, n

    def __len__(self):
        return self.n

    def __getitem__(self, s):
        pos = self.f.tell()
        self.f.seek(s.start)
        b = self.f.read(s.stop - s.start)
        self.f.seek(pos)
        return b
