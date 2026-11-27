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
is never part of the AC3ext repository. Needs numpy, ffmpeg and a C compiler.
"""
import argparse
import glob
import os
import shutil
import subprocess
import sys
import tempfile
import zipfile

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
SECTOR = 2352
XA_RATE = 37800
FRAMES_PER_SECTOR = 2016          # stereo 4-bit XA at 37.8 kHz
HOP = 1512                        # 40 ms feature frames (37800 / 25)
OUT_RATE = 48000
MIN_SCORE = 0.45                  # onset correlation needed to consider a match
MIN_WAVE = 0.3                    # waveform correlation needed to accept it


def build_xa_dump(tmp):
    exe = os.path.join(tmp, 'xa_dump')
    cc = os.environ.get('CC', 'cc')
    subprocess.run([cc, '-O2', '-o', exe, os.path.join(HERE, 'xa_dump.c')], check=True)
    return exe


def music_segments(image):
    """Runs of stereo 37.8 kHz XA sectors per (file, channel)."""
    img = np.memmap(image, dtype=np.uint8, mode='r')
    n = len(img) // SECTOR
    sub = np.array(img[:n * SECTOR].reshape(n, SECTOR)[:, 16:20])
    # stereo 4-bit XA at 37.8 kHz (coding 01h) or 18.9 kHz (05h)
    audio = ((sub[:, 2] & 4) != 0) & ((sub[:, 2] & 8) == 0) & ((sub[:, 3] == 1) | (sub[:, 3] == 5))
    segs = []
    idx = np.nonzero(audio)[0]
    keys = (sub[idx, 3].astype(np.int64) << 16) | (sub[idx, 0].astype(np.int64) << 8) | sub[idx, 1]
    for key in np.unique(keys):
        lbas = idx[keys == key]
        for run in np.split(lbas, np.nonzero(np.diff(lbas) > 64)[0] + 1):
            if len(run) >= 100:            # shorter runs are jingles
                d = np.diff(run)
                stride = int(np.bincount(d).argmax()) if len(d) else 1
                segs.append(dict(file=int(key >> 8 & 255), channel=int(key & 255), first=int(run[0]),
                                 last=int(run[-1]), sectors=len(run), stride=stride,
                                 rate=18900 if key >> 16 == 5 else XA_RATE))
    return sorted(segs, key=lambda s: s['first'])


def decode_segment(exe, image, seg):
    out = subprocess.run([exe, image, str(seg['file']), str(seg['channel']), str(seg['first']), str(seg['last'])],
                         check=True, capture_output=True).stdout
    pcm = np.frombuffer(out, dtype=np.int16).reshape(-1, 2).astype(np.float32)
    mono = pcm.mean(axis=1) / 32768.0
    if seg['rate'] != XA_RATE:              # matched at 37.8 kHz throughout
        mono = np.repeat(mono, XA_RATE // seg['rate'])
    return mono


def decode_track(path, rate=XA_RATE, channels=1):
    out = subprocess.run(['ffmpeg', '-v', 'error', '-i', path, '-ac', str(channels), '-ar', str(rate),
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


def refine(seg_pcm, track_pcm, lag_samples):
    """Sample-accurate offset: waveform correlation in a 6 s window, +-0.2 s."""
    w, r = 6 * XA_RATE, int(0.2 * XA_RATE)
    t0 = max(0, -lag_samples) + XA_RATE * 5
    s0 = lag_samples + t0
    if s0 - r < 0 or s0 + w + r > len(seg_pcm) or t0 + w > len(track_pcm):
        return lag_samples, 0.0, 1.0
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


def ost_tracks(src, tmp):
    if zipfile.is_zipfile(src):
        with zipfile.ZipFile(src) as z:
            z.extractall(os.path.join(tmp, 'ost'))
        src = os.path.join(tmp, 'ost')
    files = sorted(glob.glob(os.path.join(src, '**', '*.mp3'), recursive=True) +
                   glob.glob(os.path.join(src, '**', '*.flac'), recursive=True) +
                   glob.glob(os.path.join(src, '**', '*.wav'), recursive=True))
    return files


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('image', help='DISC1.BIN from tools/prepare_gamefiles.py')
    ap.add_argument('ost', help='folder or zip with the remastered tracks')
    ap.add_argument('-o', '--out', required=True, help='game folder (MUSIC/ is written there)')
    args = ap.parse_args()
    for tool in ('ffmpeg',):
        if not shutil.which(tool):
            sys.exit(f'{tool} is required')
    with tempfile.TemporaryDirectory() as tmp:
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
        tracks = ost_tracks(args.ost, tmp)
        print(f'{len(tracks)} remastered tracks')
        matches = []
        for ti, path in enumerate(tracks):
            pcm = decode_track(path)
            f = features(pcm)
            best = (0.0, None, 0)
            for si, sf in enumerate(seg_f):
                score, zero = correlate(f, sf)
                if len(score) and score.max() > best[0]:
                    best = (float(score.max()), si, int(score.argmax()) - zero)
            name = os.path.basename(path)
            if best[0] < MIN_SCORE:
                print(f'  -- {name}: no match (best {best[0]:.2f})')
                continue
            si, lag = best[1], best[2]
            lag_samples, wave, gain = refine(seg_pcm[si], pcm, lag * HOP)
            if wave < MIN_WAVE:
                print(f'  -- {name}: rhythm resembles channel {segs[si]["channel"]} but the waveform does not '
                      f'(score {best[0]:.2f}, waveform {wave:.2f}): not used')
                continue
            matches.append(dict(track=ti, path=path, name=name, seg=si, start=lag_samples, length=len(pcm),
                                score=best[0], wave=wave, gain=gain))
            print(f"  ok {name}: channel {segs[si]['channel']} ({segs[si]['rate']} Hz) at {lag_samples / XA_RATE:7.2f} s "
                  f"(score {best[0]:.2f}, waveform {wave:.2f}, level x{gain:.2f})")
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
        for si, s in enumerate(segs):
            ms = sorted((m for m in matches if m['seg'] == si), key=lambda m: m['start'])
            for k, m in enumerate(ms):
                end = m['start'] + m['length']
                if k + 1 < len(ms):
                    end = min(end, ms[k + 1]['start'])
                fps = FRAMES_PER_SECTOR * XA_RATE // s['rate']     # sector length in 37.8 kHz frames
                lo = max(0, m['start']) // fps
                hi = min(s['sectors'], -(-end // fps))
                if hi <= lo:
                    continue
                lines.append(f"{s['file']} {s['channel']} {s['first']} {s['stride']} {lo} {hi} {m['start']} "
                             f"T{m['track'] + 1:02d}.PCM {s['rate']}")
        for m in matches:
            out = os.path.join(music, f"T{m['track'] + 1:02d}.PCM")
            subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', m['path'], '-ac', '2', '-ar', str(OUT_RATE),
                            '-af', f"volume={m['gain']:.3f},aresample=resampler=soxr", '-f', 's16le', out], check=True)
        with open(os.path.join(music, 'MAP.TXT'), 'w') as f:
            f.write('\n'.join(lines) + '\n')
        print(f'{len(matches)} of {len(tracks)} tracks matched; wrote {music}')


if __name__ == '__main__':
    main()
