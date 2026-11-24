#!/usr/bin/env python3
"""Namco 'Ulz' decompressor (Ace Combat 3 ACE3.BIN: dispatcher 0x800AFD08, v0 0x800AFD40, v1 0x800AFDE4, v2 0x800AFE90).

Header (little endian):
  +0x00  'Ulz\\x1a'
  +0x04  u32: low 24 bits = decompressed size, top byte = flags/version
  +0x08  u32: low 24 bits = offset of literal byte stream, top byte = n (distance bits)
  +0x0C  u32: low 24 bits = offset of u16 back-reference stream
  +0x10  u32 flag words, MSB first: 1 = literal byte, 0 = back-reference
Back-reference u16 v: distance = (v & ((1<<n)-1)) + 1, length = (v >> n) + 3
"""
import struct

MAGIC = b'Ulz\x1a'


def header(buf, off=0):
    if buf[off:off + 4] != MAGIC:
        raise ValueError('not Ulz')
    w4, w8, wc = struct.unpack_from('<III', buf, off + 4)
    return dict(size=w4 & 0xFFFFFF, version=w4 >> 24, lit=w8 & 0xFFFFFF,
                nbits=w8 >> 24, ref=wc & 0xFFFFFF)


def _sentinel_flags(buf, p):
    """v0/v1 flag stream: MSB first, lowest set bit is a sentinel, zero word ends."""
    while True:
        w = struct.unpack_from('<I', buf, p)[0]
        p += 4
        if w == 0:
            return p
        while True:
            bit = w & 0x80000000
            w = (w << 1) & 0xFFFFFFFF
            if w == 0:
                break
            yield bit


def _decompress_sentinel(buf, off, h, unit):
    n = h['nbits'] if unit == 1 else h['nbits'] - 1
    mask = (1 << n) - 1
    lit = off + h['lit']
    ref = off + h['ref']
    out = bytearray()
    gen = _sentinel_flags(buf, off + 0x10)
    for bit in gen:
        if bit:
            out += buf[lit:lit + unit]
            lit += unit
        else:
            v = struct.unpack_from('<H', buf, ref)[0]
            ref += 2
            if unit == 1:
                dist, length = (v & mask) + 1, (v >> n) + 3
            else:
                dist, length = ((v & mask) << 1) + 2, ((v >> n) + 2) * 2
            src = len(out) - dist
            if src < 0:
                raise ValueError('back-reference before start of output')
            for k in range(length):
                out.append(out[src + k])
    return bytes(out), dict(h, end_lit=lit - off, end_ref=ref - off, end_flags=0)


def decompress(buf, off=0):
    h = header(buf, off)
    if h['version'] in (0, 1):
        return _decompress_sentinel(buf, off, h, 1 if h['version'] == 0 else 2)
    if h['version'] != 2:
        raise ValueError('unknown Ulz version %d' % h['version'])
    size, n = h['size'], h['nbits']
    mask = (1 << n) - 1
    lit = off + h['lit']
    ref = off + h['ref']
    flagp = off + 0x10
    out = bytearray()
    bits = 0
    word = 0
    while len(out) < size:
        if bits == 0:
            word = struct.unpack_from('<I', buf, flagp)[0]
            flagp += 4
            bits = 32
        bit = word & 0x80000000
        word = (word << 1) & 0xFFFFFFFF
        bits -= 1
        if bit:
            out.append(buf[lit])
            lit += 1
        else:
            v = struct.unpack_from('<H', buf, ref)[0]
            ref += 2
            dist = (v & mask) + 1
            length = (v >> n) + 3
            src = len(out) - dist
            if src < 0:
                raise ValueError('back-reference before start of output')
            for k in range(length):
                out.append(out[src + k])
    # the original copies whole matches, so the output may overrun by a few bytes
    return bytes(out[:size]), dict(h, end_lit=lit - off, end_ref=ref - off,
                                     end_flags=flagp - off)
