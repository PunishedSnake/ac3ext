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
    subprocess.run([str(exe)], check=True)


def main():
    cc = shlex.split(os.environ.get("CC", "cc"))
    hooks = source("runtime/src/gpu/gpu_hooks.c")
    native = source("runtime/src/gs/gs_native.c")
    gpu = source("runtime/src/gpu.c")
    expire = next(line for line in gpu.splitlines() if "!--s_np[k].lists" in line)
    include = "#include <stdint.h>\n#include <assert.h>\n#include <stdlib.h>\n#include <string.h>\n"
    with tempfile.TemporaryDirectory() as tmp:
        run(cc, tmp, "poly_pool", include + r"""
#define ZONE(x) ((void)0)
#define rt_fatal(...) abort()
typedef struct { uint8_t n,frac[4],fvalid,fade,band; uint32_t w[12]; int32_t depth; uint16_t vz[4],next; } NativePoly;
typedef struct { int n; } VutMaterials;
typedef int VutQuad;
typedef int RasterState;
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
static void state_forget(void) {}
static void readback_rect(int k, int x, int y, int w, int h)
{
    assert(w > 0 && w <= 128 && h > 0 && h <= 64);
    ++transfers;
    last_width = w;
}
""" + region(display, "static int readback_tile(", "/* Bring the EE copy") + r"""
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
}
""")

        spu = source("game/platform/ps2/spu2.c")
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


if __name__ == "__main__":
    main()
