/* Exercise the aircraft callback with two engines and one live haze particle.
 * The hull walks from entry 38 to 0, polygons before records at each entry. */
#include <assert.h>
#include "logic/ports/exe_e/engine_flames.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
struct ac3_state g_ac3;
s32 g_view_squeeze = 65536, g_haze_shift;
int g_smooth_half;
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
s32 lib_rand(void) { abort(); }
u32 picture_buffer(void) { return 0; }

static GsRec rec[32];
static u32 used, flames, copies;
GsRec *gr_add(void) { assert(used < 32); return rec + used++; }
u32 gr_pos(void) { return used; }
void gr_drop(u32 n) { used = n; }
#define TABLE 0x80010000u
int display_link_records(u32 node, u32 start)
{
    for (u32 i = start; i < used; ++i) {
        if (rec[i].kind == GR_POLY) {
            const GsPoly *q = &rec[i].poly;
            assert(node == TABLE);
            assert(q->op == 0x3A && (q->notes & NOTE_DEPTHS));
            assert(q->zs == 2 && q->z[1] == 320 && q->z[2] == 400);
            ++flames;
        } else if (rec[i].kind == GR_COPY) {
            assert(node > TABLE && node < TABLE + 39 * 4);
            ++copies;
        }
    }
    return 1;
}

int main(void)
{
    const u32 ctx = MEM_SCRATCH_BASE, def = 0x80020000u, state = 0x80030000u;
    g_ac3.sp = 0x801fff00u;
    geom.rot[0] = geom.rot[4] = geom.rot[8] = 4096;
    geom.h = 296; geom.zsf3 = 341;
    mem_w32(G_EXIT, 0x80060000u);
    mem_w32(0x80060000u + 12, def);
    mem_w32(def + 12, 2);
    mem_w32(G_SCENE, 0x80040000u);
    mem_w32(0x80040000u, 0x20000000u);
    mem_w32(0x80040000u + 40, 1);
    mem_w32(0x800BCF90u, 0x80050000u);
    mem_w32(ctx + K_SUBJECT_OT, TABLE + 19 * 4);
    mem_w32(ctx + K_DEPTH_SHIFT, 2);
    mem_w32(ctx + K_FLAME_STATE, state);
    mem_w16(state + 6, 4096);
    mem_w32(state + 12, 1);
    for (u32 e = 0; e < 2; ++e) {
        for (u32 i = 0; i < 4; ++i)
            mem_w16(def + 24 + 32 * e + 8 * i + 4, 400);
        mem_w16(def + 88 + 16 * e + 4, 400);
        mem_w16(def + 88 + 16 * e + 12, 320);
    }
    draw_engine_flames(ctx);
    assert(flames == 4 && copies == 1);
    return 0;
}
