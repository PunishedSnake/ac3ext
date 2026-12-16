# Building AC3ext

All builds run locally. Nothing here downloads game data.

## The easy way: ac3resub.py (Linux, macOS, Windows)

For playing, not developing: `ac3resub.py` is a single file that needs only
Python 3.9+. It fetches everything else and opens the builder window:

```sh
python3 ac3resub.py                      # the window
python3 ac3resub.py build "Disc 1.cue" "Disc 2.cue" -o gamefiles --patches patches/ --image AC3_RESUB
python3 ac3resub.py image gamefiles -o AC3_RESUB      # disc image of a finished folder
python3 ac3resub.py fetch | status       # just fetch / show what is installed
```

It keeps its own folder (Linux `~/.local/share/ac3resub`, macOS
`~/Library/Application Support/AC3Resub`, Windows `%LOCALAPPDATA%\AC3Resub`;
`AC3RESUB_HOME` overrides) and fills it with:

- **The game and the builder tools.** The newest GitHub release (betas
  included) when there is one: `ac3native.elf` and `ac3resub-tools.zip`,
  checked against the release's `SHA256SUMS`. Without a release it uses the
  source instead, in this order: `--source DIR`; the checkout the file sits
  in; a download of the repository (public, or private with `GITHUB_TOKEN` /
  `GH_TOKEN` / a `gh auth login`); otherwise it asks for the folder of your
  source code. The game is then compiled with ps2dev's own prebuilt toolchain
  for your OS (its rolling "Development build", downloaded once, about 250 MB;
  numbered releases such as v2.0.0 lack libsdr); the native game does not
  use the recompiler, so nothing else is fetched. Compiling needs `make`:
  macOS `xcode-select --install`; Linux your package manager; Windows MSYS2 or
  WSL (or use a release). `--elf FILE` skips all of it: with the tools
  that came with the launcher (`ac3resub-tools.zip`) a ready ELF needs no
  network and no source, and when nothing can be fetched the launcher asks
  for a ready ELF before it asks for a source folder; `--from-source`
  compiles even when a release exists; `--offline` uses only what was fetched.
- **Python packages** for the soundtrack step: numpy and imageio-ffmpeg (an
  ffmpeg build with soxr) in a private venv per Python version. Without
  them, everything but the soundtrack step still works.

Nothing else is needed on the machine: translation patches are applied by
`tools/ac3lib/vcdiff.py` (xdelta3's format, including its LZMA compression,
checked byte for byte against xdelta3 on every LWT and NEMO patch), and the
disc audio is decoded with numpy when there is no C compiler. The window
needs tkinter: included with the python.org installers; Linux
`python3-tk`; Homebrew `brew install python-tk`.

### Releases

`.github/workflows/build.yml` runs `tools/tests/selftest.py` (synthetic data
only) on Linux, macOS and Windows with Python 3.9 and current, and compiles
the game through `ac3resub.py` on Linux and macOS. Pushing a tag `v*`
publishes a release from the Linux build (`tools/package_release.py`: the
ELF, the tools zip, SHA256SUMS); a tag with a `-` (`v0.7.0-beta.1`) is a
pre-release.

## Requirements (development)

- Your own *Ace Combat 3: Electrosphere* JP Rev 1 dumps, single-track MODE2/2352 BIN/CUE:
  - Disc 1 SLPS-02020: MD5 `30f7dce98b6901290cb26c9baf27268f`
  - Disc 2 SLPS-02021: MD5 `50760963ae8a26ea0188b165f05b33a1`
- Optional: translation patches (Load Word Team v1.1 English `lwt-ac3es-disc{1,2}-v1.1-160e1555.xdelta`,
  Load Word Team v4.00 Italian `lwt-ac3es-disc{1,2}-v40.xdelta`, Project NEMO v0.9b3), applied by the
  builder; the language comes from the patch (its target file name, or the description Delta Patcher
  stores), and the packages' v1.0 / Asian-edition conversion patches are recognised as such (`xdelta3 -d -s original.bin patch.xdelta
  patched.bin` does the same by hand)
- Python 3.11+, CMake ≥ 3.20, Ninja, GCC/Clang (to build the recompiler)
- ps2dev toolchain (`PS2DEV`, `PS2SDK` exported; EE GCC 15.2 tested)

## 1. Recompiler

```sh
git submodule update --init third_party/psxrecomp
cmake -S third_party/psxrecomp/recompiler -B third_party/psxrecomp/recompiler/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build third_party/psxrecomp/recompiler/build
```

## 2. Recompiler project for your discs

```sh
mkdir -p work/proj/disc work/proj/aot work/proj/seeds
cp "Disc 1.bin" work/proj/disc/d1.bin        # JP original, or LWT-patched for English
# write work/proj/disc/d1.cue: FILE "d1.bin" BINARY / TRACK 01 MODE2/2352 / INDEX 01 00:00:00
python3 tools/ac3tool.py extract work/proj/disc/d1.bin SLPS_020.20 work/proj/disc/SLPS_020.20
cp aot/ac3_jp.json work/proj/aot/overlays.json   # or aot/ac3_lwt_en.json
cp docs/game.toml.example work/proj/game.toml
ln -s ../../third_party/psxrecomp work/proj/psxrecomp
touch work/proj/seeds/ghidra_funcs.txt
```

Check the profile against your discs (independent of psxrecomp):

```sh
python3 tools/ac3tool.py verify-profile aot/ac3_jp.json "Disc 1.bin" "Disc 2.bin"
```

## 3. Generate C

```sh
cd work/proj
python3 psxrecomp/tools/aot_overlay_pipeline.py static --profile aot/overlays.json \
  --game-toml game.toml --recompiler psxrecomp/recompiler/build/psxrecomp-game --work-dir work
```

Expected: `Verified 5 images / 5 recipes`, `all_pairs_valid: true`, output in `work/proj/generated/`.
Keep `generated/` private: it is derived from your disc.

## 4. Build the PS2 ELF

```sh
make GEN_DIR=work/proj/generated -j$(nproc)
```

Result: `build/ac3ext.elf` (≈10.2 MB `.text`, ≈2.6 MB `.bss`). The big generated unit takes a
couple of minutes at `-O2`.

## 5. Game files: Re-Sublimation builder (native build)

For the native game (`Makefile.native`), one command makes the whole folder
from your own files, with every translation patch you have as a language.
`python3 tools/resub_gui.py` does the same in a window (pick the files, press
BUILD, follow the log; needs tkinter, the `python3-tk` package on Linux):

```sh
python3 tools/resub_build.py "Disc 1.cue" "Disc 2.cue" -o gamefiles \
    --patches patches/ --music "OST 2024.zip" --elf build/native/ac3native.elf
```

- Your Japanese discs (v1.1; a v1.0 pair is converted if the conversion
  patches are among `--patches`), in either order, are joined into
  `DISC1.BIN` with `ACE3.BIN`: the Japanese game.
- Every `.xdelta` under `--patches` is tried on both discs (each window's
  checksum is checked, so a patch only fits its own disc); the two discs' patches of one translation form a language. Load
  Word Team and Project NEMO are recognised by name; `--name KEY=NAME` names
  others. Each language is stored as `LANG/<ID>.DLT`, a sector delta against
  `DISC1.BIN` (about 25-35 MB, checked to rebuild the translated disc byte
  for byte), and `LANG/<ID>.EXE`, listed in `LANG/LANGS.TXT`. The game asks
  for the language at boot (it can be switched off in OPTIONS, EXTRAS).
- `--music`: the 2024 remastered album (folder or zip, FLAC/MP3/WAV) matched
  into `MUSIC/` (tools/music/match_remaster.py); it plays in every language.
- Needs about 3 GB of temporary space in the folder; your inputs
  are only read. Keep the folder for yourself: it is made from your discs.
- `--image OUT` (with `--elf`; the "Disc image (.iso)" box in the
  window) also writes `OUT.iso`, a bootable PS2 DVD image of the
  folder, for burning, for OPL (HDD, USB, SMB) or PCSX2. `python3 tools/resub_image.py
  gamefiles --elf build/native/ac3native.elf -o AC3_RESUB` makes one from a
  finished folder. Like the folder, the image is yours alone.

### When the builder says a disc or patch is wrong, then accepts it

The builder checks each disc 64 MB at a time against the v1.1 discs and
reads a piece that does not match again; a translation patch for the other
disc fails on its first window, so a patch that fails further in is tried
again. A second read that gives other bytes from the same unchanged file
means the computer returned wrong data: the build says so ("read wrong and
right on a second try") and ends with a warning. Most often that is
unstable memory (an XMP / EXPO profile; test with Windows Memory Diagnostic
or MemTest86), else the drive or its cable / USB link. Other reads in that
build may have gone wrong unseen: build again once the cause is fixed.

### The disc image

- ISO9660 + UDF 1.02 bridge, 2048-byte sectors, a plain `.iso`. No `.cue`:
  cue sheets describe CD tracks, and PCSX2 refuses a DVD image through one. With
  the game data it is about 1.4 GB, so it is always a DVD: burn it to DVD-R
  as a data disc, or install it with OPL Manager / hdl_dump as a DVD.
- `SYSTEM.CNF` boots `cdrom0:\RESB_030.03;1` (the ELF, rewritten with its
  LOAD segment at a 64 KB-aligned file offset, which the BIOS loader needs).
  Names are ISO9660 level 1 (8.3, upper case); other files in the folder
  (`.ELF`, notes, `MEMCARD1.MCR`) are left out.
- Sector plan: PVD at 16, UDF descriptors at 18-65, UDF anchor at 256, the
  ISO path table at 257, then the directories, the UDF partition and the
  files. The 257 matters: on DVD media the BIOS's cdvdman ignores the path
  table location in the PVD and reads sector 257, and it reads one sector of
  each directory (so the builder stops if a directory outgrows one sector).
- Booted from the disc, the game reads its files from `cdrom0:` (log line
  `game files: cdrom0:`) and keeps its settings (`AC3EXT.CFG`) and saves on
  memory card 1, since the disc cannot be written.

## 5b. Game files for the recompiled build (one disc, no swap)

One command turns your two disc images into the game folder:

```sh
python3 tools/prepare_gamefiles.py "Disc 1.bin" "Disc 2.bin" -o gamefiles --elf build/ac3ext.elf
```

- Takes `.bin` or `.cue` (single-track MODE2/2352), in either order: the discs say which is which.
- Works for the Japanese v1.1 discs as dumped and for an English-patched pair (apply the patch to
  both discs first). It reports which profile (`aot/ac3_jp.json`, `aot/ac3_lwt_en.json`) the code
  matches, i.e. which `ac3ext.elf` build goes with the folder, and stops if none does (`--force`
  overrides).
- Writes `ACE3.BIN` (the executable) and `DISC1.BIN`: disc 1 with disc 2's stream pack joined in
  and `ACE.SPH` re-pointed, so the game never asks for a disc swap. The joined image is then checked
  sector by sector against both discs (`--no-verify` skips that).
- Those two files are all the game needs; `--elf` adds the port itself. An existing `MEMCARD1.MCR`
  (your saves) is left alone. About 1.4 GB free space needed; your images are only read.

The folder is made from your discs: keep it for your own use and never share it — like the patched
images. The patched sectors in `DISC1.BIN` keep their old EDC/ECC, so it is not meant for burning.
(`ac3tool.py merge-discs` / `extract` do the same steps individually.)

## Test targets

Both PCSX2 and real hardware are targets. Every change is checked in PCSX2 first; hardware-sensitive
changes also go to a real console before they count as done.

### PCSX2 (headless)

PCSX2 2.8.0 (Linux AppImage) runs under Xvfb. You supply your own BIOS dump.

```sh
python3 tools/prepare_gamefiles.py "Disc 1.bin" "Disc 2.bin" -o gamefiles
tools/run_pcsx2.sh --bios /path/to/your-bios.bin --files gamefiles --seconds 30 \
                   --pcsx2 /path/to/pcsx2/squashfs-root/AppRun
```

The script writes a portable PCSX2 config with `[EmuCore] HostFs = true` (game files are read from
`host:`), EE/IOP console logging on, the software GS renderer, and `[SPU2/Output] Backend = Null`
(otherwise a modal audio error dialog stalls headless runs). Log: `build/pcsx2/pcsx2.log`.

### Real hardware

Put the game folder from step 5 on a FAT32 (or exFAT) USB drive as `mass:/AC3EXT/` — `ACE3.BIN`,
`DISC1.BIN` and `ac3ext.elf` — and launch `ac3ext.elf` from your loader (wLaunchELF,
OPL's ELF launcher, FMCB, ...). At start AC3ext resets the IOP, and when `host:` has no game files
it loads the USB stack embedded in the ELF (`iomanX`, `fileXio`, `bdm`, `bdmfs_fatfs`, `usbd`,
`usbmass_bd`) and waits up to 5 s for the drive. The memory card image (`MEMCARD1.MCR`) is created
in the same folder. The console's USB is 1.1 (about 1 MB/s), which is enough for the game's 2x
CD streaming.

Build switches: `make HOST_BOOT=0` for a hardware-only build (no `host:` probe), `SIO_LOG=1` (default)
mirrors logs to the EE serial port, `TRACE=1` adds dispatch-loop PC samples.

For the native game, `make -f Makefile.native CONSOLE=1` is the build for a
real console: no log at all (the default build sends every log line to the
serial port and appends it to `AC3LOG.TXT` as it goes, which can hold the EE
up) and no `host:` probe. A crash (`rt_fatal`) is still reported both ways.
It cannot load the game's files through PCSX2's `host:`; test in PCSX2 with
the default build.

## Host harness (development)

The same runtime and generated sources build with the host GCC, which gives a fast loop for
boot bring-up (`-DAC3_TRACE` prints a PC sample every 2^20 dispatches):

```sh
G=work/proj/generated; R=third_party/psxrecomp
gcc -O1 -DAC3_TRACE -DPSX_NO_DEBUG_TOOLS -Iruntime/include -I$R/runtime/include -I$R/recompiler/build -I$G \
    runtime/src/*.c $G/overlays_static*.c -o build/ac3ext_host
python3 tools/ac3tool.py extract "Disc 1.bin" ACE3.BIN build/ACE3.BIN
./build/ac3ext_host gamefolder/        # folder with ACE3.BIN etc.; AC3_MAX_DISPATCH=N to stop after N
```
