# Ace Combat 3: Electrosphere Re-Sublimation

An extended native PlayStation 2 edition of **Ace Combat 3: Electrosphere** (Japan, 1999):
the original game rebuilt as native PS2 code and taken as far as the PS2 allows, in the
spirit of an "Ace Combat 3.5" (the way Gran Turismo 2000 brought Gran Turismo 2 to the PS2).
The repository and code name is AC3ext.

The game code is being rewritten as documented native C for the PS2 (ps2sdk / ps2dev), based on
[sal063's AC3-decomp](https://github.com/sal063/AC3-decomp), used with the author's permission.
Until the rewrite is complete, the playable build runs the original game code through a static
recompilation on a PS2-native runtime. See [docs/NATIVE.md](docs/NATIVE.md).

Goals: one merged disc, original 30 FPS locked, 640×448 at 480p, perspective-correct rendering,
and a choice of translation at boot (Japanese, Load Word Team English, Project NEMO English).
See [docs/GOALS.md](docs/GOALS.md).

**Status:** the native C build (`make -f Makefile.native`) runs the game on PS2 hardware paths:
GS rendering at 2x with sub-pixel vertices, widescreen, terrain fade-in and extended view
distance, SPU2 sound with the remastered soundtrack, IPU movies
([docs/PLATFORM.md](docs/PLATFORM.md), [docs/ROADMAP.md](docs/ROADMAP.md)). The original
code is checked field by field against the reference ([game/README.md](game/README.md)).

## No game data here

This repository contains tools, profiles and runtime code only. You need your own
Japanese Rev 1 discs (SLPS-02020 / SLPS-02021) and, for English, the translation patch
files from their authors. Generated C, disc images and patched images are derived from
the game and are never committed or distributed.

## Layout

| Path | What |
|---|---|
| `tools/ac3tool.py` | Disc inspection, Ulz decoding, BPB unpacking, recompiler profile make/verify |
| `aot/` | psxrecomp overlay profiles (hashes and addresses only) for JP and LWT-English |
| `runtime/` | PS2 runtime: guest memory, dispatch gate, CPU services, GTE, I/O |
| `Makefile` | EE build: runtime + generated code → `build/ac3ext.elf` |
| `docs/` | Goals, technical notes, build steps, bring-up log |
| `game/` | The native C game (rewrite in progress, see [game/README.md](game/README.md)) |
| `runtime/native/` | Native C game functions swapped in for recompiled ones, with an exact-check mode |
| `tools/reference/` | Headless runner for upstream AC3-decomp: the behavioural reference for the C rewrite |
| `third_party/psxrecomp` | Recompiler (submodule, PolyForm Noncommercial) |

## Quick start

See [docs/BUILDING.md](docs/BUILDING.md).

## Credits

- **sal063** — [AC3-decomp](https://github.com/sal063/AC3-decomp), the C++ reimplementation of the
  game this port's native code is based on. Used with permission; AC3ext's code is a documented
  C rewrite for the PS2, and each ported function cites its original guest address.
- **Load Word Team** and **Project NEMO** — English translations (patch files from their authors).
