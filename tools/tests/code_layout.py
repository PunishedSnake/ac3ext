#!/usr/bin/env python3
"""The order of the game's functions in memory (development tool).

    make -f Makefile.native CONSOLE=1 EXTRA=-g BUILD=build/layout
    python3 tools/tests/code_layout.py build/layout/ac3link.elf \\
        RAM.BIN VRAM.BIN [RAM2.BIN VRAM2.BIN ...] [--seconds 900]

The EE's instruction cache holds 16 KB in two ways; a picture of flight goes
through some 600 KB of code. What decides how often a line has to come from
memory again is which functions that call each other, or take turns, lie on
the same 8 KB. The linker's own order is as good as a shuffled one.

This flies on from memory dumps on the PC (flight_cost.py's build), notes
which code runs, finds the same source lines in the EE's program, and
searches for an order with the fewest misses in a model of the cache. It is
written to game/platform/ps2/text_order.ld, which ac3.ld includes: names
only. A function that changes its size moves all that follow it: an old
order does no harm, it only slowly loses its point. Make a new one before a
release that is about speed.

The dumps are the user's own game data and stay out of the repository.
Needs gcc, valgrind and numpy on x86-64 Linux, and the EE tools."""
import argparse
import bisect
import collections
import ctypes
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np

import flight_cost

HERE = Path(__file__).resolve().parent
OUT = HERE.parents[1] / "game/platform/ps2/text_order.ld"
EE = "mips64r5900el-ps2-elf-"


def plain(name):
    """a function's name without what the compiler hangs on its copies"""
    return re.sub(r"(\.(constprop|part|isra|cold)(\.\d+)?|\.lto_priv\.\d+)+$", "", name)


def functions(nm, elf):
    rows = set()
    for line in subprocess.run([nm, "-S", elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "tTwW":
            rows.add((int(p[0], 16), int(p[1], 16), p[3]))
    return sorted(rows)


def line_table(objdump, elf, low, high):
    """addresses, and the source line the code from each on belongs to"""
    at, line = [], []
    with subprocess.Popen([objdump, "--dwarf=decodedline", elf], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True) as run:
        for row in run.stdout:
            p = row.split()
            if len(p) >= 3 and p[2].startswith("0x") and p[1].isdigit() and low <= int(p[2], 16) < high:
                at.append(int(p[2], 16))
                line.append(p[0] + ":" + p[1])
    order = np.argsort(np.array(at, dtype=np.int64), kind="stable")
    at, line = np.array(at, dtype=np.int64)[order], np.array(line, dtype=object)[order]
    keep = np.ones(len(at), bool)
    keep[:-1] = at[1:] != at[:-1]
    return at[keep], line[keep]


class Program:
    """The EE's program: functions by number, and where a line's code is in each."""
    def __init__(self, elf):
        self.all = functions(EE + "nm", elf)
        symbols = subprocess.run([EE + "nm", elf], capture_output=True, text=True, check=True).stdout
        self.text = int(re.search(r"^(\w+) \w _ftext$", symbols, re.M)[1], 16)          # (ac3.ld)
        code = [f for f in self.all if self.text <= f[0] < 0x2000000]
        self.at, self.line = line_table(EE + "objdump", elf, self.text, code[-1][0] + code[-1][1])
        self.named = collections.defaultdict(list)
        for a, size, name in code:
            self.named[plain(name)].append((size, name, a))
        for rows in self.named.values():
            rows.sort(reverse=True)
        self.number, self.used, self.cache = {}, [], {}
        # what the linker script can move: functions with a section of their
        # own (a library's have none); one line of it moves all of that name
        self.sections = set()
        for obj in Path(elf).parent.rglob("*.o"):
            self.sections.update(re.findall(r" \.text\.(?:hot\.)?(\S+) ", subprocess.run([EE + "objdump", "-h", str(obj)], capture_output=True, text=True).stdout))
        self.same = collections.defaultdict(list)
        for a, size, name in code:
            self.same[name].append((a, (size + 7) & ~7))

    def room(self, name, at):
        """(what the functions of this name take up, where the one at `at` begins in it)"""
        return sum(s for _, s in self.same[name]), sum(s for a, s in self.same[name] if a < at)

    def find(self, name):
        if name in self.cache:
            return self.cache[name]
        rows = self.named.get(plain(name)) or self.named.get(re.sub(r"\.\d+$", "", plain(name)))
        found = None
        if rows:
            size, ee, a = ([r for r in rows if r[1] == name] or rows)[0]
            if ee not in self.number:
                self.number[ee] = len(self.used)
                self.used.append((ee, size, a))
            i, j = np.searchsorted(self.at, [a, a + size])
            runs = collections.defaultdict(list)
            for q in range(i, j):
                end = self.at[q + 1] if q + 1 < j else a + size
                runs[self.line[q]].append((int(self.at[q] - a), int(end - a)))
            found = (self.number[ee], size, runs)
        self.cache[name] = found
        return found


def translate(trace, host, program):
    """a trace of the PC's code as (function, first byte, last byte) of the EE's"""
    code = functions("nm", host)
    start = np.array([f[0] for f in code], dtype=np.int64)
    at, line = line_table("objdump", host, code[0][0], code[-1][0] + code[-1][1])
    places, which = np.unique(trace, return_inverse=True)
    # a place: the function, its candidates (the line's code, all copies of an
    # unrolled loop among them), or where it would be if the code were as dense
    where = []
    for pc in places:
        k = bisect.bisect_right(start, pc) - 1
        found = program.find(code[k][2]) if k >= 0 and pc < code[k][0] + max(code[k][1], 1) else None
        if not found:
            where.append(None)
            continue
        f, size, runs = found
        i = bisect.bisect_right(at, pc) - 1
        rows = runs.get(line[i]) if i >= 0 else None
        if not rows:
            about = min(int((pc - code[k][0]) * size / code[k][1]), size - 1)
            rows = [(about, max(about, min(int(about + 16 * size / code[k][1]), size) - 1) + 1)]
        where.append((f, rows))
    # code runs on: of several, the next one after where the function was
    last, out = {}, []
    for w in which.tolist():
        if where[w] is None:
            continue
        f, rows = where[w]
        was = last.get(f, 0)
        a, b = rows[0] if len(rows) == 1 else min(rows, key=lambda r: r[0] - was if r[1] > was else was - r[0] + 128)
        last[f] = a
        out.append((f, a, max(a, b - 1)))
    print(f"  {len(out) / len(which):.1%} of the code found in the EE's program")
    f, lo, hi = np.array(out, np.int32).T
    new = np.ones(len(f), bool)
    new[1:] = (f[1:] != f[:-1]) | (lo[1:] >> 6 != lo[:-1] >> 6) | (hi[1:] >> 6 != hi[:-1] >> 6)
    return [np.ascontiguousarray(x[new]) for x in (f, lo, hi)]


def chains(traces, sizes):
    """a first order: functions that follow each other joined into chains (Pettis and Hansen)"""
    weight, count = collections.Counter(), np.zeros(len(sizes))
    for f, _, _ in traces:
        count += np.bincount(f, minlength=len(sizes))
        s = f[np.concatenate([[True], f[1:] != f[:-1]])]
        pairs = np.stack([np.minimum(s[1:], s[:-1]), np.maximum(s[1:], s[:-1])], 1)
        for (a, b), n in zip(*np.unique(pairs, axis=0, return_counts=True)):
            weight[int(a), int(b)] += int(n)
    chain, owner = {i: [i] for i in range(len(sizes))}, list(range(len(sizes)))
    for (a, b), _ in weight.most_common():
        x, y = owner[a], owner[b]
        if x == y:
            continue
        p, q = chain[x], chain.pop(y)
        i, j = p.index(a), q.index(b)
        ends = [(len(p) - 1 - i + j, p + q), (i + j, p[::-1] + q), (len(p) - 1 - i + len(q) - 1 - j, p + q[::-1]), (i + len(q) - 1 - j, q + p)]
        chain[x] = min(ends, key=lambda e: e[0])[1]
        for k in q:
            owner[k] = x
    dense = sorted(chain.values(), key=lambda c: -sum(count[k] for k in c) / sum(sizes[k] for k in c))
    return [k for c in dense for k in c]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("elf", help="ac3link.elf of a build with EXTRA=-g")
    p.add_argument("dumps", type=Path, nargs="+", metavar="RAM.BIN VRAM.BIN")
    p.add_argument("--warm", type=int, default=14)
    p.add_argument("--pictures", type=int, default=3)
    p.add_argument("--seconds", type=float, default=900)
    p.add_argument("--seed", type=int, default=1)
    p.add_argument("--traces", type=Path, help="a folder to keep the traces in, or to take them from")
    p.add_argument("--start", type=Path, help="an order to begin with (an older text_order.ld)")
    p.add_argument("--out", type=Path, default=OUT)
    a = p.parse_args()
    if len(a.dumps) % 2:
        p.error("pairs of a RAM and a VRAM dump")
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        keep = a.traces or tmp
        keep.mkdir(parents=True, exist_ok=True)
        host = keep / "flight"
        for name, flags in (("filter", ["-DFILTER"]), ("layout.so", ["-shared", "-fPIC", "-march=native"])):
            subprocess.run(["gcc", "-O3", *flags, "-o", str(tmp / name), str(HERE / "code_layout.c"), "-lm"], check=True)
        if not host.exists():
            (tmp / "src").mkdir()
            (tmp / "out").mkdir()
            flight_cost.tree(None, tmp / "src")
            host.write_bytes(flight_cost.build(tmp / "src", tmp / "out").read_bytes())
            host.chmod(0o755)
        (tmp / "cfg").write_text("".join(f"{k}={v}\n" for k, v in flight_cost.SETTINGS.items()))
        mark = [r.split()[0] for r in subprocess.run(["nm", str(host)], capture_output=True, text=True).stdout.splitlines() if r.endswith(" g_flight_mark")][0]
        program, traces = Program(a.elf), []
        for i, (ram, vram) in enumerate(zip(a.dumps[::2], a.dumps[1::2])):
            raw = keep / f"trace{i}"
            if not raw.exists():
                print(f"{ram}: flying (some minutes)", flush=True)
                log, end = os.pipe()
                note = subprocess.Popen([str(tmp / "filter"), mark, str(raw)], stdin=log)
                subprocess.run(["setarch", "-R", "valgrind", "--tool=lackey", "--trace-mem=yes", f"--log-fd={end}", str(host), str(ram.resolve()),
                                str(vram.resolve()), str(a.warm), str(a.pictures)], pass_fds=[end], check=True,
                               env=dict(os.environ, CFG=str(tmp / "cfg")), stdout=subprocess.DEVNULL)
                os.close(end)
                os.close(log)
                note.wait()
            print(ram)
            traces.append(translate(np.fromfile(raw, dtype=np.uint32).astype(np.int64), str(host), program))
        code = ctypes.CDLL(str(tmp / "layout.so"))
        movable = [k for k, (name, _, _) in enumerate(program.used) if name in program.sections]
        rooms = [program.room(name, at) for name, _, at in program.used]
        room, lead = (np.array([r[i] for r in rooms], np.int32) for i in (0, 1))
        code.layout_misses.restype, code.layout_anneal.restype = ctypes.c_long, ctypes.c_double
        ptr = lambda x: x.ctypes.data_as(ctypes.c_void_p)
        sizes = np.array([s for _, s, _ in program.used], np.int32)

        def misses(base):
            base = np.ascontiguousarray(base, dtype=np.int64)
            return [code.layout_misses(len(f), ptr(f), ptr(lo), ptr(hi), ptr(base), None) // a.pictures for f, lo, hi in traces]

        there = np.array([at for _, _, at in program.used], np.int64)
        def place(order):
            base, at = there.copy(), program.text
            for k in order:
                base[k] = at + lead[k]
                at += room[k]
            return base
        print(f"{len(sizes)} functions, {sizes.sum() / 1024:.0f} KB; misses a picture as linked: {misses(there)}")
        order = np.array([k for k in chains(traces, sizes) if k in set(movable)], np.int32)
        print(f"in chains: {misses(place(order))}", flush=True)
        if a.start:
            number = {name: k for k, (name, _, _) in enumerate(program.used)}
            old = [number[n] for n in re.findall(r"\*\(\.text\.([^\s)]+)", a.start.read_text()) if number.get(n) in movable]
            order = np.array(old + [k for k in order if k not in set(old)], np.int32)
            print(f"from {a.start}: {misses(place(order))}", flush=True)
        columns = [(ctypes.c_void_p * len(traces))(*[ptr(t[k]) for t in traces]) for k in range(3)]
        code.layout_anneal(len(sizes), len(order), ptr(room), ptr(lead), ptr(there), ptr(order), len(traces), (ctypes.c_int * len(traces))(*[len(t[0]) for t in traces]),
                           *columns, ctypes.c_double(a.seconds), ctypes.c_uint64(a.seed), ctypes.c_double(400.0 * len(traces)))
        print(f"after {a.seconds:.0f} s: {misses(place(order))}")
        a.out.write_text("/* The functions a picture of flight runs, in the order tools/tests/code_layout.py\n"
                         " * found for the EE's instruction cache. Included by ac3.ld. (.hot: what GCC\n"
                         " * calls the section when the profile says that it runs often.) */\n" +
                         "".join(f"*(.text.{program.used[k][0]} .text.hot.{program.used[k][0]})\n" for k in order))
        print(a.out)


if __name__ == "__main__":
    main()
