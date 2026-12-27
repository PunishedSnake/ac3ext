# Ace Combat 3: Electrosphere Re-Sublimation

An extended native PlayStation 2 edition of **Ace Combat 3: Electrosphere** (Japan, 1999):
the original game rebuilt as native PS2 code and taken as far as the PS2 allows, in the
spirit of an "Ace Combat 3.5" (the way Gran Turismo 2000 brought Gran Turismo 2 to the PS2).
The repository and code name is AC3ext.

**A native program, not an emulator.** The whole game is C for the PS2 (ps2sdk / ps2dev), based on
[sal063's AC3-decomp](https://github.com/sal063/AC3-decomp) and used with the author's permission.
No PS1 processor, graphics or sound chip is imitated. The renderer is written for this game from
the ground up: its own DMA chains, five VU1 programs, its own map of the GS's memory, no gsKit.
How it works, and what still has the PS1's shape: **[docs/ENGINE.md](docs/ENGINE.md)**.

**What it does today**

- 30 Hz gameplay with optional interpolation targeting 60 pictures per second in flight.
  The renderer can skip intermediate pictures when late. 480i, 480p or 1080i, 4:3 or 16:9, smoothed edges,
  a Z buffer, land to four times the original distance, clouds with a volume.
- Both discs in one, a choice of translations at boot (Japanese, Load Word Team English and Italian,
  Project NEMO English), the 2024 remastered soundtrack if you have it.
- Enemies that fight back, flares and special weapons included, or the original's; orders, weapons
  and aircraft for the wingmen.
- Modern controls, flares, a missile camera, replays, photo mode, a Mission
  Builder, Free Flight, the unused missions, a new game plus.
- [Two-player story and Versus](docs/MODES.md) with upper and lower views,
  [named aces and their unlockable aircraft](docs/ACES.md) tracked across save files.
- Saves on the PS2's memory card, films on the IPU, sound on the SPU2.

It has been tested mostly in PCSX2; its speed on a console has not been measured yet. Audit findings and follow-up checks live in
[docs/AUDIT_2517e5f.md](docs/AUDIT_2517e5f.md). What may come: [docs/ROADMAP.md](docs/ROADMAP.md).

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
| `tools/ac3tool.py` | Disc inspection, Ulz decoding, BPB unpacking, profiles of a disc's code |
| `aot/` | Which code a disc holds (hashes and addresses only): JP and LWT-English, for the builder's check |
| `runtime/` | The PS2's device layer: GS renderer, VU1 programs, display, storage, IOP |
| `Makefile.native` | The build: `build/native/ac3native.elf` |
| `docs/` | [ENGINE.md](docs/ENGINE.md) how it works, [BUILDING.md](docs/BUILDING.md) build steps, [PLATFORM.md](docs/PLATFORM.md) settings and services, [HANDOFF.md](docs/HANDOFF.md) for whoever takes the work over |
| `game/` | The game in C ([game/README.md](game/README.md)) |
| `tools/tests/harness/` | Scripted PCSX2 test runs and the PC-sampled profile (needs your own game folder) |
| `tools/reference/` | Headless runner for upstream AC3-decomp: the behavioural reference for the C rewrite |

## Quick start

To make the game from your discs, all you need is Python 3.9+ (Linux, macOS or Windows):

```sh
python3 ac3resub.py
```

It opens the builder. The game is a ready `.elf` of yours, or its Download button fetches it (the
newest release, or compiled from source with a downloaded ps2dev toolchain): pick your discs, translation patches and soundtrack, and get a
USB folder or a disc image (.iso) for a DVD-R, OPL or PCSX2. Details and development builds:
[docs/BUILDING.md](docs/BUILDING.md).

## Credits

- **sal063** — [AC3-decomp](https://github.com/sal063/AC3-decomp), the C++ reimplementation of the
  game this port's native code is based on. Used with permission; AC3ext's code is a documented
  C rewrite for the PS2, and each ported function cites its original guest address.
- **Load Word Team** (English, Italian) and **Project NEMO** (English) — translations (patch files from their authors).
