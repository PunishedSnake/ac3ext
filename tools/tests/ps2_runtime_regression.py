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
    import struct
    from harness.render_ab import settings, validate
    for scene in ("turn", "legacy"):
        for mask in (0, 95, 127):
            options = settings(scene, "extended", mask)
            cfg = dict(s.split("=") for s in options[1::2])
            assert cfg["smooth_sky"] == cfg["texcache"] == "0"
            assert cfg["render_batch"] == str(mask)
            assert cfg["ground_detail"] == cfg["mipmaps"] == ("0" if scene == "legacy" else "1")
            assert cfg["view_distance"] == ("0" if scene == "legacy" else "1")
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp)
        (out/"pcsx2.log").write_text("")
        (out/"RAM_1.BIN").write_bytes(bytes(2097152))
        (out/"VRAM_1.BIN").write_bytes(bytes(1048576))
        (out/"TARGET_1_0.BIN").write_bytes(struct.pack("<4sHH8xH", b"AC3T", 1, 1, 0))
        log = out/"AC3LOG.TXT"
        applied = "settings: render_batch 127 smooth_sky 0\n"
        log.write_text(applied)
        assert validate(out, 1, 127) == ["TARGET_1_0.BIN"]
        opts = settings("turn", "extended", stages=32, require_post_reuse=True)
        assert all(k in opts for k in ("renderer_stages=32", "bloom=1", "light_shafts=1", "motion_blur=0"))
        post = ("settings: renderer_stages 32\nsettings: native_batch 31\n"
                "settings: bloom 1 shafts 1 motion 0\ngs: staging 256x64, texture slots 24\n"
                "terrain mip memo checked 12 bad 0\n"
                "render stages: sampled 0 bounds hits/scans 0/0 near 0 priority 0 post reuse/busy 36/0\n")
        log.write_text(post)
        assert validate(out, 1, native=31, stages=32, require_post_reuse=True)
        log.write_text(post.replace("stages 32", "stages 0").replace("256x64", "512x128")
                       .replace("slots 24", "slots 21").replace("36/0", "0/0"))
        assert validate(out, 1, native=31, stages=0, require_post_reuse=True)
        for key in ("stages 32", "bloom 1", "slots 24", "checked 12", "36/0"):
            log.write_text(post.replace(key, "wrong"))
            try:
                validate(out, 1, native=31, stages=32, require_post_reuse=True)
            except ValueError:
                continue
            raise AssertionError(f"accepted invalid staging log for {key}")
        for bad in ("36/1", "0/0"):
            log.write_text(post.replace("36/0", bad))
            try:
                validate(out, 1, native=31, stages=32, require_post_reuse=True)
            except ValueError:
                continue
            raise AssertionError(f"accepted invalid post activity {bad}")
        assert "emotion_pool=15" in settings("turn", "extended", pool=15)
        counters = ("settings: emotion_pool 15\n"
                    "emotion pool: live work/mip/land/disc 0/0/0/0 opens 3 pending 0 bad 0\n"
                    "emotion cache: asks 22 changed 1 readbacks 1 pinned spans 0 forced 0\n"
                    "emotion terrain: pictures 2 paused 0 untracked 1 peak us 17\n"
                    "emotion levels: near/moderate/distant/horizon/mixed 1/2/3/4/5 base-only 1 broad batches 0\n"
                    + "".join(f"emotion forecast: lead {h} useful 2 unused 1 missed 3\n" for h in (3,6,15)))
        log.write_text(counters)
        assert validate(out, 1, pool=15)
        for key in ("pool 15", "bad 0", "opens 3", "forced 0", "lead 6", "broad batches"):
            log.write_text(counters.replace(key, "wrong"))
            try:
                validate(out, 1, pool=15)
            except ValueError:
                continue
            raise AssertionError(f"accepted invalid pool log for {key}")
        assert "native_batch=0" in settings("turn", "extended", 127, 0)
        log.write_text(applied + "settings: native_batch 28\n")
        assert validate(out, 1, 127, 28) == ["TARGET_1_0.BIN"]
        try:
            validate(out, 1, 127, 0)
        except ValueError:
            pass
        else:
            raise AssertionError("accepted wrong native mask")
        assert "layer_rules=0" in settings("turn", "extended", layers=0)
        mask = "settings: layer_rules 7\n"
        beat = "layers: heads peak 90 resizes 2 tick runs peak 12 held 1 lost 0 native lost 0 local fallback 0 model peak 18 full lists 0\n"
        log.write_text(mask + beat)
        assert validate(out, 1, layers=7)
        for layers, good, wrong in ((15, "3 0 0", "0 0 3"), (31, "0 0 3", "3 0 0")):
            prefix = f"settings: layer_rules {layers}\n" + beat
            def trail(row):
                return "trail lines: tested {} fallback {} legacy {}\n".format(*row.split())
            log.write_text(prefix + trail(good))
            assert validate(out, 1, layers=layers, require_trails=True)
            for row in ("", "trail lines: tested 1", trail(wrong), trail("0 0 0"),
                        trail("1 0 1"), trail("1 1 0"), trail(good) + beat):
                log.write_text(prefix + row)
                try:
                    validate(out, 1, layers=layers, require_trails=True)
                except ValueError:
                    continue
                raise AssertionError("accepted unverified trail coverage")
        for body in (mask, beat, mask + beat + "settings: layer_rules 3", mask + beat[:-4],
                     mask + beat.replace("native lost 0", "native lost 4"),
                     mask + beat.replace("local fallback 0", "local fallback 1"),
                     mask + beat.replace("full lists 0", "full lists 12"),
                     mask + beat + "layer order: barriers reached 8 advanced runs 2 deferred 0 copy guards 1 excess tiles 1",
                     mask + beat + "draw list cumulative pictures 100 lost 0 raw links 0, records lost 7",
                     mask + beat + "near cumulative hits 50 bad 0; tiles lost 2"):
            log.write_text(body)
            try:
                validate(out, 1, layers=7)
            except ValueError:
                continue
            raise AssertionError("accepted unverified or lossy layer run")
        options = settings("fire", "extended", 127, 28, mips=0, sky=1, recovery=3)
        assert {"mipmaps=0", "smooth_sky=1", "render_recovery=3"} <= set(options)
        assert "mipmaps=0" in settings("legacy", "extended", 127, 31, mips=1)
        log.write_text(applied.replace("sky 0", "sky 1") + "settings: texcache 0 mipmaps 0\nsettings: render_recovery 3\n")
        assert validate(out, 1, 127, mips=0, sky=1, recovery=3)
        assert "texcache=2" in settings("turn", "extended", 127, cache=2)
        log.write_text(log.read_text().replace("texcache 0", "texcache 1"))
        hybrid = log.read_text()
        row = "adaptive: evictions 4 candidates 2 loads 1 bytes 8192 hits 2 escapes 0 busy 0 changed 0 checked 3 bad 0\n"
        for bad in ("", row[:32], row.replace("bad 0", "bad 1"), row.replace("checked 3", "checked 0"),
                    row.replace("hits 2", "hits 0").replace("checked 3", "checked 1"),
                    row.replace("loads 1", "loads 0").replace("checked 3", "checked 2")):
            log.write_text(hybrid+bad)
            try:
                validate(out, 1, 127, mips=0, sky=1, cache=2, require_compact=True)
            except ValueError:
                continue
            raise AssertionError("unverified compact run accepted")
        log.write_text(hybrid+row)
        assert validate(out, 1, 127, mips=0, sky=1, cache=2, require_compact=True)
        assert validate(out, 1, 127, mips=0, sky=1, cache=1, require_compact=True)
        assert "renderer_policy=0" in settings("turn","extended",policy=0)
        policy = "settings: renderer_policy 255\n"
        victim = "tile victims: loans 1 frees 0 saves 42 hits 3 bad 0 denied 0\n"
        log.write_text(hybrid+row+policy+victim)
        assert validate(out, 1, 127, mips=0, sky=1, cache=1, policy=255)
        for bad in (victim, policy.replace("255","0"), policy+victim.replace("bad 0","bad 2")):
            log.write_text(hybrid+row+bad)
            try:
                validate(out, 1, 127, mips=0, sky=1, cache=1, policy=255)
            except ValueError:
                continue
            raise AssertionError("accepted wrong policy or bad tile promotion")
        log.write_text(applied.replace("sky 0", "sky 1") + "settings: texcache 0 mipmaps 0\nsettings: render_recovery 3\n")
        for kwargs in (dict(mips=1, sky=1), dict(recovery=4, sky=1), dict(cache=2, mips=0, sky=1)):
            try:
                validate(out, 1, 127, **kwargs)
            except ValueError:
                continue
            raise AssertionError("accepted wrong recovery settings")
        for native, shape in ((31, "256x64, texture slots 24"), (159, "512x128, texture slots 21")):
            opts = settings("start", "extended", 127, native, require_mip_room=True)
            assert {"mipmaps=1", "edge_smoothing=1", "bloom=0", "light_shafts=0"} <= set(opts)
            prefix = applied + f"settings: native_batch {native}\ngs: staging {shape}\n"
            memo = "terrain mip memo checked 85 bad 0\n"
            log.write_text(prefix + memo)
            assert validate(out, 1, 127, native, require_mip_room=True)
            for bad in (prefix, prefix + memo[:26], prefix + memo.replace("85", "0"),
                        prefix + memo.replace("bad 0", "bad 2"), prefix.replace(shape, "512x128, texture slots 41") + memo):
                log.write_text(bad)
                try:
                    validate(out, 1, 127, native, require_mip_room=True)
                except ValueError:
                    continue
                raise AssertionError("accepted unverified mip layout")
        for body in ("", applied.replace("127", "0"), applied.replace("sky 0", "sky 1"),
                     applied + "terrain detail cumulative hits 5 checks 1 bad 1",
                     applied + "mip check: page 6,0 palette 22 level 1 differs",
                     applied + "mip reuse check: page 6,0 palette 320,128: level differs (page changed)",
                     applied + "mip reuse check: 256 checked, 1 stale (page changed 1, palette changed 0)"):
            log.write_text(body)
            try:
                validate(out, 1, 127)
            except ValueError:
                continue
            raise AssertionError("accepted invalid batch log")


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
    from harness.emotion_trace import pictures, misses, audit, mission_pictures, profile, evaluate, pinned_footprint
    run(cc, tmp, "trials", include + pool_host() + r"""
#include <stdio.h>
#define rt_log printf
""" + source("runtime/src/gs/gs_clock.h") + source("game/include/ac3/far_vu.h")
        + source("runtime/src/gs/gs_terrain_demand.h") + source("runtime/src/gs/gs_trace.h")
        + source("game/logic/ports/exe_a/terrain_pair.h") + r"""
int main(void) {
    ep_mode = EP_POOL;
    ep_stats.stages = EP_GHOST | EP_LIFETIME | EP_TRACE;
    ep_service(50,100);
    assert(ep_stats.loans==1 && ep_stats.owner_sets==2 && ep_stats.owner_peak[0]==sizeof(Ghost));
    for (unsigned i=0;i<70;++i) ep_ghost_tile(i,7,1);
    ep_ghost_tile(0,7,0); ep_ghost_tile(0,7,0);
    ep_ghost_tile(10,7,0); ep_ghost_tile(50,7,0); ep_ghost_tile(69,8,0);
    assert(!ep_stats.ghost_hits[0] && ep_stats.ghost_hits[1]==1 && ep_stats.ghost_hits[2]==2 &&
           ep_stats.ghost_hits[3]==3 && ep_stats.ghost_stale==1);
    ep_ghost_reset(); ep_ghost_tile(68,7,0); assert(!ep_stats.ghost_hits[0]);
    ep_service(22,100); assert(!ep_stats.bytes && ep_stats.returns==1);
    max_block=100; ep_service(50,100); ep_service(50,100);
    assert(ep_stats.failed==1 && !loan.data);
    max_block=UINT32_MAX;
    for (int i=0; i<10; ++i) ep_service(50,100);
    assert(ep_stats.loans==2);
    ep_service(5,100); assert(!loan.data && !ep_stats.bad && !ep_stats.count);

    ep_stats.policy=EP_VICTIM|EP_SHARED;
    ep_service(8000000,10000000); ep_ghost_tile(5,1,0); ep_service(8000000,10000000);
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
    ep_ghost_reset(); assert(!ep_victim_take(9,7,copy));
    ep_victim_save(5,7,pixels,6); ep_victim_flight(); assert(!ep_victim_take(5,7,copy));
    ep_service(8000000,10000000); assert(!victims.pixels && ep_stats.victim_frees==1);
    ep_service(8000000,10000000); ep_ghost_tile(5,1,0); ep_service(8000000,10000000);
    assert(victims.pixels);
    ep_service(5,100); assert(!victims.pixels && !ep_stats.bytes && !ep_stats.bad);
    ep_service(8000000,10000000);
    for (unsigned limit=8;limit<=32;limit*=2) {
        ep_ghost_tile(5,1,0);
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

    PairView a={.frame=1,.tick=60,.forward={0,0,1}};
    static uint16_t grid[256*256];
    cluster_begin(grid,a,0);
    assert(!cluster_row(255));
    grid[65535]=5; grid[255*256]=1;
    ++a.revision; cluster_begin(grid,a,0);
    assert(cluster_row(255)==0x80000001u && !cluster_row(0));
    grid[65535]=0; ++a.map; cluster_begin(grid,a,0);
    assert(cluster_row(255)==1);
    grid[65535]=5; cluster_begin(grid,a,1);
    assert(cluster_row(255)==0x80000001u);
    pair_begin(a,1,0); pair_cell(-1,2); pair_cell(1,2); pair_end(2);
    ++a.frame; pair_begin(a,0,0);
    assert(pair_share(a)); a.sec_x=1; assert(!pair_share(a)); a.sec_x=0;
    ++a.model_gen; assert(!pair_share(a)); --a.model_gen;
    pair_cell(1,2); pair_cell(2,2); pair_end(2);
    assert(ep_stats.pairs==1 && ep_stats.both==1 && ep_stats.first_only==1 && ep_stats.second_only==1);
    pair_begin(a,1,0); pair_cell(1,1); pair_end(1);
    ++a.frame; ++a.revision; pair_begin(a,0,0); assert(!s_pair.mode);
    pair_begin(a,1,0); pair_cell(64,0); assert(!s_pair.mode && !s_pair.ready);
    pair_begin(a,1,0); pair_end(0); ++a.frame; a.forward[2]=-1;
    pair_begin(a,0,0); assert(!s_pair.mode && ep_stats.pair_reject==3);

    uint32_t v[5]={0};
    assert(trace_key(64,256,-1,v)==0 && trace_key(64,256,-1,v)==0);
    trace_event(0,2,7); trace_event(0,0,7);
    v[4]=1; assert(trace_key(64,256,-1,v)==1);
    trace_event(1,4,-1); trace_event(1,7,-1); trace_event(0,10,-1);
    ep_mode|=EP_LEVELS;
    demand_record(0,8,1);
    trace_finish(70); demand_finish(); assert(!trace_active());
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
    [(f, _, levels)] = pictures(raw.splitlines(),True)
    assert f==70 and list(levels.values())==[9,9]
    assert pinned_footprint(events,levels,1)["payload_bytes"]==1024
    trial=[(k,"memo",0) for k in "ABCDDE"]
    assert pinned_footprint(trial,{},1)["missed_events"]==3
    assert pinned_footprint(trial,dict(A=3,B=3,C=3,D=13,E=9),1)["levels"]==[3,1,2]
    assert pinned_footprint(trial,dict(A=3,B=3,C=3,D=15,E=9),1)["levels"]==[3,0,1]
    assert audit(events)["version_changes"]==1 and audit(events)["built_bytes"]==10752
    lines=["renderer mission id 8, aircraft 26", *raw.splitlines(), "renderer mission id 6, aircraft 26", *raw.splitlines()]
    samples=mission_pictures(lines,8)
    assert samples==[(frame,events)]
    data=profile(samples,8,"map8",6)
    assert evaluate(data,samples,8,"map8",6)["covered"]==4
    for mission, ident in ((6,"map8"),(8,"other")):
        try:
            evaluate(data,samples,mission,ident,6)
        except ValueError:
            continue
        raise AssertionError("accepted wrong map")
    assert [r for k,r,s in events] == ["built","memo","pressure","repeat_pressure","early"]
    for bad in (raw.replace("masks 99","masks 3"), raw.replace("masks 99","masks 42"), raw.replace("lost 0","lost 1"), raw.replace("te 0","te 2"),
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
                "#define world_reads_fog(...) ((void)0)\n#define world_loads_fog(...) ((void)0)\n")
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
    + region(source("runtime/src/gs/gs_prims2d.c"), "int g_trail_depth = 1;", "/* GP0 02h:") + r"""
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
    g_trail_depth=0; check(&l,0,0,0); g_trail_depth=1;
    s_world_z=0; check(&l,0,0,0); s_world_z=1;
    l.trail=0; check(&l,0,0,0); l.trail=1;
    l.z[1]=0; check(&l,0,0,0);
    assert(hw_stats.trail_lines[0]==2 && hw_stats.trail_lines[1]==2 && hw_stats.trail_lines[2]==1);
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
        run(cc, tmp, "detail_state", include + source("game/include/ac3/far_vu.h") + r"""
int g_vu_table_order = 1;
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
    g_detail_context_cache=0;
    assert(detail_changed(a) && detail_changed(a));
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
#define VUF_MATS 8
#define VUF_MATQ 8
static int s_far_material_qw;
#define VUF_CONSTS 13
#define VUF_MAT0 13
typedef struct { uint64_t lo, hi; } qword;
""" + region(source("runtime/src/gs/gs_core.c"), "#define VIF_NOP", "#define DMA_TAG")
        + region(far, "static unsigned char s_vuf_last", "static int vuf_neutral") + r"""
int main(void) {
    unsigned char table[2048]={0};
    assert(vuf_material_upload(table,128)==128);
    assert(vuf_material_upload(table,64)==0);
    for(int i=0;i<2048;i++) {
        table[i]^=1;
        assert(vuf_material_upload(table,128)==8*(1+i/128));
        assert(!vuf_material_upload(table,128));
    }
    s_far_material_qw=0;
    assert(vuf_material_upload(table,8)==8);
    assert(vuf_material_upload(table,16)==16);
    assert(vuf_material_delta(table,0x8005)==0x8005);
    assert(vuf_material_delta(table,0x8005)==0);
    table[128]^=1;
    assert(vuf_material_delta(table,2)==2);
    assert(vuf_material_delta(table,7)==0);
    table[2047]^=1;
    assert(vuf_material_delta(table,0x8007)==0x8000);
    s_far_material_qw=0;
    assert(vuf_material_delta(table,7)==7);
    assert(vuf_material_upload(table,16)==16);
    assert(vuf_material_delta(table,3)==3);
    /* Replay every mask in the two eight-slot tables, runs longer than the
       hole before them included. */
    qword original[142], packet[142], vu[141];
    for (int i=0;i<142;++i) original[i]=(qword){i+11,i+21};
    unsigned saved=0;
    for (int sparse=0;sparse<=2;++sparse) {
        s_vuf_trim=sparse==2;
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
            int n=vuf_pack(packet,original,128,writes);
            int full=14+8*__builtin_popcount(writes)+__builtin_popcount(writes & ~(writes<<1) & ~1u);
            assert(n>=14 && n<=full && full<=142);
            if (!s_vuf_trim) assert(n==full);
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
int g_vu_table_order = 1;
static int s_vuf_near=1, g_vu_near_grid=1, s_vuf_dblk=-1;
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
        run(cc, tmp, "overflow_runs", include
            + source("game/include/ac3/far_vu.h") + r"""
int g_vu_table_order = 1;
typedef int RasterState;
#define AC3_TEST_SCRIPT 1
#define Z_MEET 2048.0f
static int s_vuf_near, batches, total;
""" + region(far, "#define VUF_CONSTS", "void gsb_vu_far(") + r"""
static void vuf_batch(RasterState *r, const FarVuFrame *f, const FarVuTile *tiles, int n, const uint8_t *tail) {
    assert(f->nmat && f->nmat<=8);
    ++batches;
    if (tail) {
        uint32_t dst[VUF_CHUNK*9], nq;
        assert(vuf_group(tiles,n,s_vuf_near ? VUF_CHUNK_D : VUF_CHUNK,&nq)==n && n>1);
        uint32_t *end=vuf_rebase(dst,tiles,n);
        assert(end==dst+9*nq);
        vuf_apply_ids(end,tail,tiles[n-1].nq);
        assert(vuf_check_remap(f,tiles,n,dst,9*nq));
        assert(!vuf_check_remap(f,tiles,n,dst,9*nq-1));
        for(unsigned j=0;j<9*nq;++j) {
            dst[j]^=1;
            assert(!vuf_check_remap(f,tiles,n,dst,9*nq));
            dst[j]^=1;
        }
        const uint32_t *q=end-tiles[n-1].nq*9;
        for(uint32_t j=0;j<tiles[n-1].nq;++j,q+=9) {
            assert((q[8]&255)==tail[j]);
            assert((q[8]>>8)==(tiles[n-1].quads[j*9+8]>>8)+tiles[0].nv);
        }
    }
    for(int i=0;i<n;++i) {
        total+=tiles[i].nq;
        const uint32_t *q=tiles[i].quads;
        for(uint32_t k=0;k<tiles[i].nq;++k,q+=FAR_VU_QUAD_WORDS) {
            unsigned id=tail && i==n-1 ? tail[k] : q[8]&255;
            assert(id<f->nmat && f->mat_key[id]==((q[1]&0xffff0000u)|(q[2]>>16)));
            assert(f->mat_op[id]==((q[4]>>24)&3));
        }
    }
}
#define VUF_CHUNK 24
""" + far[far.rindex("int g_vu_join_local"):] + r"""
int main(void) {
    FarVuFrame f={0};
    uint32_t q[10*FAR_VU_QUAD_WORDS]={0};
    for(int i=0;i<10;++i) q[i*FAR_VU_QUAD_WORDS+2]=i<<16;
    assert(far_material_run(&f,q,q,10)==8);
    assert(far_material_run(&f,q+72,q+72,2)==2);
    FarVuTile t[4]={0};
    for(int i=0;i<4;i++){ t[i].quads=q; t[i].nq=4; t[i].local_mats=1; }
    t[2].nq=10;
    gsb_vu_far(NULL,&f,t,4);
    assert(batches==4 && total==22);
    batches=total=0;
    for(int i=0;i<4;i++) t[i].nq=10;
    gsb_vu_far(NULL,&f,t,4);
    assert(batches==8 && total==40);
    float model[2];
    uint32_t second[9]={0};
    t[0].verts=model; t[0].nq=1;
    t[1].verts=model+1; t[1].nq=1; t[1].quads=second;
    batches=total=0;
    gsb_vu_far(NULL,&f,t,2);
    assert(batches==1 && total==2);
    /* Equal-length near slices of one model can have different materials. */
    s_vuf_near=1;
    t[1].verts=model;
    second[4]=0x02000000;
    batches=total=0;
    gsb_vu_far(NULL,&f,t,2);
    assert(batches==2 && total==2);
    t[0].nv=4; t[1].nv=8; second[8]=0x300;
    g_vu_remap=1;
    batches=total=0;
    gsb_vu_far(NULL,&f,t,2);
    assert(batches==1 && total==2 && second[8]==0x300);
    t[1].fade=1;
    batches=total=0;
    gsb_vu_far(NULL,&f,t,2);
    assert(batches==2 && total==2);
    t[1].fade=0;
    g_vu_remap=0;
    {   /* tiles with the map's tables: a call for each run of one table */
        static FarVuTable tables[3];
        static uint32_t tq[12*FAR_VU_QUAD_WORDS];
        FarVuTile run[7]={0};
        for(int k=0;k<3;++k) for(int m=0;m<FAR_VU_MATS;++m) { tables[k].key[m]=(uint32_t)(100*k+m)<<16|7; tables[k].op[m]=0; }
        for(int k=0;k<3;++k) for(int j=0;j<4;++j) {
            uint32_t *w=&tq[(4*k+j)*FAR_VU_QUAD_WORDS];
            w[1]=tables[k].key[2*j]; w[2]=7u<<16; w[8]=(uint32_t)(2*j);
        }
        const int order[7]={0,0,1,1,1,3,2};
        for(int i=0;i<7;++i) {
            run[i].nv=4; run[i].nq=4; run[i].material_mask=0x55;
            run[i].table=order[i]==3 ? 0 : 1+order[i];
            run[i].local_mats=order[i]==3;
            run[i].quads=order[i]==3 ? q : &tq[4*order[i]*FAR_VU_QUAD_WORDS];
        }
        f.tables=tables;
        batches=total=0;
        gsb_vu_far(NULL,&f,run,7);
        assert(batches==4 && total==28);
        f.tables=NULL;
    }
    uint8_t ids[VUF_CHUNK];
    assert(far_material_run(&f,q,q,8)==8);
    assert(!vuf_remap(&f,t+1,ids) && f.nmat==8);
    t[1].quads=q;
    t[1].nq=4;
    batches=total=0;
    gsb_vu_far(NULL,&f,t,2);
    assert(batches==1 && total==5);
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
    g_vu_join_local=0;
    assert(!vuf_join(&f,&next) && f.nmat==1);
}
""")
        mesh = source("game/logic/ports/exe_a/far_mesh.c")
        run(cc, tmp, "land_edits", include + pool_host() + r"""
static void display_retire_geometry(void) {
    assert(ep_stats.pending==ep_stats.count && ep_stats.bytes==368*1024);
}
#include <stdint.h>
static inline uint32_t tile_model(uint32_t models, uint32_t number) { (void)models; (void)number; return 0; }   /* (tile_model.h; no case here asks it) */
#include <math.h>
typedef uint8_t u8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;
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
static void border_run(int b0, int b1, int along_z) {
    const int patches=0, dir=1, step=1, ring=0, ra=8, gA=8, gB=9;
    const FlPatchWhere pw={0};
    FlRows w={0};
    last_cols=0;
    do {
""" + region(mesh, "/* Repeated border columns may be negative, including -1. */", "            /* the row's two edges") + r"""
    while (0);
    assert(last_cols==b1-b0+2 && last_start==b0);
    return;
full: abort();
}
static s32 bake_x=128, bake_z=128, bake_reach=20;
static void bake(void) {
    fl_reset();
    memset(s_fl_h,0,sizeof s_fl_h);
    memset(s_fl_c,0,sizeof s_fl_c);
    memcpy(s_index,grid,sizeof grid);
    while (s_fl_stage<FL_DONE) fl_build_step(bake_x,bake_z,bake_reach);
}
static void rules(void) {
    s_fm[1]=(FmModel){.corner={7,-8,4,0},.rgb=0x804020,.state=1};
    s_fm[2]=(FmModel){.corner={13,25,-20,16},.rgb=0x032599,.state=1};
    for (int i=0;i<65536;i++) grid[i]=1;
    bake();
    for (int b=-10;b<0;b++) { border_run(b,3,1); border_run(b,-1,0); }
    for (int undo=0;undo<2;undo++) {
        for (u32 j=0;j<16;j++) {
            u32 x=j==0?8:j==15?247:48+j, z=j==0?8:j==15?247:64;
            grid[256*z+x]=undo?1:j%2?2:0;
            far_grid_changed(x,z);
            far_grid_changed(x,z);
        }
        fl_repair();
        s_edit_count=0;
#define SAVE(a) static unsigned char copy_##a[sizeof a]; memcpy(copy_##a,a,sizeof a)
#define CHECK(a) assert(!memcmp(copy_##a,a,sizeof a))
        SAVE(s_mix_x); SAVE(s_mix_z);
        SAVE(s_fl_h); SAVE(s_fl_c); SAVE(s_fl_cc); SAVE(s_fl_bx); SAVE(s_fl_bz);
        SAVE(s_flt_h); SAVE(s_flt_c); SAVE(s_flt_cc);
        bake();
        CHECK(s_mix_x); CHECK(s_mix_z);
        CHECK(s_fl_h); CHECK(s_fl_c); CHECK(s_fl_cc); CHECK(s_fl_bx); CHECK(s_fl_bz);
        CHECK(s_flt_h); CHECK(s_flt_c); CHECK(s_flt_cc);
    }
    /* A flat channel meeting a higher bank. Diagonal low corners
     * have no common edge and must retain the ordinary average. */
    s_fm[3]=(FmModel){.corner={800,800,800,800},.rgb=0,.state=1};
    s_fm[4]=(FmModel){.corner={-800,-800,-800,-800},.rgb=0,.state=1};
    grid[30*256+30]=grid[31*256+30]=3;
    grid[30*256+31]=grid[31*256+31]=4;
    bake(); assert(corner(31,31).y==0);
    g_land_recovery=1;
    bake(); assert(corner(31,31).y==800 && g_land_lower);
    grid[31*256+30]=4; grid[31*256+31]=3;
    bake(); assert(corner(31,31).y==0);
    g_land_recovery=0;
    grid[30*256+30]=grid[31*256+30]=grid[30*256+31]=grid[31*256+31]=1;
    grid[32*256+32]=grid[33*256+33]=0;
    bake();
    assert(fl_mixed(32,32,2));
    assert(s_mix_x[k_fl_row0[1]+16][0] & (1ull<<16));
    assert(s_mix_z[k_fl_row0[1]+16][0] & (1ull<<16));
    assert(!fl_mixed(36,36,2));
    FlRows w={.along_z=1,.step=2,.rA=16,.rB=17};
    assert(fl_patch(&w,16,1));
    const FarMeshVertV *v=s_fl_strip[0][0].patch;
    assert(s_fl_ns==1 && s_patch_used==10 && !s_fl_strip[0][0].cols);
    assert(!memcmp(v+3,v+4,16) && !memcmp(v+5,v+6,16));
    assert(v[0].x==v[6].x+2048 && v[0].z==v[6].z-2048);
    s_fm[1].cliff=1;
    data[1]=64; data[3]=256; data[4]=512;
    data[16]=4; data[64]=1; data[69]=0x03020100;
    data[17]=20; data[18]=((u32)(u16)-1500<<16)|20; data[19]=10;
    data[22]=((u32)(u16)-1500<<16)|10; data[20]=11|(11<<16); data[21]=12; data[25]=12;
    w.step=1;w.rA=36;w.rB=37;
    assert(fl_patch(&w,36,-1));
    assert(s_patch_used==16 && s_fl_ns==1 && s_fl_strip[0][0].skip==16);
    assert(v[12].x==v[13].x && v[12].z==v[13].z && v[12].y-v[13].y==1500);
    {   /* the wall seen from behind: left out (its face only: no patch);
         * the old rules (native_batch +32) draw it from either side */
        FlRows back=w; back.cam_x=back.cam_z=2*((36-128)*2048+1024);
        const u32 culled=g_land_culled, used=s_patch_used, ns=s_fl_ns;
        const FarLandStrip keep=s_fl_strip[0][0];
        s_patch_used=0; s_fl_ns=0;
        assert(!fl_patch(&back,36,-1)); assert(g_land_culled==culled+1); assert(!s_patch_used && !s_fl_ns);
        g_land_recovery=2;
        assert(fl_patch(&back,36,-1)==2 && g_land_hidden==1 && !s_patch_used && !s_fl_ns);
        g_land_recovery=0;
        g_land_rules=0;
        assert(fl_patch(&back,36,-1) && s_patch_used==4 && s_fl_ns==1);
        g_land_rules=1;
        /* a full patch budget: the cell is left coarse, counted */
        const u32 budget=g_land_budget;
        s_patch_used=FM_MAX_VERTS/2-5; s_fl_ns=0;
        assert(!fl_patch(&w,36,-1) && g_land_budget==budget+1 && s_patch_used==FM_MAX_VERTS/2-5);
        s_patch_used=used; s_fl_ns=ns; s_fl_strip[0][0]=keep;
    }
    {   /* non-planar 012/213 strip, two opposed camera positions */
        const FarLandStrip keep=s_fl_strip[0][0];
        const u32 used=s_patch_used, ns=s_fl_ns;
        const int centre=(36-128)*2048+1024;
        FlRows fold=w;
        s_patch_used=s_fl_ns=0;
        g_land_recovery=2;
        data[17]=0; data[18]=10; data[19]=10<<16; data[22]=(10<<16)|10;
        data[20]=data[21]=0; data[25]=10;
        fl_faces_reset();
        fold.cam_x=centre-20; fold.ry=20; fold.cam_z=centre-10;
        assert(fl_patch(&fold,36,1)==1 && s_patch_used==4);
        assert(s_fl_face[0].k[0]==FL_FOLDED && v[0].x==20 && v[1].x==30);
        assert(!memcmp(v+2,v+3,16));
        fold.cam_x=centre+20; fold.ry=-20; fold.cam_z=centre+10;
        assert(fl_patch(&fold,36,1)==1 && s_patch_used==10 && s_fl_ns==1);
        assert(!memcmp(v+3,v+4,16) && !memcmp(v+5,v+6,16) && !memcmp(v+6,v+7,16));
        assert(v[8].z==-10 && v[9].z==0 && s_fl_face[0].k[0]==FL_FOLDED);
        assert(g_land_fold_tests==2 && g_land_fold_partial==2);
        fold.cam_x=centre-20; fold.ry=20;
        assert(fl_patch(&fold,36,1)==2 && s_patch_used==10);
        data[25]=0;
        fl_faces_reset();
        fold.cam_z=centre-10;
        assert(fl_patch(&fold,36,1)==1 && s_patch_used==16 && !s_fl_face[0].k[0]);
        assert(g_land_fold_tests==3 && g_land_fold_partial==2);
        g_land_recovery=0;
        s_patch_used=used; s_fl_ns=ns; s_fl_strip[0][0]=keep;
    }
    {   /* a skirt under the ground level: its positions raised to FM_UNDER,
         * a face wholly under it not baked; the old rules keep both */
        const FarLandStrip keep=s_fl_strip[0][0];
        const u32 used=s_patch_used, ns=s_fl_ns;
        s_patch_used=s_fl_ns=0;
        data[17]=20; data[18]=(4096u<<16)|20; data[19]=10;
        data[22]=(4096u<<16)|10; data[20]=11|(11<<16); data[21]=12; data[25]=12;
        fl_faces_reset();
        FlRows sk=w; sk.cam_x=sk.cam_z=2*((36-128)*2048+1024);
        assert(fl_patch(&sk,36,-1)==1 && s_patch_used==4);
        assert(v[1].y==sk.ry+FM_UNDER && v[0].y==sk.ry);   /* (0 stays, 4096 raised) */
        data[17]=(100u<<16)|20; data[19]=(100u<<16)|10;    /* (all four under) */
        fl_faces_reset(); s_patch_used=s_fl_ns=0;
        assert(!fl_patch(&sk,36,-1) && !s_fl_model[1][1]);
        g_land_rules=0; fl_faces_reset(); s_patch_used=s_fl_ns=0;
        assert(fl_patch(&sk,36,-1) && s_patch_used==4 && v[1].y==sk.ry+4096);
        g_land_rules=1; fl_faces_reset();
        data[17]=20; data[18]=((u32)(u16)-1500<<16)|20; data[19]=10;
        data[22]=((u32)(u16)-1500<<16)|10; data[25]=12;
        s_patch_used=used; s_fl_ns=ns; s_fl_strip[0][0]=keep;
    }
    data[64]=4; data[78]=0xFF;
    fl_faces_reset();   /* (the model changed: baked again, and its bad index gives the cell up) */
    assert(!fl_patch(&w,36,-1));
    assert(s_patch_used==16 && s_fl_ns==1 && s_fl_strip[0][0].skip==16);
    assert(fl_mixed(36,36,1));
    g_land_recovery=16;
    s_fl_ns=FL_PATCH_STRIPS-3; s_patch_used=0;
    assert(fl_attempt(0,0) && !fl_attempt(0,1) && !fl_attempt(1,0));
    assert(g_land_presplit==2);
    s_fl_ns=0; s_patch_used=FL_PATCH_VERTS-5;
    assert(!fl_attempt(0,0));
    g_land_recovery=0;
    assert(fl_attempt(0,0));
    far_grid_changed(248,128);
    assert(s_edit_count>FL_EDITS);
    s_edit_count=0;
}

/* the same edits with the current rules (g_land_banks), then while the bake
 * is under way: whatever the order, the grids of a whole bake */
static void banks(void) {
    g_land_banks=1; g_land_recovery=0; g_land_rules=1;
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
    if (!s_fl_face) { s_fl_face=malloc(FL_FACES*sizeof *s_fl_face); s_fl_fv=memalign(16,FL_FVERTS*sizeof *s_fl_fv); }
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
        FlFace f[2]={{.k={0,1,2,3},.d=5}};
        const u32 n=fl_cut(f,1);
        int under=0; for (int k=0;k<4;k++) under+=mask>>k&1;
        if (mask==0||mask==15||mask==9||mask==6) { assert(n==1 && s_fl_nfv==4); continue; }
        assert(n==(under==1?2u:1u) && (n==1 || f[1].d==5));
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
    g_land_banks=1; g_land_rules=1; g_land_topology=1;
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
    {   /* a folded quad with one side hidden: made for the picture, the hidden triangle without area */
        const FarLandStrip keep=s_fl_strip[0][0]; const u32 ns=s_fl_ns, was=s_patch_used, runs=s_fl_runs;
        const u32 d17=data[17], d18=data[18], d19=data[19], d20=data[20], d21=data[21], d22=data[22], d25=data[25];
        const int centre=(36-128)*2048+1024;
        FlRows fold=w; fold.cam_x=centre-20; fold.ry=20; fold.cam_z=centre-10;
        s_patch_used=s_fl_ns=s_fl_runs=0; g_land_recovery=2;
        data[17]=0; data[18]=10; data[19]=10<<16; data[22]=(10<<16)|10; data[20]=data[21]=0; data[25]=10;
        fl_faces_reset();
        assert(fl_patch(&fold,36,1)==1 && s_fl_made==1 && corners_of(&s_fl_strip[0][0])==4);
        assert(cn[0].x==20 && cn[1].x==30 && !memcmp(&cn[2].x,&cn[3].x,3*sizeof(float)) && cn[1].w==2048 && !cn[2].w);
        g_land_recovery=0;
        data[17]=d17; data[18]=d18; data[19]=d19; data[20]=d20; data[21]=d21; data[22]=d22; data[25]=d25;
        fl_faces_reset(); s_fl_strip[0][0]=keep; s_fl_ns=ns; s_patch_used=was; s_fl_runs=runs; s_fl_made=0;
    }
    const u32 used=s_patch_used, out=g_land_outside, hidden=g_land_hidden;
    w.sides=&shut; assert(fl_patch(&w,36,1)==2 && s_patch_used==used && g_land_outside==out+1 && g_land_hidden==hidden+1);
    w.sides=&open; w.from=1e9f; assert(fl_patch(&w,36,1)==2 && s_patch_used==used);
    w.from=-1e30f;
    seen_faces=0; fl_faces_reset(); assert(fl_patch(&w,36,1)==2 && s_patch_used==used && g_land_unseen); seen_faces=1; fl_faces_reset();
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
    ep_mode=EP_POOL; g_land_banks=0; rules(); banks(); cuts(); cells();
    assert(ep_stats.count==1 && ep_stats.bytes==368*1024);
    fl_pool_retire();
    assert(!ep_stats.bytes && !ep_stats.pending && !s_fl_face && !s_fl_quad);
    ep_stats.stages=EP_PROBE;
    clock_step=0;
    FarMeshFrame camera={.h=160,.squeeze=1,.alpha0=5000,.r={{1,0,0},{0,1,0},{0,0,1}}};
    camera.ofx=160; camera.ofy=120;
    u32 heights[]={0,0};
    FarLandStrip ground[]={
        {.cols=2,.h={heights,heights},.org={-32,512,768},.ba={64,0,-128},.ab={0,0,128}},
        {.cols=2,.h={heights,heights},.org={-128,256,256},.ba={256,0,-256},.ab={0,0,256}}};
    horizon_land(&camera,ground,2);
    assert(ep_stats.horizon_writes && ep_stats.horizon_hidden==1);
    horizon_land(&camera,ground,1); /* starts empty */
    ground[1].org[1]=180; horizon_land(&camera,ground,2); /* bottom gap */
    ground[1].org[1]=256; ground[1].org[2]=120; horizon_land(&camera,ground,2); /* near clip */
    ground[1].org[2]=256; ground[1].morph[3]=1; heights[0]=1; horizon_land(&camera,ground,2);
    assert(ep_stats.horizon_hidden==1 && ep_stats.hz_gaps);
    ep_stats.policy|=EP_SPANS;
    heights[0]=0; ground[1].morph[3]=0; ground[1].org[1]=170;
    ground[0].org[1]=400;
    horizon_land(&camera,ground,2);
    assert(ep_stats.detached && ep_stats.detached_hits==1);
    ground[0].org[1]=8; horizon_land(&camera,ground,2);
    assert(ep_stats.detached_hits==1);
    ground[0].org[1]=512;
    u32 ramp[]={0,2,4,6,9,10};
    FarLandStrip span_test=ground[0]; span_test.cols=6; span_test.h[0]=ramp; span_test.h[1]=ramp;
    assert(horizon_width(&span_test,0)==3);
    span_test.morph[3]=1; assert(horizon_width(&span_test,0)==1);
    span_test.morph[3]=0; memset(ramp,0,sizeof ramp);
    horizon_land(&camera,&span_test,1); assert(ep_stats.hz_merged==4);
    s16 face[]={-256,-256,0,2048, 256,-256,0,2048, -256,256,0,0, 256,256,0,0};
    FarPatchRun runs[]={{face,NULL,4,{0,0,2048}},{face,NULL,4,{0,0,1024}}};
    FarLandStrip strip={.runs=runs,.nruns=2};
    probe_land(&camera,&strip,1,10);
    assert(ep_stats.probe_hidden==1 && ep_stats.probe_cells && ep_stats.probe_tick==10);
    assert(ep_stats.bytes==6144 && ep_stats.probe_faces==2);
    strip.nruns=1; probe_land(&camera,&strip,1,11);  /* no stale coverage */
    strip.nruns=2;
    runs[1].at[2]=2048; probe_land(&camera,&strip,1,12);  /* equal depth */
    runs[1].at[2]=1024; runs[1].at[0]=160; probe_land(&camera,&strip,1,13); /* partial */
    runs[1].at[0]=0; camera.alpha0=1025; probe_land(&camera,&strip,1,14);
    camera.alpha0=5000; face[12]=-256; probe_land(&camera,&strip,1,15); /* degenerate */
    assert(ep_stats.probe_hidden==1 && ep_stats.probe_tick==10);
    clock_step=60000; probe_land(&camera,&strip,1,16); assert(ep_stats.probe_stops);
    ep_stats.pressure=EP_HIGH; probe_land(&camera,&strip,1,17); assert(!ep_stats.count);
    ep_stats.pressure=EP_NORMAL;
    ep_stats.stages=EP_EDGE;
    s_fl_stage=FL_DONE; g_land_rules=1;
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
    edge_reset(); ep_stats.stages=0;
    max_block=128*1024;
    assert(fl_pool_open() && ep_stats.count==4);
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
static qword s_pkt[1][400000];
static int s_cur, s_n, s_after_vu, s_state_epoch;
static void room(int n) { assert(s_n+n<400000); }
static void far_mesh_consts(const RasterState *rs, const FarMeshFrame *f) { abort(); }
#define GIF_TAG(n,eop,pre,prim,flg,nreg) ((uint64_t)(n) | (uint64_t)(eop)<<15 | (uint64_t)(pre)<<46 | (uint64_t)(prim)<<47 | (uint64_t)(flg)<<58 | (uint64_t)(nreg)<<60)
#define FAR_MESH_PRIM 0x4c
#define VU_MESH_PROG 1024
""" + region(gscore, "#define VIF_NOP ", "#define VIF_MPG") + region(gscore, "#define VIF_UNPACK_V4_32", "\n") + "\n"
    + region(gscore, "static inline void vif_qword(", "\n}\n") + "\n}\n"
    + region(gsvu, "#define VIF_STCYCL(", "\n") + "\n" + region(gsvu, "#define VIF_UNPACK(", "\n") + "\n" + r"""
/* what the DMA sends for a REF with TTE: the tag's two codes, the data */
static void dma_ref(uint32_t bit, const void *data, int qwc, uint32_t v0, uint32_t v1) {
    assert(!((uintptr_t)data&15));
    vif_qword(&s_pkt[0][s_n++], VIF_NOP, VIF_NOP, v0, v1);
    memcpy(&s_pkt[0][s_n], data, 16*(size_t)qwc); s_n+=qwc;
}
""" + region(farmesh, "#define VUM_MAX", "static void far_mesh_consts") + region(farmesh, "static void far_mesh_vu(const RasterState *rs, const FarMeshVertV *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips,\n                        const FarMeshFrame *f, uint64_t prim)\n{", "/* Tile faces from where they were baked")
    + region(farmesh, "#define VIF_STMOD(", "/* ---- the land from baked grids, on VU1") + r"""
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
            if (!i || (uint32_t)(run[runs-1].n/4)>=(uint32_t)len) run[runs++]=(FarPatchRun){q[i][0],c[i],0,{tile*2048-90000,-777,50000-tile*2048}};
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
        s_n=0; far_patch_runs(&f,&s); vif(1);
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
    + region(mesh, "int g_land_rules = 1;", "static void fl_fill")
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
    /* the old rule (native_batch +32) still selectable: it took the diagonal */
    g_land_rules = 0;
    for(int i=0;i<4;i++) s_index[64+i][64+i]=0;
    assert(cell_covered(64,64,4));
    g_land_rules = 1;
    assert(!cell_covered(64,64,4));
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
        run(cc, tmp, "detail_cache", include + r"""
typedef uint32_t u32;
typedef int32_t s32;
typedef int16_t s16;
#define FAR_VU_QUAD_WORDS 9
typedef uint8_t u8;
typedef uint16_t u16;
""" + region(terrain, "#ifdef AC3_DEBUG\n#define NVC_LOG2 9", "typedef struct { s32 tx, tz;") + r"""
typedef struct { u32 addr; } FtModel;
static FtModel s_model[2];
typedef struct { u32 nq; const u32 *quads; } FarVuTile;
static struct { s32 x,z; u32 index; } s_cell[4];
#define NQ_MAX 100
static u32 s_near_written[2];
static u32 s_nquad[2][NQ_MAX][9], s_nvc_gen=1, s_nbuf, s_nq, g_quad_spills, builds, writes;
static int g_far_detail_cache=1;
static int tv_level(void) { return 1; }
static int tv_tile(int x,int z,u32 i,u32 addr) { ++builds; return 1; }
static void vary_quad(const FtModel *m,u32 *d) { d[0] += builds; }
static void display_far_range(void *p,u32 b) { ++writes; }
""" + region(terrain, "/* A one-quad cell would", "static FarVuTile s_vsorted") + r"""
#define VARY(t, k, buf, end) vary_detail(t, &s_model[s_cell[k].index], s_cell[k].x, s_cell[k].z, buf, end)
int main(void) {
    g_detail_wide=g_dense_cache=0;
    u32 in[64*9]={0}, end=100;
    FarVuTile t={2,in};
    s_detail_frame=1;
    VARY(&t,0,0,&end);
    const u32 *first=t.quads;
    assert(first[0]==1);
    s_cell[1].x=NVC/2;   /* the same line at one probe */
    t.quads=in;
    VARY(&t,1,0,&end);
    assert(t.quads!=first && first[0]==1 && builds==2);
    ++s_detail_frame;
    t.quads=in;
    VARY(&t,0,0,&end);
    assert(t.quads==first && builds==2 && writes==1);
    ++s_nvc_gen;
    ++s_detail_frame;
    t.quads=in;
    VARY(&t,0,0,&end);
    assert(builds==3 && first[0]==3 && writes==2);
    g_far_detail_cache=0;
    ++s_detail_frame;
    t.quads=in;
    VARY(&t,0,0,&end);
    assert(t.quads!=first && builds==4 && writes==2);
    g_detail_wide=g_far_detail_cache=g_dense_cache=1;
    t.nq=37;
    ++s_detail_frame;
    for (int i=0;i<2;++i) {
        t.quads=in;
        VARY(&t,i,1,&end);
        if (!i) first=t.quads;
        else assert(first!=t.quads && first[0]==5 && t.quads[36*9]==6);
    }
    assert(writes==4);
    ++s_detail_frame;
    for (int i=0;i<2;++i) {
        t.quads=in;
        VARY(&t,i,1,&end);
        assert(t.quads[0]==5+i && builds==6 && writes==4);
    }
    /* Force primary line collisions, then hit both lines after retirement. */
    t.nq=1;
    s_cell[1].x=32;
    ++s_detail_frame;
    const u32 *held[2];
    for(int i=0;i<2;++i) {
        t.quads=in;
        VARY(&t,i,1,&end);
        held[i]=t.quads;
    }
    assert(held[0]!=held[1] && *held[0]==7 && *held[1]==8 && g_detail_alt==1);
    assert(s_detail_dirty[0]&1);
    ++s_detail_frame;
    for(int i=1;i>=0;--i) {
        t.quads=in;
        VARY(&t,i,1,&end);
        assert(t.quads==held[i] && builds==8);
    }
    g_detail_wide=0;
    t.quads=in;
    VARY(&t,1,1,&end);
    assert(g_tail_single==1 && *held[0]==7 && *held[1]==8);
    g_far_detail_cache=0;
    g_compact_spans=1;
    t.nq=4;
    for (int i=0;i<4;i++) {
        tail_begin(0);
        end=NQ_MAX;
        t.quads=in;
        s_near_written[0]=i==2 ? 97 : 0;
        if (i==3) ++s_nvc_gen;
        VARY(&t,0,0,&end);
        assert(end==96 && s_tail_dirty==(i==1 ? NQ_MAX : 96));
        assert(g_tail_saved==(i ? 4 : 0));
    }
}
""")
        run(cc, tmp, "terrain_chunks", include + r"""
#define Z_MEET 2048.0f
#define FAR_VU_QUAD_WORDS 9
typedef struct { const uint32_t *quads; uint32_t nq, nv, fade, material_mask, packed, clip; } FarVuTile;
static int g_vu_table_order = 1;
""" + region(far, "#define VUF_CONSTS", "void gsb_vu_far(") + r"""
int main(void)
{
    uint32_t src[9]={0x03020100,0,0,0,0,0,0,0,0x205}, dst[24*9], total;
    FarVuTile tiles[25];
    for(int i=0;i<25;i++) tiles[i]=(FarVuTile){src,1,6,0,0};
    int pending=0;
    assert(!vuf_bank(&pending,13,13,0));
    assert(vuf_bank(&pending,13,13,0)==192);
    assert(!vuf_bank(&pending,7,7,1));
    assert(!vuf_bank(&pending,8,8,1) && !pending);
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
    assert(vuf_used(tiles,25,8)==255);
    tiles[0].material_mask=4;
    tiles[1].material_mask=128;
    assert(vuf_used(tiles,2,8)==132);
    assert(vuf_used(tiles,3,8)==255);
    assert(vuf_used(tiles,2,4)==15);
    assert(vuf_group(tiles,25,24,&total)==24 && total==24);
    tiles[2].packed=1;
    assert(vuf_group(tiles,25,24,&total)==2 && total==2);
    tiles[2].packed=0;
    assert(vuf_rebase(dst,tiles,24)==dst+216);
    for(int i=0;i<24;i++) {
        assert(dst[9*i]==src[0]+i*6*0x01010101u);
        assert(dst[9*i+8]==0x205+i*6*256);
    }
    int clips; assert(vuf_tables(tiles,25,&clips)==1 && !clips);
    tiles[3].fade=1;
    assert(vuf_tables(tiles,25,&clips)==3 && vuf_tables(tiles+3,1,&clips)==2);
    assert(vuf_group(tiles,25,12,&total)==3 && total==3);
    /* tiles of any level of the fade share a call; with a batch that blends
     * whole, the others too. Fades first (g_vu_table_order 0): one level. */
    tiles[4].fade=2; tiles[5].fade=4;
    assert(vuf_group(tiles+3,22,12,&total)==3);
    s_vuf_blend=1; assert(vuf_group(tiles,25,12,&total)==12); s_vuf_blend=0;
    g_vu_table_order=0; assert(vuf_group(tiles+3,22,12,&total)==1); g_vu_table_order=1;
    tiles[4].fade=tiles[5].fade=0;
    tiles[1].nv=9;
    assert(vuf_group(tiles,25,12,&total)==3 && total==3);
    vuf_rebase(dst,tiles,3);
    assert(dst[18]==src[0]+15*0x01010101u && dst[26]==0x205+15*256);
    tiles[1].nv=203;
    assert(vuf_group(tiles,25,12,&total)==2);
    tiles[1].nv=204;
    assert(vuf_group(tiles,25,12,&total)==1);
    tiles[1].nv=9;
    g_vu_wide_groups=0;
    assert(vuf_group(tiles,25,12,&total)==1);
    g_vu_wide_groups=1;
    tiles[1].nv=0;
    assert(vuf_group(tiles,25,12,&total)==1);
    for(int i=0;i<25;i++) tiles[i]=(FarVuTile){src,8,24,0,0};
    assert(vuf_group(tiles,25,24,&total)==3 && total==24);
    assert(vuf_group(tiles,25,12,&total)==1 && total==8);
    for(int i=0;i<25;i++) tiles[i].nq=1;
    assert(vuf_group(tiles,25,24,&total)==8 && total==8);
    for(int i=1;i<=7;i++) src[i]=0x12340000u+i;
    vuf_rebase(dst,tiles,8);
    for(int i=0;i<8;i++) {
        assert(!memcmp(dst+9*i+1,src+1,7*sizeof(uint32_t)));
        assert(dst[9*i]==src[0]+i*24*0x01010101u);
        assert(dst[9*i+8]==0x205+i*24*256);
    }
    for(int i=0;i<3;i++) tiles[i]=(FarVuTile){src,11,104,0,0};
    assert(vuf_group(tiles,3,24,&total)==2 && total==22);
    assert(vuf_group(tiles,3,12,&total)==1);
    g_vu_wide_groups=0;
    assert(vuf_group(tiles,3,24,&total)==1);
    g_vu_wide_groups=1;
    tiles[0].nv=tiles[1].nv=105;
    assert(vuf_group(tiles,3,24,&total)==1);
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
            for (unsigned skew = 1; skew < 4; ++skew) {
                tile.quads = words + skew;
                g_vu_far_first_chunk = 0;
                assert(!vuf_first(&tile, chunk));
                g_vu_far_first_chunk = 1;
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
static int spoilt, replacement, s_img_on, g_gs_imgcache, s_hybrid;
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
            if(ep_mode & EP_COST) residency_touch(page_key(x,y,d),0);
            return TEXC_BLOCK0+i*128;
        }
    }
    const int span=slot_span(d), i=texture_slot_free(span);
    for(int j=0;j<span;j++) s_slots[i+j]=(TexSlot){.valid=1,.head=i,.used=++s_use_clock,
                                                   .tpx=j?-1:x,.tpy=y,.depth=d};
    if(ep_mode & EP_COST) residency_touch(page_key(x,y,d),0);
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
    s_page_lazy=s_hybrid && adaptive_lazy(&p,&rs);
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
static void reset(int mode) {
    s_img_on=-1; g_gs_imgcache=mode;
    if(ep_mode & EP_COST) memset(s_heat,0,sizeof s_heat);
    imgc_layout(); imgc_reset();
    assert(s_hybrid==(mode==1 || mode==2));
    memset(s_slots,0,sizeof s_slots);
    transferred=0;
}
static void frame(void) {
    ++s_img_frame;
    s_clut_frame=s_use_clock;
    if(s_hybrid) adaptive_frame();
}
static unsigned cycle(int mode,int count) {
    reset(mode);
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
    reset(2);
    int h=0, draws=0, cuts=0;
    churn_bytes=0;
    for(int f=0;f<12000;f++) {
        if(f%179==0) {reset(1); reset(0); reset(2);}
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
    reset(1); reset(2); reset(0);
    for (int x=-1; x<=257; ++x) for(int y=-1; y<=257; ++y) {
        int fits=0;
        for(unsigned q=0;q<4;++q) fits+=adaptive_fits(&x,&y,1,q);
        assert(fits==(x>=1 && x<=254 && y>=1 && y<=254 &&
                      (x<127 || x>128) && (y<127 || y>128)));
    }
    reset(1);
    s_adaptive.pressure=1;
    PrimState first={320,0,0};
    assert(!draw(first,0));
    u[0]+=128; u[1]+=128;
    assert(!draw(first,0) && s_adapt[adaptive_key(320,0,0)].cooldown);
    u[0]-=128; u[1]-=128;
    assert(adaptive_key(960,256,1)<0 && adaptive_key(320,0,2)<0);
    assert(adaptive_key(256,0,0)<0 && adaptive_key(321,0,0)<0);
    assert(cycle(0,4)==4*32768);
    assert(cycle(1,4)==4*32768 && !s_adaptive.stats.loads);
    unsigned base=cycle(0,5), compact=cycle(1,5);
    printf("Adaptive Pages, synthetic 5 pages in 4 slots over 16 frames: %u -> %u bytes, %u loads, %u hits\n",
           base,compact,s_adaptive.stats.loads,s_adaptive.stats.hits);
    assert(base==16*5*32768 && compact<base && s_adaptive.stats.loads && s_adaptive.stats.hits);
    imgc_layout(); imgc_reset();
    assert(s_adaptive.stats.hits && s_adaptive.stats.loads && !s_adaptive.pressure);
    g_gs_imgcache=0; imgc_layout();
    assert(!s_adaptive.stats.hits && !s_adaptive.stats.loads);
    for(int d=0;d<=1;d++) for(int q=0;q<4;q++) {
        reset(2);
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
    reset(2);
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
    const uint64_t reference=churn_bytes;
    reset(0);
    /* One hot page and bursts of four streaming pages. Same trace twice. */
    unsigned reloads[2];
    for (int mode=0;mode<2;mode++) {
        ep_mode=mode ? EP_COST : 0;
        reset(0);
        for(int i=0;i<64;i++) {
            for(int j=0;j<5;j++) texture_slot(320,0,0);
            for(int j=0;j<4;j++) texture_slot(384+64*((i*4+j)%10),0,0);
        }
        reloads[mode]=transferred/32768;
    }
    printf("Emotion cache: burst uploads %u -> %u\n",reloads[0],reloads[1]);
    assert(reloads[1]<reloads[0] && ep_stats.cost_changed);
    reset(0);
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
    seed=12345678;
    churn_test();
    assert(churn_bytes<reference);
    reset(0);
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
    assert(!ep_tick(500));
    ep_mode=EP_POOL;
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
    ep_mode = EP_POOL | EP_LEVELS | EP_FORECAST;
    FarVuFrame f = {.h=128};
    f.r[2][2]=1;
    float v[8]={0,0,-10,1, 0,0,10,1};
    FarVuTile t={.verts=v,.nv=2};
    t.o[2]=512;   assert(demand_range(&f,&t,1,65536)==1);
    t.o[2]=6144;  assert(demand_range(&f,&t,1,65536)==3);
    t.o[2]=12288; assert(demand_range(&f,&t,1,65536)==6);
    t.o[2]=24576; assert(demand_range(&f,&t,1,65536)==12);
    t.o[2]=65536; assert(demand_range(&f,&t,1,65536)==8);
    assert(demand_range(&f,&t,1,131072)==12);
    struct { FarVertexRef tag; int16_t v[8]; } pair = {{0},{0,0,-10,1,0,0,10,1}};
    t.verts=&pair; t.packed=1;
    assert(demand_range(&f,&t,1,65536)==8);
    t.o[2]=5;
    assert(demand_range(&f,&t,1,65536)==15);
    t.o[2]=24576; t.clip=1;
    assert(demand_range(&f,&t,1,65536)==15);
    t.clip=0; s_demand.vertices=DEMAND_VERTICES;
    assert(demand_range(&f,&t,1,65536)==15);
    demand_record(0,1,0); demand_record(0,8,1);
    demand_record(23,12,0); demand_record(23,12,0);
    demand_record(24,8,0);
    demand_finish();
    assert(ep_stats.untracked==1 && ep_stats.demand[4]==1 && ep_stats.demand[2]==1 && ep_stats.absent==1);
    demand_reset();
    for(unsigned frame=0;frame<32;frame++) {
        assert(demand_ready());
        demand_record(2,8,1); demand_record(frame&1,1,0); demand_finish();
    }
    assert(ep_stats.useful[0]==29 && ep_stats.unused[0]==29 && ep_stats.missed[0]==29);
    assert(ep_stats.useful[1]==52 && !ep_stats.unused[1] && !ep_stats.missed[1]);
    assert(ep_stats.useful[2]==17 && ep_stats.unused[2]==17 && ep_stats.missed[2]==17);
    ep_sample(7,100);
    assert(!demand_ready() && !demand_ready() && ep_stats.paused==1);
    demand_finish();
    assert(!s_demand.filled);
    ep_sample(60,100);
    s_demand.ticks=120000;
    assert(!demand_ready());
    demand_finish();
    assert(s_demand.filled==1 && ep_stats.demand_peak==120000);
    /* Exhausting the probe must never lose a late material request. */
    ep_stats.stages=EP_NEAR|EP_BOUNDS;
    for (int i=0;i<20;i++) {
        demand_record(3,8,1);
        s_demand.ticks=120000;
        assert(!demand_ready());
        demand_request(7);
        demand_finish();
        assert(s_demand.previous==136 && !s_demand.paused && !s_demand.requests);
    }
    assert(s_demand.filled==16 && ep_stats.sampled==53);
    assert(ep_stats.demand[3]==52);
    demand_reset();
    t.o[2]=1024; t.radius=256;
    assert(demand_near(&f,&t,1,65536));
    assert(demand_range(&f,&t,1,65536)==1 && ep_stats.bound_hits && !s_demand.vertices);
    t.o[2]=2816;
    assert(!demand_near(&f,&t,1,65536));  /* sphere crosses the safety margin */
    t.o[2]=1024;
    FarVuTile batch[]={t,t};
    batch[1].o[2]=8000;
    assert(!demand_near(&f,batch,2,65536));
    t.clip=1; assert(!demand_near(&f,&t,1,65536));
    t.clip=0; f.r[2][2]=1.25f; assert(!demand_near(&f,&t,1,65536));
    assert(demand_range(&f,&t,1,65536)==1 && s_demand.vertices==2);
    f.r[2][2]=1; t.radius=0; assert(!demand_near(&f,&t,1,65536));
    /* Rounded bounds may add levels, but cannot take any away. */
    for (int i=1;i<60000;i+=53) {
        t.o[2]=(float)i; s_demand.vertices=0;
        unsigned exact=demand_range(&f,&t,1,65536);
        t.radius=256;
        assert(!(exact & ~demand_range(&f,&t,1,65536)));
        if (demand_near(&f,&t,1,65536)) assert(exact==1);
        t.radius=0;
    }
    for(int i=0;i<DEMAND_BATCHES;i++) assert(demand_ready());
    assert(!demand_ready());
    printf("Terrain demand: packed and float LOD, reset, pressure and 3/6/15-picture prediction OK\n");
}
""")
        run(cc, tmp, "cloud_samples", include + r"""
typedef struct { uint32_t rgba[4]; } GsPuff;
""" + region(source("runtime/src/gs/gs_clouds.c"), "static inline unsigned puff_colours(", "#endif") + r"""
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
        run(cc, tmp, "mip_layers", include + r"""
#include <stdio.h>
static uint32_t s_img_frame = 1, s_tile_ver[128];
static int g_stable_mip_palette = 1;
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
#include <stdlib.h>
static int fail_levels;
static void *test_alloc(size_t n) { return fail_levels && n == 10752 ? NULL : malloc(n); }
#define malloc test_alloc
""" + source("runtime/src/gs/gs_mip.h") + source("runtime/src/gs/gs_mip_cells.c") + r"""
#undef malloc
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
    s_mpj.layer=1; fail_levels=1;
    gsb_mip_map_begin(); gsb_mip_map_quad(20u<<16,6u<<16,0); gsb_mip_map_end();
    assert(!s_mpj.layer && !s_nmpl && !s_mpl && !s_mpl_lv && mpl_find(6,20)<0);
    assert(!g_mip_layers && !g_mip_layer_pairs && g_mip_pairs_alone==1);
    fail_levels=0; map(q,n); assert(g_mip_layers==1);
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
    for (int i=0; i<64; ++i) {
        const int hd=i&1, fy=(i&2 ? 2 : 1)<<16, samples=i&4 ? 4 : 1;
        s_map = *gs_layout(hd, fy, samples, i&8, i&16, i&32);
        assert(s_map.slots == (hd ? 33 : (i&6)!=6 ? 41 : i==14 ? 24 : 21));
        assert(STAGE_BLK + STAGE_W * STAGE_H / 128 == CLUT_BLK);
        assert(TEXC_BLOCK0+TEXC_SLOT_BLKS*s_map.slots <= IMG_BLK);
        if (s_map.samples) assert(rep_slots_fit() == 10);
        if (s_map.samples && s_map.stage_shift) assert(STAGE_W == 256 && STAGE_H == 64);
    }
    assert(post_scratch(&k_map480m,0)<0);
    ep_stats.stages=EP_POST;
    for (int i=0;i<64;i++) {
        const int hd=i&1, fy=(i&2 ? 2 : 1)<<16, samples=i&4 ? 4 : 1;
        s_map=*gs_layout(hd,fy,samples,i&8,i&16,i&32);
        assert(s_map.slots==(hd ? 33 : (i&6)!=6 ? 41 : i&8 ? 24 : 21));
        if (s_map.stage_shift) {
            assert(post_scratch(&s_map,0)==240 && post_scratch(&s_map,1)<0 && post_scratch(&s_map,-1)<0);
            assert(POST_PAGES==16 && 240+POST_PAGES<=STAGE_BLK/32);
            --s_map.clut_blk; assert(post_scratch(&s_map,0)<0);
            ++s_map.clut_blk; ++s_map.stage_blk; assert(post_scratch(&s_map,0)<0);
            --s_map.stage_blk; s_map.samples=0; assert(post_scratch(&s_map,0)<0);
        } else assert(post_scratch(&s_map,0)==STAGE_BLK/32);
    }
    ep_stats.stages=0;
    for (int small=0; small<2; ++small) for (from_ram=0; from_ram<2; ++from_ram) {
        s_map = *gs_layout(0, 2<<16, 2, small, 0, 0);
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
        run(cc, tmp, "mip_capacity", include + pool_host() + layout
            + source("game/include/ac3/far_vu.h") + source("runtime/src/gs/gs_terrain_demand.h") + r"""
#include <stdio.h>
#define AC3_NATIVE_PS2
#define AC3_TEST_SCRIPT
#define rt_log printf
#define AC3_CLOCK_H
static int s_flip_pending;
static uint32_t prof_now(void) { return 7; }
#define TMEMO_N 8
#define GS_PSM_4 20
#define ad(...) ((void)0)
static int g_gs_mipmaps=1, g_mip_table=1;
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
    g_mip_room=room;
    s_map=*gs_layout(0,2<<16,2,room,room==2,room==2);
    s_post_slots=1;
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
    ep_mode=EP_POOL;
    max_block=55000;   /* 96,768 bytes cannot fit in one piece */
    gsb_mip_map_begin();
    for (int i=0;i<9;++i) gsb_mip_map_quad((unsigned)((128+i)*64+20)<<16,(6+i%8)<<16,0xffffffffu);
    gsb_mip_map_end(); assert(s_nmpl==9);
    assert(ep_stats.count==9 && ep_stats.live[EP_MIP]==9*MPL_BYTES && !ep_stats.live[EP_WORK]);
    for (int i=0;i<70;++i) { ++s_img_frame; mpl_pump(); }
    for (int i=0;i<9;++i) assert(s_mpl[i].lv_ok);
    footprint(0,18); footprint(1,21); footprint(1,18);
    footprint(2,18); assert(hw_stats.mip_missing==36);
    ep_stats.stages=EP_POST;
    footprint(2,18); assert(!hw_stats.mip_missing);
    ep_stats.stages=0;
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
    g_mip_lanes=0; assert(!ask(0)); g_mip_lanes=1;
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
    ep_stats.stages=EP_PRIORITY|EP_CLOCK;
    ep_stats.policy=EP_JOBS;
    gsb_mip_map_begin();
    for (int i=0;i<9;++i) gsb_mip_map_quad((unsigned)((128+i)*64+20)<<16,(6+i%8)<<16,0xffffffffu);
    gsb_mip_map_end(); assert(s_nmpl==9);
    s_fog_recent=3;
    demand_request(7); demand_finish(); ++s_img_frame; mpl_pump();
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
    const unsigned mode=ep_mode;
    ep_mode|=EP_FORECAST;
    s_demand.filled=6; s_demand.history[(s_demand.at-6u)&15u]=1u<<6;
    s_demand.requests=(1u<<7)|(1u<<5); /* 7 already published */
    mpl_order(order,active-1);
    assert(order[0]==active-1 && order[1]==4 && order[2]==3 && order[3]==5 && order[4]==6);
    ep_mode=mode; demand_reset();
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
     * request-weighted order with circular priority and check every byte. */
    unsigned cold[3];
    static uint8_t reference[9][MPL_BYTES];
    for (int pass=0;pass<3;++pass) {
        ep_stats.policy=pass ? EP_JOBS : 0;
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
            if (pass==2) mpl_slice(0,&field,0);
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
    printf("mip warmup pending circular, ranked, paced: %u %u %u\n",cold[0],cold[1],cold[2]);
    assert(cold[1]<cold[0] && cold[2]<=cold[1]);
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
         * out again); idle for MIP_IDLE_FRAMES it is; the old rule took it */
        for (int i = 0; i < 4; ++i) s_slots[i] = (TexSlot){ .valid = 1, .tpx = 64 * i, .tpy = 0, .head = i, .depth = 0, .used = 100 + i };
        for (unsigned f = 0; f < 8; ++f) s_frame_clock[f] = 50 + 10 * f;   /* (frame starts: 50 .. 120) */
        s_frame_no = 7; s_clut_frame = 120; s_use_clock = 130;               /* (all four drawn within the last frames) */
        g_mip_stable = 1;
        assert(!mip_lane(pos));
        g_mip_stable = 0;
        assert(mip_lane(pos) && s_slots[pos[0] / 128].tpx == -2);
        g_mip_stable = 1;
        for (int i = 0; i < 4; ++i) s_slots[i] = (TexSlot){ .valid = 1, .tpx = 64 * i, .tpy = 0, .head = i, .depth = 0, .used = 100 + i };
        s_slots[2].used = 40;                                                /* (idle since before the oldest frame kept) */
        assert(mip_lane(pos) && pos[0] / 128 == 2);
        for (int depth=1;depth<=2;++depth) {
            const int span=1<<depth;
            for (int i=0;i<4;++i)
                s_slots[i]=(TexSlot){.valid=1,.head=0,.depth=depth,.used=1,.tpx=i>=span ? -3 : i ? -1 : 64};
            s_tmemos[0].slot=span-1; s_tmemos[0].valid=1;
            for (int d=0;d<span;++d) { pinned_slots=1u<<d; assert(!mip_lane(pos)); }
            pinned_slots=0;
            g_mip_room=0; assert(!mip_lane(pos)); g_mip_room=1;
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
    /* a lane idle 3 frames: the old rule hands it on, the stable one keeps
     * it until MIP_IDLE_FRAMES have passed */
    pinned_slots=14; assert(!mip_lane(pos));
    g_mip_stable=0; pinned_slots=15; assert(!mip_lane(pos));
    pinned_slots=14; assert(mip_lane(pos) && pos[0]<128);
    g_mip_stable=1;
    for(int k=0;k<3;k++) {
        int id=imgc_id(pos[k]), size=32>>(2*k);
        s_imgc[id]=(ImgEnt){.valid=1,.depth=8,.off=pos[k],.order=5-2*k};
        owner_fill(pos[k],size,id+1); mip_link(id);
    }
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
static int s_vis_h, s_hr_off, draws, pages, copies;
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
    assert(page==(shown_fb(s_snap)&511) && fbw==10 && h==480);
    assert(w==64+s_hr[s_snap].w+s_beside);
}
static void post_sprite(int tex,int blend,int color,int u,int v,int u1,int v1,int x,int y,int x1,int y1) {
    const int w=s_hr[s_snap].w;
    assert(!blend && !y && y1==480 && x1<=640);
    if (!draws) assert(!tex && !color && x==(shown_fb(s_snap)>>16) && x1==64);
    if (draws==1) assert(!tex && !color && x==64+w && x1==x+s_beside);
    if (draws==2) assert(tex && x==64 && x1==64+w && !u && !v && u1==16*w && v1==16*480);
    ++draws;
}
""" + region(display, "#ifdef AC3_HOST_BOOT", "void gsb_display_start(") + r"""
int main(void) {
    const int widths[]={256,320,368,640};
    for(int t=0;t<2;t++) for(int i=0;i<4;i++) {
        const int w=widths[i];
        s_beside=w<=368 ? (w/6)&~3 : 0;
        s_hr[t]=(HiresTarget){1,w,512,80*t+!!s_beside};
        s_hr[1-t].valid=0;
        s_vis_h=480; pages=copies=0; s_snap=t;
        target_snapshot(t);
        assert(s_snap==t && (shown_fb(t)&511)==80*(1-t));
#ifdef AC3_HOST_BOOT
        assert(pages==!!s_beside && copies==!s_beside);
#else
        assert(!pages && copies==1);
#endif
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
static int blank, waits, writes, g_packet_queue, kicks, dis;
static volatile int s_flip_pending;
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
""" + region(display,"#ifdef AC3_NATIVE_PS2\nstatic int s_flight_window;", "/* Blank the picture") + r"""
/* time passes; the blank after a while, with its handler (vsync_handler) */
static uint32_t prof_now(void){
    static uint32_t t;
    if (g_packet_queue && !(++t & 7)) { assert(!dis); blank=1; ++s_vsyncs; if (s_flip_pending) flip_now(); }
    return t;
}
int main(void){
    gsb_flight_window(1);display_fb(1);
    flight_flip_commit(0);assert(!writes && !waits && s_flip_pending);
    blank=1;flight_flip_commit(0);gsb_flight_window(0);
    assert(writes==1 && !waits && !s_flip_pending);
    blank=0;gsb_flight_window(1);display_fb(2);gsb_flight_window(0);
    assert(writes==2 && waits==1 && s_dispfb==2);
    blank=0;display_fb(3);assert(writes==3 && waits==2);
    gsb_flight_window(0);blank=0;display_fb(4);assert(writes==4 && waits==3 && !s_flip_pending);
    /* the queue: nothing waits but a second flip, for the first one's blank */
    g_packet_queue=1; blank=0; kicks=0;
    gsb_flight_window(1);display_fb(5);gsb_flight_window(0);
    assert(writes==4 && s_flip_pending && !kicks);
    gsb_flight_window(1);
    assert(writes==5 && s_dispfb==5 && !s_flip_pending && kicks==1 && waits==3 && !dis);
    blank=0;display_fb(6);assert(s_flip_pending);
    blank=1;flight_flip_commit(0);assert(writes==6 && !s_flip_pending && kicks==2 && !dis);
    ep_stats.stages=EP_CLOCK; ep_stats.policy=EP_CADENCE;
    display_fb(7); flight_flip_commit(0); gsb_flight_window(0);
    assert(writes==6 && s_flip_pending && s_dispfb==6 && !dis && kicks==2);
    ++s_vsyncs; flip_now();
    assert(writes==7 && !s_flip_pending && s_dispfb==7 && kicks==3);
    assert(ep_stats.presented_next==1 && ep_stats.queued_same==1 && !ep_stats.queued_pending);
    gsb_flight_window(1); display_fb(7); assert(!s_flip_pending);
    s_vsyncs=UINT32_MAX; display_fb(8); assert(writes==8 && !s_flip_pending);
    display_fb(9); assert(s_flip_pending && !dis); flight_flip_commit(0); assert(writes==8);
    ++s_vsyncs; flip_now(); assert(writes==9 && !s_flip_pending && ep_stats.presented_next==2);
    ep_stats.policy=0; display_fb(10); assert(writes==10 && !s_flip_pending);
    ep_stats.policy=1; blank=0; display_fb(11);assert(s_flip_pending);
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
    ep_mode=EP_POOL;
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
static int g_half, g_land_topology=1, g_map_generation=1, present, held, g_pad_two[2];
static struct { int who, came, given, special, gone, store, flares, shown, burnt, held, reconnect; } s_two;
#define seat_turn(...) ((void)0)
#define mem_r8(x) present
#define mem_r16(x) held
""" + region(seat,"void seat_reset(void)", "/* Ahab, beside Nemo")
    + region(seat,"static bool seat_ready(", "void seat_pad(void)")
    + region(mesh_src,"typedef struct { float limit; u32 beat;", "static int fm_sync(")
    + region(mesh_src,"static int land_axis(", "/* Builds and hands over") + r"""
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

        run(cc, tmp, "picture_dma", include + r"""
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
uint32_t g_samples_spoiled[4];
static int waits, sends, refs, last_n;
static uint32_t d1[16];                       /* VIF1's channel: busy from a send until time passes */
static uint32_t prof_now(void){ if (d1[0] & 0x100) { d1[0] = 0; ++waits; } return 0; }
static void ref_writeback(void){}
static void gsb_vu_close(void){}
static void close_direct(void){}
""" + region(core, "typedef struct { uint64_t lo, hi; }", "static int s_ref_dirty;")
    + region(core, "static int s_after_vu;", "static int s_stream_finished;") + r"""
static int s_stream_finished;
static inline uint64_t world_place(int n, int pass) { return 0; }      /* (gs_samples.c; no world is kept here) */
static void dma_channel_send_chain(int ch, qword *p, int n, int flags, int x);
""" + region(core, "static inline void vif_qword(", "static void gsb_vu_close(void);")
    + region(core, "int g_packet_queue = 1;", "static void close_tag(").replace("0x10009000)", "&d1[0])").replace("0x10009020)", "&d1[1])").replace("0x10009030)", "&d1[2])") + r"""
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
    g_packet_queue=0;                         /* a hand-over waits for the packet before */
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
