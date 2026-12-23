#!/usr/bin/env python3
"""A software-pipelining scheduler for a VU1 loop (development tool).

    python3 tools/vu_loop.py FILE.vsm          (rewrites the file's loops in place)

vu_sched.py packs straight-line code. A loop over vertices written one step
after the other waits four cycles for each: this overlaps the iterations
instead. A loop's source stays in the file, as comments:

    ; [loop NAME count=VI01 in=VI02:2 out=VI03:2 free=VF10-VF17,VF19,...]
    ;	lq %p, 0(in)
    ;	mulax.xyz ACC, VF01, %px
    ;	...
    ; [code]
    (generated)
    ; [loop end]

One operation a line; %names are the iteration's own values, each written
once per component; other registers are constants, but for those named in
carry= (read in an iteration before it writes them for the next). in and out
are pointers that move by so many qwords an iteration. The generated kernel
starts one iteration every II cycles; an iteration takes S kernel passes:

- the caller runs it count + S - 1 times (the first S - 1 passes finish
  iterations that never began: they store S - 1 records of rubbish in front
  of the first one, and as many are read past the last: leave room);
- S is written into the comment above the code (stages=S).

The scheduler knows: one upper and one lower operation a cycle, results
after 4 cycles (Q after 7, ACC at once: a MULA/MADDA/MADD chain stays
together), that the hardware does not wait for Q, and that a register can
hold one iteration's value for II cycles (a longer one is copied with MOVE in
an idle lower slot). It tries many orders and keeps the shortest II, then the
fewest stages.
"""
import random
import re
import sys

QLAT = 8        # (7, and one to spare: too early is not a stall but the last quotient)
LOWER = {'lq', 'sq', 'div', 'move', 'mr32', 'isub', 'iaddiu'}


class Op:
    def __init__(self, text):
        self.text = text
        self.name, rest = text.split(None, 1)
        self.args = [a.strip() for a in rest.split(',')]
        base = self.name.split('.')[0]
        self.lower = base in LOWER
        self.base = base
        self.mem = None
        vals = lambda a: re.findall(r'%([a-z]+\d+)', a)
        m = re.match(r'(-?\d+)\((\w+)\)', self.args[-1]) if base in ('lq', 'sq') else None
        if m:
            self.mem = [int(m[1]), m[2]]
        self.writes, self.reads = [], []
        self.acc = 'w' if self.args[0] == 'ACC' else 'r' if base.startswith('madd') or base.startswith('msub') else ''
        self.q = 'w' if self.args[0] == 'Q' else 'r' if 'Q' in self.args[1:] else ''
        regs = [a for a in self.args if a not in ('ACC', 'Q') and not re.match(r'-?\d+\(', a)]
        if base == 'sq' or self.q == 'w':
            self.reads = regs
        elif self.acc == 'w' and self.args[0] == 'ACC':
            self.reads = regs
        else:
            self.writes, self.reads = regs[:1], regs[1:]
        self.key = lambda a: (vals(a) or [re.match(r'V[FI]\d\d', a)[0]])[0] if (vals(a) or re.match(r'V[FI]\d\d', a)) else a
        self.w = [self.key(a) for a in self.writes]
        self.r = [self.key(a) for a in self.reads]
        if self.mem and self.mem[1].startswith('VI'):
            self.r.append(self.mem[1])


def attempt(ops, ii, carry, rng):
    """times of all operations for one random order, or None"""
    n = len(ops)
    defs, uses = {}, {}
    for i, o in enumerate(ops):
        for v in o.w:
            defs.setdefault(v, []).append(i)
        for v in o.r:
            uses.setdefault(v, []).append(i)
    # chains: an ACC chain is one unit, its members in consecutive cycles
    unit = list(range(n)); off = [0] * n
    i = 0
    while i < n:
        if ops[i].acc == 'w' and not ops[i].base.startswith('madda'):
            j = i
            while True:
                j += 1
                unit[j] = i; off[j] = j - i
                if ops[j].acc == 'r' and ops[j].args[0] != 'ACC':
                    break
            i = j
        i += 1
    members = {}
    for i in range(n):
        members.setdefault(unit[i], []).append(i)
    pred = [[] for _ in range(n)]
    qdef = next((i for i, o in enumerate(ops) if o.q == 'w'), None)
    for i, o in enumerate(ops):
        for v in o.r:
            for d in defs.get(v, []):
                if v in carry:
                    continue
                pred[i].append((d, 4))
        if o.q == 'r':
            pred[i].append((qdef, QLAT))
    for v in carry:                        # (read, then written, in an iteration)
        for d in defs[v]:
            for u in uses.get(v, []):
                if u != d:
                    pred[d].append((u, 0))
                    # and the next iteration reads it 4 cycles after the write at the earliest (checked below)
    height = [None] * n
    succ = [[] for _ in range(n)]
    for i in range(n):
        for p, l in pred[i]:
            succ[p].append((i, l))

    def h(i):
        if height[i] is None:
            height[i] = 0
            height[i] = max([h(s) + l for s, l in succ[i]] + [0])
        return height[i]
    order = []
    left = set(members)
    key = {u: max(h(i) for i in members[u]) + rng.random() * 14 for u in members}
    done = set()
    while left:
        ready = [u for u in left if all(p in done or unit[p] == u for i in members[u] for p, _ in pred[i])]
        u = max(ready, key=lambda u: key[u])
        order.append(u); left.discard(u); done |= set(members[u])
    t = [None] * n
    slot = {}
    slot[('L', ii - 2)] = 'branch'
    acc = [None] * ii
    for u in order:
        e = 0
        for i in members[u]:
            for p, l in pred[i]:
                if unit[p] != u:
                    e = max(e, t[p] + l - off[i])
        for start in range(e, e + ii + 1):
            ok = True
            for i in members[u]:
                c = (start + off[i]) % ii
                if ('L' if ops[i].lower else 'U', c) in slot:
                    ok = False
                if len(members[u]) > 1 and acc[c] is not None:
                    ok = False
            if ok and any(ops[i].q == 'r' and start + off[i] > t[qdef] + ii + 5 for i in members[u]):
                return None
            if ok:
                break
        else:
            return None
        for i in members[u]:
            t[i] = start + off[i]
            slot[('L' if ops[i].lower else 'U', t[i] % ii)] = i
            if len(members[u]) > 1:
                acc[t[i] % ii] = u
    for v in carry:
        for d in defs[v]:
            if any(u != d and t[u] + ii < t[d] + 4 for u in uses.get(v, [])):
                return None
    return t, slot


def allocate(ops, t, ii, free, carry):
    """a register for every value: circular arcs of [first write, last use]; None without room"""
    first, last = {}, {}
    for i, o in enumerate(ops):
        for v in o.w:
            if v in carry or v.startswith('V'):
                continue
            first[v] = min(first.get(v, 10 ** 9), t[i]); last.setdefault(v, t[i])
        for v in o.r:
            if v in carry or v.startswith('V'):
                continue
            last[v] = max(last.get(v, 0), t[i])
    long = [v for v in first if last[v] - first[v] > ii]
    if long:
        return None, long
    busy = {r: [False] * ii for r in free}
    out = {}
    for v in sorted(first, key=lambda v: first[v] - last[v]):
        span = [c % ii for c in range(first[v], max(last[v], first[v] + 1))]
        # (a register is written 4 cycles after the issue, but the hardware holds readers back from the issue on)
        best = None
        for r in free:
            if not any(busy[r][c] for c in span):
                if best is None or sum(busy[r]) > sum(busy[best]):
                    best = r
        if best is None:
            return None, []
        for c in span:
            busy[best][c] = True
        out[v] = best
    return out, []


def split(ops, t, ii, long, count):
    """MOVE copies for values that live longer than a kernel pass"""
    ops = list(ops)
    for v in long:
        d = [i for i, o in enumerate(ops) if v in o.w]
        f = min(t[i] for i in d)
        late = [i for i, o in enumerate(ops) if v in o.r and t[i] - f > ii - 2]
        name = v + str(count)
        texts = [o.text for o in ops]
        for i in late:
            head, rest = texts[i].split(None, 1)
            a = [x.strip() for x in rest.split(',')]
            lo = 0 if ops[i].base == 'sq' or ops[i].q == 'w' or ops[i].acc == 'w' else 1
            for k in range(lo, len(a)):
                a[k] = re.sub('%' + v + r'(?![0-9])', '%' + name + '_', a[k])
            texts[i] = head + ' ' + ', '.join(a)
        texts = [x.replace(name + '_', name) for x in texts]
        texts.insert(max(d) + 1, 'move.xyzw %%%s, %%%s' % (name, v))
        ops = [Op(x) for x in texts]
        return ops
    return ops


def generate(lines, head):
    opt = dict(x.split('=') for x in head.split() if '=' in x)
    ptr = {}
    for k in ('in', 'out'):
        if k in opt:
            ptr[k] = (opt[k].split(':')[0], int(opt[k].split(':')[1]))
    free = []
    for x in opt['free'].split(','):
        a, _, b = x.partition('-')
        free += ['VF%02d' % i for i in range(int(a[2:]), int((b or a)[2:]) + 1)]
    carry = opt.get('carry', '').split(',') if opt.get('carry') else []
    ops = [Op(x) for x in lines]
    uppers = sum(not o.lower for o in ops)
    rng = random.Random(1)
    best = None
    for ii in range(uppers, uppers + 12):
        for k in range(4000):
            cur, extra = ops, 0
            for _ in range(6):
                got = attempt(cur, ii, carry, rng)
                if got is None:
                    break
                t, slot = got
                regs, long = allocate(cur, t, ii, free, carry)
                if regs is not None:
                    stages = max(t) // ii + 1
                    # room for the pointers, the count and their order
                    empty = [c for c in range(ii) if ('L', c) not in slot]
                    need = len(ptr) + 1
                    if len([c for c in empty if c <= ii - 5]) >= need and (best is None or stages < best[0]):
                        best = (stages, ii, cur, t, slot, regs, empty)
                    break
                if not long:
                    break
                extra += 1
                cur = split(cur, t, ii, long, extra)
        if best:
            break
    if not best:
        sys.exit('no schedule')
    stages, ii, ops, t, slot, regs, empty = best
    # pointer steps go in idle lower slots; offsets below follow
    at = {}
    pool = [c for c in empty if c <= ii - 5]
    for k in list(ptr) + ['count']:
        at[k] = pool.pop()
    up, lo = ['NOP'] * ii, ['NOP'] * ii
    for i, o in enumerate(ops):
        c, s = t[i] % ii, t[i] // ii
        a = list(o.args)
        if o.mem and o.mem[1] in ptr:
            reg, step = ptr[o.mem[1]]
            d = o.mem[0] - s * step - (step if c > at[o.mem[1]] else 0)
            a[-1] = '%d(%s)' % (d, reg)
        text = o.name + ' ' + ', '.join(re.sub(r'%([a-z]+\d+)', lambda m: regs[m[1]], x) if '%' in x else x for x in a)
        (lo if o.lower else up)[c] = text
    for k, (reg, step) in ptr.items():
        lo[at[k]] = 'iaddiu %s, %s, %d' % (reg, reg, step)
    lo[at['count']] = 'isubiu %s, %s, 1' % (opt['count'], opt['count'])
    lo[ii - 2] = 'ibgtz %s, %s' % (opt['count'], opt['NAME'])
    print('%s: %d cycles an iteration, %d stages (%d operations, %d of them upper)' % (opt['NAME'], ii, stages, len(ops), uppers))
    code = ['; [code] stages=%d: %d cycles an iteration (tools/vu_loop.py)' % (stages, ii), opt['NAME'] + ':']
    return code + ['\t' + u + '\t' * max(1, 5 - len(u) // 8) + l for u, l in zip(up, lo)]


def main():
    check = sys.argv[1] == '--check'            # (the tests: the code is the one its comments give)
    path = sys.argv[-1]
    src = open(path).read().split('\n')
    out, i = [], 0
    while i < len(src):
        m = re.match(r'; \[loop (\w+) (.*)\]$', src[i])
        if not m or m[1] == 'end':
            out.append(src[i]); i += 1
            continue
        body = []
        out.append(src[i]); i += 1
        while not src[i].startswith('; [code]') and not src[i].startswith('; [loop end]'):
            out.append(src[i])
            line = src[i][1:].strip()
            if src[i].startswith(';\t') and line:
                body.append(re.sub(r'\s+;.*$', '', line))
            i += 1
        while not src[i].startswith('; [loop end]'):
            i += 1
        out += generate(body, 'NAME=' + m[1] + ' ' + m[2])
        out.append(src[i]); i += 1
    if check:
        sys.exit(0 if out == src else '%s: run tools/vu_loop.py over it' % path)
    open(path, 'w').write('\n'.join(out))


if __name__ == '__main__':
    main()
