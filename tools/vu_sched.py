#!/usr/bin/env python3
"""A list scheduler for straight-line VU1 microcode (development tool).

    python3 tools/vu_sched.py IN.vsm OUT.vsm [--rename BEGIN END MAP]...

Takes the region between the lines '; [sched begin]' and '; [sched end]'
(no labels or branches inside), drops its empty bundles, and packs its
instructions again, one upper (FMAC) and one lower operation a cycle, in
the order of a list schedule: each operation as early as its inputs allow
(4 cycles after the instruction that writes them), longest remaining chain
first. Dependencies are kept whole-register (RAW, WAR, WAW, through VF and
VI registers and Q), and memory operations stay in their order. The MAC
flags are not tracked: a region must not read them (no FMAND and the like). The VU stalls on a hazard by itself, so the latencies here are only
for speed, never for correctness.

--rename lets independent copies of the same chain run side by side: within
lines BEGIN..END (1-based, counted inside the region, comment lines
included) registers are renamed, MAP like VF06=VF10,VF07=VF11.

Prints the region's cycle count before and after (a static count).
"""
import re
import sys

LAT = 4
REG = re.compile(r'VF\d\d|VI\d\d')


def ops_of(bundle):
    """[(text, unit)] of a bundle line."""
    parts = [p.strip() for p in re.split(r'\t+', bundle.strip()) if p.strip()]
    up, lo = (parts + ['NOP', 'NOP'])[:2]
    out = []
    if up.split()[0] != 'NOP':
        out.append((up, 'U'))
    if lo.split()[0] != 'NOP':
        out.append((lo, 'L'))
    return out


def regs(op):
    """(reads, writes) of an operation, whole registers."""
    name = op.split()[0].lower()
    args = [a.strip() for a in op[len(op.split()[0]):].split(',')]
    rs = [r for a in args for r in REG.findall(a)]
    base = name.split('.')[0]
    reads, writes = set(), set()
    if base in ('sq', 'sqi', 'sqd'):
        reads |= set(rs)
        reads.add('MEM')
        writes.add('MEM')
    elif base in ('lq', 'lqi', 'lqd'):
        writes.add(rs[0]); reads |= set(rs[1:]); reads.add('MEM')
    elif base in ('mtir',):
        writes.add(rs[0]); reads |= set(rs[1:])
    elif base in ('iadd', 'iaddi', 'iaddiu', 'isub', 'isubiu', 'iand', 'ior', 'ilw', 'isw'):
        writes.add(rs[0]); reads |= set(rs[1:])
    elif base in ('div', 'sqrt', 'rsqrt'):
        reads |= set(rs); writes.add('Q')
    elif base == 'waitq':
        reads.add('Q')
    elif base.startswith(('fmand', 'fmeq', 'fmor', 'fsand', 'fseq', 'fcand', 'fceq')):
        writes.add(rs[0]); reads |= set(rs[1:]); reads.add('MAC')
    else:   # FMAC: the first register is written, the rest read; Q, I as operands
        if rs:
            writes.add(rs[0]); reads |= set(rs[1:])
        if re.search(r'\bQ\b', op) or 'q.' in name or name.endswith('q'):
            reads.add('Q')
    reads.discard('VF00'); reads.discard('VI00'); writes.discard('VF00'); writes.discard('VI00')
    return reads, writes


def schedule(ops):
    n = len(ops)
    rw = [regs(o) for o, _ in ops]
    deps = [[] for _ in range(n)]          # (pred, min distance)
    last_w, last_r = {}, {}
    for i, (r, w) in enumerate(rw):
        for x in r:
            if x in last_w:
                deps[i].append((last_w[x], 0 if x == 'MEM' else LAT if x != 'MAC' else 1))
        for x in w:
            if x in last_w:
                deps[i].append((last_w[x], 1))
            for j in last_r.get(x, []):
                deps[i].append((j, 1 if x != 'MEM' else 1))
        for x in r:
            last_r.setdefault(x, []).append(i)
        for x in w:
            last_w[x] = i
            last_r[x] = []
    # longest path to the end, for priority
    succ = [[] for _ in range(n)]
    for i in range(n):
        for j, d in deps[i]:
            succ[j].append((i, d))
    prio = [0] * n
    for i in reversed(range(n)):
        prio[i] = max([p + d for s, d in succ[i] for p in [prio[s]]] + [1])
    t_of = [None] * n
    bundles = []
    done, t = 0, 0
    while done < n:
        slot = {'U': None, 'L': None}
        ready = [i for i in range(n) if t_of[i] is None and all(t_of[j] is not None and t_of[j] + d <= t for j, d in deps[i])]
        ready.sort(key=lambda i: (-prio[i], i))
        for i in ready:
            u = ops[i][1]
            if slot[u] is None:
                # a same-bundle pair must not depend on each other
                other = slot['L' if u == 'U' else 'U']
                if other is not None and any(j == other for j, _ in deps[i]):
                    continue
                slot[u] = i
        for u in 'UL':
            if slot[u] is not None:
                t_of[slot[u]] = t
                done += 1
        bundles.append((ops[slot['U']][0] if slot['U'] is not None else 'NOP',
                        ops[slot['L']][0] if slot['L'] is not None else 'NOP'))
        t += 1
    return bundles


def fmt(up, lo):
    return '\t' + up + '\t' * max(1, 5 - len(up) // 8) + lo + '\n'


def main():
    a = sys.argv[1:]
    src, dst = a[0], a[1]
    renames = []
    i = 2
    while i < len(a):
        if a[i] == '--rename':
            m = dict(kv.split('=') for kv in a[i + 3].split(','))
            renames.append((int(a[i + 1]), int(a[i + 2]), m))
            i += 4
        else:
            sys.exit('unknown argument ' + a[i])
    lines = open(src).read().split('\n')
    b = next(k for k, l in enumerate(lines) if l.strip() == '; [sched begin]')
    e = next(k for k, l in enumerate(lines) if l.strip() == '; [sched end]')
    region = lines[b + 1:e]
    for lo, hi, m in renames:
        for k in range(lo - 1, min(hi, len(region))):
            region[k] = REG.sub(lambda x: m.get(x.group(0), x.group(0)), region[k])
    ops = []
    for l in region:
        if not l.startswith('\t') or l.strip().startswith(';'):
            continue
        ops += ops_of(l)
    before = sum(1 for l in region if l.startswith('\t') and not l.strip().startswith(';'))
    out = schedule(ops)
    print('%s: %d bundles before, %d after' % (src, before, len(out)))
    text = '\n'.join(lines[:b + 1]) + '\n' + '\t; (scheduled by tools/vu_sched.py)\n' + ''.join(fmt(u, l) for u, l in out) + '\n'.join(lines[e:])
    open(dst, 'w').write(text)


if __name__ == '__main__':
    main()
