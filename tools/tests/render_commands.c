/* Exercise the complete command walker with a synthetic HUD and a late
 * splice. Use the real raster fallback to check pixel and mask equality.
 * Build with runtime/src/gpu_raster.c, game/platform/ps2/gpu.c and the render_walk host flags. */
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
/* Use the real platform callers. Stub only the host memory, texture pack
 * and GS boundaries. The slow side still parses every GP0 command. */
uint8_t *g_mem_ram = g_ram, *g_mem_scratch;
uint32_t mem_read_other(uint32_t addr, uint32_t size) { abort(); }
void mem_write_other(uint32_t addr, uint32_t value, uint32_t size) { abort(); }
uint32_t psx_read_word(uint32_t addr) {
    uint32_t w;
    memcpy(&w,g_ram + (addr & 0x1ffffcu),4);
    return w;
}
void psx_write_word(uint32_t addr, uint32_t w) { memcpy(g_ram + (addr & 0x1ffffcu),&w,4); }
void ram_read_block(uint32_t addr, uint32_t *dst, uint32_t words) {
    for (uint32_t i=0;i<words;++i) dst[i]=psx_read_word(addr+4*i);
}
static unsigned packs, syncs;
void texpack_note(int x,int y,int w,int h,uint32_t addr) { ++packs; }
void dev_gpu_load_image(uint32_t rect, uint32_t src);
void dev_gpu_store_image(uint32_t rect, uint32_t dst);
void dev_gpu_move_image(uint32_t rect, uint32_t x, uint32_t y);
void dev_gpu_clear_image(uint32_t rect, uint32_t r, uint32_t g, uint32_t b);
static void compare_images(void)
{
    static uint16_t expected[VRAM_W*VRAM_H];
    static uint8_t expected_ram[PSX_RAM_SIZE];
    const uint32_t rect=0x80140000, src=0x801ffffd, dst=0x801ffecc;
    static const unsigned sizes[][2]={{1,1},{3,7},{64,37},{65,17},{257,143},{993,51},{1024,512}};
    for (unsigned i=0;i<sizeof sizes/sizeof sizes[0];++i) {
        const uint32_t w=sizes[i][0],h=sizes[i][1];
        uint32_t reference_words=0;
        for(int fast=0;fast<2;++fast) {
            for (unsigned j=0;j<sizeof g_ram;++j) g_ram[j]=(uint8_t)(j*131u+(j>>8));
            memset(g_vram,0x55,sizeof g_vram);
            g_native_images=fast;
            packs=syncs=g_prof_gp0=0;
            gp0(0xe100320fu); gp0(0xe3000001u); gp0(0xe407eda0u); gp0(0xe5000003u); gp0(0xe6000003u);
            psx_write_word(rect, (510u<<16)|1019);
            psx_write_word(rect+4, (h<<16)|w);
            dev_gpu_load_image(rect,src);
            assert(!s_xfer && s_px==w*h && packs==1);
            dev_gpu_store_image(rect,dst);
            assert(!s_xfer && s_px==w*h && syncs==1);
            if ((w*h)&1) assert(!(psx_read_word(dst+2*(w*h-1))>>16));
            dev_gpu_move_image(rect,1020,511);
            psx_write_word(rect, (10u<<16)|64u);
            psx_write_word(rect+4, (5u<<16)|64u);
            dev_gpu_clear_image(rect,0xff,0x60,0x40);
            psx_write_word(rect, (10u<<16)|73u);
            dev_gpu_clear_image(rect,0x08,0xff,0x40);
            assert(s_texpage==0x20f && !s_mask_bits && s_draw_area_tl==1 &&
                   s_draw_area_br==0x7eda0 && s_draw_offset==3 && !s_cmd_len && !s_xfer);
            if(!fast) {
                memcpy(expected,g_vram,sizeof expected);
                memcpy(expected_ram,g_ram,sizeof expected_ram);
                reference_words=g_prof_gp0;
            } else {
                assert(!memcmp(expected,g_vram,sizeof expected));
                assert(!memcmp(expected_ram,g_ram,sizeof expected_ram));
                assert(g_prof_gp0==reference_words);
            }
        }
    }
    assert(g_image_calls[0]==7 && g_image_calls[1]==7 && g_image_calls[2]==7 && g_image_calls[3]==14);
    gp0(0xa0000000);
    assert(!gpu_immediate_image(GI_MOVE,0,1,1) && s_cmd_len==1);
    gp0(0); gp0(0x10001);
    assert(!gpu_immediate_image(GI_CLEAR,0,1,1) && s_xfer==1);
    gp0(0x2468);
    assert(g_vram[0]==0x2468 && !s_xfer && g_image_calls[4]==2);
    puts("Seven image sequences matched full RAM, VRAM and counts, including odd bands and wrap");
}

/* Palette shades are independent ordered writes. Include the following
 * command, guest wrap, a transfer spanning nodes and a late pixel edit. */
static void compare_inline(void)
{
    static uint16_t expected[VRAM_W*VRAM_H];
    uint32_t reference_words=0;
    for (int fast=0;fast<2;++fast) {
        memset(g_vram,0x55,sizeof g_vram);
        g_native_images=fast;
        g_ordered_queue=g_direct_packets=1;
        g_prof_gp0=0;
        const uint32_t n0=g_render_route[1];
        for (unsigned j=0;j<256;++j) {
            uint32_t p=0x1000+24*j;
            psx_write_word(p+4,0xa0000000u);
            psx_write_word(p+8,0x1000140u+(j&15));
            psx_write_word(p+12,0x10001u);
            psx_write_word(p+16,0xeeee0000u | j);
            psx_write_word(p+20,0x01000000u);
            psx_write_word(p+16,0xffff0000u | (j+1));
            walk_packet(p,5);
            assert(g_vram[256*1024+320+(j&15)]==j+1);
        }
        assert(g_render_route[1]-n0==(fast?0:256));
        const uint32_t sizes[]={3,4,503,504};
        for (unsigned j=0;j<4;++j) {
            uint32_t p=0x3000, pixels=sizes[j], words=(pixels+1)/2;
            psx_write_word(p+4,0xa0000000u);
            psx_write_word(p+8,(j<<16)|1023);
            psx_write_word(p+12,0x10000u|pixels);
            for(unsigned k=0;k<words;++k) psx_write_word(p+16+4*k,0x12345678+k);
            walk_packet(p,3+words);
            assert(!s_xfer && s_px==pixels);
        }
        for(unsigned j=0;j<2;++j) {
            uint32_t p=j?0x5000:0x1ffff4;
            const uint32_t w[]={0xa0000000u,0x1ff03ffu,0x10003u,0xe101abcd,0x5555ffff,0xe6000002};
            for (unsigned k=0;k<6;++k) psx_write_word(p+4+4*k,w[k]);
            if (j) {
                walk_packet(p,4);
                assert(s_xfer==1 && s_px==2);
                psx_write_word(0x6004,w[4]); psx_write_word(0x6008,w[5]);
                walk_packet(0x6000,2);
            } else walk_packet(p,6);
            assert(!s_xfer && !s_cmd_len && s_mask_bits==2 && s_px==3);
        }
        if (!fast) { memcpy(expected,g_vram,sizeof expected); reference_words=g_prof_gp0; }
        else { assert(!memcmp(expected,g_vram,sizeof expected)); assert(reference_words==g_prof_gp0); }
    }
    assert(g_live_upload==260 && g_live_single==256 && g_live_stream==2);
    puts("Inline palette fixture buffered 256 -> 0, equal VRAM and word count, two stream fallbacks");
}

int main(void){
    state_records();
    compare(0);
    compare(1);
    assert(g_ordered_lines==4 && g_ordered_runs==1 && g_ordered_changed==1);
    assert(g_buffered_kind[1]==2 && g_buffered_kind[2]==4 && g_buffered_kind[3]==2);
    assert(g_buffered_kind[7]==7 && g_render_route[1]==15);
    compare_images();
    compare_inline();
    puts("Ordered HUD and late splice matched both 1 MiB VRAM references");
}
uint32_t prof_now(void){return 0;}
void prof_add(int b,uint32_t t){}
int gsb_sync_ee(int a,int b,int w,int h){++syncs; return 0;}
void gsb_note_fog_copy(int a,int b,int c,int d,int w,int h){}
void gsb_note_copy_dest(int x,int y,int w,int h){}
int gsb_fog_copy(int a, int b, int c, int d, int w, int h) { (void)a; (void)b; (void)c; (void)d; (void)w; (void)h; return 0; }
int gsb_fog_flat(int x, int y, int w, int h, uint16_t px) { (void)x; (void)y; (void)w; (void)h; (void)px; return 0; }
void gsb_world_quad(RasterState *rs, const GsWorldQuad *q) { (void)rs; (void)q; }
void gsb_display_start(uint32_t start) { abort(); }
void gsb_set_depth24(int on) { abort(); }
