#!/usr/bin/env python3
"""The PC sampler's windows (PCPROF_nn.BIN, a test build with PCPROF.CFG) by function.

usage: symbolize.py ELF PCPROF_nn.BIN... [-n ROWS] [--files] [--nm NM]

Several windows are added up. --files groups by source file instead (the
ELF's own symbol table: STT_FILE entries come before their static functions,
global ones are placed by the build's .o files, --objects BUILD). A bucket is
64 bytes, so a function shares its first and last one with its neighbours.
The log's "pcprof ADDR COUNT" lines are the 60 fullest buckets only.
"""
import argparse, bisect, collections, glob, os, struct, subprocess, sys

ap = argparse.ArgumentParser()
ap.add_argument('elf')
ap.add_argument('windows', nargs='+')
ap.add_argument('-n', type=int, default=45)
ap.add_argument('--files', action='store_true')
ap.add_argument('--objects', help='the build folder: which .o defines a function')
ap.add_argument('--nm', default='mips64r5900el-ps2-elf-nm')
a = ap.parse_args()

syms = []
for line in subprocess.run([a.nm, '-n', a.elf], capture_output=True, text=True).stdout.splitlines():
    p = line.split()
    if len(p) == 3 and p[1] in 'tTwW':
        syms.append((int(p[0], 16), p[2]))
syms.sort()
addrs = [x for x, _ in syms]
owner = {}
if a.objects:
    for o in glob.glob(a.objects + '/**/*.o', recursive=True):
        for line in subprocess.run([a.nm, o], capture_output=True, text=True).stdout.splitlines():
            p = line.split()
            if len(p) == 3 and p[1] in 'tTwW':
                owner.setdefault(p[2], os.path.relpath(o, a.objects)[:-2])

total, samples, outside = collections.Counter(), 0, 0
for w in a.windows:
    d = open(w, 'rb').read()
    base, n, s, out = struct.unpack('<4I', d[:16])
    samples += s
    outside += out
    for i, c in enumerate(struct.unpack('<%dH' % n, d[16:16 + 2 * n])):
        if c:
            k = bisect.bisect_right(addrs, base + 64 * i + 32) - 1
            name = syms[k][1] if k >= 0 else '?'
            total[owner.get(name, name) if a.files else name] += c
total['(outside: kernel)'] = outside
for name, n in total.most_common(a.n):
    print(f'{n:7d} {100.0 * n / max(samples, 1):5.1f}%  {name}')
print(f'{samples} samples, {sum(total.values())} placed')
