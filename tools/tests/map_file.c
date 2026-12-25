/* The Mission Builder's map file (game/logic/map_file.c): what is written is
 * read again, patterns stay small, and a damaged file is refused. */
#include "logic/map_file.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    static u16 grid[MAP_CELLS], back[MAP_CELLS];
    u8 *const file = malloc(MAP_FILE_MOST);
    u32 seed = 1;
    for (int kind = 0; kind < 6; ++kind) {
        for (u32 i = 0; i < MAP_CELLS; ++i) {
            seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
            const u32 x = i & 255, z = i >> 8, sea = 100 + (x & 1) + 2 * (z & 1);
            grid[i] = (u16)(kind == 0 ? 7 : kind == 1 ? sea : kind == 2 ? seed & 2047 : kind == 3 ? (seed & 63 ? sea : seed >> 8 & 2047)
                          : kind == 4 ? (x > 60 && x < 130 && z > 40 ? (x * 7 + z * 13 + (z / 9) * x) & 511 : sea) : i == MAP_CELLS - 1);
        }
        MapFile head = { .mission = 9, .sets = 2, .level = -1024, .set_id = { 1, 2 }, .set_tiles = { 432, 90 }, .x = -5, .z = 77, .turn = 1000, .name = "A TEST" }, got;
        const u32 size = map_file_write(file, head, grid);
        if (size > MAP_FILE_MOST || !map_file_ok(file, size, &got) || got.level != -1024 || got.x != -5 || strcmp(got.name, "A TEST") ||
            !map_file_grid(file, size, back) || memcmp(grid, back, sizeof grid)) { printf("map %d does not come back\n", kind); return 1; }
        if (kind < 2 && size > 256) { printf("a pattern of %u bytes\n", size); return 1; }
        if (map_file_ok(file, size - 1, &got) || map_file_ok(file, 100, &got)) { printf("a short file is taken\n"); return 1; }
        for (int k = 0; k < 400; ++k) {
            seed = seed * 1664525u + 1013904223u;
            const u32 at = (seed >> 3) % size, bit = 1u << (seed >> 29);
            file[at] ^= (u8)bit;
            if (map_file_ok(file, size, &got)) { printf("damage at %u is not seen\n", at); return 1; }
            file[at] ^= (u8)bit;
        }
    }
    free(file);
    return 0;
}
