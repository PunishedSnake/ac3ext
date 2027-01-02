/* Hold record widths fixed while testing the limits of the packed map reader. */
#include <assert.h>
#include "../../game/logic/tile_sets.c"
int main(void)
{
    s_head.size = 1u << 20;
    s_head.pages = s_head.levels = 16;
    TileSetRecord r = {.tiles=511,.pages=16,.tiles_size=512*sizeof(TileRecord)};
    assert(valid_set(&r));
    r.tiles = 512; assert(!valid_set(&r));
    r.tiles = 511; r.pages = 17; assert(!valid_set(&r));
    r.pages = 16; r.levels[15] = 16; assert(!valid_set(&r));
    r.levels[15] = 0; r.tiles_at = ~0u; assert(!valid_set(&r));

    u8 blob[sizeof(TileRecord) + 4*VERTEX_BYTES + QUAD_BYTES] = {0};
    r = (TileSetRecord){.tiles=1,.pages=1,.tiles_size=sizeof blob};
    TileRecord tile = {.at=sizeof tile,.vertices=4,.quads=1};
    u8 *q = blob + sizeof blob - QUAD_BYTES;
    q[3] = 3; assert(valid_tile(&r,&tile,blob));
    q[3] = 4; assert(!valid_tile(&r,&tile,blob));
    q[3] = 3; q[12] = 1; assert(!valid_tile(&r,&tile,blob));
    q[12] = 0; r.tiles_size--; assert(!valid_tile(&r,&tile,blob));
}
