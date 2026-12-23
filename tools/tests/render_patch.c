/* Host regression test: the subdivided ground near the camera. Synthetic
   tiles; the hash is of what the PS1's own way drew of them (its packets were
   compared polygon by polygon while the game still had both).
   gcc -std=gnu11 -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing \
       -Igame -Igame/include tools/tests/render_patch.c game/platform/geom.c \
       game/core/mem.c -Wl,--gc-sections -lm -o /tmp/render_patch && /tmp/render_patch */
#include <assert.h>
#include "logic/ports/exe_c/terrain_polygons.c"
#undef K_DEPTHS
#include "logic/ports/exe_c/clipping.c"
#include "logic/ports/exe_c/animation.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
struct ac3_state g_ac3;
int g_terrain_tag;
s32 g_view_squeeze = 65536, g_haze_shift;
u16 g_proj_frac[256];
#define PACKETS 0x80020000u
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }

typedef struct { u32 slot, n, w[12]; u8 f[4], z_known; u16 z[4]; int frac; } Seen;
static Seen seen[4096];
static int count;

void display_native_poly(u32 ot, u32 slot, const u32 *words, u32 n, const u16 *frac, const u16 *vz, u32 band)
{
    assert(ot == 0x80004000u && !band && (n == 12 || n == 9));
    Seen *s = &seen[count++];
    memset(s, 0, sizeof *s);
    s->slot = slot; s->n = n;
    memcpy(s->w, words, 4 * n);
    s->frac = 1;
    for (u32 i = 0; i < n / 3; ++i) { if (!(frac[i] & 0x100)) s->frac = 0; s->f[i] = (u8)frac[i]; s->z[i] = vz[i]; }
    if (!s->frac) memset(s->f, 0, 4);
}
/* unused halves of terrain_polygons.c */
int vu_terrain_begin(u32 ot, u32 verts, u32 nverts, int gouraud, const s32 fc[3]) { abort(); }
int vu_terrain_quad(u32 polygon, u32 slot) { abort(); }
int vu_terrain_quad_g(const u32 *polygon, const u32 *verts, u32 slot, int gouraud) { abort(); }

int main(void)
{
    const u32 work = MEM_SCRATCH_BASE, polygon = 0x80010000u, verts = 0x80011000u;
    u32 r = 4711, total = 0, triangles = 0, unfound = 0, hash = 2166136261u;
    #define RND(n) ((r = r * 1664525u + 1013904223u), (u32)((r >> 8) % (n)))
    for (int trial = 0; trial < 4000; ++trial) {
        const s32 size = 200 + (s32)RND(1800), x = (s32)RND(2400) - 1200, y = 100 + (s32)RND(1500), z = 100 + (s32)RND(5000);
        memset(&geom, 0, sizeof geom);
        geom.rot[0] = geom.rot[4] = geom.rot[8] = 4096;
        geom_move((s32)RND(400) - 200, 0, 0);
        geom.h = 296; geom.zsf3 = 341; geom.zsf4 = 256;
        for (int k = 0; k < 4; ++k) {
            const s32 px = x + (k & 1 ? size : 0) + (s32)RND(60), py = y + (s32)RND(200), pz = z + (k & 2 ? size : 0) + (s32)RND(60);
            mem_w32(verts + 8 * (u32)k, ((u32)px & 0xFFFF) | (u32)py << 16); mem_w32(verts + 8 * (u32)k + 4, (u32)pz & 0xFFFF);
        }
        mem_w32(polygon + 8, 0x00u | 0x04u << 8 | 0x08u << 16 | 0x0Cu << 24);
        mem_w32(polygon + 12, 0x10u | 0x14u << 8 | 0x18u << 16 | 0x1Cu << 24);
        mem_w32(polygon + 20, 0x48140000u | RND(65536)); mem_w32(polygon + 24, 0x00270000u | RND(65536)); mem_w32(polygon + 28, r);
        mem_w32(polygon + 32, 0x3C000000u | RND(0x1000000) | (trial % 7 == 0 ? 0x02000000u : 0));
        for (u32 k = 0; k < 3; ++k) mem_w32(polygon + 36 + 4 * k, 0x3C000000u | RND(0x1000000));
        const u32 slot = 1 + RND(900);
        memset(scratch, 0, sizeof scratch);
        g_ac3.sp = 0x801f0000u;
        mem_w32(work, 0x80004000u); mem_w32(work + 4, PACKETS);
        mem_w32(work + K_SOURCE_VERTICES, verts); mem_w32(work + K_ORDER_DEPTH, slot);
        count = 0;
        terrain_polygon_patch(polygon, work);
        assert(mem_r32(work + 4) == PACKETS);
        for (int i = 0; i < count; ++i) {
            const Seen *q = &seen[i];
            assert(q->slot == slot);
            for (u32 k = 0; k < q->n; ++k) hash = (hash ^ q->w[k]) * 16777619u;
            for (u32 k = 0; k < q->n / 3; ++k) hash = (hash ^ (q->f[k] | (u32)q->z[k] << 8)) * 16777619u;
            hash = (hash ^ (q->n | (u32)q->frac << 8)) * 16777619u;
            ++total; triangles += q->n == 9; unfound += !q->frac;
        }
    }
    assert(total > 10000 && triangles > 4000);
    printf("Subdivided ground: %u polygons (%u triangles), %u without fractions, hash %08X\n", total, triangles, unfound, hash);
    assert(unfound == 0);
    assert(hash == 0x4125846Fu);
    return 0;
}
