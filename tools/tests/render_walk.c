/* Host check for VU-only world lists. The GS stubs record submission order.
   gcc -std=gnu11 -O2 -ffunction-sections -fdata-sections -Igame/include \
       -Iruntime/include tools/tests/render_walk.c -Wl,--gc-sections \
       -o /tmp/render_walk && /tmp/render_walk */
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#define AC3_GS 1
#include "ac3/far_vu.h"
#include "ac3/far_mesh.h"
#include "gs_backend.h"
static RasterState s_rs;
uint8_t g_ram[0x200000];
static int s_cmd_len, s_cmd_need, s_in_hud;
static uint32_t s_cmd[16];
static void exec_gp0(void) { abort(); }
void rt_fatal(const char *fmt, ...) { abort(); }
void rt_log(const char *fmt, ...) { abort(); }
#include "../../runtime/src/gpu/gpu_hooks.c"

static int z, sent, ids[2048];
void gsb_set_world_z(int on) { z = on; }
int gsb_world_z(void) { return z; }
void gsb_set_entry(int slot) {}
void gsb_set_fade(int alpha) {}
void gsb_post_sun(int x, int y, int on) {}
void gsb_post_world(void) {}
void gsb_vu_far_near(int near) {}
void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n)
{
    assert(z && f);
    for (int i = 0; i < n; ++i) ids[sent++] = tiles[i].nv;
}
int gsb_vu_terrain_ok(void) { return 1; }
void gsb_vu_terrain(RasterState *r, const VutQuad *const *q, int n, const VutMaterials *m) { abort(); }
void gsb_far_mesh(RasterState *r, const FarMeshVert *v, uint32_t n, const uint16_t *s, uint32_t ns, const FarMeshFrame *f) { abort(); }
void gsb_far_land(RasterState *r, const FarLandStrip *s, uint32_t n, const FarMeshFrame *f) { abort(); }
void gsb_native_polys(RasterState *r, const NativePoly *p, uint16_t h, uint8_t *d) { abort(); }
void gsb_native_world(RasterState *r, const NativePoly *p, int n, uint8_t *d) { abort(); }

int main(void)
{
    const uint32_t a = 0x10000, b = 0x20000, top = 4093 * 4;
    FarVuFrame f = {0};
    FarVuTile t[5] = {0};
    uint16_t slots[5] = { 100, 103, 103, 4093, 0 };
    for (int i = 0; i < 5; ++i) t[i].nv = i;
    display_near_vu(a + top, &f, t, slots, 5);
    display_near_vu(b + top, &f, t, slots, 1);
    display_far_list(a + top, NULL, 0);
    display_far_vu(a, a + top, &f, t + 4, 1);
    display_far_list(b + 400, NULL, 0);
    display_far_vu(b, b + 400, &f, t + 2, 1);
    assert(s_np[0].ot == a && s_np[1].ot == b);
    assert(pool_busy(&s_np[0]) && pool_busy(&s_np[1]));
    s_hud_lists = 3;
    s_hud_ot[0] = 0x30000;
    hooks_range();
    hud_node(a + top);
    assert(sent == 2 && ids[0] == 4 && ids[1] == 3);
    hud_node(a + 4 * 103);
    assert(sent == 4 && ids[2] == 1 && ids[3] == 2);
    hud_node(a + 4 * 100);
    assert(sent == 5 && ids[4] == 0);
    hud_node(s_hud_ot[0]);
    assert(!z && sent == 6 && ids[5] == 4 && near_of(b));
    s_in_hud = 0;
    hud_node(b + top);
    hud_node(b + 400);
    assert(sent == 8 && ids[6] == 2 && ids[7] == 0);
    hud_node(s_hud_ot[0]);
    assert(!z && sent == 8);
    s_np[0].lists = 0;
    assert(!pool_busy(&s_np[0]));
    for (unsigned i = 0; i < 32; ++i)
        assert(key_link(&s_np[0], 4 + i * KEY_N * 4));
    return 0;
}
