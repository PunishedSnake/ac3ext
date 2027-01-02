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

/* ---- the same chains written down with their tags, for chain_cost.c (CHAIN_TO) ---- */
static FILE *s_chain_to;
static int s_noting;
extern int host_chain_kind(const void *at);
extern void (*g_on_moment)(int);
static void moment(int what)
{
    if (!s_noting || what == 'C' || what == 'D') return;    /* (the ground's arenas: what the EE waits for there, it waited for before) */
    CALLGRIND_DUMP_STATS;
    const u32 head[4] = { (u32)what, 0, 0, 0 };
    if (s_chain_to) fwrite(head, 4, 4, s_chain_to);
}
static void chain_written(const uint64_t *c, int n)
{
    if (!s_noting) return;
    CALLGRIND_DUMP_STATS;                                   /* (what the EE has done by now) */
    if (!s_chain_to) return;                                /* (CHAIN_MARKS: nothing but these notes, which cost it nothing) */
    static u32 size[1 << 18];
    u32 tags = 0, bytes = 0;
    u32 head[4] = { 'C', (u32)host_chain_kind(c), 0, 0 };
    for (int pass = 0; pass < 2; ++pass) {
        if (pass) { head[2] = tags; head[3] = bytes; fwrite(head, 4, 4, s_chain_to); fwrite(size, 4, tags, s_chain_to); }
        for (int i = 0; i < n; ++i) {
            const uint64_t tag = c[2 * i];
            const u32 id = (u32)(tag >> 28) & 7, qwc = tag & 0xFFFF;
            if (id == 7 && !qwc) break;
            if (id != 1 && id != 3 && id != 7) { printf("a DMA tag of kind %u\n", id); exit(2); }
            if (!pass) { if (tags == sizeof size / sizeof size[0]) exit(2); size[tags++] = 8 + 16 * qwc; bytes += 8 + 16 * qwc; }
            else {
                fwrite(&c[2 * i + 1], 4, 2, s_chain_to);
                fwrite(id != 3 ? (const void *)&c[2 * i + 2] : (const void *)(uintptr_t)(u32)(tag >> 32), 16, qwc, s_chain_to);
            }
            if (id == 7) break;
            if (id == 1) i += (int)qwc;
        }
    }
}

#ifdef HOST_DCACHE
/* ---- memory as the DMA controller sees it (flight_dcache.py) ----
 * The EE writes into its data cache; main memory has the words when a line is
 * written back. Here a second image of all writable memory holds what has been
 * written back (SyncDCache, FlushCache), and every block that a chain reads in
 * place is compared with it. */
#define SEEN ((u8 *)0x200000000000ull)
static struct { uintptr_t at; u32 count, qwords; } s_stale[256];
static uint64_t s_ref_blocks, s_ref_seen;
void host_written_back(const void *from, const void *to);
void host_written_back(const void *from, const void *to)
{
    static int ready;
    if (!ready) { ready = 1; if (mmap(SEEN, 1ull << 32, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED, -1, 0) == MAP_FAILED) exit(2); }
    if (from) {
        const uintptr_t a = (uintptr_t)from & ~(uintptr_t)63, b = ((uintptr_t)to + 63) & ~(uintptr_t)63;
        memcpy(SEEN + (u32)a, (const void *)a, b - a);
        return;
    }
    FILE *maps = fopen("/proc/self/maps", "r");
    char row[512];
    while (fgets(row, sizeof row, maps)) {
        unsigned long a, b; char how[5];
        if (sscanf(row, "%lx-%lx %4s", &a, &b, how) == 3 && b <= 0x100000000ul && how[0] == 'r' && how[1] == 'w') memcpy(SEEN + a, (const void *)a, b - a);
    }
    fclose(maps);
}
/* A chain's blocks are read until lists begin again in an arena it reads: there the
 * EE waits for it (gsb_acquire_picture). Until then nobody may write there. */
extern int host_chain_arenas(void);
typedef struct { uintptr_t at; u32 qwc; int arenas; u8 *copy; } Lent;
static Lent *s_lent;
static u32 s_nlent, s_lent_room, s_moments;
static uint64_t s_lent_bad;
static void dcache_moment(int what)
{
    if (what < 'A' || what > 'D') return;
    const int arena = 1 << (what - 'A');
    u32 keep = 0;
    ++s_moments;
    for (u32 i = 0; i < s_nlent; ++i) {
        const Lent l = s_lent[i];
        const int same = !memcmp((const void *)l.at, l.copy, 16 * (size_t)l.qwc);
        if (!same && s_lent_bad++ < 8) printf("lent %08lx: one of %u qwords, in picture %u, arenas %d\n", (unsigned long)l.at, l.qwc, s_moments, l.arenas);
        if (!same || l.arenas & arena) free(l.copy);
        else s_lent[keep++] = l;
    }
    s_nlent = keep;
}
static void lend(uintptr_t at, u32 qwc)
{
    const int arenas = host_chain_arenas();
    if (!arenas) return;                                /* (another pass over the same blocks: gs_samples.c) */
    if (s_nlent == s_lent_room) s_lent = realloc(s_lent, (s_lent_room = 2 * s_lent_room + 4096) * sizeof *s_lent);
    u8 *const copy = malloc(16 * (size_t)qwc);
    memcpy(copy, (const void *)at, 16 * (size_t)qwc);
    s_lent[s_nlent++] = (Lent){ at, qwc, arenas, copy };
}
static void dcache_chain(const uint64_t *c, int n)
{
    for (int i = 0; i < n; ++i) {
        const u32 id = (u32)(c[2 * i] >> 28) & 7, qwc = c[2 * i] & 0xFFFF;
        if (id == 1) { i += (int)qwc; continue; }
        if (id != 3) return;
        const uintptr_t at = (u32)(c[2 * i] >> 32);
        ++s_ref_blocks; s_ref_seen += qwc;
        lend(at, qwc);
        if (!memcmp(SEEN + at, (const void *)at, 16 * (size_t)qwc)) continue;
        u32 first = 0, bad = 0;
        for (u32 q = qwc; q--;) if (memcmp(SEEN + at + 16 * q, (const void *)(at + 16 * q), 16)) { first = q; ++bad; }
        for (int k = 0; k < 256; ++k) if (!s_stale[k].at || s_stale[k].at >> 12 == (at + 16 * first) >> 12) {
            if (!s_stale[k].at) s_stale[k].at = at + 16 * first;
            ++s_stale[k].count; s_stale[k].qwords += bad; break;
        }
    }
}
static void dcache_report(void)
{
    printf("read in place: %llu blocks, %llu qwords\n", (unsigned long long)s_ref_blocks, (unsigned long long)s_ref_seen);
    for (int k = 0; k < 256 && s_stale[k].at; ++k) printf("stale %08lx: %u blocks, %u qwords\n", (unsigned long)s_stale[k].at, s_stale[k].count, s_stale[k].qwords);
}
#endif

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
    /* What a mission's load makes of its map (mission_init), and the dump does not hold:
     * without the levels' plan every far page asks for levels of its own, and most get none. */
    { extern void terrain_prepare_levels(void), terrain_prepare_grid(void); terrain_prepare_grid(); terrain_prepare_levels(); }
    { /* each picture's ground its own, no set of materials kept: what both are checked against */
        extern int g_ground_pair_off __attribute__((weak)), g_vuf_heads_off __attribute__((weak));
        if (getenv("GROUND_ALONE") && &g_ground_pair_off) g_ground_pair_off = 1;
        if (getenv("NO_HEADS") && &g_vuf_heads_off) g_vuf_heads_off = 1;
    }
    const char *const packets = getenv("PACKETS");
    if (packets) g_on_chain = on_chain;
    const int passes = getenv("PASSES") != NULL;
    if (passes) { extern int g_samples_test; g_samples_test = 1; s_cell = calloc(CELLS, sizeof *s_cell); g_on_chain = passes_chain; }
    FILE *const chain_to = getenv("CHAIN_TO") ? fopen(getenv("CHAIN_TO"), "wb") : NULL;
    const int chains = chain_to || getenv("CHAIN_MARKS");
    if (chains) { g_on_chain = chain_written; g_on_moment = moment; }
#ifdef HOST_DCACHE
    host_written_back(NULL, NULL);                      /* (a mission's load has gone through many a flush) */
    g_on_chain = dcache_chain;
    { extern void (*g_on_moment)(int); g_on_moment = dcache_moment; }
#endif
    press(0);
    u32 phase = frame_begin();
    for (int p = 0; p < warm + count; ++p) {
        press(p);
        if (p == warm) { memset(&hw_stats, 0, sizeof hw_stats); CALLGRIND_ZERO_STATS; g_flight_mark = 1; }
        if (chains && p >= warm) {
            const u32 head[4] = { 'T', 0, 0, 0 };
            s_chain_to = chain_to;
            if (chain_to) fwrite(head, 4, 4, chain_to);
            CALLGRIND_DUMP_STATS;
            s_noting = 1;
        }
        s_hash = 14695981039346656037ull; s_words = 0;
        if (passes) passes_picture();
        if (packets && p - warm == atoi(packets) && getenv("PACKETS_TO")) s_words_to = fopen(getenv("PACKETS_TO"), "wb");
        if (!phase_run(phase)) { printf("phase %08X is not in the build\n", phase); return 1; }
        phase = main_loop_step(g_ac3.phase_result);
        if (packets && p >= warm) printf("picture %d %016llx %u\n", p - warm, (unsigned long long)s_hash, s_words);
        if (s_words_to) { fclose(s_words_to); s_words_to = NULL; }
    }
    g_flight_mark = 2;
    if (chains) CALLGRIND_DUMP_STATS;
    if (chain_to) fclose(chain_to);
    { extern u32 g_hide_views __attribute__((weak)), g_hide_walls __attribute__((weak)), g_hide_asked __attribute__((weak)), g_hide_tiles __attribute__((weak)); if (getenv("HIDE") && &g_hide_views) printf("hide: views %u walls %u asked %u hidden %u\n", g_hide_views, g_hide_walls, g_hide_asked, g_hide_tiles); }
    if (passes) { passes_report(warm + count); return (s_pass_errors | s_piece_errors) != 0; }
    CALLGRIND_TOGGLE_COLLECT;
    { extern u32 g_smooth_pictures;
      printf("a tick (%s): ", g_smooth_pictures ? "two pictures" : "one picture"); }
    printf("%u terrain tiles, %u quads, %u VU1 calls; %u native polygons, %u of them on the EE; %u qwords read in place\n",
           hw_stats.far_tiles / count, hw_stats.far_quads / count, hw_stats.table_calls / count, hw_stats.native_drawn / count, hw_stats.model_ee / count, hw_stats.ref_qwords / count);
#ifdef MEM_STRAYS
    stray_report();
#endif
#ifdef HOST_DCACHE
    dcache_report();
#endif
    return 0;
}
