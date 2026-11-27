#!/usr/bin/env python3
"""First-pass translation of upstream AC3-decomp game code (C++) to C.

    cxx2c.py <AC3-decomp>/engine <out dir>

Translates every member of `ac3::sim::Game` (engine/sim/game/**.cpp) into a C
file under <out dir>/, mirroring the upstream file layout, plus:

    <out dir>/game_protos.h    prototypes of every translated function
    <out dir>/game_vars.h/.c   Game data members as globals
    <out dir>/bridge_weak.inc  weak C++ wrappers for every function (host only)

The output is a starting point: it compiles as GNU C11, behaves like the
upstream code (verified by per-field hashes, tools/reference/hybrid) and is
then reviewed by hand: names, comments, dead PC-renderer paths removed.

What it does mechanically:
  - member functions -> free functions; `Game::` dropped; const dropped
  - m.r32(...)/w32/...  -> mem_r32(...)/...         (core/mem.h)
  - hw->x(...)          -> psx_x(...)               (core/hw.h)
  - gte.x(...)          -> gte_x(...)               (core/gte.h)
  - Frame f(*this, n) / f.at(o) -> GUEST_FRAME(f, n) / FRAME_AT(f, o)
  - cover(0x...)        -> removed; the first becomes a /* 800xxxxx */ note
  - static_cast<T>(e)   -> ((T)(e)); nullptr -> NULL; auto -> __auto_type
  - std::min/max/clamp/abs/swap -> AC3_MIN/... (port.h); std::math -> C math
  - lambdas [&](...){}  -> GNU C nested functions, typed from clang's AST
  - range-for over { list } and arrays -> index loops
  - reference parameters -> pointers (definitions and call sites)
  - default arguments filled in at call sites; overloads renamed
  - Game data members -> globals (sp & co. -> g_ac3 fields)
Anything it cannot translate is left with an `AC3_TODO` marker.
"""
import json
import os
import re
import subprocess
import sys

ENGINE = OUT = GAME = None   # set by main() when run as a program


def setup(engine, out):
    global ENGINE, OUT, GAME
    ENGINE, OUT = os.path.abspath(engine), os.path.abspath(out)
    GAME = os.path.join(ENGINE, "sim", "game")
HERE = os.path.dirname(os.path.abspath(__file__))

# --------------------------------------------------------------------------- tokens
TOKEN = re.compile(r"""
    (?P<ws>\s+)
  | (?P<comment>//[^\n]*|/\*.*?\*/)
  | (?P<str>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')
  | (?P<num>0[xX][0-9a-fA-F']+[uUlL]*|\d[\d']*\.?\d*(?:[eE][+-]?\d+)?[uUlLfF]*|\.\d+[fF]?)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<op>::|->|<<=|>>=|<=>|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|\.\.\.|[{}()\[\];,.<>=+\-*/%&|^!~?:\#])
""", re.S | re.X)


def tokenize(text):
    out, pos = [], 0
    while pos < len(text):
        m = TOKEN.match(text, pos)
        if not m:
            out.append(("op", text[pos])); pos += 1; continue
        kind = m.lastgroup
        out.append((kind, m.group()))
        pos = m.end()
    return out


def untok(toks):
    return "".join(t[1] for t in toks)


def sig(toks, i):
    """Index of the next significant token at or after i."""
    while i < len(toks) and toks[i][0] in ("ws", "comment"):
        i += 1
    return i


def match(toks, i, open_, close):
    """Index of the token closing the bracket at i."""
    depth = 0
    for j in range(i, len(toks)):
        v = toks[j][1]
        if toks[j][0] in ("ws", "comment", "str"):
            continue
        if v == open_:
            depth += 1
        elif v == close:
            depth -= 1
            if depth == 0:
                return j
    raise ValueError("unbalanced " + open_)


def split_args(toks):
    """Split a token list on top-level commas."""
    args, cur, depth = [], [], 0
    for t in toks:
        v = t[1]
        if t[0] == "op" and v in "([{":
            depth += 1
        elif t[0] == "op" and v in ")]}":
            depth -= 1
        if depth == 0 and t[0] == "op" and v == ",":
            args.append(cur); cur = []
        else:
            cur.append(t)
    if cur or args:
        args.append(cur)
    return args


# --------------------------------------------------------------------------- class declarations
def read(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def class_declarations():
    """Parse the Game class (game.hpp + ports/*.inc): functions and data members."""
    text = read(os.path.join(GAME, "game.hpp"))
    inc_dir = os.path.join(GAME, "ports")
    # inline the .inc files where the class includes them
    def inline(m):
        return read(os.path.join(ENGINE, m.group(1)))
    text = re.sub(r'#include "(sim/game/ports/[^"]+\.inc)"', inline, text)
    text = re.sub(r'#include "(sim/game/ports/[^"]+\.inc)"', inline, text)
    start = text.index("class Game {")
    body_start = text.index("{", start)
    toks = tokenize(text[body_start:])
    end = match(toks, 0, "{", "}")
    toks = toks[1:end]
    funcs, members, nested = {}, {}, []
    i = 0
    stmt = []
    depth = 0
    while i < len(toks):
        t = toks[i]
        v = t[1]
        if t[0] == "op" and v == "{":
            # nested type or inline function body: skip it (remember nested types)
            j = match(toks, i, "{", "}")
            head = untok(stmt).strip()
            if re.match(r"(struct|class)\s+\w+", head):
                nested.append((head, untok(toks[i:j + 1])))
                stmt = []
                k = sig(toks, j + 1)
                i = k + 1 if k < len(toks) and toks[k][1] == ";" else j + 1
                continue
            if "(" in head:  # inline member function
                funcs_add(funcs, head + ";", inline_body=untok(toks[i:j + 1]))
                stmt = []
                i = j + 1
                continue
            stmt.extend(toks[i:j + 1]); i = j + 1; continue
        if t[0] == "op" and v == ";":
            decl = untok(stmt).strip()
            stmt = []
            i += 1
            if not decl or decl.startswith(("public", "private", "protected", "#")):
                continue
            decl = re.sub(r"^(public|private|protected):\s*", "", decl)
            if "(" in decl and not re.search(r"=\s*\{", decl) and not decl.startswith(("using", "friend")):
                funcs_add(funcs, decl + ";")
            else:
                members_add(members, decl)
            continue
        if t[0] == "op" and v == ":" and untok(stmt).strip() in ("public", "private", "protected"):
            stmt = []; i += 1; continue
        if t[0] == "comment":
            i += 1; continue
        stmt.append(t)
        i += 1
    return funcs, members, nested


FUNC_DECL = re.compile(r"^(?P<pre>(?:static\s+|virtual\s+|inline\s+|constexpr\s+)*)(?P<ret>[\w:<>,\s\*&]+?)\s*\b(?P<name>~?\w+)\s*\((?P<params>.*)\)\s*(?:const)?\s*(?:noexcept)?\s*(?:override)?\s*;$", re.S)


def parse_params(text):
    text = text.strip()
    if not text or text == "void":
        return []
    out = []
    for p in split_args(tokenize(text)):
        s = untok(p).strip()
        default = None
        # default value: top-level '='
        depth = 0
        for k, ch in enumerate(s):
            if ch in "([{<": depth += 1
            elif ch in ")]}>": depth -= 1
            elif ch == "=" and depth == 0 and s[k + 1:k + 2] != "=" and s[k - 1:k] not in "!<>=":
                default = s[k + 1:].strip(); s = s[:k].strip(); break
        m = re.match(r"^(.*?)(\w+)\s*(\[[^\]]*\])?$", s)
        if m and m.group(1).strip():
            ptype, pname, arr = m.group(1).strip(), m.group(2), m.group(3) or ""
        else:
            ptype, pname, arr = s, "", ""
        out.append({"type": ptype, "name": pname, "array": arr, "default": default})
    return out


def funcs_add(funcs, decl, inline_body=None):
    decl = " ".join(decl.split())
    m = FUNC_DECL.match(decl)
    if not m:
        return
    name = m.group("name")
    if name in ("Game", "~Game", "operator"):
        return
    entry = {"ret": m.group("ret").strip(), "params": parse_params(m.group("params")),
             "static": "static" in m.group("pre"), "inline": inline_body}
    funcs.setdefault(name, []).append(entry)


def members_add(members, decl):
    decl = " ".join(decl.split())
    decl = re.sub(r"\s*=\s*[^,]*?(?=,|$)", "", decl)  # drop initialisers
    decl = re.sub(r"\{[^}]*\}", "", decl)
    m = re.match(r"^(static\s+)?(constexpr\s+)?([\w:<>,\s\*&]+?)\s+(\w.*)$", decl)
    if not m:
        return
    mtype = m.group(3).strip()
    for part in m.group(4).split(","):
        part = part.strip()
        mm = re.match(r"^(\**)(\w+)\s*((?:\[[^\]]*\])*)$", part)
        if mm:
            members[mm.group(2)] = {"type": mtype + mm.group(1), "array": mm.group(3),
                                    "static": bool(m.group(1)), "constexpr": bool(m.group(2))}


# --------------------------------------------------------------------------- type mapping
CTYPES = {"std::size_t": "size_t", "std::uint32_t": "u32", "std::int32_t": "s32", "std::uint8_t": "u8",
          "std::uint16_t": "u16", "std::int16_t": "s16", "std::int64_t": "s64", "std::uint64_t": "u64"}


def ctype(t):
    t = t.strip()
    for k, v in CTYPES.items():
        t = t.replace(k, v)
    t = re.sub(r"\bunsigned int\b", "u32", t)
    t = re.sub(r"(?<![\w])int(?![\w])", "s32", t) if t in ("int", "const int") else t
    return t


# Upstream names that clash with the C library or with our own modules.
RENAME = {
    "kEnginePage": "K_ENGINE_PAGE",
    "memset": "lib_memset", "rand": "lib_rand", "distance": "vec_distance",
    "boot": "up_boot", "main_loop": "up_main_loop", "run_phase": "up_run_phase",
}

# Game data members that are core state in C.
STATE = {"sp": "g_ac3.sp", "part_target": "g_ac3.phase_fn", "phase_result": "g_ac3.phase_result",
         "reg_s0": "g_ac3.saved_s0", "reg_ra": "g_ac3.saved_ra", "reg_s4": "g_ac3.saved_s4",
         "cop0": "g_ac3.cop0"}

# Members that only exist for the PC renderer / tooling: constant in C.
CONST_MEMBERS = {"hw": "PSX_HW_PRESENT", "player_settings": "NULL", "hints": "NULL",
                 "script_observer": "NULL", "track_coverage": "false", "smooth_on": "false"}

STD_FUNCS = {"min": "AC3_MIN", "max": "AC3_MAX", "clamp": "AC3_CLAMP", "abs": "AC3_ABS", "swap": "AC3_SWAP",
             "memcpy": "memcpy", "memset": "memset", "memcmp": "memcmp", "strlen": "strlen", "printf": "printf",
             "snprintf": "snprintf", "sqrt": "sqrt", "atan2": "atan2", "floor": "floor", "ceil": "ceil",
             "lround": "lround", "llround": "llround", "round": "round", "sin": "sin", "cos": "cos",
             "fabs": "fabs", "pow": "pow", "fmod": "fmod", "trunc": "trunc", "lrint": "lrint",
             "countl_zero": "AC3_CLZ32", "countr_zero": "AC3_CTZ32", "popcount": "__builtin_popcount",
             "fmin": "fmin", "fmax": "fmax", "isfinite": "isfinite", "hypot": "hypot", "exp": "exp", "log": "log",
             "abort": "abort", "strcmp": "strcmp"}


# --------------------------------------------------------------------------- translation of one body
class Ctx:
    def __init__(self, funcs, members, lambdas, consts):
        self.funcs = funcs            # name -> [decl]
        self.members = members        # name -> info
        self.lambdas = lambdas        # "line" -> ["ret (params) const"]
        self.consts = consts          # kName -> C macro name
        self.todo = 0
        self.uid = 0
        self.fs = None
        self.in_member = True
        self.ctx_kinds = {}

    def todo_mark(self, what):
        self.todo += 1
        return " AC3_TODO(%s) " % what


def kname(name):
    """kPadBase -> K_PAD_BASE"""
    core = name[1:]
    core = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", core)
    core = re.sub(r"(?<=[A-Z])(?=[A-Z][a-z])", "_", core)
    return "K_" + core.upper()


def gname(name):
    core = name[1:]
    core = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", core)
    core = re.sub(r"(?<=[A-Z])(?=[A-Z][a-z])", "_", core)
    return "G_" + core.upper()


def line_of(toks, i, base_line):
    return base_line + sum(t[1].count("\n") for t in toks[:i])


def translate_body(toks, ctx, base_line, local_names, ref_params):
    """Rewrite a function body token list (including its braces)."""
    out = []
    i = 0
    n = len(toks)
    while i < n:
        kind, v = toks[i]
        if kind in ("ws", "comment", "str", "num"):
            out.append(toks[i]); i += 1; continue
        nxt = sig(toks, i + 1)
        nv = toks[nxt][1] if nxt < n else ""

        # cover(0x...);  -> dropped
        if v == "cover" and nv == "(":
            close = match(toks, nxt, "(", ")")
            semi = sig(toks, close + 1)
            i = semi + 1 if semi < n and toks[semi][1] == ";" else close + 1
            continue

        # Frame f(*this, n);
        if v == "Frame" and kind == "id":
            m = re.match(r"\s*(\w+)\s*\(\s*\*\s*this\s*,\s*(.*?)\)\s*;", untok(toks[i + 1:i + 40]), re.S)
            if m:
                out.append(("id", "GUEST_FRAME(%s, %s);" % (m.group(1), m.group(2))))
                consumed = len(m.group(0))
                acc, j = 0, i + 1
                while acc < consumed:
                    acc += len(toks[j][1]); j += 1
                i = j
                continue

        # X.at(o) for frames
        if kind == "id" and nv == "." and v in local_names.get("__frames__", ()):
            k = sig(toks, nxt + 1)
            if toks[k][1] == "at":
                p = sig(toks, k + 1)
                close = match(toks, p, "(", ")")
                inner = translate_body(toks[p + 1:close], ctx, base_line, local_names, ref_params)
                fv = "*" + v if v in ref_params else v
                out.append(("id", "FRAME_AT(%s, %s)" % (fv, untok(inner))))
                i = close + 1
                continue

        # helper context parameters: Game& g -> drop "g."; Memory& mem -> like m
        if kind == "id" and v in ctx.ctx_kinds and nv == ".":
            if ctx.ctx_kinds[v] == "game":
                i = nxt + 1
                continue
            v = "m"
        if kind == "id" and v == "m" and nv == "." and "m" in ctx.ctx_kinds:
            pass
        # m.r32(  hw->x(  gte.x(
        if kind == "id" and v in ("m", "hw", "gte") and nv in (".", "->") and (v not in local_names or v in ctx.ctx_kinds or v == "m" and "m" not in local_names):
            k = sig(toks, nxt + 1)
            member = toks[k][1]
            if v == "m":
                special = {"ram": "g_mem_ram", "scratch": "g_mem_scratch"}
                if member in special:
                    p = sig(toks, k + 1)
                    close = match(toks, p, "(", ")")
                    out.append(("id", special[member])); i = close + 1; continue
                out.append(("id", "mem_" + member)); i = k + 1; continue
            if v == "hw":
                out.append(("id", "psx_" + member)); i = k + 1; continue
            if v == "gte":
                p = sig(toks, k + 1)
                if p < n and toks[p][1] == "(":
                    out.append(("id", "gte_" + member)); i = k + 1; continue
                out.append(("id", "g_gte_" + member)); i = k + 1; continue

        # static_cast<T>(e)
        if v in ("static_cast", "reinterpret_cast", "const_cast") and nv == "<":
            close_t = nxt
            depth = 0
            for j in range(nxt, n):
                if toks[j][1] == "<": depth += 1
                elif toks[j][1] == ">": depth -= 1
                elif toks[j][1] == ">>": depth -= 2
                if depth <= 0:
                    close_t = j; break
            ttext = untok(toks[nxt + 1:close_t]).strip()
            p = sig(toks, close_t + 1)
            close = match(toks, p, "(", ")")
            inner = translate_body(toks[p + 1:close], ctx, base_line, local_names, ref_params)
            out.append(("id", "((%s)(%s))" % (map_type(ttext, ctx), untok(inner))))
            i = close + 1
            continue

        # std::...
        if v == "std" and nv == "::":
            k = sig(toks, nxt + 1)
            name = toks[k][1]
            if name == "array":
                p0 = sig(toks, k + 1)
                close_t = match(toks, p0, "<", ">")
                targs = split_args(toks[p0 + 1:close_t])
                q = sig(toks, close_t + 1)
                if len(targs) == 2 and toks[q][0] == "id":
                    et = map_type(untok(targs[0]).strip(), ctx)
                    cnt = untok(translate_body(targs[1], ctx, base_line, local_names, ref_params)).strip()
                    vname = toks[q][1]
                    r = sig(toks, q + 1)
                    local_names[vname] = True
                    if toks[r][1] == "{":
                        rc = match(toks, r, "{", "}")
                        init = untok(translate_body(toks[r:rc + 1], ctx, base_line, local_names, ref_params))
                        out.append(("id", "%s %s[%s] = %s" % (et, vname, cnt, init)))
                        i = rc + 1
                        continue
                    out.append(("id", "%s %s[%s]" % (et, vname, cnt)))
                    i = q + 1
                    continue
            p = sig(toks, k + 1)
            targ = None
            if p < n and toks[p][1] == "<" and name in ("min", "max", "clamp", "abs"):
                close_t = match(toks, p, "<", ">")
                targ = untok(toks[p + 1:close_t]).strip()
                p = sig(toks, close_t + 1)
            if name in ("min", "max") and p < n and toks[p][1] == "(" and toks[sig(toks, p + 1)][1] == "{":
                close = match(toks, p, "(", ")")
                lb = sig(toks, p + 1)
                inner = translate_body(toks[lb + 1:match(toks, lb, "{", "}")], ctx, base_line, local_names, ref_params)
                out.append(("id", "AC3_%s_LIST(%s)" % (name.upper(), untok(inner).strip())))
                i = close + 1
                continue
            if name in STD_FUNCS and p < n and toks[p][1] == "(":
                close = match(toks, p, "(", ")")
                args = [translate_body(a, ctx, base_line, local_names, ref_params) for a in split_args(toks[p + 1:close])]
                args_s = ", ".join(("((%s)(%s))" % (map_type(targ, ctx), untok(a).strip())) if targ else untok(a).strip() for a in args)
                out.append(("id", "%s(%s)" % (STD_FUNCS[name], args_s)))
                i = close + 1
                continue
            out.append(("id", ctx.todo_mark("std::" + name))); i = k + 1; continue

        # wrap::add(...)
        if v == "wrap" and nv == "::":
            k = sig(toks, nxt + 1)
            out.append(("id", "wrap_" + toks[k][1])); i = k + 1; continue

        # log::warn(...)
        if v == "log" and nv == "::":
            k = sig(toks, nxt + 1)
            out.append(("id", "AC3_LOG_" + toks[k][1].upper())); i = k + 1; continue

        # g::kScene
        if v == "g" and nv == "::":
            k = sig(toks, nxt + 1)
            out.append(("id", gname(toks[k][1]))); i = k + 1; continue

        if v == "Gte" and nv == "::":
            i = nxt + 1; continue
        if v == "kEnginePage":
            out.append(("id", "K_ENGINE_PAGE")); i += 1; continue
        # Game::x
        if v == "Game" and nv == "::":
            i = nxt + 1; continue

        # lambdas: [auto|const auto] NAME = [&](...) { ... };
        if v in ("auto",) and kind == "id":
            k = sig(toks, i + 1)
            name = toks[k][1]
            eq = sig(toks, k + 1)
            br = sig(toks, eq + 1) if eq < n and toks[eq][1] == "=" else -1
            if br > 0 and toks[br][1] == "[":
                lam = translate_lambda(toks, br, name, ctx, base_line, local_names, ref_params)
                if lam:
                    text, end = lam
                    # drop a preceding 'const'
                    while out and out[-1][0] == "ws": out.pop()
                    if out and out[-1][1] == "const": out.pop()
                    out.append(("ws", "\n    ") if not out or out[-1][1] != "\n" else ("ws", ""))
                    out.append(("id", text))
                    i = end
                    continue
            out.append(("id", "__auto_type")); i += 1; continue

        # in-body struct definition: struct NAME { ... };  -> typedef so NAME works alone
        if v == "struct" and ctx.fs is not None:
            k = sig(toks, i + 1)
            b2 = sig(toks, k + 1) if k < n else n
            if k < n and toks[k][0] == "id" and b2 < n and toks[b2][1] == "{":
                bc = match(toks, b2, "{", "}")
                semi = sig(toks, bc + 1)
                ctx.fs.structs.add(toks[k][1])
                out.append(("id", struct_text("struct", toks[k][1], toks[b2:bc + 1], ctx)))
                i = semi + 1 if semi < n and toks[semi][1] == ";" else bc + 1
                continue
        # Type{...} temporaries of known structs -> compound literals
        if kind == "id" and nv == "{" and ctx.fs is not None and v in ctx.fs.structs:
            close = match(toks, nxt, "{", "}")
            inner = translate_body(toks[nxt:close + 1], ctx, base_line, local_names, ref_params)
            out.append(("id", "(%s)%s" % (v, untok(inner))))
            i = close + 1
            continue
        if v == "nullptr":
            out.append(("id", "NULL")); i += 1; continue
        if v == "this":
            out.append(("id", ctx.todo_mark("this"))); i += 1; continue
        if v == "constexpr":
            out.append(("id", "const")); i += 1; continue

        # if (const T x = expr) ...  ->  const T x = expr; if (x) ...
        if v == "if" and nv == "(":
            close = match(toks, nxt, "(", ")")
            cond = untok(toks[nxt + 1:close]).strip()
            mdecl = re.match(r"^(const\s+)?(u8|u16|u32|s8|s16|s32|bool|auto)\s+(\w+)\s*=\s*(.+)$", cond, re.S)
            if mdecl and ";" not in cond:
                vname = mdecl.group(3)
                inner_locals = dict(local_names)
                inner_locals[vname] = True
                expr = untok(translate_body(tokenize(mdecl.group(4)), ctx, base_line, local_names, ref_params))
                vt = "__auto_type" if mdecl.group(2) == "auto" else mdecl.group(2)
                end = statement_end(toks, close + 1)
                k2 = sig(toks, end)
                while k2 < n and toks[k2][1] == "else":
                    end = statement_end(toks, k2 + 1)
                    k2 = sig(toks, end)
                rest = untok(translate_body(toks[close + 1:end], ctx, base_line, inner_locals, ref_params))
                out.append(("id", "{ %s%s %s = %s; if (%s)%s }" % (mdecl.group(1) or "", vt, vname, expr.strip(), vname, rest)))
                i = end
                continue
        if v == "option" and nv == "(" and kind == "id":
            close = match(toks, nxt, "(", ")")
            out.append(("id", "0 /* PC setting */")); i = close + 1; continue
        if v == "fog_off" and nv == "(" and kind == "id":
            close = match(toks, nxt, "(", ")")
            out.append(("id", "false /* PC setting */")); i = close + 1; continue
        # range-for
        if v == "for" and nv == "(":
            res = translate_range_for(toks, i, nxt, ctx, base_line, local_names, ref_params)
            if res:
                text, end = res
                out.append(("id", text)); i = end; continue

        # constants
        if kind == "id" and v in ctx.consts and v not in local_names:
            out.append(("id", ctx.consts[v])); i += 1; continue

        # member access via '.' or '->' : leave field names alone
        prev = len(out) - 1
        while prev >= 0 and out[prev][0] in ("ws", "comment"): prev -= 1
        after_member = prev >= 0 and out[prev][1] in (".", "->")

        if kind == "id" and not after_member and v not in local_names:
            # reference parameter of this function
            if v in ref_params:
                out.append(("id", "(*%s)" % v)); i += 1; continue
            if v in STATE and nv != "(":
                out.append(("id", STATE[v])); i += 1; continue
            if v in CONST_MEMBERS and nv != "(":
                out.append(("id", CONST_MEMBERS[v])); i += 1; continue
            # call to a file-local helper (free function), with C++ lookup rules:
            # inside a member function a member of the same name hides the helper
            fs = ctx.fs
            if nv == "(" and fs and v in fs.local_funcs and not (ctx.in_member and v in ctx.funcs):
                close = match(toks, nxt, "(", ")")
                args = split_args(toks[nxt + 1:close])
                args = drop_context_args(v, args, fs)
                info = fs.local_funcs[v]
                targs = []
                kept = [p for k2, p in enumerate(info["params"]) if k2 not in info["drop"]]
                for k2, a in enumerate(args):
                    at = untok(translate_body(a, ctx, base_line, local_names, ref_params)).strip()
                    if at.startswith("{") and k2 < len(kept):
                        pt = kept[k2]["type"].replace("const", "").replace("&", "").strip()
                        if pt in fs.structs:
                            at = "(%s)%s" % (pt, at)
                    if k2 < len(kept) and "&" in kept[k2]["type"] and not (
                            "const" in kept[k2]["type"] and re.search(r"\b(u32|s32|u16|s16|u8|s8|bool|int)\b", kept[k2]["type"])):
                        at = "&(%s)" % at
                    targs.append(at)
                for k2 in range(len(args), len(kept)):
                    if kept[k2]["default"] is not None:
                        targs.append(kept[k2]["default"])
                out.append(("id", "%s(%s)" % (info["cname"], ", ".join(targs))))
                i = close + 1
                continue
            # function call to a Game member
            if nv == "(" and v in ctx.funcs:
                close = match(toks, nxt, "(", ")")
                args = [translate_body(a, ctx, base_line, local_names, ref_params) for a in split_args(toks[nxt + 1:close])]
                out.append(("id", call_text(v, args, ctx)))
                i = close + 1
                continue
            if v in ctx.members and nv != "(" and v not in STATE:
                out.append(("id", "g_" + v.rstrip("_"))); i += 1; continue
        out.append(toks[i])
        i += 1
    return out


def map_type(t, ctx):
    if t is None:
        return t
    t = ctype(t)
    t = t.replace("Gte::Exact", "Exact").replace("sim::", "")
    t = re.sub(r"\bFrame\b", "struct guest_frame", t)
    t = re.sub(r"\bstd::size_t\b", "size_t", t)
    return t


def choose_overload(name, args, ctx):
    decls = ctx.funcs[name]
    if len(decls) == 1:
        return decls[0], name
    # pick by argument count; names get the arity appended
    for d in decls:
        need = [p for p in d["params"] if p["default"] is None]
        if len(need) <= len(args) <= len(d["params"]):
            return d, overload_name(name, d, ctx)
    return decls[0], overload_name(name, decls[0], ctx)


def overload_name(name, decl, ctx):
    if name == "libc_sprintf":
        return "libc_sprintf"
    decls = ctx.funcs[name]
    if len(decls) == 1:
        return RENAME.get(name, name)
    return "%s_%d" % (RENAME.get(name, name), decls.index(decl))


def call_text(name, args, ctx):
    if name == "libc_sprintf":
        a = [untok(x).strip() for x in args]
        if len(a) == 3 and a[2].startswith("{"):
            n = len(split_args(tokenize(a[2][1:-1])))
            return "libc_sprintf(%s, %s, (const u32[])%s, %d)" % (a[0], a[1], a[2], n)
        return "libc_sprintf(%s)" % ", ".join(a)
    decl, cname = choose_overload(name, args, ctx)
    params = decl["params"]
    out = []
    for k, p in enumerate(params):
        if k < len(args):
            a = untok(args[k]).strip()
            if "&" in p["type"] and "const" not in p["type"] and not p["type"].startswith("std::"):
                a = "&(%s)" % a
            elif "&" in p["type"] and "const" in p["type"] and re.search(r"\b(u32|s32|u16|s16|u8|s8|bool|int)\b", p["type"]):
                pass  # const scalar reference: pass by value
            elif "&" in p["type"]:
                a = "&(%s)" % a
            out.append(a)
        elif p["default"] is not None:
            out.append(p["default"].replace("nullptr", "NULL"))
        else:
            out.append("AC3_TODO(missing_arg)")
    for extra in args[len(params):]:
        out.append(untok(extra).strip())
    return "%s(%s)" % (cname, ", ".join(out))


def statement_end(toks, i):
    """Index just past the statement starting at (or after) i, including else branches."""
    i = sig(toks, i)
    v = toks[i][1]
    if v == "{":
        return match(toks, i, "{", "}") + 1
    if v in ("if", "for", "while", "switch"):
        p = sig(toks, i + 1)
        close = match(toks, p, "(", ")")
        end = statement_end(toks, close + 1)
        if v == "if":
            k = sig(toks, end)
            if k < len(toks) and toks[k][1] == "else":
                end = statement_end(toks, k + 1)
        return end
    if v == "do":
        end = statement_end(toks, i + 1)
        k = sig(toks, end)  # while (...) ;
        p = sig(toks, k + 1)
        close = match(toks, p, "(", ")")
        return sig(toks, close + 1) + 1
    depth = 0
    while i < len(toks):
        t = toks[i][1]
        if toks[i][0] == "op":
            if t in "([{": depth += 1
            elif t in ")]}": depth -= 1
            elif t == ";" and depth == 0:
                return i + 1
        i += 1
    return i


def translate_lambda(toks, br, name, ctx, base_line, local_names, ref_params):
    cap_end = match(toks, br, "[", "]")
    p = sig(toks, cap_end + 1)
    if toks[p][1] == "(":
        pclose = match(toks, p, "(", ")")
        params = untok(toks[p + 1:pclose]).strip()
    else:
        pclose = cap_end          # [&] { ... }: no parameters
        params = ""
    b = sig(toks, pclose + 1)
    trailing = None
    if toks[b][1] == "->":
        # explicit return type
        k = b + 1
        tt = []
        while toks[k][1] != "{":
            tt.append(toks[k]); k += 1
        trailing = untok(tt).strip()
        b = k
    while toks[b][1] in ("mutable",):
        b = sig(toks, b + 1)
    if toks[b][1] != "{":
        return None
    bclose = match(toks, b, "{", "}")
    semi = sig(toks, bclose + 1)
    sigs = ctx.lambdas.get(name, [])
    if trailing:
        ret = map_type(trailing, ctx)
    elif sigs:
        sig_text = sigs.pop(0)
        # deduced return types print as "auto () const -> T"
        ret = map_type(sig_text.split("->")[-1].strip() if "->" in sig_text else sig_text.split("(")[0].strip(), ctx)
    else:
        ret = "AC3_TODO(lambda_type) u32"
        ctx.todo += 1
    ret = {"unsigned int": "u32", "int": "s32", "_Bool": "bool"}.get(ret, ret)
    # parameters: references become pointers would change call sites; keep by value
    cparams = []
    lref = set()
    for prm in parse_params(params):
        t = prm["type"]
        if "&" in t:
            base = t.replace("&", "").replace("const", "").strip()
            if re.match(r"^(u32|s32|u16|s16|u8|s8|bool|int|u64|s64)$", base) and "const" in t:
                t = base
            else:
                t = t.replace("&", "*"); lref.add(prm["name"])
        if t == "auto" or t == "const auto":
            t = "AC3_TODO(auto_param) u32"; ctx.todo += 1
        cparams.append("%s %s%s" % (map_type(t, ctx), prm["name"], prm["array"]))
    inner_locals = dict(local_names)
    for prm in parse_params(params):
        inner_locals[prm["name"]] = True
    inner_refs = set(ref_params) | lref
    body = translate_body(toks[b:bclose + 1], ctx, base_line + sum(t[1].count("\n") for t in toks[:b]) - 0, inner_locals, inner_refs) \
        if False else translate_body(toks[b:bclose + 1], ctx, base_line, inner_locals, inner_refs)
    text = "%s %s(%s) %s" % (ret, name, ", ".join(cparams) or "void", untok(body))
    end = semi + 1 if toks[semi][1] == ";" else bclose + 1
    local_names[name] = True
    return text, end


def translate_range_for(toks, i, p, ctx, base_line, local_names, ref_params):
    close = match(toks, p, "(", ")")
    head = toks[p + 1:close]
    # find top-level ':'
    depth = 0
    colon = None
    for k, t in enumerate(head):
        if t[1] in "([{": depth += 1
        elif t[1] in ")]}": depth -= 1
        elif t[1] == ":" and depth == 0:
            colon = k; break
        elif t[1] == ";" and depth == 0:
            return None
    if colon is None:
        return None
    decl = untok(head[:colon]).strip()
    expr_toks = head[colon + 1:]
    expr = untok(expr_toks).strip()
    m = re.match(r"^(const\s+)?([\w:]+(?:\s*\*)?)\s*(&)?\s*(\w+)$", decl)
    if not m:
        return None
    vtype, vname, isref = m.group(2), m.group(4), bool(m.group(3))
    ctx.uid += 1
    idx = "_i%d" % ctx.uid
    b = sig(toks, close + 1)
    if toks[b][1] == "{":
        bend = match(toks, b, "{", "}")
        body_toks = toks[b + 1:bend]
        end = bend + 1
    else:
        # single statement up to ';' at depth 0
        depth = 0
        k = b
        while True:
            t = toks[k][1]
            if t in "([{": depth += 1
            elif t in ")]}": depth -= 1
            elif t == ";" and depth == 0: break
            k += 1
        body_toks = toks[b:k + 1]
        end = k + 1
    inner_locals = dict(local_names)
    inner_locals[vname] = True
    body = untok(translate_body(body_toks, ctx, base_line, inner_locals, ref_params))
    vt = map_type(vtype, ctx)
    if vt == "auto":
        vt = "__auto_type"
    if expr.startswith("{"):
        items = split_args(tokenize(expr[1:-1]))
        lst = ", ".join(untok(translate_body(it, ctx, base_line, local_names, ref_params)).strip() for it in items)
        et = vt if vt != "__auto_type" else "u32"
        text = ("for (size_t %s = 0; %s < %d; ++%s) { const %s %s = ((const %s[]){%s})[%s]; %s }"
                % (idx, idx, len(items), idx, et, vname, et, lst, idx, body))
        return text, end
    arr = untok(translate_body(expr_toks, ctx, base_line, local_names, ref_params)).strip()
    if isref and vt not in ("u32", "s32", "u16", "s16", "u8", "s8", "__auto_type"):
        text = ("for (size_t %s = 0; %s < AC3_COUNT(%s); ++%s) { %s%s *%s = &(%s)[%s]; %s }"
                % (idx, idx, arr, idx, "const " if m.group(1) else "", vt, vname, arr, idx,
                   body.replace(vname + ".", vname + "->")))
    else:
        text = ("for (size_t %s = 0; %s < AC3_COUNT(%s); ++%s) { %s %s = (%s)[%s]; %s }"
                % (idx, idx, arr, idx, vt, vname, arr, idx, body))
    return text, end


LOCAL_DECL = re.compile(r"\b(?:u8|u16|u32|u64|s8|s16|s32|s64|int|bool|float|double|auto|size_t|unsigned|Frame|std::array<[^>]*>|const\s+\w+)\s+\**\s*(\w+)\b")


def local_names_of(body_text, params):
    names = {p["name"]: True for p in params if p["name"]}
    for m in LOCAL_DECL.finditer(body_text):
        names[m.group(1)] = True
    for m in re.finditer(r",\s*(\w+)\s*=", body_text):  # u32 a = 0, b = 1
        pass
    frames = tuple(m.group(1) for m in re.finditer(r"\bFrame\s+(\w+)\s*\(", body_text))
    frames += tuple(p["name"] for p in params if re.search(r"\bFrame\b", p["type"]))
    names["__frames__"] = frames
    return names


# --------------------------------------------------------------------------- files
CONTEXT_PARAM = re.compile(r"^(const\s+)?(Memory|Game|sim::Memory|sim::Game)\s*&$")


def header_split(head_toks):
    """Function header tokens -> (ret, qualified name, param tokens) or None."""
    s = sig(head_toks, 0)
    # find the '(' that opens the parameter list: the first at depth 0 after the name
    depth = 0
    for k in range(len(head_toks)):
        v = head_toks[k][1]
        if v == "<": depth += 1
        elif v == ">": depth -= 1
        elif v == "(" and depth == 0:
            close = match(head_toks, k, "(", ")")
            pre = untok(head_toks[:k]).strip()
            m = re.match(r"^(?P<ret>.*?)\s*\b(?P<name>(?:Game::)?~?\w+)$", pre, re.S)
            if not m or not m.group("ret").strip():
                return None
            return m.group("ret").strip(), m.group("name"), head_toks[k + 1:close], untok(head_toks[close + 1:]).strip()
    return None


class FileState:
    def __init__(self, ctx):
        self.ctx = ctx
        self.local_funcs = {}    # name -> {"cname", "drop": [indices], "params"}
        self.structs = set()


def drop_context_args(name, args, fs):
    info = fs.local_funcs.get(name)
    if not info:
        return args
    return [a for k, a in enumerate(args) if k not in info["drop"]]


def translate_file(path, funcs, members, ctx_base):
    rel = os.path.relpath(path, GAME)
    text = read(path)
    text = re.sub(r"^\s*#\s*include[^\n]*\n", "", text, flags=re.M)
    text = re.sub(r"^\s*#\s*pragma[^\n]*\n", "", text, flags=re.M)
    lambdas = json.loads(subprocess.run([sys.executable, os.path.join(HERE, "lambda_types.py"), ENGINE, path],
                                        capture_output=True, text=True).stdout or "{}")
    src_lines = read(path).split("\n")
    by_name = {}
    for line in sorted(lambdas, key=int):
        m2 = re.search(r"(\w+)\s*=\s*\[", src_lines[int(line) - 1])
        if m2:
            by_name.setdefault(m2.group(1), []).extend(lambdas[line])
    ctx = Ctx(funcs, members, by_name, dict(ctx_base.consts))
    fs = FileState(ctx)
    ctx.fs = fs
    includes = []
    for hdr in SHARED_HEADERS:
        if re.search(r"#include \"(?:[\w/]*/)?%s\"" % re.escape(os.path.basename(hdr)), read(path)):
            htext = read(os.path.join(ENGINE, hdr))
            htext = re.sub(r"^\s*#[^\n]*\n", "", htext, flags=re.M)
            collect_scope(tokenize(htext), 0, len(tokenize(htext)), fs, collect=True)
            includes.append('#include "logic/%s.h"' % os.path.splitext(os.path.relpath(os.path.join(ENGINE, hdr), GAME))[0])
    toks = tokenize(text)
    # pass 1: collect local free functions (for call-site rewriting)
    collect_scope(toks, 0, len(toks), fs, collect=True)
    out = []
    collect_scope(toks, 0, len(toks), fs, collect=False, out=out)
    return rel, includes, out, ctx.todo, text


SHARED_HEADERS = ["sim/game/ports/exe_b/hud_packets.hpp"]


def translate_header(hdr, funcs, members, ctx_base):
    """An upstream header of inline helpers -> a C header of static inline functions."""
    path = os.path.join(ENGINE, hdr)
    text = re.sub(r"^\s*#[^\n]*\n", "", read(path), flags=re.M)
    ctx = Ctx(funcs, members, {}, dict(ctx_base.consts))
    fs = FileState(ctx)
    ctx.fs = fs
    toks = tokenize(text)
    collect_scope(toks, 0, len(toks), fs, collect=True)
    for info in fs.local_funcs.values():
        info["inline"] = True
    out = []
    collect_scope(toks, 0, len(toks), fs, collect=False, out=out)
    body = "\n".join(out).replace("static u32 ", "static inline u32 ").replace("static void ", "static inline void ") \
        .replace("static s32 ", "static inline s32 ").replace("static bool ", "static inline bool ")
    rel = os.path.splitext(os.path.relpath(path, GAME))[0]
    guard = "AC3_LOGIC_" + re.sub(r"\W", "_", rel).upper() + "_H"
    return rel + ".h", "/* %s.h - translated from upstream %s (tools/port/cxx2c.py) */\n#ifndef %s\n#define %s\n\n#include \"logic/port.h\"\n\n%s\n#endif\n" % (
        rel, hdr, guard, guard, body)


def collect_scope(toks, a, b, fs, collect, out=None, anon=False):
    ctx = fs.ctx
    i = a
    stmt_start = a
    while i < b:
        i = sig(toks, i)
        if i >= b:
            break
        v = toks[i][1]
        if v == "namespace":
            k = i + 1
            while toks[k][1] != "{":
                k += 1
            close = match(toks, k, "{", "}")
            is_anon = untok(toks[i + 1:k]).strip() == ""
            collect_scope(toks, k + 1, close, fs, collect, out, anon or is_anon)
            i = close + 1
            continue
        if v in ("using", "template", "friend", "typedef"):
            k = i
            while toks[k][1] != ";":
                k += 1
            if not collect and out is not None:
                out.append("/* AC3_TODO: %s */\n" % " ".join(untok(toks[i:k + 1]).split()))
                ctx.todo += 1
            i = k + 1
            continue
        if v in ("struct", "class", "enum") and toks[sig(toks, i + 1)][0] == "id":
            k = i + 1
            while toks[k][1] not in ("{", ";"):
                k += 1
            name = untok(toks[i + 1:k]).strip().split(":")[0].strip()
            if toks[k][1] == ";":
                i = k + 1
                continue
            close = match(toks, k, "{", "}")
            semi = sig(toks, close + 1)
            fs.structs.add(name)
            if not collect and out is not None:
                out.append(struct_text(v, name, toks[k:close + 1], ctx) + "\n")
            i = semi + 1 if toks[semi][1] == ";" else close + 1
            continue
        # a declaration or a function definition: up to ';' or '{'
        k = i
        depth = 0
        while k < b:
            t = toks[k][1]
            if t in "([": depth += 1
            elif t in ")]": depth -= 1
            elif depth == 0 and t in (";", "{"):
                break
            elif depth == 0 and t == "=" :
                # initialised declaration: skip to ';' at depth 0 (braces allowed)
                d2 = 0
                while k < b:
                    t2 = toks[k][1]
                    if t2 in "([{": d2 += 1
                    elif t2 in ")]}": d2 -= 1
                    elif t2 == ";" and d2 == 0: break
                    k += 1
                break
            k += 1
        if k >= b:
            break
        if toks[k][1] == "{":
            close = match(toks, k, "{", "}")
            hs = header_split(toks[i:k])
            if hs:
                handle_function(hs, toks, k, close, fs, collect, out, anon)
            elif not collect and out is not None:
                out.append("/* AC3_TODO: unparsed block */\n"); ctx.todo += 1
            i = close + 1
            continue
        # declaration ending in ';'
        decl = untok(toks[i:k + 1])
        if not collect and out is not None:
            out.append(declaration_text(decl, toks[i:k + 1], fs) + "\n")
        elif collect:
            m = re.match(r"\s*(?:inline\s+)?(?:static\s+)?constexpr\s+[\w:]+\s+(k\w+.*);\s*$", decl, re.S)
            if m:
                for part in split_args(tokenize(m.group(1))):
                    nm = untok(part).strip().split("=")[0].strip()
                    if re.match(r"^k\w+$", nm):
                        ctx.consts[nm] = kname(nm)
            m = re.match(r"\s*(?:inline\s+)?(?:static\s+)?(?:constexpr|const)\s+[\w:]+\s+(k\w+)\s*\[", decl)
            if m:
                ctx.consts[m.group(1)] = kname(m.group(1))
        i = k + 1


def struct_text(kw, name, body_toks, ctx):
    if kw == "enum":
        return "enum %s %s;" % (name, untok(body_toks))
    lines = []
    toks = body_toks[1:-1]
    i, cur = 0, []
    while i < len(toks):
        t = toks[i]
        if t[0] == "comment":
            i += 1; continue
        if t[1] == "{":
            close = match(toks, i, "{", "}")
            head = " ".join(untok(cur).split())
            if "(" in head:  # member function: dropped, reported
                lines.append("    /* AC3_TODO: member function %s */" % head)
                ctx.todo += 1
                cur = []
                i = close + 1
                k = sig(toks, i)
                if k < len(toks) and toks[k][1] == ";":
                    i = k + 1
                continue
            cur.extend(toks[i:close + 1]); i = close + 1; continue
        if t[1] == ";":
            d = " ".join(untok(cur).split())
            cur = []
            i += 1
            if not d or d.startswith(("public", "private")):
                continue
            if "(" in d or d.startswith(("constexpr", "static", "using")):
                lines.append("    /* AC3_TODO: %s */" % d); ctx.todo += 1; continue
            d = re.sub(r"\s*=\s*[^,]+", "", d)
            d = re.sub(r"\{[^}]*\}", "", d)
            lines.append("    %s;" % map_type(d, ctx))
            continue
        cur.append(t); i += 1
    return "typedef struct %s {\n%s\n} %s;" % (name, "\n".join(lines), name)


def declaration_text(decl, toks, fs):
    ctx = fs.ctx
    d = decl.strip()
    m = re.match(r"^(?:inline\s+)?(?:static\s+)?constexpr\s+([\w:]+)\s+(k\w+\s*=.*);$", d, re.S)
    if m and "{" not in m.group(2):
        lines = []
        for part in split_args(tokenize(m.group(2))):
            nm, _, val = untok(part).partition("=")
            body = untok(translate_body(tokenize(val), ctx, 0, {}, set()))
            lines.append("#define %s (%s)" % (kname(nm.strip()), body.strip()))
        return "\n".join(lines)
    m = re.match(r"^(?:inline\s+)?(?:static\s+)?(?:constexpr|const)\s+([\w:]+)\s+(\w+)\s*(\[[^\]]*\])?\s*=\s*(.*);$", d, re.S)
    if m:
        name = kname(m.group(2)) if m.group(2).startswith("k") else m.group(2)
        val = untok(translate_body(tokenize(m.group(4)), ctx, 0, {}, set()))
        return "static const %s %s%s = %s;" % (map_type(m.group(1), ctx), name, m.group(3) or "", val.strip())
    if d.startswith("constexpr") or d.startswith("inline constexpr"):
        ctx.todo += 1
        return "/* AC3_TODO: %s */" % " ".join(d.split())
    return "/* AC3_TODO: declaration %s */" % " ".join(d.split())[:200] if d else ""


def handle_function(hs, toks, body_open, close, fs, collect, out, anon):
    ctx = fs.ctx
    ret, qname, ptoks, tail = hs
    is_member = qname.startswith("Game::")
    name = qname.split("::")[-1]
    params = parse_params(untok(ptoks))
    if any("initializer_list" in p["type"] for p in params):
        if not collect and out is not None:
            out.append("/* %s(..., initializer_list): C callers pass an array (libc_sprintf) */\n" % name)
        return
    if collect:
        if not is_member:
            drop = [k for k, p in enumerate(params) if CONTEXT_PARAM.match(p["type"].strip())]
            cname = name
            if name in ctx.funcs or name in RENAME or name in ("abs", "min", "max", "mul", "div"):
                cname = name + "_local"
            fs.local_funcs[name] = {"cname": cname, "drop": drop, "params": params,
                                    "ctx_names": [params[k]["name"] for k in drop],
                                    "ctx_kinds": {params[k]["name"]: ("game" if "Game" in params[k]["type"] else "memory")
                                                  for k in drop}}
        return
    body_toks = toks[body_open:close + 1]
    ref_params = set(p["name"] for p in params if "&" in p["type"] and not CONTEXT_PARAM.match(p["type"].strip()) and not (
        "const" in p["type"] and re.search(r"\b(u32|s32|u16|s16|u8|s8|bool|int)\b", p["type"])))
    locals_ = local_names_of(untok(body_toks), params)
    for r in ref_params:
        locals_.pop(r, None)
    ctx_names = []
    if not is_member:
        info = fs.local_funcs.get(name, {})
        ctx_names = info.get("ctx_names", [])
        for cn in ctx_names:
            locals_.pop(cn, None)
    ctx.in_member = is_member
    ctx.ctx_kinds = fs.local_funcs.get(name, {}).get("ctx_kinds", {}) if not is_member else {}
    cover = re.search(r"cover\(\s*(?:\w+\s*==\s*\w+\s*\?\s*)?0x([0-9A-Fa-f]{8})u?", untok(body_toks))
    body = untok(translate_body(body_toks, ctx, 0, locals_, ref_params))
    cparams = []
    for k, p in enumerate(params):
        if not is_member and p["name"] in ctx_names:
            continue
        t = p["type"]
        if p["name"] in ref_params:
            t = t.replace("&", "*")
        elif "&" in t:
            t = t.replace("&", "").replace("const", "").strip()
            t = ("const " + t) if "const" in p["type"] else t
        if "initializer_list" in t:
            t = "AC3_TODO(initializer_list) const u32 *"; ctx.todo += 1
        cparams.append("%s %s%s" % (map_type(t, ctx), p["name"], p["array"]))
    rett = map_type(ret.replace("static", "").replace("inline", "").replace("constexpr", "").strip(), ctx)
    if is_member:
        decl = None
        for d in ctx.funcs.get(name, []):
            if len(d["params"]) == len(params):
                decl = d; break
        cname = overload_name(name, decl, ctx) if decl else RENAME.get(name, name)
        storage = ""
    else:
        cname = fs.local_funcs[name]["cname"]
        storage = "static "
    note = "/* %s */\n" % cover.group(1).upper() if cover else ""
    out.append("%s%s%s %s(%s)\n%s\n" % (note, storage, rett, cname, ", ".join(cparams) or "void", body))


def main():
    setup(sys.argv[1], sys.argv[2])
    funcs, members, nested = class_declarations()
    os.makedirs(OUT, exist_ok=True)
    base = Ctx(funcs, members, {}, {})
    # global constants from globals.hpp and game.hpp
    for f in ("globals.hpp",):
        for m in re.finditer(r"constexpr\s+u32\s+(k\w+)\s*=\s*(0x[0-9A-Fa-f]+u?)", read(os.path.join(GAME, f))):
            base.consts[m.group(1)] = gname(m.group(1))
    base.consts["kGp"] = "K_GP"
    total_todo = 0
    report = []
    sources = []
    for root, _, files in os.walk(GAME):
        for fn in sorted(files):
            if fn.endswith(".cpp"):
                sources.append(os.path.join(root, fn))
    for path in sorted(sources):
        rel, heads, bodies, todo, original = translate_file(path, funcs, members, base)
        total_todo += todo
        dest = os.path.join(OUT, os.path.splitext(rel)[0] + ".c")
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        with open(dest, "w") as f:
            f.write("/*\n * %s - translated from upstream AC3-decomp engine/sim/game/%s\n"
                    " * (first pass, tools/port/cxx2c.py; to be reviewed).\n */\n" % (os.path.splitext(rel)[0] + ".c", rel))
            f.write('#include "logic/port.h"\n\n')
            for h in heads:
                f.write(h + "\n")
            if heads:
                f.write("\n")
            f.write("\n".join(bodies))
        report.append((rel, len(bodies), todo))
    for hdr in SHARED_HEADERS:
        name, content = translate_header(hdr, funcs, members, base)
        os.makedirs(os.path.dirname(os.path.join(OUT, name)), exist_ok=True)
        with open(os.path.join(OUT, name), "w") as f:
            f.write(content)
    with open(os.path.join(OUT, "translation_report.txt"), "w") as f:
        for rel, nb, todo in report:
            f.write("%-50s %4d functions %4d todo\n" % (rel, nb, todo))
    json.dump({"funcs": funcs, "members": members, "nested": nested}, open(os.path.join(OUT, "declarations.json"), "w"),
              indent=1, default=str)
    print("translated %d files, %d functions, %d todo markers" % (len(report), sum(r[1] for r in report), total_todo))


if __name__ == "__main__":
    main()
