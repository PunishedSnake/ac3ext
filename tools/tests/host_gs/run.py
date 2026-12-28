#!/usr/bin/env python3
"""The GS backend on the host: a map's terrain through the renderer's own code.

    run.py RAM.BIN VRAM.BIN [--camera X,Y,Z,YAW] [--frames 90]   counters of the last 10 frames
    run.py RAM.BIN VRAM.BIN --compare tables                      the same quads with and without the map's tables?
    run.py RAM.BIN VRAM.BIN --textures 1500                       random uploads and copies against every page, palette
                                                                  and level set the renderer hands out
    run.py RAM.BIN VRAM.BIN --profile                             EE-side instructions by function (valgrind)

runtime/src/gs_backend.c is compiled for the host with small stand-ins for the
PS2's DMA, registers and VRAM read-back (stubs.c, shim/). vif.c decodes the
VIF1 stream as the VIF, GIF and vu1_far's inputs would take it and lists every
quad with its tile's origin, corners, words and the GS registers its material
sets. texmodel.c keeps what each transfer leaves in GS memory.

The dumps are 2 MB of guest RAM and 1 MB of VRAM written by a scripted build
(VRAMDUMP.TXT): they hold game data and stay out of the repository. Needs gcc,
Linux on x86-64 and the PS2SDK's gs_*.h ($PS2SDK)."""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def build(out, other=()):
    """other: a part's other source, or None for none"""
    sdk = Path(os.environ.get("PS2SDK", ""))
    shim = out / "shim"
    shim.mkdir()
    for name in ("gs_gp.h", "gs_psm.h", "gs_privileged.h"):
        found = [p for p in (sdk / "common/include" / name, sdk / "ee/include" / name) if p.is_file()]
        if not found:
            sys.exit(f"{name} not found: set PS2SDK")
        (shim / name).write_text(found[0].read_text())
    (shim / "ac3").mkdir()
    bits = (ROOT / "game/include/ac3/bit_scan.h").read_text()
    (shim / "ac3/bit_scan.h").write_text(re.sub(r"\b_EE\b", "_EE_ASM", bits))      # (its plain C)
    hooks = (ROOT / "runtime/src/gpu/gpu_hooks.c").read_text()
    start = hooks.index("/* The game's own tiles that VU1 takes whole")
    near = hooks[start:hooks.index("static inline NearList *near_of", start)]
    near = near.replace('#include "layers.c"', '#include "gpu/layers.c"')
    (shim / "near_region.c").write_text(near.replace("static void register_ground(uint32_t base);",
                                                     "static int s_hooks; static void register_ground(uint32_t base) { }"))
    common = ["gcc", "-std=gnu11", "-O2", "-g", "-w", "-fno-pie", "-fno-strict-aliasing", "-DAC3_NATIVE_PS2", "-I" + str(ROOT)]
    game = ["-Igame", "-Igame/include", "-Iruntime/include"]
    parts = {
        "renderer": ["-D_EE", "-DAC3_GS", "-DAC3_GS_HIRES", "-include", str(HERE / "shim/hostpre.h"), f"-I{shim}", f"-I{HERE}/shim",
                     f"-I{HERE}", *game, "-Iruntime/src", "-Igame/platform/ps2"],
        "scene": game,
        "stubs": ["-Igame/platform/ps2", *game],
        "vif": [],
    }
    source = {name: name for name in parts}
    source.update(other)
    parts = {name: flags for name, flags in parts.items() if source[name]}
    for name, flags in parts.items():
        subprocess.run([*common, *flags, "-c", str(HERE / f"{source[name]}.c"), "-o", str(out / f"{name}.o")], cwd=ROOT, check=True)
    exe = out / "scene"
    subprocess.run(["gcc", "-no-pie", "-o", str(exe), *[str(out / f"{n}.o") for n in parts], "-lm"], check=True)
    return exe


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("ram", type=Path)
    p.add_argument("vram", type=Path)
    p.add_argument("--camera", help="x,y,z,yaw (radians); default: the dump's position, looking along +Z")
    p.add_argument("--frames", type=int, default=90)
    p.add_argument("--compare", choices=("tables", "shared"))
    p.add_argument("--textures", type=int)
    p.add_argument("--profile", action="store_true")
    a = p.parse_args()
    if a.frames < 11:
        p.error("at least 11 frames")
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        env = dict(os.environ)
        if a.camera:
            env["CAM"] = a.camera
        # fixed addresses: the program maps the PS2's register areas itself
        run = ["setarch", "-R", str(build(tmp)), str(a.ram.resolve()), str(a.vram.resolve()), str(a.frames)]
        if a.textures:
            out = subprocess.run(run, env=dict(env, TEX=str(a.textures)), check=True, capture_output=True, text=True).stdout
            print(out, end="")
            sys.exit(0 if ", 0 wrong" in out else 1)
        if a.profile:
            graph = tmp / "callgrind"
            subprocess.run(["valgrind", "--tool=callgrind", "--toggle-collect=flush_measured", "--toggle-collect=far_measured",
                            f"--callgrind-out-file={graph}", *run[2:]], env=env, check=True)
            subprocess.run(["callgrind_annotate", str(graph)], check=True)
            sys.exit()
        if not a.compare:
            subprocess.run(run, env=env, check=True)
            sys.exit()
        sets = []
        for on in ("0", "1"):
            quads = tmp / f"quads{on}"
            out = subprocess.run(run, env=dict(env, VIF=str(quads), **{a.compare.upper(): on}), check=True, capture_output=True, text=True).stdout
            print(f"{a.compare} {on}:", *[l for l in out.splitlines() if l.startswith(("vif", "last"))], sep="\n  ")
            sets.append(quads.read_bytes())
        same = sets[0] == sets[1]
        print("the same quads" if same else "DIFFERENT quads")
        sys.exit(not same)
