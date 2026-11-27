#!/usr/bin/env python3
"""Remove upstream's PC-renderer paths from translated game code.

    strip_pc.py FILE.c [--drop-func NAME ...]

Upstream AC3-decomp records exact vertex positions and lighting for its
Vulkan renderer behind flags that are always off in the game itself
(precise mode, model/terrain/fx exact capture, renderer hints). This removes
  - `if (FLAG ...) stmt` where the condition starts with one of those flags
    (an `else` branch, if any, is kept in its place),
  - whole functions named with --drop-func.
Statements are found with the same tokenizer as cxx2c.py, so nested blocks
and else chains are handled.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cxx2c import tokenize, untok, sig, match, statement_end  # noqa: E402

PC_FLAGS = ("g_terrain_exact_on", "g_model_exact_on", "g_fx_on", "g_gte_precise", "NULL",
            "g_terrain_tiles", "exact[0]", "known")


def is_pc_condition(cond):
    """True when the condition can only hold with a PC renderer feature on:
    it is one of the flags, or starts with `FLAG &&`."""
    for f in PC_FLAGS:
        if cond == f or cond.startswith(f + " &&") or cond.startswith(f + "&&"):
            return True
    return False


def strip_ifs(text):
    toks = tokenize(text)
    out, i, n, removed = [], 0, len(toks), 0
    while i < n:
        if toks[i][1] == "if" and toks[i][0] == "id":
            p = sig(toks, i + 1)
            if p < n and toks[p][1] == "(":
                close = match(toks, p, "(", ")")
                cond = untok(toks[p + 1:close]).strip()
                if is_pc_condition(cond):
                    end = statement_end(toks, close + 1)
                    k = sig(toks, end)
                    if k < n and toks[k][1] == "else":
                        else_end = statement_end(toks, k + 1)
                        out.append(("id", untok(toks[k + 1:else_end])))
                        i = else_end
                    else:
                        i = end
                    removed += 1
                    continue
        out.append(toks[i])
        i += 1
    return untok(out), removed


def drop_function(text, name):
    m = re.search(r"^(?:/\*[^\n]*\*/\n)?(?:static )?[\w\s\*]+?\b%s\s*\([^)]*\)\s*\{" % re.escape(name), text, re.M)
    if not m:
        return text, False
    toks = tokenize(text[m.end() - 1:])
    close = match(toks, 0, "{", "}")
    end = m.end() - 1 + len(untok(toks[:close + 1]))
    return text[:m.start()] + text[end:].lstrip("\n"), True


def main():
    path = sys.argv[1]
    drops = sys.argv[sys.argv.index("--drop-func") + 1:] if "--drop-func" in sys.argv else []
    text = open(path).read()
    for d in drops:
        text, ok = drop_function(text, d)
        print("%s: %s %s" % (path, "dropped" if ok else "NOT FOUND", d))
    text, removed = strip_ifs(text)
    open(path, "w").write(text)
    print("%s: removed %d PC-only if statements" % (path, removed))


if __name__ == "__main__":
    main()
