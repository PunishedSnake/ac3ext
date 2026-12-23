/* Host check for what waits beside the world's table (gpu/gpu_hooks.c): VU1's
   tiles, the far land, native polygons. The GS stubs record submission order.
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
#include "ac3/gs_rec.h"
static RasterState s_rs;
uint8_t g_ram[0x200000];
static uint32_t s_frame;
void rt_fatal(const char *fmt, ...) { abort(); }
void rt_log(const char *fmt, ...) { (void)fmt; }
static int fail_alloc;
static void *test_resize(void *p, size_t n)
{
    if (fail_alloc) return NULL;
    return realloc(p, n);
}
#define WALK_TRACE(...) ((void)0)
#define ZONE(z) ((void)0)
static void draw_records(uint32_t start, uint32_t count) { abort(); }
static void submit_shape(const GsRec *r) { abort(); }
void gte_subpixel_frame(void) {}
void gsb_z_frame(void) {}
static uint32_t s_texpage, s_tex_window, s_draw_area_tl, s_draw_area_br, s_draw_offset, s_mask_bits;   /* (no picture between here: render_list.c) */
static void apply_draw_state(GsDrawState state) { (void)state; abort(); }
int gsb_mid_on(void) { return 0; }
void gsb_mid_world_done(void) {}
int gsb_mid_end(int between) { (void)between; return 0; }
void gsb_mid_view(const float r[9], const float eye[3], float h, float cx, float cy, float squeeze, float ground, int cut) { (void)r; (void)eye; (void)h; (void)cx; (void)cy; (void)squeeze; (void)ground; (void)cut; }
#include "../../runtime/src/gpu/draw_tables.c"
#define realloc test_resize
#include "../../runtime/src/gpu/gpu_hooks.c"
#undef realloc
#include "../../runtime/src/gpu/draw_list.c"
/* the drawing of the table comes to the entry at addr (draw_world) */
static void entry(uint32_t addr)
{
    int world = 0;
    for (int k = 0; k < 2; k++) {
        const uint32_t off = addr - s_np[k].ot;
        if (off < 4 * 4096 && pool_busy(&s_np[k])) world |= world_hooks(&s_np[k], (int)(off >> 2), addr, 0);
    }
    if (s_hud_lists && (addr == s_hud_ot[0] || addr == s_hud_ot[1])) leave_world(addr);
    if (!world) far_node(addr);
}

static int z, sent, ids[2048], fading;
static uint32_t acquired;
void gsb_acquire_picture(uint32_t bit) { acquired = bit; }
int gsb_vu_far_ready(void) { return z && !fading; }
void gsb_set_world_z(int on) { z = on; }
int gsb_world_z(void) { return z; }
void gsb_set_entry(int slot) {}
void gsb_set_fade(int alpha) {}
void gsb_post_sun(int x, int y, int on) {}
void gsb_post_world(void) {}
static int nearness, kinds[2048];
int g_vu_table_order = 1;
/* the fog's palettes (gs_fogpal.c): which set stands where the tiles look */
static int threshold = -1, set_now = -1, sets[2048], refuse = -1;
int gsb_copy_threshold(void) { return threshold; }
void gsb_fog_keep(void) { assert(set_now == -1); set_now = -2; }
int gsb_fog_use(int set, const uint32_t *lights, int n)
{
    if (set == refuse) return 0;
    assert(n == set && (!n || lights[n - 1] == (uint32_t)(n - 1) << 16));
    set_now = set;
    return 1;
}
void gsb_fog_back(void) { assert(set_now != -1); set_now = -1; }
void gsb_vu_far_near(int near) { nearness = near; }
void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n)
{
    assert(z && f);
    for (int i = 0; i < n; ++i) { sets[sent] = set_now; kinds[sent] = nearness; ids[sent++] = tiles[i].nv; }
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
    entry(a + top);
    assert(sent == 2 && ids[0] == 4 && ids[1] == 3);
    fading = 1;
    entry(a + 4 * 104);
    entry(a + 4 * 103);
    assert(sent == 2 && near_of(a)->next == 1);
    fading = 0;
    entry(a + 4 * 103);
    assert(sent == 4 && ids[2] == 1 && ids[3] == 2);
    entry(a + 4 * 100);
    assert(sent == 5 && ids[4] == 0);
    entry(s_hud_ot[0]);
    assert(!z && sent == 6 && ids[5] == 4 && near_of(b));
    s_in_hud = 0;
    entry(b + top);
    entry(b + 400);
    assert(sent == 8 && ids[6] == 2 && ids[7] == 0);
    entry(s_hud_ot[0]);
    assert(!z && sent == 8);
    s_np[0].lists = 0;
    assert(!pool_busy(&s_np[0]));
    NativePool *pl = &s_np[0];
    uint32_t words[12] = {0};
    uint16_t frac[4] = {0};
    for (int i = 0; i < NP_INITIAL; ++i)
        native_add(pl, 5, words, 12, frac, i, 0, NULL, 0, &pl->head[5]);
    pl->done[42] = 1;
    fail_alloc = 1;
    native_add(pl, 5, words, 12, frac, 0, 0, NULL, 0, &pl->head[5]);
    assert(pl->blocked && pl->head[5] == NP_INITIAL && pl->count == NP_INITIAL);
    assert(pl->done[42] && pl->p[42].depth == 42);
    fail_alloc = 0;
    pl->blocked = 0;
    native_add(pl, 5, words, 12, frac, 7, 0, NULL, 0, &pl->head[5]);
    assert(pl->count == NP_INITIAL + 1 && pl->done[42] && !pl->done[NP_INITIAL]);
    assert(pl->p[NP_INITIAL].next == NP_INITIAL && pl->p[42].depth == 42);
    /* Dense reset and fixed-size copies, including the last slot. */
    pl->drawn = 1;
    pl = pool_for(a);
    for (unsigned j=0;j<12;++j) words[j]=0x12340000u+j;
    for (unsigned slot=0;slot<4096;slot+=32) {
        const unsigned n=slot&32 ? 12 : 9;
        native_add(pl,slot,words,n,frac,0,0,NULL,0,&pl->head[slot]);
        assert(pl->head[slot] && !memcmp(pl->p[pl->head[slot]-1].w,words,4*n));
    }
    for (unsigned w=0;w<4;++w) assert(pl->touched[w]==0xffffffffu);
    pl->drawn=1;
    pl=pool_for(a);
    for (unsigned slot=0;slot<4096;++slot) assert(!pl->head[slot]);
    /* Mixed palette bands, ties and the slot clamp. */
    static FarVuTile many[NEAR_MAX];
    static uint16_t depths[NEAR_MAX];
    for (unsigned i=0;i<NEAR_MAX;++i) {
        many[i].nv=i;
        depths[i]=(uint16_t)((i*1171u)%5000u);
    }
    display_near_vu(a+top,&f,many,depths,NEAR_MAX);
    NearList *nl=near_of(a);
    assert(nl && nl->n==NEAR_MAX);
    unsigned char seen[NEAR_MAX]={0};
    for (unsigned i=0;i<NEAR_MAX;++i) {
        unsigned id=nl->tiles[i].nv;
        assert(id<NEAR_MAX && !seen[id]++);
        assert(nl->slot[i]==(depths[id]>4093?4093:depths[id]));
        if (i) assert(nl->slot[i-1]>nl->slot[i] ||
                     (nl->slot[i-1]==nl->slot[i] && nl->tiles[i-1].nv<id));
    }
    /* The second terrain view's tiles (top bit): in the same order by slot,
     * after the first view's in each, drawn without the ground detail. */
    for (unsigned i=0;i<NEAR_MAX;++i) depths[i]=(uint16_t)(((i*37u)%5u)*300u+200u) | (i>=600?NEAR_PLAIN:0u);
    display_near_vu(a+top,&f,many,depths,NEAR_MAX);
    nl=near_of(a);
    assert(nl && nl->n==NEAR_MAX);
    for (unsigned i=1;i<NEAR_MAX;++i) {
        const unsigned p=nl->slot[i-1], q=nl->slot[i];
        assert((p&NEAR_SLOT)>=(q&NEAR_SLOT));
        if ((p&NEAR_SLOT)==(q&NEAR_SLOT)) assert(!(p&NEAR_PLAIN) || (q&NEAR_PLAIN));
        assert(q==depths[nl->tiles[i].nv]);
    }
    z=1; sent=0;
    near_flush(nl,801);
    for (int i=0;i<sent;++i) assert(kinds[i]==(ids[i]>=600?2:1) && (depths[ids[i]]&NEAR_SLOT)>=801);
    const int first=sent;
    near_flush(nl,0);
    assert(first && first<NEAR_MAX && sent==NEAR_MAX && nearness==0 && !near_of(a));
    memset(seen,0,sizeof seen);
    for (int i=0;i<sent;++i) assert(!seen[ids[i]]++);
    /* Within an entry and a view: the order of the map's material tables */
    for (unsigned i=0;i<NEAR_MAX;++i) {
        many[i].table=(uint16_t)((i*29u)%(FAR_VU_TABLES+1u));
        many[i].fade=(uint8_t)((i*7u)%11u<5u ? (i*7u)%11u : 0u);
    }
    display_near_vu(a+top,&f,many,depths,NEAR_MAX);
    nl=near_of(a);
    assert(nl && nl->n==NEAR_MAX);
    for (unsigned i=1;i<NEAR_MAX;++i) {
        const unsigned p=nl->slot[i-1], q=nl->slot[i];
        const FarVuTile *g=&nl->tiles[i-1], *h=&nl->tiles[i];
        assert((p&NEAR_SLOT)>=(q&NEAR_SLOT) && q==depths[h->nv]);
        if ((p&NEAR_SLOT)!=(q&NEAR_SLOT)) continue;
        assert(!(p&NEAR_PLAIN) || (q&NEAR_PLAIN));
        if (p!=q) continue;
        assert(far_vu_order(g)<far_vu_order(h) || (far_vu_order(g)==far_vu_order(h) && g->nv<h->nv));
    }
    /* The near ground of every band when its first tile is due: each with
     * the set its entry would have had by then, far to near, what cannot go
     * left where it was (a tile with materials of its own, a set that cannot
     * be had, what lies nearer than a copy of the screen). */
    for (int round=0;round<3;++round) {
        int16_t copied[16];
        for (int i=0;i<16;++i) copied[i]=(int16_t)(250*(i+1)+1);      /* (set i below entry 250 (i+1) + 1) */
        for (unsigned i=0;i<NEAR_MAX;++i) {
            many[i].fade=0; many[i].table=1; many[i].local_mats=round==0 && i%97==5;
            depths[i]=(uint16_t)((i*1171u)%4000u) | (i%3==0?NEAR_PLAIN:0u);
        }
        refuse=round==1 ? 7 : -1; threshold=round==2 ? 900 : -1;
        display_near_vu(a+top,&f,many,depths,NEAR_MAX);
        for (int i=0;i<16;++i) for (int k=0;k<i;++k) display_fog_light(a,i,k,0);
        display_fog_bands(a,copied);
        nl=near_of(a);
        z=1; sent=0;
        near_flush(nl,3990);
        assert(set_now==-1 && nearness==0);
        const int once=sent;
#define SET_OF(at) ((at) ? ((at)-1)/250 : 0)
        for (int i=0;i<once;++i) {
            const int at=depths[ids[i]]&NEAR_SLOT;
            assert(sets[i]==SET_OF(at));
            assert(sets[i]!=refuse && at>threshold && !many[ids[i]].local_mats);
            assert(kinds[i]==(depths[ids[i]]&NEAR_PLAIN?2:1));
            if (i) assert(at<=(depths[ids[i-1]]&NEAR_SLOT));
        }
        assert(once>NEAR_MAX/2 && (round==0 ? NEAR_MAX-once==11 : once<NEAR_MAX));
        near_flush(nl,0);
        assert(sent==NEAR_MAX && !near_of(a));
        for (int i=once;i<sent;++i) {
            const int at=depths[ids[i]]&NEAR_SLOT;
            assert(sets[i]==-1 && (many[ids[i]].local_mats || SET_OF(at)==refuse || at<=threshold));
        }
        memset(seen,0,sizeof seen);
        for (int i=0;i<sent;++i) assert(!seen[ids[i]]++);
        many[5].local_mats=0;
    }
    for (unsigned i=0;i<NEAR_MAX;++i) many[i].local_mats=0;
    display_near_vu(a+top,&f,t,slots,5);
    /* Reuse one skipped picture without ageing the other by a field. */
    display_near_vu(b+top,&f,t,slots,1);
    display_far_list(a+400,NULL,0);
    display_far_list(b+400,NULL,0);
    display_begin_world(a-4,0);
    assert(acquired==1 && !near_of(a) && near_of(b));
    for (int j=0;j<FAR_SLOTS;j++)
        if (s_far[j].node==a+400) assert(!s_far[j].lists);
    assert(!pool_busy(&s_np[0]) && pool_busy(&s_np[1]));
    display_begin_world(b-4,1);
    assert(acquired==2 && !near_of(b));
    display_near_vu(b+top,&f,t,slots,1);
    display_begin_world(0x40000,1);
    assert(!near_of(b));
    return 0;
}
