/* Random maps on the PC, from the player's own TILES.BIN (docs/MAP_FORMAT.md):
 * how many squares are empty, how many corners do not meet, and a picture.
 *
 *   gcc -std=gnu11 -O2 -w -ffunction-sections -fdata-sections -Igame/include -Igame -Iruntime/include -o land_bench \
 *       tools/tests/land_bench.c game/platform/geom.c game/platform/points.c game/core/mem.c -Wl,--gc-sections -lm
 *   ./land_bench TILES.BIN OUT set[,set] seed form land height city buildings flown [x z squares]
 *
 * set: a tile set's number in the file, the second one's sea; form: LandForm (logic/land.h);
 * the others 0 to 10; flown 1: from the game's own map, cut up; x z squares: only a piece of it, from nearer. The pictures show the
 * game's tiles: they stay on the player's computer. */
#include "logic/port.h"
#include "logic/land.h"
#include "tile_pages.h"
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <time.h>
static const char *s_tiles;
FILE *storage_open_mode(const char *n, const char *m) { (void)n; return fopen(s_tiles, m); }
void rt_log(const char *f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); }
void guest_map_extra(u8 *at, u32 size) { (void)at; (void)size; }
u32 g_map_generation; TilePages g_tile_pages; u32 g_tile_mask;
void display_retire_geometry(void) {}
s32 rsin(s32 a) { return (s32)(sinf((float)a * 6.2831853f / 4096) * 4096); }
#include "../../game/logic/tile_sets.c"
#include "../../game/logic/land.c"
enum { T = 24 };
static void ppm(const char *p, int w, int h, const u8 *d) { FILE *f = fopen(p, "wb"); fprintf(f, "P6 %d %d 255\n", w, h); fwrite(d, 3, (size_t)w * h, f); fclose(f); }
static void tile_picture(u32 n, u8 *out)
{
    static Draft d; float zb[T * T]; for (int i = 0; i < T * T; i++) zb[i] = -1e9f;
    memset(out, 0, 3 * T * T);
    if (!n || !read_model(n, &d)) return;
    for (u32 k = 0; k < d.quads; k++) {
        const DraftQuad *q = &d.q[k]; const u8 *page = g_tile_pages.page[q->page & 127]; const u16 *pal = tile_palette(q->clut, 0);
        for (int s = 0; s < ((q->surface & 0x100) ? 1 : 2); s++) {
            static const int tri[2][3] = { { 0, 1, 2 }, { 1, 3, 2 } }; float X[3], Z[3], Y[3], U[3], V[3];
            for (int m = 0; m < 3; m++) { int c = tri[s][m]; const s16 *v = d.v[q->corner[c]]; X[m] = (v[0] + 1024) * T / 2048.f; Z[m] = (1024 - v[2]) * T / 2048.f; Y[m] = -v[1]; U[m] = q->uv[c] & 255; V[m] = q->uv[c] >> 8; }
            float D = (X[1] - X[0]) * (Z[2] - Z[0]) - (X[2] - X[0]) * (Z[1] - Z[0]); if (fabsf(D) < 1e-3f) continue;
            for (int y = 0; y < T; y++) for (int x = 0; x < T; x++) {
                float px = x + .5f, pz = y + .5f, w1 = ((px - X[0]) * (Z[2] - Z[0]) - (X[2] - X[0]) * (pz - Z[0])) / D, w2 = ((X[1] - X[0]) * (pz - Z[0]) - (px - X[0]) * (Z[1] - Z[0])) / D, w0 = 1 - w1 - w2;
                if (w0 < -1e-3f || w1 < -1e-3f || w2 < -1e-3f) continue; float h = w0 * Y[0] + w1 * Y[1] + w2 * Y[2]; if (h < zb[y * T + x]) continue;
                int u = (int)(w0 * U[0] + w1 * U[1] + w2 * U[2]) & 255, v = (int)(w0 * V[0] + w1 * V[1] + w2 * V[2]) & 255; u16 c = pal[page[v * 128 + u / 2] >> 4 * (u & 1) & 15]; if (!c) continue; zb[y * T + x] = h;
                static const int tr2[2][3] = { { 0, 1, 2 }, { 1, 3, 2 } };
                for (int j = 0; j < 3; j++) { float l = w0 * (q->colour[tr2[s][0]] >> 8 * j & 255) + w1 * (q->colour[tr2[s][1]] >> 8 * j & 255) + w2 * (q->colour[tr2[s][2]] >> 8 * j & 255); if (q->code & 1) l = 128; int val = (int)((c >> 5 * j & 31) * 8 * l / 128 * 1.7f); out[3 * (y * T + x) + j] = val > 255 ? 255 : val; }
            }
        }
    }
}
static void map_picture(const char *path, const u16 *grid, int x0, int z0, int n, int P)
{
    static u8 *pic[2048]; for (int i = 0; i < 2048; i++) { free(pic[i]); pic[i] = 0; }
    u8 *m = calloc(3, n * P * n * P);
    for (int z = 0; z < n; z++) for (int x = 0; x < n; x++) {
        u32 t = grid[256 * (z0 + z) + x0 + x] & 2047; if (!pic[t]) { pic[t] = malloc(3 * T * T); tile_picture(t, pic[t]); }
        for (int y = 0; y < P; y++) for (int i = 0; i < P; i++) { int R[3] = { 0 }, c = T / P; for (int yy = 0; yy < c; yy++) for (int xx = 0; xx < c; xx++) for (int j = 0; j < 3; j++) R[j] += pic[t][3 * ((y * c + yy) * T + i * c + xx) + j];
            for (int j = 0; j < 3; j++) m[3 * (((n - 1 - z) * P + y) * n * P + x * P + i) + j] = R[j] / (c * c); }
    }
    ppm(path, n * P, n * P, m); free(m);
}
static void hole_check(const u16 *grid)
{
    int holes = 0, wrong = 0;
    for (int z = 0; z < 255; z++) for (int x = 0; x < 255; x++) {
        const u32 t = grid[256 * z + x]; if (!t) { holes++; continue; }
        static Draft a, b; const int o[2] = { 1, 256 };
        for (int k = 0; k < 2; k++) { const u32 u = grid[256 * z + x + o[k]]; if (!u) continue; if (((x * 7 + z * 13) & 7)) continue; if (!read_model(t, &a) || !read_model(u, &b)) continue;
            /* the corners they share: heights */
            for (int e = -1; e <= 1; e += 2) { int ha = 99999, hb = 99999; for (u32 i = 0; i < a.vertices; i++) if (k ? (a.v[i][2] == 1024 && a.v[i][0] == 1024 * e) : (a.v[i][0] == 1024 && a.v[i][2] == 1024 * e)) ha = ha == 99999 || a.v[i][1] > ha ? a.v[i][1] : ha;
                for (u32 i = 0; i < b.vertices; i++) if (k ? (b.v[i][2] == -1024 && b.v[i][0] == 1024 * e) : (b.v[i][0] == -1024 && b.v[i][2] == 1024 * e)) hb = hb == 99999 || b.v[i][1] > hb ? b.v[i][1] : hb;
                if (ha != 99999 && hb != 99999 && abs(ha - hb) > 20) wrong++; } }
    }
    printf("holes %d, corners that do not meet (of an eighth) %d; made %d, normals %d, %d KB\n", holes, wrong, g_map.nmade, g_map.nnormals, g_map.used >> 10);
}
int main(int c, char **v)
{
    if (c < 11) { fprintf(stderr, "land_bench TILES.BIN OUT set[,set] seed form land height city buildings flown [x z squares]\n"); return 2; }
    s_tiles = v[1]; ++v;
    char *s = strtok(v[2], ",");
    const int first = atoi(s);
    int sea = -1;
    if (!tile_library() || first >= (int)tile_library()) { fprintf(stderr, "no such set\n"); return 2; }
    map_begin(tile_set_record(first)->sea[0] ? MAP_LEVEL_OF_SET : 0);
    if (map_add_set(first)) return 1;
    if ((s = strtok(NULL, ",")) && !map_add_set(atoi(s))) sea = 1;
    land_learn();
    const LandPlan p = { (u32)atoi(v[3]), 0, (s16)sea, atoi(v[4]), atoi(v[5]), atoi(v[6]), atoi(v[7]), atoi(v[8]), atoi(v[9]) };
    const clock_t t0 = clock();
    const bool ok = land_random(&p, map_grid());
    printf("%s, %.2f s\n", ok ? "made" : "NOT made", (double)(clock() - t0) / CLOCKS_PER_SEC);
    hole_check(map_grid());
    char path[300];
    snprintf(path, sizeof path, "%s.ppm", v[1]);
    if (c > 13) map_picture(path, map_grid(), atoi(v[10]), atoi(v[11]), atoi(v[12]), 12);     /* (a piece of it from nearer) */
    else map_picture(path, map_grid(), 0, 0, 256, 4);
    return !ok;
}
