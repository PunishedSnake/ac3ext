# AC3ext

An enhanced native PlayStation 2 port of **Ace Combat 3: Electrosphere** (Japan, 1999), built by
statically recompiling the PS1 game code to C and running it on a PS2-native runtime.

Goals: one merged disc, original 30 FPS locked, 640×448 at 480p, perspective-correct rendering,
and a choice of translation at boot (Japanese, Load Word Team English, Project NEMO English).
See [docs/GOALS.md](docs/GOALS.md).

**Status:** M1 (boot) in progress. All game code recompiles and links into a PS2 ELF; the runtime
skeleton boots `ACE3.BIN` on a host harness up to the CD-ROM driver's first wait.
See [docs/BRINGUP.md](docs/BRINGUP.md).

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
| `third_party/psxrecomp` | Recompiler (submodule, PolyForm Noncommercial) |

## Quick start

See [docs/BUILDING.md](docs/BUILDING.md).
