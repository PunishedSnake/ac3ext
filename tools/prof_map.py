#!/usr/bin/env python3
"""Map `pcprof ADDR COUNT` lines from an AC3ext log to functions (nm of the ELF)."""
import bisect, collections, re, subprocess, sys

def main(elf, log, nm='mips64r5900el-ps2-elf-nm'):
    syms = []
    for line in subprocess.run([nm, '-n', elf], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3 and p[1] in 'tTwW':
            syms.append((int(p[0], 16), p[2]))
    addrs = [a for a, _ in syms]
    per_fn, total = collections.Counter(), 0
    for line in open(log, errors='replace'):
        m = re.search(r'pcprof ([0-9A-F]{8}) (\d+)', line)
        if not m:
            continue
        a, n = int(m.group(1), 16), int(m.group(2))
        i = bisect.bisect_right(addrs, a) - 1
        per_fn[syms[i][1] if i >= 0 else '?'] += n
        total += n
    for fn, n in per_fn.most_common(40):
        print(f'{n:6d} {100.0 * n / max(total, 1):5.1f}%  {fn}')

if __name__ == '__main__':
    main(*sys.argv[1:])
