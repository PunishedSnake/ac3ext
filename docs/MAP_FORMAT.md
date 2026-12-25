# Maps of our own: tiles, pages, files

A mission of the disc has one pack: one set of tiles, ten places for texture
pages in the PS1's video memory, 64 palettes. A map can only use the tiles of its
own pack, at most 511 of them, and nothing of another. The Mission Builder needs
tiles of any mission side by side. This is the form they have for that, from the
player's discs to the picture. The looks stay the original's: pages of 256 x 256
texels in sixteen colours, the same polygons, the same palettes and fog.

| | A mission's pack | A map of our own |
| --- | --- | --- |
| tile sets | 1 | 8 |
| tiles | 511 | 2,047 |
| texture pages | 10 (video memory) | 128 (main memory) |
| palettes | 64 | 512, 64 to a set |
| directions a polygon faces | 8,191 | 16,384 |
| models | in the 2 MB of the PS1 | in 2 MB beside them |

The story's missions fly over their packs as before.

## TILES.BIN

`tools/resub_build.py` writes it into the game's folder
(`tools/ac3lib/tileset.py`, whose first lines are the format to the byte): each
map of the disc as a tile set. Made from the player's discs, 26 MB; it never
ships and is never committed. From the retail discs: 55 maps, of which 51 differ,
and 289 pages, as many sets share theirs.

A set has its tiles (vertices, quads with page, palette, kind of ground, face
directions, colours), its pages and their smaller levels by number, 64 palettes,
the map the game lays with them, who flies over it, the colour of its distance.
Three things are worked out while it is made, so that the console need not:

- the levels of a page (128, 64, 32 texels a side): each texel the index nearest
  the mean of the four above it, under the palette that shows there;
- per tile its height, its lowest point, its mean colour and how much of it is
  water: the editor's frame, the radar's picture;
- the **open sea**: the four tiles the game lays it with, for even and odd rows
  and columns, and its **level**. Expo City's sea is at 1,024 units, Chopinburg's
  at 0. `map_begin` says where a map's sea is, and every set is moved to it.

A set is named by the CRC-32 of its tiles and palettes (`id`).

## In the game

`logic/tile_sets.c` puts a map together while the mission loads, in place of the
ground of the pack that was just unpacked (`map_unpacked`):

1. two megabytes (`MEM_EXTRA_BASE`, core/mem.h), mapped where the guest's
   addresses go on past its RAM (`guest_map_extra`): the grid, a second grid (what
   the editor shows of other maps), the models' table, the directions, the
   models. A model there is laid out as the pack's are, so collision, the near
   tiles, the far land and everything else that reads one needs no second way;
2. pages with their levels, and each set's palettes in the 16 shades of the fog,
   in the EE's own memory (`runtime/include/tile_pages.h`). The shades are the
   ones `palette_fades` makes (mission_load.c), towards the mission's own haze.
   The lamps of a city pulse in them as in a mission's (`map_lights`; up to 16 to
   a set).

A polygon names a page `TILE_PAGE | number` and a palette `set * 64 + row`. The
renderer sends pages to the GS as they are needed, into the slots all pictures
share (`runtime/src/gs/gs_tile_pages.c`); a set's palettes are one picture of
256 x 64.

`g_tile_mask` (ac3/tile_model.h) is what a word of the grid is masked with: 511
for the disc's maps, whose words have flags of the game above the number, 2,047
for ours. Whoever reads the grid uses it. `g_map_generation` moves when all of the
ground is another; one square is told to `far_grid_changed`.

A mission flown over its own ground from TILES.BIN has to look and be the same.
Test builds do that with `research_tiles=1`: guest RAM came out the same but for
the pointers themselves (missions 1, 4, 11, 17, 22, 29, 37, 53, two moments each),
the picture but for 0 to 75 of 286,720 pixels, by one or two of 31 steps.

## MAPnnn.AC3M

A saved map (`logic/map_file.h`): a head of 128 bytes with the sets' ids and
sizes, the mission whose sky and light it has, the sea's level, a name, where its
maker was last; then the grid, packed in words of 16 bits (8000h | n - 1, d: the n
numbers that stood d before once more; n: n numbers follow). An empty sea takes 164 bytes,
the game's own maps 17 KB on average, 38 KB at most. Damage is seen by a CRC-32.

No tile and no texture of the game is in it, only numbers: a map can be given to
anybody who has built their own copy. Twenty bytes of the head are 0 and kept for
what is to come: a layer of heights, units, routes, an objective.

## Not done

- **A height for each square.** Whole sets are moved to one sea; a square cannot
  be raised on its own. It takes an 8-bit layer beside the grid and one addition
  each in the near tiles, the far land's corners and strips, the ray casts and the
  five places that compare a tile's top.
- **Tiles of other games.** The form has room for them (pages of 16 colours, 2,047
  tiles); a converter would write another TILES.BIN on the player's own computer.
