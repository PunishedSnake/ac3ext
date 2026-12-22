/* Host regression test: the subdivided ground near the camera as typed
   polygons against its PS1 packets read back as records. Synthetic data only.
   gcc -std=gnu11 -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing \
       -Igame -Igame/include tools/tests/render_patch.c game/platform/gte.c \
       game/core/mem.c -Wl,--gc-sections -lm -o /tmp/render_patch && /tmp/render_patch */
#include <assert.h>
#include "logic/ports/exe_c/terrain_polygons.c"
#undef K_DEPTHS
#include "logic/ports/exe_c/clipping.c"
#include "logic/ports/exe_c/animation.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
struct ac3_state g_ac3;
int gte_terrain_tag;
s32 gte_x_squeeze = 65536, gte_fog_shift;
int g_native_polys = 1;
u16 g_proj_frac[256];
extern int gte_note_on, gte_subpixel_on;
int gte_poly_notes(uint32_t cmd_addr, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z);
#define PACKETS 0x80020000u
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }

typedef struct { u32 slot, n, w[12]; u8 f[4], z_known; u16 z[4]; int frac; } Seen;
static Seen seen[2][4096];
static int count[2], way;

/* a packet, with its notes as the renderer finds them */
void ot_link(u32 ot, u32 packet)
{
    assert(way == 0 && ot >= 0x80004000u && !((ot - 0x80004000u) & 3));
    const u32 words = mem_r32(packet) >> 24;
    Seen *s = &seen[0][count[0]++];
    memset(s, 0, sizeof *s);
    s->slot = (ot - 0x80004000u) / 4; s->n = words;
    s->w[0] = packet;   /* (its words are written after some links: read at the end) */
}
static void read_packets(void)
{
    for (int i = 0; i < count[0]; ++i) {
        Seen *s = &seen[0][i];
        const u32 packet = s->w[0];
        for (u32 k = 0; k < s->n; ++k) s->w[k] = mem_r32(packet + 4 + 4 * k);
        GsRec r;
        assert(gs_rec_from_words(&r, s->w) && r.kind == GR_POLY && r.poly.n == (s->n == 12 ? 4 : 3));
        int fx[4], fy[4], z[4], zmax;
        const int notes = gte_poly_notes((packet + 4) & 0xFFFFFFu, r.poly.xy, r.poly.n, fx, fy, &zmax, z);
        assert(notes & 0x400);                 /* (the packet's own depths) */
        s->frac = (notes & 0x100) != 0;
        for (int k = 0; k < r.poly.n; ++k) { s->f[k] = s->frac ? (u8)(fx[k] | fy[k] << 4) : 0; s->z[k] = (u16)z[k]; }
    }
}
void display_native_poly(u32 ot, u32 slot, const u32 *words, u32 n, const u16 *frac, s32 depth, u32 fade, const u16 *vz, u32 band)
{
    assert(way == 1 && ot == 0x80004000u && !fade && !band && (n == 12 || n == 9));
    Seen *s = &seen[1][count[1]++];
    memset(s, 0, sizeof *s);
    s->slot = slot; s->n = n;
    memcpy(s->w, words, 4 * n);
    s->frac = 1;
    s32 most = 0;
    for (u32 i = 0; i < n / 3; ++i) { if (!(frac[i] & 0x100)) s->frac = 0; s->f[i] = (u8)frac[i]; s->z[i] = vz[i]; if (vz[i] > most) most = vz[i]; }
    if (!s->frac) memset(s->f, 0, 4);
    assert(depth == most);
}
/* unused halves of terrain_polygons.c */
int vu_terrain_begin(u32 ot, u32 verts, u32 nverts, int gouraud, const s32 fc[3]) { abort(); }
int vu_terrain_quad(u32 polygon, u32 slot) { abort(); }
int vu_terrain_quad_g(const u32 *polygon, const u32 *verts, u32 slot, int gouraud) { abort(); }

int main(void)
{
    const u32 work = MEM_SCRATCH_BASE, polygon = 0x80010000u, verts = 0x80011000u;
    u32 r = 4711, total = 0, triangles = 0, unfound = 0;
    gte_fast_on = gte_note_on = gte_subpixel_on = 1;
    #define RND(n) ((r = r * 1664525u + 1013904223u), (u32)((r >> 8) % (n)))
    for (int trial = 0; trial < 4000; ++trial) {
        const s32 size = 200 + (s32)RND(1800), x = (s32)RND(2400) - 1200, y = 100 + (s32)RND(1500), z = 100 + (s32)RND(5000);
        u32 start[64] = {0};
        start[32] = start[34] = start[36] = 4096; start[33] = start[35] = 0;
        start[32 + 5] = (u32)((s32)RND(400) - 200); start[32 + 6] = 0; start[32 + 7] = 0;
        start[32 + 26] = 296; start[32 + 29] = 341; start[32 + 30] = 256;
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
        u32 after[2][64], stack[2];
        for (way = 0; way < 2; ++way) {
            g_native_patches = way;
            memcpy(g_gte_file, start, sizeof start);
            memset(scratch, 0, sizeof scratch);
            g_ac3.sp = 0x801f0000u;
            mem_w32(work, 0x80004000u); mem_w32(work + 4, PACKETS);
            mem_w32(work + K_SOURCE_VERTICES, verts); mem_w32(work + K_ORDER_DEPTH, slot);
            count[way] = 0;
            terrain_polygon_patch(polygon, work);
            memcpy(after[way], g_gte_file, sizeof after[way]);
            stack[way] = mem_r32(work + 4);
            if (!way) read_packets();
        }
        assert(stack[1] == PACKETS);   /* (no packets) */
        assert(count[0] == count[1]);
        for (int i = 0; i < count[0]; ++i) {
            GsRec a, b;
            Seen *p = &seen[0][i], *q = &seen[1][i];
            assert(p->slot == slot && q->slot == slot && p->n == q->n && p->frac == q->frac);
            gs_rec_from_words(&a, p->w); gs_rec_from_words(&b, q->w);
            assert(gs_rec_same(&a, &b));
            assert(!memcmp(p->f, q->f, 4) && !memcmp(p->z, q->z, p->n == 12 ? 8 : 6));
            ++total; triangles += p->n == 9; unfound += !p->frac;
        }
        assert(!memcmp(after[0], after[1], sizeof after[0]));   /* (the GTE as the game goes on with it) */
    }
    assert(total > 10000 && triangles > 4000);
    printf("Subdivided ground: %u polygons (%u triangles) the same as packets and typed, %u without fractions in both\n", total, triangles, unfound);
    return 0;
}
