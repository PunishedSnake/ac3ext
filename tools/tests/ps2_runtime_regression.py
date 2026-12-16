"""Host regressions for the PS2 rendering/audio helpers, without retail DMA."""
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def source(path):
    return (ROOT / path).read_text(encoding="utf-8")


def region(text, start, end):
    return text[text.index(start):text.index(end, text.index(start))]


def run(cc, directory, name, body):
    c = Path(directory) / (name + ".c")
    exe = Path(directory) / name
    c.write_text(body, encoding="utf-8")
    subprocess.run(cc + ["-std=c11", "-O2", str(c), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True, timeout=30)


def main():
    cc = shlex.split(os.environ.get("CC", "cc"))
    hooks = source("runtime/src/gpu/gpu_hooks.c")
    native = source("runtime/src/gs/gs_native.c")
    gpu = source("runtime/src/gpu.c")
    expire = next(line for line in gpu.splitlines() if "!--s_np[k].lists" in line)
    include = "#include <stdint.h>\n#include <assert.h>\n#include <stdlib.h>\n#include <string.h>\n"
    with tempfile.TemporaryDirectory() as tmp:
        pack = source("game/platform/ps2/texpack.c")
        run(cc, tmp, "pack", include + "#include <stdio.h>\n"
            + region(pack, "typedef struct {", "typedef struct { int16_t x")
            + region(pack, "#define DIMS_N", "static TexLive")
            + region(pack, "static inline uint32_t dims_slot", "static void texpack_open")
            + region(pack, "static int dims_known", "/* (the builder")
            + region(pack, "static int32_t find(", "\n}") + "\n}\n"
            + r"""
int main(void){
 for(unsigned i=0;i<DIMS_N;i++)s_dims[i]=i+1;
 assert(dims_known(123456));
 TexRec a[2]={{.hash=77,.w=16,.h=32},{.hash=77,.w=32,.h=16}};
 s_rec=a;s_nrec=2;
 assert(find(77,32,16)==1&&find(77,16,32)==0&&find(77,1,1)==-1);
 TexRec r={.w=16,.h=32,.depth=4,.scale=2,.flags=3,.size=4096};
 assert(valid_pixels(&r,4096)&&!valid_pixels(&r,4095));
 r.off=~0u;assert(!valid_pixels(&r,4096));
 puts("pack checks passed");
}
""")
        run(cc, tmp, "cold_images", include
            + region(pack, "typedef struct {", "/* what texpack_lookup")
            + region(pack, "#define LIVE_N", "static inline uint32_t dims_slot")
            + region(pack, "int texpack_trim_cold(", "/* the replacement of record r,")
            + r"""
int main(void) {
    TexRec rec[2] = {{.size=16}, {.size=32}};
    uint16_t *px[] = {malloc(16),malloc(32)};
    s_rec=rec; s_rep_px=px; s_nrec=2; s_rep_bytes=48;
    s_nlive=1; s_live[0].rec=1;
    assert(texpack_trim_cold() && !px[0] && px[1] && s_rep_bytes==32 && s_ver==1);
    assert(!texpack_trim_cold() && s_ver==1);
    free(px[1]);
}
""")
        run(cc, tmp, "poly_pool", include + r"""
#define ZONE(x) ((void)0)
#define DBG_TRACE(...) ((void)0)
#define rt_fatal(...) abort()
#define rt_log(...) ((void)0)
typedef struct { uint8_t n,frac[4],fvalid,fade,band; uint32_t w[12]; int32_t depth; uint16_t vz[4],next,slot; } NativePoly;
static uint32_t ram_words[0x80000];
static uint8_t *g_ram = (uint8_t *)ram_words;
typedef struct { int n; } VutMaterials;
typedef int VutQuad;
typedef int RasterState;
static RasterState s_rs;
static int s_hooks;
""" + region(hooks, "#define NP_INITIAL", "/* ---- VU1 terrain ----")
        + region(native, "static void native_draw_list(", "/* With the Z buffer on:")
        + "static void tick(void) { " + expire + " }\n" + r"""
static int emitted;
static void native_draw_list(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, int mode, uint8_t *done)
{
    for (int i = 0; i < count; i++) { done[list[i] - pool] = 1; emitted++; }
}
int main(void)
{
    uint32_t w[12] = {0};
    uint16_t frac[4] = {0};
    NativePool *p = &s_np[0];
    for (uint32_t base = 0x1000; base <= 0x3000; base += 0x1000)       /* empty tables: entry k links to k - 1 */
        for (uint32_t k = 1; k < 64; k++) ram_words[(base >> 2) + k] = base + 4 * (k - 1);
    display_native_poly(0x1000, 42, w, 12, frac, 0, 0, 0, 0);
    gsb_native_polys(0, p->p, p->head[42], p->done);
    assert(emitted == 1);
    p->head[42] = 0;
    p->drawn = 1;
    display_native_poly(0x2000, 42, w, 12, frac, 0, 0, 0, 0);
    tick(); tick(); tick();
    assert(p->count == 0);
    display_native_poly(0x3000, 42, w, 12, frac, 0, 0, 0, 0);
    gsb_native_polys(0, p->p, p->head[42], p->done);
    assert(emitted == 2);
    /* an entry with a packet of the game's already: drawn when the walk reaches that packet */
    ram_words[(0x3000 >> 2) + 43] = 0x5000;
    display_native_poly(0x3000, 43, w, 12, frac, 0, 0, 0, 0);
    assert(p->head[43] == 0);
    uint16_t *k = key_link(p, 0x5000);
    assert(k && *k && p->p[*k - 1].slot == 43);
    gsb_native_polys(0, p->p, *k, p->done);
    assert(emitted == 3);
    s_walk_pl = &s_np[1];
    key_node(0x5000);
    key_flush_world();
    assert(*k && emitted == 3);
    s_walk_pl = p;
    key_node(0x5000);                     /* (the walk there: the list emptied) */
    assert(*k == 0);
}
""")

        far = source("runtime/src/gs/gs_vu1_far.c")
        run(cc, tmp, "overflow_runs", include
            + source("game/include/ac3/far_vu.h") + r"""
typedef int RasterState;
static int s_vuf_near, batches, total;
static void vuf_batch(RasterState *r, const FarVuFrame *f, const FarVuTile *tiles, int n) {
    assert(f->nmat && f->nmat<=8);
    ++batches;
    for(int i=0;i<n;++i) total+=tiles[i].nq;
}
""" + far[far.rindex("void gsb_vu_far("):] + r"""
int main(void) {
    FarVuFrame f={0};
    uint32_t q[10*FAR_VU_QUAD_WORDS]={0};
    for(int i=0;i<10;++i) q[i*FAR_VU_QUAD_WORDS+2]=i<<16;
    FarVuTile t[4]={0};
    for(int i=0;i<4;i++){ t[i].quads=q; t[i].nq=4; t[i].local_mats=1; }
    t[2].nq=10;
    gsb_vu_far(NULL,&f,t,4);
    assert(batches==4 && total==22);
}
""")
        run(cc, tmp, "terrain_chunks", include + r"""
#define FAR_VU_QUAD_WORDS 9
typedef struct { const uint32_t *quads; uint32_t nq; } FarVuTile;
""" + region(far, "#define VUF_CONSTS", "void gsb_vu_far(") + r"""
int main(void)
{
    _Alignas(16) uint32_t words[8];
    for (int detail = 0; detail <= 1; ++detail) {
        uint32_t chunk = detail ? VUF_CHUNK_D : VUF_CHUNK;
        for (uint32_t n = 1; n <= 8192; ++n) {
            FarVuTile tile = { words, n };
            g_vu_far_first_chunk = 1;
            uint32_t first = vuf_first(&tile, chunk);
            assert(first == (n < chunk ? n : chunk));
            assert(first == n || (first * FAR_VU_QUAD_WORDS) % 4 == 0);
            assert(1 + (n - first + chunk - 1) / chunk == (n + chunk - 1) / chunk);
            g_vu_far_first_chunk = 0;
            assert(vuf_first(&tile, chunk) == (n <= chunk ? n : 0));
            tile.quads++;
            g_vu_far_first_chunk = 1;
            assert(!vuf_first(&tile, chunk));
        }
    }
}
""")

        image = source("runtime/src/gs/gs_imgcache.c")
        run(cc, tmp, "mip_pins", include + r"""
#define TEXC_SLOTS_MAX 2
#define TEXC_SLOTS 2
#define TEXC_SLOT_BLKS 128
#define TMEMO_N 1
typedef struct { int valid, tpx, tpy, head, depth; uint32_t used; } TexSlot;
static TexSlot s_slots[2];
static struct { int valid, slot; } s_tmemos[1];
static int slot_span(int d) { return 1; }
static uint32_t s_use_clock, s_imgc_epoch;
static uint64_t pinned_slots;
""" + region(image, "#define IMGC_N", "/* rectangles that changed")
        + region(image, "static inline void imgc_free(", "/* the page cache takes")
        + region(image, "static inline int imgc_pinned(", "/* the texture shape") + r"""
int main(void)
{
    for (int i = 0; i < IMGC_N; ++i) {
        s_imgc[i].valid = 1;
        s_imgc[i].depth = 8;
        s_imgc[i].used = i + 1;
        s_imgc[i].off = i < 128 ? i : 128 + (i - 128) * 2;
        s_imgc[i].order = i >= 128;
        memset(s_img_owner + s_imgc[i].off, i + 1, 1u << s_imgc[i].order);
    }
    for (int i = 0; i < 2; ++i) {
        s_slots[i].valid = 1;
        s_slots[i].tpx = -2;
    }
    pinned_slots = 3;
    assert(imgc_alloc(5) == -1 && imgc_record() == -1);
    pinned_slots = 1;
    assert(imgc_record() == 128);
    assert(imgc_alloc(5) == 128 && !s_imgc[128].valid);
    for (int i = 0; i < 128; ++i) assert(s_imgc[i].valid && s_img_owner[i] == i + 1);
    imgc_free(&s_imgc[0]);
    assert(imgc_alloc(0) == 0 && imgc_record() == 0);
}
""")

        display = source("runtime/src/gs/gs_display.c")
        run(cc, tmp, "readback", include + r"""
typedef struct { int x,y,w,h,valid; } HiresTarget;
static HiresTarget s_hr[2] = {{0,0,1024,512,1}};
static unsigned s_tile_gs[128], g_gs_readbacks;
static uint16_t s_strip_gs[2];
static struct { uint32_t word[4]; } s_marked;
static int transfers, last_width;
static int8_t s_vt_of[128] = { [0 ... 127] = 1 };      /* (every tile cached on the EE: gs_vram.c) */
static inline int img_tile(int t) { return (t & 15) >= 5; }
static void state_forget(void) {}
static void readback_rect(int k, int x, int y, int w, int h)
{
    assert(w > 0 && w <= 128 && h > 0 && h <= 64);
    ++transfers;
    last_width = w;
}
""" + region(display, "static int readback_tile(", "/* Framebuffer tile t from the targets") + r"""
int main(void)
{
    s_tile_gs[0] = s_tile_gs[1] = 1;
    assert(target_readback(0,0,64,64) == 1 && transfers == 1 && s_tile_gs[1]);
    s_tile_gs[0] = 1;
    assert(target_readback(0,0,128,64) == 2 && transfers == 2 && last_width == 128);
    s_tile_gs[0] = s_tile_gs[15] = 1;
    assert(target_readback(1000,0,48,64) == 2 && transfers == 4 && last_width == 64);
    s_tile_gs[48] = s_tile_gs[49] = 1;
    s_strip_gs[0] = 2;
    assert(target_readback(0,240,128,1) == 1 && transfers == 5 && s_tile_gs[48] && !s_tile_gs[49]);
    /* a framebuffer tile with no EE copy is left to be read when fetched; an image tile is read */
    s_vt_of[2] = 0; s_vt_of[6] = 0; s_tile_gs[2] = s_tile_gs[6] = 1;
    assert(target_readback(128,0,64,64) == 0 && transfers == 5 && s_tile_gs[2]);
    assert(target_readback(384,0,64,64) == 1 && transfers == 6 && !s_tile_gs[6]);
}
""")

        spu = source("game/platform/ps2/spu2.c")
        run(cc, tmp, "phase", include + "typedef uint32_t u32;\n"
            + region(spu, "#define STREAM_HALF", "#define FIFO_FRAMES")
            + region(spu, "static int stream_lost_phase", "/* Once per field:")
            + r"""
int main(void){
    const u32 period=25165824u;
    assert(!stream_lost_phase(period-1,1));
    assert(stream_lost_phase(period,1));
    assert(!stream_lost_phase(period,0));
    assert(stream_lost_phase(2*period,0));
    assert(!stream_lost_phase(22u-0xfffffff0u,1));
}
""")
        run(cc, tmp, "pcm_ring", include + r"""
typedef uint32_t u32;
typedef int16_t s16;
#define FIFO_FRAMES 16u
static s16 fifo[FIFO_FRAMES*2], expected[FIFO_FRAMES*2];
static u32 fifo_read, fifo_write, rd, wr;
""" + region(spu, "void spu2_pcm_push(", "/* CD audio from the model") + r"""
static void compare(u32 start, int prior, int n)
{
    s16 input[96];
    for (int i=0; i<96; i++) input[i] = (s16)(i+100);
    fifo_read=rd=start; fifo_write=wr=start+(u32)prior;
    for (unsigned i=0;i<FIFO_FRAMES*2;i++) fifo[i]=expected[i]=(s16)(-100-(int)i);
    for (int i=0;i<n;i++) {
        if(wr-rd>=FIFO_FRAMES) rd=wr-(FIFO_FRAMES-1u);
        unsigned at=(wr++%FIFO_FRAMES)*2u;
        expected[at]=input[i*2]; expected[at+1]=input[i*2+1];
    }
    spu2_pcm_push(input,n);
    assert(rd==fifo_read && wr==fifo_write && !memcmp(fifo,expected,sizeof fifo));
}
int main(void)
{
    for (unsigned at=0;at<2*FIFO_FRAMES;at++)
        for(int prior=0;prior<=FIFO_FRAMES;prior++)
            for(int n=-1;n<=48;n++) {
                compare(at,prior,n);
                compare(UINT32_MAX-16u+at,prior,n);
            }
}
""")


        run(cc, tmp, "sparse_terrain", include + r"""
#define VUT_Q 2048
typedef struct { int nvq, vu_hi; uint16_t vhead[4096], vnext[VUT_Q]; uint32_t vused[128]; int vq[VUT_Q]; } NativePool;
typedef int VutQuad;
#define AC3_GS 1
static int s_rs, emitted, output[8];
static void gsb_vu_terrain(int *rs, const VutQuad **list, int n, void *mats)
{
    while (n--) output[emitted++] = **list++;
}
""" + region(hooks, "static int vut_prev(", "/* the world's first entry:")
        + region(hooks, "static void vut_flush(", "static void native_node(").replace("&pl->mats", "0") + r"""
int main(void)
{
    NativePool p = {0};
    const int slots[] = {0, 31, 32, 63, 130, 130, 4095};
    for (int i=0;i<7;i++) {
        unsigned s=slots[i];
        p.vq[i]=i; p.vnext[i]=p.vhead[s]; p.vhead[s]=(uint16_t)++p.nvq;
        p.vused[s>>5] |= 1u << (s&31);
    }
    p.vu_hi=4095;
    vut_flush(&p,130);
    assert(emitted==3 && p.vu_hi==63 && output[0]==6 && output[1]==5 && output[2]==4);
    vut_flush(&p,0);
    assert(emitted==7 && p.vu_hi==-1 && !p.nvq);
    for(int i=3;i<7;i++) assert(output[i]==6-i);
}
""")

        mdec = source("game/platform/mdec.c")
        run(cc, tmp, "ipu_rgb24", include + r"""
typedef uint8_t u8;
typedef uint32_t u32;
""" + region(mdec, "static void ipu_pack_rgb24(", "static void ipu_decode_frame(void)\n{") + r"""
int main(void)
{
    u32 src[256], x=0x9E3779B9u;
    u8 dst[772];
    for(int i=0;i<256;i++) { x=x*1664525u+1013904223u; src[i]=x; }
    for(unsigned a=0;a<4;a++) {
        memset(dst,0xF5,sizeof dst);
        ipu_pack_rgb24(dst+a,src,256);
        for(unsigned i=0;i<256;i++)
            for(unsigned c=0;c<3;c++)
                assert(dst[a+3*i+c]==(u8)(src[i]>>(8*c)));
        assert(dst[a+768]==0xF5);
    }
}
""")
        disc = source("game/platform/ps2/disc.c")
        run(cc, tmp, "disc_prefetch", include + r"""
typedef uint32_t u32;
typedef uint8_t u8;
static u8 bank[2][64];
static u8 *cache=bank[0];
static u32 cache_lba, cache_count;
static struct { int ready,busy; u32 lba,count; u8 *data; } ahead;
static struct { u32 prefetch_hits,prefetch_late; } hw_stats;
static void ahead_poll(void) {}
""" + region(disc, "#define AHEAD_TRIGGER", "static struct {")
        + region(disc, "static int ahead_take(", "static void ahead_after_read(") + r"""
int main(void)
{
    u32 next=0;
    assert(!ahead_next_window(55,54,32,32,128,&next));
    assert(ahead_next_window(56,55,32,32,128,&next) && next==64);
    assert(!ahead_next_window(57,42,32,32,128,&next));
    assert(!ahead_next_window(58,57,32,32,64,&next));
    assert(!ahead_next_window(0,UINT32_MAX,0,16,128,&next));
    assert(ahead_next_window(122,121,120,4,126,&next) && next==124);
    ahead.lba=64; ahead.count=16; ahead.data=bank[1]; ahead.busy=1;
    assert(!ahead_take(73) && hw_stats.prefetch_late==1 && cache==bank[0]);
    assert(!ahead_take(80) && hw_stats.prefetch_late==1);
    ahead.busy=0; ahead.ready=1;
    assert(!ahead_take(63) && ahead.ready && cache==bank[0]);
    assert(ahead_take(79) && !ahead.ready && cache==bank[1] && ahead.data==bank[0]);
    assert(cache_lba==64 && cache_count==16 && hw_stats.prefetch_hits==1);
    assert(!ahead_take(65));
}
""")
        card = source("game/platform/ps2/card_store.c")
        run(cc, tmp, "card_endings", include + r"""
typedef uint8_t u8; typedef uint32_t u32;
typedef void (*card_file_cb)(const char *name, int first, u32 size, void *ctx);
static u8 file[16384];
/* one save file, the game's, in block 1 */
static void card_image_files(const u8 *image, card_file_cb cb, void *ctx)
{ (void)image; cb("BISLPSP02020AC3ES-00", 1, sizeof file, ctx); }
static u32 card_image_read(const u8 *image, int first, u32 offset, u8 *out, u32 n)
{ (void)image; (void)first; memcpy(out, file + offset, n); return n; }
""" + region(card, "#define SAVE_NAME", "#define ICON_MAX") + r"""
static void put32(u8 *p, u32 v) { p[0]=v; p[1]=v>>8; p[2]=v>>16; p[3]=v>>24; }
static void seal(u8 *p, u32 size) { u32 s = RECORD_SEED; for (u32 i = 4; i < size; i += 4) s ^= le32(p + i); put32(p, s); }
static void rank(u8 *pilot, int difficulty, int mission, int r)
{ u8 *b = pilot + PILOT_RANKS + 30 * difficulty + mission / 2; *b = mission & 1 ? (*b & 15) | r << 4 : (*b & 0xF0) | r; }
int main(void)
{
    u8 *header = file + SAVE_HEADER, *pilot = file + SAVE_PILOTS + PILOT_SIZE;   /* pilot 2 */
    put32(header + 4, SAVE_MAGIC); header[8] = 2; seal(header, 128);
    static const int endings[] = { 34, 39, 18, 53, 48 };
    for (int i = 0; i < 4; i++) rank(pilot, i % 4, endings[i], 3);
    rank(pilot, 0, 35, 1); rank(pilot, 1, 47, 2);       /* neighbours of an ending do not count */
    seal(pilot, PILOT_SIZE);
    assert(!card_has_every_ending(file));              /* four of five */
    rank(pilot, 3, 48, 1); seal(pilot, PILOT_SIZE);
    assert(card_has_every_ending(file));               /* all five, on different difficulties */
    pilot[600] ^= 1;
    assert(!card_has_every_ending(file));              /* a bad checksum */
    seal(pilot, PILOT_SIZE); header[8] = 1; seal(header, 128);
    assert(!card_has_every_ending(file));              /* that pilot slot is not in use */
    header[8] = 2; seal(header, 128); put32(header + 4, 0);
    assert(!card_has_every_ending(file));              /* not the game's save */
    assert(!card_has_every_ending(NULL));
}
""")


if __name__ == "__main__":
    main()
