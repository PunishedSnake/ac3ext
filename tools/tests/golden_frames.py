#!/usr/bin/env python3
"""Golden-frame tests: run a test build headless in PCSX2 and compare frames.

A test build (make -f Makefile.native TEST_SCRIPT=1) plays the buttons of a
TESTPAD.TXT script and, at the fields listed in VRAMDUMP.TXT, writes the PS1
VRAM (VRAM_<field>.BIN) and each render target at its own scale
(TARGET_<field>_<t>.BIN). This tool sets those files up, runs PCSX2 until
the last dump is written, turns the dumps into PNGs and compares two runs.

    golden_frames.py run --elf ELF --pcsx2 DIR --game DIR --script PAD
                         --fields 6000,6600 [--set mipmaps=0 ...] --out RUN
    golden_frames.py compare GOLDEN RUN [--tolerance 2] [--threshold 0.5]
    golden_frames.py ab --elf ELF ... --set-a mipmaps=0 --set-b mipmaps=1 --out DIR

run: the game folder needs the game's files (prepare_gamefiles.py) and a
memory card; AC3EXT.CFG, TESTPAD.TXT, VRAMDUMP.TXT and MEMCARD1.MCR are put
back as they were afterwards. --set overrides AC3EXT.CFG keys for the run,
--config starts from another file; the one the game leaves goes into RUN.
Without a DISPLAY, Xvfb is started on :98.

Dumps wait for an even game frame (game/platform/ps2/pad.c,
debug_dump_ready): the game runs at a frame per two fields, and a run that
lost a field while loading used to reach each dump field a frame behind,
with its flickering effects in the other phase (two outcomes per build).

compare: pairs the files of two runs by name. A pixel differs when a colour
channel is more than --tolerance 5-bit steps apart; a frame fails when more
than --threshold percent of its pixels differ. Writes <name>.diff.png
(differing pixels red over a dimmed copy of the new frame) into the second
run's folder, prints a table, exits 1 when a frame fails.

ab requires VRAM and RAM at every requested field and compares any targets.
Use render_ab.py to require high-resolution targets even on both sides.
Both modes compare RAM exactly. Zero tolerance includes the mask bit.

Runs, goldens and their PNGs are made from the game's data: keep them on
your own machine, never in the repository.
"""
import argparse
from pathlib import Path
import tempfile
import os
import shutil
import struct
import subprocess
import sys
import time
import zlib

DUMP_FILES = ('AC3EXT.CFG', 'TESTPAD.TXT', 'VRAMDUMP.TXT', 'MEMCARD1.MCR', 'MEMCARD2.MCR', 'DEBUG.CFG')
TEST_ELF = 'GOLDTEST.ELF'


# ---- frames ------------------------------------------------------------

def read_frame(path):
    """(width, height, list of 15-bit pixels) of a VRAM_ or TARGET_ dump."""
    data = Path(path).read_bytes()
    if Path(path).name.startswith('TARGET_'):
        if len(data) < 16 or data[:4] != b'AC3T':
            raise ValueError(f"invalid target header in {path}")
    elif len(data) != 1048576:
        raise ValueError(f"invalid VRAM length in {path}")
    if Path(path).name.startswith('TARGET_'):
        w, h = struct.unpack_from('<HH', data, 4)
        if not w*h or len(data) != 16+2*w*h:
            raise ValueError(f"invalid dimensions in {path}")
        px = struct.unpack_from('<%dH' % (w * h), data, 16)
        return w, h, px
    n = len(data) // 2
    return 1024, n // 1024, struct.unpack('<%dH' % n, data)


def rgb(p):
    return ((p & 31) << 3, ((p >> 5) & 31) << 3, ((p >> 10) & 31) << 3)


def write_png(path, w, h, rows):
    """rows: list of bytes, each w*3 RGB."""
    raw = b''.join(b'\0' + r for r in rows)
    def chunk(tag, body):
        c = struct.pack('>I', len(body)) + tag + body
        return c + struct.pack('>I', zlib.crc32(tag + body) & 0xFFFFFFFF)
    png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
    png += chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b'')
    Path(path).write_bytes(png)


def frame_png(src, dst):
    w, h, px = read_frame(src)
    rows = []
    for y in range(h):
        row = bytearray()
        for p in px[y * w:(y + 1) * w]:
            row += bytes(rgb(p))
        rows.append(bytes(row))
    write_png(dst, w, h, rows)


def compare_frames(a_path, b_path, diff_path, tolerance):
    """Percentage of pixels that differ, and the largest channel step."""
    wa, ha, a = read_frame(a_path)
    wb, hb, b = read_frame(b_path)
    if (wa, ha) != (wb, hb):
        return 100.0, 31, 'size %dx%d vs %dx%d' % (wa, ha, wb, hb)
    differ = worst = 0
    rows = []
    for y in range(ha):
        row = bytearray()
        for x in range(wa):
            pa, pb = a[y * wa + x], b[y * wa + x]
            d = int(tolerance == 0 and pa != pb)
            if pa != pb:
                for s in (0, 5, 10):
                    d = max(d, abs(((pa >> s) & 31) - ((pb >> s) & 31)))
            if d > tolerance:
                differ += 1
                row += b'\xff\x20\x20'
            else:
                r, g, bl = rgb(pb)
                row += bytes((r // 3, g // 3, bl // 3))
            worst = max(worst, d)
        rows.append(bytes(row))
    if diff_path:
        write_png(diff_path, wa, ha, rows)
    return 100.0 * differ / (wa * ha), worst, ''


# ---- running PCSX2 -----------------------------------------------------

def set_cfg(text, overrides):
    lines = [l for l in text.splitlines() if l.strip()]
    keys = {}
    for i, l in enumerate(lines):
        if '=' in l:
            keys[l.split('=', 1)[0].strip()] = i
    for o in overrides:
        k, v = o.split('=', 1)
        if k in keys:
            lines[keys[k]] = '%s=%s' % (k, v)
        else:
            lines.append('%s=%s' % (k, v))
    return '\n'.join(lines) + '\n'


def run(args, out, overrides):
    game = Path(args.game).resolve()
    dest = Path(out).resolve()
    if game == dest or (dest.exists() and any(dest.iterdir())):
        raise ValueError(f"need a fresh output directory outside the game root: {dest}")
    dest.mkdir(parents=True, exist_ok=True)
    fields = [int(f) for f in args.fields.split(',')]
    if len(fields) > 64 or fields != sorted(set(fields)) or fields[0] < 0:
        raise ValueError("use up to 64 increasing field numbers")
    # Keep old dumps out of the polling loop. A failed restore leaves the
    # untouched originals in this folder for manual recovery.
    backup = Path(tempfile.mkdtemp(prefix=".gold-", dir=game))
    inputs = set(DUMP_FILES)
    fixed = inputs | {TEST_ELF, 'AC3LOG.TXT', 'DBGFRAMES.CSV', 'DBGTRACE.TXT',
                      'AC3EXT.CFG.TMP', 'AC3EXT.CFG.OK'}
    prefixes = ('RAM_', 'VRAM_', 'TARGET_', 'PCPROF_', 'PROFILE_', 'WORK_', 'ZBUF_')
    prepared = False
    try:
        for path in list(game.iterdir()):
            if path.name.upper() in fixed or (path.name.upper().startswith(prefixes) and path.suffix.upper()=='.BIN'):
                if not path.is_file() or path.is_symlink():
                    raise ValueError(f"unsafe test file {path}")
                path.rename(backup/path.name)
        prepared = True
        for path in backup.iterdir():
            if path.name.upper() in inputs:
                shutil.copyfile(path, game/path.name.upper())
        return capture(args, str(game), str(dest), overrides, fields)
    finally:
        try:
            for name in ('AC3EXT.CFG', 'AC3LOG.TXT'):
                if prepared and (game/name).is_file():
                    shutil.copyfile(game/name, dest/name)
        finally:
            if prepared:
                for name in fixed:
                    (game/name).unlink(missing_ok=True)
            for path in backup.iterdir():
                path.replace(game/path.name)
            backup.rmdir()


def capture(args, game, out, overrides, fields):
    env = dict(os.environ)
    xvfb = proc = log = None
    try:
        cfg = Path(args.config).read_text() if getattr(args, 'config', None) else (
            (Path(game)/'AC3EXT.CFG').read_text('ascii', errors='replace') if (Path(game)/'AC3EXT.CFG').exists() else '')
        (Path(game)/'AC3EXT.CFG').write_text(set_cfg(cfg, ['fast_loading=0', 'controls=0', 'enemies=0', 'wing_page=0', *overrides]))     # (a script's presses are timed to the PS1's loads)
        shutil.copy(args.script, os.path.join(game, 'TESTPAD.TXT'))
        (Path(game)/'VRAMDUMP.TXT').write_text('\n'.join(map(str, fields)) + '\n')
        if getattr(args, 'debug', False):   # (a debug build: the frame log and the buffer dumps, gs_debug.c)
            (Path(game)/'DEBUG.CFG').write_text('frames=1\nzdump=1\n' + ('trace=%d\n' % args.trace if getattr(args, 'trace', 0) else '') + ('audit=%d\n' % args.audit if getattr(args, 'audit', 0) else ''))
        if not env.get('DISPLAY'):
            xvfb = subprocess.Popen(['Xvfb', ':98', '-screen', '0', '1024x768x24'],
                                    stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            env['DISPLAY'] = ':98'
            time.sleep(2)
        appimage = os.path.join(args.pcsx2, 'AppRun')
        # (the ELF runs from the game folder: host: is the ELF's own folder)
        shutil.copy(args.elf, os.path.join(game, TEST_ELF))
        cmd = [appimage if os.path.exists(appimage) else args.pcsx2, '-batch', '-fastboot', '-elf',
               os.path.join(game, TEST_ELF)]
        log = open(os.path.join(out, 'pcsx2.log'), 'w')
        proc = subprocess.Popen(cmd, cwd=args.pcsx2 if os.path.isdir(args.pcsx2) else None,
                                env=env, stdout=log, stderr=subprocess.STDOUT)
        last = os.path.join(game, 'VRAM_%d.BIN' % fields[-1])
        deadline = time.time() + args.timeout
        log_path = os.path.join(out, 'pcsx2.log')
        while time.time() < deadline and proc.poll() is None:
            log.flush()
            if 'FATAL' in open(log_path, errors='replace').read():
                print('%s: the game stopped (FATAL in pcsx2.log)' % out)
                break
            if os.path.exists(last) or 'files\' counters written' in open(log_path, errors='replace').read():
                time.sleep(3)                     # (the targets follow the VRAM)
                break
            time.sleep(1)
        proc.terminate()
        try:
            proc.wait(10)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
        checks = [l.rstrip() for l in open(log_path, errors='replace') if 'gs check:' in l]
        if checks:   # (runtime/src/gs/gs_check.c: register writes the GS would misread)
            print('%s: %d GS packet check reports, first: %s' % (out, len(checks), checks[0].split('gs check: ')[-1]))
        got = []
        for f in sorted(os.listdir(game)):
            if f in ('DBGFRAMES.CSV', 'DBGTRACE.TXT'):
                shutil.move(os.path.join(game, f), os.path.join(out, f))
                continue
            if f.startswith(('ZBUF_', 'WORK_')) and f.endswith('.BIN'):   # (debug builds: Z, the 32-bit work target)
                shutil.move(os.path.join(game, f), os.path.join(out, f))
                try:
                    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
                    import dbg_view
                    dbg_view.dump_png(os.path.join(out, f), os.path.join(out, f[:-4] + '.png'))
                except Exception as e:
                    print('%s: could not draw %s: %s' % (out, f, e))
                continue
            if f.startswith(('RAM_', 'PCPROF_', 'PROFILE_')) and f.endswith('.BIN'):   # (guest RAM, for asset work; the PC sampler's windows; a PROFILE=gen build's counts)
                shutil.move(os.path.join(game, f), os.path.join(out, f))
                continue
            if f.startswith(('VRAM_', 'TARGET_')) and f.endswith('.BIN'):
                shutil.move(os.path.join(game, f), os.path.join(out, f))
                frame_png(os.path.join(out, f), os.path.join(out, f[:-4] + '.png'))
                got.append(f)
        missing = [f for f in fields if 'VRAM_%d.BIN' % f not in got]
        print('%s: %d dumps%s' % (out, len(got), (', missing fields ' + ', '.join(map(str, missing))) if missing else ''))
        return not missing
    finally:
        if proc and proc.poll() is None:
            proc.kill()
            proc.wait()
        if log:
            log.close()
        if xvfb:
            xvfb.terminate()


def compare(a_dir, b_dir, tolerance, threshold, fail, fields=()):
    def names(folder):
        return {f for f in os.listdir(folder) if f.endswith('.BIN') and f.startswith(('VRAM_', 'TARGET_', 'RAM_'))}
    left, right = names(a_dir), names(b_dir)
    if not left or left != right:
        print("Empty or unequal manifests. Missing", sorted(left-right), "extra", sorted(right-left))
        return 1
    # Matching omissions must not make a paired capture pass. A low-res
    # run may legitimately have no TARGETs, but always writes RAM and VRAM.
    required = {f'{plane}_{field}.BIN' for field in fields for plane in ('RAM','VRAM')}
    if required - left:
        print("Incomplete paired capture. Missing", sorted(required - left))
        return 1
    if not 0 <= threshold <= 100 or not 0 <= tolerance <= 31:
        raise ValueError("invalid threshold or tolerance")
    bad = 0
    print('%-24s %8s %6s' % ('frame', 'differ %', 'worst'))
    for f in sorted(left):
        a, b = Path(a_dir)/f, Path(b_dir)/f
        if f.startswith('RAM_'):
            if a.stat().st_size != 2097152 or a.read_bytes() != b.read_bytes():
                print(f, 'FAIL invalid or different RAM')
                bad += 1
            continue
        try:
            pct, worst, note = compare_frames(a, b, b.with_suffix('.diff.png'), tolerance)
        except (ValueError, struct.error) as error:
            print(error)
            return 1
        failed = bool(note) or pct > threshold or (not tolerance and not threshold and a.read_bytes()!=b.read_bytes())
        flag = 'FAIL' if failed else ''
        bad += failed
        print('%-24s %8.3f %6d  %s %s' % (f, pct, worst, flag, note))
    if fail and bad:
        print('%d of %d frames differ' % (bad, len(left)))
        return 1
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    for name in ('run', 'ab'):
        p = sub.add_parser(name)
        p.add_argument('--elf', required=True)
        p.add_argument('--pcsx2', required=True, help='PCSX2 folder (AppImage extracted) or executable')
        p.add_argument('--game', required=True, help='the game folder the test build reads')
        p.add_argument('--script', required=True, help='TESTPAD.TXT to play')
        p.add_argument('--fields', required=True, help='fields to dump, comma separated')
        p.add_argument('--timeout', type=int, default=600)
        p.add_argument('--debug', action='store_true', help='a debug build (make DEBUG=1): frame log and Z dumps')
        p.add_argument('--trace', type=int, default=0, help='with --debug: the draw trace of the frame from this field (DBGTRACE.TXT)')
        p.add_argument('--audit', type=int, default=0, help='with --debug: the 60 fps audit of the flight frame from this field (RAM written by tick, view, draw; the log)')
        p.add_argument('--out', required=True)
        if name == 'run':
            p.add_argument('--set', action='append', default=[])
            p.add_argument('--config', help="an AC3EXT.CFG to start from, not the game folder's")
        else:
            p.add_argument('--set-a', action='append', default=[])
            p.add_argument('--set-b', action='append', default=[])
            p.add_argument('--tolerance', type=int, default=2)
            p.add_argument('--threshold', type=float, default=0.5)
    p = sub.add_parser('compare')
    p.add_argument('golden')
    p.add_argument('run')
    p.add_argument('--tolerance', type=int, default=2, help='5-bit steps a channel may differ by')
    p.add_argument('--threshold', type=float, default=0.5, help='percent of differing pixels that fails a frame')
    args = ap.parse_args()
    if args.cmd == 'run':
        return 0 if run(args, args.out, args.set) else 1
    if args.cmd == 'compare':
        return compare(args.golden, args.run, args.tolerance, args.threshold, True)
    a, b = os.path.join(args.out, 'a'), os.path.join(args.out, 'b')
    first = run(args, a, args.set_a)
    second = run(args, b, args.set_b)
    fields = [int(f) for f in args.fields.split(',')]
    return compare(a, b, args.tolerance, args.threshold, True, fields) if first and second else 1


if __name__ == '__main__':
    sys.exit(main())
