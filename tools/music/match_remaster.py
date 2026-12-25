#!/usr/bin/env python3
"""Find the 2024 remastered soundtrack's songs in your AC3 disc image and
prepare them for AC3ext.

    python3 tools/music/match_remaster.py GAMEDIR/DISC1.BIN OST_DIR_OR_ZIP -o GAMEDIR

The game's music is XA audio: a few interleaved disc channels (every 8th
sector), each holding several songs back to back. This tool decodes every
music channel of the disc image, fingerprints it, finds where each remastered
track sits in it (band-energy onset correlation, then sample-accurate
waveform alignment), and writes into GAMEDIR:

    MUSIC/Tnn.PCM   the matched remastered tracks, 48 kHz 16-bit stereo
    MUSIC/MAP.TXT   one line per match: which disc channel and sector range
                    the track replaces, and where it starts

At run time AC3ext plays the remastered audio in place of each matched XA
sector, at the same position, so the game's timing, seeks and loops stay
exactly as on the disc. Unmatched audio (radio voices, songs not in the
package) plays from the disc as before.

Everything is derived from your own files and stays in your game folder; it
is never part of the AC3ext repository. Needs numpy and ffmpeg (on PATH, or
the imageio-ffmpeg package); a C compiler makes the disc decoding faster.
"""
import argparse
import json
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from ac3lib.disc import Disc            # noqa: E402
from ac3lib.packs import sph_entries    # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
SECTOR = 2352
XA_RATE = 37800
FRAMES_PER_SECTOR = 2016          # stereo 4-bit XA at 37.8 kHz
HOP = 1512                        # 40 ms feature frames (37800 / 25)
OUT_RATE = 48000
MIN_SCORE = 0.45                  # onset correlation needed to consider a match
MIN_WAVE = 0.3                    # waveform correlation needed to accept it
WHOLE = 0.6                       # a match that shares less of the track is held against the others


def build_xa_dump(tmp):
    """xa_dump.c compiled, or None without a C compiler (then the numpy
    decoder below is used: the same filter in floating point, close enough
    for matching; the music you hear comes from the remaster files)."""
    exe = os.path.join(tmp, 'xa_dump.exe' if os.name == 'nt' else 'xa_dump')
    for cc in [os.environ.get('CC')] + ['cc', 'gcc', 'clang']:
        if not cc or not shutil.which(cc):
            continue
        r = subprocess.run([cc, '-O2', '-o', exe, os.path.join(HERE, 'xa_dump.c')], capture_output=True)
        if r.returncode == 0:
            return exe
    print('no C compiler: decoding the disc audio with numpy')
    return None


def find_ffmpeg():
    """ffmpeg from AC3_FFMPEG, PATH, or the imageio-ffmpeg package."""
    exe = os.environ.get('AC3_FFMPEG') or shutil.which('ffmpeg')
    if exe:
        return exe
    try:
        import imageio_ffmpeg
        return imageio_ffmpeg.get_ffmpeg_exe()
    except Exception:
        return None


FFMPEG = None
XA_K0, XA_K1 = np.array([0, 60, 115, 98]) / 64.0, np.array([0, 0, -52, -55]) / 64.0


def xa_decode_numpy(image, file, channel, first, last, stride):
    """Stereo 4-bit XA of one disc channel as an (n, 2) float array in
    int16 units: xa_dump's decoder, vectorised. Within each 28-sample unit
    the filter runs over all units at once; the history carried from unit
    to unit is a linear recurrence, solved with a prefix scan."""
    img = np.memmap(image, dtype=np.uint8, mode='r')
    lbas = np.arange(first, last + 1, stride)
    lbas = lbas[(lbas + 1) * SECTOR <= len(img)]
    sec = img[:len(img) // SECTOR * SECTOR].reshape(-1, SECTOR)[lbas]
    sh = sec[:, 16:20]
    sec = sec[(sh[:, 0] == file) & (sh[:, 1] == channel) & ((sh[:, 2] & 4) != 0) & ((sh[:, 2] & 8) == 0)]
    if not len(sec):
        return np.zeros((0, 2))
    groups = sec[:, 24:24 + 18 * 128].reshape(len(sec), 18, 128)
    params = groups[:, :, 4:12].astype(np.int64)               # (S, 18, 8 units)
    data = groups[:, :, 16:].reshape(len(sec), 18, 28, 4)       # (S, 18, k, byte)
    out = []
    for ch in (0, 1):
        units = np.arange(ch, 8, 2)                              # this channel's units
        nib = np.stack([(data[:, :, :, u >> 1] >> (4 * (u & 1))) & 15 for u in units], axis=2)  # S,18,4,28
        p = params[:, :, units]
        shift, filt = p & 15, (p >> 4) & 3
        x = (((nib.astype(np.int64) << 12) ^ 0x8000) - 0x8000) >> shift[..., None]  # int16 sign
        x = np.ascontiguousarray(x.reshape(-1, 28).T, dtype=np.float64)   # (28, units): rows contiguous
        a, b = XA_K0[filt.reshape(-1)], XA_K1[filt.reshape(-1)]
        n = x.shape[1]
        P, Ha, Hb = np.empty((28, n)), np.empty((28, n)), np.empty((28, n))
        p1 = p2 = np.zeros(n)
        a1, a2, b1, b2 = np.ones(n), np.zeros(n), np.zeros(n), np.ones(n)   # responses to h0, h1
        for k in range(28):
            np.multiply(a, p1, out=P[k]); P[k] += x[k]; P[k] += b * p2
            np.multiply(a, a1, out=Ha[k]); Ha[k] += b * a2
            np.multiply(a, b1, out=Hb[k]); Hb[k] += b * b2
            p1, p2 = P[k], p1
            a1, a2 = Ha[k], a1
            b1, b2 = Hb[k], b1
        # s(i+1) = A(i) s(i) + c(i), s = (h0, h1); scan from s(0) = 0
        a00, a01, a10, a11 = Ha[27].copy(), Hb[27].copy(), Ha[26].copy(), Hb[26].copy()
        c0, c1 = P[27].copy(), P[26].copy()
        d = 1
        while d < n:   # (A, c)[i] <- (A, c)[i] after (A, c)[i - d]
            q00, q01, q10, q11, e0, e1 = a00[:-d], a01[:-d], a10[:-d], a11[:-d], c0[:-d], c1[:-d]
            r00, r01, r10, r11 = a00[d:], a01[d:], a10[d:], a11[d:]
            n0, n1 = r00 * e0 + r01 * e1 + c0[d:], r10 * e0 + r11 * e1 + c1[d:]
            m00, m01 = r00 * q00 + r01 * q10, r00 * q01 + r01 * q11
            m10, m11 = r10 * q00 + r11 * q10, r10 * q01 + r11 * q11
            c0[d:], c1[d:], a00[d:], a01[d:], a10[d:], a11[d:] = n0, n1, m00, m01, m10, m11
            d *= 2
        h0, h1 = np.concatenate([[0.0], c0[:-1]]), np.concatenate([[0.0], c1[:-1]])
        v = P + Ha * h0 + Hb * h1
        out.append(np.clip(v.T, -32768, 32767).reshape(-1))
    return np.stack(out, -1)


def songs(image):
    """The game's own songs: ACE.SPH streams whose first sector is stereo XA
    in the channel the entry names (field = channel * 8). Each runs from its
    LBA over sectors * 8 disc sectors (its channel's share of them). A
    remastered track covers the whole song it was found in, however long
    the game's version is. [] when the image has no ACE.SPH."""
    try:
        d = Disc(image)
        spb = d.extent('ACE.SPB')[0]
        entries = sph_entries(d.read('ACE.SPH'))['entries']
    except (ValueError, KeyError, OSError):
        return []
    out = []
    for e in entries:
        if not e['here'] or not e['sectors']:
            continue
        lba = spb + e['offset']
        for k in range(16):                        # (its channel's first sector: within the interleave)
            sh = d.raw(lba + k)[16:20]
            if sh[1] == e['field'] >> 3 and sh[2] & 4 and not sh[2] & 8 and sh[3] in (1, 5):
                out.append(dict(file=sh[0], channel=sh[1], first=lba + k, end=lba + e['sectors'] * 8,
                                rate=18900 if sh[3] == 5 else XA_RATE, index=e['index']))
                break
    return out


def music_segments(image):
    """Runs of stereo 37.8 kHz XA sectors per (file, channel)."""
    img = np.memmap(image, dtype=np.uint8, mode='r')
    n = len(img) // SECTOR
    sub = np.array(img[:n * SECTOR].reshape(n, SECTOR)[:, 16:20])
    # stereo 4-bit XA at 37.8 kHz (coding 01h) or 18.9 kHz (05h)
    audio = ((sub[:, 2] & 4) != 0) & ((sub[:, 2] & 8) == 0) & ((sub[:, 3] == 1) | (sub[:, 3] == 5))
    # (the AppenDisc's film is in there repacked already, its sound is no song:
    # only a disc whose own audio is repacked cannot be read any more)
    repacked = ((sub[:, 2] & 4) != 0) & ((sub[:, 3] & 0x80) != 0)
    if np.count_nonzero(repacked) > np.count_nonzero(audio):
        raise SystemExit('this disc image has its XA repacked for SPU2 (tools/ac3lib/xa_spu.py): '
                         'match the music against the original disc image (resub_build.py does this '
                         'before it repacks)')
    segs = []
    idx = np.nonzero(audio)[0]
    # Streams are told apart by file and channel, and by interleave phase:
    # disc 2's songs all use channel 255, eight of them interleaved sector by
    # sector, so the sector position modulo 8 separates them.
    keys = ((idx.astype(np.int64) % 8) << 24) | (sub[idx, 3].astype(np.int64) << 16) | \
           (sub[idx, 0].astype(np.int64) << 8) | sub[idx, 1]
    for key in np.unique(keys):
        lbas = idx[keys == key]
        for run in np.split(lbas, np.nonzero(np.diff(lbas) > 64)[0] + 1):
            if len(run) >= 100:            # shorter runs are jingles
                d = np.diff(run)
                stride = int(np.bincount(d).argmax()) if len(d) else 1
                segs.append(dict(file=int(key >> 8 & 255), channel=int(key & 255), first=int(run[0]),
                                 last=int(run[-1]), sectors=len(run), stride=stride,
                                 rate=18900 if (key >> 16) & 255 == 5 else XA_RATE))
    return sorted(segs, key=lambda s: s['first'])


def decode_segment(exe, image, seg):
    if exe is None:
        pcm = xa_decode_numpy(image, seg['file'], seg['channel'], seg['first'], seg['last'], 8).astype(np.float32)
    else:
        out = subprocess.run([exe, image, str(seg['file']), str(seg['channel']), str(seg['first']), str(seg['last']),
                              '8'], check=True, capture_output=True).stdout
        pcm = np.frombuffer(out, dtype=np.int16).reshape(-1, 2).astype(np.float32)
    mono = pcm.mean(axis=1) / 32768.0
    if seg['rate'] != XA_RATE:              # matched at 37.8 kHz throughout
        mono = np.repeat(mono, XA_RATE // seg['rate'])
    return mono


def decode_track(path, rate=XA_RATE, channels=1):
    out = subprocess.run([FFMPEG, '-v', 'error', '-i', path, '-ac', str(channels), '-ar', str(rate),
                          '-f', 's16le', '-'], check=True, capture_output=True).stdout
    return np.frombuffer(out, dtype=np.int16).astype(np.float32) / 32768.0


def features(mono):
    """Onset-like band envelopes: log energy in 24 bands (100-5000 Hz) per
    40 ms, differenced over time and normalised per band, so loudness and EQ
    changes in the remaster do not matter."""
    frames = len(mono) // HOP - 1
    if frames < 8:
        return np.zeros((0, 24), np.float32)
    win = np.hanning(2 * HOP).astype(np.float32)
    idx = np.arange(frames)[:, None] * HOP + np.arange(2 * HOP)[None, :]
    spec = np.abs(np.fft.rfft(mono[idx] * win, axis=1)) ** 2
    freqs = np.fft.rfftfreq(2 * HOP, 1.0 / XA_RATE)
    edges = np.geomspace(100, 5000, 25)
    bands = np.stack([spec[:, (freqs >= a) & (freqs < b)].sum(axis=1) for a, b in zip(edges[:-1], edges[1:])], 1)
    env = np.log(bands + 1e-9)
    on = np.diff(env, axis=0)
    on = (on - on.mean(0)) / (on.std(0) + 1e-6)
    return on.astype(np.float32)


def correlate(track_f, seg_f):
    """Normalised cross-correlation of feature matrices over all lags."""
    t, s = len(track_f), len(seg_f)
    if t == 0 or s == 0:
        return np.zeros(0), 0
    n = 1 << int(np.ceil(np.log2(t + s)))
    acc = np.zeros(n, np.float64)
    for b in range(track_f.shape[1]):
        acc += np.fft.irfft(np.fft.rfft(seg_f[:, b], n) * np.conj(np.fft.rfft(track_f[:, b], n)), n)
    lags = np.concatenate([acc[n - t + 1:], acc[:s]])      # lag -(t-1) .. s-1
    overlap = np.minimum(np.minimum(np.arange(-(t - 1), s) + t, t), s - np.arange(-(t - 1), s))
    overlap = np.clip(overlap, 1, None)
    score = lags / (overlap * track_f.shape[1])
    score[overlap < min(t, 250)] = 0                      # require >= 10 s of overlap
    return score, t - 1


def refine(seg_pcm, track_pcm, lag_samples, window=6):
    """Sample-accurate offset: waveform correlation in a window, +-0.2 s.
    The window sits 5 s into the track; where that is not inside both (a
    track that starts before the segment or runs past its end), inside the
    part they share."""
    w, r = window * XA_RATE, int(0.2 * XA_RATE)
    t0 = max(0, -lag_samples) + min(XA_RATE * 5, max(0, len(track_pcm) - w - 1))
    s0 = lag_samples + t0
    if s0 - r < 0 or s0 + w + r > len(seg_pcm) or t0 + w > len(track_pcm):
        lo, hi = max(0, -lag_samples), min(len(track_pcm), len(seg_pcm) - lag_samples)
        if hi - lo < w + 2 * r:
            w = hi - lo - 2 * r
            if w < XA_RATE * 2:
                return lag_samples, 0.0, 1.0
        t0 = lo + r + (hi - lo - w - 2 * r) // 3
        s0 = lag_samples + t0
    a = seg_pcm[s0 - r:s0 + w + r]
    b = track_pcm[t0:t0 + w]
    n = 1 << int(np.ceil(np.log2(len(a) + len(b))))
    c = np.fft.irfft(np.fft.rfft(a, n) * np.conj(np.fft.rfft(b, n)), n)[:2 * r + 1]
    best = int(np.argmax(c))
    seg_win = a[best:best + w]
    corr = float(np.dot(seg_win, b) / (np.linalg.norm(seg_win) * np.linalg.norm(b) + 1e-9))
    # loudness: the remasters are mastered louder than the game's XA, which
    # was balanced against the sound effects; match the game's level
    gain = float(np.clip(np.linalg.norm(seg_win) / (np.linalg.norm(b) + 1e-9), 0.25, 2.0))
    return lag_samples - r + best, corr, gain


LOW_SCORE = 0.3                   # a weaker onset match, taken when the waveform agrees well
LOW_WAVE = 0.4
MIN_OVERLAP = 750                 # feature frames (30 s): shorter overlaps at a channel's ends score high by chance


def shared(lag, t, s):
    """How much of the track (t feature frames) lies in the channel (s)."""
    return np.minimum(np.minimum(lag + t, t), s - lag)


def peaks(score, zero, t, s, count=4, least=None):
    """The best few lags (feature frames), at least 2 s apart, where the
    track and the channel share 30 s (or `least`), or all of the track."""
    lags = np.arange(len(score)) - zero
    score = np.where(shared(lags, t, s) >= min(t, least or MIN_OVERLAP), score, 0)
    out = []
    for i in np.argsort(score)[::-1][:200]:
        if score[i] < LOW_SCORE or len(out) >= count:
            break
        if all(abs(int(i) - j) >= 50 for j, _ in out):
            out.append((int(i), float(score[i])))
    return [(int(lags[i]), sc) for i, sc in out]


def whole_track_matches(pcm, seg_pcm, seg_f, segs):
    """Every channel where the whole track lines up and its waveform agrees:
    at the strongest onset match, else at the weaker one (30 s shared at
    least) whose waveform agrees best, if it agrees well: at a channel's
    ends a short overlap can outscore the real place."""
    f = features(pcm)
    found = []
    for si, sf in enumerate(seg_f):
        score, zero = correlate(f, sf)
        if not len(score):
            continue
        best = None
        if score.max() >= MIN_SCORE:
            lag = int(score.argmax()) - zero
            start, wave, gain = refine(seg_pcm[si], pcm, lag * HOP)
            if wave >= MIN_WAVE:
                best = dict(seg=si, start=start, length=len(pcm), score=float(score.max()), wave=wave, gain=gain)
            if best and shared(lag, len(f), len(sf)) < WHOLE * len(f):
                # (Turbulence: its last 15 s match its own beginning, at a
                # channel's start, better than the whole of it matches itself)
                for lag, sc in peaks(score, zero, len(f), len(sf), least=WHOLE * len(f)):
                    start, wave, gain = refine(seg_pcm[si], pcm, lag * HOP)
                    if sc >= MIN_SCORE and wave > best['wave']:
                        best = dict(seg=si, start=start, length=len(pcm), score=sc, wave=wave, gain=gain)
        if best is None:
            for lag, sc in peaks(score, zero, len(f), len(sf)):
                start, wave, gain = refine(seg_pcm[si], pcm, lag * HOP)
                if wave >= LOW_WAVE and (best is None or wave > best['wave']):
                    best = dict(seg=si, start=start, length=len(pcm), score=sc, wave=wave, gain=gain)
        if best:
            found.append(best)
    return found


SECTION = 30 * XA_RATE          # remastered sections tried on their own
MIN_SECTION_WAVE = 0.5          # stricter: a short section matches by chance more easily
ONE_SECTION_WAVE = 0.85         # a section taken on its own


def section_matches(pcm, seg_pcm, seg_f):
    """For rearranged remasters: 30 s sections, accepted where at least two
    sections agree on the same place. The whole track then replaces the
    game's version from that alignment on (the arrangement may differ later)."""
    votes = {}
    for off in range(0, max(1, len(pcm) - SECTION), SECTION // 2):
        part = pcm[off:off + SECTION]
        f = features(part)
        for si, sf in enumerate(seg_f):
            score, zero = correlate(f, sf)
            if not len(score) or score.max() < MIN_SCORE:
                continue
            lag = int(score.argmax()) - zero
            start, wave, gain = refine(seg_pcm[si], part, lag * HOP, window=4)
            if wave < MIN_SECTION_WAVE:
                continue
            track_start = start - off            # where the whole track would begin
            key = (si, round(track_start / (XA_RATE // 2)))
            votes.setdefault(key, []).append((off, track_start, float(score.max()), wave, gain))
    found = []
    for (si, _), v in votes.items():
        # two sections agreeing, or one whose waveform all but equals the
        # game's (Shorelines: the remaster repeats a bar the game does not,
        # so only its opening lines up, at 0.92)
        if len(v) < 2 and max(x[3] for x in v) < ONE_SECTION_WAVE:
            continue
        offs = [o for o, *_ in v]
        start = int(np.median([t for _, t, *_ in v]))
        lo, hi = min(offs), max(offs) + SECTION
        found.append(dict(seg=si, start=start, length=len(pcm), sections=len(v), score=float(np.mean([x[2] for x in v])),
                          wave=float(np.mean([x[3] for x in v])), gain=float(np.median([x[4] for x in v]))))
    return found


AUDIO_TYPES = ('.flac', '.wav', '.mp3', '.m4a', '.ogg', '.opus')   # preference order


def ost_tracks(src, tmp):
    if zipfile.is_zipfile(src):
        with zipfile.ZipFile(src) as z:
            z.extractall(os.path.join(tmp, 'ost'))
        src = os.path.join(tmp, 'ost')
    # Any format ffmpeg reads. When the album is present in several formats
    # (FLAC and MP3 of the same release), the lossless file of each track wins.
    best = {}
    for path in glob.glob(os.path.join(src, '**', '*'), recursive=True):
        ext = os.path.splitext(path)[1].lower()
        if ext not in AUDIO_TYPES:
            continue
        key = os.path.splitext(os.path.basename(path))[0].lower()
        if key not in best or AUDIO_TYPES.index(ext) < AUDIO_TYPES.index(os.path.splitext(best[key])[1].lower()):
            best[key] = path
    files = sorted(best.values(), key=lambda p: os.path.basename(p).lower())
    return files


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('image', help='DISC1.BIN from tools/prepare_gamefiles.py')
    ap.add_argument('ost', help='folder or zip with the remastered tracks (FLAC, WAV, MP3, ...)')
    ap.add_argument('-o', '--out', required=True, help='game folder (MUSIC/ is written there)')
    args = ap.parse_args()
    global FFMPEG
    FFMPEG = find_ffmpeg()
    if not FFMPEG:
        sys.exit('ffmpeg is required (start through ac3resub.py, or pip install imageio-ffmpeg)')
    with tempfile.TemporaryDirectory() as tmp:
        tracks = ost_tracks(args.ost, tmp)
        print(f'{len(tracks)} remastered tracks')
        if not tracks:
            sys.exit(f'no music files in {args.ost}: choose the folder or the zip of the album (FLAC, WAV, MP3 ...)')
        exe = build_xa_dump(tmp)
        segs = music_segments(args.image)
        print(f'{len(segs)} music channels on the disc')
        seg_pcm, seg_f = [], []
        for s in segs:
            pcm = decode_segment(exe, args.image, s)
            seg_pcm.append(pcm)
            seg_f.append(features(pcm))
            print(f"  file {s['file']} channel {s['channel']:3d}  LBA {s['first']}-{s['last']}  "
                  f"{len(pcm) / XA_RATE:6.1f} s")
        matches = []
        for ti, path in enumerate(tracks):
            pcm = decode_track(path)
            name = os.path.basename(path)
            found = whole_track_matches(pcm, seg_pcm, seg_f, segs)
            how = 'whole track'
            if not found:
                found = section_matches(pcm, seg_pcm, seg_f)
                how = 'sections'
            if not found:
                print(f'  -- {name}: not found in the game data')
                continue
            for m in found:
                m.update(track=ti, path=path, name=name)
                matches.append(m)
                s_ = segs[m['seg']]
                print(f"  ok {name}: channel {s_['channel']} (LBA {s_['first']}, {s_['rate']} Hz) at "
                      f"{m['start'] / XA_RATE:7.2f} s, {how} (score {m['score']:.2f}, waveform {m['wave']:.2f}, "
                      f"level x{m['gain']:.2f})")
        # Two tracks claiming the same stretch of a channel: keep the better one.
        kept = []
        for m in sorted(matches, key=lambda m: -m['wave']):
            # (the remasters run longer than the game's loops, so neighbouring songs in a
            # channel overlap by length; a duplicate is a second claim on the same start)
            if all(o['seg'] != m['seg'] or abs(o['start'] - m['start']) > 20 * XA_RATE for o in kept):
                kept.append(m)
            else:
                print(f"  -- {m['name']}: overlaps a better match, not used")
        matches = kept
        if not matches:
            sys.exit('nothing matched: is DISC1.BIN an Ace Combat 3 image?')

        music = os.path.join(args.out, 'MUSIC')
        os.makedirs(music, exist_ok=True)
        lines = ['# AC3ext music replacement map (tools/music/match_remaster.py)',
                 '# file channel first_lba stride from_sector to_sector start_frame track rate',
                 '# sectors are counted within the channel; start_frame is the channel frame',
                 '# (37.8 kHz) where the track begins (negative: the track starts earlier)']
        # Each match covers the game's whole song that starts within 30 s of
        # it (not every song has an index entry: one far into an entry is a
        # song of its own, and keeps its span): the remaster
        # then plays through however long the game's version runs
        # (platform/ps2/music.c loops it as the game loops). One track per
        # song: the best waveform. Matches in no song keep their own span.
        game_songs = songs(args.image)
        by_song, loose = {}, []
        for m in matches:
            s_ = segs[m['seg']]
            fps = FRAMES_PER_SECTOR * XA_RATE // s_['rate']
            at = s_['first'] + max(0, m['start'] // fps) * s_['stride']
            hit = [g for g in game_songs if g['file'] == s_['file'] and g['channel'] == s_['channel'] and
                   g['rate'] == s_['rate'] and g['first'] <= at + 30 * 150 and at < g['end'] and
                   abs(g['first'] - at) <= 30 * 150]   # (150 sectors a second)
            if not hit:
                loose.append(m)
                continue
            g = min(hit, key=lambda g: abs(g['first'] - at))
            if g['index'] not in by_song or m['wave'] > by_song[g['index']][1]['wave']:
                by_song[g['index']] = (g, m)
        for g, m in by_song.values():
            s_ = segs[m['seg']]
            lo = max(0, (g['first'] - s_['first'] + s_['stride'] - 1) // s_['stride'])
            hi = min((s_['last'] - s_['first']) // s_['stride'] + 1, (g['end'] - s_['first'] + s_['stride'] - 1) // s_['stride'])
            lines.append(f"{s_['file']} {s_['channel']} {s_['first']} {s_['stride']} {lo} {hi} {m['start']} "
                         f"T{m['track'] + 1:02d}.PCM {s_['rate']}")
        if game_songs:
            print(f'{len(by_song)} of the game\'s {len(game_songs)} songs get a remastered track; '
                  f'{len(loose)} matches outside them keep their own span')
        for si, s in enumerate(segs):
            ms = sorted((m for m in loose if m['seg'] == si), key=lambda m: m['start'])
            for k, m in enumerate(ms):
                end = m['start'] + m['length']   # (length: up to the last matched frame)
                if k + 1 < len(ms):
                    end = min(end, ms[k + 1]['start'])
                fps = FRAMES_PER_SECTOR * XA_RATE // s['rate']     # sector length in 37.8 kHz frames
                lo = max(0, m['start'] + m.get('from_frame', 0)) // fps
                hi = min(s['sectors'], -(-end // fps))
                if hi <= lo:
                    continue
                lines.append(f"{s['file']} {s['channel']} {s['first']} {s['stride']} {lo} {hi} {m['start']} "
                             f"T{m['track'] + 1:02d}.PCM {s['rate']}")
        # A range ends where the next one in its channel begins (an index
        # entry's length runs a little past its song).
        rows = [l.split() for l in lines if not l.startswith('#')]
        rows.sort(key=lambda r: (int(r[0]), int(r[1]), int(r[2]), int(r[3]), int(r[4])))
        for a, b in zip(rows, rows[1:]):
            if a[:4] == b[:4] and int(a[5]) > int(b[4]):
                a[5] = b[4]
        lines = [l for l in lines if l.startswith('#')] + [' '.join(r) for r in rows if int(r[5]) > int(r[4])]
        # Linkage (Sky mix), added to the 2024 album from Joint Assault, is in
        # no AC3 disc: offered as an alternative to Linkage (the menus' song)
        # at Linkage's level (MENU MUSIC setting, platform/ps2/music.c).
        def title(path):
            t = re.sub(r'^\s*\d+\s*[.\-]?\s*', '', os.path.splitext(os.path.basename(path))[0])
            return re.sub(r'\s*\(\s*\d{4} remaster(ed)?\s*\)\s*$', '', t, flags=re.I).strip().lower()
        alts = []
        for ti, path in enumerate(tracks):
            mm = re.match(r'(.*?)\s*\(\s*sky mix\s*\)', title(path), re.I)
            base = mm and [m for m in matches if title(m['path']) == mm.group(1).strip()]
            if base:
                alts.append((base[0], ti, path))
                lines.append(f"alt T{base[0]['track'] + 1:02d}.PCM T{ti + 1:02d}.PCM")
                print(f'  alternative: {os.path.basename(path)} for {base[0]["name"]} (MENU MUSIC setting)')
        converted = set()
        for b, ti, path in alts:
            matches.append(dict(b, track=ti, path=path, name=os.path.basename(path), alt=True))
        for m in matches:
            if m['track'] in converted:
                continue
            converted.add(m['track'])
            out = os.path.join(music, f"T{m['track'] + 1:02d}.PCM")
            cmd = [FFMPEG, '-v', 'error', '-y', '-i', m['path'], '-ac', '2', '-ar', str(OUT_RATE),
                   '-af', f"volume={m['gain']:.3f},aresample=resampler=soxr", '-f', 's16le', out]
            if subprocess.run(cmd, capture_output=True).returncode != 0:   # an ffmpeg without soxr
                cmd[cmd.index('-af') + 1] = f"volume={m['gain']:.3f}"
                subprocess.run(cmd, check=True)
        # Machine-readable record of every match, for audits (MATCHES.JSON).
        with open(os.path.join(music, 'MATCHES.JSON'), 'w') as f:
            json.dump([dict(track_no=m['track'] + 1, source=m['name'], file=segs[m['seg']]['file'],
                            channel=segs[m['seg']]['channel'], first_lba=segs[m['seg']]['first'],
                            stride=segs[m['seg']]['stride'], rate=segs[m['seg']]['rate'],
                            start_seconds=round(m['start'] / XA_RATE, 3), method='alternative' if m.get('alt') else
                            'sections' if 'sections' in m else 'whole track', onset_score=round(m['score'], 3), waveform=round(m['wave'], 3),
                            level=round(m['gain'], 3)) for m in matches], f, indent=1)
        with open(os.path.join(music, 'MAP.TXT'), 'w') as f:
            f.write('\n'.join(lines) + '\n')
        print(f'{len(converted) - len(alts)} of {len(tracks)} tracks matched at {len(matches) - len(alts)} places'
              f'{f", {len(alts)} alternative" if alts else ""}; wrote {music}')


if __name__ == '__main__':
    main()
