/*
 * logic/map_file.c - a map of the Mission Builder as a file (map_file.h).
 *
 * The grid is 65,536 numbers, row by row, and most of a map is a pattern: the
 * sea of two by two tiles, a town of the game's own. It is packed in words of
 * 16 bits: 8000h | n - 1, d: the n numbers that stood d before are here again
 * (d < n: a pattern goes on); n: n numbers follow.
 */
#include "logic/map_file.h"

#include <string.h>

_Static_assert(sizeof(MapFile) == 128, "AC3M");
enum { MOST = 0x4000, HASH = 4096, WORTH = 4 };

static u32 crc32_of(const u8 *p, u32 n)
{
    u32 c = 0xFFFFFFFFu;
    for (u32 i = 0; i < n; ++i) {
        c ^= p[i];
        for (int k = 0; k < 8; ++k) c = c >> 1 ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return ~c;
}

static u32 as_long(const u16 *g, u32 at, u32 d)
{
    u32 n = 0;
    if (!d || d > at || d > 0xFFFF) return 0;
    while (n < MOST && at + n < MAP_CELLS && g[at + n] == g[at + n - d]) ++n;
    return n;
}

static u32 pack(const u16 *g, u16 *to)
{
    static u16 s_last[HASH];           /* where these two numbers stood last (+ 1) */
    memset(s_last, 0, sizeof s_last);
    u32 out = 0, plain = 0;            /* plain: where the word is that counts the numbers written as they are; 0 none */
    for (u32 at = 0; at < MAP_CELLS;) {
        u32 best = 0, from = 0, hash = 0;
        if (at + 1 < MAP_CELLS) {
            hash = (g[at] * 2654435761u ^ g[at + 1] * 40503u) >> 7 & (HASH - 1);
            const u32 near[] = { 1, 2, 256, 512, at - (s_last[hash] ? s_last[hash] - 1u : at) };
            for (u32 k = 0; k < 5; ++k) { const u32 n = as_long(g, at, near[k]); if (n > best) { best = n; from = near[k]; } }
        }
        u32 step = 1;
        if (best >= WORTH) {
            to[out++] = (u16)(0x8000u | (best - 1)); to[out++] = (u16)from;
            plain = 0;
            step = best;
        } else {
            if (!plain || to[plain - 1] == MOST) { to[out++] = 0; plain = out; }
            ++to[plain - 1];
            to[out++] = g[at];
        }
        for (u32 k = 0; k < step; ++k, ++at)
            if (k < 64 && at + 1 < MAP_CELLS) s_last[(g[at] * 2654435761u ^ g[at + 1] * 40503u) >> 7 & (HASH - 1)] = (u16)(at < 0xFFFF ? at + 1 : 0);
    }
    return out;
}

u32 map_file_write(u8 *to, MapFile head, const u16 *grid, const MadeTile *made, const OwnUnit *units)
{
    memcpy(head.magic, "AC3M", 4);
    head.version = MAP_FILE_VERSION;
    head.cells = pack(grid, (u16 *)(void *)(to + sizeof head));
    u32 at = (u32)sizeof head + 2 * head.cells;
    memcpy(to + at, made, sizeof *made * head.made);
    at += (u32)sizeof *made * head.made;
    u32 many = 0;
    for (u32 k = 0; k < OWN_UNITS; ++k) if (units[k].kind != 255) { memcpy(to + at + 4 + sizeof *units * many, &units[k], sizeof *units); ++many; }
    memcpy(to + at, &many, 4);
    head.size = at + 4 + (u32)sizeof *units * many;
    head.crc = 0;
    memcpy(to, &head, sizeof head);
    head.crc = crc32_of(to + 16, head.size - 16);
    memcpy(to, &head, sizeof head);
    return head.size;
}

/* where what follows the grid begins; 0: nothing does, or it is not all there */
static u32 more_at(const u8 *file, const MapFile *head, u32 *units)
{
    const u32 at = (u32)sizeof *head + 2 * head->cells, then = at + (u32)sizeof(MadeTile) * head->made;
    *units = 0;
    if (head->version < 2 || then + 4 > head->size) return 0;
    memcpy(units, file + then, 4);
    return *units <= OWN_UNITS && then + 4 + (u32)sizeof(OwnUnit) * *units == head->size ? at : 0;
}

bool map_file_ok(const u8 *file, u32 size, MapFile *head)
{
    if (size < sizeof *head) return false;
    memcpy(head, file, sizeof *head);
    if (memcmp(head->magic, "AC3M", 4) || !head->version || head->version > MAP_FILE_VERSION || head->size > size || head->cells > size / 2 ||
        head->made > MADE_MOST || !head->sets || head->sets > MAP_FILE_SETS) return false;
    u32 units;
    if (head->version == 1 ? head->size != sizeof *head + 2 * head->cells : !more_at(file, head, &units)) return false;
    head->name[sizeof head->name - 1] = 0;
    return crc32_of(file + 16, head->size - 16) == head->crc;
}

bool map_file_grid(const u8 *file, u32 size, u16 *grid)
{
    MapFile head;
    if (!map_file_ok(file, size, &head)) return false;
    const u16 *in = (const u16 *)(const void *)(file + sizeof head), *const end = in + head.cells;
    u32 at = 0;
    while (at < MAP_CELLS && in < end) {
        const u32 word = *in++, n = word & 0x8000u ? (word & 0x7FFFu) + 1 : word;
        if (!n || at + n > MAP_CELLS) return false;
        if (word & 0x8000u) {
            const u32 d = in < end ? *in++ : 0;
            if (!d || d > at) return false;
            for (u32 k = 0; k < n; ++k, ++at) grid[at] = grid[at - d];
        } else {
            if ((u32)(end - in) < n) return false;
            memcpy(grid + at, in, 2 * n);
            in += n; at += n;
        }
    }
    return at == MAP_CELLS && in == end;
}

bool map_file_more(const u8 *file, u32 size, MadeTile *made, OwnUnit *units)
{
    MapFile head;
    if (!map_file_ok(file, size, &head)) return false;
    for (u32 k = 0; k < OWN_UNITS; ++k) units[k].kind = 255;
    u32 many;
    const u32 at = more_at(file, &head, &many);
    if (!at) return true;                           /* (version 1 has none) */
    memcpy(made, file + at, sizeof *made * head.made);
    u32 air = 0, ground = OWN_AIR;
    for (u32 k = 0; k < many; ++k) {
        OwnUnit u;
        memcpy(&u, file + at + sizeof *made * head.made + 4 + sizeof u * k, sizeof u);
        if (u.kind > UNIT_HOVERS || u.side >= UNIT_SIDES || u.order >= UNIT_ORDERS) continue;
        if (u.kind == UNIT_FLIES ? air < OWN_AIR : ground < OWN_UNITS) units[u.kind == UNIT_FLIES ? air++ : ground++] = u;
    }
    return true;
}
