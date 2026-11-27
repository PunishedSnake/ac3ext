#!/usr/bin/env python3
"""Sum the native profiler's PC buckets ("pcprof ADDR COUNT" log lines) by function.

usage: symbolize.py ELF LOG [NM]
"""
import bisect, re, subprocess, sys, collections

elf, log = sys.argv[1], sys.argv[2]
nm = sys.argv[3] if len(sys.argv) > 3 else 'mips64r5900el-ps2-elf-nm'
syms = []
for line in subprocess.run([nm, '-n', elf], capture_output=True, text=True).stdout.splitlines():
    parts = line.split()
    if len(parts) == 3 and parts[1] in 'tTwW':
        syms.append((int(parts[0], 16), parts[2]))
syms.sort()
addrs = [a for a, _ in syms]
total = collections.Counter()
samples = 0
for line in open(log, errors='replace'):
    m = re.search(r'pcprof ([0-9A-F]{8}) (\d+)', line)
    if m:
        a, n = int(m.group(1), 16), int(m.group(2))
        i = bisect.bisect_right(addrs, a + 32) - 1
        total[syms[i][1] if i >= 0 else '?'] += n
    m = re.search(r'pcprof: (\d+) samples', line)
    if m:
        samples += int(m.group(1))
for name, n in total.most_common(45):
    print(f'{n:7d} {100.0 * n / max(samples, 1):5.1f}%  {name}')
print(f'{samples} samples')
