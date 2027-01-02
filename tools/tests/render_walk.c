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
static int trace;
static unsigned events[8192], nevent;
static void draw_records(uint32_t start, uint32_t count)
{
    while (count--) events[nevent++] = start++;
}
static void submit_shape(const GsRec *r) { abort(); }
void gsb_z_frame(void) {}
#define realloc test_resize
#include "../../runtime/src/gpu/draw_tables.c"
#include "../../runtime/src/gpu/gpu_hooks.c"
#undef realloc
#include "../../runtime/src/gpu/draw_list.c"
/* the drawing of the table comes to the entry at addr (draw_world) */
static void entry(uint32_t addr)
{
    int world = 0;
    for (int k = 0; k < 2; k++) {
        const uint32_t off = addr - s_np[k].ot;
        if (off < 4 * 4096 && pool_busy(&s_np[k])) world |= world_hooks(&s_np[k], (int)(off >> 2), addr);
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
void gsb_post_sun(int x, int y, int on) {}
void gsb_post_world(void) {}
void gsb_world_begin(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
void gsb_world_again(void) {}
static int nearness, kinds[2048];
/* the fog's palettes (gs_fogpal.c): which set stands where the tiles look */
static int set_now = -1, sets[2048], refuse = -1;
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
    for (int i = 0; i < n; ++i) { if (trace) events[nevent++] = tiles[i].nv; sets[sent] = set_now; kinds[sent] = nearness; ids[sent++] = tiles[i].nv; }
}
void gsb_far_mesh(RasterState *r, const FarMeshVert *v, uint32_t n, const uint16_t *s, uint32_t ns, const FarMeshFrame *f) { abort(); }
void gsb_far_land(RasterState *r, const FarLandStrip *s, uint32_t n, const FarMeshFrame *f) { abort(); }
void gsb_native_polys(RasterState *r, const NativePoly *p, uint16_t h, uint8_t *d)
{
    assert(trace);
    for (; h; h = p[h-1].next) {
        assert(!d[h-1]);
        events[nevent++] = p[h-1].w[0] & 255;
        d[h-1] = 1;
    }
}

static void table_limits(void)
{
    const unsigned a = 0x10000, b = 0x20000, c = 0x30000;
    display_picture_begin();
    draw_table_open(a, 2);
    draw_table_open(b, DL_ENTRIES - 2);
    gr_add();
    assert(display_link_records(b, 0));
    unsigned lost = g_dl_lost;
    draw_table_open(a, 3);
    draw_table_open(a, ~0u);
    draw_table_open(a, 0);
    assert(g_dl_lost == lost+3 && s_dl.heads == DL_ENTRIES && s_dl.table[0].n == 2);
    draw_table_open(a, 1);
    assert(s_dl.heads == DL_ENTRIES-1 && s_dl.table[1].at == 0 && s_dl.live == 1);
    gpu_draw_table(b);
    assert(!s_dl.live && nevent == 1 && events[0] == 0);

    display_picture_begin();
    draw_table_open(a, 39);
    draw_table_open(c, 1);
    gr_add();
    assert(display_link_records(a+38*4, 0) && display_link_table(c, a));
    draw_table_open(a, 1);
    gr_add();
    assert(!dl_node(a+4) && display_link_records(a, 1) && display_link_table(c, a));
    gpu_draw_table(c);
    assert(!s_dl.live && nevent == 3 && events[1] == 1 && events[2] == 0);
    display_picture_begin();
    draw_table_open(a, 1);
    gr_add();
    for (unsigned i=0;i<DL_ITEMS;++i) assert(display_link_records(a,0));
    lost = g_dl_lost;
    assert(!display_link_records(a,0) && !display_link_table(a,a));
    assert(g_dl_lost == lost+2 && s_dl.live == DL_ITEMS);
    draw_table_open(a, 2);
    assert(!s_dl.live && !display_link_records(a, 2));
}
static void tick_links(void)
{
    const uint32_t from[2] = {0x40000,0x50000}, to[2] = {0x60000,0x70000};
    display_picture_begin();
    draw_world_open(from[0]);
    draw_table_open(from[1],3);
    for (unsigned i=0;i<80;i++) {
        *gr_add() = (GsRec){.kind=GR_COPY,.transfer={.source=1,.dest=400}};
        assert(display_link_records(from[i&1]+4,i));
    }
    fail_alloc=1;
    assert(!display_tick_noted() && g_tick_held && s_dl.live==80);
    fail_alloc=0;
    assert(display_tick_noted());
    display_picture_begin();
    draw_world_open(to[0]);
    draw_table_open(to[1],3);
    display_tick_again(from,to,256);
    assert(s_dl.live==80 && s_gr_pos==80 && g_tick_peak==80 && !g_tick_lost);
    for (unsigned j=0;j<2;j++) {
        unsigned head=*dl_node(to[j]+4);
        for (int i=78+j;i>=0;i-=2) {
            assert(head && s_dl.item[head-1].a==(unsigned)i && s_dl.item[head-1].count==1);
            assert(gr_at(i)->transfer.source==(256u<<16|1) && gr_at(i)->transfer.dest==400);
            head=s_dl.item[head-1].next;
        }
        assert(!head);
    }
    display_picture_begin();
    assert(!s_dl.last.recs);
    nevent=0;
}

/* A sparse world with a near group on either side of an ordered draw.
 * Late edits must be visible even for aircraft linked before preparation. */
static void check_intervals(void)
{
    const unsigned a = 0x80000, b = 0x90000;
    FarVuFrame f = {.nmat=2, .mat_op={0,2}};
    const uint16_t slots[] = {200,180,140,130};
    int16_t copied[16] = {251};
    uint16_t frac[4] = {0}, depth[4] = {100,100,100,100};
    const GsRec copy = {.kind=GR_COPY, .transfer={.source=1,.dest=512,.size=0x10001}};
    const GsRec hazards[] = {
        copy, {.kind=GR_STATE}, {.kind=GR_UPLOAD}, {.kind=GR_FILL},
        {.kind=GR_POLY,.poly={.op=0x2e,.notes=NOTE_DEPTHS}},
        {.kind=GR_WORLD_QUAD,.quad={.op=0x2c,.tpage=256}},
        {.kind=GR_PUFFS}, {.kind=GR_DOTS}, {.kind=GR_LINE}, {.kind=GR_RECT}
    };
    trace=1; refuse=-1;
    for (int kind=0;kind<18;kind++) {
        const int nested=kind==10, native=kind==11 || kind==16, same=kind==12;
        refuse=kind==17 ? 0 : -1;
        const int barrier=same ? 200 : 160;
        FarVuTile t[4]={0};
        for (int i=0;i<4;i++) { t[i].nv=10+i; t[i].material_mask=1; }
        if (kind==13) t[2].fade=2;
        if (kind==14) t[2].local_mats=1;
        if (kind==15) t[2].material_mask=2;
        display_picture_begin();
        display_begin_world(a-4,0);
        draw_world_open(a-4);
        s_hud_lists=3; s_hud_ot[0]=a-4;
        s_in_hud=s_world_on=0;
        nevent=sent=0;
        display_near_vu(a+4093*4,&f,t,slots,4);
        display_fog_bands(a,copied);
        const uint32_t node=a+4*barrier;
        if (nested) {
            for (int j=0;j<2;j++) {
                const uint32_t sub=b+256*j;
                draw_table_open(sub,39);
                assert(display_link_table(node,sub));
                *gr_add()=copy;
                assert(display_link_records(sub,j));
                const uint32_t word[4]={0x20000020u+j};
                display_native_local(a,barrier,sub,word,4,frac,depth,0);
            }
        } else if (native) {
            const uint32_t word[4]={kind==16 ? 0x20000021u : 0x22000021u};
            const uint16_t partial[4]={100,100,0,0};
            display_native_poly(a,barrier,word,4,frac,kind==16 ? partial : depth,0);
        } else {
            *gr_add()=kind<10 ? hazards[kind] : copy;
            if (kind>=13 && kind<=15) *gr_at(0)=(GsRec){.kind=GR_WORLD_QUAD,.quad={.op=0x2c}};
            assert(display_link_records(node,0));
        }
        draw_world();
        assert(sent==4 && !s_dl.live && !near_of(a) && !z && set_now==-1 && !nearness);
        assert(events[0]==10 && nevent==(nested?8:5));
        unsigned j=1;
        if (!same) {
            assert(events[j++]==11);
            assert(sets[1]==(kind!=17 ? 0 : -1));
        }
        if (nested) {
            assert(events[j++]==33 && events[j++]==1 && events[j++]==32 && events[j++]==0);
        } else assert(events[j++]==(native?33:0));
        if (same) assert(events[j++]==11);
        assert(events[j++]==12 && events[j++]==13);
    }
    refuse=-1;
    const GsRec fog = {.kind=GR_COPY,.transfer={.source=384u<<16|320,.dest=256u<<16|320,.size=64u<<16|16}};
    display_fog_bands(a,copied);
    int band = bands_of(a);
    assert(band>=0 && !layer_record_stop(&fog,band,251));
    assert(layer_record_stop(&fog,band,250) && layer_record_stop(&fog,-1,251));
    NativePoly tri = {.w={0x20000000},.vz={1,2,3,0}};
    assert(!layer_chain_stop(&tri,1));
    tri.w[0] = 0x28000000;
    assert(layer_chain_stop(&tri,1));
    assert(g_layer_stops && g_layer_runs && g_layer_deferred && g_layer_copies);
    assert(layer_fog_copy(320,384,320,256,16,64)==0);
    assert(layer_fog_copy(240,496,320,304,16,16)==15);
    assert(layer_fog_copy(320,384,320,257,16,64)<0);
    for (int i=0;i<4096;i++) {
        memset(s_barrier,0,sizeof s_barrier);
        assert(layer_limit(i)==-1);
        layer_stop(i);
        assert(layer_limit(i)==i && layer_limit(4095)==i);
        if (i) assert(layer_limit(i-1)==-1);
    }
}

/* display_near_again: the last list, in its order, at the other camera's places */
static void list_again(void)
{
    const uint32_t a = 0x10000 + 4 * 4093, b = 0x20000 + 4 * 4093;
    static FarVuTile t[300];
    static uint16_t slots[300];
    static float o[300][3];
    FarVuFrame f = {0}, g = {0};
    for (int i = 0; i < 300; ++i) {
        t[i].nv = (uint16_t)(1 + i); t[i].o[2] = (float)i; slots[i] = (uint16_t)((i * 37) % 11 * 300);
        o[i][0] = (float)(3 * i); o[i][1] = (float)(-i); o[i][2] = (float)(1000 + i);
    }
    display_near_vu(a, &f, t, slots, 300);
    const NearList *first = s_near_last;
    assert(!display_near_again(a, &g, (const float (*)[3])o, 300));                 /* (the same table: it is being drawn from) */
    assert(!display_near_again(b, &g, (const float (*)[3])o, 299));
    assert(display_near_again(b, &g, (const float (*)[3])o, 300));
    const NearList *again = &s_nears[first == s_nears];
    assert(again->frame == &g && again->n == 300 && again->base == 0x20000 && !again->next && again->lists == 3);
    for (int i = 0; i < 300; ++i) {
        const int k = first->tiles[i].nv - 1;
        assert(again->tiles[i].nv == k + 1 && again->slot[i] == first->slot[i] && !memcmp(again->tiles[i].o, o[k], sizeof o[k]) && first->tiles[i].o[2] == (float)k);
    }
    memset(s_nears, 0, sizeof s_nears); s_near_last = NULL;
    for (int k = 0; k < 2; ++k) s_np[k].lists = s_np[k].ground = s_np[k].count = 0;
}

int main(void)
{
    table_limits();
    tick_links();
    list_again();
    const uint32_t a = 0x10000, b = 0x20000, top = 4093 * 4;
    FarVuFrame f = {0};
    FarVuTile t[5] = {0};
    uint16_t slots[5] = { 100, 103, 103, 4093, 0 };
    for (int i = 0; i < 5; ++i) t[i].nv = i;
    display_near_vu(a + top, &f, t, slots, 5);
    display_near_vu(b + top, &f, t, slots, 1);
    display_far_list(a + top, NULL);
    display_far_vu(a, a + top, &f, t + 4, 1);
    display_far_list(b + 400, NULL);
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
        words[1] = (uint32_t)i, native_add(pl, 5, words, 12, frac, NULL, 0, &pl->head[5]);
    pl->done[42] = 1;
    fail_alloc = 1;
    native_add(pl, 5, words, 12, frac, NULL, 0, &pl->head[5]);
    assert(pl->blocked && pl->head[5] == NP_INITIAL && pl->count == NP_INITIAL);
    assert(pl->done[42] && pl->p[42].w[1] == 42);
    fail_alloc = 0;
    pl->blocked = 0;
    native_add(pl, 5, words, 12, frac, NULL, 0, &pl->head[5]);
    assert(pl->count == NP_INITIAL + 1 && pl->done[42] && !pl->done[NP_INITIAL]);
    assert(pl->p[NP_INITIAL].next == NP_INITIAL && pl->p[42].w[1] == 42);
    /* Dense reset and fixed-size copies, including the last slot. */
    pl->drawn = 1;
    pl = pool_for(a);
    for (unsigned j=0;j<12;++j) words[j]=0x12340000u+j;
    for (unsigned slot=0;slot<4096;slot+=32) {
        const unsigned n=slot&32 ? 12 : 9;
        native_add(pl,slot,words,n,frac,NULL,0,&pl->head[slot]);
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
     * the set its entry would have had by then, far to near, up to the first
     * that cannot go yet (materials of its own, a set that cannot be had, an
     * entry that must see the picture as it stands). The rest in its place. */
    for (int round=0;round<3;++round) {
        int16_t copied[16];
        for (int i=0;i<16;++i) copied[i]=(int16_t)(250*(i+1)+1);      /* (set i below entry 250 (i+1) + 1) */
        for (unsigned i=0;i<NEAR_MAX;++i) {
            many[i].fade=0; many[i].table=1; many[i].local_mats=round==0 && i%97==5;
            depths[i]=(uint16_t)((i*1171u)%4000u) | (i%3==0?NEAR_PLAIN:0u);
        }
        refuse=round==1 ? 7 : -1;
        memset(s_barrier,0,sizeof s_barrier);
        if (round==2) layer_stop(900);
        display_near_vu(a+top,&f,many,depths,NEAR_MAX);
        for (int i=0;i<16;++i) for (int k=0;k<i;++k) display_fog_light(a,i,k,0);
        display_fog_bands(a,copied);
        nl=near_of(a);
        z=1; sent=0;
        near_flush(nl,3990);
        assert(set_now==-1 && nearness==0);
        const int once=sent;
        int due=0;
        while (due<sent && (depths[ids[due]]&NEAR_SLOT)>=3990) ++due;
#define SET_OF(at) ((at) ? ((at)-1)/250 : 0)
        for (int i=0;i<once;++i) {
            const int at=depths[ids[i]]&NEAR_SLOT;
            assert(sets[i]==(i<due ? -1 : SET_OF(at)));                 /* (the palettes stand for what is due now) */
            assert(i<due || (sets[i]!=refuse && !many[ids[i]].local_mats && !(round==2 && at<=900)));
            assert(kinds[i]==(depths[ids[i]]&NEAR_PLAIN?2:1));
            if (i) assert(at<=(depths[ids[i-1]]&NEAR_SLOT));
        }
        assert(due && once>due && once<NEAR_MAX);
        {   /* (it stopped for a reason) */
            const int at=nl->slot[once]&NEAR_SLOT;
            int own=0;
            for (unsigned i=once;i<NEAR_MAX && (nl->slot[i]&NEAR_SLOT)==at;++i) own|=nl->tiles[i].local_mats;
            assert(round==0 ? own : round==1 ? SET_OF(at)==7 : at<=900);
        }
        near_flush(nl,0);
        assert(sent==NEAR_MAX && !near_of(a));
        for (int i=once;i<sent;++i) {
            assert(sets[i]==-1);
        }
        memset(seen,0,sizeof seen);
        for (int i=0;i<sent;++i) assert(!seen[ids[i]]++);
        many[5].local_mats=0;
    }
    for (unsigned i=0;i<NEAR_MAX;++i) many[i].local_mats=0;
    display_near_vu(a+top,&f,t,slots,5);
    /* Reuse one skipped picture without ageing the other by a field. */
    display_near_vu(b+top,&f,t,slots,1);
    display_far_list(a+400,NULL);
    display_far_list(b+400,NULL);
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
    check_intervals();
    return 0;
}
