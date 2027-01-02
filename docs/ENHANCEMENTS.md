# Re-Sublimation: enhancements and legacy bug fixes

The plan for turning the native port into the extended edition. Every
enhancement is a setting (OPTIONS > GRAPHICS / EXTRAS, `game/logic/settings.c`)
unless it is a pure fix. Status: **done**, **in progress**, **planned**.

## Legacy bugs of the original game

Sources: the Ace Combat wiki's glitch page (Japanese version section) and The
Cutting Room Floor. Causes are ours to find in the native code.

| Bug | Where | Status |
|---|---|---|
| Missiles pass through a target, usually the first one fired at it (the southeast launcher on Megafloat; some helicopters) | "Paper Tiger", "Partners", "Claustrophobia" | **fixed** (BUG FIXES): the hit test checked only the weapon's next position with a little slack, so a fast missile could step over a small target between frames; the whole step is tested now (`swept_hit`, weapons.c). To confirm in those missions |
| Analog controls switch off after taking damage until ANALOG is pressed | "Paper Tiger", F/A-18I with analog controls | **fixed**: the DualShock 2 is locked in analog mode and the game always sees a DualShock |
| Unused mission "Mission Code" crashes when loaded; "Game Show" cannot be finished | GameShark-only missions | **fixed**, both in the Mission Simulator (docs/FREE_FLIGHT.md) |
| Wrong music in one mission (fixed by Load Word Team in their patch) | | **done**, for every language |
| Terrain pops in as square tiles | | **done** (TERRAIN EDGE) |
| Wobbling vertices | | **done** (always: the PS1's whole-pixel vertices are gone) |
| Polygon sorting errors in the 3D world | | **done** (always) |
| Our own: IPU movie bitstream (luma DC sizes 10-11) | | **done** |

Also planned: an audit of the decompiled code for out-of-range table reads,
variables used before they are set, and frame-count timing (needed for 60 fps).

## PS2-native systems

| Item | Status |
|---|---|
| Saves on the memory card as a PS2 title (own directory, one file per save file, icon.sys and an original Browser icon from the builder) instead of a PS1 card image | **done** (an icon from the game's own aircraft models, made by the builder from the user's files: planned) |
| DualShock 2 driven natively: analog locked, pressure buttons, motors | **done** |
| Pressure-sensitive throttle and air brake in flight (PRESSURE THROTTLE) | **done**: with EASY and NORMAL, when switched on, the accelerate and brake buttons, wherever the key config puts them, become the game's analog throttle axis |
| Movies on the IPU | **done** |
| Sound on SPU2 | **done** |

## Rendering

| Item | Status |
|---|---|
| 2x resolution, widescreen, sub-pixel vertices, Z buffer, terrain fade, view distance | **done** |
| Perspective-correct texturing (no affine warping) | **done**: terrain, far terrain, and every model and effect polygon whose vertex depths come with it (TEXTURES) |
| Dither off (DITHER setting) | **done** |
| No PS1 VRAM copy in GS memory | **done**: the GS holds the two framebuffer targets, Z, a staging area, palettes and a 31-page texture cache; g_vram is the PS1 VRAM (see `runtime/src/gs_backend.c`) |
| Texture filtering for the ground (FILTERING); sprites and models stay sharp (their transparent texels would fringe) | **done**; mipmaps **done** (MIPMAPS: HD pack images and the VU1 ground pages) |
| GS per-vertex fog instead of the PS1 colour blend | **partly**: the far tiles fade into the far land's haze with the GS's fog; the near ground keeps the game's fog palettes, which are noted and not copied (`gs_fogpal.c`) |
| Banding-free sky | planned |
| Model and object draw distance / LOD | planned |
| 480p progressive output (VIDEO OUTPUT) | **done** (2x screens; movies stay 480i) |
| 720p output | **dropped** (December 2026): its 11 texture slots blocked the texture pack, 32-bit colour and a 24-bit Z buffer |
| 1080i output (VIDEO OUTPUT 1080I) | **done**, GT4's layout: 640x540 shown 3x across in FRAME mode, Z buffer kept |
| Native draw path: models | **done** |
| Native draw path: effects, sky, near-ground terrain, HUD, menus | **done** (23 December: no PS1 packets anywhere) |
| 32-bit colour, 24-bit Z buffer (PRECISION) | **done, then removed** (December 2026): a PSMCT32 work target resolved into the shown picture, and PSMZ24 beside PSMCT16S. Either left 21 to 23 of 41 texture slots and could not go with EDGE SMOOTHING, and with the depths as 1 / distance (RENDER_CONTRACT.md) and dithering little of them showed. Now everything is PSMCT16 with PSMZ16 |
| Aerial perspective toward the sun (far land) | **done**: after Hoffman & Preetham (GDC 2002), the far land's haze moves toward a warmer colour (80% of the way to the sun's) by cos^2 of the angle to the sun times the haze amount, per vertex on VU1 (`vu1_mesh.vsm`) and in the C path. Subtle: in Mission 1 at 3,600 ft with the sun on the horizon, 4% of the picture changes, by up to 16 levels. The far tiles' fog colour and the sky strip still take one colour |
| Ground detail texture (GROUND DETAIL, off by default) | **done, off**: a second strip per quad in `vu1_far.vsm` through GS context 1 (`gs_detail.c`): Cd x As / 128 from a 64x64 noise texture whose small mip levels are flat, so it fades by itself. It reaches the VU1 tiles only, not the game's subdivided polygons around the camera; in Mission 1 at 1,000 ft it changes 12% of the picture in 5-bit steps and little shows. Reaching the nearest ground would cost EE time (`docs/FPS60_AUDIT.md`) |
| Aircraft shadow | **tried, dropped**: a soft blob under the player's aircraft from the flight model's own ground height and normal. In the chase view the ground straight below the aircraft is under the bottom of the screen unless it flies within a few metres of the ground, and Mission 1's low sun throws a sun-cast one far off screen: nothing to see |
| Horizon occlusion culling | **not done**: the screen-space horizon (Lloyd & Egbert) assumes screen columns are vertical slices of the land, which AC3's rolls break; a world-space test per far tile costs more EE time than it saves, and the EE is the frame's limit |
| Edge antialiasing (GS AA1) | **tested, not worth it**: `AA1_TEST` (test builds) turns AA1 on for every opaque polygon, blending with the coverage. In PCSX2's software renderer, against the sky in Mission 1, 0.2% of the picture changes: the silhouettes barely soften, and the engine nozzles' inner edges grow dark seams (AA1 blends each triangle's edges with what is behind, before the neighbour that shares them is drawn). Worth a look on real hardware before it is dropped for good |
| Edge smoothing (EDGE SMOOTHING, 2X by default) | **done**: supersampling. The screen is drawn in 2 or 4 bands. In each, VU1 works out a primitive once and gives it to the GS 2 or 4 times, moved by a part of a pixel, on a grid where every sample has its own row and column. A third buffer holds the band's samples, their average goes to the picture, and the HUD over it (`gs_samples.c`). It costs the EE next to nothing, VU1 what reaches more than one band, the GS the world once more a sample ([figures](RENDER_STUDY.md#2-january-2027-smoothing-in-bands-p2)). It smooths what mipmaps and AA1 cannot: thin far things, textures without smaller levels, sprites |
| Cross-faded model LODs | **not done**: drawing both levels in the window costs EE time (the limit), and with MODEL DETAIL 2x/4x the switches already happen far off |
| Light shafts (LIGHT SHAFTS, off by default) | **done**: Mitchell's post-process (GPU Gems 3 ch. 13) with the GS alone, in `gs_post.c`: reduce, bright pass, a squared radial falloff drawn as a Gouraud fan, three passes of four scaled copies toward the sun's point, added back. The sun's point comes from `sun_flare`, kept per frame by the world's ordering table |
| Far mesh rings morph (CDLOD) | **done**: `far_mesh.c`, over the outer 30% of each ring |
| Sun flare hidden by the land | **done**: `far_land_hides_sun` (far_mesh.c) marches from the eye toward the sun over the far land's baked corner heights (baked on demand when VIEW DISTANCE is off); `sun_flare` leaves the flare out when the land is in the way |
| Contribution culling (ground objects under a pixel) | **dropped after measuring**: in the test flights no ground object came within 2 pixels of that size (the game's own draw distance keeps them larger), so there was nothing to cull |
| Image texture cache (TEXTURE CACHE): only the part of a page a primitive samples kept in GS memory | **done**: flight texture loads at 720p (since dropped) 19 MB -> 0.4 MB per 10 s (docs/VRAM_FREE.md) |
| Terrain variety (TERRAIN VARIETY): macro colour variation over the world, mirrored repeating textures | **done**: `game/logic/terrain_variety.c`; the ground's shape (collision) untouched |
| Far land (VIEW DISTANCE EXTENDED, the default: 4 times the game's distance): a height field baked per map past the game's cut, fog moved out to its horizon | **done**: ridges kept (corner heights lean to the quarter-tile's highest point), the tiles' macro colour, fog bands from `fog_table` stretched to the mesh's end |

## Speed

| Item | Status |
|---|---|
| Terrain projection on VU0 | **done** |
| The PS1's geometry coprocessor | **gone** (23 December): `geom.c` projects single points to its bit for the game's own use, VU0 and VU1 do what is only drawn |
| CD audio | **gone from the EE**: the builder's discs hold voices and music in the SPU2's own format; what is not repacked is decoded in runs |
| GS stream as a DMA chain | **done**: the VIF1 stream is a source chain (CNT runs, REF tags, END); data that already lies in EE memory (the far and near VU tiles' vertices and quads, the far land's grids) is read by the DMA in place instead of copied into the packet. The data cache is written back once after that data changes, not per send |
| Far land (VIEW DISTANCE) on VU1 from baked grids | **done**: `far_mesh.c` bakes, per map and per ring cell size (1, 2, 4, 8 tiles), each vertex's height and colour and where the ring morph takes it (the coarser level's surface there), a few rows a frame after the map loads (~1 MB with a transposed copy of the coarser levels). Each strip is two grid rows sent by REF tags; the VIF's write cycle (one qword in six) interleaves them, and `vu1_land.vsm` places each vertex from the strip's first one, morphs height and colour by view depth, then projects and hazes it as before. The EE only finds each row's runs of land cells, from per-row bit masks. Combat in Mission 1 (PC-sampled, PCSX2): far mesh 13.7% of EE time -> under 0.5%; EE idle 33% -> 51%. The previous EE path stays (`g_far_land = 0`), and builds the mesh until the grids are baked |
| Terrain variety on VU0, kept per tile | **done**: a tile's corner factors (`need_cf`) and a near VU1 tile's changed quads (colours, mirrored UVs: `NvCache` in `far_terrain.c`) depend only on where it lies, so they are kept by position across frames instead of worked out every frame; what is still worked out runs on VU0 (`tv_factor`: the four lattice points by their bilinear weights; `tv_quad`: per vertex the corner factors by its weights, then the colour, clamped). Combat (PC-sampled): terrain variety 9.6% of EE time -> 1.3%; EE idle 51% -> 58%. Colours within one 5-bit step of the integer path on 0.07% of pixels |
| Ring morph on VU0 | **done** (the EE path): the coarser cell's surface as one VU0 matrix-by-vector, then the lerp; `corner()` lookups no longer carry the bake's register saves (far mesh 4.8 -> 3.0 ms a call before the grids) |
| Model transforms on VU0, their polygons on VU1 | **done** (`points.c`, `vu1_tris.vsm`); whole models on VU1: not worth it, what is left is 0.9 ms with everything around it (docs/SPEED_AUDIT.md) |
| FAST LOADING: data as fast as the console's own disc, HDD or USB drive | **done** (GAME page, on): a mission's pack is some 630 KB, 2.1 seconds at the PS1 drive's pace and a few fields now, so nothing has to be loaded ahead into RAM (docs/PLATFORM.md) |
| 60 fps (interpolated frames over the 30 Hz game logic) | **done**, on by default (FRAME RATE: `game/logic/smooth.c`, docs/PLATFORM.md) |

## Audio and movies

| Item | Status |
|---|---|
| 2024 remastered soundtrack | **done** |
| Dolby Surround / Pro Logic II | **the original's own**: it hands every sound behind the listener to a second voice with one side turned over (`stereo_split`, `sound_side`), louder on the side it is on, which is what a Pro Logic decoder puts to the rear left and right. The port keeps the SPU2's signed volumes, so a receiver set to Pro Logic II gets it from the console's stereo output; the game's own sound option has to be STEREO |
| Better reverb, cleaner output rate | planned |
| Movie deblocking on the vector units | planned |

## Quality of life and modes

| Item | Status |
|---|---|
| Restart mission from pause | the game's own: its pause menu restarts the mission (the restart phase, `phase_enter_restart` in mission_flow.c) |
| Skip cutscenes, faster text, FOV, invert pitch | planned |
| Options in tabs, GRAPHICS as one choice (ORIGINAL, ENHANCED) | **done** (docs/PLATFORM.md) |
| MODERN controls on the game's KEY CONFIG page, High-G turns after Ace Combat 7 and 8, missile camera | **done** (docs/PLATFORM.md, Flight controls) |
| New game plus: JAILBREAK, a J after S and N on the page of a pilot's files once all five endings are seen: the original's hidden fourth level with every aircraft from the first mission | **done** (docs/PLATFORM.md) |
| The player's own Ace Combat 2: 38 aircraft to fly in the simulator with numbers from its guide book, the ADF-01 with a TLS; 45 as opponents in the Mission Builder | **done** (docs/AIRCRAFT_IMPORT.md) |
| Clouds with a volume, to fly around, above and into, lit by the mission's sun | **done** (docs/PLATFORM.md, Clouds); not measured on a console |
| Flares on L3 + R3 (MODERN), after Ace Combat 7 and 8; vapour near the speed of sound and over the wings in hard turns | **done** (docs/PLATFORM.md, Flight controls) |
| Orders for the wingmen, after Ace Combat 5 and Zero; special weapons (O.S.L. and bombs among them) and aircraft for them (in the story what the player could take, and the one each is known for; in the simulator and after the JAILBREAK any), chosen on a page of their own in the hangar | **done** (docs/PLATFORM.md, Flight controls) |
| Enemies that fight, by the level: more of them at once, attack runs, passes from ahead, manoeuvres, special weapons, now and then flares | **done** (docs/PLATFORM.md, Flight controls) |
| Free Flight, the two unused missions | **done** (docs/FREE_FLIGHT.md) |
| Photo mode (pause, free camera, no HUD), pictures as JPEG on a USB drive or the memory card | **done** (docs/PLATFORM.md) |
| Mission Builder: an editor in the air with tabs, pictures and groups; tiles of up to eight places on one map, brushes and pieces whose shores and slopes fit by themselves, turning and mirroring; 71 kinds of units with orders, skill and waves; six tasks; any hour and weather of the game; random maps of thirteen kinds of land | **done** (docs/MISSION_BUILDER.md); routes and areas to come |
| Movie Player (EXTRA on the OPTIONS page: the game's own hidden one, finished) and ROUTE MAP | **done** (docs/PLATFORM.md) |
| The opening film of the AppenDisc's X-49, from the player's own disc | **done** (docs/BUILDING.md) |
| Replay: pause, slow motion, fast forward, cameras of our own | **done** (docs/PLATFORM.md) |
| Aircraft hangar viewer | planned |

## Tools

| Item | Status |
|---|---|
| Builder: disc join, every translation as a language, remastered music (`tools/resub_build.py`) | **done** |
| Builder GUI (`tools/resub_gui.py`) | **done** |

Not planned: texture replacement packs (PCSX2 has its own; the target is
real hardware).
