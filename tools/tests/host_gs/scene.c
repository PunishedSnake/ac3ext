/*
 * host_gs/scene.c - the terrain side of the host renderer run: a map's tiles
 * from a guest RAM dump, picked and handed over by far_terrain.c itself.
 */
#include "game/logic/ports/exe_a/far_terrain.c"
#include <stdio.h>

u8 *g_mem_ram, *g_mem_scratch;
static u8 s_ram[2 << 20], s_scratch[1024];
u32 mem_read_other(u32 a, u32 n) { return 0; }
void mem_write_other(u32 a, u32 v, u32 n) {}
u32 g_gte_file[64];
s32 g_setting[SETTING_COUNT];
int g_terrain_fade, g_terrain_near_cut = 30000, g_tv_tile, gte_fog_shift, gte_x_squeeze = 65536;
u32 read_geom_screen(void) { return 256; }
int display_far_vu_ok(void) { return 1; }
void fog_band_range(s32 *near, s32 *far) { *near = 24000; *far = 90000; }

static u8 s_used[512];
static u16 s_grid[65536];
const u16 *far_grid_index(void) { return s_grid; }
const u8 *far_grid_models(void) { return s_used; }

/* renderer.c, vif.c, texmodel.c */
extern uint16_t g_dump[512][1024];
extern int g_band_slot[20], g_nband, g_mip_shared;
void host_init(void);
void host_frame(int measure);
void host_far(const FarVuFrame *f, const FarVuTile *t, int n, int measure);
void host_stats(const char *what);
void vif_watch(void);
void vif_start(void);
void vif_report(const char *file);
void tex_random(int rounds);

static const FarVuFrame *s_far_f;
static const FarVuTile *s_far_t;
static u32 s_far_n;
void display_far_vu(u32 base, u32 entry, const FarVuFrame *f, const FarVuTile *t, u32 n) { s_far_f = f; s_far_t = t; s_far_n = n; }

static void load(const char *name, void *to, size_t size)
{
    FILE *f = fopen(name, "rb");
    if (!f || fread(to, 1, size, f) != size) { printf("%s: not a dump of %zu bytes\n", name, size); exit(2); }
    fclose(f);
}

/* scene RAM VRAM FRAMES, the rest by environment (run.py) */
int main(int argc, char **argv)
{
    if (argc != 4) return 2;
    load(argv[1], s_ram, sizeof s_ram);
    load(argv[2], g_dump, 1024 * 512 * 2);
    g_mem_ram = s_ram; g_mem_scratch = s_scratch;
    const u32 world = mem_r32(G_WORLD), grid = mem_r32(world + 584), models = mem_r32(world + 588), view = mem_r32(world + 40);
    g_setting[SET_NATIVE_BATCH] = 31; g_setting[SET_TERRAIN_DRAW] = 1; g_setting[SET_VIEW_DISTANCE] = 1; g_setting[SET_FAR_DETAIL] = 1;
    g_far_tiles = 1;
    if (getenv("TABLES")) g_material_tables = atoi(getenv("TABLES"));
    if (getenv("SHARED")) g_mip_shared = atoi(getenv("SHARED"));
    const char *records = getenv("VIF"), *camera = getenv("CAM"), *textures = getenv("TEX");
    if (records) vif_watch();
    host_init();
    for (u32 i = 0; i < 65536; ++i) { s_grid[i] = mem_r16(grid + 2 * i) & 511; s_used[s_grid[i]] = 1; }
    prepare_levels(s_grid, models);
    if (textures) { tex_random(atoi(textures)); return 0; }
    float px = (float)(mem_r32s(view + 4) >> 12), py = (float)(mem_r32s(view + 8) >> 12), pz = (float)(mem_r32s(view + 12) >> 12), yaw0 = 0;
    if (camera && sscanf(camera, "%f,%f,%f,%f", &px, &py, &pz, &yaw0) != 4) return 2;
    const int frames = atoi(argv[3]);
    for (int fr = 0; fr < frames; ++fr) {
        const float yaw = yaw0 + 0.004f * (float)fr, s = sinf(yaw), c = cosf(yaw);
        const float turn[3][3] = { { c, 0, -s }, { 0, 1, 0 }, { s, 0, c } };
        for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) mem_w16(world + 76 + 2 * (3 * i + j), (u32)(s32)(turn[i][j] * 4096));
        mem_w32(world + 12, (u32)fr);
        if (!near_vu_begin()) { puts("no tiles for VU1"); return 1; }
        const float x0 = px + 30.f * (float)fr * sinf(yaw0), z0 = pz + 30.f * (float)fr * cosf(yaw0);
        for (int gz = 0; gz < 256; ++gz)
            for (int gx = 0; gx < 256; ++gx) {
                const u32 id = s_grid[gz * 256 + gx];
                if (!id) continue;
                const float dx = (float)(gx - 128) * 2048.f + 1024 - x0, dz = (float)(gz - 128) * 2048.f + 1024 - z0;
                const float ox = dx * c - dz * s, oz = dx * s + dz * c;
                if (oz < 1800 || oz > (float)g_terrain_near_cut || fabsf(ox) > oz * .72f + 1500) continue;
                near_vu_tile(id, mem_r32(models + 4 * id), (s32)ox, (s32)-py, (s32)oz, 0);
            }
        near_vu_end(1);
        if (!fr) printf("camera %.0f %.0f %.0f: near records %u bands %u tables %u\n", px, py, pz, s_nn, s_nbands, g_tables);
        if (records) vif_start();
        {
            const u32 pos = 0x80000100u;
            mem_w32(pos, (u32)(s32)x0 << 12); mem_w32(pos + 4, (u32)(s32)py << 12); mem_w32(pos + 8, (u32)(s32)z0 << 12);
            g_gte_file[32 + 24] = 160 << 16; g_gte_file[32 + 25] = 120 << 16;
            mem_w32(view + 32, 320 | 240 << 16);
            s_far_n = 0;
            far_terrain(pos, 1, g_terrain_near_cut);
            host_far(s_far_f, s_far_t, (int)s_far_n, fr >= frames - 10);
        }
        g_nband = (int)s_nbands;
        for (u32 i = 0; i < s_nbands; ++i) g_band_slot[i] = s_band_slot[i];
        host_frame(fr >= frames - 10);
        if (records && fr == frames - 1) vif_report(records);
        if (fr == frames - 11) host_stats("before");
    }
    host_stats("last 10 frames");
    return 0;
}
