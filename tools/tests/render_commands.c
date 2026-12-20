/* Exercise the complete command walker with a synthetic HUD and a late
 * splice. Use the real raster fallback to check pixel and mask equality.
 * Build with runtime/src/gpu_raster.c and the render_walk host flags. */
#include <assert.h>
#define AC3_GS 1
#define AC3_NATIVE_PS2 1
#include "../../runtime/src/gpu.c"
uint8_t g_ram[PSX_RAM_SIZE] __attribute__((aligned(16)));
uint32_t g_prof_gp0;
int g_gs_dropped;
void rt_log(const char *fmt, ...) {}
void rt_fatal(const char *fmt, ...) { abort(); }
void irq_raise(int n) { abort(); }
void gsb_set_mirrored(int v) {}
void gsb_set_dither(int v) {}
void gsb_vram_written(int x,int y,int w,int h) {}
void gsb_note_image(int x,int y,int w,int h) {}
void gsb_fill(int x,int y,int w,int h,uint32_t c,uint16_t mask[8]) {}
int gsb_copy(int a,int b,int x,int y,int w,int h,int m){return 0;}
void gsb_poly(RasterState *s,const GsPoly *p){g_gs_dropped=1;}
void gsb_rect_rec(RasterState *s,const GsRect *r){g_gs_dropped=1;}
void gsb_line(RasterState *s,uint32_t c,uint32_t a,uint32_t d,uint32_t b,int g,int t){g_gs_dropped=1;}
void gsb_acquire_picture(uint32_t bit) { abort(); }
int gsb_vu_far_ready(void) { return 0; }
void gsb_set_world_z(int on) { assert(!on); }
int gsb_world_z(void) { return 0; }
void gsb_set_entry(int slot) {}
void gsb_set_fade(int alpha) {}
void gsb_post_sun(int x, int y, int on) {}
void gsb_post_world(void) {}
void gsb_vu_far_near(int near) {}
void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n)
{
    abort();
}
int gsb_vu_terrain_ok(void) { return 1; }
void gsb_vu_terrain(RasterState *r, const VutQuad *const *q, int n, const VutMaterials *m) { abort(); }
void gsb_far_mesh(RasterState *r, const FarMeshVert *v, uint32_t n, const uint16_t *s, uint32_t ns, const FarMeshFrame *f) { abort(); }
void gsb_far_land(RasterState *r, const FarLandStrip *s, uint32_t n, const FarMeshFrame *f) { abort(); }
void gsb_native_polys(RasterState *r, const NativePoly *p, uint16_t h, uint8_t *d) { abort(); }
void gsb_native_world(RasterState *r, const NativePoly *p, int n, uint8_t *d) { abort(); }

void gsb_z_frame(void){abort();}
void gsb_set_terrain_fade(int c){}
static void compare(int changed)
{
    static uint16_t expected[VRAM_W*VRAM_H];
    uint32_t *ram = (uint32_t *)g_ram;
    const uint32_t order[]={128,256,192,320,64};
    const uint32_t commands[][11]={
        {2,0xe1000000,0xe6000001},
        {4,0x600000ff,0x00030003,0x00110017,0xe6000000},
        {9,0x5e0000ff,0x00010001,0x00ff00,0x00160001,0xff0000,0x00160016,0xffffff,0x00010016,0x55555555},
        {5,0x4800ff00,0x00090003,0x00090013,0x000e0002,0x50005000},
        {4,0x20ff7090,0x00080008,0x00100020,0x001f0012}};
    for (unsigned i=0;i<5;i++){
        uint32_t *dst=ram+order[i]/4;
        dst[0]=(commands[i][0]<<24) | (i==4?0xffffff:order[i+1]);
        memcpy(dst+1,commands[i]+1,4*commands[i][0]);
    }
    display_ordered_run(order,5);
    ram[256/4+1]=0x6000ffff;
    if(changed) {
        ram[192/4]=0x09000180; ram[384/4]=0x01000140; ram[384/4+1]=0xe5000001;
    }
    for(int fast=0;fast<=1;fast++){
        memset(g_vram,0,sizeof g_vram);
        s_rs=(RasterState){.clip_x1=1023,.clip_y1=511};
        g_ordered_queue=g_direct_packets=fast;
        gpu_dma_linked_list_impl(128);
        assert(g_vram[4*1024+4] && !s_cmd_len && !s_polyline);
        if (!fast) memcpy(expected,g_vram,sizeof expected);
        else assert(!memcmp(expected,g_vram,sizeof expected));
    }
}
static void state_records(void)
{
    uint32_t random = 0x23671234;
    for (unsigned j=0; j<256; ++j) {
        uint32_t start=gr_pos(), words[6];
        for (unsigned i=0; i<6; ++i) {
            random=random*1664525u+1013904223u;
            words[i]=((0xe1u+i)<<24) | (random & 0xffffffu);
            GsRec *r=gr_add();
            assert(gs_rec_from_words(r,words+i) && r->kind==GR_STATE);
            assert(gs_state_word(r->state)==words[i]);
        }
        draw_records(start,6);
        assert(s_texpage==(words[0]&0x3fff) && s_rs.flip_x==((words[0]>>12)&1));
        assert(s_rs.tw_off_y==((words[1]>>15)&31));
        assert(s_rs.clip_x0==(words[2]&1023) && s_rs.clip_y1==((words[3]>>10)&511));
        assert(s_rs.off_x==(int)((words[4]+1024)&2047)-1024);
        assert(s_rs.off_y==(int)(((words[4]>>11)+1024)&2047)-1024);
        assert(s_rs.mask_set==(words[5]&1) && s_rs.mask_check==((words[5]>>1)&1));
    }
}
int main(void){
    state_records();
    compare(0);
    compare(1);
    assert(g_ordered_lines==4 && g_ordered_runs==1 && g_ordered_changed==1);
    assert(g_buffered_kind[1]==2 && g_buffered_kind[2]==4 && g_buffered_kind[3]==2);
    assert(g_buffered_kind[7]==7 && g_render_route[1]==15);
    puts("Ordered HUD and late splice matched both 1 MiB VRAM references");
}
uint32_t prof_now(void){return 0;}
void prof_add(int b,uint32_t t){}
int gsb_sync_ee(int a,int b,int w,int h){abort();}
void gsb_note_fog_copy(int a,int b,int c,int d,int w,int h){}
void gsb_note_copy_dest(int x,int y,int w,int h){}
