/*
 * ports/exe_a/terrain_rows.h - which parts of the map's rows hold anything
 * (part of far_terrain.c)
 *
 * The far tiles are picked once for each picture. The two pictures of a tick
 * see all but the same tiles (99.8 % over a city), so what does not hang on the
 * camera is worked out once for both: this, and the varied tiles' quads. One
 * walk for both pictures' tiles was weighed too: after that it would have
 * saved some 0.06 ms of a tick's 28.
 */
#ifndef AC3_TERRAIN_ROWS_H
#define AC3_TERRAIN_ROWS_H
/* The wrap rule repeats eight columns at either border. One
 * bit covers an aligned group, independently of camera, pass and LOD.
 * Never infer an empty group from the other view's visibility. */
static struct {
    uint32_t rows[256], valid[8], map, revision, grid, epoch;
    const uint16_t *base;
} s_clusters;
static inline void cluster_begin(const uint16_t *base, uint32_t map, uint32_t revision, uint32_t grid, uint32_t epoch)
{
    if (epoch!=s_clusters.epoch || base!=s_clusters.base || map!=s_clusters.map ||
        revision!=s_clusters.revision || grid!=s_clusters.grid) {
        memset(s_clusters.valid,0,sizeof s_clusters.valid);
        s_clusters.epoch=epoch;
        s_clusters.base=base;
        s_clusters.map=map;
        s_clusters.revision=revision;
        s_clusters.grid=grid;
    }
}
static inline uint32_t cluster_row(unsigned z)
{
    const uint32_t bit=1u<<(z&31);
    if (!(s_clusters.valid[z>>5]&bit)) {
        const uint16_t *row=s_clusters.base+256*z;
        uint32_t mask=0;
        for (unsigned x=0; x<256; x+=8) {
            for (unsigned j=0; j<8; ++j)
                if (row[x+j]) { mask|=1u<<(x>>3); break; }
        }
        s_clusters.rows[z]=mask;
        s_clusters.valid[z>>5]|=bit;
    }
    return s_clusters.rows[z];
}

#endif
