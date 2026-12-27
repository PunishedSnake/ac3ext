# Building AC3ext

All builds run locally. Nothing here downloads game data.

## The easy way: ac3resub.py (Linux, macOS, Windows)

For playing, not developing: `ac3resub.py` is a single file that needs only
Python 3.9+. It opens the builder window and fetches what is not there:

```sh
python3 ac3resub.py                      # the window
python3 ac3resub.py build "Disc 1.cue" "Disc 2.cue" -o gamefiles --patches patches/ --image AC3_RESUB
python3 ac3resub.py image gamefiles -o AC3_RESUB      # disc image of a finished folder
python3 ac3resub.py fetch | status       # just fetch / show what is installed
```

It keeps its own folder (Linux `~/.local/share/ac3resub`, macOS
`~/Library/Application Support/AC3Resub`, Windows `%LOCALAPPDATA%\AC3Resub`;
`AC3RESUB_HOME` overrides) and fills it with:

- **The game and the builder tools**, unless they lie beside it: the complete
  package (`ac3resub-complete.zip`) has `ac3native.elf`, and `ac3native-console.elf`
  (no log) to pick in the window for a real PS2. **The window never waits for a
  game**: any ready `.elf` on the disk can be chosen in it, one beside
  `ac3resub.py` is filled in whatever its name is, and with the tools there
  nothing is looked for online. Only the window's *Download* button, and
  `build`, `image` and `fetch` without a game, get one: the newest GitHub release (betas
  included) when there is one: `ac3native.elf` and `ac3resub-tools.zip`,
  checked against the release's `SHA256SUMS`. Without a release it uses the
  source instead, in this order: `--source DIR`; the checkout the file sits
  in; a download of the repository (public, or private with `GITHUB_TOKEN` /
  `GH_TOKEN` / a `gh auth login`); otherwise it asks for the folder of your
  source code. The game is then compiled with ps2dev's own prebuilt toolchain
  for your OS (its rolling "Development build", downloaded once, about 250 MB);
  the native game does not
  need anything else. Compiling needs `make`:
  macOS `xcode-select --install`; Linux your package manager; Windows MSYS2 or
  WSL. A ready ELF needs none of it: `--elf FILE`, before the command or
  after it. Where no game can be had, `build` without `--image` makes the
  folder all the same (copy one into it as `ac3ext.elf`), and `image` takes
  the one in its folder. `--newest` passes over the game beside the launcher;
  `--from-source` compiles even when a release exists; `--offline` uses only
  what was fetched. After a double click, an error before the window opens is shown in a box of its
  own, since a double click's terminal closes with the program.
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
- Python 3.9+
- ps2dev toolchain (`PS2DEV`, `PS2SDK` exported; EE GCC 15.2 tested)

## 1. Game files: Re-Sublimation builder (native build)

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
  others. Each language is stored as `LANG/<ID>.DLT`: what it changed and what
  lies between two changes, in six or seven large pieces (150 to 220 MB, checked
  to rebuild the translated disc byte for byte; `tools/ac3lib/delta.py`), the rest
  is `DISC1.BIN`'s; and `LANG/<ID>.EXE`, listed in `LANG/LANGS.TXT`. A folder built
  before 27 December 2026 has them in some 3,000 small pieces; `resub_image.py`
  joins those by itself, no new build is needed. The game asks
  for the language at boot (it can be switched off in OPTIONS, EXTRAS, tab GAME).
- `--music`: the 2024 remastered album (folder or zip, FLAC/MP3/WAV) matched
  into `MUSIC/` (tools/music/match_remaster.py); it plays in every language.
- `--appendisc`: the AppenDisc (SLPM-80453) of the album "Direct Audio", as
  its cue sheet, the folder with its tracks, or all tracks in one `.bin`. Its
  nine-minute film about the X-49 becomes the last entry of the Movie Player
  (OPTIONS, EXTRA), with the subtitles of the AppenDisc patches found among
  `--patches` (Load Word Team has an English and an Italian one; a language
  without one gets the film of another team in the same language, else the
  original), and the pictures beside that player's list are the AppenDisc's
  own. It adds about 185 MB to `DISC1.BIN` and 80 to 190 MB to each language
  whose film has subtitles.
- `--ac2`: the American Ace Combat 2 (SLUS-00404), its `.cue` or `.bin` (unpack an
  archive first). 38 of its aircraft can be flown in the Mission Simulator, and 45 join the
  Mission Builder's units (docs/AIRCRAFT_IMPORT.md); 5 MB. For a folder that is built already:
  `python3 tools/resub_image.py gamefiles --ac2 DISC --elf ac3native.elf -o AC3_RESUB`.
- `--emblems`: a folder with your own PNG pictures for the aces' wings, fins and noses, named
  like `PIXY WING.png` (docs/ACES.md, "Emblems"). For a folder that is built already, the same
  way: `resub_image.py gamefiles --emblems FOLDER ...`.
- Needs about 3 GB of temporary space (5 GB with the AppenDisc) in the folder; your inputs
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

### The profile

`game/platform/ps2/profile` holds how often each block of the program ran in
eight scripted runs (seven flights and the menus), one `.gcda` file a source.
Every build uses it (`PROFILE=use`, the default): GCC lays out what runs often
in one piece, unrolls short loops there, and compiles what hardly ever runs
for size. Functions that no flight ran are compiled as without it. The files
hold counts, nothing of the game's data.

A function changed since then is quietly built without its counts, so make
new ones before a release that is about speed:

```
make -f Makefile.native PROFILE=gen BUILD=build/count
# fly in PCSX2: a TESTPAD.TXT script, VRAMDUMP.TXT with the last field
# (golden_frames.py run --elf build/count/ac3native.elf --fields 8900 ...);
# each run leaves one PROFILE_<field>.BIN
python3 tools/profile.py build/count PROFILE_*.BIN
```

Then the order of the functions for the EE's instruction cache, which the
new sizes have shifted: `tools/tests/code_layout.py` (its header says how).
`PROFILE=0` builds without counts; `SCRIPTED=1` builds a program that takes
scripts but has none of a test build's checks, for comparing times.

## Test targets

Both PCSX2 and real hardware are targets. Every change is checked in PCSX2 first; hardware-sensitive
changes also go to a real console before they count as done.

### PCSX2 (headless)

`tools/tests/golden_frames.py run` starts a `TEST_SCRIPT=1` build in PCSX2
(2.8.0, the Linux AppImage unpacked; Xvfb without a display), plays a button
script, collects dumps and logs, and ends it. Options at the top of the file.
You supply your own BIOS dump and game folder.

### Real hardware

Put the game folder on a FAT32 (or exFAT) USB drive as `mass:/AC3EXT/`
(`ACE3.BIN`, `DISC1.BIN` and the ELF) and start the ELF from your loader
(wLaunchELF, OPL's ELF launcher, FMCB, ...). At start the program resets the
IOP, and when `host:` has no game files it loads the USB stack it carries
(`iomanX`, `fileXio`, `bdm`, `bdmfs_fatfs`, `usbd`, `usbmass_bd`) and waits up
to 5 s for the drive. The console's USB is 1.1 (about 1 MB/s), enough for the
game's 2x CD streaming.

For the native game, `make -f Makefile.native CONSOLE=1` is the build for a
real console: no log at all (the default build sends every log line to the
serial port and appends it to `AC3LOG.TXT` as it goes, which can hold the EE
up) and no `host:` probe. A crash (`rt_fatal`) is still reported both ways.
It cannot load the game's files through PCSX2's `host:`; test in PCSX2 with
the default build.

