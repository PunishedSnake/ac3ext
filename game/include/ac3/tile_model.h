/* A map's tile model by its number: its guest address, or 0. The table has
 * more entries than the map has models; what stands in the others (parts of
 * the last map, other data) must not be followed. */
#ifndef AC3_TILE_MODEL_H
#define AC3_TILE_MODEL_H

#include "core/mem.h"

AC3_INLINE bool tile_model_part(u32 addr, u32 size) { return !(addr & 3u) && mem_in_kseg0_ram(addr, size); }

/* its vertices (+4), flat quads (+12) and gouraud quads (+16) */
AC3_INLINE bool tile_model_ok(u32 addr)
{
    return tile_model_part(addr, 20) && tile_model_part(mem_r32(addr + 4), 4) &&
           tile_model_part(mem_r32(addr + 12), 4) && tile_model_part(mem_r32(addr + 16), 4);
}

AC3_INLINE u32 tile_model(u32 models, u32 index)
{
    if (!tile_model_part(models + 4 * index, 4)) return 0;
    const u32 addr = mem_r32(models + 4 * index);
    return tile_model_ok(addr) ? addr : 0;
}

#endif
