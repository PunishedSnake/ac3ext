# The PS2 platform layer

The native game (game/) calls the hardware the way the original did: through
the PsyQ libraries' services (core/hw.h, logic/hw_api.h: VSync, DrawOTag,
SpuSetVoiceAttr, CdRead, card files, pads). This document describes how
those services are provided on the PS2, on top of ps2sdk.

## Model: a deterministic PS1 on a real-time PS2

The game's logic counts **fields** (vertical blanks): timers, CD loading
times, sound sequencing and pads all step once per field. The platform keeps
that logical clock exactly as the original hardware would advance it
(`VSync(n)` advances the field counter; each field polls the pads, steps the
CD and the sound), so the game behaves identically to the PS1 and to the
host test build. Real time only paces it: a field is presented on a real
PS2 vertical blank, and the game runs ahead by at most one field.

This is the same model as upstream AC3-decomp's machine layer, so every
platform piece is first ported to C and verified on the host against the
upstream reference (identical RAM/VRAM hashes and audio), then given its PS2
backend.

```
 game/ (C) ──> PsyQ-level services (game/platform/psx/)
                 events, VSync & fields, root counters, callbacks
                 pads (PS1 protocol)   ──> ps2: libpad / padman
                 CD (libcd, streams)   ──> ps2: fileXio (USB/host) or cdvdman
                 memory cards (libcard)──> ps2: libmc, one file for each save (card_store.c)
                 drawing (records)     ──> ps2: our renderer (docs/ENGINE.md)
                 sound (sound.c)       ──> ps2: SPU2 voices (spu2.c, our IOP module ac3snd)
                 films (libpress)      ──> ps2: IPU (ipu.c)
                 projection            ──> geom.c (exact), points.c (VU0), VU1
```

## IOP modules

Loaded after an IOP reset (`SifIopReset` + `sbv_patch_enable_lmb`,
`sbv_patch_disable_prefix_check`), embedded in the ELF and loaded with
`SifExecModuleBuffer` in this order:

| Module | ps2sdk | For |
| --- | --- | --- |
| `iomanX`, `fileXio` | `libfileXio` | file access (game data, settings) |
| `usbd`, `bdm`, `bdmfs_fatfs`, `usbmass_bd` | (block devices) | USB storage: `mass:/AC3EXT/` |
| `sio2man`, `padman` | `libpad` | controllers: DualShock 2 → PS1 DualShock reports |
| `mcman`, `mcserv` | `libmc` | PS2 save files under `/BISLPS-02020RESUB` on the card. Old `.MCR` files serve as import sources. |
| `libsd`, `ac3snd` (runtime/iop) | spu2.c | SPU2: one packet a field with register changes and sound data, answered with what the chip shows; nobody waits but at the start, for a mission's samples and a new reverb |
| `cdvdman`/`cdvdfsv` (rom) | `libcdvd` | a burned disc or disc image: DISC1.BIN and MUSIC/*.PCM read with `sceCdRead` (platform/ps2/cdread.c) |

No module may end its start with `MODULE_REMOVABLE_END`, as ps2sdk's `sdrdrv` does. The
module loader in the console's ROM knows only "stays" and "does not stay", takes it for
the second, and frees the memory of a module that goes on running. From a disc the USB
drivers (loaded for the player's own maps and photos) came to lie in it, and the next
sound sent there ended in an exception of the I/O processor. `iop.c` refuses such a
module since 26 December 2026, and `ac3snd` does what `sdrdrv` did.

## The pieces

Each was first checked on a PC against upstream's model for 20,000 fields, then
given its PS2 side.

| Piece | The game's side (`game/platform/`) | The PS2's side |
| --- | --- | --- |
| Events, vertical blanks, counters | `machine.c` | `ps2/main.c`: start-up, frame loop, paced by the real vertical blank |
| Projection | `geom.c`, to the PS1's bit | `points.c`: whole streams on VU0 |
| Drawing | records (`ac3/gs_rec.h`) | `runtime/src/gpu.c`, `gs_backend.c`: [ENGINE.md](ENGINE.md) |
| Films | `mdec.c`: the interface, and a decoder for the PC | `ps2/ipu.c` |
| Disc, streams | `cd.c` | `ps2/disc.c` (files), `cdread.c` (a disc), read ahead by the IOP |
| Sound | `sound.c` keeps the voices' settings | `ps2/spu2.c` and our IOP module; `music.c`: the remastered music |
| Memory cards | `card.c`: the PS1's card, in memory only | `ps2/card_store.c`: files on the PS2's card |
| Pads | `machine.c` | `ps2/pad.c`: libpad, DualShock 2 |

Voices play on the sound chip's core 0, whose format is the PS1's. The builder's repacked
XA music plays on two voices of core 1; what is not repacked is decoded on the EE and
streamed.

## Building and running the native game

```
make -f Makefile.native      # build/native/ac3native.elf
```

Only the ps2dev toolchain is needed. Put `ac3native.elf` in
the game folder tools/prepare_gamefiles.py wrote (ACE3.BIN, DISC1.BIN) and
boot it from USB (mass:/AC3EXT/) or PCSX2 (host:). Log lines go to the EE
serial port (PCSX2: enable the EE console log).

`TEST_SCRIPT=1` makes a build that is flown by scripts and checks itself on the way
(docs/DEBUGGING.md).

## Memory card and controllers (PS2-native)

Saves go to the physical PS2 memory card as a PS2 title: a save directory
`mc0:/BISLPS-02020RESUB/` (slot 2: `mc1:`) with the Browser title and icon
(`icon.sys`, `RESUB.ICN`: the builder makes them from the player's own game
data, never stored in the repository. The icon is the game's MiG-33 model;
once a pilot on the card has reached all five endings it becomes the X-49
Night Raven, from the game folder's `RAVEN*.ICN`. Each aircraft has list,
copy and delete icons: a gentle sway, a barrel roll while a copy runs, a
stalling spin while the save is deleted; on the card they are `RESUB.ICN`,
`COPY.ICN` and `DEL.ICN`, about 350 KB with the save) and one
file per file the game saves, under the game's own name. The game's PS1 card
layer (`game/platform/card.c`) exists in memory. [The card store](../game/platform/ps2/card_store.c)
builds it from the directory at load and writes back only the
files that changed. Each changed game save goes to `NAME.TMP`, is read back,
and receives a `NAME.OK` commit marker. The loader can recover a committed save
after an interrupted replacement. `.NEW` belongs to earlier builds. The two
legacy import sources are `MEMCARD1.MCR` and `MEMCARD2.MCR` in the game folder.
Staged maps and photos also check for committed replacements during
discovery and reads. Card photos larger than 196,672 bytes still use direct
creation on a free number. A directory creation error reschedules the
pending save on the same card. A card change invalidates that image.
Folder and USB replacements try rename first and use a checksummed
commit record if rename fails. Keep the base, `.TMP` and `.OK` together
during recovery. A spare alone does not prove a write completed.
On the auxiliary USB drive, a generic open failure requires a complete
directory scan before treating a name as free. A failed scan blocks reuse.
See [device checks still needed](AUDIT_2517e5f.md#repair-status).
No card: the game says so. An
unformatted card: the game asks to format it, and formatting it there
formats the PS2 card.

The DualShock 2 is set up as a PS2 controller: analog mode locked on (the
ANALOG button cannot drop it, so the game's old "analog controls switch off
after taking damage" bug cannot occur), pressure-sensitive buttons on
(`g_pad_pressure`), and the game's motor values drive the motors directly.

## Languages

`tools/resub_build.py` turns the user's discs and translation patches into
one game folder with every translation as a language (see docs/BUILDING.md).
A translation is kept as `LANG/<ID>.DLT`, a sector delta against the joined
Japanese image (runs of DISC1.BIN sectors wherever the translation left them
alone, wherever they moved, plus the sectors it changed with what lies between
two of them, in a few large pieces: docs/PS2_FIT.md), and `LANG/<ID>.EXE`,
its ACE3.BIN. With more than one language installed the first screen
(`logic/start_screen.c`) asks which one to play, cursor on the last choice;
LANGUAGE MENU OFF starts straight in the saved one. It has the SCREEN setting
too, 4:3 or 16:9. It is drawn with the Mission
Builder's kit, after the title screen. The very first start (no AC3EXT.CFG)
always shows it, on the console's own language if it is installed, and takes
the screen's shape from the console's System Configuration. The music map is made against DISC1.BIN and looked up
through the delta, so the remastered music plays in every language.

One build runs every translation: the few code operands the patches change
(string addresses in the purge terminal, the credits' scroll limit) are read
from the loaded original instructions (`patched_addr`/`patched_imm` in
game/logic/port.h), and the Load Word Team music fix is applied to all.

## Remastered music

`python3 tools/music/match_remaster.py GAMEDIR/DISC1.BIN OST.zip -o GAMEDIR`
finds the tracks of the 2024 remastered soundtrack in the disc's XA music
channels (onset fingerprints, then waveform alignment and a waveform check),
matches their loudness to the game's, and writes `GAMEDIR/MUSIC/` (Tnn.PCM at
48 kHz, MAP.TXT). The native build plays the remastered audio in place of
each matched XA sector (platform/ps2/music.c), so the game's own streaming
still drives starts, pauses and stops. Each match covers the game's whole
song as its own stream index has it (ACE.SPH entries of stereo XA music: a
channel, a first sector, a length), so the remaster replaces the game's
version however long that runs; a match with no index entry starting
within 30 s of it (songs further into an entry) keeps the remaster's own
span. Ranges end where the next in their channel begins. A remastered
track plays through:
when the game loops its (often shorter) version back, the remaster plays on
to its own end and then continues from the game's loop point; another song,
a seek forward or the same song again after half a second without sectors
starts afresh where the game is. Linkage (Sky mix), added to the album from
Joint Assault, is in no AC3 disc: MAP.TXT names it as an alternative to
Linkage (`alt T02.PCM T01.PCM`), played from its beginning in Linkage's
place while MENU MUSIC is SKY MIX. Generated from the user's files; never
committed.

The builder lists the translations in a fixed order (the language setting
is an index into LANGS.TXT): Japanese, ENG_NEMO, ENG_LWT, ITA_LWT, then any
other by name.

## Settings (in game)

Every enhancement below is a run-time setting, not a build switch. GAME CONFIG
in the game's OPTIONS (Data Swallow, OPTIONS; also the Mission Simulator's) is
a list of four pages. It goes on: down from GAME SETTINGS are GRAPHICS and
EXTRAS. Both open one page in the dialog's style, with a tab for each kind of
setting (L1 and R1 change it; EXTRAS opens it at SOUND): up/down to pick a
row, left/right or Circle to change it, Cross to go back. Changes take effect at once and are saved to
`AC3EXT.CFG` in the game folder when the page closes; the file can still be
edited by hand.

There are no hidden switches of the renderer any more (since 1 January 2027).
Lines of an older file that name one (`texcache`, `native_batch`, `render_batch`,
`render_recovery`, `layer_rules`, `emotion_pool`, `renderer_stages`,
`renderer_policy`) do nothing and go with the next save.

GRAPHICS, the first row of the first tab, is the choice most players need:
**ENHANCED** (the default) or **ORIGINAL**, the picture of 1999. It sets every
row of DETAILS; whoever changes one of them has CUSTOM. The values are in one
table (`k_settings`: `def` is ENHANCED's, `plain` ORIGINAL's). A file saved by
an earlier version keeps its own values, so it shows CUSTOM until a preset is
chosen. What the screen is (SCREEN, HUD WIDTH, VIDEO OUTPUT, SCANLINES) and
FRAME RATE are no part of the presets.

| Tab | Setting | Key | Values (default first) |
|---|---|---|---|
| GRAPHICS | GRAPHICS | (none) | ENHANCED, ORIGINAL; CUSTOM when a row of DETAILS was changed. Chooses all of DETAILS at once |
| GRAPHICS | FRAME RATE | `frame_rate` | 60, 30. With 60, in a flight, there is a second picture between each two of the game's, drawn whole with the camera, aircraft, missiles, shots, trails and sparks half-way between the two; `game/logic/smooth.c`. The game itself still runs at 30: input, enemies and the HUD's numbers move as before, and every picture is shown a field later. Where the console does not keep up, a tick that begins late has no second picture, and after four of those the game stays at 30 for two seconds or more |
| GRAPHICS | SCREEN | `widescreen` | 4:3, 16:9 |
| GRAPHICS | HUD WIDTH | `hud_width` | WIDER, 4:3, FULL (16:9 only) |
| GRAPHICS | HUD SIZE | `hud_size` | FULL, 95%, 90%, 85% (the HUD smaller about the middle of the screen, both ways, for televisions that cut the edge off; its marks stay on their targets) |
| GRAPHICS | VIDEO OUTPUT | `video_output` | 480I, 480P, 1080I (component / D-terminal). The old key `output` is still read; its 720P becomes 480P. |
| GRAPHICS | SCANLINES | `scanlines` | OFF, ON (every other line of the 480-line picture darkened, HUD included) |
| DETAILS | RESOLUTION | `hires` | 480 LINES (2x), 240 LINES |
| DETAILS | EDGE SMOOTHING | `edge_smoothing` | 2X, 4X, OFF. In 480-line flight the EE and VU1 prepare the world once, and the GS draws it at subpixel offsets, band by band, and averages them before the HUD. It is the most a picture gets: when VU1 and the GS cannot keep up, 4X becomes 2X and 2X none, until there is room again. The [GS layout](VRAM_FREE.md#gs-memory) provides 21 or 24 slots before reservations. After four late pictures smoothing pauses for at least a second. FRAME RATE 60 gives way next. |
| DETAILS | VIEW DISTANCE | `view_distance` | EXTENDED (1: the far land baked per map out to 4 times the game's cut, the fog bands moved out to end at its horizon), NORMAL (0: the original's). There were 8X and 16X until December 2026: more far land than shows, and no steady 60; a file that has them (2, 3) means EXTENDED |
| DETAILS | FAR DETAIL | `far_detail` | ON (with VIEW DISTANCE: the game's own tiles past the cut, out to 1.75 times it, drawn by VU1 mipmapped and in GS fog, before the far mesh takes over), OFF (the far mesh alone past the cut) |
| DETAILS | TERRAIN EDGE | `terrain_fade` | FADE, POP IN |
| DETAILS | TERRAIN VARIETY | `terrain_variety` | TEXTURE TOO (slow light/dark and warm/cool patches over the world, and textures made to repeat mirrored by column and row), COLOUR (the patches only), OFF |
| DETAILS | GROUND DETAIL | `ground_detail` | OFF, ON (a fine detail texture multiplied over the ground's VU1 tiles, fading with distance through its own mip levels; GS fill only. Off by default: little shows, see runtime/src/gs/gs_detail.c) |
| DETAILS | MODEL DETAIL | `model_detail` | HIGH (simpler models from 2x the distance), MAXIMUM (4x), ORIGINAL |
| DETAILS | FILTERING | `filter` | ON (bilinear on the ground, and for clouds, rain, flares and vapour; other sprites and models stay sharp), OFF |
| DETAILS | MIPMAPS | `mipmaps` | ON (HD texture pack images and the ground pages VU1 draws get up to three smaller levels, the GS picks one by depth: less shimmer far off), OFF |
| DETAILS | SMOOTH SKY | `smooth_sky` | ON (the dark ramps of the sky split where their colours change most), OFF |
| DETAILS | DITHER | `dither` | ON (as the game asks), OFF |
| DETAILS | CLOUDS | `clouds` | VOLUMETRIC (below), FLAT (the original's squares; GRAPHICS ORIGINAL) |
| DETAILS | VAPOUR | `vapour` | ON (condensation near the speed of sound and in hard turns), OFF (GRAPHICS ORIGINAL) |
| DETAILS | BLOOM | `bloom` | OFF, SOFT, STRONG (the brightest parts glow; GS-only, before the HUD) |
| DETAILS | LIGHT SHAFTS | `light_shafts` | OFF, ON (rays from the sun past aircraft, clouds and ridges in front of it: a radial blur toward the sun's point, GS-only, before the HUD, 2x screens only) |
| DETAILS | MOTION BLUR | `motion_blur` | OFF, LOW, HIGH (a quarter-size history of the world, without the HUD, laid over it) |
| SOUND | SOUNDTRACK | `soundtrack` | REMASTERED (the 2024 soundtrack, if the builder was given it), ORIGINAL (the disc's; from the next track on) |
| SOUND | MENU MUSIC | `menu_music` | SKY MIX (Linkage (Sky mix), if the soundtrack has it), ORIGINAL |
| CONTROL | HIGH-G TURN | `high_g` | TYPE A (accelerate and brake together, and pull), TYPE B (brake and pull), OFF: see Flight controls below |
| CONTROL | SPECIAL WEAPONS | `special_weapons` | ON (Modern controls: the hangar's second weapon besides the common missile, SELECT changes; below), OFF (the game picks by the target) |
| CONTROL | FLARES | `flares` | ON (L3 and R3 together; MODERN only), OFF |
| CONTROL | MISSILE CAMERA | `missile_camera` | ON (Modern controls: the fire button held after a launch follows what was fired), OFF |
| CONTROL | AUTOPILOT | `autolevel` | ON (MODERN: L1 and R1 together level off), OFF |
| CONTROL | PRESSURE THROTTLE | `pressure_throttle` | OFF, ON (EASY and NORMAL: accelerate/brake follow how hard they are pressed; MODERN always does) |
| CONTROL | STICK HANDLING | `stick_handling` | MODERN (pitch and roll share a disc, a pull that is up to 11 degrees off counts as straight, full command in four ticks), ORIGINAL (MODERN's buttons with the original's stick: its mixing, its slower build-up). EASY and NORMAL always fly the original's |
| CONTROL | STICK RESPONSE | `stick` | ORIGINAL, LINEAR, SMOOTH, PRECISE (radial dead zone and curve; the page draws the curve) |
| CONTROL | VIBRATION | `rumble` | EXTENDED (the original's motors and more: the afterburner catching, the air brakes, explosions near by, a stall, a kill; `logic/rumble_more.c`), FULL (the original's), LOW, OFF |
| GAME | ENEMIES | `enemies` | AGGRESSIVE (from NORMAL on the enemy's aircraft fight: Flight controls below), ORIGINAL |
| GAME | WINGMEN PAGE | `wing_page` | ON (the hangar has a third page, the wingmen's: their aircraft, first order and special weapon), OFF (they are behind the pause menu's ORDERS only) |
| GAME | FAST LOADING | `fast_loading` | ON (a data record comes as fast as the disc, HDD or USB drive gives it, up to 32 sectors a field: from power-on to Mission 1 the loads are 94 fields together, from 908), OFF (the PS1 drive's 150 sectors a second; `game/platform/cd.c`). Movies, voices and the disc's music keep their pace either way |
| GAME | BUG FIXES | `fixes` | FIXED, ORIGINAL (legacy bugs, docs/ENHANCEMENTS.md) |
| GAME | LANGUAGE MENU | `language_menu` | ON (ask at boot), OFF |
| KEY CONFIG | CONTROLS | `controls` | not on a tab: CONTROL on the game's own KEY CONFIG page, where MODERN stands beside EASY and NORMAL, and on the first screen (triangle). MODERN at first |
| (file only) | DRAW PATH | `drawpath` | 0 off; 1 tints each primitive by the path that drew it (green world batch, blue entry lists, red GPU polygons, yellow sprites; untinted: VU1 terrain); 2 by where its texels came from (red page cache, green image cache, magenta texture pack) |
| (boot menu) | language | `language` | 0 Japanese, 1.. LANG/LANGS.TXT |

**Languages.** The pages speak English, Japanese and Italian, like the
patches: the player's language (LANG/LANGS.TXT) decides. Buttons stay English in
Japanese, as the original's are, and are Italian with the Italian patch; the
boxes that say what the cursor is on have the language itself ("name: value"),
in letters like those of the patch's own pictures. All words are rows of
`game/logic/menu_words.c`, the letters are `menu_faces.c` (docs/FONTS.md).
KEY CONFIG's MODERN and the pause menu's rows are cut from the page's own
pictures where those are the original's, and written with letters of the port's
where a patch drew them anew (`menu_english_art`).

The table is `game/logic/settings.c` (one row per setting: label, key, page,
values); the pages are `game/logic/ports/o2_a/engine_pages.c` (drawn with
the game's own rectangles and font), and the PS2 side, AC3EXT.CFG and the GS
backend's switches, is `game/platform/ps2/settings_store.c`. The reference
build never shows the buttons (`g_settings_menu` stays 0), so the host check
is unchanged.

**In flight**, the pause menu has a sixth row, OPTIONS
(`game/logic/pause_pages.c`): the settings that can change between two
pictures, seen at once behind the page. Those are the CONTROL tab, the control
type, FRAME RATE, HUD WIDTH, SCANLINES, FILTERING, SMOOTH SKY and the three
post effects. What GS memory is laid out by (resolution, edge smoothing,
texture cache, video output), what is made while a mission loads
(view distance and the land's looks) and the screen's shape are not there.

**PHOTO MODE** (`game/logic/photo_mode.c`) is the pause menu's row under it.
The mission stands still; the camera starts behind and a little above the
player's aircraft and may go 4 km from it, but not into the ground.

| Control | Does |
|---|---|
| Left stick | move: forward, back, to the sides |
| Right stick | turn |
| L2, R2 | down, up |
| L1, R1 | roll |
| D-pad | the panel: which row, and its value |
| Triangle | the panel away, or back |
| Circle | takes the photo |
| Square | the camera and all values as they were |
| Cross | the pause menu |

The panel: ZOOM (1 to 4 times), LOOK (eight sets of colours), BRIGHTNESS,
CONTRAST, RED, GREEN, BLUE, BLOOM, LIGHT SHAFTS, VIGNETTE, and AIRCRAFT (the
player's own drawn or not). All of it ends with the page: the two settings it
borrows, BLOOM and LIGHT SHAFTS, are put back. The view record is another one
for the draw passes only, so the mission does not know that the camera was
away.

The colours are three GS passes over the finished 3D world
(`runtime/src/gs/gs_photo.c`): what is under a channel's cut taken away, the
rest multiplied, a lift added. A photo is read back from GS memory before the
panel is drawn, and written as `PHOTO001.JPG` and so on (the size of the 3D
picture, quality 90, some 50 to 100 KB: `runtime/src/jpeg.c`). Where to
(`photo_store`, `runtime/src/storage.c`):

1. the folder the game runs from, when that can be written to: a USB drive, or
   the ELF's folder in PCSX2;
2. from a disc: a USB drive, in `/AC3EXT`. Its driver is loaded when PHOTO MODE
   opens for the first time, beside the disc's: the C library keeps the way it
   reads the disc (`iop_load_usb_beside`). OPL running the game from a USB
   drive has that port itself, so there the drive is not available;
3. the memory card, in the save's directory, up to 60 photos, and only when 24
   KB stay free for saves. Slot 1 first, then slot 2.

The page says which it was. Both ways are tried in PCSX2 (an emulated drive
with FAT32, a card image); neither has run on a console yet.

**The Mission Replay** (`game/logic/replay_player.c`): SELECT opens a panel,
the D-pad works it, SELECT closes it. START leaves the replay and the six
buttons that ask the game's director for a shot stay as they were.

| Row | Values |
|---|---|
| SPEED | PAUSE, 1/4, 1/2, NORMAL, 2X, 4X |
| CAMERA | AUTO (the director), BEHIND, SIDE, NOSE, COCKPIT, ORBIT |
| WATCH | PLAYER, TARGET (whom the player was after), every other aircraft by number and model |
| TEXT | the lines over the picture on or off |
| FROM THE START | right begins again |

The director's own shots are of the player and the target; with another aircraft
to WATCH he gets that one's place and speed instead, and all of his shots are of
it. One that is shot down stays in the picture for two and a half seconds.
With any camera but AUTO the right stick turns it about the aircraft and the
left one moves it nearer or further; both work while the record is paused.
Slow motion spreads a tick over two or four frames and mixes the last two
ticks for each (`smooth_part`, `game/logic/smooth.c`), so it is as smooth as
flying. The record itself can only run forwards. The later games' replays
have no documented controls of this kind to follow; the choice of rows is ours.

**SAVE in the Mission Simulator** has no mission to go with it. It writes
AC3EXT.CFG (or the settings on the memory card, when the game runs from a
disc) and nothing else, at once: all of the above, and the game's own options,
the controls, sound, screen position and GAME SETTINGS, which otherwise live
in a pilot's record (`game/logic/game_options.c`: the keys `game_options` and
`game_pad1` to `game_pad6`). The game starts with them from then on. A pilot
who is loaded still brings his record's; only the one who was flying when they
were saved keeps them, until his record is written again. The page's second
line opens the game's own dialog, which writes the pilot's record with the
simulator's times and ranks. SAVE in a campaign is as it was.

`TEST_SCRIPT`, `PROF_NATIVE` and the like remain build
switches: they are development tools, not settings.

## Display enhancements

- **2x rendering** (default; RESOLUTION setting, `hires=0` for 1x): the
  game's 320x240 framebuffers are drawn at 640x480 (targets 640x512: the
  rows under the picture are drawn too). There is no PS1 VRAM in GS memory:
  the EE copy (g_vram) is brought up to date from a target (every second
  pixel) only when the game reads that region (texture, copy, VRAM->CPU).
  With `hires=0` the same targets are drawn at 1x.
- **720p** was dropped in December 2026. Its 640x768 targets left 11
  texture slots: not enough for the texture pack (20 slots of its own), and
  the picture was the same 640-wide image stretched 3x down. A 480p signal through an external line
  multiplier shows the same detail.
- **1080i** (VIDEO OUTPUT 1080I, `video_output=2`), the way Gran Turismo 4 did
  it: a 640x540 picture (2x across, 2.25x down; 480 wide for 4:3) that the
  CRTC triples across and doubles down (each line once in both fields), so 540 real
  lines in a 1080i signal. Not seen on a console yet. The Z buffer stays; 27 texture slots. 2D gets
  uneven line doubling at 2.25x.
  With SCREEN 16:9, menus (480 wide) are shown from a copy in the middle of 640
  pixels and films are 360 of 480, black beside them.
- **Sub-pixel vertices**: what the projection has left over below the pixel
  goes to the GS (1/16 pixel), so geometry does not snap to whole pixels.
  Every producer says so itself (docs/RENDER_CONTRACT.md, "What a polygon
  says of its corners"); until 23 December 2026 the renderer also looked
  corners up by the pixel they lay on, which now and then found another
  object's.
- **Widescreen** (optional): SCREEN 16:9 (`widescreen=1`).
  The 3D world is projected with X squeezed to 3/4 (a 16:9 field of view in
  the 4:3 picture; set the TV to stretch / 16:9). The terrain outline, sky,
  horizon, effects and target-marker visibility use the wider view, so the
  sides are filled in. The HUD is projected at 4:3 and the renderer squeezes
  everything drawn from the HUD's ordering-table entry on into the middle of
  the screen, so it keeps its shape (full-width bars stay full width). Panel
  clip rectangles (the radar) are squeezed with it. **Between the missions**
  everything is 4:3 with black beside it: the menus' pictures, the films and
  the title are 4:3 art. The black is in the picture (`black_beside`,
  gs_display.c: the target lies one page further right in its buffer, and 424
  of its pixels are shown for the 320 of the game's), because PCSX2 stretches
  whatever a narrower display rectangle shows.
- **Z buffer**: a 640x512 Z16 buffer (GS pages 160..239 at 480 lines). In the 3D world, primitives with depths of their own are
  drawn with a GEQUAL test and, unless semi-transparent, write it; those
  without are tested at their entry's depth; the sky, the HUD and 2D keep
  the draw list's order alone. It is cleared once a world picture.
- **Terrain edge** (`terrain_fade=0`: tiles pop in): the game stops drawing
  its tiles at a fixed depth. The last 6000 units before a newly cut-in
  tile's nearest corner blend into what lies behind (the far tiles or the
  mesh), vertex by vertex on VU1.
- **HUD width** (16:9 only; default `hud_width=1`): the HUD is 4:3 art, and
  the renderer squeezes it into the 16:9 picture. `0` keeps its 4:3 shape
  (squeeze 3/4); `1` (WIDER) squeezes it to 13/16, which makes the radar
  (art about 0.92 as wide as tall) round and the rest of the HUD 8% wider;
  `2` (FULL) spreads it over the whole width. Markers projected from the
  world (lock boxes, arrows) are pre-squeezed by 3/4 over the HUD's own
  squeeze, so they stay on their targets.
- **View distance** (default EXTENDED, `view_distance=1`: 4 times the game's
  terrain cut; 0 NORMAL): the land past the cut, the way Ace Combat 5 and
  Zero draw theirs, in two layers:
  - the **far mesh** (game/logic/ports/exe_a/far_mesh.c): a height field to
    the horizon baked per map (all of it within the first few frames), one
    vertex per tile corner with the mean of the tiles meeting there: heights
    halfway between each tile's nearest vertex and the highest point of that
    quarter of the tile (ridges and peaks still lift it), colours from the
    tiles' texels times their quads' colours by area, times TERRAIN
    VARIETY's macro colour at the corner (as the tiles have it). Cells of 1,
    2, 4 and 8 tiles with distance, going into the haze (the sky's ground
    band colour, which the game's fog palettes are copied from) as the
    terrain's fog bands do, then faded into the sky over the last 15%.
    VU0 projection, Gouraud strips drawn first in the world without the Z
    buffer, far rows first.
  - the **detailed far tiles** (far_terrain.c; FAR DETAIL, default on):
    more of the game's own tiles out to 1.75 times the cut, drawn by VU1
    (gs_vu1_far.c), the last quarter faded out into the mesh, within a 4 ms
    EE budget (the mesh no longer counts against it, and a missed frame
    pulls the reach in only while the tiles cost a real share of it). They
    were off for a while once the mesh came in: they shimmered in hatched patterns (four
    texels a pixel, no mipmaps) and came out pale, because their list hung
    at entry 4093 before that entry's palette packets, so the 17th fog
    band's palettes (all fog colour, loaded at 4094) were in, and the PS1
    colour cue greyed their vertex colours. Now the ground pages carry
    mipmaps (page_mips, gs_imgcache.c), the tiles hang one entry after the
    fog band the game's own tiles use at the cut (with its palettes), and
    they fade into the mesh's haze with GS fog (XYZF2, FOGCOL = the sky's
    ground band colour, F from the cue vertex: linear over the bands' range,
    as the mesh, fitted as K0 + K1 A / vz). They show what the mesh cannot,
    such as the city skyline across the bay. Without perspective or a Z
    buffer (both DISPLAY settings) VU1 cannot take them and the mesh alone
    covers the land past the cut.
  The fog moves out with it: the terrain's 16 fog bands (`fog_table`) start
  a quarter farther and end 4 times as far, at the mesh's horizon, so
  the tiles near the cut are lightly hazed instead of fully, and the mesh
  carries on from there; the haze for models and effects moves out by
  the same factor (`g_haze_shift`; not the sky's, which came out dark). The
  terrain fades into the mesh behind it, and the sky's ground band (drawn
  with the mask bit set to hide the cut) no longer masks the far land.
  Fading polygons blend at their vertex alpha whatever their texels' STP
  bit (TEXA, gs_core.c: they used to brighten). Before December 2026 it was
  off by default: with the fog bands where the game had them the mesh had
  to start at least 65% into the haze, so the far land was a grey wash.
- **Where geometry is worked out**: the ground on VU1 (`far_terrain.c`,
  `gs_vu1_far.c`), the far land's mesh on VU1, the models' vertices on VU0
  (`points.c`) and their polygons on the EE, straight into VU1 batches
  (`display_native_poly`: words with fractions and depths, kept outside
  guest RAM and drawn in a batch when the walk reaches their entry), and
  effects one projection at a time (`geom.c`).
- **Profiling**: `make -f Makefile.native PROF_NATIVE=1` logs timing zones
  (game/include/ac3/zone.h) every 600 fields as ms/field and calls.
- Per-vertex notes (sub-pixel, depth) last for the draw list they were made
  for (a generation per list), in a 32768-entry table. Coverage in flight
  (PCSX2): 86% of polygons have every vertex found, 8% some, 6% none (2D and
  HUD). The rest are vertices the game computes on the CPU from projected
  ones (subdivision midpoints, sprite corners, clipped segments): those need
  their drawing code to carry 12.4 coordinates.

### Playing from a disc (DVD-R, OPL disc image)

Reading DISC1.BIN through the disc's file system (`cdrom0:`) stalled the game
for 0.6-1.1 s a read in PCSX2, and every remastered-music read seeked the
drive away from the game's own stream. On a disc (`storage_read_only()`), so:

- `cdread.c` reads the disc's directory once, at the start, and is asked for every
  file after that; TILES.BIN and the other files beside the game are streams of its
  own (`cdr_open`) of up to 128 KB a read, not the file system's of 2 KB. What
  somebody waits for goes before what is read ahead, a read that fails is tried
  four times, and the sound is looked after meanwhile.
- `disc.c` finds DISC1.BIN (and the language's `.DLT`) there and reads them with `sceCdRead` into bounce buffers:
  three streams (the game alternates music, voices and data) of two 48-sector
  windows each, the next window of a stream read ahead in the background.
- The PS1 drive's streams (`platform/cd.c`: XA music, voices, movies, ReadN
  data) ask `disc_sector_ready` before each sector. A sector not in yet starts
  its read and the emulated drive waits, as through a PS1 seek, instead of the
  whole game. Block reads (`CdRead`) still wait for their sectors.
- `music.c` reads MUSIC/Tnn.PCM in 2.7 s banks with `sceCdRead`, queued after
  the game's reads, and never waits for one: until a bank is in, its frames
  are held back and the track plays on from them once it is, that much behind
  the game (at most a second; a seek starts on time again). It used to play
  them as silence, so a track began a bar in, abruptly, after a gap.
- A USB drive is looked for when the Mission Builder's page or PHOTO MODE opens, and
  its maps come into the page's list when it answers. Until 26 December 2026 the page
  stood still for it, a second and a half where there was none.

PCSX2, same mission: slow (over 1.1 s) 60-frame intervals went from most of
them to 5 of 223, all on loading screens; worst music read inside a frame
0.25 ms (was 1.8 s).

### Disc 2 missions

The joined DISC1.BIN holds both discs' streams, every disc-2 entry of
ACE.SPH flagged "on this disc", so `disc_both()` reports 1: the briefing
takes the mission's own disc as the one in the drive, and the other disc
checks (mission select, save prompt, cinematics) see the disc they want
(`disc_number_for`), as if the player had swapped. The disc-2 missions (Zero
Gravity on) no longer ask for a swap. (Reporting the game's disc 3 instead,
which every check accepts, took those checks' other branch: disc-2
cutscenes and missions ran their streams without their scripts.)

The joined disc's disc-2 sectors keep their disc-2 headers, and the game
takes a voice stream's position from the sector header (kcd_stream_reader):
those positions were behind where the drive read by the length of disc 1,
so a stream never reached its end, the radio call after the first never
started and the mission's script stalled with the stream playing on.
`read_next` writes the address the sector is read from into its header (on
disc 1 the same bytes). Folders built before the full join (only 42 of the 210 disc-2 streams
marked) need rebuilding with tools/resub_build.py.

### XA voices and the picture

XA starts with a four-field cushion including the packet carrying the
data. A burst of six stereo sectors or the same block count in mono permits earlier key-on. The pitch
tracks the lowest lead in a 30-poll window, aiming for 30 ms within 1%.
When either sector arrival or polling detects a negative lead, stop once
and add three fields to the next start, capped at 15. After 1,800 calm
polls the cushion can fall by one field.

PCM playback uses two 4,096-frame halves. Reject old replies and
reacquire the playing half before writing after a long gap. Count from
the previous request to the current EE time, including the age of the
latest reply. Reserve 20 ms for SIF queue admission and 2 ms for packing
and transfer. The margin does not guarantee transfer completion.

The per-window `audio recovery` row separates stale replies, phase
reacquisition, invalid status and DMA submission failures. The XA
sector and service counters count restarts by detection path. Only an
XA ring overflow contributes to both the full and audio error counts.

### Full-screen movies

The movie's 24-bit frames (pages 300/340) are filled black when a movie
switches the display to 24 bits, so its first fields no longer show what the
previous one, or the menus, left there.

### Engine heat haze

Behind each exhaust puff the game copies 16 pixels of the picture into a
palette row and draws a 16x5 sprite through it, half transparent. The copy
runs with the set-mask bit on (GP0 E6h), so every colour gets bit 15 (STP)
and the sprite is averaged with what is behind it: a faint shimmer. The GS
draws the 16 pixels into one of the palette area's last 16 slots (kept out
of the texture cache's use) with FBA for that bit and TEXA keeping the
source's own otherwise, never into the PS1 VRAM image: drawn into the image,
PCSX2's hardware renderers took its page for a render target and textured
the player's aircraft and the sun's flare from that copy, which flickered.
Without the STP bit the puffs came out as solid blocks of the flame's white.
Every copy takes the least recently used of the 16 slots, even when the
game copies to the same palette row as the puff before (it always does):
with the same palette address again, PCSX2 keeps the palette it already
loaded whatever TEX0 asks (a GS-local copy is not a write its CLUT cache
sees), and every puff after the first was drawn with the first one's
colours, so blocks of the flame's white trailed below the engines and over
the aircraft (it looked see-through). With a slot per puff the result
matches the PS1 frame for frame.
In an emulator all of an exhaust's are taken with the first (`gsb_looks_ahead`): each was a
wait for the graphics card. The puffs then do not show one another, which nobody sees.

### Mirrored textures at 2x

A flat quad whose texture runs backwards (the radar map is one quarter
drawn four ways) never samples, on the PS1, the texel at its right or
bottom edge's U or V: that edge is not drawn, and the last pixel samples a
whole step in. At 2x the last target pixel came within half a step and
sampled the edge texel (the next quarter's edge): a dark line along the
radar's right and bottom. Such an edge's U (V) moves one texel in.

### Full-width polygons in the widescreen HUD

A polygon spanning the whole draw width in the HUD's part of the frame (a
screen effect, a full-width bar) is not squeezed to 4:3, as full-width
rectangles already were: the Electrosphere's darkening and colour layers
covered only the 4:3 middle of a 16:9 picture.

### The screen as a texture

The mission's end, being hit and the Electrosphere draw the picture back
over itself (15-bit texture pages inside a framebuffer). Such a page is
textured straight from its render target, at the target's scale, instead of
being read back to the EE and sent up again (a GS drain per page, several a
frame), and the HUD's widescreen squeeze leaves those primitives alone:
squeezed, the effect covered only the 4:3 middle and stacked nested copies
of the picture.

### Sub-pixel corners outside the world

Outside the 3D world a polygon keeps the fractions of its projected corners
when its producer gives them (the cutscenes' cloud backdrops would move a
whole pixel at a time).

### Drawing order with the Z buffer

With the Z buffer on, the world's opaque native polygons go out first, as
one batch sorted by texture; everything else keeps the game's order. Four
rules keep that equal to what the PS1's ordering table gives:

- **Depths in one unit.** Every polygon's Z is the view's depth (the
  terrain's unit). A model's vertex depths are kept scaled up by its depth
  shift (the same one its table entry is found with); they now come down by
  it. Unscaled, a plane's Z was up to 2^shift times too far and the ground,
  clouds and smoke behind it showed through: enemy aircraft partly
  see-through or missing pieces.
- **Depthless primitives tested at their entry's depth.** Sprites, lines
  and polygons without vertex depths inside the world (clouds, smoke,
  flashes, the engines' heat haze) are tested against the Z buffer, without
  writing it, at the depth of the ordering-table entry they are in (entry n
  holds depths 8n..8n+7), about 6% nearer so they stay on the surfaces they
  lie on. Drawn untested, a far cloud went over a nearer plane already in
  the batch. The screen used as a texture stays untested (an effect over
  everything).
- **Native polygons among the game's own packets.** A native polygon added
  to an entry that already holds packets of the game's is drawn when the
  walk reaches the newest of those packets (the PS1 walks an entry newest
  first), and an aircraft's polygons when the walk reaches their entry of
  the aircraft's own 39-entry table, not all at its world entry.
- **Nothing nearer than a screen copy in the batch.** The heat haze copies
  a row of the picture into a palette in the middle of the walk; the copy
  must not see what the PS1 had not drawn yet. The batch keeps to the
  entries more than 16 beyond the nearest haze copy of the frames before
  (for half a second after the last); the rest draws in order.

Lines keep no depth test: one depth for a line that can run from the
horizon to the camera (the Electrosphere's grid) hid all of it behind
nearer things.

### Palette switches and sub-pixel corners of native polygons

A native polygon that differs from the one before only in its palette
writes TEX0 again with the new palette. That TEX0 was built from the
register's shadow, which holds an "unknown" marker (all ones) after any
palette or image upload: texture block 16383 in a format the GS does not
have, and the plane drew grey or garbled (most often at full throttle,
where the haze uploads a palette per puff). It is now built from the value
last asked for, and a polygon drawn after an upload writes TEX0 again first
(the palette loads with it). TEST's Z bits are added the same way.

Each corner of a native polygon now keeps its sub-pixel fraction on its
own. All or none per polygon (and a triangle asked about a fourth corner it
does not have) put a shared vertex at its fraction in one polygon and on the
whole pixel in its neighbour: cracks along shared edges in models and the
ground. A vertex found is found for every polygon using it.

### Movies that fall behind their sound

When the game falls more than 6 fields behind the vertical blank, the
display's schedule restarts from now; the drive now streams on for the
fields given up (up to a second; beyond that it was a load), as long as the
XA voices' ring is under half full. A full-screen movie that kept missing
vertical blanks used to fall behind its own sound and the voices ran dry
every couple of seconds (the intro news movie: 21 times in under a minute
under PCSX2, 3 now). A stream whose ring fills before its cushion is out
starts its voices then.

### Experimental USB disc read-ahead

Default is off. To A/B on the same ELF, make an empty `DISCFAST.CFG` alongside
`DISC1.BIN` in the USB game folder and restart. Remove it and restart to
restore the original path. This is intentionally not enabled for DVD, OPL
disc images or PCSX2 HostFS.

The worker uses independent read-only descriptors, one bounded request and a
separate cache bank; only the main thread delivers guest sectors or invokes
callbacks. Late/failed prefetch falls back to the original demand read. The
IOP file server still serializes its requests, so overlapping CPU work does
not guarantee lower latency when another storage request arrives. Compare
prefetch hits/late, worst disc/PCM time, SPU2 service gaps and missed physical
vblanks for the same mission/cutscene and USB hardware. Do not enable by
default until real-hardware results demonstrate an improvement.

### The port's own menu pages

They are made of what the game has (`logic/menu_kit.c`), so that nothing of
them looks added:

- *Letters*: the game's system font, a sheet of six that the title loads
  (`kit_letters_take` copies two of them while it is there); buttons use the
  one the options' buttons have, title boxes the taller one.
- *Buttons, arrows*: the corners of the options' buttons, from the options'
  pack. The game has them in grey alone and tints them; what is chosen is
  tinted past white, which is what makes a ring go from red to amber and
  letters yellow. `KIT_ORANGE` does the same.
- *Layout*: box, name tag, line, black column and footer of `kit_page` lie
  where GAME SETTINGS has them, to the line.
- MODERN on KEY CONFIG is set from the letters of MEDIUM and NORMAL, the notes
  around the controller from the page's own words. The titles of the two unused
  missions are pictures the disc has empty: they are set from the letters of
  the other titles (`o2x_mission_picture`).

### EXTRA and ROUTES

Two buttons under BACK TO TITLE on the game's OPTIONS page
(`game/logic/ports/o2_a/route_page.c`, `movie_page.c`).

**EXTRA** is the original's own Movie Player: its page, its table of streams
and the way back into the menu are all in the retail game, without a button
that leads there. The page is finished: twenty rows (the opening, the thirteen
films, the three "Memories" slide sequences, the staff roll and the X-49 film
of the AppenDisc if the builder was given that disc). A film opens once the
missions around it are done (`after[]`, from the save's own mission bytes);
the Mission Simulator has them all. The pictures of the list are frames the
builder takes from the player's discs (`THUMBS.BIN`,
`tools/ac3lib/movie_pictures.py`); they go to VRAM at (576, 256), which this
page has for itself.

**ROUTES** opens the ROUTE MAP: the 52 missions and the five endings on one
chart, a lane for each path. The D-pad follows the chart's lines, up and down
where a path forks. A mission done has its path's colour, the ones that come
next blink, the rest shows its number alone: no title, nothing of how to get
there. The chosen one's title, place and, at a fork, what it depends on are in
words; the whole chart is small in the black column. The Mission Simulator
shows all of it. The page only shows: missions are started where they were.

### The Music Player and the MODEL DISPLAY

EXTRA's other two pages are the original's as well. The MODEL DISPLAY goes
through its 48 models as the simulator's hangar does: left and right from
aircraft to aircraft, up and down through its versions (`k_model`,
`ports/o2_c/free_hangar.c`).

Its box of measures was empty in the original, and the badge, the class and the
damage tolerance were whatever the hangar had shown last. Yet the menu's pack
begins with a table made for this page: 51 rows of 24 bytes like the hangar's,
with rows for the transports, helicopters and boosters, and nothing reads it.
Now `o2x_model_there` does. Where the figures come from:

- **What can be flown**: the hangar's own, so that both pages say the same. They
  are the first bytes of its four packs, and `ld_request_head` reads only those.
  The table agrees with them but for the top speeds. The pictures with a name and
  figures on the page that shows a model whole have a third set of speeds; they
  are the game's pictures and stay.
- **All others**: the table. A model's number is not its row (`model_row`). A
  speed of 0 is one nobody gives: dashes, as those pictures have it. These rows
  have no class, so `model_kind` says what it is, in the words of `menu_words.c`.

Model 40 is the R-501 Rhincodon. Its plate said R-352 Sepia (booster), in the
Japanese original as well; the picture for the whole model has the right name, and
`rhincodon_plate` makes the plate from that. It is an aircraft of its own now.
On that page a short name also had bits of the options' buttons beside it
(`long_name_clear`).

### MISSION BUILDER

A button of its own in the simulator's menu; docs/MISSION_BUILDER.md. Its tiles
are in `TILES.BIN`, which the builder makes from the player's discs
(docs/MAP_FORMAT.md), its maps are saved where photos are.

### The hangar reads ahead

The free hangar (the simulator's and a JAILBREAK pilot's) shows aircraft out of five
packs, and those of another game out of PLANES.BIN. For an aircraft of another maker the
original stops the music, reads the next pack and goes on. `logic/pantry.c` reads all
five (0.6 MB) and that file (3 MB) into the EE's memory from the moment the hangar opens,
16 KB a tick, by handles of its own (`disc_fetch`, disc.c), on a disc in the
background: then a change of pack is a copy. Asked for before it is there, a pack comes the
old way. A mission's loading gives the memory back.

### JAILBREAK

A new game plus (`game/logic/jailbreak.c`), on the page with a pilot's six files
(title, Download). After the files the original has one more place there: S, the
Mission Simulator, for who has seen all five endings, and N, a new story, while
that is chosen. **J** is the third in it, after N, by the same test
(`o1_mission_feature_complete`). Chosen, the flights' static comes over the page
and goes again (`noise_dissolve`), and the story begins, with no question about
the level: it is the fourth. The original's code knows four and calls it "very
hard", its record of a pilot keeps times and ranks for four, and no screen of its
own offers the last: enemies that were hit press on in place of breaking off, the
best pilots among them fire the best missile, and all that hard does it does. Such
a story has the simulator's hangar: every aircraft in every version of it, from
Mission 1. Otherwise it is one as any other, saved to a file of the pilot's; the
level is there where the others are.

Until 25 December 2026 it was a fourth row under NEW GAME's levels, there after a
first visit to the simulator. The owner could not get it to come up. The Mission
Simulator's page of levels has the fourth row now (`o2x_level_page`), its words put
together from the letters of the three the game has pictures of.

### Flight controls

**EASY and NORMAL are the game's own**: nothing the port has added lies on their
buttons. High-G turns, flares, the autopilot on both rudders, the missile camera,
special weapons and the wingmen's orders on the pad belong to MODERN
(`settings_modern_only`; until 25 December 2026 most of them worked in every
layout, and an owner who started with NORMAL found his throttle and rudders
doing things they never did). The settings say so while another type is chosen.
What remains there to be switched on are PRESSURE THROTTLE and STICK RESPONSE,
both off at first; orders to wingmen are in the pause menu.

**MODERN** is what a new game starts with (since 26 December 2026; an AC3EXT.CFG that
says otherwise keeps what it says). The first screen asks, on triangle: MODERN or CLASSIC.
It flies as NORMAL whatever a pilot's own record says (`easy_controls`).
It is the third choice of CONTROL on the game's own KEY CONFIG page
(`ports/o2_a/control_page.c`); while it is chosen the page says beside its
picture of the controller what the buttons do. It needs an analog controller. The layout is that of Ace Combat 04,
5, Zero, 7 and 8 where they agree (the manuals' and
[strategy wikis'](https://strategywiki.org/wiki/Ace_Combat_04:_Shattered_Skies/Controls)
tables):

| Button | Does | In the later games |
|---|---|---|
| R2, L2 | throttle, air brake, by pressure | the same in all |
| L1, R1 | rudder, by pressure; both: autopilot | the same (7, 8: "level flight") |
| L2 + R2 and pull | High-G turn | 7, 8 (type A) |
| Cross | gun | the same |
| Circle | missile; held after a launch: follow it | the same |
| Triangle | next target; held: look at it | the same |
| Square | radar range (light press), map (hard press) | 04, 5, Zero: map |
| R3 | change the view | the same |
| right stick | look around | the same |
| L3 held | look back | - |
| D-pad | orders to the wingmen; without any: look around | 5, Zero, 8: the same |
| Select | missile / special weapon, if one is aboard; nothing else | 04, 5, Zero: the same (7, 8: Square) |

Both rudders together do what Select held does in the original layouts
(`autolevel`). Single rudder inputs remain pressure sensitive. In the original
layouts Select keeps its short press (view) and long press (autopilot).

**High-G turn** (`logic/flight_assist.h`, `flight.c`), after Ace Combat 7 and
8, whose types A and B it has. Pull at least 25% on the processed pitch axis
while holding accelerate and brake together (type A) or brake (type B), each at
least at 128 of 255.

- The nose comes round 1.31 to 1.45 times as fast as in a full pull, 1.36 for
  most: [measured in Ace Combat 7](https://gamerch.com/acecombat-7/948361) at
  550 knots and 1900 m. Aircraft that are in both games, or whose descendants
  are in this one, have their own factor (`highg_gain`). It scales the pitch
  step passed to attitude integration; the stored response, speed, lift and
  stick position work as before.
- It has no clock. The air brakes are out and the thrust is taken back, so
  speed goes fast (1022 to 374 km/h in 2.1 seconds, 80 degrees, in a test
  flight at 1900 m), and at the speed where the aircraft stalls it ends. The
  buttons then have to be let go once.
- It comes on within three ticks (Ace Combat 7: 0.05 to 0.3 seconds).

The turn before December 2026 was 2.25 times as fast for a second and ended by
the clock.

**Enemies** (`logic/dogfight.c`, ENEMIES on the GAME tab and in the pause menu's
OPTIONS). The original's difficulty is in the damage, in how many may go after the
player (one on EASY, two otherwise) and in how good a missile is; its aircraft fly the
same on all levels. They give a target up after one to four seconds near it, the one the
player has marked never goes for him, and one he follows flies on ahead of him for up to
43 seconds before its one trick. So in a pass from ahead nobody fires. With
AGGRESSIVE (the default) they fight from NORMAL on, the more the higher the level and
the better the pilot in the mission's own record:

- two to four at a time are after the player, and stay. One he is behind turns on him,
  an escort too, and relieves the hunter furthest away.
- They lead him, come from both sides, and make one attack at a time: in, a missile, out
  again at full speed, back from further off. One that does not get its nose round goes for
  the place behind him, slower and so tighter; if that takes more than four to seven
  seconds it leaves and comes again, instead of turning circles with him.
- With him behind them they have one manoeuvre at a time: they break, roll, reverse at low
  speed, pull down and away, or stop in the air and let him past. It costs them: for 5 to
  15 seconds after it, by the skill, they have none, fly on at full speed, towards a friend
  if one is ahead, and can be shot at.
- They fire in a pass from ahead too, HARD and VERY HARD with more than one missile on
  its way, and now and then a special weapon by the aircraft: two missiles, a M.I.R.V., a
  homing laser. Between two launches at the player there are 7, 5 or 3.7 seconds at least.
- Flares are rare. From skill 2 on (NORMAL with a good pilot) an aircraft has one salvo,
  the best two, with 25 seconds between them, and after anybody's there are none at all for 30,
  25 or 20 seconds (NORMAL, HARD, VERY HARD). Whether it uses them is one throw of the dice for
  an **attack**, which is everything that comes within three seconds of its first missile:

  | of a hundred | the first attack at it | the second | from the third on |
  |---|---|---|---|
  | NORMAL, a good pilot | 10 | 20 | 30 |
  | the best there are on VERY HARD | 18 | 37 | 55 |

  In a break, a reversal or one of the figures it throws none: that was its choice. Until 2 January
  2027 each missile had its own throw at the full 30 to 55, so two at once drew flares
  from the best in 80 of a hundred cases and the parts of a M.I.R.V. nearly always.
  Ace Combat 8 is the model, as far as it is known: its pilots choose what to do by weighted dice with
  a set of weights for each of five ranks, flares are one choice among the manoeuvres, the
  low ranks never have it, and a mission can forbid it (read from the source of a mod for it,
  github.com/Mike-0000/ac8-mods, AcePilotsMod; it has no weights in it). That it grows with the
  attacks is this game's own. Of AC7 no more was found than that enemies have flares, its drones too.
  In `fight_bench.py` (12 missions, two minutes each, twice) HARD and VERY HARD went from 0.3 to 0.8 salvos
  a flight to 0.1 to 0.3; what the player shoots down did not change by more than chance.

What the scripts rely on is as it was. An aircraft on a path, with a task, called away or
held by the script is none of these (`keen`), the goals, counts and flags the scripts ask
for are not written, an aircraft goes no further than 1.25 to 2.2 times the room its
mission gives it, and evasion, the ground and the area's edge still come first. In a test
the missions' clocks and events ran as before; how long a fight takes is another matter.
Clouds are cover, by the rules of Ace Combat 7 as far as they are known. They need CLOUDS
with a volume and ENEMIES: AGGRESSIVE, from NORMAL on, and hold for both sides:

| | here | where it is from |
|---|---|---|
| a missile inside a cloud | turns 30% slower, until it is out again (`cloud_turn`) | AC7's `HomingReductionInCloud`, standard missile, campaign: 0.3 (online 0.61), from a mod's list of the game's values (nexusmods.com/acecombat7skiesunknown/mods/3633). That 0.3 is what is lost, not what is left, is a reading: its neighbour `LockonRangeReductionInCloud` is |
| ... with its target over 75 degrees off its nose | has lost it for good (`flares_decoy`) | both games have such an angle; 75 is AC8's standard missile (ac8-database.pages.dev). Out of clouds this game's missiles go on turning, as they always did |
| a target inside a cloud | a missile locks on from a fifth less far (`cloud_reach`), so a lock near the limit breaks | AC8: 20% of the standard missile's range; AC7 has the same field and does the same by all accounts |
| from inside a cloud | the seeker, and an enemy's patience, takes half as long again (`lock_box_update`, `ai_missile`) | AC7 does this; **how much is a guess**, nobody gives a figure |
| special weapons that steer (SHORT RANGE, GROUND MISSILE, M.I.R.V. and its parts, TWO MISSILES) | as the missile, whoever fires them and at the ground too | **this game's own rule**: the sources say most of AC7's are spared |
| HOMING LASER, O.S.L. | the shorter reach to lock on, nothing after that: the laser flies straight once it is off, the O.S.L. comes from above | the same |
| bombs, the rocket | nothing: they need no lock | |
| missiles from the ground | the shorter reach as well (`ground_weapons`); guns not | the same |

Where it is white around the aircraft is where it counts (`clouds_about`). Both games also ice an
aircraft up that stays in; not here. What it comes to (`fight_bench.py`, twelve missions, VERY HARD, clouds
nowhere against everywhere): missiles at the player 4.0 and 2.6 a minute, damage 41 and 26%; for a pilot who evades 5.3 and 2.9, 49 and 25%.

**Guns and missile sites fire all round** (`all_round`, ground.c). In the missions each has a sector, 90 to 180
degrees as a rule and 15 in one place, and nothing above 80 degrees. The enemy's that stand on the ground or a ship have
neither limit where his pilots are aggressive. What stays: their reach, how low they aim (from level to 10 degrees up, by the mission, so
flying low helps), one missile at the player at a time, and the sectors of turrets on an airship's or the SPHYRNA's
side, top and belly and of helicopters, which the hull is in the way of. The player's side keeps its
sectors. In nine missions, circling 3 km from the densest group (`fight_bench.py --pilot sites`), about three times as many fire at a time
(NORMAL 0.45 and 1.55 on average, VERY HARD 0.6 and 1.7); their missiles go from 2.0 to 2.9 and 3.0 to 3.4 a minute.

Geofront, space, the net and Bug Hunt are the original's, and so is EASY. With ENEMIES:
ORIGINAL the flight is the same to the bit (`flight_compare.py`: 5,400 pictures of three missions, the simulated memory included).

`tools/tests/fight_bench.py` counts what it comes to: fourteen missions, three minutes
each, three times, against a pilot in the tool who never evades.

| | hunters at a time | one flies at him within 1,600 m | missiles at him, a minute | he shoots down | flares in a flight |
|---|---|---|---|---|---|
| EASY (either way) | 0.5 | 6% of the time | 0.0 | 3.2 | 0 |
| NORMAL, original | 0.8 | 9% | 0.1 | 2.5 | 0 |
| NORMAL | 1.0 | 14% | 1.3 | 2.1 | 0.4 |
| HARD, original | 0.8 | 11% | 0.3 | 2.2 | 0 |
| HARD | 1.3 | 19% | 2.8 | 1.5 | 0.9 |
| VERY HARD, original | 0.8 | 9% | 0.2 | 2.1 | 0 |
| VERY HARD | 1.6 | 25% | 5.5 | 1.4 | 1.7 |

Of the time one is after him and near, it is turning circles in 5 to 8 of a hundred,
getting away from him in 4 to 6, and on its way out and back in 6 to 12 (3 before).

**VERY HARD is settled** (the owner, 26 December: "finally feels challenging. We are keeping
it this way"). Its line in `k_level` and what `k_skill` gives its pilots stay as they are;
work on the others, or on what all of them share, is measured against this table. (The flares in it are
from before 2 January 2027, when the owner asked for fewer at the first missile.)

**Wingmen** (`logic/wingmen.c`). The original's follow the mission's plan: they leave
everything marked TGT alone, look for somebody else near their place now and then, and
need five to twenty seconds of an enemy in front of them before a missile leaves. The
orders are those of Ace Combat 5 and Zero:

| D-pad | Order | What they do |
|---|---|---|
| up | ATTACK | the player's own target; none, or one far off: what is in front of him, or near them |
| down | COVER | whoever is after the player or near him; else they stay beside him |
| left | DISPERSE | each its own target, wherever; again: only aircraft, only ground targets |
| right | SP WEAPON | off or on, besides the order; on at first |

An order takes the place of the mission's goal for as long as it stands (`ai_goals`),
behind the game's own care for missiles, the ground and the edge of the area; while a
script flies them they do not hear it. With one they fly by the same rules as the
enemies above. AS BRIEFED, how every mission begins, is the mission's own plan and the
original's flying. What nothing can shoot down is left alone unless the player picks it.
The sign for an order stands on the HUD's long line for three seconds.

AI wingmen have unlimited SP ammunition (INF). Reload time and target checks still apply.
Choose TWO MISSILES, M.I.R.V., HOMING LASER, SHORT RANGE (air only), GROUND MISSILE
(ground only), O.S.L. or SPREAD BOMB. A human second pilot still carries the displayed
quantity. A wingman fires a special in a missile's place,
from half as far again, and the HUD says whose it was. (Until 26 December 2026 the two
missiles were launched without a direction and hit nothing.) In the first three minutes
of Mission 1 with a player who only circles, they shoot down nine aircraft on ATTACK,
from three before.

- The **O.S.L.** comes from above and does not miss, so it is kept for the mission's
  targets (TGT) and for the one the player has marked. What scripts protect it leaves alone.
- **Spread bombs** need a run of their own (`bomb_run` in dogfight.c), on ATTACK or
  DISPERSE with a target on the ground: level at 400 m over it, a bomb where it will come
  down there (one and a half times the aircraft's speed, the game's own fall), straight on,
  round again; what else it comes over on its way gets one too. For it a wingman may go below the height his mission keeps him at (Mission 4:
  three and a half kilometres), with an eye on the ground ahead; afterwards the game's own
  rule has him climb back. On the host most came down 25
  to 65 m from the target, with a blast of 200 m. In four minutes on DISPERSE GROUND bombers
  took out as much as missiles do in Mission 2 (15 units), and more in 4 (17 for 13), 14 (5
  for 0) and 18 (6 for 4).
- Both do the damage the player's do. For everything else a wingman's weapon does what his
  aircraft's missile does, as in the original (`damage_apply`).

**The wingmen's page** (`logic/wing_hangar.c`). With WINGMEN PAGE (GAME tab, on at first)
the hangar has a third page behind the aircraft and its weapons, one for each wingman the
mission begins with, in the story and in the simulator. It is made of the hangar's own
parts: his aircraft in the window, with the shutter, the measures and the maker's sign; his
special weapon as the game's own card, with its name and bars; his first order on the card
above, with a sign of ours. Up and down choose between the three, left and right change
it, circle goes to the next wingman and after the last one into the mission, cross back,
START into the mission at once. (Until the evening of 26 December it was a page of the pause
menu's kind that came up once the mission had begun.)

- Who flies along stands in the mission's record. The hangar reads that ahead while the
  player chooses (`logic/pantry.c`, 0.3 to 0.7 MB), looks up the units of his side with a
  named pilot, and the mission then takes the record from memory: its loading has nothing
  left to wait for on the disc. If it is not there in time the page waits for it, and if it cannot be read
  there is no page.
- Aircraft, weapons and orders reset to mission defaults on the next sortie, including
  a repeat of the same mission. Old `wing_weapons` config values are ignored.
- **The aircraft** (`wing_choice`). In the story a wingman can have what the player could
  take himself on that mission, and the one he is known for whatever the mission: Dision the
  UI-4054, Keith the XFA-36A, Erich the SU-37, Rena the X-49, Fiona and Cynthia the R-103.
  In the simulator and after the JAILBREAK any of them, the player's own Ace Combat 2
  aircraft too. Only the R-352 is on no list: the library has no model of it. As the mission
  has him is always the first.
- Its model is the mission's if one of its units flies that type. Any other comes out of the
  Mission Builder's UNITS.BIN (`logic/wing_planes.c`, docs/PS2_FIT.md, "Free memory"): the
  model into the extra part of the game's memory, its number into one of the ten places of
  the pack's table that no mission uses, its texture into a page of the EE's memory
  (`UNIT_PAGE`, docs/RENDER_CONTRACT.md). It flies by the library's record of that type; what
  kind of pilot he is, how much he takes and how he thinks stay the mission's. Without
  UNITS.BIN a wingman can have what the mission has models of.
- What scripts and effects know an aircraft by is the type the mission has him in
  (`wing_type`): with another one the XR-900's, the X-49's and the Aurora's events still find
  who they mean. The player's own aircraft was among the choices before, and showed as
  another one: his model is made of parts that no unit can have.
- The page behind the pause menu's ORDERS has the same choices during the mission.
- When two play, the second player's is the first of them (docs/MODES.md, "Two players").

**RECORDS** opens in the Mission Simulator too, with the best of the account's files
(`logic/files_best.c`), and has a page behind it, ACES: docs/ACES.md.

**Special weapon** (`logic/special_weapons.c`), as every game since Ace Combat
04 has it. The hangar's second choice is one weapon, with two entries: one for
aircraft (scene + 938), one for ground targets (+ 939), and the game picks by
the target. With Modern controls an aircraft has the common missile and, if
the choice was another one (SHORT RANGE, GROUND, M.I.R.V., bombs, the laser),
that as its special weapon. Select changes between the two whatever the target
is; a mission begins with missiles. Each has its own launchers, so one can be
fired while the other reloads; both use the aircraft's one store, the count on
the MSSL gauge. Its name, as on its card in the hangar (O.S.L., PLASMA BEAM,
ANTI-NANOBITE BOMB ...), stands in the free strip between the altitude and
that panel while the special weapon is chosen. Mission 22's device for its one
target goes before either. Two missions are flown with their one weapon and no
missiles, whatever was aboard last and wherever they are started from: Bug
Hunt with the anti-nanobite bomb, Zero Gravity with the plasma beam
(`special_fit`).

**TLS** (`logic/tls.c`), the ADF-01's, where the player has given the builder his Ace
Combat 2: docs/AIRCRAFT_IMPORT.md.

**Flares** (`logic/flares.c`). Ace Combat 7 and 8 have them on L3 and R3
together, and so has every layout here.

- One salvo is three pairs. How many an aircraft carries goes by its age, as in
  Ace Combat 7: six there for the oldest and two for the newest, here six to
  three (one extra salvo per player aircraft). The count stands over the MSSL panel for two seconds after
  a salvo and while a missile is on its way.
- They draw a missile for two seconds, within some 1,400 m. It gives its target
  up as one does at its end (the lock's count, so the warning goes too), steers
  for the flare (`wpn_homing` asks `flares_lead`) and flies on straight after.
  Released too early they do nothing: the missile comes later.
- Neither stick's own button counts with them: a stick alone waits four reads
  of the pad for the other (`flares_buttons`).
- In a replay they are moving puffs of kind 11 in the game's own record.
- The enemy's work the same way on missiles of the player's side; a flare draws only
  what is after the aircraft it came from.

**Clouds** (`logic/clouds.c`, `runtime/src/gs/gs_clouds.c`). The original's two layers
are flat squares, thin lines from anywhere but above and below. The lower one is a
field of cumulus now: a cloud is up to fourteen lumps that face the eye, up being
up whatever the roll, each a picture with its own light and its own alpha
(`tools/cloud_puffs.py`: noise with light falling into it). Microsoft Flight
Simulator 2004 made its clouds that way. The upper layer is a field of flatter, thinner
ones, closer together, through which light comes.

- *Where*: a grid of cells 2.6 km wide; a cell's own numbers say whether there is a
  cloud in it and which. A replay has the same sky. Height, how many and how thick a
  layer is come from the mission's record of the original's two; missions
  without clouds have none, and a layer that lies on the ground stays the original's mist.
- *Mountains*: none goes through one. Each asks how high the land under it is
  (`far_land_top`, from the far land's own table) and lies above that, as on real
  ridges; the more it has to rise, the more of them are left out.
- *Light*: from the mission's haze and sun, brighter above and towards the sun, the
  haze's colour below and with the distance. A lens flare goes out behind them.
- *Flying into one*: a lump fades as it gets close, and inside of one the picture
  whitens, not so much that the HUD is lost. All of that goes by the distance, not
  the depth, so that nothing changes when the eye only turns; the whitening follows
  within a quarter of a second. A lump is upright where it is, not where the middle
  of the picture is. What would lie past the 4,096 texels a corner can be at is cut off
  (it came in again at the other side: flicker on the way in and out).
- *What it costs*: 0.2 to 0.8 ms of the EE in PCSX2's count, and one to two pictures
  of pixels, three to four for a moment inside of a layer. A cloud has as many
  lumps as its size on the screen asks for, and above a budget (`k_budget`, less with EDGE SMOOTHING, which draws the
  world more than once) all have fewer. **On a console it is not measured yet.**
- The Mission Builder's editor has none: they would lie over the map.

**Vapour** (`logic/vapour.c`). A collar of small clouds about the body between
about Mach 0.93 and 1.05, on the way up and down, and sheets over the wings from
about 5 g. A sheet has its wing's own shape: `wing_take` cuts the aircraft's nearest
model at seven places along the half span and keeps the leading edge, the trailing edge
and the upper side there (with the parts that move, so a swing wing has it too), once a
mission for each. The aircraft the camera follows is drawn leaning with the stick, ahead
of the camera: the vapour takes that pose from `aircraft_leans`. For every aircraft, and in replays. Both are drawn with the puffs of the
game's explosions in its grey palette; nothing in it is new art.

**Missile camera** (`logic/missile_cam.c`). The series has it since Ace Combat
04: hold the fire button after a launch. Here the view goes to the missile,
bomb or rocket after a third of a second, behind it and to one side; as the
target comes near it draws back so that both are in the picture. Letting go is
the way back at any time.

- *What was hit is what is looked at.* The weapon says so itself
  (`missile_cam_hit`, from where the game takes the damage off): the view
  stays where the shot ended, turns to the aircraft or vehicle it struck,
  follows the wreck and draws far back for two and a half seconds.
- *Every weapon*: a M.I.R.V. goes on with one of its parts
  (`missile_cam_split`); the O.S.L. has nothing to fly behind, so its target
  is looked at from the start.
- *No HUD*, as since Ace Combat 04, but for the subtitles (`g_hud_hidden`).
- *The aircraft levels itself* meanwhile, by the autopilot's own steps but
  without its sign and its sound (`flight.c`): both hands are on something else.

The game's own view record is changed for the draw passes alone and put back before the next
tick, and the seeker keeps working from the pilot's view, so nothing of the
logic knows of it.
