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
and a choice of translation at boot (Japanese, Load Word Team English and Italian, Project NEMO English).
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
| `ac3resub.py` | Launcher: fetches the game and tools, opens the builder (Linux, macOS, Windows) |
| `tools/resub_build.py`, `resub_gui.py`, `resub_image.py` | The Re-Sublimation builder: game folder, translations, soundtrack, disc image |
| `tools/ac3tool.py` | Disc inspection, Ulz decoding, BPB unpacking, recompiler profile make/verify |
| `aot/` | psxrecomp overlay profiles (hashes and addresses only) for JP and LWT-English |
| `runtime/` | PS2 runtime: guest memory, dispatch gate, CPU services, GTE, I/O |
| `Makefile` | EE build: runtime + generated code → `build/ac3ext.elf` |
| `docs/` | Goals, technical notes, build steps, bring-up log; [HANDOFF.md](docs/HANDOFF.md) for whoever takes the work over |
| `game/` | The native C game (rewrite in progress, see [game/README.md](game/README.md)) |
| `runtime/native/` | Native C game functions swapped in for recompiled ones, with an exact-check mode |
| `tools/tests/harness/` | Scripted PCSX2 test runs and the PC-sampled profile (needs your own game folder) |
| `tools/reference/` | Headless runner for upstream AC3-decomp: the behavioural reference for the C rewrite |
| `third_party/psxrecomp` | Recompiler (submodule, PolyForm Noncommercial): only the recompiled build (`Makefile`) uses it; the native game does not |

## Quick start

To make the game from your discs, all you need is Python 3.9+ (Linux, macOS or Windows):

```sh
python3 ac3resub.py
```

It fetches the game (the newest release, or compiles it from source with a downloaded ps2dev
toolchain) and opens the builder: pick your discs, translation patches and soundtrack, and get a
USB folder or a disc image (.iso) for a DVD-R, OPL or PCSX2. Details and development builds:
[docs/BUILDING.md](docs/BUILDING.md).

## Credits

- **sal063** — [AC3-decomp](https://github.com/sal063/AC3-decomp), the C++ reimplementation of the
  game this port's native code is based on. Used with permission; AC3ext's code is a documented
  C rewrite for the PS2, and each ported function cites its original guest address.
- **Load Word Team** (English, Italian) and **Project NEMO** (English) — translations (patch files from their authors).
