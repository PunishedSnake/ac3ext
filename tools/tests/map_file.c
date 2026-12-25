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
    static MadeTile made[MADE_MOST], made_back[MADE_MOST];
    static OwnUnit units[OWN_UNITS], units_back[OWN_UNITS];
    u32 seed = 1;
    for (int kind = 0; kind < 6; ++kind) {
        for (u32 i = 0; i < MAP_CELLS; ++i) {
            seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
            const u32 x = i & 255, z = i >> 8, sea = 100 + (x & 1) + 2 * (z & 1);
            grid[i] = (u16)(kind == 0 ? 7 : kind == 1 ? sea : kind == 2 ? seed & 2047 : kind == 3 ? (seed & 63 ? sea : seed >> 8 & 2047)
                          : kind == 4 ? (x > 60 && x < 130 && z > 40 ? (x * 7 + z * 13 + (z / 9) * x) & 511 : sea) : i == MAP_CELLS - 1);
        }
        MapFile head = { .mission = 9, .sets = 2, .level = -1024, .set_id = { 1, 2 }, .set_tiles = { 432, 90 }, .x = -5, .z = 77, .turn = 1000, .name = "A TEST" }, got;
        /* tiles made for it, and units: from none to all there can be */
        head.made = (u16)(kind * MADE_MOST / 5); head.time = 6; head.weather = 0x42; head.goal = (OwnGoal){ .kind = GOAL_DEFEND, .minutes = 7, .x = -9, .start = 1, .start_up = 225 };
        for (u32 k = 0; k < MADE_MOST; ++k) made[k] = (MadeTile){ (u8)(k % 3), (u8)(k * 7), (u16)(k + 1), (u16)(k * 31) };
        for (u32 k = 0, air = 0, ground = 0; k < OWN_UNITS; ++k) {
            const bool flies = k < OWN_AIR;
            units[k] = (OwnUnit){ .kind = flies ? UNIT_FLIES : k & 1 ? UNIT_STANDS : UNIT_HOVERS, .type = (u8)k, .side = (u8)(k % 3), .order = (u8)(k % 4), .x = (s16)(k * 100), .z = (s16)-k, .up = 600, .turn = (u8)(k * 9), .wave = (u8)(k % 6) };
            if (kind == 0 || (flies ? air++ : ground++) >= (u32)kind * 6) units[k].kind = 255;
        }
        const u32 size = map_file_write(file, head, grid, made, units);
        memset(units_back, 0, sizeof units_back);
        if (!map_file_more(file, size, made_back, units_back) || memcmp(made, made_back, sizeof *made * head.made)) { printf("map %d: the made tiles do not come back\n", kind); return 1; }
        for (u32 k = 0; k < OWN_UNITS; ++k)
            if (units[k].kind != units_back[k].kind || (units[k].kind != 255 && memcmp(&units[k], &units_back[k], sizeof *units))) { printf("map %d: unit %u does not come back\n", kind, k); return 1; }
        if (size > MAP_FILE_MOST || !map_file_ok(file, size, &got) || got.level != -1024 || got.x != -5 || memcmp(&got.goal, &head.goal, sizeof got.goal) || got.weather != 0x42 || strcmp(got.name, "A TEST") ||
            !map_file_grid(file, size, back) || memcmp(grid, back, sizeof grid)) { printf("map %d does not come back\n", kind); return 1; }
        if (!kind && size > 256) { printf("a pattern of %u bytes\n", size); return 1; }
        if (map_file_ok(file, size - 1, &got) || map_file_ok(file, 100, &got)) { printf("a short file is taken\n"); return 1; }
        for (int k = 0; k < 400; ++k) {
            seed = seed * 1664525u + 1013904223u;
            const u32 at = (seed >> 3) % size, bit = 1u << (seed >> 29);
            file[at] ^= (u8)bit;
            if (map_file_ok(file, size, &got)) { printf("damage at %u is not seen\n", at); return 1; }
            file[at] ^= (u8)bit;
        }
    }
    /* version 1 had neither, and 0 where they are now */
    {
        MapFile head = { .sets = 1, .set_id = { 1 }, .set_tiles = { 9 } }, got;
        for (u32 k = 0; k < OWN_UNITS; ++k) units[k].kind = 255;
        u32 size = map_file_write(file, head, grid, made, units) - 4;
        memcpy(&head, file, sizeof head);
        head.version = 1; head.size = size; head.crc = 0;
        memcpy(file, &head, sizeof head);
        u32 crc = ~0u;
        for (u32 k = 16; k < size; ++k) { crc ^= file[k]; for (int b = 0; b < 8; ++b) crc = crc >> 1 ^ (crc & 1 ? 0xEDB88320u : 0); }
        head.crc = ~crc;
        memcpy(file, &head, sizeof head);
        if (!map_file_ok(file, size, &got) || !map_file_grid(file, size, back) || memcmp(grid, back, sizeof grid) || !map_file_more(file, size, made_back, units_back) || units_back[0].kind != 255) {
            printf("a map of version 1 is refused\n"); return 1; }
    }
    free(file);
    return 0;
}
