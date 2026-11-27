#!/usr/bin/env python3
"""Swap recompiled guest functions for native replacements (gensrc step).

    native_overrides.py LIST < generated.c > patched.c

LIST (runtime/native/overrides.txt) has one override per line:

    <guest address> <variant prefix> <native function>

e.g.  80061768 ov_00010000_942557F1_DB1FA59F nat_80061768

The variant prefix pins the override to one code image (overlay + CRC): the
dispatcher only runs that symbol when exactly those bytes are in RAM, so a
native function can never run for different code. For each override found in
this translation unit, the recompiled definition is renamed <symbol>__recomp
and a wrapper with the original name is appended. The wrapper runs the native
function when the call enters at the function's prologue and the recompiled
body for resume entries (continuations after a call made by the recompiled
body). Host builds with AC3_NATIVE_CHECK route prologue entries through
ac3_native_check(), which compares the two.
"""
import re
import sys


def load(path):
    out = []
    for line in open(path):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        addr, prefix, fn = line.split()
        out.append((int(addr, 16), prefix, fn))
    return out


def main():
    overrides = load(sys.argv[1])
    src = sys.stdin.read()
    tail = []
    for addr, prefix, fn in overrides:
        sym = "%s_func_%08X" % (prefix, addr)
        pat = re.compile(r"^void %s\((CPUState\*(?: __restrict)? cpu)\)\n\{" % re.escape(sym), re.M)
        m = pat.search(src)
        if not m:
            continue
        params = m.group(1)
        src = src[:m.start()] + "void %s__recomp(%s)\n{" % (sym, params) + src[m.end():]
        tail.append("""
/* native override (runtime/native/overrides.txt) */
void %(fn)s(CPUState *__restrict cpu);
#ifdef AC3_NATIVE_CHECK
extern int g_native_ref;
void ac3_native_check(CPUState *cpu, uint32_t entry, void (*nat)(CPUState *));
#endif
void %(sym)s(%(params)s)
{
    if (cpu->pc == 0u || cpu->pc == 0x%(addr)08Xu) {
#ifdef AC3_NATIVE_CHECK
        if (!g_native_ref) { ac3_native_check(cpu, 0x%(addr)08Xu, %(fn)s); return; }
#else
        %(fn)s(cpu); return;
#endif
    }
    %(sym)s__recomp(cpu);
}
""" % dict(fn=fn, sym=sym, params=params, addr=addr))
    sys.stdout.write(src)
    sys.stdout.write("".join(tail))


if __name__ == "__main__":
    main()
