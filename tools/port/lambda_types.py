#!/usr/bin/env python3
"""Signatures of the lambdas defined in one upstream C++ file, from clang's AST.

    lambda_types.py <AC3-decomp>/engine <file.cpp>  ->  JSON {"line:col": "ret (params)"}

Used by cxx2c.py to give each lambda a C helper function with the right
return and parameter types (C has no type deduction for them).
"""
import json, subprocess, sys

engine, path = sys.argv[1], sys.argv[2]
cmd = ["clang++", "-std=c++20", "-fsyntax-only", "-w", "-D_fseeki64=fseeko64", "-D_ftelli64=ftello64",
       "-I" + engine, "-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter", "-Xclang", "Game::", path]
out = subprocess.run(cmd, cwd=engine, capture_output=True, text=True).stdout
dec = json.JSONDecoder()
result, pos = {}, 0
state = {"file": None, "line": None}

def see(locobj):
    """clang prints file/line only when they change; keep the running values."""
    if not locobj: return
    if "spellingLoc" in locobj: locobj = locobj["spellingLoc"]
    if "file" in locobj: state["file"] = locobj["file"]
    if "line" in locobj: state["line"] = locobj["line"]

def walk(node, in_lambda=None):
    see(node.get("loc"))
    rng = node.get("range", {})
    see(rng.get("begin"))
    begin_line = state["line"]
    see(rng.get("end"))
    mine = state["file"] and state["file"].endswith("/" + path.split("/")[-1]) or state["file"] == path
    if node.get("kind") == "LambdaExpr":
        in_lambda = begin_line
    if node.get("kind") == "CXXMethodDecl" and node.get("name") == "operator()" and in_lambda is not None:
        result.setdefault(str(in_lambda), []).append(node["type"]["qualType"])
        in_lambda = None
    for ch in node.get("inner", []):
        walk(ch, in_lambda)

while True:
    pos = out.find("{", pos)
    if pos < 0: break
    obj, end = dec.raw_decode(out, pos)
    pos = end
    walk(obj)
json.dump(result, sys.stdout, indent=0)
