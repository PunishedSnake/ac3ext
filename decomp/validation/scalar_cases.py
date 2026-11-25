import csv, ctypes, random, re, struct, subprocess, sys
from pathlib import Path
from ac3lib.disc import Disc
from ac3lib.packs import bpb_entry

root = Path("decomp/jp-rev1/source")
outdir = Path(sys.argv[2])
outdir.mkdir(parents=True, exist_ok=True)
d = Disc(sys.argv[1])
idx = d.read("ACE.BPH")
pack = d.read("ACE.BPB")
defs = "typedef unsigned int uint,undefined4;typedef unsigned short ushort,undefined2;typedef unsigned char byte,undefined,undefined1;typedef signed char sbyte; typedef _Bool bool;\n"
types = r"(?:int|uint|undefined4|short|ushort|undefined2|char|byte|undefined1|undefined|sbyte|bool)"
cases = []
rng = random.Random(391)
for tab in sorted(root.glob("*/functions.tsv")):
    name = tab.parent.name
    if name.startswith("overlay"):
        b = bpb_entry(idx, pack, int(name[-1]))
        base = 0x800CBFE8
    else:
        raw = d.read(d.boot_exe() if name == "loader" else "ACE3.BIN")
        base, size = struct.unpack_from("<II", raw, 24)
        b = raw[2048 : 2048 + size]
    (outdir / name).write_bytes(b)
    for f in tab.parent.glob("*.c"):
        parts = re.split(r"/\* (8[0-9a-f]{7}) \*/", f.read_text())
        for addr, body in zip(parts[1::2], parts[2::2]):
            if "WARNING" in body:
                continue
            m = re.fullmatch(
                r"\s*("
                + types
                + r")\s+\w+\s*\(([^()]*)\)\s*\{\s*return\s+([^;]+);\s*\}\s*",
                body,
            )
            if not m:
                continue
            t, args, e = m.groups()
            args = args.strip()
            if args != "void" and not all(
                re.fullmatch(types + r" param_[1-4]", x.strip())
                for x in args.split(",")
            ):
                continue
            if re.search(
                r"\b(?!param_[1-4]\b|" + types + r"\b)[A-Za-z_]\w*",
                re.sub(r"0x[0-9a-fA-F]+", "0", e),
            ) or re.search(r"[/%,\[\]]|\*\s*\(", e):
                continue
            if re.search(r"[<>]{2}\s*(?!\d)\S", e):
                continue
            label = "f" + str(len(cases))
            defs += (
                f"unsigned {label}(unsigned param_1,unsigned param_2,unsigned param_3,unsigned param_4){{return ({t})({e});}}\n"
                if args == "void"
                else f"static {t} impl{label}({args}){{return {e};}}\nunsigned {label}(unsigned a,unsigned b,unsigned c,unsigned d){{return impl{label}("
                + ",".join("abcd"[: len(args.split(","))])
                + ");}\n"
            )
            cases.append((name, base, addr, label, t))
(outdir / "scalar.c").write_text(defs)
subprocess.run(
    [
        "gcc",
        "-fwrapv",
        "-fsigned-char",
        "-O0",
        "-shared",
        "-fPIC",
        str(outdir / "scalar.c"),
        "-o",
        str((outdir / "ref.so").resolve()),
    ],
    check=True,
)
lib = ctypes.CDLL(str((outdir / "ref.so").resolve()))
with open(outdir / "vectors", "w") as out:
    for name, base, addr, label, t in cases:
        fn = getattr(lib, label)
        fn.restype = ctypes.c_uint
        mask = (
            255
            if t in ("char", "sbyte", "undefined1", "undefined", "byte", "bool")
            else 65535 if t in ("ushort", "short", "undefined2") else 0xFFFFFFFF
        )
        for i in range(48):
            args = (
                [0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0x55AA55AA][i : i + 1] * 4
                if i < 6
                else [rng.getrandbits(32) for _ in range(4)]
            )
            print(name, base, int(addr, 16), *args, mask, fn(*args) & mask, file=out)
print(len(cases), "entries")
