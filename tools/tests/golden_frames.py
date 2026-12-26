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

ab: two runs of one build with different settings, then compare (no
failure: the report and the diff images are the result).

Runs, goldens and their PNGs are made from the game's data: keep them on
your own machine, never in the repository.
"""
import argparse
import os
import shutil
import struct
import subprocess
import sys
import time
import zlib

DUMP_FILES = ('AC3EXT.CFG', 'TESTPAD.TXT', 'VRAMDUMP.TXT', 'MEMCARD1.MCR', 'DEBUG.CFG')
TEST_ELF = 'GOLDTEST.ELF'


# ---- frames ------------------------------------------------------------

def read_frame(path):
    """(width, height, list of 15-bit pixels) of a VRAM_ or TARGET_ dump."""
    data = open(path, 'rb').read()
    if data[:4] == b'AC3T':
        w, h = struct.unpack_from('<HH', data, 4)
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
    open(path, 'wb').write(png)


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
            d = 0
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
    game = os.path.abspath(args.game)
    fields = [int(f) for f in args.fields.split(',')]
    os.makedirs(out, exist_ok=True)
    saved = {}
    for name in DUMP_FILES:
        p = os.path.join(game, name)
        saved[name] = open(p, 'rb').read() if os.path.exists(p) else None
    for f in os.listdir(game):
        if f.startswith(('VRAM_', 'TARGET_', 'RAM_', 'PCPROF_', 'PROFILE_')) and f.endswith('.BIN'):
            os.remove(os.path.join(game, f))
    env = dict(os.environ)
    xvfb = None
    try:
        cfg = open(args.config).read() if getattr(args, 'config', None) else (saved['AC3EXT.CFG'] or b'').decode('ascii', 'replace')
        open(os.path.join(game, 'AC3EXT.CFG'), 'w').write(set_cfg(cfg, ['fast_loading=0', 'controls=0', 'enemies=0', 'wing_page=0', *overrides]))     # (a script's presses are timed to the PS1's loads)
        shutil.copy(args.script, os.path.join(game, 'TESTPAD.TXT'))
        open(os.path.join(game, 'VRAMDUMP.TXT'), 'w').write('\n'.join(map(str, fields)) + '\n')
        if getattr(args, 'debug', False):   # (a debug build: the frame log and the buffer dumps, gs_debug.c)
            open(os.path.join(game, 'DEBUG.CFG'), 'w').write('frames=1\nzdump=1\n' + ('trace=%d\n' % args.trace if getattr(args, 'trace', 0) else '') + ('audit=%d\n' % args.audit if getattr(args, 'audit', 0) else ''))
        for f in os.listdir(game):
            if f in ('DBGFRAMES.CSV', 'DBGTRACE.TXT') or (f.startswith(('ZBUF_', 'WORK_')) and f.endswith('.BIN')):
                os.remove(os.path.join(game, f))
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
        if os.path.exists(os.path.join(game, 'AC3EXT.CFG')):     # (as the game left it: --config of another run)
            shutil.copy(os.path.join(game, 'AC3EXT.CFG'), os.path.join(out, 'AC3EXT.CFG'))
        for name, data in saved.items():
            p = os.path.join(game, name)
            if data is None:
                if os.path.exists(p):
                    os.remove(p)
            else:
                open(p, 'wb').write(data)
        if os.path.exists(os.path.join(game, TEST_ELF)):
            os.remove(os.path.join(game, TEST_ELF))
        if xvfb:
            xvfb.terminate()


def compare(a_dir, b_dir, tolerance, threshold, fail):
    names = sorted(f for f in os.listdir(a_dir) if f.endswith('.BIN') and f.startswith(('VRAM_', 'TARGET_', 'RAM_')))
    bad = 0
    print('%-24s %8s %6s  %s' % ('frame', 'differ %', 'worst', ''))
    for f in names:
        b = os.path.join(b_dir, f)
        if not os.path.exists(b):
            print('%-24s %8s %6s  missing' % (f, '-', '-'))
            bad += 1
            continue
        pct, worst, note = compare_frames(os.path.join(a_dir, f), b, os.path.join(b_dir, f[:-4] + '.diff.png'), tolerance)
        flag = 'FAIL' if pct > threshold else ''
        bad += pct > threshold
        print('%-24s %8.3f %6d  %s %s' % (f, pct, worst, flag, note))
    if fail and bad:
        print('%d of %d frames differ' % (bad, len(names)))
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
    ok = run(args, a, args.set_a) and run(args, b, args.set_b)
    compare(a, b, args.tolerance, 100.0, False)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
