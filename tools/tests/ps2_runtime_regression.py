"""Host regressions for the PS2 rendering/audio helpers, without retail DMA."""
import os
from pathlib import Path
import shlex
import sys
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def source(path):
    text = (ROOT / path).read_text(encoding="utf-8")
    return text.replace(" AC3_HOT_INIT", "").replace(" AC3_HOT", "")   # (ac3/scratchpad.h: where, not what)


def region(text, start, end):
    return text[text.index(start):text.index(end, text.index(start))]


def run(cc, directory, name, body, libs=()):
    c = Path(directory) / (name + ".c")
    exe = Path(directory) / name
    c.write_text(body, encoding="utf-8")
    subprocess.run(cc + ["-std=c11", "-Werror=implicit-function-declaration", "-O2", str(c), "-o", str(exe)] + list(libs), check=True)
    subprocess.run([str(exe)], check=True, timeout=30, cwd=directory if name == "folder_commit" else None)


def check_batch_harness():
    """The harness's own tests (harness/test_render_ab.py)."""
    subprocess.run([sys.executable, str(ROOT / "tools/tests/harness/test_render_ab.py")], check=True, stderr=subprocess.DEVNULL)


def pool_host(*, disc=False):
    """Compile the EE allocator against a configurable maximum host block."""
    body = source("game/platform/ps2/emotion_pool.c")
    body = body.replace('#include "ac3/emotion_pool.h"', source("game/include/ac3/emotion_pool.h"))
    body = body.replace('#include <malloc.h>', r"""
static uint32_t max_block=UINT32_MAX;
static void *test_aligned(size_t alignment, size_t bytes) {
    return bytes > max_block ? NULL : aligned_alloc(alignment,(bytes+alignment-1)&~(alignment-1));
}
#define memalign test_aligned
""")
    body += "\n#undef memalign\n"
    if not disc:
        body += "uint32_t disc_trim_record(void) {return 0;}\n"
    return body + "uint32_t texpack_trim_one(void) {return 0;}\n"


def check_trials(cc, tmp, include):
    from harness.emotion_trace import pictures, misses, audit, mission_pictures
    run(cc, tmp, "trials", include + pool_host() + r"""
#include <stdio.h>
#define rt_log printf
""" + source("runtime/src/gs/gs_clock.h") + source("game/include/ac3/far_vu.h")
        + source("runtime/src/gs/gs_terrain_demand.h") + source("runtime/src/gs/gs_trace.h")
        + source("game/logic/ports/exe_a/terrain_rows.h") + r"""
int main(void) {
    ep_service(8000000,10000000); assert(!victims.pixels);          /* (nobody asked for a tile) */
    ep_service(8000000,10000000); ep_victim_read(); ep_service(8000000,10000000);
    assert(victims.pixels && ep_stats.victim_loans==1);
    static unsigned char pixels[TILE_BYTES], copy[TILE_BYTES];
    for (unsigned j=0; j<32; ++j) {
        memset(pixels,j+1,sizeof pixels);
        ep_victim_save(5+j%11+16*(j/11),7,pixels,127);
    }
    ep_victim_save(99,7,pixels,5); /* framebuffer */
    ep_victim_save(100,7,pixels,5);
    ep_victim_save(101,7,pixels,5); /* don't evict the incoming tile */
    assert(ep_stats.victim_saves==33 && ep_victim_take(5,7,copy));
    for (unsigned j=0;j<TILE_BYTES;++j) assert(copy[j]==1);
    assert(!ep_victim_take(5,7,copy) && !ep_victim_take(6,7,copy));
    assert(!ep_victim_take(7,8,copy) && !ep_victim_take(7,7,copy));
    ep_victim_drop(8); assert(!ep_victim_take(8,7,copy));
    ep_victim_reset(); assert(!ep_victim_take(9,7,copy));
    ep_victim_save(5,7,pixels,6); ep_victim_flight(); assert(!ep_victim_take(5,7,copy));
    ep_service(8000000,10000000); assert(!victims.pixels && ep_stats.victim_frees==1);
    ep_service(8000000,10000000); ep_victim_read(); ep_service(8000000,10000000);
    assert(victims.pixels);
    ep_service(5,100); assert(!victims.pixels && !ep_stats.bytes && !ep_stats.bad);
    ep_service(8000000,10000000);
    for (unsigned limit=8;limit<=32;limit*=2) {
        ep_victim_read();
        ep_service(2500000+4096+limit*TILE_BYTES,10000000);
        assert(ep_stats.victim_limit==limit);
        for (unsigned j=0;j<40;j++) ep_victim_save(5+j%11+16*(j/11),7,pixels,127);
        for (unsigned j=0;j<128;j++) assert(victims.slot[j]<=limit);
        for (int j=0;j<4;j++) ep_service(8000000,10000000);
        assert(!victims.pixels && !ep_stats.victim_limit && !ep_stats.bad);
    }
    assert(ep_stats.victim_idle==3);
    s_clock.flips=1; s_clock.release=45000; s_clock.done=46000; s_clock.seq=17; s_clock.serial=1;
    clock_wait(17,1,0,0,0,46100);
    clock_wait(18,1,0,0,100,46100); /* wrong sequence */
    clock_wait(17,1,0,1,0,46100);   /* no release */
    clock_wait(17,0,1,1,0,46100);   /* stale stamp */
    assert(ep_stats.released==2 && ep_stats.gate_slices==2 && ep_stats.dma_stamps==1);
    assert(ep_stats.dma_peak==1000 && ep_stats.resume_peak==100);
    s_clock.done=9; s_clock.serial++;
    clock_wait(17,0,1,1,UINT32_MAX-10,30);
    assert(ep_stats.dma_stamps==2);

    static uint16_t grid[256*256];
    cluster_begin(grid,1,1,1,0);
    assert(!cluster_row(255));
    grid[65535]=5; grid[255*256]=1;
    cluster_begin(grid,1,2,1,0);
    assert(cluster_row(255)==0x80000001u && !cluster_row(0));
    grid[65535]=0; cluster_begin(grid,2,2,1,0);
    assert(cluster_row(255)==1);
    grid[65535]=5; cluster_begin(grid,2,2,1,1);
    assert(cluster_row(255)==0x80000001u);

    uint32_t v[5]={0};
    assert(trace_key(64,256,-1,v)==0 && trace_key(64,256,-1,v)==0);
    trace_event(0,2,7); trace_event(0,0,7);
    v[4]=1; assert(trace_key(64,256,-1,v)==1);
    trace_event(1,4,-1); trace_event(1,7,-1); trace_event(0,10,-1);
    demand_request(3); demand_request(40); assert(s_demand.requests==8);
    trace_finish(70); demand_finish(); assert(!trace_active() && s_demand.previous==8 && !s_demand.requests);
    gsb_trace_report(); assert(trace_active());
    for (int i=0;i<17;++i) trace_event(trace_key(i,0,0,v),1,0);
    assert(s_mip_trace.lost==1);
    for (int i=0;i<241;++i) trace_event(0,0,0);
    assert(s_mip_trace.lost==2 && s_mip_trace.count==256);
}
""")
    raw = subprocess.check_output([str(Path(tmp)/"trials")], text=True)
    [(frame, events)] = pictures(raw.splitlines())
    assert frame == 70 and events[0][0] != events[2][0]
    assert audit(events)["version_changes"]==1 and audit(events)["built_bytes"]==10752
    lines=["renderer mission id 8, aircraft 26", *raw.splitlines(), "renderer mission id 6, aircraft 26", *raw.splitlines()]
    samples=mission_pictures(lines,8)
    assert samples==[(frame,events)]
    assert [r for k,r,s in events] == ["built","memo","pressure","repeat_pressure","early"]
    for bad in (raw.replace("lost 0","lost 1"), raw.replace("te 0","te 2"),
                raw.replace("tk 0","tk 2"), raw.split("trace end")[0], raw.replace("0207","02FF")):
        try:
            list(pictures(bad.splitlines()))
        except ValueError:
            continue
        raise AssertionError("accepted corrupt trace")
    assert [misses(list("AABACBA"),2,p) for p in ("lru","lfu","future")] == [5,4,4]


def check_heartbeat(cc, tmp):
    # Exercise the actual logger with memory sinks. No host paths or serial hardware.
    pre = r"""
#include <assert.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
static char serial[65536], disk[65536];
static unsigned ns, nd, calls, sends;
static void sio_putsn(const char *s) {
    unsigned n = (unsigned)strlen(s);
    assert(ns+n < sizeof serial && n <= 511);
    memcpy(serial+ns,s,n); ns+=n; ++sends;
}
static uint32_t prof_now(void) { static uint32_t now; return now+=295; }
static void hw_max(uint32_t *p, uint32_t t) { if (*p<t) *p=t; }
""" + source("game/platform/ps2/heartbeat.h")
    glue = source("game/platform/ps2/glue.c")
    body = region(glue, "#define LOG_FILE ", "static void log_file_write(") + r"""
static void log_file_write(const char *s, unsigned n) {
    assert(nd+n < sizeof disk);
    memcpy(disk+nd,s,n); nd+=n; ++calls;
}
""" + region(glue, "#ifdef AC3_PACED_LOG", "void rt_fatal(")
    run(cc, tmp, "heartbeat", pre + body + r"""
static void urgent(const char *fmt, ...) {
    va_list ap; va_start(ap,fmt); log_line("FATAL: ",fmt,ap); va_end(ap);
}
int main(void) {
    char expected[20000]; unsigned n=0;
    log_file_state=1;
    rt_log("boot\n");
    assert(calls==1 && sends==1 && !strcmp(serial,"boot\n"));
    ns=nd=calls=sends=0;
    heartbeat_begin();
    for (int i=0;i<86;i++) {
        n+=sprintf(expected+n,"line %d %075d\n",i,i);
        rt_log("line %d %075d\n",i,i);
    }
    n+=sprintf(expected+n,"%0510d\n",1);
    rt_log("%0510d\n",1);
    heartbeat_tick();
    heartbeat_end();
    assert(!calls && !sends && !report.dropped);
    n+=sprintf(expected+n,"heartbeat previous bytes/chunks 0/0 build/peak send us 0/0 dropped total 0\n");
    heartbeat_tick();
    rt_log("later\n");
    n+=sprintf(expected+n,"later\n");
    for (unsigned i=0;i<150;i++) {
        unsigned was=calls;
        heartbeat_tick();
        assert(calls<=was+1 && sends==calls);
    }
    assert(ns==n && nd==n && !memcmp(serial,expected,n) && !memcmp(disk,expected,n));
    assert(report.chunks==calls && report.bytes==n && report.peak==295 && report.build==295);
    /* A full queue discards whole lines. Reclaim a consumed prefix before dropping. */
    heartbeat_begin();
    for (unsigned i=0;i<REPORT_CAP/128;i++) rt_log("%0127d\n",1);
    rt_log("overflow\n");
    assert(report.dropped==1 && report.end==REPORT_CAP);
    heartbeat_end();
    assert(report.dropped==2);
    heartbeat_tick();
    rt_log("%0127d\n",2);
    assert(!report.first && report.end==REPORT_CAP && report.dropped==2);
    unsigned before=nd;
    urgent("test\n");
    assert(nd==before+12 && !memcmp(disk+before,"FATAL: test\n",12));
    log_file_state=-1;
    while (report.end) heartbeat_tick();
    assert(nd==before+12 && ns==nd+REPORT_CAP);
}
""")
    # Run the real boot and append paths against a failing device.
    device = r"""
static int failure, opens, closes, writes, reads;
int storage_read_only(void) { return failure==1; }
FILE *storage_open_mode(const char *file, const char *mode) {
    (void)file;
    if (*mode=='r') { ++reads; return NULL; }
    ++opens;
    return failure==2 || (failure==5 && opens==2) ? NULL : stdout;
}
static size_t test_write(const void *p,size_t width,size_t n,FILE *f) {
    (void)p; (void)width; (void)f; ++writes;
    return failure==3 || (failure==6 && opens==2) || (failure==8 && writes==2) ? n-1 : n;
}
static int test_close(FILE *f) {
    (void)f; ++closes;
    return failure==4 || (failure==7 && opens==2) ? -1 : 0;
}
#define fwrite test_write
#define fclose test_close
""" + region(glue, "#define LOG_FILE ", "void rt_fatal(") + r"""
int main(void) {
#ifdef AC3_NO_LOG
    log_file_start(); rt_log("ignored"); assert(!reads && !opens && !sends);
#else
    for (failure=1;failure<=8;failure++) {
        ns=sends=opens=closes=writes=reads=0;
        log_file_state=LOG_EARLY; log_early_used=0; memset(&report,0,sizeof report);
        rt_log("early"); log_file_start();
        if (failure>=5 && failure<=7) {
            assert(rt_logging());
            heartbeat_begin(); rt_log("%0400d",1); rt_log("tail"); heartbeat_end();
            heartbeat_tick();
        }
        assert(!rt_logging() && !log_busy);
        if (failure<=4 || failure==8) assert(!sends);
        assert(opens==closes+(failure==2 || failure==5));
        int was=opens, serial_before=sends;
        log_file_start(); rt_log("again"); heartbeat_begin(); rt_log("report");
        heartbeat_end(); heartbeat_tick();
        assert(!report.end && !report.collecting && opens==was && sends==serial_before);
    }
#endif
}
"""
    run(cc,tmp,"log_failure",pre + device)
    run(cc,tmp,"log_console","#define AC3_NO_LOG\n" + pre + device)
    for mode in ("AC3_NO_LOG", "AC3_SYNC_LOG", "AC3_SCRIPTED", "AC3_TEST_SCRIPT"):
        run(cc, tmp, "heartbeat_" + mode, "#define " + mode + "\n" + pre + body + r"""
int main(void) {
    log_file_state=1;
    heartbeat_begin(); rt_log("line\n"); heartbeat_end();
#ifdef AC3_NO_LOG
    assert(!sends && !calls);
#else
    assert(sends==1 && calls==1);
#endif
    heartbeat_tick();
}
""")


def main():
    check_batch_harness()
    cc = shlex.split(os.environ.get("CC", "cc"))
    hooks = source("runtime/src/gpu/gpu_hooks.c")
    native = source("runtime/src/gs/gs_native.c")
    gpu = source("runtime/src/gpu.c")
    expire = next(line for line in hooks.splitlines() if "!--s_np[k].lists" in line)
    include = "#include <stdint.h>\n#include <assert.h>\n#include <stdlib.h>\n#include <string.h>\n"
    # maps of our own (docs/MAP_FORMAT.md): no page of theirs here, the disc's tile numbers
    include += '#include "' + (ROOT / "runtime/include/tile_pages.h").as_posix() + '"\n#define MAP_TILES 2048\n' + \
               "static uint32_t g_tile_mask = 511;\nTilePages g_tile_pages;\n"
    # EDGE SMOOTHING's notes of who reads and overwrites GS memory (gs_core.c): flight_passes.py tests them
    include += ("#define world_reuses(...) ((void)0)\n#define world_spoilt(...) ((void)0)\n"
                "#define world_reads_image(...) ((void)0)\n#define world_writes_image(...) ((void)0)\n"
                "#define world_reads_fog(...) ((void)0)\n#define world_loads_fog(...) ((void)0)\n"
                "#define draw_begin() ((void)0)\n")
    # ... and the screen's bands (gs_bands.h)
    bands = ("#include <math.h>\n#include \"" + (ROOT / "game/include/ac3/far_vu.h").as_posix() + "\"\n"
             + region(source("runtime/src/gs/gs_vu1.c"), "#define VU_PLACES", "\n") + "\n"
             + "static int s_kept, s_sfy = 65536;\nstatic inline int world_kept(void) { return s_kept; }\n"
             + "static struct { int t, bands, rows, y0, turns; } s_world;\nstatic struct { int y; } s_hr[2];\n"
             + source("runtime/src/gs/gs_bands.h"))
    with tempfile.TemporaryDirectory() as tmp:
        check_heartbeat(cc, tmp)
        check_trials(cc, tmp, include)
        if sys.platform.startswith("linux"):
            exe = Path(tmp) / "render_list"
            subprocess.run(cc + ["-std=gnu11", "-O2", "-fno-strict-aliasing", "-ffunction-sections",
                "-fdata-sections", "-DAC3_NATIVE_PS2", "-Igame", "-Igame/include", "-Iruntime/include",
                "tools/tests/render_list.c", "game/core/mem.c",
                "game/platform/ps2/gpu.c",
                "-Wl,--gc-sections", "-lm", "-o", str(exe)],cwd=ROOT,check=True)
            subprocess.run([str(exe)],check=True,timeout=120)
            # New Game's format and the one after a mission, down to cards in memory. What these files
            # have beside that is neither linked nor called.
            (Path(tmp) / "libmc.h").write_text("")
            exe = Path(tmp) / "card_format"
            subprocess.run(cc + ["-std=gnu11", "-O1", "-w", "-Werror=implicit-function-declaration", "-fno-strict-aliasing",
                "-ffunction-sections", "-fdata-sections", "-Igame", "-Igame/include", "-Iruntime/include", "-I" + tmp,
                "tools/tests/card_format.c", "game/core/mem.c", "game/core/state.c", "game/platform/machine.c"]
                + ["game/logic/" + f for f in ("title.c", "title_new.c", "title_accounts.c", "ports/lib/libcard.c",
                   "ports/o2_b/pilots.c", "ports/o2_b/card_poll.c", "ports/o2_b/pilot_init.c")]
                + ["-Wl,--gc-sections,--unresolved-symbols=ignore-in-object-files", "-no-pie", "-lm", "-o", str(exe)],
                cwd=ROOT, check=True)
            subprocess.run([str(exe)], check=True, timeout=60)
        # what is nearer is in front: over all depths, and an
        # aircraft before the ground under it where the ground's polygon passes the camera's feet
        core = source("runtime/src/gs/gs_core.c")
        # Run the actual line emitter. Capture its GS depth mode and XYZ2 writes.
        run(cc, tmp, "trail_depth", include + r"""
#include "ac3/gs_rec.h"
#define ZS_STANDS 16
#define AC3_NATIVE_PS2
static struct { unsigned trail_lines[3]; } hw_stats;
typedef struct { int off_x, off_y; } RasterState;
typedef struct { int flags[10], dither_ok; } PrimState;
static int mode, n, s_world_z=1, s_hr_draw, clip;
static uint32_t sent[2];
#define z_apply(x) (mode=(x))
#define sx11(x) ((int16_t)(x))
#define dither_now() 0
#define squeeze_begin(...)
#define apply_state(...)
#define mark_drawn(...)
#define state_note(...)
#define state_again(...) 1
#define past_reach(...) clip
#define txx_far(x) ((x)-16384)
#define txy_far(x) (x)
#define txx(x) (x)
#define txy(x) (x)
#define sqx(x) (x)
#define sqy(x) (x)
enum { GS_REG_PRIM, GS_REG_RGBAQ, GS_REG_XYZ2 };
#define prim_bits(...) 0
#define GS_SET_XYZ(x,y,z) (z)
#define GS_SET_RGBAQ(...) 0
#define ad(r,v) do { if ((r)==GS_REG_XYZ2) { assert(n<2); sent[n++]=(v); } } while(0)
""" + region(source("runtime/src/gs/gs_depth.h"), "#define Z_MEET", "/* Clip the same Z plane")
    + region(source("runtime/src/gs/gs_cut.c"), "#define CUT_LOW", "/* A corner:")
    + region(source("runtime/src/gs/gs_prims2d.c"), "void gsb_line(RasterState *rs", "/* GP0 02h:") + r"""
static void check(GsLine *l, int expected, uint32_t a, uint32_t b) {
    RasterState rs = {0};
    n=0; mode=-1;
    gsb_line(&rs,l);
    assert(n==2 && mode==expected && sent[0]==a && sent[1]==b);
}
int main(void) {
    GsLine l={.op=0x52, .trail=1, .xy={0,2}, .z={8192,12288}, .zs={2,1}};
    uint32_t a=zval_sz(2048), b=zval_sz(6144);
    check(&l,2,a,b);
    clip=1; check(&l,2,(a+b)/2,b); clip=0;
    s_world_z=0; check(&l,0,0,0); s_world_z=1;
    l.trail=0; check(&l,0,0,0); l.trail=1;
    l.z[1]=0; check(&l,0,0,0);
    assert(hw_stats.trail_lines[0]==2 && hw_stats.trail_lines[1]==2);
}
""", ["-I" + str(ROOT/"game/include")])
        run(cc, tmp, "depth_rule", include + r"""
#include <math.h>
#define ZS_STANDS 16
static uint32_t s_z_plus;
""" + region(source("runtime/src/gs/gs_depth.h"), "#define Z_MEET", "/* Clip the same Z plane") + r"""
int main(void) {
    {
        uint32_t last = ~0u;
        for (float sz = 1; sz < 262144; sz += sz < 4096 ? 0.25f : 1) {
            const uint32_t z = zval_sz(sz);
            assert(z <= last && z >= 1 && z <= 65535);
            last = z;
        }
        /* two surfaces of the player's aircraft a twentieth of a unit apart; a tenth of a percent at the far tiles */
        for (float sz = 60; sz < 140; sz += 0.37f) assert(zval_sz(sz) > zval_sz(sz + 0.05f));
        for (float sz = 2048; sz < 60000; sz *= 1.1f) assert(zval_sz(sz) > zval_sz(sz * 1.001f));
        /* what stands on the ground wins over a face of its tile in the same place (a carrier's deck), and over nothing
         * that is more than a hundredth nearer */
        for (uint32_t vz = 40; vz < 60000; vz += 1 + vz / 50) {
            assert(zval_model(vz, 1) == zval_sz((float)vz / 2) && zval_model(vz, 16) >= zval_sz((float)vz) + 2 + (vz < 48));
            assert(zval_model(vz, 16) <= zval_sz((float)vz * 0.985f - 2) + 1);
        }
        /* level ground h below the camera, a polygon from (nearly) the camera's feet to far ahead: at every line
         * of the screen the GS mixes the ends' depths; an aircraft nearer than the ground there wins */
        for (float h = 20; h < 400; h *= 1.3f)
            for (float near = 5; near < 200; near *= 1.7f) {
                const float far = 9000, y0 = h / near, y1 = h / far;
                const float ground = Z_GROUND, z0 = fminf(zval_sz(near), ground), z1 = zval_sz(far);
                for (int i = 0; i <= 100; ++i) {
                    const float y = y0 + (y1 - y0) * i / 100, mixed = z0 + (z1 - z0) * i / 100, there = h / y;
                    if (there > Z_FRONT * 1.02f) assert(zval_sz(there * 0.98f) > mixed);
                }
            }
    }
}
""", ["-lm"])
        tris = source("runtime/src/gs/gs_vu1.c")
        run(cc, tmp, "vu_model", include + r"""
#define VU_BATCH_MAX 144
typedef struct { uint8_t fvalid,frac[4]; uint16_t vz[4]; uint8_t zs; } NativePoly;
static const float k_zshift[16]={1,0.5f};
static unsigned zval_sz(float z) { return (unsigned)z*251; }
static unsigned zval_model(unsigned z, unsigned zs) { return zval_sz((float)z*k_zshift[zs&15]); }
static int s_vb_n, flush;
static uint64_t s_vb_prim;
static float s_vb_zmul,s_vb_half,s_vb_su,s_vb_sv;
static uint32_t s_vc[144],s_vxy[144],s_vuv[144],s_vex[288];
static void gsb_vu_open(uint64_t p,float m,float a,float su,float sv){++flush;s_vb_n=0;}
""" + region(tris,"static inline int gsb_vu_reserve","/* a microprogram into") + r"""
int main(void){
    for(int count=0;count<=144;count++)for(int n=3;n<=6;n++){
        s_vb_n=count;flush=0;
        int first=gsb_vu_reserve(n);
        assert(flush==(count+n>144) && first==(flush?0:count) && s_vb_n==first+n);
    }
    for(int strip=0;strip<2;strip++){
        NativePoly np={15,{17,34,51,68},{1,200,600,65535}};
        int x[]={1,2,3,4},y[]={-4,-3,-2,-1};
        uint32_t cmd[]={0x3c000010,0,1,17,0,2,18,0,3,19,0,4};
        s_vb_n=0;
        for(int p=0;p<1000;p++){
            int n=3+(p%3!=0), len=strip?n:(n==4?6:3);
            int start=s_vb_n+len>144?0:s_vb_n;
            gsb_vu_polygon(n,strip,cmd,3,0,1,1,x,y,&np,1,1,NULL);
            assert(s_vb_n==start+len);
            int triangles=0;
            for(int i=start;i<s_vb_n;i++){
                int adc=s_vex[2*i+1]>>31;
                if(strip?adc:(i-start)%3!=2)continue;
                assert(i>=start+2 && triangles<n-2);
                for(int k=0;k<3;k++){
                    int v=k+triangles,j=i-2+k;
                    assert((s_vxy[j]&65535)==x[v] && (int16_t)(s_vxy[j]>>16)==y[v]);
                    assert((s_vuv[j]&65535)==v+1 && (s_vex[2*j]&65535)==np.vz[v]);
                    assert((s_vc[j]&0xffffff)==16+v && s_vc[j]>>24==128);
                }
                triangles++;
            }
            assert(triangles==n-2);
        }
    }
    for(unsigned z=0;z<0x1000000;z+=251){
        unsigned f=z&255,d=(z^177)&65535;
        gsb_vu_vertex(143,123,456,0xabcd8123,d,z,128,f,z&1);
        gsb_vu_repeat(7,143);
        unsigned uv=s_vuv[7],ex=s_vex[14];
        assert((uv&65535)==0x8123 && (ex&65535)==d && s_vc[7]==0x8000007bu && s_vxy[7]==456);
        assert(((ex>>16)*256+((uv>>16)&255))==z);
        assert((uv>>24)==(f&15) && s_vex[15]==(((z&1)<<31)|(f>>4)));
    }
}
""")
        cache = source("runtime/src/gs/gs_texcache.c")
        run(cc, tmp, "pages", include + region(cache, "static inline int page_indexable", "\n}") + "\n}\n" + r"""
int main(void){
    for(int y=-1;y<513;++y)for(int x=-1;x<1025;++x)
        assert(page_indexable(x,y,0)==(x>=0 && x<1024 && x%64==0 && (y==0 || y==256)));
    assert(!page_indexable(0,0,-1) && !page_indexable(0,0,4));
}
""")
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
        run(cc, tmp, "cold_images", include + source("game/include/ac3/bit_scan.h") + "\n"
            + region(pack, "typedef struct {", "/* what texpack_lookup")
            + region(pack, "#define LIVE_N", "static inline uint32_t dims_slot")
            + region(pack, "static uint32_t s_resident", "/* Several LoadImages")
            + r"""
int main(void) {
    TexRec rec[2] = {{.size=16}, {.size=32}};
    uint16_t *px[] = {malloc(16),malloc(32)};
    s_rec=rec; s_rep_px=px; s_nrec=2; s_rep_bytes=48;
    s_resident[0]=3; s_nlive=2; s_live[0].rec=s_live[1].rec=1;
    assert(texpack_trim_cold() && !px[0] && px[1] && s_rep_bytes==32 && s_ver==1);
    assert(!texpack_trim_cold() && !texpack_trim_one() && s_ver==1);
    px[0]=malloc(16); s_resident[0]|=1; s_rep_bytes+=16;
    assert(texpack_trim_one()==16 && !px[0] && px[1] && s_ver==2 && s_rep_bytes==32);
    s_nlive=0; assert(texpack_trim_cold() && !px[1] && !s_resident[0] && !s_rep_bytes);
}
""")
        run(cc, tmp, "poly_pool", include + source("game/include/ac3/layers.h") + "\n" + source("game/include/ac3/bit_scan.h") + "\n" + r"""
#define ZONE(x) ((void)0)
#define DBG_TRACE(...) ((void)0)
#define rt_fatal(...) abort()
#define rt_log(...) ((void)0)
typedef struct { uint32_t w[12]; uint16_t vz[4]; uint8_t frac[4]; uint16_t next; uint8_t fvalid, zs; } __attribute__((aligned(64))) NativePoly;
typedef struct { int mask_set, mask_check; } RasterState;
static RasterState s_rs;
static int s_world_z;
#define WALK_TRACE(...) ((void)0)
/* (what the entry or the aircraft's table holds, gpu/draw_list.c) */
static uint16_t item_polys, *entry_item, *table_node;
static uint16_t *dl_polys(uint32_t ot, uint32_t slot) { return entry_item; }
static uint16_t *dl_table_polys(uint32_t node) { return table_node; }
static void dl_slot_used(uint32_t ot, uint32_t slot) {}
"""
        + region(hooks, "#define NP_INITIAL", "static void native_node(")
        + region(native, "static void native_draw_list(", "static void native_draw_list_body(")
        + "static void tick(void) { " + expire + " }\n" + r"""
static int emitted;
static void native_draw_list(RasterState *rs, const NativePoly *pool, const NativePoly **list, int count, uint8_t *done)
{
    for (int i = 0; i < count; i++) { done[list[i] - pool] = 1; emitted++; }
}
int main(void)
{
    NativePoly ab[4]={0};
    const NativePoly *pairs[]={ab,ab+1,ab+2,ab+3};
    for (int i=0;i<4;i++) {
        ab[i].w[0]=0x2c000000;
        for(int k=0;k<4;k++) ab[i].vz[k]=100;
        ab[i].w[2]=(i&1)<<16;
    }
    native_pair_palettes(pairs,4);
    assert(pairs[1]==ab+1);
    for(int k=1;k<8;k+=2) ab[2].w[k]=24;
    for(int k=0;k<4;k++) ab[k].w[4]=0x100u<<16;
    native_pair_palettes(pairs,4);
    assert(pairs[1]==ab+1 && pairs[2]==ab+2);
    for(int k=0;k<4;k++) ab[k].w[4]=0;
    for(int i=1;i<=2;i++) for(int k=0;k<4;k++) {
        ab[i].vz[k]=0;
        native_pair_palettes(pairs,4);
        assert(pairs[1]==ab+1 && pairs[2]==ab+2);
        ab[i].vz[k]=100;
    }
    native_pair_palettes(pairs,4);
    assert(pairs[1]==ab+2 && pairs[2]==ab+1);
    pairs[1]=ab+1; pairs[2]=ab+2;
    ab[3].w[2]=2u<<16;
    native_pair_palettes(pairs,4);
    assert(pairs[1]==ab+2);
    pairs[1]=ab+1; pairs[2]=ab+2;
    ab[3].w[2]=0;
    native_pair_palettes(pairs,4);
    assert(pairs[1]==ab+1);
    NativePoly run[5]={0};
    const NativePoly *order[5];
    for(int i=0;i<5;i++){
        order[i]=run+i;
        run[i].w[0]=0x34000000;
        for(int k=0;k<3;k++) run[i].vz[k]=100;
        run[i].w[2]=(i==3?0:i)<<16;
        for(int k=1;k<=7;k+=3)run[i].w[k]=i*12;
    }
    run[1].w[1]=36;
    native_pair_palettes(order,5);
    assert(order[1]==run+1);
    run[1].w[1]=12;
    native_pair_palettes(order,5);
    assert(order[1]==run+3 && order[2]==run+1 && order[3]==run+2);
    uint32_t w[12] = {0};
    uint16_t frac[4] = {0};
    NativePool *p = &s_np[0];
    display_native_poly(0x1000, 42, w, 12, frac, 0, 0);
    gsb_native_polys(&s_rs, p->p, p->head[42], p->done);
    assert(emitted == 1);
    p->head[42] = 0;
    p->drawn = 1;
    display_native_poly(0x2000, 42, w, 12, frac, 0, 0);
    tick(); tick(); tick();
    assert(p->count == 0);
    display_native_poly(0x3000, 42, w, 12, frac, 0, 0);
    gsb_native_polys(&s_rs, p->p, p->head[42], p->done);
    assert(emitted == 2);
    /* an entry with an item already: before that */
    entry_item = &item_polys;
    display_native_poly(0x3000, 43, w, 12, frac, 0, 0);
    assert(p->head[43] == 0 && item_polys && !((uintptr_t)p->p & 63));
    gsb_native_polys(&s_rs, p->p, item_polys, p->done);
    assert(emitted == 3);
    /* an aircraft's: at its table's node, or, when that has no room, the world's entry */
    uint16_t node_polys = 0;
    table_node = &node_polys;
    display_native_local(0x3000, 44, 0x5000, w, 12, frac, 0, 0);
    display_native_local(0x3000, 44, 0x5000, w, 12, frac, 0, 0);
    assert(!p->head[44] && node_polys && p->p[node_polys - 1].next == node_polys - 1);
    table_node = 0;
    uint16_t old_head = item_polys;
    display_native_local(0x3000, 44, 0x5000, w, 12, frac, 0, 0);
    assert(!p->head[44] && item_polys != old_head && p->p[item_polys - 1].next == old_head && g_local_fallback == 1);
    entry_item = NULL;
    display_native_local(0x3000, 44, 0x5000, w, 12, frac, 0, 0);
    assert(p->head[44] && p->head[44] != node_polys);
    for (unsigned j = 0; j < 520; j++) {                 /* (a pool emptied for a new picture keeps nothing) */
        p->drawn = 1;
        p = pool_for(0x3000);
        assert(!p->count && !p->head[42] && !p->head[44] && !p->head[4095]);
        display_native_local(0x3000, 42, 0, w, 12, frac, 0, 0);
        native_add(p, 4095, w, 12, frac, 0, 0, &p->head[4095]);
        assert(p->count == 2 && p->head[42] && p->head[4095]);
    }
}
""")

        display = source("game/flow/display.c")
        rep = source("runtime/src/gs/gs_texrep.c")
        run(cc, tmp, "hd_refresh", include
            + region(rep, "typedef struct {", "extern int texpack_has_replacements")
            + r"""
#define TEXC_BLOCK0 1
#define TEXC_SLOTS 10
#define TEXC_SLOT_BLKS 128
#define GS_PSM_4 0
#define ad(a,b) ((void)0)
#define vram_prefetch(...) ((void)0)
#define vram_read(x,y,w,h,p,s) memset(p,0,32768)
static unsigned uploads, ver=1, base=1, ox;
static int s_rep_slots=9;
static uint32_t s_rep_clock;
static struct { int rec,head,span; unsigned used; } s_rep[9];
static unsigned texpack_version(void){ return ver; }
static unsigned page_version(int x,int y,int z){ return base; }
static int texpack_page_images(int x,int y,int x1,int y1,TexRepInfo *out,int n){
    static uint16_t pixels[16];
    *out=(TexRepInfo){.rec=7,.x=ox,.tw=8,.th=2,.pixels=pixels};
    return 1;
}
static void texrep_upload(int a,int b,int c,int y,int w,int h,const uint8_t *p,int bytes){
    assert(w==512 && h==64 && bytes==256);
    ++uploads;
}
""" + rep[rep.index("#define REP_PAGES"):] + r"""
int main(void){
    for(int i=0;i<9;i++) s_rep[i].rec=-1;
    s_rep_batch=1;
    int first=texrep_page(0,0);
    assert(first>0 && uploads==8);
    s_rep_batch=s_rep_clock+1;
    ++ver;
    assert(texrep_page(0,0)==first && uploads==8);
    for(int i=0;i<4;i++) assert(s_rep[i].used>=s_rep_batch);
    s_rep_batch=s_rep_clock+1;
    ++ver; ox=1;
    assert(texrep_page(0,0)==first && uploads==9);
    s_rep_batch=s_rep_clock+1;
    ++base; s_rep[0].rec=-1;
    assert(texrep_page(0,0)>0 && uploads==17);
}
""")
        far = source("runtime/src/gs/gs_vu1_far.c")
        detail = source("runtime/src/gs/gs_detail.c")
        demand = pool_host() + source("game/include/ac3/far_vu.h") + source("runtime/src/gs/gs_terrain_demand.h")
        run(cc, tmp, "detail_state", include + demand + r"""
#include <math.h>
static int s_detail_valid, s_sfy=131072;
""" + region(detail, "static float s_view_h", "/* the level's block")
        + region(detail, "static float s_detail_cut", "/* Context 1 uses")
        + region(far, "static int vuf_neutral", "/* A material's page, levels and level rule") + r"""
int main(void) {
    detail_make();
    assert(s_neutral_level==4);
    assert(detail_lod()==-208 && s_detail_cut==262144.0f);
    gsb_set_view_h(128);
    assert(detail_lod()==-192 && s_detail_cut==131072.0f);
    s_sfy=65536;
    assert(detail_lod()==-176 && s_detail_cut==65536.0f);
    DetailState a={1,2,3,4,5,6};
    assert(detail_changed(a) && !detail_changed(a));
#define CHANGE(member) do { ++a.member; assert(detail_changed(a) && !detail_changed(a)); } while(0)
    CHANGE(offset); CHANGE(frame); CHANGE(scissor); CHANGE(zbuf); CHANGE(block); CHANGE(k);
    s_detail_valid=0;
    assert(detail_changed(a));
    FarVuFrame f={0};
    f.r[2][0]=1;
    float v[8]={0,0,0,1, -3,1,2,1};
    FarVuTile t[2]={{.nv=2,.verts=v,.o={0,0,66000}}, {.nv=2,.verts=v,.o={0,0,65540}}};
    assert(vuf_neutral(&f,t,2,s_detail_cut,0));
    assert(!vuf_neutral(&f,t,2,s_detail_cut,1));
    t[1].packed=1;
    assert(!vuf_neutral(&f,t,2,s_detail_cut,0));
    t[1].packed=0; v[4]=-4;
    assert(!vuf_neutral(&f,t,2,s_detail_cut,0));
}
""", libs=("-lm",))
        run(cc, tmp, "material_reuse", include + r"""
#define VUF_MATS 16
#define VUF_MATQ 8
static int s_far_material_qw;
#define VUF_CONSTS 13
#define VUF_MAT0 13
typedef struct { uint64_t lo, hi; } qword;
""" + region(source("runtime/src/gs/gs_core.c"), "#define VIF_NOP", "#define DMA_TAG")
        + region(far, "static unsigned char s_vuf_last", "static int vuf_neutral") + r"""
int main(void) {
    unsigned char table[2048]={0};
    assert(vuf_material_delta(table,0x8005)==0x8005);
    assert(vuf_material_delta(table,0x8005)==0);
    table[128]^=1;
    assert(vuf_material_delta(table,2)==2);
    assert(vuf_material_delta(table,7)==0);
    table[2047]^=1;
    assert(vuf_material_delta(table,0x8007)==0x8000);
    s_far_material_qw=0;
    assert(vuf_material_delta(table,7)==7);
    assert(vuf_material_delta(table,7)==0);
    /* Replay every mask of the sixteen slots, runs longer than the
       hole before them included. */
    qword original[142], packet[142], vu[141];
    for (int i=0;i<142;++i) original[i]=(qword){i+11,i+21};
    unsigned saved=0;
    {
        const int sparse=1;
        for (unsigned mask=0;mask<65536;++mask) {
            /* Vary one physical qword even while its slot is inactive.
             * Simulate clobbering VU memory between terrain runs. */
            if (sparse) original[14 + mask%128].hi ^= mask;
            if (!sparse || !(mask%257)) {
                s_far_material_qw=0;
                memset(vu,0,sizeof vu);
            }
            memset(packet,0xEE,sizeof packet);
            unsigned writes = sparse ? vuf_material_delta(original+14,mask) : mask;
            assert(!(writes & ~mask));
            int n=vuf_pack(packet,original+1,original+1+VUF_CONSTS,128,writes);
            int full=14+8*__builtin_popcount(writes)+__builtin_popcount(writes & ~(writes<<1) & ~1u);
            assert(n>=14 && n<=full && full<=142);
            saved+=full-n;
            for (int i=0;i<n;) {
                uint32_t cmd=packet[i++].hi>>32;
                unsigned dest=cmd&1023, count=(cmd>>16)&255;
                assert((cmd>>24)==0x6c && dest+count<=141 && i+count<=n);
                memcpy(vu+dest,packet+i,count*sizeof(qword));
                i+=count;
            }
            for (int i=0;i<141;++i) {
                if (i<13 || (mask & (1u<<((i-13)/8))))
                    assert(!memcmp(vu+i,original+1+i,sizeof(qword)));
                else if (!sparse) assert(!vu[i].lo && !vu[i].hi);
            }
        }
    }
    assert(saved);
}
""")
        # Replay the VU1 XY conversion using the actual packet constants.
        # Hold the view-space input fixed to isolate rounding from the division.
        run(cc, tmp, "near_grid", include + source("game/include/ac3/far_vu.h") + r"""
static int s_vuf_near=1, s_vuf_dblk=-1;
#define Z_C 1
#define Z_B 1
#define Z_A 1
#define Z_GROUND 1
#define Z_FAR_F 1
int main(void) {
    FarVuFrame frame={.h=256,.ofx=160,.ofy=120}, *f=&frame;
    struct { int off_x, off_y; } state={-16,240}, *rs=&state;
    float c[13][4]={0};
    for(int wide=0;wide<2;wide++) for(int scale=1;scale<=3;scale++) {
        f->squeeze=wide ? 0.75f : 1.0f;
        int s_sfx=scale<<16, s_sfy=2<<16;
""" + region(far, "    const float sx = (float)s_sfx", "    c[11][0]") + r"""
        for(int i=-65536;i<65536;i++) {
            float v=(float)i/131072.0f;
            int x=(int)(v*c[5][0]+c[5][2]), y=(int)(v*c[5][1]+c[5][3]);
            int vu_x=(int)(x*c[0][3]+c[2][3]), vu_y=(int)(y*c[1][3]+c[10][2]);
            int ee_x=(int)((v*256*f->squeeze+160+2048)*16)-32768;
            int ee_y=(int)((v*256+120+2048)*16)-32768;
            assert(vu_x==16384+(ee_x+16*rs->off_x)*scale);
            assert(vu_y==16384+(ee_y+16*rs->off_y)*2);
        }
    }
}
""")
        run(cc, tmp, "quality", include + source("runtime/src/gs/gs_quality.h") + r"""
/* A machine whose chain takes cost[step] of a field and whose EE is late now and then. */
typedef struct { unsigned at[3], late, down, up; } Seen;
static Seen fly(Quality *q, int wish, const double cost[3], int fields, int pictures, int ee_late_every) {
    Seen s = {{0}};
    for (int i = 1; i <= pictures; ++i) {
        const int n = quality_samples(q, wish), step = n == 4 ? 2 : n == 2;
        const double c = cost[step];
        const int late = c > fields || (ee_late_every && i % ee_late_every == 0);
        ++s.at[step]; s.late += late;
        const int did = quality_shown(q, wish, (uint32_t)(c * QUALITY_FIELD), fields, late);
        s.down += did < 0; s.up += did > 0;
    }
    return s;
}
int main(void) {
    { Quality q = QUALITY_NEW; Seen s = fly(&q, 4, (double[]){.25,.4,.75}, 1, 6000, 0); assert(s.at[2] == 6000 && !s.late); }
    /* the EE is late, the chain has time: nothing is taken away */
    { Quality q = QUALITY_NEW; Seen s = fly(&q, 4, (double[]){.2,.35,.6}, 1, 6000, 7); assert(s.at[2] == 6000 && !s.down); }
    /* four samples are too many, two are not: one late picture, and it stays at two */
    { Quality q = QUALITY_NEW; Seen s = fly(&q, 4, (double[]){.35,.65,1.2}, 1, 6000, 0); assert(s.late == 1 && s.at[1] == 5999 && !s.up); }
    /* ... and even two; the setting is two */
    { Quality q = QUALITY_NEW; Seen s = fly(&q, 2, (double[]){.6,1.1,2.}, 1, 6000, 0); assert(s.late == 1 && s.at[0] == 5999); }
    /* no smoothing asked for */
    { Quality q = QUALITY_NEW; Seen s = fly(&q, 0, (double[]){.5,1.,2.}, 1, 600, 0); assert(s.at[0] == 600 && !s.down); }
    /* out of the city again: back to four within two seconds, and there it stays */
    { Quality q = QUALITY_NEW; fly(&q, 4, (double[]){.6,1.1,2.}, 1, 300, 0); assert(q.step == 0);
      fly(&q, 4, (double[]){.15,.25,.45}, 1, 400, 0); assert(q.step == 2);
      Seen s = fly(&q, 4, (double[]){.15,.25,.45}, 1, 6000, 0); assert(!s.down && s.at[2] == 6000); }
    /* a cost that lies about itself (twice as much is three times as dear): the tries get rare */
    { Quality q = QUALITY_NEW; Seen s = fly(&q, 4, (double[]){.2,.4,1.2}, 1, 20000, 0); assert(s.late < 30 && s.at[1] > 19900); }
    /* at 30 pictures a second there are two fields for each */
    { Quality q = QUALITY_NEW; Seen s = fly(&q, 4, (double[]){.6,1.,1.9}, 2, 6000, 0); assert(s.at[2] == 6000); }
}
""")
        samples = source("runtime/src/gs/gs_samples.c")
        run(cc, tmp, "average", include + r"""
typedef struct { uint64_t lo, hi; } qword;
enum { T_PSM = 2, Z_PSM = 2, ZBUF_FBP = 160, DMA_CNT = 1, DMA_REF = 3, DMA_END = 7, VIF_FLUSH = 0, BANDS = 4, W = 240, T = 80 };
enum { R_OTHER, R_FRAME, R_OFFSET, R_SCISSOR, R_TEX0, R_ALPHA, R_PRIM };
#define GS_REG_FRAME_2 R_FRAME
#define GS_REG_XYOFFSET_2 R_OFFSET
#define GS_REG_SCISSOR_2 R_SCISSOR
#define GS_REG_TEX0_2 R_TEX0
#define GS_REG_ALPHA_2 R_ALPHA
#define GS_REG_PRIM R_PRIM
enum { GS_REG_TEXFLUSH, GS_REG_DTHE = 0, GS_REG_TEXA = 0, GS_REG_ZBUF_2 = 0, GS_REG_TEST_2 = 0, GS_REG_FBA_2 = 0, GS_REG_TEX1_2 = 0, GS_REG_CLAMP_2 = 0,
       GS_REG_PABE = 0, GS_REG_DIMX = 0, GS_REG_RGBAQ = 0, GS_REG_UV = 0, GS_REG_XYZ2 = 0, GS_REG_COLCLAMP = 0, GIF_AD = 14, K_DIMX = 0 };
#define GS_SET_FRAME(page,w,psm,mask) ((uint64_t)(page))
#define GS_SET_XYOFFSET(x,y) ((uint64_t)(x) | (uint64_t)(y) << 32)
#define GS_SET_SCISSOR(x0,x1,y0,y1) ((uint64_t)(y0) | (uint64_t)(y1) << 32)
#define GS_SET_TEX0(block,...) ((uint64_t)(block))
#define GS_SET_ALPHA(a,b,c,d,fix) ((uint64_t)(fix))
#define GS_SET_PRIM(type,i,t,f,blend,...) ((uint64_t)(blend))
#define GS_SET_TEXA(...) 0
#define GS_SET_ZBUF(...) 0
#define GS_SET_TEST(...) 0
#define GS_SET_TEX1(...) 0
#define GS_SET_CLAMP(...) 0
#define GS_SET_DIMX(...) 0
#define GS_SET_RGBAQ(...) 0
#define GS_SET_UV(...) 0
#define GS_SET_XYZ(...) 0
#define GIF_TAG(...) 0
#define DMA_TAG(...) 0
#define VIF_DIRECT(n) (n)
#define UNCACHED(p) (p)
static struct { int samples, direct, turns, rows, bands, x0, x1, y0, y1; } s_world;
static struct { int samples; } s_map = { W };
static int target_fbw(void) { return 10; }
""" + region(samples, "enum { COLUMNS_QW", "/* ---- is there time ---- */") + r"""
/* A row of a buffer: whose it is, and how much of each sample is in it. */
typedef struct { int row; double of[4]; } Row;
static Row w[512], t[512];
static void gs(const volatile qword *q, int n) {
    uint64_t r[7] = {0};
    for (int i = 0; i < n; ++i) {
        if (q[i].hi < 7) r[q[i].hi] = q[i].lo;
        if (q[i].hi != (uint64_t)COLUMNS_QW << 32) continue;
        /* the sprite: texel row 0 at 1024, a row a line. A picture that was drawn
         * is looked at from the page where it begins, not from further down: PCSX2's
         * hardware renderers would show old memory (2 January 2027). */
        assert(r[R_TEX0] == W * 32 || (s_world.turns && r[R_TEX0] == T * 32));
        const Row *const from = r[R_TEX0] == W * 32 ? w : t;
        Row *const d = r[R_FRAME] == W ? w : t;
        assert(r[R_FRAME] == W || r[R_FRAME] == T);
        for (int y = (int)(r[R_SCISSOR] & 2047); y <= (int)(r[R_SCISSOR] >> 32); ++y) {
            const int v = y + (int)(r[R_OFFSET] >> 32) / 16 - 1024;
            const double f = r[R_PRIM] ? (double)r[R_ALPHA] / 128 : 1;
            assert(v >= 0 && v < 512 && (f == 1 || d[y].row == from[v].row));
            d[y].row = from[v].row;
            for (int s = 0; s < 4; ++s) d[y].of[s] = from[v].of[s] * f + d[y].of[s] * (1 - f);
        }
    }
}
int main(void) {
    static volatile qword q[(AVERAGE_QW + 3) & ~3];
    (void)columns_make; (void)s_average; (void)s_columns_made;
    for (int n = 2; n <= 4; n += 2) for (int direct = 0; direct < 2; ++direct) for (int from = 0; from < 3; ++from) {
        static const int k_view[3][2] = { { 0, 479 }, { 256, 479 }, { 240, 479 } };     /* (the last: split screen's lower half) */
        const int rows = 512 / n, y0 = k_view[from][0], y1 = k_view[from][1];
        if (direct && y0 % rows) continue;
        s_world.samples = n; s_world.direct = direct; s_world.rows = rows; s_world.x1 = 639; s_world.y0 = y0; s_world.y1 = y1;
        for (int y = 0; y < 512; ++y) t[y].row = -1;
        for (int b = 0; y0 + b * rows <= y1; ++b) {
            for (int s = 0; s < n; ++s) for (int i = 0; i < rows; ++i) {
                Row r = { i, {0} };
                r.of[s] = 1;
                if (!direct) w[s * rows + i] = r;
                else if (s < n - 1) w[sample_slot(s, b) * rows + i] = r;
                else if (y0 + b * rows + i < 512) t[y0 + b * rows + i] = r;
            }
            const int k = average_make(q, b, T);
            assert(k <= AVERAGE_QW);
            gs(q, k);
            for (int i = 0; i < rows && y0 + b * rows + i <= y1; ++i) {
                const Row *r = &t[y0 + b * rows + i];
                assert(r->row == i);
                for (int s = 0; s < 4; ++s) assert(s < n ? r->of[s] > .7 / n && r->of[s] < 1.3 / n : r->of[s] == 0);
            }
        }
    }
    /* an emulator's: the whole picture a sample at a time, the last of two straight into it */
    s_world.turns = s_world.direct = 1;
    for (int n = 2; n <= 4; n += 2) for (int lower = 0; lower < 2; ++lower) {
        const int y0 = lower ? 240 : 0, y1 = 479;
        s_world.samples = s_world.bands = n; s_world.rows = 512; s_world.y0 = y0; s_world.y1 = y1;
        for (int y = 0; y < 512; ++y) { t[y] = (Row){ y, {0, 0, 0, 9} }; w[y].row = -1; }
        for (int b = 0; b < n; ++b) {
            for (int y = y0; y <= y1; ++y) { Row r = { y, {0} }; r.of[b] = 1; (n == 2 && b ? t : w)[y] = r; }
            const int k = average_make(q, b, T);
            assert(k <= AVERAGE_QW);
            gs(q, k);
        }
        for (int y = 0; y < 480; ++y) for (int s = 0; s < 4; ++s)
            assert(t[y].row == y && (y < y0 ? t[y].of[s] == (s == 3 ? 9 : 0) : s < n ? t[y].of[s] > .7 / n && t[y].of[s] < 1.3 / n : t[y].of[s] == 0));
    }
}
""")
        run(cc, tmp, "palette_blends", include + r"""
static uint16_t vram[512][1024], s_seg_ver[512][64];
static uint32_t s_tile_coarse[128], s_haze_live;
static uint8_t s_tile_gs[128];
static struct { int16_t x, y; uint8_t valid; } s_haze[16];
static int s_fr_any, reads;
static void vram_read(int x, int y, int w, int h, uint16_t *to, int pitch) { (void)h; (void)pitch; ++reads; for (int i = 0; i < w; ++i) to[i] = vram[y][x + i]; }
""" + region(source("runtime/src/gs/gs_vram.c"), "static struct { int16_t x, y; uint16_t seg;", "\nstatic int ") + region(source("runtime/src/gs/gs_vram.c"), "static int palette_blends", "\n}\n") + r"""
}
int main(void) {
    for (int i = 1; i < 16; ++i) vram[259][352 + i] = 0x8000 | i;      /* (entry 0: nothing there) */
    assert(palette_blends(352, 259) && palette_blends(352, 259 + 512) && reads == 1);
    vram[259][357] = 5; ++s_seg_ver[259][352 >> 4];                     /* a colour that is drawn as it is */
    assert(!palette_blends(352, 259) && reads == 2);
    vram[259][357] = 0x8005; ++s_tile_coarse[4 * 16 + 5];
    assert(palette_blends(352, 259) && reads == 3);
    s_tile_gs[4 * 16 + 5] = 1; assert(!palette_blends(352, 259)); s_tile_gs[4 * 16 + 5] = 0;     /* only the GS has it */
    s_haze[1].x = 352; s_haze[1].y = 259; s_haze[1].valid = 1; s_haze_live = 2;
    assert(!palette_blends(352, 259));                                  /* the picture's own colours */
    s_haze_live = 0; assert(palette_blends(320, 260));
    s_fr_any = 1; assert(!palette_blends(320, 260) && palette_blends(320, 330) && !palette_blends(1016, 0));
}
""")
        land = source("game/logic/ports/exe_a/far_mesh.c")
        line = lambda text: next(l for l in land.splitlines() if l.strip().startswith(text)) + "\n"
        run(cc, tmp, "ring_rows", include + r"""
#include <math.h>
/* Each ring of the far land looks at so many rows about the camera. All it has
 * to draw has to be in them, in the picture's corners too and whichever way one
 * looks. They used to end short of it, and a tile or two of sky stood there. */
typedef int32_t s32;
enum { FM_TILE = 2048 };
int main(void) {
    for (int k = 0; k < 4000; ++k) {
        const float tan_x = 0.5f + 0.1f * (float)(k % 6), tan_y = 0.3f + 0.1f * (float)(k % 5), yaw = (float)k * 0.01f, pitch = (float)(k % 90) * 0.0174f;
        const s32 step = 1 << k % 4;
        const float hi_d = 20000.0f + 977.0f * (float)(k % 97);
""" + line("const float corner_far") + line("const s32 reach") + line("const s32 n = reach") + r"""
        for (int c = 0; c < 4; ++c) {
            const float x = c & 1 ? tan_x : -tan_x, y = c & 2 ? tan_y : -tan_y;
            const float ahead = hi_d * (cosf(pitch) - y * sinf(pitch)), side = hi_d * x;
            const float wx = ahead * sinf(yaw) + side * cosf(yaw), wz = ahead * cosf(yaw) - side * sinf(yaw), cells = (float)(n * step * FM_TILE);
            assert(fabsf(wx) < cells && fabsf(wz) < cells);
        }
    }
}
""", ("-lm",))
        run(cc, tmp, "screen_bands", include + bands + r"""
#include <stdio.h>
/* Whatever a box holds, the word for VU1 names the band it is seen in: else it
 * would be missing there. And it is worth asking: most boxes do not reach all. */
static uint32_t seed = 1;
static float any(float lo, float hi) { seed = seed * 1664525u + 1013904223u; return lo + (hi - lo) * (float)(seed >> 8) / 16777216.0f; }
int main(void) {
    BandLines b;
    unsigned asked = 0, less = 0;
    band_view(&b, (const float[3][3]){{1,0,0},{0,1,0},{0,0,1}}, 256, 120, 0, 239);
    assert(band_tile(&b, 0, 5000, -1, 1) == BANDS_ALL);           /* (no bands) */
    s_kept = 1;
    for (int i = 0; i < 60000; ++i) {
        const int n = i & 1 ? 4 : 2, lower = i >> 1 & 1, kind = i % 3;
        s_sfy = i & 4 ? 2 * 65536 : 65536;
        s_world.rows = 512 / n; s_world.y0 = lower ? 120 * (s_sfy >> 16) : 0;
        const int rows = (lower ? 120 : 240) * (s_sfy >> 16);
        s_world.bands = (rows - 1 + s_world.rows) / s_world.rows;
        s_hr[0].y = i & 8 ? 256 : 0;
        const float p = any(-1.5f, 1.5f), l = any(-3.1f, 3.1f), w = any(-3.1f, 3.1f), k = any(0.9f, 1.3f);      /* (the screen's height has a scale of its own) */
        const float cp = cosf(p), sp = sinf(p), cl = cosf(l), sl = sinf(l), cw = cosf(w), sw = sinf(w);
        const float r[3][3] = { { cl * cw + sl * sp * sw, -cl * sw + sl * sp * cw, sl * cp },
                                { k * (cp * sw), k * (cp * cw), k * -sp },
                                { -sl * cw + cl * sp * sw, sl * sw + cl * sp * cw, cl * cp } };
        const float h = any(150, 600), middle = s_hr[0].y + any(60, 180);
        const int view0 = s_hr[0].y + (lower ? 120 : 0), view1 = view0 + (lower ? 119 : 239);
        band_view(&b, r, h, middle, view0, view1);
        int8_t top, foot;
        far_vu_heights(any(0, 1) < 0.05f ? 1e9f : 1000, any(-3000, 200), any(-200, 3000), &top, &foot);
        const float size = any(0, 1) < 0.3f ? 3000 : 30000;
        const int32_t at[3] = { (int32_t)any(-size, size), (int32_t)any(-6000, 6000), (int32_t)any(-size, size) };
        float o[3] = { (float)at[0], (float)at[1], (float)at[2] };
        const int turn = i >> 4 & 1, count = 1 + i % 79;
        const float cell = (float)(256 << (i >> 5 & 3)), a[3] = { turn ? cell : 0, 0, turn ? 0 : cell }, c[3] = { turn ? 0 : -cell, 0, turn ? cell : 0 }, height = any(100, 3000), low = any(-500, height);
        uint32_t bits;
        if (kind == 0) bits = band_ground(&b, at, top, foot);
        else if (kind == 1) bits = band_tile(&b, r[1][0] * o[0] + r[1][1] * o[1] + r[1][2] * o[2], r[2][0] * o[0] + r[2][1] * o[1] + r[2][2] * o[2], top, foot);
        else bits = band_strip(&b, o, a, c, (float)count, -height, low);
        assert(bits == BANDS_ALL || !(bits & ~(((1u << s_world.bands) - 1) << 8)));
        ++asked; less += bits != ((1u << s_world.bands) - 1) << 8 && bits != BANDS_ALL;
        for (int j = 0; j < 40; ++j) {
            float x, y, z;
            if (kind < 2) {
                const float t = any(0, 6.2832f), e = any(0, 1) < 0.5f ? FAR_VU_AROUND : any(0, FAR_VU_AROUND);
                x = o[0] + e * cosf(t); z = o[2] + e * sinf(t); y = o[1] + 64.0f * (top | foot ? any(top, foot) : any(-100, 100));
            } else {
                const float t = any(0, 1), e = any(0, (float)count);
                x = o[0] + t * a[0] + e * c[0]; z = o[2] + t * a[2] + e * c[2]; y = o[1] + any(-height, low);
            }
            const float vy = r[1][0] * x + r[1][1] * y + r[1][2] * z, vz = r[2][0] * x + r[2][1] * y + r[2][2] * z;
            if (vz < 16) continue;
            const float row = (h * vy / vz + middle - s_hr[0].y) * (s_sfy >> 16) - s_world.y0 + any(0, 1);     /* (a sample's place) */
            if (row < 0 || row >= rows) continue;
            assert(bits >> (8 + (int)row / s_world.rows) & 1);
        }
    }
    if (less <= asked / 4) { printf("%u of %u reach less than all\n", less, asked); abort(); }
}
""", libs=["-lm"])
        run(cc, tmp, "overflow_runs", include + bands.replace(source("game/include/ac3/far_vu.h"), "") + r"""
typedef struct { int off_y, clip_y0, clip_y1; } RasterState;
#define AC3_TEST_SCRIPT 1
#define Z_MEET 2048.0f
static int s_vuf_near, batches, total;
""" + region(far, "#define VUF_CONSTS", "void gsb_vu_far(") + r"""
static BandLines s_reach;
static void vuf_batch(RasterState *r, const FarVuFrame *f, const FarVuTile *tiles, int n, const VufRun *run) {
    assert(f->nmat && f->nmat<=FAR_VU_MATS);
    ++batches;
    VufRun own={0};
    for(int i=0;i<n;++i) vuf_tile(&own,&tiles[i]);
    assert(!run || !memcmp(run,&own,sizeof own));
    for(int i=0;i<n;++i) {
        total+=tiles[i].nq;
        const uint32_t *q=tiles[i].quads;
        for(uint32_t k=0;k<tiles[i].nq;++k,q+=FAR_VU_QUAD_WORDS) {
            unsigned id=q[8]&255;
            assert(id<f->nmat && f->mat_key[id]==((q[1]&0xffff0000u)|(q[2]>>16)));
            assert(f->mat_op[id]==((q[4]>>24)&3));
        }
    }
}
""" + far[far.index("/* Extend an existing local table"):] + r"""
int main(void) {
    enum { M = FAR_VU_MATS, Q = M+2 };
    FarVuFrame f={0};
    uint32_t q[Q*FAR_VU_QUAD_WORDS]={0};
    for(int i=0;i<Q;++i) q[i*FAR_VU_QUAD_WORDS+2]=i<<16;
    assert(far_material_run(&f,q,q,Q)==M);
    assert(far_material_run(&f,q+9*M,q+9*M,2)==2);
    FarVuTile t[4]={0};
    for(int i=0;i<4;i++){ t[i].quads=q; t[i].nq=4; t[i].local_mats=1; }
    t[2].nq=Q;
    gsb_vu_far(&(RasterState){0},&f,t,4);
    assert(batches==4 && total==12+Q);
    batches=total=0;
    for(int i=0;i<4;i++) t[i].nq=Q;
    gsb_vu_far(&(RasterState){0},&f,t,4);
    assert(batches==8 && total==4*Q);
    float model[2];
    uint32_t second[9]={0};
    t[0].verts=model; t[0].nq=1;
    t[1].verts=model+1; t[1].nq=1; t[1].quads=second;
    batches=total=0;
    gsb_vu_far(&(RasterState){0},&f,t,2);
    assert(batches==1 && total==2);
    /* Equal-length near slices of one model can have different materials. */
    s_vuf_near=1;
    t[1].verts=model;
    second[4]=0x02000000;
    batches=total=0;
    gsb_vu_far(&(RasterState){0},&f,t,2);
    assert(batches==2 && total==2);
    {   /* tiles with the map's tables: a call for each run of one table */
        static FarVuTable tables[3];
        static uint32_t tq[12*FAR_VU_QUAD_WORDS];
        FarVuTile run[7]={0};
        for(int k=0;k<3;++k) for(int m=0;m<FAR_VU_MATS;++m) { tables[k].key[m]=(uint32_t)(100*k+m)<<16|7; tables[k].op[m]=0; }
        for(int k=0;k<3;++k) for(int j=0;j<4;++j) {
            uint32_t *w=&tq[(4*k+j)*FAR_VU_QUAD_WORDS];
            w[1]=tables[k].key[5*j]; w[2]=7u<<16; w[8]=(uint32_t)(5*j);
        }
        const int order[7]={0,0,1,1,1,3,2};
        for(int i=0;i<7;++i) {
            run[i].nv=4; run[i].nq=4; run[i].material_mask=0x8421; run[i].fade=i==1;
            run[i].table=order[i]==3 ? 0 : 1+order[i];
            run[i].local_mats=order[i]==3;
            run[i].quads=order[i]==3 ? q : &tq[4*order[i]*FAR_VU_QUAD_WORDS];
        }
        f.tables=tables;
        batches=total=0;
        gsb_vu_far(&(RasterState){0},&f,run,7);
        assert(batches==4 && total==28);
        f.tables=NULL;
        /* one look at a run's tiles: what they name, solid and fading, and the slots that leaves */
        VufRun all={0};
        vuf_tile(&all,&run[0]); assert(all.mask==0x8421 && all.tables==1 && !all.all && vuf_used(&all,16)==0x8421);
        assert(vuf_used(&all,8)==255);                     /* (names one the table has not) */
        vuf_tile(&all,&run[1]); assert(all.tables==3);
        run[2].material_mask=0; run[2].clip=1; vuf_tile(&all,&run[2]); assert(all.all && all.clips && vuf_used(&all,16)==65535);
    }
    /* Append an ID without modifying the input, then reject a conflicting
       ID after a tentative append. */
    FarVuTile next={.quads=q,.nq=3};
    far_material_run(&f,q,q,4);
    f.nmat=1;
    assert(vuf_join(&f,&next) && f.nmat==3 && f.mat_key[2]==2);
    f.nmat=1;
    q[2*9+8]=0;
    assert(!vuf_join(&f,&next) && f.nmat==1);
    q[2*9+8]=2;
}
""")
        mesh = source("game/logic/ports/exe_a/far_mesh.c")
        run(cc, tmp, "land_edits", include + pool_host() + r"""
static void display_retire_geometry(void) {
    assert(ep_stats.pending==ep_stats.count && ep_stats.bytes==256*1024);
}
#include <stdint.h>
static inline uint32_t tile_model(uint32_t models, uint32_t number) { (void)models; (void)number; return 0; }   /* (tile_model.h; no case here asks it) */
#include <math.h>
typedef uint8_t u8;
typedef uint16_t u16;
typedef int16_t s16;
typedef int8_t s8;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;
#include """ + '"' + (ROOT / "game/include/ac3/far_vu.h").as_posix() + '"' + r"""
#include <""" + (ROOT / "game/include/ac3/far_mesh.h").as_posix() + r""">
#define memalign(align, size) malloc(size)   /* (no malloc.h on macOS; 16 bytes are malloc's own) */
#define FM_MAX_VERTS 12288
#define FM_TILE 2048
#define FM_SPAN 320
#define AC3_ABS(x) abs(x)
#define AC3_MIN(a,b) ((a)<(b)?(a):(b))
#define AC3_MAX(a,b) ((a)>(b)?(a):(b))
#define AC3_CLAMP(x,a,b) AC3_MIN(AC3_MAX(x,a),b)
#define ac3_low_bit64 __builtin_ctzll
static FarMeshVert s_verts[2][FM_MAX_VERTS] __attribute__((aligned(64)));
static u16 grid[65536];
static u32 data[256];
static s16 mem_r16s(u32 p){ return (s16)(data[p/4] >> (16*((p/2)&1))); }
static u32 g_grid_revision;
static u16 mem_r16(u32 p) { return grid[p/2]; }
static u32 mem_r32(u32 p) { assert(p<1024); return data[p/4]; }
static int summarize(void *m, u32 p) { abort(); }
static int tv_level(void) { return 0; }
static void tv_factor(s32 x, s32 z, s32 *f) { abort(); }
static void display_far_written(void) {}
static u32 display_spare(u32 steady, u32 least, u32 most) { assert(least<=steady && steady<=most); return steady; }
static u32 clock_step;
static u32 fm_cycles(void) { static u32 c; return c+=clock_step; }
static void display_far_range(const void *p, uint32_t bytes) { (void)p; (void)bytes; }
""" + region(mesh, "typedef struct { u32 addr; s16 corner", "/* quad_colour's palette") + r"""
static int seen_faces = 1;
static u32 quad_colour(u32 p, u32 gouraud, float qs[3]) { qs[0]=160; qs[1]=320; qs[2]=480; return seen_faces ? 16 : 0; }
"""
    + region(mesh, "static inline s32 border(", "static s32 floor_div")
    + region(mesh, "static u32 s_grid,", "static FarMeshVert s_verts")
    + region(mesh, "static u32 s_fl_stage;", "static inline int fl_ok")
    + region(mesh, "#define FL_MAX_STRIPS", "/* row data for columns")
    + region(mesh, "static inline u64 fl_bits(", "static int fl_strip(") + r"""
static int fl_strip(const FlRows *w, s32 start, u32 cols);
static int fl_ok(s32 x, s32 z, u32 l);
"""
    + region(mesh, "static u32 s_patch_used;", "/* Keep edits until")
    + region(mesh, "/* Keep edits until", "/* The map now:") + r"""
static int last_start, last_cols;
static int fl_strip(const FlRows *w, s32 start, u32 cols) {
    assert(!last_cols); last_start=start; last_cols=cols; return 1;
}
static int fl_ok(s32 x, s32 z, u32 l) { return 1; }
static s32 bake_x=128, bake_z=128, bake_reach=20;
static void bake(void) {
    fl_reset();
    memset(s_fl_h,0,sizeof s_fl_h);
    memset(s_fl_c,0,sizeof s_fl_c);
    memcpy(s_index,grid,sizeof grid);
    while (s_fl_stage<FL_DONE) fl_build_step(bake_x,bake_z,bake_reach);
}
/* edits while the bake is under way: whatever the order, the grids of a whole bake */
static void banks(void) {
    memset(s_fm,0,sizeof s_fm); memset(s_map_used,0,sizeof s_map_used);
    s_fm[1]=(FmModel){.corner={7,-8,4,0},.edge={5,-6,2,0},.rgb=0x804020,.state=1};
    s_fm[2]=(FmModel){.corner={13,25,-20,16},.edge={10,20,-10,8},.rgb=0x032599,.state=1};
    s_fm[3]=(FmModel){.corner={-900,32,-900,32},.edge={-900,32,-900,32},.rgb=0x112233,.state=1,.cliff=1};
    s_fm[4]=(FmModel){.state=2};
    unsigned r=12345;
    for (int trial=0;trial<6;trial++) {
        for (int i=0;i<65536;i++) { r=r*1103515245u+12345u; const unsigned k=(r>>16)&63; grid[i]=k<40?1:k<50?2:k<55?3:k<58?4:0; }
        clock_step = trial&1 ? 9000 : 0;
        bake_x = 20+trial*40; bake_z = 230-trial*40;
        fl_reset(); memset(s_fl_h,0,sizeof s_fl_h); memset(s_fl_c,0,sizeof s_fl_c); memcpy(s_index,grid,sizeof grid);
        for (int steps=0; s_fl_stage<FL_DONE; ++steps) {
            fl_build_step(bake_x,bake_z,bake_reach);
            if (steps%7==3 || s_fl_stage==FL_DONE) {
                const int n = 1+steps%9;
                for (int j=0;j<n;j++) { r=r*1103515245u+12345u; const u32 x=8+((r>>16)&7)+(steps*13)%220, z=8+((r>>20)&7)+(steps*29)%220; grid[256*z+x]=1+(r>>25)%4; far_grid_changed(x,z); }
                fl_repair(); s_edit_count=0;
            }
            assert(steps<5000);
        }
        assert(s_fl_win.ready);
#define EACH(X) X(s_mix_x) X(s_mix_z) X(s_fl_h) X(s_fl_c) X(s_fl_cc) X(s_fl_bx) X(s_fl_bz) X(s_flt_h) X(s_flt_c) X(s_flt_cc)
#define KEEP(a) static unsigned char kept_##a[sizeof a]; memcpy(kept_##a,a,sizeof a);
#define SAME(a) assert(!memcmp(kept_##a,a,sizeof a));
        EACH(KEEP)
        clock_step=0;
        bake();
        EACH(SAME)
        /* the masks against the cells asked one by one */
        for (int li=0;li<4;li++) for (int i=0;i<4000;i++) {
            r=r*1103515245u+12345u;
            const int L=1<<li, D=k_fl_dim[li], x=(r>>8)%(D-1), z=(r>>20)%(D-1);
            if ((x+1)*L>=FM_CG || (z+1)*L>=FM_CG) continue;
            assert(((s_mix_x[k_fl_row0[li]+z][x>>6]>>(x&63))&1)==(u32)fl_mixed(x*L,z*L,L));
            uint32_t h,c,cc; const u32 at=k_fl_off[li]+z*D+x;
            if (fl_record(x*L,z*L,L,&h,&c,&cc)) assert(s_fl_h[at]==h && s_fl_cc[at]==cc);
        }
    }
}
/* the faces' cut at the waterline: areas, the shared edge, the count */
static float area(const FlVert *a,const FlVert *b,const FlVert *c) {
    const float x=(b->y-a->y)*(c->z-a->z)-(b->z-a->z)*(c->y-a->y), y=(b->z-a->z)*(c->x-a->x)-(b->x-a->x)*(c->z-a->z), z=(b->x-a->x)*(c->y-a->y)-(b->y-a->y)*(c->x-a->x);
    return 0.5f*sqrtf(x*x+y*y+z*z);
}
static void cuts(void) {
    fl_faces_reset();
    /* a planar wall, 1000 wide: every set of its corners under the line */
    for (int mask=0;mask<16;mask++) {
        const float X[4]={0,1000,0,1000}, near[2]={-3000,-2500}, mid[2]={-1000,-1800}, deep[2]={900,700}, deeper[2]={4096,2000};
        float y[4];
        int down=1;   /* (one side runs up: both do, or the corners cross) */
        for (int k=0;k<2;k++) if ((mask>>k&1) && !(mask>>(k+2)&1)) down=0;
        for (int k=0;k<2;k++) {
            const int a=mask>>k&1, b=mask>>(k+2)&1;
            y[k]=a==b ? (a ? down?deep[k]:deeper[k] : down?near[k]:mid[k]) : a ? deep[k] : mid[k];
            y[k+2]=a==b ? (a ? down?deeper[k]:deep[k] : down?mid[k]:near[k]) : b ? deep[k] : mid[k];
        }
        s_fl_nfv=4;
        for (int k=0;k<4;k++) s_fl_fv[k]=(FlVert){X[k], y[k], .25f*X[k]+.125f*y[k], 0};
        FlFace f[2]={{.k={0,1,2,3},.at={.d=5}}};
        const u32 n=fl_cut(f,1);
        int under=0; for (int k=0;k<4;k++) under+=mask>>k&1;
        if (mask==0||mask==15||mask==9||mask==6) { assert(n==1 && s_fl_nfv==4); continue; }
        assert(n==(under==1?2u:1u) && (n==1 || f[1].at.d==5));
        /* the part above, triangle by triangle, measured finely */
        double want=0, got=0;
        const u32 tri[2][3]={{0,1,2},{2,1,3}};
        for (u32 q=0;q<n;q++) for (int t=0;t<2;t++) {
            const FlVert *p[3]; for (int k=0;k<3;k++) { p[k]=&s_fl_fv[f[q].k[tri[t][k]]]; assert(p[k]->y<=FM_UNDER); }
            got+=area(p[0],p[1],p[2]);
        }
        for (int t=0;t<2;t++) {
            const FlVert *a=&s_fl_fv[tri[t][0]],*b=&s_fl_fv[tri[t][1]],*c=&s_fl_fv[tri[t][2]];
            int in=0; for (int i=0;i<200;i++) for (int j=0;j<200-i;j++) { const float u=(i+.33f)/200,v=(j+.33f)/200; if (a->y+(b->y-a->y)*u+(c->y-a->y)*v<=FM_UNDER) in++; }
            want+=area(a,b,c)*in/(200*201/2);
        }
        assert(fabs(got-want)<0.02*want+2000);
    }
    /* two faces that share an edge end it at one point, whichever way they run */
    s_fl_nfv=2; s_fl_fv[0]=(FlVert){-1024,-2944,17,0}; s_fl_fv[1]=(FlVert){-800,4096,1013,0};
    const s32 a=fl_cut_vertex(0,1);
    assert(s_fl_fv[a].y==FM_UNDER && s_fl_fv[a].x==-929 && s_fl_fv[a].z==438);
}
/* a patched cell: tiles out of view and nearer than the ring cost nothing, a
 * cell with nothing to show is settled, and the colours follow the places */
typedef struct { float x, y, z; int w; uint32_t c; } Corner;
static Corner cn[FL_BANK_VERTS];
static u32 corners_of(const FarLandStrip *s) {     /* a patch's corners as VU1 has them */
    u32 n=0;
    for (u32 r=0;r<s->nruns;r++) {
        const FarPatchRun *u=&s->runs[r];
        assert(u->n && !(u->n&3) && !((uintptr_t)u->corners&15) && !((uintptr_t)u->rgb&15));
        for (u32 k=0;k<u->n;k++,n++) cn[n]=(Corner){u->at[0]+u->corners[4*k],u->at[1]+u->corners[4*k+1],u->at[2]+u->corners[4*k+2],u->corners[4*k+3],u->rgb[k]};
    }
    assert(n==s->skip);
    return n;
}
static void cells(void) {
    memset(s_index,0,sizeof s_index); memset(s_fm,0,sizeof s_fm); fl_reset(); fl_faces_reset();
    memset(data,0,sizeof data);
    data[1]=64; data[3]=256; data[4]=512; data[16]=4;
    data[64]=1; data[69]=0x03020100;
    data[17]=20; data[18]=((u32)(u16)-1500<<16)|20; data[19]=10; data[22]=((u32)(u16)-1500<<16)|10; data[20]=11|(11<<16); data[21]=12; data[25]=12;
    s_fm[1]=(FmModel){.addr=0,.rgb=0x010203,.state=1,.cliff=1,.top=-1500,.foot=0};
    s_index[36][36]=s_index[36][37]=1;
    const FlSides open={.fwd={0,0,1}};
    FlSides shut=open; for (int i=0;i<4;i++) shut.n[i][0]=1, shut.reach[i]=-1e9f;
    FlRows w={.along_z=1,.step=1,.rA=36,.rB=37,.sides=&open,.from=-1e30f};
    w.cam_x=w.cam_z=0;
    s_patch_used=s_fl_ns=0;
    assert(fl_patch(&w,36,1)==1 && s_patch_used==4 && s_fl_ns==1 && s_fl_strip[0][0].skip==4);
    assert(fl_patch(&w,37,1)==1 && s_patch_used==8 && s_fl_ns==1);
    assert(corners_of(&s_fl_strip[0][0])==8 && s_fl_strip[0][0].nruns==2);
    /* four a face, no join: the first two end no triangle (w -> the ADC bit) */
    for (int i=0;i<8;i++) assert(cn[i].c==0x1E140A && cn[i].w==(i%4<2 ? 2048 : 0));
    assert(cn[4].x==cn[0].x+2048 && cn[4].y==cn[0].y);
    /* both tiles from the one bake */
    assert(s_fl_strip[0][0].runs[0].corners==s_fl_strip[0][0].runs[1].corners && !s_fl_made);
    s_fl_strip[0][s_fl_ns++].cols=2;                /* (a land run between) */
    assert(fl_patch(&w,36,1)==1 && s_fl_ns==3 && corners_of(&s_fl_strip[0][2])==4 && s_patch_used==12);
    const u32 used=s_patch_used, out=g_land_outside, hidden=g_land_hidden;
    w.sides=&shut; assert(fl_patch(&w,36,1)==2 && s_patch_used==used && g_land_outside==out+1 && g_land_hidden==hidden+1);
    w.sides=&open; w.from=1e9f; assert(fl_patch(&w,36,1)==2 && s_patch_used==used);
    w.from=-1e30f;
    seen_faces=0; fl_faces_reset(); assert(fl_patch(&w,36,1)==2 && s_patch_used==used && g_land_unseen); seen_faces=1; fl_faces_reset();
    /* for two cameras: whatever either sees, and a face that only the other sees from in front */
    { FlOther o={.sides=open,.off={0,0,0}};
      const u32 culled=g_land_culled;
      w.sides=&shut; w.other=&o; assert(fl_patch(&w,36,1)==1 && s_patch_used==used+4);
      o.sides=shut; w.sides=&open; assert(fl_patch(&w,36,1)==1 && s_patch_used==used+8);
      w.sides=&shut; assert(fl_patch(&w,36,1)==2 && s_patch_used==used+8);
      w.sides=&open; o.sides=open; w.from=1e9f; o.off[2]=2e9f; assert(fl_patch(&w,36,1)==1 && s_patch_used==used+12); w.from=-1e30f;
      assert(g_land_culled==culled);
      const FlPlane *f=&s_fl_plane[s_fl_model[1][0]]; const int x=f->n[0]*f->n[0]>f->n[2]*f->n[2];
      const s32 back=(x?f->n[0]:f->n[2])>0?1000000:-1000000;       /* (the camera far behind the face) */
      *(x?&w.cam_x:&w.cam_z)=back; o.off[0]=o.off[1]=o.off[2]=0; assert(fl_patch(&w,36,1)==2 && g_land_culled==culled+1);
      o.off[x?0:2]=2.0f*back; assert(fl_patch(&w,36,1)==1 && g_land_culled==culled+1);
      w.cam_x=w.cam_z=0;
      w.other=NULL; s_patch_used=used; }
    /* no room: nothing written, counted */
    s_patch_used=FL_BANK_VERTS-5; const u32 b=g_land_budget;
    assert(!fl_patch(&w,36,1) && g_land_budget==b+1 && s_patch_used==FL_BANK_VERTS-5);
    /* a row: the cells right of the camera from the far end in */
    static const FlPatchWhere pw={.cell=2048};
    memset(s_index,0,sizeof s_index); for (int x=30;x<44;x++) s_index[36][x]=1;
    fl_reset(); s_fl_stage=FL_DONE;
    for (int x=30;x<44;x++) s_mix_x[36][0]|=1ull<<x;
    s_patch_used=s_fl_ns=s_fl_runs=s_fl_made=0;
    assert(fl_cells(&w,&pw,36,30,43,37,1,1,1,1e30f)==FL_ROW_OK && s_fl_ns==1 && s_patch_used==14*4);
    corners_of(&s_fl_strip[0][0]);
    for (int i=0;i<14;i++) { const int x=i<7?30+i:43-(i-7); assert(cn[4*i].x==(x-128)*2048+1024+20); }
    /* past the limit: not from its tiles, counted; with no land to stand for it, nothing */
    s_patch_used=s_fl_ns=s_fl_runs=s_fl_made=0; const u32 l=g_land_limited;
    assert(fl_cells(&w,&pw,36,30,43,37,1,1,1,-1)==FL_ROW_OK && !s_fl_ns && g_land_limited==l+14);
}
int main(void) {
    banks(); cuts(); cells();
    assert(ep_stats.count==1 && ep_stats.bytes==256*1024);
    fl_pool_retire();
    assert(!ep_stats.bytes && !ep_stats.pending && !s_fl_plane && !s_fl_quad);
    clock_step=0;
    s_fl_stage=FL_DONE;
    assert(edge_ready() && ep_stats.bytes==8064);
    s_fm[1].state=1; s_fm[2].state=2; s_fm[3].state=s_fm[3].cliff=1;
    for (int j=0;j<256;j++) for(int i=0;i<256;i++)
        s_index[j][i]=((j*37+i*29)%109)<4 ? (j*37+i*29)%109 : 1;
    for (int li=1;li<=3;li++) {
        const int step=1<<li;
        for(int z=-40;z<=296;z+=step) for(int x=-40;x<=296;x+=step) {
            const unsigned flags=cell_covered(x,z,step) | (fl_mixed(x,z,step)<<1);
            assert(edge_class(x,z,li)==flags && edge_class(x,z,li)==flags);
        }
    }
    assert(ep_stats.edge_hits && ep_stats.edge_fills==21504 && ep_stats.edge_shared==5120);
    edge_reset(); assert(edge_ready());
    for (int z=0;z<2;z++) for(int x=0;x<2;x++) s_index[z][x]=4;
    s_fm[4].state=0; assert(edge_class(-8,-8,1)==1);
    s_fm[4].state=2; assert(edge_class(-8,-8,1)==0);
    ep_stats.pressure=EP_HIGH;
    assert(!edge_ready() && !ep_stats.bytes);
    ep_stats.pressure=EP_NORMAL; max_block=512;
    assert(!edge_ready() && !edge_ready() && !ep_stats.bytes);
    edge_reset();
    max_block=128*1024;
    assert(fl_pool_open() && ep_stats.count==3);
    fl_pool_retire();
    assert(!ep_stats.bytes && !ep_stats.pending && !ep_stats.bad);
    return 0;
}
""", ["-lm"])
        farmesh = source("runtime/src/gs/gs_far_mesh.c")
        gsvu = source("runtime/src/gs/gs_vu1.c")
        gscore = source("runtime/src/gs/gs_core.c")
        # Baked faces in runs (REF tags, places added by the VIF) against the same
        # corners copied into the stream: a small VIF1 unpacks both, and the triangles VU1 draws match.
        run(cc, tmp, "patch_refs", include + r"""
#include <""" + (ROOT / "game/include/ac3/far_mesh.h").as_posix() + r""">
typedef struct { uint64_t lo, hi; } __attribute__((aligned(16))) qword;
typedef struct { int off_x, off_y; } RasterState;
""" + bands + r"""
static qword s_pkt[1][400000];
static int s_cur, s_n, s_after_vu, s_state_epoch;
static void room(int n) { assert(s_n+n<400000); }
static void far_mesh_consts(const RasterState *rs, const FarMeshFrame *f) { abort(); }
#define GIF_TAG(n,eop,pre,prim,flg,nreg) ((uint64_t)(n) | (uint64_t)(eop)<<15 | (uint64_t)(pre)<<46 | (uint64_t)(prim)<<47 | (uint64_t)(flg)<<58 | (uint64_t)(nreg)<<60)
#define FAR_MESH_PRIM 0x4c
#define VU_MESH_PROG 1024
""" + region(gscore, "#define VIF_NOP ", "#define VIF_MPG") + region(gscore, "#define VIF_UNPACK_V4_32", "\n") + "\n"
    + region(gscore, "static inline void vif_qword(", "\n}\n") + "\n}\n"
    + region(gscore, "#define DMA_TAG(", "static inline void cnt_close") + region(gsvu, "#define VIF_STCYCL(", "\n") + "\n" + region(gsvu, "#define VIF_UNPACK(", "\n") + "\n" + r"""
static int s_cnt; static uint32_t s_ref_pending, s_ref_qw;
""" + region(farmesh, "#define VUM_MAX", "static void far_mesh_consts") + region(farmesh, "static void far_mesh_vu(const RasterState *rs, const FarMeshVertV *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips,\n                        const FarMeshFrame *f, uint64_t prim)\n{", "/* Tile faces from where they were baked")
    + region(farmesh, "#define VIF_STMOD(", "/* ---- the land from baked grids, on VU1") + r"""
/* what the DMA sends for the chain (TTE: a tag's upper half too, as two codes) */
static const void *places[2]; static size_t place_bytes[2];
static void dma_play(void) {
    static qword out[400000]; int n=0, refs=0;
    s_pkt[0][s_cnt].lo=DMA_TAG(DMA_CNT,s_n-s_cnt-1,0); s_pkt[0][s_cnt].hi=0;
    for (int i=0;i<s_n;) {
        const qword t=s_pkt[0][i++];
        const unsigned qwc=t.lo&0xffff, id=t.lo>>28&7; const uint32_t addr=(uint32_t)(t.lo>>32);
        out[n++]=(qword){0,t.hi};
        if (id==DMA_CNT) { memcpy(out+n,&s_pkt[0][i],16*qwc); i+=qwc; }
        else {
            assert(id==DMA_REF); refs+=qwc; int k=0;
            uint32_t off=(addr-(uint32_t)(uintptr_t)places[0])&0x7fffffff;
            if (off>=place_bytes[0]) { k=1; off=(addr-(uint32_t)(uintptr_t)places[1])&0x7fffffff; }
            assert(!(off&15) && off+16*qwc<=place_bytes[k]);
            memcpy(out+n,(const char *)places[k]+off,16*qwc);
        }
        n+=qwc;
    }
    assert((uint32_t)refs==s_ref_qw);
    memcpy(s_pkt[0],out,16*(size_t)n); s_n=n;
}
typedef struct { float p[3][3]; uint32_t c[3]; } Tri;
static Tri tri[2][40000]; static int ntri[2];
static uint32_t vu[1024][4];
static void vif(int which) {
    const uint32_t *w=(const uint32_t *)s_pkt[0], *end=(const uint32_t *)&s_pkt[0][s_n];
    unsigned cl=1, wl=1, mode=0; static uint32_t row[4]; ntri[which]=0;
    while (w<end) {
        const uint32_t code=*w++, cmd=code>>24, num=(code>>16&255)?(code>>16&255):256;
        if (!cmd || cmd==0x11) continue;
        if (cmd==1) { cl=code&255; wl=code>>8&255; continue; }
        if (cmd==0x14) {
            assert((code&0xffff)==VU_MESH_PROG);
            const uint32_t n=vu[9][0]; assert(n>=3 && n<=240 && !(n&1) && (vu[10][0]&0x7fff)==n);
            for (uint32_t i=2;i<n;i++) {
                if (vu[16+2*i][3]==2048) continue;                         /* (the ADC bit: no triangle ends here) */
                Tri t; for (int k=0;k<3;k++) { memcpy(t.p[k],vu[16+2*(i-2+k)],12); const uint32_t *c=vu[17+2*(i-2+k)]; t.c[k]=c[0]|c[1]<<8|c[2]<<16; }
                if (!memcmp(t.p[0],t.p[1],12)||!memcmp(t.p[1],t.p[2],12)||!memcmp(t.p[0],t.p[2],12)) continue;
                tri[which][ntri[which]++]=t;
            }
            continue;
        }
        if (cmd==5) { mode=code&3; assert(mode<2); continue; }
        if (cmd==0x30) { memcpy(row,w,16); w+=4; continue; }
        assert(cmd==0x6c || cmd==0x6d || cmd==0x6e);
        uint32_t at=code&1023; assert(wl==1);
        for (uint32_t i=0;i<num;i++,at+=cl) {
            assert(at<1024);
            if (cmd==0x6c) { memcpy(vu[at],w,16); w+=4; }
            else if (cmd==0x6d) { assert(!(code&0x4000)); for (int k=0;k<4;k++) vu[at][k]=(uint32_t)(int32_t)((const int16_t *)w)[k]; w+=2; }
            else { for (int k=0;k<4;k++) vu[at][k]=*w>>(8*k)&255; w++; }
            if (mode) for (int k=0;k<4;k++) vu[at][k]+=row[k];
        }
        assert(!(((uintptr_t)w)&3));
    }
    assert(w==end);
}
int main(void) {
    static FarMeshVertV v[16000];
    static int16_t q[2400][4][4] __attribute__((aligned(16)));
    static uint32_t c[2400][4] __attribute__((aligned(16)));
    static FarPatchRun run[2400];
    for (int quads=1; quads<=2400; quads+= quads<90 ? 1 : 151) {
        uint32_t n=0, runs=0;
        for (int i=0;i<quads;i++) {
            const int len=1+(i*2654435761u>>29)*(i%5?1:17), tile=(int)runs/3;          /* runs of 1 to 120 faces, three a tile */
            if (!i || (uint32_t)(run[runs-1].n/4)>=(uint32_t)len) run[runs++]=(FarPatchRun){.corners=q[i][0],.rgb=c[i],.at={tile*2048-90000,-777,50000-tile*2048}};
            FarPatchRun *r=&run[runs-1]; r->n+=4;
            if (i) { v[n]=v[n-1]; n+=2; }
            for (int k=0;k<4;k++,n++) {
                q[i][k][0]=(int16_t)(i*7+k*3-1000); q[i][k][1]=(int16_t)(i-k*k-300); q[i][k][2]=(int16_t)(i*i%97+k); q[i][k][3]=k<2 ? 2048 : 0;
                c[i][k]=(uint32_t)(i*2654435761u+k)&0xffffff;
                v[n]=(FarMeshVertV){r->at[0]+q[i][k][0],r->at[1]+q[i][k][1],r->at[2]+q[i][k][2],c[i][k]};
            }
            if (i) v[n-5]=v[n-4];
        }
        const uint16_t len=(uint16_t)n;
        const FarLandStrip s={.runs=run,.nruns=runs,.skip=(uint16_t)(4*quads)};
        const FarMeshFrame f={0};
        s_n=0; far_mesh_vu(NULL,v,n,&len,1,NULL,FAR_MESH_PRIM); vif(0);
        const int copied=s_n;
        places[0]=q; place_bytes[0]=sizeof q; places[1]=c; place_bytes[1]=sizeof c;
        s_n=1; s_cnt=0; s_ref_qw=0; { BandLines reach={0}; far_patch_runs(&f,&s,&reach); } assert(((const uint32_t *)&s_pkt[0][2])[1]==BANDS_ALL); dma_play(); vif(1);
        assert(ntri[0]==2*quads && ntri[1]==2*quads && !memcmp(tri[0],tri[1],ntri[0]*sizeof(Tri)));
        (void)copied;
    }
}
""")
        run(cc, tmp, "terrain_planes", include + r"""
#include <math.h>
""" + region(mesh, "typedef struct { float k, inv, span, vertical;", "static int land_axis(") + r"""
int main(void) {
    for (int k=-16;k<=16;k++) for (int a=-12;a<=12;a++)
    for (int v=-8;v<=8;v++) for (int size=2048;size<=16384;size*=2) {
        FmPlane p=fm_plane(k/13.f,a/11.f,v/7.f);
        float pad=fm_pad(p,size,3000);
        for (int i=0;i<8;i++) {
            float corner=((i&1)?1:-1)*size*0.5f*p.k
                +((i&2)?1:-1)*size*0.5f*a/11.f+((i&4)?3000:-3000)*v/7.f;
            assert(corner<=pad);
        }
        float lo=-100000,hi=100000;
        fm_clip(p,p.k*30000+16,&lo,&hi);
        assert(lo<=30000 && hi>=30000);
    }
    float lo=-100,hi=100;
    fm_clip(fm_plane(0,0,0),-10,&lo,&hi);
    assert(lo>hi);
}
""")
        run(cc, tmp, "terrain_channels", include + r"""
typedef int32_t s32;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint64_t u64;
static u16 s_index[256][256];
static struct { unsigned char state; } s_fm[512];
""" + region(mesh, "static inline s32 border(", "static s32 floor_div")
    + region(mesh, "/* A coarse cell is one quad from its four corners", "static void fl_fill")
    + region(mesh, "static inline u64 fl_bits", "/* one strip:") + r"""
int main(void) {
    u64 flags[6]={0};
    flags[0]=1ull<<63;
    flags[1]=5;
    assert(fl_bits(flags,63,4)==11);
    memset(s_index,1,sizeof s_index);
    for(int step=1;step<=8;step*=2) {
        assert(cell_covered(32,32,step));
        for(int i=0;i<step;i++) s_index[32+i][32]=0;
        assert(!cell_covered(32,32,step));
        for(int i=0;i<step;i++) s_index[32+i][32]=1;
        for(int i=0;i<step;i++) s_index[32][32+i]=0;
        assert(!cell_covered(32,32,step));
        for(int i=0;i<step;i++) s_index[32][32+i]=1;
    }
    s_index[7][248]=0;
    assert(!cell_covered(256,-1,1));
    /* a river crossing the cell diagonally: land in every row and column,
     * two banks (the wedges across canyon water) */
    for(int step=2;step<=8;step*=2) {
        memset(s_index,1,sizeof s_index);
        for(int i=0;i<step;i++) s_index[64+i][64+i]=0;
        assert(!cell_covered(64,64,step));
        memset(s_index,1,sizeof s_index);
        for(int i=0;i<step;i++) s_index[64+i][64+step-1-i]=0;   /* (the mirror) */
        assert(!cell_covered(64,64,step));
    }
    /* two corners only, sharing a point: not one bank */
    memset(s_index,0,sizeof s_index);
    s_index[96][96]=s_index[97][97]=1;
    assert(!cell_covered(96,96,2));
    /* a bay from one side: the quad would lie over its water */
    memset(s_index,1,sizeof s_index);
    s_index[128][130]=s_index[129][130]=0;
    assert(!cell_covered(128,128,4));
    /* all land: covered, at every ring */
    memset(s_index,1,sizeof s_index);
    for(int step=1;step<=8;step*=2) assert(cell_covered(160,160,step));
    /* a tile whose model has nothing to show (summed up: state 2) is no land */
    s_index[161][162]=7; s_fm[7].state=2;
    assert(!cell_covered(160,160,4) && cell_covered(164,160,4));
    s_fm[7].state=1; assert(cell_covered(160,160,4));
    memset(s_index,1,sizeof s_index);
}
""")
        core = source("runtime/src/gs/gs_core.c")
        vram = source("runtime/src/gs/gs_vram.c")
        run(cc, tmp, "palette_pairs", include + r"""
#define PKT_QW 256
#define IMG_X0 320
#define GS_SET_BITBLTBUF(...) 0
#define GS_REG_TEXFLUSH 1
""" + region(core, "typedef struct { uint64_t lo, hi; }", "static int s_ref_dirty;") + r"""
static uint64_t s_tex0;
static unsigned s_img_writes, s_img_bytes;
static int flush_on_ad;
static void image_begin(int a,int x,int y,int w,int h,int q) { ++s_n; }
static void ad(int a,int v) {
    if (flush_on_ad) { s_cur^=1; s_n=1; s_pair_tail=0; }
    ++s_n;
}
""" + region(vram, "static inline void cp16(", "static inline int img_put_ok") + r"""
int main(void) {
    uint16_t rows[128]={0};
    for(int i=0;i<32;i++) {
        rows[127]=i;
        img_put(320,260,64,2,rows,64);
    }
    assert(s_img_writes==1 && s_img_bytes==256);
    assert(!memcmp(&s_pkt[0][2],rows,sizeof rows));
    ++s_n;
    img_put(320,260,64,2,rows,64);
    img_put(320,262,64,2,rows,64);
    img_put(384,262,64,2,rows,64);
    img_put(384,262,64,2,rows,0);
    assert(s_img_writes==5);
    flush_on_ad=1;
    img_put(320,260,64,2,rows,64);
    assert(!s_pair_tail);
}
""")
        terrain = source("game/logic/ports/exe_a/far_terrain.c")
        run(cc, tmp, "cell_scan", include + r"""
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
#define AC3_ABS(x) abs(x)
""" + region(source("game/logic/terrain_variety.c"), "static int cell_rgb", "static int cell_natural") + r"""
int main(void) {
    u16 raw[2048], pal[256];
    u32 seed=1;
    for (int depth=0;depth<2;++depth) {
        int yes=0;
        for (int trial=0;trial<1024;++trial) {
            for (int i=0;i<256;++i) pal[i]=(seed=seed*1664525u+1013904223u)>>16;
            for (int i=0;i<2048;++i) raw[i]=(seed=seed*1664525u+1013904223u)>>16;
            if (!(trial%8)) memset(raw,0,sizeof raw);
            if (trial%8==1) memset(raw,0,256);
            int ref=cell_rgb(raw,pal,depth);
            assert(cell_scan(raw,pal,depth)==ref);
            yes+=ref;
        }
        assert(yes && yes<1024);
    }
}
""")
        # The one store of varied tiles (both pictures read it): found again, made once, and never a block of
        # anything the last two pictures used taken for something else.
        run(cc, tmp, "detail_cache", include + r"""
#include <stdio.h>
typedef uint32_t u32;
typedef int32_t s32;
typedef int16_t s16;
#define FAR_VU_QUAD_WORDS 9
typedef uint8_t u8;
typedef uint16_t u16;
#define NVC_Q 4
""" + region(terrain, "static inline u32 cache_span(", "\n}\n") + "\n}\n" + r"""
typedef struct { u32 addr; } FtModel;
static FtModel s_model[64];
typedef struct { u32 nq; const u32 *quads; } FarVuTile;
#define NQ_MAX 100
static u32 s_near_written[2];
static u32 s_nquad[2][NQ_MAX][9], s_nvc_gen=1, s_nbuf, s_nq, g_quad_spills, builds, writes;
static int tv_level(void) { return 1; }
static int tv_tile(int x,int z,u32 i,u32 addr) { ++builds; return 1; }
static void vary_quad(const FtModel *m,u32 *d) { d[0] += builds; }
static void display_far_range(void *p,u32 b) { ++writes; }
""" + region(terrain, "enum { VT_TILES", "static FarVuTile s_vsorted") + r"""
static u32 in[100*9], end=NQ_MAX;
static const u32 *vary(u32 n, s32 x, s32 z, u32 index, u32 buf) {
    FarVuTile t={n,in};
    vary_detail(&t,&s_model[index],x,z,buf,&end);
    return t.quads;
}
int main(void) {
    s_detail_frame=2;
    const u32 *first=vary(2,0,0,0,0);
    assert(first!=in && first[0]==1 && builds==1 && writes==1);
    assert(vary(2,0,0,0,1)==first && builds==1);            /* the other list: the same quads */
    assert(vary(2,256,0,0,0)!=first && first[0]==1 && builds==2);
    ++s_detail_frame;
    assert(vary(2,0,0,0,0)==first && builds==2);
    ++s_nvc_gen;                                             /* (another rule: made anew, elsewhere: in use) */
    const u32 *second=vary(2,0,0,0,0);
    assert(second!=first && second[0]==3 && first[0]==1 && writes==3);
    ++s_detail_frame;
    assert(vary(37,5,5,1,0)[36*9]==4 && vary(64,6,5,1,1)[63*9]==5 && g_detail_tail==0);
    /* a few thousand tiles over forty pictures: no run taken from under a list that is still read */
    static struct { const u32 *q; u32 n, seen, value; } live[4096];
    unsigned r=12345, made=0;
    for (u32 f=0; f<40; ++f) {
        ++s_detail_frame; end=NQ_MAX; tail_begin(f&1);
        for (int k=0;k<500;++k) {
            r=r*1103515245u+12345u;
            const u32 id=(f*40+(r>>16)%700)&4095, n=1+(id*2654435761u>>26)%(id%9 ? 12 : 64);
            const u32 tail=g_detail_tail, fills=g_detail_fills;
            const u32 *q=vary(n,(s32)(id&63),(s32)(id>>6),id&63,f&1);
            if (g_detail_tail!=tail) { end=NQ_MAX; continue; }       /* (its set or the store is full: the list's own tail) */
            made+=g_detail_fills-fills;
            assert(q>=s_vt_quads[0] && q+n*9<=s_vt_quads[0]+VT_BLOCKS*NVC_Q*9);
            live[id].q=q; live[id].n=n; live[id].seen=s_detail_frame; live[id].value=q[0];
            for (u32 j=0;j<n;++j) assert(q[9*j]==q[0]);
        }
        for (u32 id=0;id<4096;++id) if (live[id].q && s_detail_frame-live[id].seen<2)
            for (u32 j=0;j<live[id].n;++j) assert(live[id].q[9*j]==live[id].value);
        /* every block belongs to the tile that says so */
        u32 blocks=0, named=0;
        for (u32 t=0;t<VT_TILES;++t) for (u32 i=0;s_vt[t].count && i<cache_span(s_vt[t].count);++i) { assert(s_vt_of[s_vt[t].start+i]==t+1); ++blocks; }
        for (u32 b=0;b<VT_BLOCKS;++b) named+=s_vt_of[b]!=0;
        assert(blocks==named);
    }
    printf("varied tiles: %u made, %u found, %u in the tail\n",made,g_detail_hits,g_detail_tail);
    assert(made>1500 && g_detail_hits>10000);
    /* the tail: the same ranges of the same arena stay as they are */
    g_detail_tail=g_tail_saved=0;
    for (int i=0;i<4;i++) {
        tail_begin(0); end=NQ_MAX;
        s_near_written[0]=i==2 ? 20 : 0;
        if (i==3) ++s_nvc_gen;
        vary(70,1,1,1,0);
        assert(end==28 && s_tail_dirty==(i==1 || i==2 ? NQ_MAX : 28));
        assert(g_tail_saved==(i ? i==1 ? 70 : 140 : 0));
    }
    s_near_written[0]=40; tail_begin(0); end=NQ_MAX; --s_nvc_gen;
    vary(70,1,1,1,0); assert(s_tail_dirty==28 && g_detail_tail==5);      /* (the near ground wrote there) */
    vary(70,1,1,1,0); assert(g_quad_spills==1);
}
""")
        run(cc, tmp, "terrain_chunks", include + bands + r"""
#define Z_MEET 2048.0f
static int s_vuf_near;
""" + region(far, "#define VUF_CONSTS", "void gsb_vu_far(") + r"""
int main(void)
{
    uint32_t src[9]={0x03020100,0,0,0,0,0,0,0,0x205}, total;
    FarVuTile tiles[25];
    for(int i=0;i<25;i++) tiles[i]=(FarVuTile){.quads=src,.nq=1,.nv=6};
    int pending=0;
    assert(!vuf_bank(&pending,10,10,0));
    assert(vuf_bank(&pending,10,10,0)==192);
    assert(!vuf_bank(&pending,5,5,1));
    assert(!vuf_bank(&pending,6,6,1) && !pending);            /* (more than a bank) */
    assert(!vuf_bank(&pending,10,10,0) && !vuf_bank(&pending,11,11,0) && !pending);
    assert(!vuf_bank(&pending,1,1,0));
    assert(!vuf_bank(&pending,12,24,0) && !pending);
    uint8_t ops[8]={2};
    uint64_t mip[8]={0}, tex1[8]={0};
    assert(vuf_shared(132,1,ops,mip,tex1)==2);
    assert(vuf_shared(132,2,ops,mip,tex1)==2);
    assert(vuf_shared(132,3,ops,mip,tex1)<0);
    assert(vuf_shared(133,1,ops,mip,tex1)<0);
    mip[7]=1;
    assert(vuf_shared(132,1,ops,mip,tex1)<0);
    mip[2]=1; tex1[2]=16;
    assert(vuf_shared(132,2,ops,mip,tex1)<0);
    assert(vuf_group(tiles,25,24,&total)==24 && total==24);
    tiles[2].packed=1;
    assert(vuf_group(tiles,25,24,&total)==2 && total==2);
    tiles[2].packed=0;
    tiles[3].fade=1;
    assert(vuf_group(tiles,25,12,&total)==3 && total==3);
    /* tiles of any level of the fade share a call; with a batch that blends
     * whole, the others too */
    tiles[4].fade=2; tiles[5].fade=4;
    assert(vuf_group(tiles+3,22,12,&total)==3);
    s_vuf_blend=1; assert(vuf_group(tiles,25,12,&total)==12); s_vuf_blend=0;
    tiles[4].fade=tiles[5].fade=0;
    tiles[1].nv=9;
    assert(vuf_group(tiles,25,12,&total)==3 && total==3);
    tiles[1].nv=203;
    assert(vuf_group(tiles,25,12,&total)==2);
    tiles[1].nv=204;
    assert(vuf_group(tiles,25,12,&total)==1);
    tiles[1].nv=9;
    tiles[1].nv=0;
    assert(vuf_group(tiles,25,12,&total)==1);
    for(int i=0;i<25;i++) tiles[i]=(FarVuTile){.quads=src,.nq=8,.nv=24};
    assert(vuf_group(tiles,25,24,&total)==3 && total==24);
    assert(vuf_group(tiles,25,12,&total)==1 && total==8);
    for(int i=0;i<25;i++) tiles[i].nq=1;
    assert(vuf_group(tiles,25,24,&total)==8 && total==8);
    for(int i=0;i<3;i++) tiles[i]=(FarVuTile){.quads=src,.nq=11,.nv=104};
    assert(vuf_group(tiles,3,24,&total)==2 && total==22);
    assert(vuf_group(tiles,3,12,&total)==1);
    tiles[0].nv=tiles[1].nv=105;
    assert(vuf_group(tiles,3,24,&total)==1);
    _Alignas(16) uint32_t words[8];
    for (int detail = 0; detail <= 1; ++detail) {
        uint32_t chunk = detail ? VUF_CHUNK_D : VUF_CHUNK;
        for (uint32_t n = 1; n <= 8192; ++n) {
            FarVuTile tile = { .quads = words, .nq = n };
            uint32_t first = vuf_first(&tile, chunk);
            assert(first == (n < chunk ? n : chunk));
            assert(first == n || (first * FAR_VU_QUAD_WORDS) % 4 == 0);
            assert(1 + (n - first + chunk - 1) / chunk == (n + chunk - 1) / chunk);
            for (unsigned skew = 1; skew < 4; ++skew) {
                tile.quads = words + skew;
                first = vuf_first(&tile, chunk);
                assert(first && first <= chunk && first <= n);
                assert(first == n || (skew + 9 * first) % 4 == 0);
                assert(n > chunk || first == n);
            }
        }
    }
}
""")

        image = source("runtime/src/gs/gs_imgcache.c")
        # Real policy, binding, LRU and ownership. No GS or disc needed.
        run(cc, tmp, "adaptive", include + pool_host() + r"""
#include <stdio.h>
#define AC3_TEST_SCRIPT 1
#define TEXC_SLOTS_MAX 4
#define TEXC_SLOTS 4
#define TEXC_SLOT_BLKS 128
#define TEXC_BLOCK0 1024
#define IMG_X0 320
#define TMEMO_N 2
#define GS_PSM_4 20
#define GS_PSM_8 19
#define GS_SET_TEX0(blk,bw,psm,tw,th,...) ((uint64_t)(blk) | (uint64_t)(bw)<<14 | (uint64_t)(psm)<<20 | (uint64_t)(tw)<<26 | (uint64_t)(th)<<30)
#define GS_SET_CLAMP(...) 5ull
#define rt_log(...) ((void)0)
#define ad(...) ((void)0)
#define texrep_poly(...) replacement
#define tex_mip(...) abort()
#undef world_spoilt
#define world_spoilt(...) (++spoilt)
static struct { uint32_t word[4]; } s_marked;
static int spoilt, replacement;
static uint32_t s_tile_ver[128], s_img_frame, s_page_epoch, s_imgc_epoch, s_clut_frame;
static uint8_t s_tile_gs[128];
static struct { int valid, slot; } s_tmemos[TMEMO_N];
typedef struct { int tw_mask_x, tw_mask_y; } RasterState;
typedef struct { int tpx, tpy, depth; } PrimState;
typedef struct { int u0,v0,scale,levels,tw_log,th_log; uint64_t tex0; } TexRepUse;
""" + region(cache, "typedef struct {", "static inline uint64_t span_mask")
        + region(cache, "static inline int page_indexable", "static uint32_t s_clut_frame;")
        + "static struct { int state; uint32_t clock; } s_world;\n"
        + source("runtime/src/gs/gs_residency.h")
        + source("runtime/src/gs/gs_adaptive.h")
        + region(image, "#define IMGC_N", "/* A miss is only valid")
        + "static unsigned s_votes, s_preferred;\n"
        + region(image, "static inline int imgc_per(", "/* A VU material")
        + region(image, "static void imgc_reset(", "/* sky_copy_strips switches")
        + region(cache, "static int texture_slot_free(", "static int texture_slot_lookup(") + r"""
static unsigned transferred;
static uint64_t churn_bytes;
static void imgc_upload(const ImgEnt *g) {
    assert(g->h==128 && g->w==(32<<g->depth) && g->tbw==2);
    assert(g->off%(1<<g->order)==0 && g->off+(1<<g->order)<=512);
    for(int i=0;i<(1<<g->order);i++) assert(imgc_owner(g->off+i)==1+g-s_imgc);
    transferred+=g->w*g->h*2; churn_bytes+=g->w*g->h*2;
}
static int texture_slot(int x,int y,int d) {
    for(int i=0;i<4;i++) {
        TexSlot *s=&s_slots[i];
        if(s->valid && s->tpx==x && s->tpy==y && s->depth==d) {
            s->used=++s_use_clock;
            residency_touch(page_key(x,y,d),0);
            return TEXC_BLOCK0+i*128;
        }
    }
    const int span=slot_span(d), i=texture_slot_free(span);
    for(int j=0;j<span;j++) s_slots[i+j]=(TexSlot){.valid=1,.head=i,.used=++s_use_clock,
                                                   .tpx=j?-1:x,.tpy=y,.depth=d};
    residency_touch(page_key(x,y,d),0);
    transferred+=span*32768; churn_bytes+=span*32768;
    return TEXC_BLOCK0+i*128;
}
static int s_page_lazy,s_lazy_tpx,s_lazy_tpy,s_lazy_depth,s_tex_src,s_bind_n,s_fb_t=-1;
static uint64_t s_tex0_want,s_tex0,s_clamp,s_page_clamp,s_tex1_2,s_tex1_base;
""" + source("runtime/src/gs/gs_adaptive_bind.h")
        + region(image, "static inline void tex_raw(", "/* TEX1 for a mipmapped replacement")
        + region(image, "static int tex_bind(", "/* ---- terrain page mipmaps") + r"""
static RasterState rs;
static TexRepUse use;
static int u[2]={5,88}, v[2]={5,85};
static int draw(PrimState p, int pal) {
    s_lazy_tpx=p.tpx; s_lazy_tpy=p.tpy; s_lazy_depth=p.depth;
    s_page_lazy=adaptive_lazy(&p,&rs);
    s_tex0_want=(uint64_t)pal<<37;
    if(!s_page_lazy) s_tex0_want|=texture_slot(p.tpx,p.tpy,p.depth);
    int rep=tex_bind(&rs,&p,u,v,2,&use);
    if(rep) {
        assert(s_tex_src==2 && s_clamp==5 && s_tex0>>37==(unsigned)pal);
        assert(use.tw_log==7 && use.th_log==7 && use.scale==1 && !use.levels);
        assert((s_tex0>>14&63)==2 && (s_tex0>>20&63)==(p.depth?19:20));
    } else assert(!s_page_lazy && s_tex0==s_tex0_want && s_clamp==s_page_clamp);
    return rep;
}
static void reset(void) {
    memset(s_heat,0,sizeof s_heat);
    imgc_layout(); imgc_reset(); memset(&s_adaptive.stats,0,sizeof s_adaptive.stats);
    memset(s_slots,0,sizeof s_slots);
    transferred=0;
}
static void frame(void) {
    ++s_img_frame;
    s_clut_frame=s_use_clock;
    adaptive_frame();
}
static unsigned cycle(int count) {
    reset();
    for(int f=0;f<16;f++) {
        frame();
        for(int i=0;i<count;i++) draw((PrimState){320+64*i,0,0},f);
    }
    return transferred;
}
/* Repeated invalidation, mode changes, GS writes, CLUTs and UV escapes. */
static uint32_t seed=12345678;
static unsigned draw_rand(void) {seed=1664525u*seed+1013904223u;return seed>>8;}
static uint32_t stamp[IMGC_N][2];
static void check_arena(void) {
    for(int i=0;i<TEXC_SLOTS*TEXC_SLOT_BLKS;i++) {
        const int e=imgc_owner(i);
        if(!e) continue;
        assert(e<=IMGC_N);
        const ImgEnt *g=&s_imgc[e-1];
        assert(g->valid && g->off<=i && i<g->off+(1<<g->order));
        assert(s_slots[i/128].valid && s_slots[i/128].tpx==-2);
    }
}
static void churn_test(void) {
    reset();
    int h=0, draws=0, cuts=0;
    churn_bytes=0;
    for(int f=0;f<12000;f++) {
        if(f%179==0) reset();
        frame();
        for(int i=0;i<9;i++) {
            int id=(i+f/250)%9,d=(id==4 || id==8);
            PrimState p={384+id*64,(id&1)*256,d};
            int q=(id+(f/217))&3;
            u[0]=(q&1)*128+3+draw_rand()%50;
            u[1]=u[0]+1+draw_rand()%67;
            v[0]=(q>>1)*128+3+draw_rand()%50;
            v[1]=v[0]+1+draw_rand()%67;
            if(draw_rand()%101==0) u[0]=0;
            if(draw_rand()%401==0) v[1]=268;
            rs.tw_mask_x=(draw_rand()%101)==0;
            if(draw_rand()%20==0) ++s_tile_ver[draw_rand()%128];
            if(draw_rand()%50==0) s_tile_gs[draw_rand()%128]^=1;
            if(draw_rand()%12==0) memset(s_tile_gs,0,sizeof s_tile_gs);
            if(draw_rand()%90==0) adaptive_keep_full(p.tpx,p.tpy,d);
            if(draw_rand()%45==0) {
                unsigned j=draw_rand()%4;
                if(s_slots[j].valid && s_slots[j].tpx==-2) imgc_slot_drop(j);
            }
            unsigned l=s_adaptive.stats.loads;
            if(draw(p,draw_rand()%32)) {
                ++h;
                AdaptivePage *a=&s_adapt[adaptive_key(p.tpx,p.tpy,p.depth)];
                int e=a->entry-1;
                assert(e>=0 && e<IMGC_N);
                if(s_adaptive.stats.loads!=l) {stamp[e][0]=s_tile_ver[a->tile];stamp[e][1]=s_tile_ver[a->tile+16];++cuts;}
                assert(stamp[e][0]==s_tile_ver[a->tile] && stamp[e][1]==s_tile_ver[a->tile+16]);
            }
            assert(!s_adaptive.stats.bad);
            ++draws;
            check_arena();
        }
    }
    printf("Adaptive Pages churn: draws %d compact %d uploads %d total KiB %u\n",draws,h,cuts,(unsigned)(churn_bytes>>10));
    assert(h>cuts && cuts>0);
}
int main(void) {
    reset();
    for (int x=-1; x<=257; ++x) for(int y=-1; y<=257; ++y) {
        int fits=0;
        for(unsigned q=0;q<4;++q) fits+=adaptive_fits(&x,&y,1,q);
        assert(fits==(x>=1 && x<=254 && y>=1 && y<=254 &&
                      (x<127 || x>128) && (y<127 || y>128)));
    }
    reset();
    s_adaptive.pressure=1;
    PrimState first={320,0,0};
    assert(!draw(first,0));
    u[0]+=128; u[1]+=128;
    assert(!draw(first,0) && s_adapt[adaptive_key(320,0,0)].cooldown);
    u[0]-=128; u[1]-=128;
    assert(adaptive_key(960,256,1)<0 && adaptive_key(320,0,2)<0);
    assert(adaptive_key(256,0,0)<0 && adaptive_key(321,0,0)<0);
    assert(cycle(4)==4*32768 && !s_adaptive.stats.loads);
    const unsigned base=16*5*32768, compact=cycle(5);   /* (whole pages in turn: each one again in every picture) */
    printf("Adaptive Pages, synthetic 5 pages in 4 slots over 16 frames: %u -> %u bytes, %u loads, %u hits\n",
           base,compact,s_adaptive.stats.loads,s_adaptive.stats.hits);
    assert(compact<base && s_adaptive.stats.loads && s_adaptive.stats.hits);
    imgc_layout(); imgc_reset();
    assert(!s_adaptive.pressure);
    for(int d=0;d<=1;d++) for(int q=0;q<4;q++) {
        reset();
        PrimState p={896,256,d};
        AdaptivePage *a=&s_adapt[adaptive_key(p.tpx,p.tpy,d)];
        u[0]=4+(q&1)*128; u[1]=u[0]+50; v[0]=7+(q>>1)*128; v[1]=v[0]+66;
        for(int i=0;i<4;i++) {
            assert(!draw(p,1));
            int h=texture_slot_free(4);
            assert(!h && a->evicted);
            frame();
        }
        memset(&s_marked,255,sizeof s_marked);
        assert(draw(p,1) && use.u0==(q&1)*128 && use.v0==(q>>1)*128);
        assert(a->tile==64+14+(q>>1)*32+((q&1)&&d));
        for(int j=0;j<2;j++) {
            int t=a->tile+16*j;
            assert(!(s_marked.word[t>>5] & (1u<<(t&31))));
        }
        assert(s_adaptive.stats.loads==1 && s_adaptive.stats.bytes==(8192u<<d));
        assert(draw(p,7) && s_adaptive.stats.hits==1 && s_adaptive.stats.loads==1);
        assert(s_adaptive.stats.checked==2 && !s_adaptive.stats.bad);
        ImgEnt *g=&s_imgc[a->entry-1];
        assert(g->x==p.tpx+(q&1)*(32<<d) && g->y==p.tpy+(q>>1)*128);
        if(q==0) {
            ++s_tile_ver[a->tile+16];
            assert(!draw(p,7) && a->cooldown && !a->entry);
        } else if(q==1) {
            u[0]=128;
            assert(!draw(p,7) && a->cooldown && s_adaptive.stats.escapes==1);
        } else if(q==2) {
            rs.tw_mask_x=1;
            assert(!draw(p,7) && a->cooldown);
            rs.tw_mask_x=0;
        } else {
            spoilt=0;
            imgc_slot_drop(g->off/128);
            assert(!g->valid && spoilt==1);
            pinned_slots=15;
            assert(adaptive_space(32)==-1);
            /* Exhaustion of the compact quota must still bind a full page. */
            pinned_slots=0;
            s_adaptive.admissions=HY_BUDGET;
            assert(!draw(p,7) && s_adaptive.stats.busy==1 && s_adaptive.stats.quota==1 && a->cooldown);
        }
    }
    reset();
    for(int i=0;i<4;i++) s_slots[i]=(TexSlot){.valid=1,.tpx=-2};
    s_imgc[0]=(ImgEnt){.valid=1,.depth=8,.order=5};
    owner_fill(0,512,1);
    assert(adaptive_space(32)==-1 && s_imgc[0].valid);
    /* Compare both compact sizes against a block scan for every subset
     * of the nine legal mip regions, including isolated small levels. */
    const int starts[]={0,32,64,96,104,112,120,122,124};
    for (int bits=0;bits<512;++bits) {
        owner_fill(0,128,0);
        for (int k=0;k<9;++k) if (bits>>k & 1) owner_fill(starts[k],32>>(2*(k/3)),1);
        for (int n=32;n<=64;n*=2) {
            int want=-1;
            for (int j=0;j<128;j+=n) {
                int b=0;
                while (b<n && !imgc_owner(j+b)) ++b;
                if (b==n) { want=j; break; }
            }
            assert(adaptive_space(n)==want);
        }
    }
    churn_test();
    /* one hot page and bursts of four streaming pages, against the oldest slot of four */
    unsigned oldest=0, clock=0; struct { int page; unsigned used; } lru[4]={{-1,0},{-1,0},{-1,0},{-1,0}};
    reset();
    for(int i=0;i<64;i++) for(int j=0;j<9;j++) {
        const int page=j<5 ? 320 : 384+64*((i*4+j-5)%10);
        texture_slot(page,0,0);
        int at=0;
        for(int k=0;k<4;k++) { if(lru[k].page==page) { at=k; break; } if(lru[k].used<lru[at].used) at=k; }
        oldest+=lru[at].page!=page; lru[at].page=page; lru[at].used=++clock;
    }
    printf("Emotion cache: burst uploads %u -> %u\n",oldest,transferred/32768);
    assert(transferred/32768<oldest && ep_stats.cost_changed);
    reset();
    memset(s_heat,0,sizeof s_heat);
    texture_slot(320,0,1);
    texture_slot(448,0,0);
    texture_slot(512,0,0);
    pinned_slots=1;
    assert(residency_choose(1)==2 && ep_stats.cost_pins);
    pinned_slots=2;
    assert(residency_choose(1)==2);
    pinned_slots=15;
    assert(residency_choose(2)<0 && ep_stats.cost_forced);
    pinned_slots=3;
    residency_touch(page_key(448,0,0),2);
    assert(residency_choose(1)==3 && ep_stats.cost_reads);
    s_world.state=1; s_world.clock=s_slots[2].used;
    assert(residency_choose(1)==2);
    s_world.state=0;
    s_use_clock+=129;
    assert(residency_choose(1)==2);
    pinned_slots=0;
    assert(residency_choose(2)==0);
    churn_test();
    reset();
}
""")
        # The packed vertex input (points.c): the two MMI instructions, lane by
        # lane, against the scalar sign extension for every halfword.
        native = source("game/platform/points.c")
        assert '"pcgth $8, $0, %0\\n"' in native and '"pextlh $9, $8, %0\\n"' in native and '"qmtc2 $9, $vf11\\n"' in native
        assert "const u64 xyz = xy | (u64)(u16)z << 32;" in native
        assert all(f"vertex(g[{i}], {z}, at[{i}], view[{i}]);" in native for i, z in enumerate(("g[3]", "g[3] >> 16", "g[4]")))
        run(cc, tmp, "mmi_vertices", include + r"""
typedef union { uint16_t h[8]; int32_t w[4]; uint64_t d[2]; } Reg;
static Reg pcgth(Reg s, Reg t) { Reg r; for (int i=0;i<8;++i) r.h[i] = (int16_t)s.h[i] > (int16_t)t.h[i] ? 0xFFFF : 0; return r; }
static Reg pextlh(Reg s, Reg t) { Reg r; for (int i=0;i<4;++i) { r.h[2*i] = t.h[i]; r.h[2*i+1] = s.h[i]; } return r; }
int main(void)
{
    for (uint32_t v = 0; v < 65536; ++v)
        for (int k = 0; k < 6; ++k) {
            static const uint32_t other[6] = { 0, 1, 0x7FFF, 0x8000, 0xFFFF, 0x1234 };
            const uint32_t o = other[k], g[5] = { v | o << 16, o | v << 16, v | (v ^ o) << 16, o | v << 16, v | o << 16 };
            for (int i = 0; i < 3; ++i) {
                const uint32_t z = i == 2 ? g[4] : g[3] >> (16*i);
                const uint64_t xyz = g[i] | (uint64_t)(uint16_t)z << 32;
                Reg in = { .d = { xyz, 0x5555AAAA5555AAAAull } }, zero = { .d = { 0, 0 } };   /* (the upper half is not ours) */
                const Reg out = pextlh(pcgth(zero, in), in);
                const int16_t zs[3] = { (int16_t)g[3], (int16_t)(g[3] >> 16), (int16_t)g[4] };
                assert(out.w[0] == (int16_t)g[i] && out.w[1] == (int16_t)(g[i] >> 16) && out.w[2] == zs[i] && out.w[3] == 0);
            }
        }
    return 0;
}
""")
        run(cc, tmp, "emotion_pool", include + pool_host() + r"""
#include <stdio.h>
int main(void) {
    EpHandle h=0;
    assert(ep_tick(0));
    ep_sample(25,100); assert(!ep_stats.pressure && !ep_tick(59) && ep_tick(60));
    ep_sample(24,100); assert(ep_stats.pressure==EP_ELEVATED && ep_shelf_limit(100)==50);
    ep_sample(14,100); assert(ep_stats.pressure==EP_HIGH && ep_shelf_limit(100)==25);
    ep_sample(7,100); assert(ep_stats.pressure==EP_CRITICAL && !ep_shelf_limit(100));
    ep_sample(9,100); assert(ep_stats.pressure==EP_CRITICAL);
    ep_sample(10,100); assert(ep_stats.pressure==EP_HIGH);
    ep_sample(26,100); assert(ep_stats.pressure==EP_ELEVATED);
    ep_sample(27,100); assert(!ep_stats.pressure && ep_stats.minimum==7);
    assert(ep_tick(UINT32_MAX-10) && !ep_tick(10) && ep_tick(49));
    unsigned char *p=ep_open(&h,EP_WORK,128);
    assert(p && !((uintptr_t)p&63));
    assert(ep_take(h,1,1)==p && ep_take(h,64,64)==p+64 && !ep_take(h,1,1));
    EpHandle old=h;
    assert(ep_pin(h)==p && ep_pin(h)==p);
    p[127]=42;
    assert(ep_release(&h) && !h && ep_stats.pending==1 && !ep_pin(old));
    assert(ep_unpin(old) && p[127]==42 && ep_stats.bytes==128);
    assert(ep_unpin(old) && !ep_stats.bytes && !ep_stats.pending);
    assert(ep_open(&h,EP_LAND,32) && h!=old && !ep_unpin(old) && !ep_release(&old));
    assert(!ep_take(h,3,3) && !ep_take(h,UINT32_MAX,1) && ep_release(&h));
    EpHandle ids[EP_SLOTS]={0};
    for (unsigned i=0;i<EP_SLOTS;i++) assert(ep_open(&ids[i],EP_WORK,10));
    assert(!ep_open(&h,EP_MIP,64) && ep_stats.exhausted==1);
    ep_group_release(ids,EP_SLOTS);
    { /* what an earlier mission opened and kept */
        EpHandle land=0, shelf=0; uint32_t kept[EP_OWNERS];
        assert(ep_open(&land,EP_LAND,64) && ep_open(&shelf,EP_SHELF,128));
        ep_from_before(kept); assert(!kept[EP_LAND] && !kept[EP_SHELF]);
        ep_next_era(); assert(ep_release(&land) && ep_open(&land,EP_LAND,256));
        ep_from_before(kept); assert(!kept[EP_LAND] && kept[EP_SHELF]==128);
        assert(ep_release(&land) && ep_release(&shelf));
        ep_from_before(kept); assert(!kept[EP_SHELF]);
    }
    void *parts[4]; const uint32_t sizes[]={7,64,5,129};
    max_block=128;
    assert(!ep_group(ids,parts,sizes,4,EP_LAND));
    for (int i=0;i<4;i++) assert(!ids[i] && !parts[i]);
    assert(!ep_stats.bytes && !ep_stats.count && !ep_stats.pending);
    for (int i=0;i<10000;i++) {
        max_block=i&1 ? 256 : 4096;
        assert(ep_group(ids,parts,sizes,4,EP_LAND));
        assert(ep_stats.count==(i&1 ? 4 : 1));
        for (int j=0;j<4;j++) {
            assert(!((uintptr_t)parts[j]&63));
            memset(parts[j],j,sizes[j]);
        }
        ep_group_release(ids,4);
        assert(!ep_stats.live[EP_LAND] && !ep_stats.count);
    }
    printf("Emotion Pool: 10000 mixed groups, 64 descriptors, rollback and deferred release OK\n");
}
""")
        run(cc, tmp, "terrain_demand", include + pool_host()
            + source("game/include/ac3/far_vu.h") + source("runtime/src/gs/gs_terrain_demand.h") + r"""
#include <stdio.h>
int main(void) {
    FarVuFrame f = {.h=128};
    f.r[2][2]=1;
    float v[8]={0,0,-10,1, 0,0,10,1};
    FarVuTile t={.verts=v,.nv=2};
    demand_request(3); demand_request(7); demand_request(DEMAND_LAYERS);
    assert(s_demand.requests==136 && !s_demand.previous);
    demand_finish();
    assert(s_demand.previous==136 && !s_demand.requests && ep_stats.pictures==1);
    demand_finish(); assert(!s_demand.previous && ep_stats.pictures==1);
    demand_request(2); demand_reset(); assert(!s_demand.requests);
    ep_sample(7,100); assert(demand_pressure());
    ep_sample(60,100); assert(!demand_pressure());
    t.o[2]=1024; t.radius=1;              /* (256 units) */
    assert(demand_near(&f,&t,1,65536));
    t.o[2]=2816;
    assert(!demand_near(&f,&t,1,65536));  /* sphere crosses the safety margin */
    t.o[2]=1024;
    FarVuTile batch[]={t,t};
    batch[1].o[2]=8000;
    assert(!demand_near(&f,batch,2,65536));
    t.clip=1; assert(!demand_near(&f,&t,1,65536));
    t.clip=0; f.r[2][2]=1.25f; assert(!demand_near(&f,&t,1,65536));
    f.r[2][2]=1; t.radius=0; assert(!demand_near(&f,&t,1,65536));
    /* said of a tile, it holds for its farthest corner: a quarter short of the first smaller level */
    unsigned yes=0;
    t.radius=1;
    for (int i=1;i<60000;i+=53) {
        t.o[2]=(float)i;
        if (demand_near(&f,&t,1,65536)) { ++yes; assert(t.o[2]+10 < 32.f*f.h); }
    }
    assert(yes>40);
}
""")
        run(cc, tmp, "cloud_samples", include + r"""
typedef struct { uint32_t rgba[4]; } GsPuff;
""" + region(source("runtime/src/gs/gs_clouds.c"), "static inline unsigned puff_colours(", "void gsb_puffs(") + r"""
int main(void) {
    for (unsigned i=0;i<256;++i) {
        GsPuff p;
        for (int j=0;j<4;++j) p.rgba[j]=((i>>(2*j))&3)*0x40000001u;
        const unsigned mask=puff_colours(&p);
        assert((!i)==(!mask));
        if (!mask) continue;
        unsigned written=1, last=~0u;
        for (int j=0;j<4;++j) {
            if (mask & (1u<<j)) { ++written; last=p.rgba[j]; }
            assert(last==p.rgba[j]); written+=2;
        }
        assert(written==10+((mask>>1)&1)+((mask>>2)&1)+(mask>>3));
    }
    const GsPuff invisible={{0xabcdef,0xffffff,0x345,0}};
    assert(!puff_colours(&invisible));
}
""")
        run(cc, tmp, "mip_lut", source("tools/tests/mip_lut.c").replace('#include "gs_mip.h"', source("runtime/src/gs/gs_mip.h")))
        run(cc, tmp, "mip_layers", include + "static uint32_t display_spare(uint32_t steady, uint32_t least, uint32_t most) { (void)least; (void)most; return steady; }\n" + demand + r"""
#include <stdio.h>
#define AC3_CLOCK_H
static int s_flip_pending; static volatile uint32_t s_started;
static uint32_t prof_now(void) { return 7; }
static uint32_t s_heat[128]; /* cost history reset at map entry */
static uint32_t s_img_frame = 1, s_tile_ver[128];
static uint16_t vram[512][1024];
static unsigned reads;
static void vram_read(int x, int y, int w, int h, uint16_t *d, int stride)
{
    ++reads;
    for (int j = 0; j < h; ++j) memcpy(d + j * stride, &vram[y + j][x], 2u * (unsigned)w);
}
static void vram_prefetch(int x, int y, int w, int h) { }
static uint32_t page_ver[32];
static uint32_t page_version(int x, int y, int depth) { return page_ver[(x >> 6) | (y >> 8) << 4]; }
static const uint16_t *page_at(int x) { static uint16_t p[256][64]; for (int j = 0; j < 256; ++j) memcpy(p[j], &vram[j][x], 128); return p[0]; }
""" + source("runtime/src/gs/gs_mip.h") + source("runtime/src/gs/gs_mip_cells.c") + r"""
static uint32_t rng = 99;
static uint32_t rnd(uint32_t n) { rng = rng * 1664525u + 1013904223u; return (rng >> 8) % n; }
typedef struct { uint32_t uv0, uv1, uv2; } Quad;
/* a map: every quad's cells show its own palette in the layer its pair has */
static int whole(const Quad *q, int n)
{
    int alone = 0;
    for (int i = 0; i < n; ++i) {
        const int li = mpl_find(q[i].uv1 >> 16 & 31, q[i].uv0 >> 16);
        if (li < 0) { ++alone; continue; }
        const MipLayer *l = &s_mpl[li];
        assert(li < s_nmpl && l->page == (q[i].uv1 >> 16 & 31) && l->npal <= MPL_PALS && l->ntile <= MPL_TILES);
        const uint32_t uv[4] = { q[i].uv0 & 0xFFFF, q[i].uv1 & 0xFFFF, q[i].uv2 & 0xFFFF, q[i].uv2 >> 16 };
        uint32_t lo[2] = { 255, 255 }, hi[2] = { 0, 0 };
        for (int k = 0; k < 4; ++k) for (int a = 0; a < 2; ++a) {
            const uint32_t c = uv[k] >> (8 * a) & 255;
            if (c < lo[a]) lo[a] = c;
            if (c > hi[a]) hi[a] = c;
        }
        for (uint32_t v = lo[1]; v <= hi[1]; ++v) for (uint32_t u = lo[0]; u <= hi[0]; ++u)
            assert(l->clut[l->cell[(v >> 3) * 32 + (u >> 3)]] == (q[i].uv0 >> 16));
    }
    return alone;
}
static void map(const Quad *q, int n)
{
    gsb_mip_map_begin();
    for (int i = 0; i < n; ++i) gsb_mip_map_quad(q[i].uv0, q[i].uv1, q[i].uv2);
    gsb_mip_map_end();
}
static Quad quad(uint32_t page, uint32_t clut, uint32_t u, uint32_t v, uint32_t w, uint32_t h)
{
    return (Quad){ clut << 16 | v << 8 | u, page << 16 | v << 8 | (u + w), (uint32_t)((v + h) << 8 | u) | (uint32_t)((v + h) << 8 | (u + w)) << 16 };
}
int main(void)
{
    static Quad q[4096];
    int n = 0;
    assert(mpl_find(6, 20) < 0);
    /* a tile page: 16 cells of 64 texels, each its own palette: one layer */
    for (uint32_t k = 0; k < 16; ++k) q[n++] = quad(6, (256 + k) << 6 | 20, (k & 3) * 64, (k >> 2) * 64, 63, 63);
    map(q, n);
    assert(g_mip_layers == 1 && g_mip_layer_pairs == 16 && !g_mip_pairs_alone && !whole(q, n));
    assert(mpl_find(6, 0x1234) < 0 && mpl_find(7, 256u << 6 | 20) < 0);
    /* the same cell under two palettes: two layers; an 8-bit page: none */
    q[n++] = quad(6, 300u << 6 | 20, 60, 60, 8, 8);
    q[n++] = quad(6 | 0x80, 301u << 6 | 20, 0, 0, 63, 63);
    map(q, n);
    assert(g_mip_layers == 2 && whole(q, n) == 1);
    /* random maps, past every limit too */
    for (int t = 0; t < 60; ++t) {
        n = 1 + (int)rnd(4000);
        const uint32_t pages = 1 + rnd(12), pals = 1 + rnd(t % 5 == 4 ? 500 : 60);
        for (int i = 0; i < n; ++i) {
            const uint32_t w = rnd(64), h = rnd(64);
            q[i] = quad(5 + rnd(pages), (rnd(pals) << 6) | (t & 1 ? 20 : rnd(64)), rnd(256 - w), rnd(256 - h), w, h);
        }
        map(q, n);
        const int alone = whole(q, n);
        assert(g_mip_layers <= MPL_MAX && (!g_mip_pairs_alone) == !alone);
    }
    /* the colours' version: the fog bands' rows from the nearest band's, a
     * blinking entry never followed, colours that stay after MPL_SETTLE */
    n = 0;
    for (uint32_t k = 0; k < 16; ++k) q[n++] = quad(6, (256 + k) << 6 | 20, (k & 3) * 64, (k >> 2) * 64, 63, 63);
    map(q, n);
    MipLayer *l = &s_mpl[0];
    for (int k = 0; k < 16; ++k) { vram[256 + k][320] = 7; vram[384 + k][320] = (uint16_t)(100 + k); }
    s_fog_recent = 3;
    const uint32_t first = mpl_version(l);
    for (int f = 0; f < 40; ++f) { ++s_img_frame; vram[256][320] = (uint16_t)f; ++s_tile_ver[69]; reads = 0; assert(mpl_version(l) == first && !reads); }
    for (int f = 0; f < 40; ++f) { ++s_img_frame; vram[384][321] = (uint16_t)(f + 1); ++s_tile_ver[101]; assert(mpl_version(l) == first && mpl_version(l) == first); }
    for (int f = 1; f < MPL_SETTLE; ++f) { ++s_img_frame; assert(mpl_version(l) == first); }
    ++s_img_frame;
    const uint32_t then = mpl_version(l);
    assert(then != first);
    vram[384][321] = 0; ++s_tile_ver[101]; ++s_img_frame;
    assert(mpl_version(l) == then);
    vram[384][321] = 40; ++s_tile_ver[101]; ++s_img_frame;       /* (back before it settled) */
    assert(mpl_version(l) == then);
    for (int f = 0; f < 20; ++f) { ++s_img_frame; assert(mpl_version(l) == then); }
    /* the work: waits for a map's first fog copy, a slice a frame, the same
     * as at once, gives way to another layer when its page keeps changing */
    s_fog_recent = 0;
    s_mpl_waits = 2;
    ++s_img_frame;
    assert(mpl_early(l) && mpl_early(l));
    ++s_img_frame;
    assert(mpl_early(l) && mpl_early(l));
    ++s_img_frame;
    assert(!mpl_early(l));                                       /* (two frames without: this map has no such copies) */
    s_mpl_waits = 2; s_fog_recent = 3;
    assert(!mpl_early(l));
    for (int y = 0; y < 256; ++y) for (int x = 0; x < 64; ++x) vram[y][384 + x] = (uint16_t)rnd(65536);
    for (int k = 0; k < 16; ++k) for (int i = 0; i < 16; ++i) vram[384 + k][320 + i] = (uint16_t)rnd(65536);
    /* (a second page of 16 cells: two layers) */
    for (uint32_t k = 0; k < 16; ++k) q[n++] = quad(7, (256 + k) << 6 | 20, (k & 3) * 64, (k >> 2) * 64, 63, 63);
    map(q, n);
    assert(s_nmpl == 2);
    s_mpl_first = 0; s_fog_recent = 3;
    int frames = 0;
    while (!s_mpl[0].lv_ok) { mpl_pump(); mpl_pump(); assert(!s_mpl[1].lv_ok); ++s_img_frame; assert(++frames < 60); }
    assert(frames >= 3);
    {
        static uint8_t a[3][8192];
        const uint8_t *lv = mpl_levels(0);
        for (int k = 0; k < 16; ++k) {
            mip_down(2, (const uint8_t *)page_at(384), 256, 256, a[0], &vram[384 + k][320]);
            mip_down(2, a[0], 128, 128, a[1], &vram[384 + k][320]);
            mip_down(2, a[1], 64, 64, a[2], &vram[384 + k][320]);
            for (int y = 0; y < 32; ++y) assert(!memcmp(&a[0][((k >> 2) * 32 + y) * 64 + (k & 3) * 16], &lv[((k >> 2) * 32 + y) * 64 + (k & 3) * 16], 16));
            for (int y = 0; y < 16; ++y) assert(!memcmp(&a[1][((k >> 2) * 16 + y) * 32 + (k & 3) * 8], &lv[8192 + ((k >> 2) * 16 + y) * 32 + (k & 3) * 8], 8));
            for (int y = 0; y < 8; ++y) assert(!memcmp(&a[2][((k >> 2) * 8 + y) * 16 + (k & 3) * 4], &lv[8192 + 2048 + ((k >> 2) * 8 + y) * 16 + (k & 3) * 4], 4));
        }
    }
    /* the second page changes at every frame: it never holds up the first,
     * whose own change is worked out again, its old levels there meanwhile */
    const uint32_t old = s_mpl[0].lv_ver;
    uint8_t saved[MPL_BYTES];
    memcpy(saved, mpl_levels(0), sizeof saved);
    for (int y=0;y<256;++y) memset(&vram[y][384],0,64*sizeof(uint16_t));
    ++page_ver[6];
    for (int f = 0; f < 40 && s_mpl[0].lv_ver == old; ++f) {
        ++page_ver[7]; ++s_img_frame; mpl_pump();
        assert(s_mpl[0].lv_ok && !s_mpl[1].lv_ok);
        if (s_mpl[0].lv_ver == old) assert(!memcmp(saved, mpl_levels(0), sizeof saved));
    }
    assert(memcmp(saved, mpl_levels(0), sizeof saved));
    assert(s_mpl[0].lv_ver != old);
    for (int f = 0; f < 40; ++f) { ++s_img_frame; mpl_pump(); }
    assert(s_mpl[1].lv_ok && !s_mpj.layer && g_mip_layers_made == 3);
    reads = 0; ++s_img_frame; mpl_pump(); assert(!reads);
    /* a map's first pictures: both within a few */
    map(q, n);
    for (frames = 0; !(s_mpl[0].lv_ok && s_mpl[1].lv_ok); ++frames) { s_fog_recent = 3; ++s_img_frame; mpl_pump(); assert(frames < 8); }
    /* Swap cell ownership while page and palette bytes stay the same. */
    n=2; q[0]=quad(6,20,0,0,63,63); q[1]=quad(6,21,64,0,63,63);
    map(q,n); const uint32_t tag=mpl_version(s_mpl);
    q[1]=quad(6,21,128,0,63,63); map(q,n); assert(tag!=mpl_version(s_mpl));
    s_mpj.layer=1; max_block=4096;
    gsb_mip_map_begin(); gsb_mip_map_quad(20u<<16,6u<<16,0); gsb_mip_map_end();
    assert(!s_mpj.layer && !s_nmpl && !s_mpl && !s_mpl_lv && mpl_find(6,20)<0);
    assert(!g_mip_layers && !g_mip_layer_pairs && g_mip_pairs_alone==1);
    max_block=UINT32_MAX; map(q,n); assert(g_mip_layers==1);
    return 0;
}
""")
        layout = (region(core, "#define IMG_PAGE", "#define K_DIMX")
                  + region(core, "#define STAGE_BLK", "/* ---- the GS stream"))
        # The EE compiler predefines mips in the default GNU dialect.
        run(cc, tmp, "gs_map_staging", include + pool_host() + "#ifndef mips\n#define mips 1\n#endif\n" + layout + r"""
#define rt_fatal(...) abort()
#define REP_SLOTS 20
""" + region(source("runtime/src/gs/gs_check.c"), "static void gs_map_check_one", "#ifdef AC3_TEST_SCRIPT")
        + region(source("runtime/src/gs/gs_texrep.c"), "static int rep_slots_fit(", "/* at a frame's start") + r"""
typedef struct { int valid, x, y, w, h; } HiresTarget;
static HiresTarget s_hr[2] = {{1, 5, 3, 640, 257}, {1, 5, 260, 640, 249}};
static int s_hr_off, resets, from_ram, copies;
static uint16_t src[512][1040];
static uint8_t seen[512][1024];
static void state_forget(void) { ++resets; }
static void stage_into(int t, int x, int y, int w, int h, const uint16_t *p, int stride)
{
    ++copies;
    assert(w > 0 && h > 0 && h <= STAGE_H);
    assert(((x+w+7)&~7) - (x&~7) <= STAGE_W);
    assert(y >= s_hr[t].y && y+h <= s_hr[t].y+s_hr[t].h);
    assert(stride == 1040 && p == (from_ram ? &src[y-1][x-2] : NULL));
    for (int j=y; j<y+h; ++j) for (int i=x; i<x+w; ++i) assert(!seen[j][i]++);
}
""" + region(source("runtime/src/gs/gs_targets.c"), "static void targets_load_piece(", "/* Split the toroidal") + r"""
int main(void)
{
    gs_map_check();
    assert(sizeof s_map == 32);
    for (int i=0; i<16; ++i) {
        const int hd=i&1, fy=(i&2 ? 2 : 1)<<16, samples=i&4 ? 4 : 1;
        s_map = *gs_layout(hd, fy, samples, i&8);
        assert(s_map.slots == (hd ? 33 : (i&6)!=6 ? 41 : i&8 ? 24 : 21));
        assert(STAGE_BLK + STAGE_W * STAGE_H / 128 == CLUT_BLK);
        assert(TEXC_BLOCK0+TEXC_SLOT_BLKS*s_map.slots <= IMG_BLK);
        if (s_map.samples) assert(rep_slots_fit() == 10);
        if (s_map.samples && s_map.stage_shift) assert(STAGE_W == 256 && STAGE_H == 64);
    }
    for (int i=0;i<16;i++) {
        const int hd=i&1, fy=(i&2 ? 2 : 1)<<16, samples=i&4 ? 4 : 1;
        s_map=*gs_layout(hd,fy,samples,i&8);
        assert(s_map.slots==(hd ? 33 : (i&6)!=6 ? 41 : i&8 ? 24 : 21));
        if (s_map.stage_shift) {
            assert(post_scratch(&s_map,0)==240 && post_scratch(&s_map,1)<0 && post_scratch(&s_map,-1)<0);
            assert(POST_PAGES==16 && 240+POST_PAGES<=STAGE_BLK/32);
            --s_map.clut_blk; assert(post_scratch(&s_map,0)<0);
            ++s_map.clut_blk; ++s_map.stage_blk; assert(post_scratch(&s_map,0)<0);
            --s_map.stage_blk; s_map.samples=0; assert(post_scratch(&s_map,0)<0);
        } else assert(post_scratch(&s_map,0)==STAGE_BLK/32);
    }
    for (int small=0; small<2; ++small) for (from_ram=0; from_ram<2; ++from_ram) {
        s_map = *gs_layout(0, 2<<16, 2, small);
        memset(seen,0,sizeof seen); resets=0;
        targets_load_piece(2,1,1000,510,from_ram ? src[0] : NULL,1040);
        assert(resets==1);
        for (int y=0;y<512;++y) for (int x=0;x<1024;++x)
            assert(seen[y][x] == (x>=5 && x<645 && y>=3 && y<509));
        /* An aligned stage-width transfer needs one packet. An unaligned
         * prefix still fits when its padding is included in the width. */
        for (int pad=0;pad<8;++pad) for (int extra=0;extra<2;++extra) {
            memset(seen,0,sizeof seen); copies=0;
            targets_load_piece(8+pad,3,STAGE_W-pad+extra,1,from_ram ? &src[2][6+pad] : NULL,1040);
            assert(copies==1+extra);
            for (int x=0;x<645;++x) assert(seen[3][x]==(x>=8+pad && x<8+STAGE_W+extra));
        }
    }
    return 0;
}
""")
        # Actual layer generation, negative/positive memos, allocation and upload.
        # The footprint is synthetic. The host mocks VRAM, pins and the GS sink.
        cache = source("runtime/src/gs/gs_texcache.c")
        run(cc, tmp, "mip_capacity", include + "static uint32_t display_spare(uint32_t steady, uint32_t least, uint32_t most) { (void)least; (void)most; return steady; }\n" + pool_host() + layout
            + source("game/include/ac3/far_vu.h") + source("runtime/src/gs/gs_terrain_demand.h") + r"""
#include <stdio.h>
#define AC3_NATIVE_PS2
#define AC3_TEST_SCRIPT
#define rt_log printf
""" + source("runtime/src/gs/gs_trace.h") + r"""
#define AC3_CLOCK_H
static int s_flip_pending; static volatile uint32_t s_started;
static uint32_t prof_now(void) { return 7; }
#define TMEMO_N 8
#define GS_PSM_4 20
#define ad(...) ((void)0)
static int g_gs_mipmaps=1;
static uint32_t s_heat[128]; /* cost history reset at map entry */
static struct { int valid, slot; } s_tmemos[TMEMO_N];
static uint32_t s_page_epoch, s_img_frame=1, s_imgc_epoch=1, s_tile_ver[128];
static unsigned uploads, palette, page;
static int expecting;
static void vram_prefetch(int x,int y,int w,int h) {}
static void vram_read(int x,int y,int w,int h,uint16_t *d,int stride)
{
    for (int j=0;j<h;++j) for (int i=0;i<w;++i)
        d[j*stride+i] = (uint16_t)((y+j)*521+(x+i)*43+(h==1 ? palette : page));
}
static uint32_t page_version(int x,int y,int depth) { return s_tile_ver[(x>>6)+(y>>6)*16]; }
""" + source("game/platform/ps2/hardware_stats.h") + "\nstruct hardware_stats hw_stats;\n"
        + region(cache, "typedef struct {", "static inline uint64_t span_mask")
        + "static uint32_t s_clut_frame;\n"
        + region(cache, "static uint32_t s_frame_clock", "static inline unsigned chash_of")
        + region(image, "#define IMGC_N", "static void imgc_layout(")
        + region(image, "/* A miss is only valid", "/* The regular build reports")
        + region(image, "static inline int imgc_pinned(", "static void imgc_upload(")
        + source("runtime/src/gs/gs_mip.h") + source("runtime/src/gs/gs_mip_cells.c")
        + region(image, "static int pmip_find(", "/* The terrain's pages") + r"""
static void texrep_upload(int blk,int tbw,int psm,int y,int w,int h,const uint8_t *p,int row)
{
    int l=uploads++%3, off=blk-TEXC_BLOCK0;
    assert(tbw==2 && psm==20 && !y && w==(128>>l) && h==w && row==w/2);
    assert(off>=0 && off+(32>>(2*l))<=TEXC_SLOTS*TEXC_SLOT_BLKS);
    assert((pinned_slots>>(off/128))&1);
    for (int i=0;i<(32>>(2*l));++i) assert(imgc_owner(off+i)==imgc_id(off)+1);
    const uint8_t *src=expecting>=0 ? mpl_levels(expecting) : s_mp_lv;
    assert(p==src+(l==0 ? 0 : l==1 ? 8192 : 10240));
}
""" + image[image.index("static inline int mip_memo_at("):] + r"""
static int ask(int i)
{
    const int pg=6+i%8;
    expecting=mpl_find(pg,((128+i)<<6)|20);
    int b[3]; uint64_t used=1, old=pinned_slots;
    int ok=page_mips(pg*64,0,320,128+i,b,&used);
    assert(pinned_slots==old);
    if (!ok) { assert(used==1); return 0; }
    for (int l=0;l<3;++l) {
        const int off=b[l]-TEXC_BLOCK0;
        assert(used==(1ull | (1ull<<(off/128))));
        const ImgEnt *g=&s_imgc[imgc_id(off)];
        assert(g->valid && g->w==l+1 && g->frame==s_img_frame && g->off==off);
    }
    return 1;
}
static void footprint(int room,int base)
{
    s_map=*gs_layout(0,2<<16,2,room!=0);
    s_post_slots=room<2;
    unsigned capacity=(TEXC_SLOTS-base)*3, want=capacity<9 ? capacity : 9;
    memset(s_slots,0,sizeof s_slots); imgc_reset(); ++s_img_frame;
    for (int j=0;j<base;++j)
        s_slots[j]=(TexSlot){.valid=1,.head=j,.tpx=j*64,.used=++s_use_clock};
    pinned_slots=(1ull<<base)-1;
    memset(&hw_stats,0,sizeof hw_stats); uploads=0;
    for (int f=0;f<3;++f) {
        ++s_img_frame;
        for (int pass=0;pass<4;++pass) for (int i=0;i<9;++i) assert(ask(i)==(i<want));
        assert(uploads==3*want);
    }
    assert(hw_stats.mip_pressure==3*(9-want) && hw_stats.mip_pressure_repeats==9*(9-want));
    assert(!hw_stats.mip_deferred && hw_stats.mip_missing==12*(9-want));
    assert(hw_stats.mip_memo_hits==9*want && hw_stats.mip_memo_hits+hw_stats.mip_asks==108);
    printf("mip pressure fixture: %d slots, %d base, %u/9 chains, %u/108 misses, %u uploads\n",
           TEXC_SLOTS,base,want,hw_stats.mip_missing,uploads);
}
int main(void)
{
    for (int n=128;n<=256;n*=2) {
        for (int i=0;i<MPL_MAX;++i) assert(mip_memo_at(i,0,n)==i);
        for (unsigned k=0;k<65536;++k) {
            const int index=mip_memo_at(-1,k<<16,n);
            assert(index>=MPL_MAX && index<n);
        }
    }
    max_block=55000;   /* 96,768 bytes cannot fit in one piece */
    gsb_mip_map_begin();
    for (int i=0;i<9;++i) gsb_mip_map_quad((unsigned)((128+i)*64+20)<<16,(6+i%8)<<16,0xffffffffu);
    gsb_mip_map_end(); assert(s_nmpl==9);
    assert(ep_stats.count==9 && ep_stats.live[EP_MIP]==9*MPL_BYTES && !ep_stats.live[EP_WORK]);
    for (int i=0;i<70;++i) { ++s_img_frame; mpl_pump(); }
    for (int i=0;i<9;++i) assert(s_mpl[i].lv_ok);
    footprint(0,18); footprint(1,21); footprint(1,18);
    footprint(2,18); assert(!hw_stats.mip_missing);
    /* A real slot retirement invalidates even a same-picture memo. */
    const int li=mpl_find(6,128*64+20);
    int e[3]; assert(pmip_find(384,0,-1-li,s_mpl[li].lv_ver,e));
    imgc_slot_drop(s_imgc[e[0]].off/128);
    assert(ask(0) && uploads==30);
    /* Raw pairs use the one-build quota. CLUT changes may not hit the
     * prior chain, and restoring the palette must find it even then. */
    ++s_img_frame; assert(ask(9) && uploads==33 && expecting<0);
    assert(ask(9) && uploads==33);
    palette++; ++s_tile_ver[37];
    assert(!ask(9) && !ask(9) && hw_stats.mip_deferred==2);
    palette--; ++s_tile_ver[37]; assert(ask(9) && uploads==33);
    ++s_img_frame; page++; ++s_tile_ver[7]; assert(ask(9) && uploads==36);
    g_gs_mipmaps=0; assert(!ask(0)); g_gs_mipmaps=1;
    assert(s_memo_checks && !s_memo_bad);
    /* Raw hits are legal during a multi-frame layer build. Scripted
     * rechecks must not overwrite that job's source with the raw page. */
    s_mpj.layer=li+1;
    memset(s_mp_page,0x55,sizeof s_mp_page);
    for (int i=0;i<32;++i) { ++s_img_frame; assert(ask(9) && uploads==36); }
    for (int i=0;i<64*256;++i) assert(s_mp_page[i]==0x5555);
    s_mpj.layer=0;
    /* Reset and request during a partial layer refresh. This is neither
     * a failed GS reservation nor a spent on-demand CPU quota. */
    imgc_reset(); s_mpl[li].lv_ok=0;
    assert(!ask(0) && !ask(0) && hw_stats.mip_pending==2);
    assert(hw_stats.mip_missing==hw_stats.mip_deferred+hw_stats.mip_pending+
           hw_stats.mip_early+hw_stats.mip_pinned+hw_stats.mip_pressure+hw_stats.mip_pressure_repeats);
    gsb_mip_map_begin(); gsb_mip_map_end();
    assert(!ep_stats.count && !ep_stats.bytes && !ep_stats.bad);
    gsb_mip_map_begin();
    for (int i=0;i<9;++i) gsb_mip_map_quad((unsigned)((128+i)*64+20)<<16,(6+i%8)<<16,0xffffffffu);
    gsb_mip_map_end(); assert(s_nmpl==9);
    s_fog_recent=3;
    gsb_mip_map_vote(6+7,(128+7)*64+20,300); gsb_mip_map_vote(6,0x1234,9);   /* (the ground round the start; a pair of no layer) */
    assert(s_mpl[7].start==300 && !s_mpl[7].waiting);
    ++s_img_frame; mpl_pump();
    assert(ep_stats.priority==1 && s_mpl[7].lv_ok && !s_mpl[0].lv_ok);
    FarVuTable prev={{4,4,7,9},{1,0,0,0}}, cur={{4,8,4,7},{0,1,1,0}};
    assert(far_align_table(&prev,4,&cur,4)==3);
    assert(cur.key[0]==4 && cur.op[0]==1 && cur.key[1]==4 && cur.op[1]==0);
    assert(cur.key[2]==7 && cur.key[3]==8 && cur.op[3]==1);
    assert(!far_align_table(&prev,4,&cur,4));
    const int active=s_mpj.layer;
    assert(active && s_mpj.ready);
    const int old_at=s_mpj.at;
    mip4_palette(s_mp_pals[s_mpl[active-1].cell[s_mp_order[old_at]]]);
    mpl_idle(0); assert(s_mpj.at==old_at);
    s_flip_pending=1; mpl_idle(0);
    assert(s_mpj.at>old_at && s_mpj.at<=old_at+4 && !s_mpl[active-1].lv_ok);
    mpl_idle(0); assert(ep_stats.jobs==1 && !s_mpj.ready);
    s_flip_pending=0;
    uint8_t order[MPL_MAX];
    mpl_vote(&s_mpl[3]); mpl_vote(&s_mpl[4]); mpl_vote(&s_mpl[4]);
    mpl_order(order,active-1);
    assert(order[0]==active-1 && order[1]==4 && order[2]==3);
    demand_request(5); demand_request(3); mpl_order(order,active-1);      /* (asked for in this picture: after the ones that waited) */
    assert(order[1]==4 && order[2]==3 && order[3]==5);
    s_mpl[2].start=900; mpl_order(order,active-1);                       /* (the start's ground: after the draws, before the rest) */
    assert(order[1]==4 && order[2]==3 && order[3]==2 && order[4]==5); s_mpl[2].start=0;
    demand_reset();
    const int cursor=s_mpj.at;
    volatile uint32_t field=0;
    s_mpj.ready=1; mpl_slice(0,&field,UINT32_MAX);
    assert(s_mpj.ready && cursor==s_mpj.at);
    ep_stats.pressure=1; mpl_slice(0,&field,0);
    assert(s_mpj.ready && cursor==s_mpj.at);
    ep_stats.pressure=0;
    mip4_palette(s_mp_pals[s_mpl[active-1].cell[s_mp_order[cursor]]]);
    mpl_slice(0,&field,0);
    assert(s_mpj.at>cursor && s_mpj.at<=cursor+64 && !s_mpl[active-1].lv_ok);
    assert(ep_stats.job_paced==1 && !s_mpj.ready);
    demand_request(4); demand_finish(); ++s_img_frame; mpl_pump();
    assert(!active || s_mpl[active-1].lv_ok);
    for (int i=0;i<70;++i) { ++s_img_frame; mpl_pump(); }
    for (int i=0;i<9;++i) assert(s_mpl[i].lv_ok);
    gsb_mip_map_begin(); gsb_mip_map_end();
    assert(!s_demand.previous && !s_mpj.layer && !ep_stats.bytes);
    /* Same nine synthetic layers, with a burst on a late layer. Compare
     * the builds alone with those helped along in waits, and check every byte. */
    unsigned cold[2];
    static uint8_t reference[9][MPL_BYTES];
    for (int pass=0;pass<2;++pass) {
        gsb_mip_map_begin();
        for (int i=0;i<9;++i) gsb_mip_map_quad((unsigned)((128+i)*64+20)<<16,(6+i%8)<<16,0xffffffffu);
        gsb_mip_map_end();
        assert(s_nmpl==9);
        memset(s_slots,0,sizeof s_slots); imgc_reset(); ++s_img_frame;
        pinned_slots=0; uploads=0; s_fog_recent=3;
        memset(&hw_stats,0,sizeof hw_stats);
        for (int f=0;f<40;++f) {
            ++s_img_frame;
            for (int i=0;i<9;++i) ask(i);
            for (int j=0;j<20;++j) ask(6);
            if (pass) mpl_slice(0,&field,0);
            demand_finish();
        }
        cold[pass]=hw_stats.mip_pending;
        assert(uploads==27 && !hw_stats.mip_pressure);
        for (int i=0;i<9;++i) {
            assert(s_mpl[i].lv_ok);
            if (!pass) memcpy(reference[i],mpl_levels(i),MPL_BYTES);
            else assert(!memcmp(reference[i],mpl_levels(i),MPL_BYTES));
        }
        gsb_mip_map_begin(); gsb_mip_map_end();
    }
    printf("mip warmup pending, alone and with slices: %u %u\n",cold[0],cold[1]);
    assert(cold[1]<=cold[0]);
    max_block=4096;
    gsb_mip_map_begin(); gsb_mip_map_quad(20u<<16,6u<<16,0); gsb_mip_map_end();
    assert(!s_nmpl && !ep_stats.count && !ep_stats.bytes);
    return 0;
}
""")
        run(cc, tmp, "mip_pins", include + r"""
static uint32_t s_img_frame;
#define TEXC_SLOTS_MAX 4
#define TEXC_SLOTS 4
#define TEXC_SLOT_BLKS 128
#define TMEMO_N 1

typedef struct { int valid, tpx, tpy, head, depth; uint32_t used; } TexSlot;
static TexSlot s_slots[4];
static struct { int valid, slot; } s_tmemos[1];
static int slot_span(int d) { return d == 0 ? 1 : d == 1 ? 2 : 4; }
static uint32_t s_use_clock, s_imgc_epoch, s_clut_frame, s_page_epoch;
static uint64_t pinned_slots;
static uint32_t s_frame_clock[8], s_frame_no;
static inline uint32_t clock_frames_ago(unsigned n) { return s_frame_clock[(s_frame_no - n + 1) & 7]; }
""" + region(image, "#define IMGC_N", "static void imgc_layout(")
        + region(image, "/* A miss is only valid", "static void imgc_reset(")
        + region(image, "/* why the next mip records go", "/* the page cache takes")
        + region(image, "static inline int imgc_pinned(", "static void imgc_upload(") + r"""
int main(void)
{
    int pos[3];
    {
        MipWait first={0}, frequent={0};
        uint32_t versions[5]={1,2,3,4,5};
        mip_wait(&first, 7, versions, 1, MW_QUOTA);
        mip_wait(&frequent, 0, versions, 1, MW_PRESSURE);
        for (int i=0;i<31;++i) mip_vote(&frequent, 1);
        assert(frequent.votes == 32 && frequent.reason==MW_PRESSURE && first.reason==MW_QUOTA);
        assert(mip_waiting(&frequent,0,versions) && !mip_waiting(&frequent,7,versions));
        for (int i=0;i<5;++i) {
            versions[i]++;
            assert(!mip_waiting(&frequent,0,versions));
            versions[i]--;
        }
        ++s_imgc_epoch;
        assert(!mip_waiting(&frequent,0,versions));
        mip_demand_frame();
        assert(s_preferred && !s_prefer && !s_votes);
        mip_demand_frame();
        assert(!s_preferred);
        s_img_frame=0;
    }
    {   /* stable lanes: a base page drawn last frame is not taken for mip
         * lanes (it would come back later in the frame and push the lanes
         * out again); idle for MIP_IDLE_FRAMES it is */
        for (int i = 0; i < 4; ++i) s_slots[i] = (TexSlot){ .valid = 1, .tpx = 64 * i, .tpy = 0, .head = i, .depth = 0, .used = 100 + i };
        for (unsigned f = 0; f < 8; ++f) s_frame_clock[f] = 50 + 10 * f;   /* (frame starts: 50 .. 120) */
        s_frame_no = 7; s_clut_frame = 120; s_use_clock = 130;               /* (all four drawn within the last frames) */
        assert(!mip_lane(pos));
        s_slots[2].used = 40;                                                /* (idle since before the oldest frame kept) */
        assert(mip_lane(pos) && pos[0] / 128 == 2);
        for (int depth=1;depth<=2;++depth) {
            const int span=1<<depth;
            for (int i=0;i<4;++i)
                s_slots[i]=(TexSlot){.valid=1,.head=0,.depth=depth,.used=1,.tpx=i>=span ? -3 : i ? -1 : 64};
            s_tmemos[0].slot=span-1; s_tmemos[0].valid=1;
            for (int d=0;d<span;++d) { pinned_slots=1u<<d; assert(!mip_lane(pos)); }
            pinned_slots=0;
            s_slots[0].used=50; assert(!mip_lane(pos)); s_slots[0].used=1;
            s_slots[1].head=1; assert(!mip_lane(pos)); s_slots[1].head=0;
            assert(s_tmemos[0].valid && mip_lane(pos) && pos[0]==0 && !s_tmemos[0].valid);
            for (int d=1;d<span;++d) assert(!s_slots[d].valid);
            for (int d=span;d<4;++d) assert(s_slots[d].valid && s_slots[d].tpx==-3);
        }
        for (int i = 0; i < 512; ++i) if (imgc_owner(i)) imgc_free(&s_imgc[imgc_owner(i) - 1]);
        memset(s_slots, 0, sizeof s_slots); memset(s_frame_clock, 0, sizeof s_frame_clock);
        s_frame_no = 0; s_clut_frame = s_use_clock = 0;
    }
    for(int lane=0;lane<12;lane++) {
        assert(mip_lane(pos));
        for(int k=0;k<3;k++) {
            int id=imgc_id(pos[k]), size=32>>(2*k);
            assert(id>=0 && id<IMGC_N && !s_imgc[id].valid);
            assert(!(pos[k]&(size-1)) && pos[k]+size<=512);
            for(int b=0;b<size;b++) assert(!imgc_owner(pos[k]+b));
            s_imgc[id]=(ImgEnt){.valid=1,.depth=8,.off=pos[k],.order=5-2*k};
            owner_fill(pos[k],size,id+1); mip_link(id);
        }
    }
    assert(!mip_lane(pos));
    s_img_frame=3; pinned_slots=15;
    assert(!mip_lane(pos));
    /* a lane idle 3 frames is kept: MIP_IDLE_FRAMES must have passed */
    pinned_slots=14; assert(!mip_lane(pos));
    s_img_frame=MIP_IDLE_FRAMES+1; pinned_slots=15;
    assert(!mip_lane(pos));
    pinned_slots=14; assert(mip_lane(pos) && pos[0]<128);
    for(int i=0;i<IMGC_N;i++) if(s_imgc[i].valid) imgc_free(&s_imgc[i]);
    memset(s_slots,0,sizeof s_slots); pinned_slots=0;
    assert(pmip_admit());
    for (int i=0; i<26239; ++i) assert(!pmip_admit());
    s_img_frame = UINT32_MAX;
    assert(pmip_admit() && !pmip_admit());
    ++s_img_frame;
    assert(pmip_admit() && !pmip_admit());
    for (int i=0; i<3; ++i) {
        s_imgc[i].valid=1; s_imgc[i].depth=8; mip_link(i);
    }
    imgc_free(&s_imgc[1]);
    assert(s_mip_head[0]==3 && s_mip_next[2]==1);
    imgc_free(&s_imgc[0]); imgc_free(&s_imgc[2]);
    assert(!s_mip_head[0]);
    /* An 8-bit quadrant owns two L1 regions. Never orphan its second
     * half. The unused third lane is safe even while slot zero is pinned. */
    memset(s_imgc,0,sizeof s_imgc);
    memset(s_img_owner,0,sizeof s_img_owner);
    s_slots[0]=(TexSlot){.valid=1,.tpx=-2};
    s_imgc[0]=(ImgEnt){.valid=1,.depth=1,.order=6,.off=0,.frame=0};
    owner_fill(0,64,1);
    pinned_slots=15;
    assert(mip_lane(pos) && pos[0]==64 && imgc_owner(63)==1);
    for(int k=0;k<3;++k) {
        int id=imgc_id(pos[k]);
        s_imgc[id]=(ImgEnt){.valid=1,.depth=8,.order=5-2*k,.off=pos[k]};
        owner_fill(pos[k],32>>(2*k),id+1); mip_link(id);
    }
    for (s_img_frame=1; s_img_frame<=4096; ++s_img_frame) {
        s_imgc[0].frame=s_img_frame;
        pinned_slots=15; assert(!mip_lane(pos));
        pinned_slots=14;
        for(int k=0;k<3;k++) s_imgc[imgc_id(pos[k])].frame=s_img_frame;
        assert(!mip_lane(pos) && imgc_owner(63)==1);
    }
    s_img_frame+=MIP_IDLE_FRAMES;
    pinned_slots=15; assert(!mip_lane(pos));
    pinned_slots=14; assert(mip_lane(pos) && pos[0]==0);
    assert(!s_imgc[0].valid && !imgc_owner(63) && imgc_owner(64));
}
""")

        display = source("runtime/src/gs/gs_display.c")
        # A local copy starting one page beyond DISPFB gave the PCSX2
        # hardware renderer no display target in the 133042 menu dump.
        snapshot = include + r"""
typedef struct { int valid, w, h, fbp; } HiresTarget;
static HiresTarget s_hr[2];
static int s_vis_h, s_hr_off, draws, pages, copies, lines, left, bar;      /* (left, bar: as they should be) */
#define TARGET_FBP0 0
#define TARGET_FBP1 80
#define target_fbw() 10
#define sxp(x) (x)
#define syp(y) (y)
#define GS_SET_DISPFB(page,fbw,psm,x,y) ((page) | ((x)<<16))
#define GS_SET_BITBLTBUF(src,sbw,spsm,dst,dbw,dpsm) (dst)
#define ad(reg,val) test_##reg(val)
#define test_GS_REG_BITBLTBUF(val) do { assert((val)/32==shown_fbp(s_snap)); copies++; } while(0)
#define test_GS_REG_TRXPOS(val)
#define test_GS_REG_TRXREG(val)
#define test_GS_REG_TRXDIR(val) assert((val)==2)
#define test_GS_REG_TEXFLUSH(val)
#define test_GS_REG_TEX0_2(val) assert((val)==s_hr[s_snap].fbp)
#define test_GS_REG_TEX1_2(val)
#define post_tex(src,fbw,tw,th) (src)
#define post_begin() do { draws=0; } while(0)
#define post_end() assert(draws==3)
""" + region(display, "static int s_snap =", "static void black_beside(") + r"""
static void post_frame(int page,int fbw,int w,int h) {
    ++pages;
    assert(page==(shown_fb(s_snap)&511) && fbw==10 && h==lines);
    assert(w==left+s_hr[s_snap].w+bar);
}
static void post_sprite(int tex,int blend,int color,int u,int v,int u1,int v1,int x,int y,int x1,int y1) {
    const int w=s_hr[s_snap].w;
    assert(!blend && !y && y1==lines && x1<=640);
    if (!draws) assert(!tex && !color && x==(shown_fb(s_snap)>>16) && x1==left);
    if (draws==1) assert(!tex && !color && x==left+w && x1==x+bar);
    if (draws==2) assert(tex && x==left && x1==left+w && !u && !v && u1==16*w && v1==16*lines);
    ++draws;
}
""" + region(display, "static void boxed_snapshot(", "void gsb_display_start(") + r"""
int main(void) {
    const int widths[]={256,320,368,640};
    for(int t=0;t<2;t++) for(int i=0;i<4;i++) {
        const int w=widths[i];
        s_beside=w<=368 ? (w/6)&~3 : 0;
        s_hr[t]=(HiresTarget){1,w,512,80*t+!!s_beside};
        s_hr[1-t].valid=0;
        s_hd_box=0; left=64; bar=s_beside;
        s_vis_h=lines=480; pages=copies=0; s_snap=t;
        target_snapshot(t);
        assert(s_snap==t && (shown_fb(t)&511)==80*(1-t));
#ifdef AC3_HOST_BOOT
        assert(pages==!!s_beside && copies==!s_beside);
#else
        assert(!pages && copies==1);
#endif
        /* 1080i: 480 pixels in the middle of 640, on either machine */
        s_beside=0; s_hd_box=1; left=bar=80; lines=540; s_vis_h=540;
        s_hr[t]=(HiresTarget){1,480,576,80*t};
        pages=copies=0; s_snap=-1;
        assert(!hd_boxed(t) && shown_fb(t)==80*t);          /* (no copy yet: the picture as it is) */
        s_snap=t; target_snapshot(t);
        assert(hd_boxed(t) && shown_fb(t)==80*(1-t) && pages==1 && !copies);
        s_hr[1-t].valid=1; assert(!hd_boxed(t) && shown_fb(t)==80*t);     /* (its place is another picture's) */
    }
}
"""
        run(cc, tmp, "boxed_menu", "#define AC3_HOST_BOOT 1\n" + snapshot)
        run(cc, tmp, "console_menu", snapshot)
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
            + region(spu, "enum { STREAM_STALE", "/* Once per field:")
            + r"""
static struct { u32 resyncs,cushion,calm,played,written; } xv;
static struct { u32 xa_sector_dry,xa_service_dry,xa_deficit,xa_cushion; } hw_stats;
static unsigned stops;
static void xa_voice_stop(void) { ++stops; }
""" + region(spu,"static void xa_starved(", "int xa_voice_sector(") + r"""
int main(void){
    const u32 period=25165824u, margin=22u*294912u;
    int half=-1;
    u32 last=0;
    assert(stream_observe(0,0,0,&half,&last)==STREAM_WAIT);
    assert(stream_observe(period-margin-1,100,1,&half,&last)==STREAM_REFILL);
    /* Both timestamps predate the pause. The old check saw only 100 ticks. */
    assert(stream_observe(2*period,200,0,&half,&last)==STREAM_STALE && half==-1);
    assert(stream_observe(2*period+10,2*period,1,&half,&last)==STREAM_WAIT);
    assert(stream_observe(3*period-margin,3*period-margin,0,&half,&last)==STREAM_RELOCK);
    assert(stream_observe(3*period,3*period,0,&half,&last)==STREAM_WAIT);
    assert(stream_observe(3*period+10,3*period+5,1,&half,&last)==STREAM_REFILL);
    last=UINT32_MAX-40;
    assert(stream_observe(20,UINT32_MAX-10,0,&half,&last)==STREAM_REFILL);
    assert(stream_observe(2*period,2*period,0,&half,&last)==STREAM_RELOCK);
    xv.cushion=4; xv.calm=1799; xv.played=88; xv.written=72; xa_starved(1);
    assert(hw_stats.xa_deficit==16 && hw_stats.xa_cushion==4);
    assert(xv.cushion==7 && !xv.calm);
    xa_starved(0); assert(xv.cushion==10);
    xa_starved(0); xa_starved(1); assert(xv.cushion==15);
    xa_starved(1); assert(xv.cushion==15 && xv.resyncs==5 && stops==5);
    assert(hw_stats.xa_sector_dry==3 && hw_stats.xa_service_dry==2);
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

        # the PCM stream: every half reaches the IOP, and sectors that come up to a field late leave no gap
        run(cc, tmp, "pcm_stream", include + r"""
typedef uint8_t u8; typedef uint32_t u32; typedef int16_t s16;
""" + region(spu, "#define STREAM_HALF", "static int ready;") + region(spu, "/* Three sectors (160 ms)", "static u32 resample_phase;") + r"""
static s16 fifo[FIFO_FRAMES * 2];
static u32 fifo_read, fifo_write;
static int stream_primed;
static u8 half_buffer[STREAM_HALF], iop[2*STREAM_HALF], *iop_stream = iop;
static struct { int audio_errors, audio_dma; } hw_stats;
#define SyncDCache(a, b) ((void)0)
static int to_iop(const void *from, void *to, u32 size, int wait)
{
    (void)wait;
    memcpy(to, from, size);
    return 0;
}
""" + region(spu, "void spu2_pcm_push(", "/* CD audio from the model") + region(spu, "static void stream_fill(int half)", "/* A 4096-frame half lasts") + r"""
int main(void)
{
    static s16 sector[2560*2];
    for (unsigned seed = 1; seed < 400; seed++) {
        unsigned x = seed*2654435761u, sectors = 0, first = seed*7919u%4096u;
        int next = 1, expect = 1, started = 0;
        fifo_read = fifo_write = 0; stream_primed = 0; stream_dry = 0;
        for (unsigned half = 0; half < 700; half++) {
            const double now = (first + half*4096.0)/48000;            /* seconds */
            for (;;) {                                                 /* the sectors that have come by now */
                x = x*1664525u + 1013904223u;
                const double late = (x>>16)%1000/1000.0/60;
                if (sectors*2560.0/48000 + late > now) break;
                for (int i = 0; i < 2560; i++) { sector[2*i] = (s16)next; sector[2*i+1] = (s16)-next; next = next%30000 + 1; }
                spu2_pcm_push(sector, 2560); sectors++;
            }
            stream_fill((int)(half&1));
            const s16 *got = (const s16 *)(iop + (half&1)*STREAM_HALF);
            for (unsigned b = 0; b < 16; b++) for (unsigned i = 0; i < 256; i++) {
                const int l = got[b*512+i], r = got[b*512+256+i];
                assert(l == -r);
                if (!started && !l) continue;
                started = 1; assert(l == expect); expect = expect%30000 + 1;
            }
        }
        assert(started && !stream_dry && !hw_stats.audio_errors);
    }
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
        hud = source("game/logic/hud.c")
        targeting = source("game/logic/targeting.c")
        display = source("runtime/src/gs/gs_display.c")
        run(cc, tmp, "flight_flip", include + pool_host() + r"""
#define AC3_CLOCK_H
static struct { uint32_t flips,release; } s_clock;
static uint32_t s_vsyncs;
static uint32_t clock_stamp(void){return 1;}
static volatile struct { uint32_t last,valid,reserved,origin; } s_present;
#define AC3_NATIVE_PS2
#define AC3_DEBUG                                       /* (gsb_flight_send only flushes) */
static int blank, waits, writes, running, kicks, dis;
static volatile int s_flip_pending, s_flips;
static int flips_open(void){return s_flip_pending|s_flips;}
enum { QUEUE=32 };
static uint32_t s_sent, s_started;
static struct { const void *at; int n, pass; uint64_t fb; } s_queue[QUEUE];
static void vif1_wait(uint32_t n){(void)n;}
static uint32_t vif1_completed(void){return 0;}
static int s_flight_window, s_fenced; static uint64_t s_queued_fb;
static void flight_flip_commit(int block);
static void finish_frame(void){}
static struct { int overlapped_flips, flips_in_blank, deferred_flips; uint32_t vsync_ticks; } hw_stats;
static uint64_t s_dispfb;
static int in_vblank(void){return blank;}
static void vif1_kick(void){kicks++;}
static void gsb_flush(void){}
static void DIntr(void){dis++;}
static void EIntr(void){dis--;}
#define rt_fatal(...) assert(0)
static uint32_t prof_now(void);
static void wait_vsync(void){waits++;blank=1;++s_vsyncs;}
static void to_vblank(void){if(!blank) wait_vsync();}
static void display_write_fb(uint64_t f){assert(blank);writes++;s_dispfb=f;s_present.valid=1;s_present.last=s_vsyncs;}
static struct { uint32_t now, last; } s_idle;
""" + region(display,"static inline void waited(", "\n") + "\n" + region(display,"#ifdef AC3_NATIVE_PS2\nstatic uint64_t s_pending_fb;", "/* Blank the picture") + r"""
""" + region(display, "uint32_t display_spare(", "static inline int flight_reserve(") + r"""
/* time passes; the blank after a while, with its handler (vsync_handler) */
static uint32_t prof_now(void){
    static uint32_t t;
    if (running && !(++t & 7)) { assert(!dis); blank=1; ++s_vsyncs; if (s_flip_pending) flip_now(); }
    return t;
}
int main(void){
    /* half of the last picture's wait, between two bounds */
    s_idle.last=0; assert(display_spare(1000,250,2000)==250);
    s_idle.last=1000*295; assert(display_spare(1000,250,2000)==500);
    s_idle.last=9000*295; assert(display_spare(1000,250,2000)==2000);
    /* nothing waits but a second flip, for the first one's blank */
    running=1;
    gsb_flight_window(1);display_fb(1);
    flight_flip_commit(0);assert(!writes && !waits && s_flip_pending);
    blank=1;++s_vsyncs;flight_flip_commit(0);gsb_flight_window(0);
    assert(writes==1 && !waits && !s_flip_pending && kicks==1);
    blank=0;display_fb(3);assert(writes==2 && waits==1);       /* (not the flight's: at the next blank) */
    blank=0;display_fb(4);assert(writes==3 && waits==2 && !s_flip_pending);
    blank=0; kicks=0;
    gsb_flight_window(1);display_fb(5);gsb_flight_window(0);
    assert(writes==3 && s_flip_pending && !kicks);
    gsb_flight_window(1);
    assert(writes==4 && s_dispfb==5 && !s_flip_pending && kicks==1 && waits==2 && !dis);
    blank=0;display_fb(6);assert(s_flip_pending);
    blank=1;++s_vsyncs;flight_flip_commit(0);assert(writes==5 && !s_flip_pending && kicks==2 && !dis);
    display_fb(7); flight_flip_commit(0); gsb_flight_window(0);
    assert(writes==5 && s_flip_pending && s_dispfb==6 && !dis && kicks==2);
    ++s_vsyncs; flip_now();
    assert(writes==6 && !s_flip_pending && s_dispfb==7 && kicks==3);
    assert(ep_stats.presented_next==1 && ep_stats.queued_same==1 && !ep_stats.queued_pending);
    gsb_flight_window(1); display_fb(7); assert(!s_flip_pending);
    s_vsyncs=UINT32_MAX; display_fb(8); assert(writes==7 && !s_flip_pending);
    display_fb(9); assert(s_flip_pending && !dis); flight_flip_commit(0); assert(writes==7);
    ++s_vsyncs; flip_now(); assert(writes==8 && !s_flip_pending && ep_stats.presented_next==2);
    ++s_vsyncs; blank=1; display_fb(10); assert(writes==9 && !s_flip_pending);
    blank=0; display_fb(11);assert(s_flip_pending);
    gsb_flight_window(1); assert(!s_flip_pending && s_dispfb==11 && !dis);
    /* Vary completion inside and outside blank, interrupt vs blocking
     * retirement, and immediate resubmission. Never lose a target. */
    const int base=writes;
    uint32_t seed=137;
    for (int i=0;i<100000;++i) {
        seed=seed*1664525u+1013904223u;
        if (seed&32) ++s_vsyncs;
        blank=(seed>>24)&1;
        const int was_blank=blank;
        const uint32_t prev=s_present.last;
        display_fb(i+12);
        if (was_blank && prev==s_vsyncs) {
            assert(s_flip_pending && s_present.reserved);
            flight_flip_commit(0);
            assert(s_flip_pending && s_present.last==prev);
        }
        if (s_flip_pending) {
            if (seed&1) { ++s_vsyncs;blank=1;flip_now(); }
            else flight_flip_commit(1);
        }
        assert(!s_flip_pending && !s_present.reserved && !dis);
        assert(s_dispfb==(uint64_t)i+12 && s_present.last!=prev && writes==base+i+1);
    }
    assert(ep_stats.queued_same==ep_stats.presented_next && !ep_stats.queued_late);
}
""")
        core = source("runtime/src/gs/gs_core.c")
        run(cc, tmp, "flip_queue", include + pool_host() + r"""
/* Flips in the queue, with a DMA channel, a GS and blanks that take their time.
 * A picture is shown once it is finished, in a blank of its own, in order; and
 * nothing of the next one starts before that (it would draw on what is seen). */
#define AC3_CLOCK_H
#define AC3_NATIVE_PS2
#define AC3_DEBUG
#define HOST_GS
typedef struct { uint64_t lo, hi; } qword;
static volatile uint32_t s_sent, s_started;
enum { PKTS=4, WORLD_OFFSETS=4, DMA_CHANNEL_VIF1=1, DMA_FLAG_TRANSFERTAG=1 };
static void world_move(int pass){(void)pass;}
static uint32_t D1_CHCR_, t, dma_end, gs_end; static uint64_t csr; static int gs_busy, blank, dis;
static uint64_t shown; static uint32_t shown_at=UINT32_MAX, s_vsyncs, started_of; static int finish_of;
static struct { uint32_t flips,release; } s_clock;
static uint32_t clock_stamp(void){return t;}
static volatile struct { uint32_t last,valid,reserved,origin; } s_present;
static struct { int overlapped_flips, flips_in_blank, deferred_flips; uint32_t vsync_ticks; } hw_stats;
static uint64_t s_dispfb;
static struct { uint32_t now, last; } s_idle;
static void step(void);
#define GS_REG_CSR csr_reg()
/* (written with 2: the FINISH seen is cleared; read: as it is) */
static uint64_t csr_seen, csr_slot; 
static void csr_settle(void){ if (csr_slot!=csr_seen && csr_slot==2) csr=0; csr_seen=csr_slot; }
static uint64_t *csr_reg(void){ csr_settle(); csr_seen=csr_slot=csr|0x100; return &csr_slot; }
#undef D1_CHCR
#define rt_fatal(...) assert(0)
static uint32_t prof_now(void){step();return t;}
static int in_vblank(void){return blank;}
static void gsb_flush(void){}
static void DIntr(void){dis++;}
static void EIntr(void){dis--;}
static void dma_channel_send_chain(int c, void *at, int n, int f, int q);
static void finish_frame(void){}
static int s_flight_window, s_fenced; static uint64_t s_queued_fb;
static void flight_flip_commit(int block);
static inline uint32_t vif1_completed(void);
static void vif1_wait(uint32_t n);
static void to_vblank(void){while(!blank) step();}
static void display_write_fb(uint64_t f){assert(blank && s_vsyncs!=shown_at); assert(f==shown+1); shown=f; shown_at=s_vsyncs; s_dispfb=f; s_present.valid=1; s_present.last=s_vsyncs;}
""" + region(core,"static volatile int s_flip_pending; ","#include \"gs_clock.h\"").replace("#define D1_","#undef D1_").replace("(D1_CHCR & 0x100)","(D1_CHCR_ & 0x100)").replace("D1_QWC = 0;","").replace("D1_TADR = (uint32_t)(uintptr_t)s_queue[k].at & 0x1FFFFFFF;","")
    + region(display,"static inline void waited(", "\n") + "\n" + region(display,"#ifdef AC3_NATIVE_PS2\nstatic uint64_t s_pending_fb;", "/* Blank the picture") + r"""
static inline uint32_t vif1_completed(void){ const uint32_t s=s_started; step(); if (D1_CHCR_&0x100) return s-1; DIntr(); vif1_kick(); const uint32_t n=s_started-((D1_CHCR_&0x100)!=0); EIntr(); return n; }
static void vif1_wait(uint32_t n){ while((int32_t)(vif1_completed()-n)<0) ; }
static uint32_t seed=1; static uint32_t rnd(uint32_t n){ seed=seed*1664525u+1013904223u; return (seed>>8)%n; }
/* a packet: lo the picture it draws, hi whether it ends it */
static void dma_channel_send_chain(int c, void *at, int n, int f, int q)
{
    (void)c;(void)n;(void)f;(void)q;
    const qword *p=at;
    assert(!(D1_CHCR_&0x100));
    assert(shown>=p->lo-1 && "drawn on the picture that is seen");
    D1_CHCR_=0x100; dma_end=t+1+rnd(30); started_of=(uint32_t)p->lo; finish_of=(int)p->hi;
}
static void step(void)
{
    ++t; csr_settle();
    if (gs_busy && t>=gs_end) { gs_busy=0; csr=2; }
    if (!dis && (D1_CHCR_&0x100) && t>=dma_end) { D1_CHCR_=0; if (finish_of) { gs_busy=1; gs_end=t+1+rnd(20); } vif1_kick(); }
    if (!dis) { if (t%100==0) { blank=1; ++s_vsyncs; if (s_flips) vif1_kick(); if (s_flip_pending) flip_now(); } else if (t%100==8) blank=0; }
}
int main(void)
{
    static qword packets[64];
    unsigned at=0; uint32_t last[4]={0}; int ahead=0;
    for (uint64_t picture=1; picture<4000; ++picture) {
        for (uint32_t k=rnd(4)?rnd(40):rnd(400); k; --k) step();            /* the lists */
        gsb_flight_window(1);                                               /* (the flip before this one is done) */
        assert(!flips_open());
        if (picture>1) { display_fb_queued(picture-1); ahead+=flips_open()!=0; }
        const unsigned n=1+rnd(3);
        for (unsigned k=0; k<n; ++k) {
            vif1_wait(last[at%4]);                                          /* (its place in memory) */
            packets[at%64]=(qword){picture,k==n-1};
            const uint32_t q=s_sent%QUEUE; s_queue[q].at=&packets[at%64]; s_queue[q].n=1; s_queue[q].pass=0;
            DIntr(); s_sent++; vif1_kick(); EIntr(); last[at++%4]=s_sent;
            for (uint32_t w=rnd(20); w; --w) step();
        }
        gsb_flight_window(0);
    }
    flight_flip_commit(1);
    assert(shown==3998 && ahead>2000 && !dis && ep_stats.flips_queued==3998);
}
""")
        run(cc, tmp, "radar_replay", include + r"""
typedef int32_t s32;
typedef uint32_t u32;
static u32 ram[16],seed=1;
static u32 next(void){return seed=1664525u*seed+1013904223u;}
static u32 mem_r32(u32 a){return ram[a/4];}
static s32 mem_r32s(u32 a){return (s32)mem_r32(a);}
static u32 mem_r16(u32 a){return (mem_r32(a)>>(8*(a&2)))&65535;}
""" + region(hud, "typedef struct { s32 x, z, cs, sn, range;", "/* 8003DA08 */")
    + region(targeting,"u32 entity_changes(","/* 8007E1CC */") + r"""
int main(void){
    s32 x,y;
    RadarView v={0,0,4096,0,8192};
    assert(!radar_project(&v,-8192*4096,0,&x,&y));
    assert(radar_project(&v,-8191*4096,0,&x,&y) && x==-31);
    v.range=0;assert(!radar_project(&v,0,0,&x,&y));
    for(unsigned i=0;i<100000;i++){
        v=(RadarView){0,0,(s32)(next()%8193)-4096,(s32)(next()%8193)-4096,8192+(s32)(next()%253953)};
        const s32 dx=(s32)(next()%400001)-200000,dz=(s32)(next()%400001)-200000;
        const s32 a=32*((dx*v.cs+dz*v.sn)>>12)/v.range;
        const s32 b=32*((dz*v.cs-dx*v.sn)>>12)/v.range;
        int seen=radar_project(&v,dx*4096,-dz*4096,&x,&y);
        assert(seen==(abs(a)<=31 && abs(b)<=31));
        if(seen)assert(x==a && y==b);
        for(unsigned j=0;j<8;j++)ram[j]=ram[j+8]=next();
        ram[8+(i%8)]^=next();
        u32 f=((ram[0]^ram[8])&0x14000)?1:0;
        if(mem_r16(4)!=mem_r16(36))f|=4;
        if((ram[9]&1024) && mem_r16(6)!=mem_r16(38))f|=8;
        for(u32 j=2;j<=4;j++)if(((s32)ram[j]>>12)!=((s32)ram[j+8]>>12))f|=16;
        for(u32 j=24;j<=28;j+=2)if(((int16_t)mem_r16(j)>>2)!=((int16_t)mem_r16(j+32)>>2))f|=16;
        assert(entity_changes(0,32)==f);
    }
}
""")
        step5 = source("game/logic/step5.c")
        run(cc, tmp, "relation_flags", include + r"""
typedef uint32_t u32;
typedef int32_t s32;
typedef uint16_t u16;
typedef int16_t s16;
enum {G_WORLD=8,G_NEAR_DIST=12,G_FAR_DIST=16,G_NEAR_ANGLE=20,G_PLAYER_INV_ROT=24,
      G_SLOT_FLAGS=256,G_RELATION=512};
static u32 ram[4096];
static u32 mem_r32(u32 a){return ram[a/4];}
static s32 mem_r32s(u32 a){return (s32)mem_r32(a);}
static void mem_w32(u32 a,u32 v){ram[a/4]=v;}
static void mem_w16(u32 a,u16 v){mem_w32(a,(ram[a/4]&0xffff0000u)|v);}
static u32 slot(u32 i){return 1024+64*i;}
static void rot_matrix_yxz_t(u32 a,u32 b){}
static void to_frame(u32 o,u32 m,u32 t,u32 r){mem_w32(r,mem_r32(t+4));}
static s32 off_axis_angle(u32 r){return mem_r32s(r);}
static s32 vec_distance(u32 a,u32 b){return mem_r32s(a);}
static int clouded;
static int locks=1;
static int special_locks(void){return locks;}
static s32 cloud_reach(s32 reach,u32 pos){return clouded?reach*4/5:reach;}
""" + region(step5,"void relations_to_player(", "/* 8004C5B8 */") + r"""
int main(void){
 static const u32 ds[]={0,8191,8192,12287,12288,32767,32768,33999,34000,34001,0x100000};
 static const u32 as[]={0,1535,1536,2560,65535};
 ram[G_WORLD/4]=64;ram[G_NEAR_DIST/4]=12288;ram[G_FAR_DIST/4]=32767;ram[G_NEAR_ANGLE/4]=2560;
 u32 hash=0;
 for(unsigned tick=0;tick<2048;tick++){
   ram[76/4]=tick;
   for(unsigned i=2;i<64;i++){
      u32 r=6144+i*64, e=slot(i);
      ram[(G_RELATION+4*i)/4]=r;ram[r/4]=~0u;
      ram[(r+4)/4]=ds[(tick/64+i)%11];
      ram[(G_SLOT_FLAGS+4*i)/4]=(i+tick)%17?0:0x400000;
      ram[e/4]=(i+tick)%7?0x6000:0x2000;
      ram[(e+8)/4]=ds[(i+tick)%11];ram[(e+12)/4]=as[(i+tick)%5];
   }
   relations_to_player();
   for(unsigned k=0;k<4096;k++)hash=hash*31+ram[k];
 }
 /* Golden RAM trace from the original relation loop at b3605e9. */
 assert(hash==787072191u);
 /* (one in a cloud: a fifth less reach for what needs a lock, aircraft alone) */
 for(locks=0;locks<2;locks++) for(clouded=0;clouded<2;clouded++) for(u32 i=31;i<33;i++) for(s32 d=9000;d<12000;d+=1000){
   memset(ram,0,sizeof ram);ram[G_WORLD/4]=64;ram[G_NEAR_DIST/4]=12288;ram[G_NEAR_ANGLE/4]=2560;
   const u32 r=6144+i*64,e=slot(i);
   for(u32 k=2;k<64;k++) ram[(G_RELATION+4*k)/4]=6144+k*64;
   ram[e/4]=0x4000;ram[(e+8)/4]=d;
   relations_to_player();
   assert(!!(ram[r/4]&8)==!(locks && clouded && i<32 && d>=12288*4/5));
 }
}
""")
        disc = source("game/platform/ps2/disc.c")
        run(cc, tmp, "disc_windows", include + pool_host(disc=True) + r"""
#include <stdio.h>
typedef uint32_t u32;
typedef int32_t s32;
typedef unsigned char u8;
typedef struct {u32 lbn,sectors;void *buf;int state;} CdJob;
#define RAW_SECTOR 2352
static u32 image_sectors=10000,cache_lba,cache_count;
static FILE *image;
static u8 *cache;
static struct {unsigned prefetch_hits,prefetch_errors,prefetch_queued,prefetch_late,shelf_hits;} hw_stats;
static FILE *source_of(u32 l,long *o,u32 *n,s32 *m){
    *o=l*RAW_SECTOR; *n=image_sectors-l; *m=0; return image;
}
static void move_header(u8 *p,s32 m){abort();}
static void cdr_poll(void){}
static void cdr_submit(CdJob *j){j->state=1;}
static int cdr_wait(CdJob *j){return j->state!=2;}
""" + region(disc,"static int cd_mode;", "void disc_service(") + r"""
int main(void){
    image=stdin;cd_mode=1;
    assert(cd_fetch(20) && cache_count==96 && cda[0].job.state==1);
    /* A different stream already requested the successor window. */
    cd_slot[2].lba=20;cd_slot[2].count=96;
    cd_ahead(2);assert(!cda[1].job.state && hw_stats.prefetch_queued==1);
    assert(!disc_sector_ready(116));
    cda[0].job.state=2;
    cd_slot[1].used=2;image_sectors=896;
    cd_stream_used[1]=cd_stream_used[2]=30;
    assert(cd_fetch(800));
    assert(hw_stats.prefetch_errors==1 && !cd_slot[1].valid);
    image_sectors=10000;
    assert(!disc_sector_ready(896));
    cda[0].job.state=4;cd_collect();
    assert(hw_stats.prefetch_errors==2 && !cda[0].job.state);
    CdJob j;
    assert(cd_prepare(0,1111,&j) && !cache_count);
    assert(cd_fetch(1200));
    cda[0].job.state=3; cd_collect();
    assert(disc_sector_ready(1296) && hw_stats.prefetch_hits==1);
    /* the shelf: a record is kept as it goes by, in order, and is there the next time */
    static u8 sec[RAW_SECTOR];
    disc_shelf(5000,3);
    assert(!shelf_has(5000));
    memset(sec,9,sizeof sec);shelf_keep(5001,sec);assert(!shelf_has(5001));
    for(u32 k=0;k<3;k++){memset(sec,(int)k+1,sizeof sec);shelf_keep(5000+k,sec);}
    assert(shelf_has(5000)[0]==1 && shelf_has(5002)[RAW_SECTOR-1]==3 && !shelf_has(5003) && !shelf_has(4999));
    disc_shelf(5000,3);assert(hw_stats.shelf_hits==1);
    const unsigned asked=hw_stats.prefetch_queued;
    cache_count=0;assert(disc_sector_ready(5001) && hw_stats.prefetch_queued==asked);
    for(u32 i=0;i<5;i++){disc_shelf(6000+1000*i,400);shelf_keep(6000+1000*i,sec);assert(shelf_bytes<=SHELF_BYTES);}
    assert(!shelf_has(5000) && !shelf_has(6000) && shelf_has(10000));    /* (the oldest have gone) */
    disc_shelf(20000,100000);assert(!shelf_has(20000));                  /* (too large: a film) */
    disc_shelf_room(~0u);assert(!shelf_bytes && !shelf_has(10000));
    disc_shelf(0,2); shelf_keep(0,sec);
    disc_shelf(40,1); shelf_keep(40,sec);
    assert(ep_stats.live[EP_SHELF]==3*RAW_SECTOR);
    ep_service(4,100);
    assert(shelf_has(0) && !shelf_has(40) && ep_stats.trim_bytes==RAW_SECTOR);
    disc_shelf(50,1); assert(ep_stats.refused==1);
    ep_service(4,100); assert(ep_stats.trimmed==1);
    shelf_keep(1,sec); ep_service(4,100); assert(!ep_stats.count && !shelf_bytes);
    disc_shelf(33,UINT32_MAX);
    assert(!ep_stats.bad);
}
""")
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
        disc = source("game/platform/ps2/disc.c")
        run(cc, tmp, "partial_pack", include + r"""
#include <stdio.h>
typedef unsigned u32; typedef unsigned char u8;
static int cd_mode;
static struct {FILE *file;char name[24];u32 file_at;} fetch;
#define cdr_find(...) 0
#define fetch_disc(...) -1
#define storage_open_mode(...) NULL
""" + region(disc,"int disc_fetch_bytes(", "void disc_fetch_end(") + r"""
int main(void){
    u8 data[2055]={0};
    fetch.file=tmpfile();
    assert(fetch.file && fwrite(data,1,sizeof data,fetch.file)==sizeof data);
    rewind(fetch.file);
    assert(disc_fetch_bytes("",0,2048,data)==1 && fetch.file_at==2048);
    assert(disc_fetch_bytes("",1,7,data)==1 && fetch.file_at==2055);
    assert(disc_fetch_bytes("",1,8,data)==-1 && !fetch.file);
}
""")
        src = source("game/logic/own_mission.c")
        vs = source("game/logic/versus.c")
        run(cc, tmp, "failed_unit", include + r"""
#include <stdio.h>
#include <string.h>
#include "logic/own_mission.h"
OwnMission g_own_mission;
static int success,shows,orders;
#define rt_log(...) ((void)0)
#define wing_order(...) (++orders)
#define mem_w16(...) ((void)0)
#define own_unit_hide(...) ((void)0)
bool own_unit_show(u32 i,bool a){++shows; return success;}
#define slot(i) (i)
#define mem_r32(i) (success?0x4000u:0u)
#define mem_r16s(i) 20
#define mem_w32(...) ((void)0)
#define mem_r32s(i) 0
#define own_mission_on() 1
#define versus_on() in_versus
static int in_versus;
#define versus_tick() ((void)0)
#define builder_task_over() 0
#define put(...) ((void)0)
"""
    + region(src,"static u32 slot_of(u32 i) {","}")+'}\n'
    + region(src,"static struct { u32 ticks, wave, over;","s32 own_start_up(")
    + region(src,"static void wake(","void own_mission_wait(")
    + region(src,"void own_mission_tick(","static u32 task_says(")
    + region(vs,"enum { ENEMIES =","enum { SPARED")
    + region(vs,"static struct {\n    bool on, begun, failed;","static bool s_waits;")
    + region(vs,"static bool alive(","static s32 whole(")
    + region(vs,"static bool deploy(", "/* where he comes back")
    + region(vs,"static void hunt(","void versus_tick(")
    + r"""
int main(void){
    memset(g_own_mission.unit,255,sizeof(g_own_mission.unit));
    for (success=0;success<2;success++) {
        in_versus=0;
        for(int defend=0;defend<2;defend++) for(int wave=0;wave<2;wave++){
            memset(&s_task,0,sizeof s_task);
            g_own_mission.unit[0]=(OwnUnit){.kind=0,.wave=wave,.side=defend?SIDE_ALLY:SIDE_ENEMY,.flags=UNIT_TARGET};
            g_own_mission.goal.kind=defend?GOAL_DEFEND:GOAL_TARGETS;
            wake(0);
            for(int k=0;k<61;k++) own_mission_tick();
            assert(s_task.state==(success?TASK_ON:TASK_ERROR));
        }
        in_versus=1;
        g_own_mission.unit[0].side=SIDE_ENEMY;
        memset(&s_match,0,sizeof s_match);
        hunt();
        assert(s_match.left==1 && s_match.came==(unsigned)success && s_match.failed==!success);
        memset(&s_match,0,sizeof s_match);
        shows=orders=0;
        versus_begin();
        assert(s_match.failed==!success && orders==success && shows==1+success);
        memset(&s_match,0,sizeof s_match);
        s_match.again=99; orders=0;
        ahab_up();
        assert(s_match.failed==!success && orders==success && s_match.again==(success?0:99));
    }
}
""", ["-I"+str(ROOT/"game"), "-I"+str(ROOT/"game/include")])
        seat = source("game/logic/seat.c")
        mesh_src = source("game/logic/ports/exe_a/far_mesh.c")
        run(cc, tmp, "two_views", include + r"""
#include <stdbool.h>
#include <math.h>
typedef unsigned u32;
enum { HALF_NONE, HALF_UPPER, HALF_LOWER };
static int g_half, g_map_generation=1, present, held, g_pad_two[2];
static struct { int who, came, given, special, gone, store, flares, shown, burnt, held, reconnect; } s_two;
#define seat_turn(...) ((void)0)
#define mem_r8(x) present
#define mem_r16(x) held
""" + region(seat,"void seat_reset(void)", "/* Ahab, beside Nemo")
    + region(seat,"static bool seat_ready(", "void seat_pad(void)")
    + region(mesh_src,"typedef struct { float limit; u32 beat;", "static int fm_sync(")
    + region(mesh_src,"static int land_axis(", "/* ---- what the rows are asked against") + r"""
int main(void){
    s_two.who=2; s_two.held=8; g_pad_two[1]=100;
    assert(!seat_ready(14) && !s_two.who && !s_two.held && !g_pad_two[1]);
    present=1; held=8; assert(!seat_ready(14));
    held=0; assert(seat_ready(14));
    s_two.given=1; assert(!seat_ready(0) && s_two.given);
    s_two.shown=45; s_two.burnt=90; seat_reset();
    assert(!s_two.shown && !s_two.burnt && !s_two.given);
    BankRange *low=&s_bank_range[HALF_LOWER], *up=&s_bank_range[HALF_UPPER];
    assert(bank_begin(low,0)); low->limit=8192;
    assert(bank_begin(up,0) && up->limit>8192);
    assert(!bank_begin(low,0) && !bank_begin(up,0));
    assert(bank_begin(up,1) && bank_begin(low,1) && low->limit==8192);
    assert(!land_axis(1,0));
    g_half=HALF_UPPER; assert(land_axis(0,1));
    for(int k=0;k<8;k++){
        g_half=HALF_LOWER; assert(land_axis(!(k&1),k&1)==(k&1));
        g_half=HALF_UPPER; assert(land_axis(.71f,.70f));
    }
    g_half=HALF_NONE; assert(!land_axis(.70f,.71f));
    g_half=HALF_UPPER; ++g_map_generation; assert(!land_axis(.71f,.70f));
}
""", ["-lm"])
        run(cc, tmp, "flush_retry", include + r"""
typedef uint8_t u8; typedef uint32_t u32;
#define CARD_IMAGE_SIZE 2
#define FLUSH_AFTER_FIELDS 2
#define CARD_STORE_UNFORMATTED -2
#define RES_NO_ENTRY -4
#define mc_wait(x) (x)
#define rt_log(...) ((void)0)
#define mcMkDir(...) (++tries == 1 ? -9 : 0)
#define card_state(slot) 1
#define install_icon(...) ((void)0)
#define card_image_files(img,cb,ctx) cb(ctx)
#define count_cb(ctx) (++*(ctx))
#define write_changed(ctx) (++writes)
#define delete_gone(ctx) ((void)0)
static int tries,writes;
static struct {const u8 *pending;u8 shadow[2];int usable,quiet,changed;} s_slot[2];
struct flush {int slot,ok; const u8 *image;};
void card_store_save(int,const u8*,u32);
""" + region(card, "static void flush(int slot)", "/* The player chose to format,") +
            region(card, "void card_store_save(int slot,", "/* ---- the settings, from a disc") + r"""
int main(void){
    u8 img[2]={1,2};
    s_slot[0].usable=1;
    card_store_save(0,img,2);
    card_store_tick();card_store_tick();
    assert(!writes && s_slot[0].pending==img);
    card_store_tick();card_store_tick();
    assert(writes==1 && !s_slot[0].pending);
    tries=0;
    card_store_save(0,img,2);
    card_store_tick();card_store_tick();
    s_slot[0].changed=1;
    card_store_tick();card_store_tick();
    assert(writes==1 && tries==1);
}
""")
        run(cc, tmp, "usb_probe", include + r"""
#include <errno.h>
#include <strings.h>
#define USB_DIR "mass:/AC3EXT"
typedef struct { char name[256]; } iox_dirent_t;
static int handle=3, at, end, shut;
static int fileXioDopen(const char *s){ at=0; return handle; }
static int fileXioDread(int d, iox_dirent_t *e){
    if (at++) return end;
    strcpy(e->name,"Photo001.jpg.OK");
    return 1;
}
static int fileXioDclose(int d){return shut;}
""" + region(source("runtime/src/storage.c"), "static int drive_probe_error(", "static int drive_read(") + r"""
int main(void){
    assert(drive_probe_error("PHOTO001.JPG.OK",-1)==-1);
    assert(drive_probe_error("PHOTO002.JPG",-1)==-2);
    assert(drive_probe_error("PHOTO002.JPG",-EIO)==-2);     /* (every driver has its own number for a missing name) */
    assert(drive_probe_error("PHOTO001.JPG.OK",-EIO)==-1);
    end=-1; assert(drive_probe_error("PHOTO002.JPG",-1)==-1);
    end=0; shut=-1; assert(drive_probe_error("PHOTO002.JPG",-1)==-1);
    shut=0; handle=-1; assert(drive_probe_error("PHOTO002.JPG",-1)==-1);
    assert(drive_probe_error("PHOTO002.JPG",-ENOENT)==-2);
}
""")
        run(cc, tmp, "folder_commit", include + r"""
#include <stdio.h>
#include <errno.h>
#define rename(a,b) (-1)
/* a folder on PCSX2's host: a missing name is an I/O error, and a file that was deleted "could not be" */
static int as_host;
static FILE *host_fopen(const char *p,const char *m){ FILE *f=fopen(p,m); if(!f && as_host) errno=EIO; return f; }
static int host_remove(const char *p){ const int r=remove(p); if(!as_host) return r; errno=ENODEV; return -1; }
#define fopen host_fopen
#define remove host_remove
#include "storage.c"
void rt_log(const char *fmt, ...){}
int iop_load_usb(void){return -1;}
void iop_delay_ms(unsigned ms){}
int main(void){
    const uint8_t bytes[]={1,2,3};
    uint8_t out[3];
    assert(storage_save_settings("abc",3));
    assert(!beside_put("AC3EXT.CFG.TMP",bytes,3));
    assert(!storage_recover_settings());
    assert(beside_read("AC3EXT.CFG",out,3)==3 && !memcmp(out,"abc",3));
    uint32_t marker[]={0x41433301u,3,checksum(bytes,3)};
    assert(!beside_put("AC3EXT.CFG.OK",(uint8_t*)marker,sizeof marker));
    assert(!beside_put("AC3EXT.CFG",bytes,1));
    assert(!storage_recover_settings());
    assert(beside_read("AC3EXT.CFG",out,3)==3 && !memcmp(out,bytes,3));
    as_host=1;
    assert(!storage_recover_settings());
    assert(storage_save_settings("abc",3) && storage_save_settings("xyz",3));
    assert(!storage_recover_settings());
    assert(beside_read("AC3EXT.CFG",out,3)==3 && !memcmp(out,"xyz",3));
    assert(beside_read("AC3EXT.CFG.OK",out,3)==-2 && beside_read("AC3EXT.CFG.TMP",out,3)==-2);
    assert(place_there(OWN_ON_FOLDER,"PHOTO001.JPG")==0);
}
""", ["-I"+str(ROOT/"runtime/src"),"-I"+str(ROOT/"runtime/include")])
        run(cc, tmp, "icon_commit", include + r"""
#include <stdio.h>
typedef uint8_t u8; typedef uint32_t u32;
#define CARD_IMAGE_SIZE 131072u
#define ICON_FILES 1
static const char *s_card_icon[] = {"TEST.ICN"};
static unsigned char store[3][200000], input[160000];
static int sizes[3], fault;
static int id(const char *n) { return strstr(n,".TMP") ? 1 : strstr(n,".OK") ? 2 : 0; }
static int exists(int p,const char *n) { return sizes[id(n)] != 0; }
static int read_file(int p,const char *n,u8 *out,u32 cap) {
    int k=id(n), len=sizes[k]; if(len>cap) len=cap; memcpy(out,store[k],len); return len;
}
static int write_file(int p,const char *n,const void *src,u32 size) {
    int k=id(n); if(fault && !k) return 0;
    memcpy(store[k],src,size); sizes[k]=size; return 1;
}
static int remove_file(int p,const char *n) { sizes[id(n)]=0; return 1; }
typedef struct { u32 FileSizeByte; } sceMcTblGetDir;
#define mc_wait(x) (x)
#define mcGetDir(a,b,c,d,e,t) ((t)->FileSizeByte=sizes[1],1)
#define path_of(a,b,c) ((void)0)
""" + region(card, "#define ICON_MAX", "static int remove_file")
    + region(card, "#define COMMIT_V1", "static int is_game_file")
    + region(card, "static int recover_own(", "int card_own_there(") + r"""
int main(void) {
    memset(input,0x55,sizeof input);
    fault=1;
    assert(!replace_file(0,"TEST.ICN",input,sizeof input));
    assert(sizes[1]==sizeof input && sizes[2]==12 && !sizes[0]);
    fault=0;
    store[1][33]^=1;
    assert(!finish_replace(0,"TEST.ICN","TEST.ICN.TMP","TEST.ICN.OK"));
    store[1][33]^=1;
    assert(finish_replace(0,"TEST.ICN","TEST.ICN.TMP","TEST.ICN.OK"));
    assert(!sizes[1] && !sizes[2] && sizes[0]==sizeof input && !memcmp(input,store[0],sizeof input));
    assert(replace_file(0,"TEST.ICN",input,17) && sizes[0]==17);
    fault=1;
    assert(!replace_file(0,"MAP001.AC3M",input,42));
    assert(recover_own(0,"MAP001.AC3M")==-1);
    fault=0;
    assert(recover_own(0,"MAP001.AC3M")==1 && sizes[0]==42 && !sizes[2]);
    assert(!recover_own(0,"MAP001.AC3M"));
}
""")
        run(cc, tmp, "fog_source", include
            + region(image, "static int s_fog_strips", "/* The regular build reports") + r"""
int main(void) {
    assert(mip_palette_y(320,270)==270);
    for(int i=0;i<16;i++){
        if(i&1) gsb_note_fog_copy(32*(i&6),32*(i&8)+240,320,256,16,16);
        else gsb_note_fog_copy(8*(i&6)+320,8*(i&8)+384,320,256,16,64);
        for(int y=256;y<320;y++) assert(mip_palette_y(320,y)==y+128);
        assert(mip_palette_y(336,256)==256 && mip_palette_y(320,320)==320);
    }
    gsb_note_fog_copy(10,11,320,256,16,64);
    assert(mip_palette_y(320,256)==256);
}
""")
        fogpal = source("runtime/src/gs/gs_fogpal.c")
        run(cc, tmp, "fog_palettes", include + source("game/include/ac3/layers.h") + "\n" + r"""
/* The terrain's palettes noted instead of copied, against a VRAM that copies. */
static uint16_t vram[512][1024], want[512][1024];
typedef struct { uint64_t lo, hi; } qword;
static qword pkt[4096]; static qword *s_pkt[1] = { pkt }; static int s_cur, s_n;
static uint32_t s_state_epoch, s_use_clock, s_clut_gen;
static uint64_t s_tex0;
static uint8_t s_tile_gs[128];
static int s_fr_any, drawn_strip, uploads, sets_loaded, used;
#define IMG_FBW 11
#define IMG_BLK 1000
#define CLUT_BLK 2000
#define GS_PSM_16 2
#define GS_REG_TEXFLUSH 0
#define GS_SET_BITBLTBUF(a,b,c,d,e,f) 0
#define GS_SET_TEXCLUT(w,u,v) ((uint64_t)(w)|(uint64_t)(u)<<6|(uint64_t)(v)<<12)
static uint16_t area[64*16][16];                       /* the palette area, a slot of 16 colours each */
static struct { int valid; uint32_t used, gen; } s_clut[512];
static uint64_t clut_texclut(int slot){return GS_SET_TEXCLUT(4,slot&15,slot>>4);}
static int up_row, up_h;
static void image_begin(uint64_t b,int x,int y,int w,int h,int qw){assert(w==256&&h*32==qw);up_row=y;up_h=h;s_n=0;}
static void ad(int r,uint64_t v){memcpy(area[up_row*16],pkt,up_h*16*32);++sets_loaded;}
static int fogpal_read(int,int,int,int,uint16_t*,int); static void fogpal_written(int,int,int,int); static int fogpal_pixel(int,int,uint16_t);
static void vram_read(int x,int y,int w,int h,uint16_t*d,int st){ if(s_fr_any&&fogpal_read(x,y,w,h,d,st))return; for(int j=0;j<h;j++)memcpy(d+j*st,&vram[y+j][x],w*2);}
static void vram_store(int x,int y,int w,int h,const uint16_t*s,int st){
    if(s_fr_any&&w==1&&h==1&&x>=320&&x<336&&y>=256&&y<320&&fogpal_pixel(x,y,*s))return;
    fogpal_written(x,y,w,h);
    for(int j=0;j<h;j++)memcpy(&vram[y+j][x],s+j*st,w*2);
}
static int readback_tile(int tx,int ty,int x,int y,int w,int h){return drawn_strip;}
""" + fogpal[fogpal.index("#define FP_X 320"):fogpal.index("#ifdef AC3_NATIVE_PS2")]
        .replace("static int clut_by_colours(const uint16_t *col, int x, int y, uint32_t ver);  /* gs_texcache.c */", "static int clut_by_colours(const uint16_t *col, int x, int y, uint32_t ver);")
        .replace("static int s_fr_any;", "") + r"""
static int clut_by_colours(const uint16_t *col,int x,int y,uint32_t ver){
    static int next; const int r=next=(next+1)%496;
    memcpy(area[r],col,32); s_clut[r].valid=1; s_clut[r].gen=++s_clut_gen; ++uploads; return r;
}
static uint32_t seed=7; static unsigned rnd(void){seed^=seed<<13;seed^=seed>>17;return seed^=seed<<5;}
static void put(int x,int y,int w,int h){ static uint16_t b[64*64]; for(int i=0;i<w*h;i++)b[i]=(uint16_t)rnd(); vram_store(x,y,w,h,b,w); for(int j=0;j<h;j++)memcpy(&want[y+j][x],b+j*w,w*2); }
static void copy(int sx,int sy,int dx,int dy,int w,int h){
    static uint16_t b[64*64];
    for(int j=0;j<h;j++)memcpy(b+j*w,&want[sy+j][sx],w*2);
    for(int j=0;j<h;j++)memcpy(&want[dy+j][dx],b+j*w,w*2);
    if(gsb_fog_copy(sx,sy,dx,dy,w,h))return;
    vram_read(sx,sy,w,h,b,w); vram_store(dx,dy,w,h,b,w);
}
static void check(int whole){
    for(int y=256;y<320;y++){
        uint64_t tc=0; const uint16_t *c; const int at=s_fr_any?fogpal_clut(y,&tc):0;
        const int u=(int)(tc>>6&63), v=(int)(tc>>12);
        c = !at ? &vram[y][320] : at==CLUT_BLK ? area[v*16+u] : &vram[v][320+16*u];
        assert(!memcmp(c,&want[y][320],32));
    }
    if(whole) for(int y=0;y<512;y++){ uint16_t r[1024]; vram_read(0,y,1024,1,r,1024); assert(!memcmp(r,want[y],sizeof r)); }
}
int main(void){
    for(int y=0;y<512;y++)for(int x=0;x<1024;x++)vram[y][x]=want[y][x]=(uint16_t)rnd();
    for(int n=0;n<6000;n++){
        for(int b=0;b<16;b++){                             /* a picture, as sky_copy_strips */
            const int i=15-b;
            if(i&1) for(int p=0;p<4;p++) copy(32*(i&6)+16*p,32*(i&8)+240,320,256+16*p,16,16);
            else copy(8*(i&6)+320,8*(i&8)+384,320,256,16,64);
            for(unsigned k=rnd()%4;k;k--) put(320+rnd()%16,256+rnd()%64,1,1);      /* lights */
            if(!(rnd()%8)) check(0);
            switch(rnd()%400){
            case 0: put(320+16*(rnd()%4),384+rnd()%60,16,1+rnd()%60); break;       /* a set rewritten */
            case 1: put(rnd()%200,240,1+rnd()%50,16); break;
            case 2: put(316+rnd()%24,250+rnd()%60,1+rnd()%20,1+rnd()%10); break;   /* over the rows, in part */
            case 3: check(1); break;
            case 4: drawn_strip^=1; break;
            case 5: copy(320,256+rnd()%32,400,100,16,32); break;                  /* read by a copy */
            case 6: fogpal_reset(); memset(area,0,sizeof area); for(int k=0;k<512;k++)s_clut[k].valid=0; break;
            }
        }
        if(!(n%5)){                                        /* another band's turn (gpu_hooks.c), and back */
            uint16_t keep[64][16]; for(int r=0;r<64;r++)memcpy(keep[r],&want[256+r][320],32);
            gsb_fog_keep();
            for(int b=0;b<16;b++){
                uint32_t light[3]; for(int k=0;k<3;k++)light[k]=(rnd()&1023)<<16|(rnd()&0xffff);
                if(!gsb_fog_use(b,light,3)) continue;
                for(int r=0;r<64;r++) memcpy(&want[256+r][320], b&1 ? &want[32*(b&8)+240+(r&15)][32*(b&6)+(r&48)] : &want[384+8*(b&8)+r][320+8*(b&6)], 32);
                for(int k=0;k<3;k++) want[256+(light[k]>>20)][320+(light[k]>>16&15)]=(uint16_t)light[k];
                check(0); ++used;
            }
            gsb_fog_back();
            for(int r=0;r<64;r++)memcpy(&want[256+r][320],keep[r],32);
            check(0);
        }
        const uint16_t px=(uint16_t)(rnd()%3*77+0x8000);
        for(int y=256;y<320;y++)for(int x=320;x<336;x++)want[y][x]=px;
        if(!gsb_fog_flat(320,256,16,64,px)) assert(0);
        check(0);
    }
    check(1);
    assert(sets_loaded < 6000 && s_fp_copies > 100000 && used > 5000);   /* (6000 pictures of 8 odd sets) */
}
""")
        run(cc, tmp, "flight_traces", include + source("game/platform/ps2/hardware_stats.h") + r"""
int main(void) {
    struct hardware_stats h = {0};
    flight_trace(&h,(FlightTrace){.submit=100,.vif=20,.ring=10,.bytes=8192});
    flight_trace(&h,(FlightTrace){.submit=80,.vif=60,.gate=55,.reads=2});
    flight_trace(&h,(FlightTrace){.submit=90,.vif=50,.bytes=1024});
    assert(h.submit.count==3 && h.vif.count==3 && h.submit.peak==100 && h.vif.peak==60);
    assert(h.submit_trace.picture==1 && h.submit_trace.vif==20 && h.submit_trace.bytes==8192);
    assert(h.vif_trace.picture==2 && h.vif_trace.submit==80 && h.vif_trace.gate==55 && h.vif_trace.reads==2);
}
""")

        run(cc, tmp, "picture_dma", include + pool_host() + source("runtime/src/gs/gs_clock.h") + r"""
static uint32_t clock_stamp(void) { return 0; }
#undef world_reuses
#undef world_spoilt
#undef world_reads_image
#undef world_writes_image
#undef world_reads_fog
#undef world_loads_fog
#define IMG_X0 320
#define PKT_QW 32
#define image_check() ((void)0)
#define ZONE(z) ((void)0)
#define DMA_CHANNEL_VIF1 1
#define DMA_FLAG_TRANSFERTAG 1
#define VIF_FLUSH 0x11000000u
#define VIF_NOP 0
#define rt_fatal(s) abort()
#define HOST_GS 1
#define DIntr() 0
#define EIntr() 0
#define ExitHandler() ((void)0)
#define SyncDCache(a,b) ((void)0)
uint32_t g_samples_spoiled[5];
static int s_dir=-1, s_dir_draws;
static void world_give_up(void){abort();}
static void world_single(void){abort();}
static void world_move(int pass){(void)pass;abort();}   /* (gs_samples.c; no world is kept here) */
static int waits, sends, refs, last_n;
static uint32_t d1[16];                       /* VIF1's channel: busy from a send until time passes */
static uint32_t prof_now(void){ if (d1[0] & 0x100) { d1[0] = 0; ++waits; } return 0; }
static void ref_writeback(void){}
static void gsb_vu_close(void){}
static void close_direct(void){}
""" + region(core, "typedef struct { uint64_t lo, hi; }", "static int s_ref_dirty;")
    + region(core, "static int s_after_vu;", "static int s_stream_finished;") + r"""
static int s_stream_finished;
static void dma_channel_send_chain(int ch, qword *p, int n, int flags, int x);
""" + region(core, "static inline void vif_qword(", "static void gsb_vu_close(void);")
    + (region(core, "#define D1_CHCR", '#include "gs_clock.h"') + region(core, "static int vif1_done(", "static void close_tag(")).replace("0x10009000)", "&d1[0])").replace("0x10009020)", "&d1[1])").replace("0x10009030)", "&d1[2])") + r"""
static void dma_channel_send_chain(int ch, qword *p, int n, int flags, int x) {
    ++sends;
    last_n = n;
    assert(n<=PKT_QW && !(d1[0] & 0x100));
    d1[0] = 0x100;
    for(int i=0;i<n;){
        uint64_t lo=p[i].lo;
        int id=(lo>>28)&7, qwc=lo&65535;
        if(id==DMA_END){assert(i==n-1 && !qwc);return;}
        if(id==DMA_CNT){assert(qwc>0);i+=1+qwc;continue;}
        assert(id==DMA_REF && qwc==2 && (lo>>32)==0x1000u+32u*refs);
        assert(p[i].hi==((uint64_t)refs<<32|123u));
        ++refs;++i;
    }
    abort();
}
""" + region(core, "void gsb_flush(void)\n{", "static inline void ad(") + r"""
static unsigned made;
static void emit(unsigned bit){
    dma_ref(bit,(void*)(uintptr_t)(0x1000u+32u*made),2,123,made);
    ++made;
}
int main(void){
    s_n+=8;
    for(int i=0;i<6;i++)emit(1);
    ++s_n;
    gsb_acquire_picture(2);
    assert(!sends && !waits);
    s_pair_tail=s_n;
    gsb_flush();
    assert(!s_pair_tail);
    assert(last_n==18 && s_ref_reading==1 && !s_ref_pending);
    emit(2);
    gsb_acquire_picture(1);
    assert(waits==1 && sends==1 && s_ref_pending==2);
    gsb_acquire_picture(2);
    assert(waits==2 && sends==2 && last_n==2 && !s_ref_reading);
    emit(1);emit(2);
    gsb_acquire_picture(1);
    assert(waits==3 && refs==9 && !s_ref_pending && !s_ref_reading);
    for(int j=0;j<8000;j++){
        emit(1u<<(j&1));
        if(j%7==0){room(1);++s_n;}
    }
    gsb_retire_geometry();
    assert(refs==made && sends==waits && !s_ref_pending && !s_ref_reading);
}
""")
        run(cc, tmp, "ref_flush", include + r"""
static int full, ranges;
static void FlushCache(int x) { ++full; }
static void SyncDCache(void *lo,void *hi) { ++ranges; assert((uintptr_t)lo==64 && (uintptr_t)hi==256); }
""" + region(core, "static uint32_t s_ref_qw;", "static void ref_writeback(void)")
    + region(core, "static void ref_writeback(void)", "\n}") + r"""
}
int main(void) {
    gsb_ref_range((void*)65,13); gsb_ref_range((void*)211,10);
    gsb_ref_range((void*)128,64); ref_writeback();
    assert(!full && !ranges);
    s_ref_qw=1; ref_writeback(); ref_writeback();
    assert(!full && ranges==1);
    for(int i=1;i<=9;i++) gsb_ref_range((void*)(uintptr_t)(256*i),8);
    ref_writeback(); assert(full==1 && ranges==1);
    gsb_ref_range((void*)64,8192); ref_writeback(); assert(full==2);
    for (int i=7;i>=0;--i) gsb_ref_range((void*)(uintptr_t)(64+128*i),12);
    assert(s_nranges==8 && s_dirty_bytes==512);
    gsb_ref_range((void*)1088,8);
    assert(s_nranges==8 && s_dirty_bytes==640 && !s_ref_dirty);
    gsb_ref_range((void*)128,832);
    assert(s_nranges==1 && s_dirty_bytes==1088);
    assert(s_ranges[0].lo==64 && s_ranges[0].hi==1152);
    assert(g_ref_fragmented==1 && g_ref_large==1 && g_ref_range_syncs==1 && g_ref_full_flushes==2);
}
""")
        run(cc, tmp, "card_endings", include + r"""
typedef uint8_t u8; typedef uint32_t u32;
typedef void (*card_file_cb)(const char *name, int first, u32 size, void *ctx);
static u8 file[16384];
/* one save file, the game's, in block 1 */
static void card_image_files(const u8 *image, card_file_cb cb, void *ctx)
{ (void)image; cb("BISLPSP02020AC3ES-00", 1, sizeof file, ctx); }
static u32 card_image_read(const u8 *image, int first, u32 offset, u8 *out, u32 n)
{ (void)image; (void)first; memcpy(out, file + offset, n); return n; }
""" + region(card, "#define SAVE_NAME", "static u8 s_icon_new") + r"""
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
