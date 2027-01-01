/*
 * host_gs/flight.c - a whole flight on the host: the game's tick, camera and
 * draw passes, the GPU front end and the GS backend, on from a RAM and a VRAM
 * dump, with random buttons. flight_cost.py builds it and runs it with
 * caches the size of the EE's.
 *
 *   flight RAM.BIN VRAM.BIN WARM COUNT     (CFG: the settings' file)
 *
 * PACKETS in the environment: a line for each picture with a hash of all the
 * GS and VU1 get (flight_packets.py); PACKETS=n writes picture n's words to
 * PACKETS_TO. PASSES: EDGE SMOOTHING's passes compared (passes.h).
 */
#define _GNU_SOURCE
#include "logic/port.h"
#include "logic/settings.h"
#include "core/state.h"
#include "platform/machine.h"
#include "platform/ps2/hardware_stats.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <valgrind/callgrind.h>

struct hardware_stats hw_stats;
/* The guest's RAM and scratchpad where the EE's TLB has them (core/mem.h). */
__asm__(".globl g_ram\n.set g_ram, 0x6C800000");
extern u8 g_ram[];
static int map_guest(void)
{
    const int fd = memfd_create("scratchpad", 0);
    if (fd < 0 || ftruncate(fd, 0x4000)) return 0;
    return mmap(g_ram, 0x201000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) != MAP_FAILED &&
           mmap((void *)0x70000000, 0x4000, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) != MAP_FAILED &&
           mmap((void *)0x0C000000, 0x4000, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) != MAP_FAILED;
}
extern uint16_t g_dump[512][1024];
extern int g_quiet;
int host_gs_start(void);
void host_vram(const uint16_t *vram), host_maps(void), gpu_vblank(void), gpu_display_on(int on), gpu_display_mode(uint32_t mode), settings_load(void);
bool phase_run(u32 phase);
u32 frame_begin(void), main_loop_step(u32 result);

FILE *storage_open_mode(const char *name, const char *mode)
{
    return strcmp(name, "AC3EXT.CFG") ? NULL : fopen(getenv("CFG"), "r");
}

static struct psx_pad s_pad;
static void poll_pad(u32 field, struct psx_pad pads[2]) { (void)field; pads[0] = s_pad; }
static void press(int picture)
{
    static const u8 stick[4] = { 0x00, 0x80, 0x80, 0xFF };
    u32 r = (3 * 7919u + (u32)picture / 12) * 2654435761u;
    r ^= r >> 15; r *= 2246822519u; r ^= r >> 13;
    s_pad = (struct psx_pad){ .connected = 1, .type = 0x73, .lx = stick[r & 3], .ly = stick[(r >> 2) & 3], .rx = 0x80, .ry = 0x80 };
    if (r & 0x10) s_pad.buttons |= PAD_CROSS;
    if (r & 0x20) s_pad.buttons |= PAD_CIRCLE;
    if (picture % 2 && (r & 0x1000000)) s_pad.buttons &= (u16)~(PAD_CIRCLE | PAD_CROSS);
}

#ifdef MEM_STRAYS
/* who reads or writes an address that is neither RAM nor scratchpad (flight_cost.py --strays) */
static struct { void *from; u32 addr, size, count; } s_strays[512];
void mem_stray(u32 addr, u32 size, void *from)
{
    for (int i = 0; i < 512; ++i) {
        if (s_strays[i].from == from) { ++s_strays[i].count; return; }
        if (!s_strays[i].from) { s_strays[i].from = from; s_strays[i].addr = addr; s_strays[i].size = size; s_strays[i].count = 1; return; }
    }
}
static void stray_report(void)
{
    for (int i = 0; i < 512 && s_strays[i].from; ++i)
        printf("stray %p %s%u at %08X, %u times\n", s_strays[i].from, s_strays[i].size & 0x80 ? "write " : "read ", s_strays[i].size & 0x7F, s_strays[i].addr, s_strays[i].count);
}
#endif

static void load(const char *name, void *to, size_t size)
{
    FILE *f = fopen(name, "rb");
    if (!f || fread(to, 1, size, f) != size) { printf("%s: not a dump of %zu bytes\n", name, size); exit(2); }
    fclose(f);
}

/* ---- what each picture sends down VIF1, what is read in place included ---- */
extern void (*g_on_chain)(const uint64_t *, int);
static uint64_t s_hash;
static uint32_t s_words;
static FILE *s_words_to;
static void sent(const void *data, uint32_t words)
{
    const u32 *w = data;
    for (u32 i = 0; i < words; ++i) s_hash = (s_hash ^ w[i]) * 1099511628211ull;
    s_words += words;
    if (s_words_to) fwrite(data, 4, words, s_words_to);
}
static void on_chain(const uint64_t *c, int n)
{
    for (int i = 0; i < n; ++i) {
        const uint64_t tag = c[2 * i];
        const u32 id = (u32)(tag >> 28) & 7, qwc = tag & 0xFFFF;
        sent(&c[2 * i + 1], 2);
        if (id == 1) { sent(&c[2 * i + 2], 4 * qwc); i += (int)qwc; }
        else if (id == 3) sent((const void *)(uintptr_t)(u32)(tag >> 32), 4 * qwc);
        else if (id == 7) return;
        else { printf("a DMA tag of kind %u\n", id); exit(2); }
    }
}

#include "passes.h"

/* (code_layout.py: written as the count begins, and as it ends) */
volatile int g_flight_mark;

int main(int argc, char **argv)
{
    if (argc != 5) return 2;
    if (!map_guest()) return 3;
    load(argv[1], g_ram, 0x200000);
    load(argv[2], g_dump, 0x100000);
    g_quiet = !getenv("LOG");
    const int warm = atoi(argv[3]), count = atoi(argv[4]);
    host_maps();
    g_mem_ram = g_ram;
    g_mem_scratch = (u8 *)0x70000000;                   /* (platform/ps2/main.c) */
    settings_load();
    host_gs_start();
    psx_machine_init();
    g_psx.poll_input = poll_pad;
    g_psx.on_field = gpu_vblank;                        /* (FRAME RATE 60 shows a picture in the middle of a tick) */
    gpu_display_on(1); gpu_display_mode(1);             /* the display on, 320 across */
    host_vram(&g_dump[0][0]);
    g_ac3.sp = 0x801FFFF0u - 0x18;                      /* (boot.c) */
    /* the projection, outside the game's RAM (logic/geom.h) (mission_init) */
    init_geom(0);
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    set_geom_screen(mem_r16s(view + 36));
    depth_cue(mem_r16s(view + 40), mem_r16s(view + 42), mem_r16s(view + 36));
    const char *const packets = getenv("PACKETS");
    if (packets) g_on_chain = on_chain;
    const int passes = getenv("PASSES") != NULL;
    if (passes) { extern int g_samples_test; g_samples_test = 1; s_cell = calloc(CELLS, sizeof *s_cell); g_on_chain = passes_chain; }
    press(0);
    u32 phase = frame_begin();
    for (int p = 0; p < warm + count; ++p) {
        press(p);
        if (p == warm) { memset(&hw_stats, 0, sizeof hw_stats); CALLGRIND_ZERO_STATS; g_flight_mark = 1; }
        s_hash = 14695981039346656037ull; s_words = 0;
        if (passes) passes_picture();
        if (packets && p - warm == atoi(packets) && getenv("PACKETS_TO")) s_words_to = fopen(getenv("PACKETS_TO"), "wb");
        if (!phase_run(phase)) { printf("phase %08X is not in the build\n", phase); return 1; }
        phase = main_loop_step(g_ac3.phase_result);
        if (packets && p >= warm) printf("picture %d %016llx %u\n", p - warm, (unsigned long long)s_hash, s_words);
        if (s_words_to) { fclose(s_words_to); s_words_to = NULL; }
    }
    g_flight_mark = 2;
    { extern u32 g_hide_views __attribute__((weak)), g_hide_walls __attribute__((weak)), g_hide_asked __attribute__((weak)), g_hide_tiles __attribute__((weak)); if (getenv("HIDE") && &g_hide_views) printf("hide: views %u walls %u asked %u hidden %u\n", g_hide_views, g_hide_walls, g_hide_asked, g_hide_tiles); }
    if (passes) { passes_report(warm + count); return s_pass_errors != 0; }
    CALLGRIND_TOGGLE_COLLECT;
    { extern u32 g_smooth_pictures;
      printf("a tick (%s): ", g_smooth_pictures ? "two pictures" : "one picture"); }
    printf("%u terrain tiles, %u quads, %u VU1 calls; %u native polygons, %u of them on the EE; %u qwords read in place\n",
           hw_stats.far_tiles / count, hw_stats.far_quads / count, hw_stats.table_calls / count, hw_stats.native_drawn / count, hw_stats.model_ee / count, hw_stats.ref_qwords / count);
#ifdef MEM_STRAYS
    stray_report();
#endif
    return 0;
}
