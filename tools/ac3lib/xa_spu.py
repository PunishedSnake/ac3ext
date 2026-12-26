"""XA audio repacked as SPU ADPCM, in place, for the PS2's sound chip.

XA audio (the game's music and radio voices) and the SPU's own sample
format are the same ADPCM: 28 samples a unit, a shift and one of the same
filters (k0, k1 = 0/0, 60/0, 115/-52, 98/-55), 4-bit samples. Only the
layout differs. An XA sector holds 18 sound groups of 128 bytes, each with
8 units whose parameters sit in a header and whose 4-bit samples are
interleaved four units to a 32-bit word (stereo: even units left, odd
right). An SPU ADPCM block is 16 bytes: shift/filter, flags, then the 28
samples two to a byte.

So the 2304 audio bytes of a 4-bit XA sector become exactly 144 SPU blocks
(2304 bytes) with no loss: stereo as 72 left blocks then 72 right, mono as
144 in time order. The SPU2 then plays the stream with two voices at the
stream's own rate (game/platform/ps2/spu2.c, "XA on SPU2 voices"): no decoding and no
resampling on the EE, and one conversion (the SPU2's own interpolation)
instead of two. The game's own model of its sound still decodes the
sectors (it reads that output back for the radio waveform), from either
layout with the same result.

Marking: bit 7 of the subheader's coding byte (reserved, 0 on the disc)
says "repacked". 8-bit XA is left alone (it has no SPU form); the runtime
plays it the old way. The Form 2 EDC of a repacked sector is cleared (0
means "none").
"""

import os

SECTOR = 2352
AUDIO_AT = 24           # sync 12, header 4, subheader 8
AUDIO_BYTES = 2304
REPACKED = 0x80         # in the coding byte


def _is_xa_audio(sec):
    if sec[0:12] != b'\x00' + b'\xff' * 10 + b'\x00' or sec[15] != 2:
        return False
    sub = sec[18]
    return (sub & 0x04) and not (sub & 0x08)


def repack_audio(audio, stereo):
    """2304 XA audio bytes (4-bit) -> 2304 bytes of SPU ADPCM blocks."""
    blocks = ([], []) if stereo else ([],)
    for g in range(18):
        grp = audio[g * 128:(g + 1) * 128]
        params, data = grp[4:12], grp[16:128]
        for u in range(8):
            col = data[u >> 1::4]                       # 28 bytes, this unit's samples
            if u & 1:
                nib = bytes(b >> 4 for b in col)
            else:
                nib = bytes(b & 15 for b in col)
            body = bytes(nib[2 * j] | nib[2 * j + 1] << 4 for j in range(14))
            blocks[(u & 1) if stereo else 0].append(bytes((params[u] & 0x3F, 0)) + body)
    return b''.join(b''.join(ch) for ch in blocks)


def _np_repack(audio_rows, stereo):
    """numpy version over many sectors at once: (n, 2304) uint8 -> (n, 2304)."""
    import numpy as np
    n = audio_rows.shape[0]
    grp = audio_rows.reshape(n, 18, 128)
    params = grp[:, :, 4:12]                             # (n, 18, 8)
    data = grp[:, :, 16:].reshape(n, 18, 28, 4)          # (n, 18, k, word byte)
    units = np.empty((n, 18, 8, 28), np.uint8)
    for u in range(8):
        b = data[:, :, :, u >> 1]
        units[:, :, u, :] = (b >> 4) if (u & 1) else (b & 15)
    body = units[..., 0::2] | (units[..., 1::2] << 4)    # (n, 18, 8, 14)
    blk = np.zeros((n, 18, 8, 16), np.uint8)
    blk[..., 0] = params & 0x3F
    blk[..., 2:] = body
    if stereo:
        left = blk[:, :, 0::2, :].reshape(n, 72, 16)
        right = blk[:, :, 1::2, :].reshape(n, 72, 16)
        return np.concatenate([left, right], axis=1).reshape(n, AUDIO_BYTES)
    return blk.reshape(n, AUDIO_BYTES)


def repack_image(path, log=print, at=0, total=None):
    """Repacks every 4-bit XA audio sector of a raw BIN image in place (at,
    total: of total sectors from this byte on). Returns (repacked, skipped 8-bit)."""
    if total is None:
        total = (os.path.getsize(path) - at) // SECTOR
    done = eight = 0
    try:
        import numpy as np
    except ImportError:
        np = None
    chunk = 4096
    with open(path, 'r+b') as f:
        for first in range(0, total, chunk):
            f.seek(at + first * SECTOR)
            buf = bytearray(f.read(min(chunk, total - first) * SECTOR))
            n = len(buf) // SECTOR
            todo = {0: [], 1: []}
            for i in range(n):
                sec = memoryview(buf)[i * SECTOR:(i + 1) * SECTOR]
                if not _is_xa_audio(sec):
                    continue
                coding = sec[19]
                if coding & REPACKED:
                    continue
                if (coding >> 4 & 3) != 0:
                    eight += 1
                    continue
                todo[1 if (coding & 3) == 1 else 0].append(i)
            changed = False
            for stereo, rows in todo.items():
                if not rows:
                    continue
                if np is not None:
                    arr = np.frombuffer(bytes(buf), np.uint8).reshape(n, SECTOR)
                    out = _np_repack(arr[rows, AUDIO_AT:AUDIO_AT + AUDIO_BYTES].copy(), stereo)
                    for j, i in enumerate(rows):
                        buf[i * SECTOR + AUDIO_AT:i * SECTOR + AUDIO_AT + AUDIO_BYTES] = out[j].tobytes()
                else:
                    for i in rows:
                        a = i * SECTOR + AUDIO_AT
                        buf[a:a + AUDIO_BYTES] = repack_audio(bytes(buf[a:a + AUDIO_BYTES]), stereo)
                for i in rows:
                    s = i * SECTOR
                    buf[s + 19] |= REPACKED
                    buf[s + 23] |= REPACKED                # the subheader's copy
                    buf[s + 2348:s + 2352] = b'\0\0\0\0'   # Form 2 EDC: none
                done += len(rows)
                changed = True
            if changed:
                f.seek(at + first * SECTOR)
                f.write(buf)
            if log and first % (chunk * 16) == 0:
                log(f'\r  XA -> SPU ADPCM: {first * 100 // max(total, 1):3d}%')
    if log:
        log(f'\r  XA -> SPU ADPCM: 100% ({done} sectors repacked, {eight} 8-bit sectors left as XA)\n')
    return done, eight


# ---- reference decoders (tests) -------------------------------------------------

K0 = (0, 60, 115, 98)
K1 = (0, 0, -52, -55)


def _clamp(v):
    return -32768 if v < -32768 else 32767 if v > 32767 else v


def decode_xa(audio, stereo, hist):
    """The runtime's XA decode (game/platform/cd.c): per-channel sample lists."""
    out = ([], []) if stereo else ([],)
    for g in range(18):
        grp = audio[g * 128:(g + 1) * 128]
        for u in range(8):
            p = grp[4 + u]
            shift, filt = p & 15, p >> 4 & 3
            ch = (u & 1) if stereo else 0
            h = hist[ch]
            for k in range(28):
                b = grp[16 + k * 4 + (u >> 1)]
                nib = (b >> 4) if (u & 1) else (b & 15)
                s = ((nib << 12) ^ 0x8000) - 0x8000
                v = _clamp((s >> shift) + ((K0[filt] * h[0] + K1[filt] * h[1] + 32) >> 6))
                h[1], h[0] = h[0], v
                out[ch].append(v)
    return out


def decode_spu(blocks, stereo, hist):
    """The same samples from the repacked blocks (as cd.c and the SPU2 read them)."""
    out = ([], []) if stereo else ([],)
    per = 72 if stereo else 144
    for ch in range(2 if stereo else 1):
        h = hist[ch]
        for b in range(per):
            blk = blocks[(ch * per + b) * 16:(ch * per + b + 1) * 16]
            shift, filt = blk[0] & 15, blk[0] >> 4 & 7
            for k in range(28):
                byte = blk[2 + k // 2]
                nib = (byte >> 4) if (k & 1) else (byte & 15)
                s = ((nib << 12) ^ 0x8000) - 0x8000
                v = _clamp((s >> shift) + ((K0[filt] * h[0] + K1[filt] * h[1] + 32) >> 6))
                h[1], h[0] = h[0], v
                out[ch].append(v)
    return out
