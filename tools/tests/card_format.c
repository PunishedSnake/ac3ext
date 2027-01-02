/* The player formats a PS2 card: on New Game's screens (title_new.c) and after a
 * mission (ports/o2_b), the game's own functions over its libcard, card.c and
 * card_store.c, down to two cards in memory in the place of libmc's. Both
 * slots; cancelled, failed, pulled out, swapped for another card at every
 * moment in between; then the save that follows, read again after a restart.
 * What must hold everywhere: a card that had a format keeps every file, and
 * the game goes on only after a format that worked.
 * Built by ps2_runtime_regression.py, which puts an empty libmc.h in the way. */
#include <assert.h>
#include <stdarg.h>
#include "logic/port.h"
#include "logic/game_protos.h"
#include "logic/hw_api.h"
#include "platform/machine.h"

/* ---- libmc, with cards in memory ---- */
#define MC_TYPE_PS2 2
#define MC_TYPE_MC 0
#define MC_TYPE_XMC 1
#define MC_ATTR_FILE 0x10
typedef struct { u8 EntryName[32]; u32 FileSizeByte, AttrFile; } sceMcTblGetDir;
enum { FILES = 24, BYTES = 140 * 1024 };
typedef struct { char name[64]; u32 size; u8 *data; } File;
typedef struct { int there, format, seen, id, fail_format, half_format; int formats; File f[FILES]; } Card;
static Card *s_port[2];                 /* NULL: nothing in the slot */
static int s_result, s_formats;
static struct { Card *c; File *f; u32 at; } s_open;
static int done(int r) { s_result = r; return 0; }
static int mcSync(int m, int *cmd, int *r) { (void)m; (void)cmd; *r = s_result; return 1; }
static int mcInit(int t) { (void)t; return 0; }
static File *find(Card *c, const char *path) { for (int k = 0; c && k < FILES; ++k) if (c->f[k].data && !strcmp(c->f[k].name, path)) return &c->f[k]; return NULL; }
static Card *usable(int p) { return s_port[p] && s_port[p]->format ? s_port[p] : NULL; }
static int mcGetInfo(int p, int s, int *type, int *free_kb, int *format)
{
    (void)s;
    Card *const c = s_port[p];
    *type = c ? MC_TYPE_PS2 : 0; *free_kb = 8000; *format = c && c->format;
    if (!c) return done(-10);
    const int news = !c->seen;
    c->seen = 1;
    return done(c->format ? news ? -1 : 0 : -2);
}
static int mcFormat(int p, int s)
{
    (void)s;
    Card *const c = s_port[p];
    ++s_formats;
    assert(c && !c->format);            /* never one that has a format */
    if (c->fail_format) return done(-1);
    c->format = !c->half_format; c->seen = 0; ++c->formats;
    return done(0);
}
static int mcMkDir(int p, int s, const char *n) { (void)s; (void)n; return done(usable(p) ? 0 : -2); }
static int mcOpen(int p, int s, const char *path, int mode)
{
    (void)s;
    Card *const c = usable(p);
    if (!c) return done(-2);
    File *f = find(c, path);
    if (!f && !(mode & 0x200)) return done(-4);
    if (!f) for (int k = 0; k < FILES && !f; ++k) if (!c->f[k].data) { f = &c->f[k]; snprintf(f->name, sizeof f->name, "%s", path); f->data = calloc(1, BYTES); f->size = 0; }
    assert(f);
    s_open.c = c; s_open.f = f; s_open.at = 0;
    return done(3);
}
static int mcRead(int fd, void *to, int n) { (void)fd; const int got = AC3_MIN(n, (int)(s_open.f->size - s_open.at)); memcpy(to, s_open.f->data + s_open.at, (size_t)got); s_open.at += (u32)got; return done(got); }
static int mcWrite(int fd, const void *from, int n) { (void)fd; assert(s_open.at + (u32)n <= BYTES); memcpy(s_open.f->data + s_open.at, from, (size_t)n); s_open.at += (u32)n; s_open.f->size = AC3_MAX(s_open.f->size, s_open.at); return done(n); }
static int mcClose(int fd) { (void)fd; return done(0); }
static int mcDelete(int p, int s, const char *path) { (void)s; File *const f = find(usable(p), path); if (!f) return done(-4); free(f->data); memset(f, 0, sizeof *f); return done(0); }
static int mcGetDir(int p, int s, const char *path, int mode, int max, sceMcTblGetDir *to)
{
    (void)s; (void)mode;
    Card *const c = usable(p);
    const char *const star = strchr(path, '*');
    const size_t n = star ? (size_t)(star - path) : strlen(path), dir = (size_t)(strrchr(path, '/') - path) + 1;
    int found = 0;
    for (int k = 0; c && k < FILES && found < max; ++k) if (c->f[k].data && !strncmp(c->f[k].name, path, n) && (star || !c->f[k].name[n])) {
        snprintf((char *)to[found].EntryName, 32, "%.31s", c->f[k].name + dir); to[found].FileSizeByte = c->f[k].size; to[found++].AttrFile = MC_ATTR_FILE;
    }
    return done(found ? found : -4);
}

static int s_loud;
void rt_log(const char *fmt, ...) { if (s_loud) { va_list a; va_start(a, fmt); vprintf(fmt, a); va_end(a); } }
FILE *storage_open_mode(const char *name, const char *mode) { (void)name; (void)mode; return NULL; }

#define _EE 1                           /* the console's side of these two, the PC's of every header */
#define frame card_frame
#include "../../game/platform/card.c"
#undef FRAME_SIZE
#undef FRAMES
#undef BLOCK_SIZE
#undef frame
#include "../../game/platform/ps2/card_store.c"

/* ---- the game around it ---- */
u8 g_ram[MEM_RAM_SIZE] __attribute__((aligned(16)));
u32 mem_slow_read(u32 a, u32 n) { (void)a; (void)n; abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { (void)a; (void)v; (void)n; abort(); }
static int s_missing;
void unported(u32 addr, const char *what) { printf("unported %08X %s\n", addr, what); ++s_missing; }
u32 sound_play(u32 id) { return id; }
static u32 s_heap;
u32 mem_alloc(u32 n) { const u32 a = s_heap; s_heap += (n + 3) & ~3u; return a; }

enum { K_STATE = 0x800DD9D0, K_CARDS = 0x800DDA48, K_PILOTS = 0x80112DF0, K_DIALOG = 0x80112DF8, TABLES = 0x80150000, EMPTY = 0x80151000, SCENE = 0x80152000, STATE = 0x80154000 };
static u32 major(void) { return mem_r16(STATE + 0x4C); }
static u32 minor(void) { return mem_r16(STATE + 0x4E); }
static void pad(u32 bits) { mem_w32(SCENE + 0x12C, bits); }

/* New Game's states from the question about the format on, by the disc's addresses */
static void title_step(void)
{
    t1_card_poll();
    u32 fn = 0;
    if (major() == 13) fn = (const u32[]){ 0x800D0460, 0x800D0548, 0x800D061C }[minor()];
    if (major() == 14) fn = (const u32[]){ 0x800D0668, 0x800D06D4, 0x800D076C, 0x800D0848, 0x800D08DC, 0x800D0978, 0x800D0A10 }[minor()];
    if (fn) t1_new_sub(fn);
    pad(0);
    card_store_tick();
}
static void restart_console(void)       /* (the cards stay) */
{
    for (int s = 0; s < 2; ++s) if (s_port[s]) s_port[s]->seen = 0;
    memset(&card, 0, sizeof card); memset(s_slot, 0, sizeof s_slot); s_mc_ready = -1;
}
static void begin(u32 slot)
{
    restart_console();
    memset(g_ram, 0, sizeof g_ram);
    memset(&g_psx, 0, sizeof g_psx);
    g_ac3.sp = 0x801F0000; s_heap = 0x80160000;
    for (u32 k = 0; k < 64; ++k) mem_w32(TABLES + 4 * k, EMPTY);
    mem_w32(0x800DD9DC, TABLES); mem_w32(0x80112DC4, TABLES); mem_w32(0x80112DC0, TABLES);
    mem_w32(G_SCENE, SCENE); mem_w32(K_STATE, STATE);
    mem_w32(0x800DDA44, EMPTY);
    t1_cards_alloc();
    for (u32 s = 0; s < 2; ++s) {
        char name[32];
        snprintf(name, sizeof name, "bu%u0:BISLPSP02020AC3ES", s);
        for (u32 k = 0; k <= strlen(name); ++k) mem_w8(mem_r32(K_CARDS) + 0x2B4 + 26 * s + k, (u8)name[k]);
    }
    t1_events_open(); t1_card_flags_reset();
    mem_w8(STATE + 0x5A, slot);
    for (int k = 0; k < 200; ++k) title_step();
    mem_w16(STATE + 0x4C, 13);
}
static void steps(int n) { while (n--) title_step(); }
static void until(u32 ma, u32 mi) { for (int k = 0; k < 400 && (major() != ma || minor() != mi); ++k) title_step(); if (major() != ma || minor() != mi) { printf("at %u/%u, not %u/%u\n", major(), minor(), ma, mi); abort(); } }

static Card s_cards[8]; static int s_dealt;
static Card *new_card(int format)
{
    Card *const c = &s_cards[s_dealt++ & 7];
    for (int k = 0; k < FILES; ++k) free(c->f[k].data);
    *c = (Card){ .there = 1, .format = format };
    return c;
}
static Card *with_saves(void)           /* somebody's */
{
    Card *const c = new_card(1);
    for (int k = 0; k < 2; ++k) { File *f = &c->f[k]; snprintf(f->name, sizeof f->name, SAVE_DIR "/%s", k ? "BISLPS-OTHER" : "BISLPSP02020AC3ES"); f->data = malloc(BYTES); f->size = 8192; memset(f->data, 0x5A + k, 8192); }
    return c;
}
static void kept(const Card *c) { for (int k = 0; k < 2; ++k) { assert(c->f[k].data && c->f[k].size == 8192); for (u32 i = 0; i < 8192; ++i) assert(c->f[k].data[i] == 0x5A + k); } assert(!c->formats); }

static void title(u32 slot)
{
    const u32 other = 1 - slot;
    Card *guard;
#define START(a) (s_formats = 0, s_port[slot] = (a), s_port[other] = guard = with_saves(), begin(slot))
#define END(n) (steps(100), assert(s_formats == (n)), kept(guard))
    /* it works: the file is made, and there after a restart; no retry or second format */
    START(new_card(0)); until(13, 1); steps(50); assert(major() == 13 && minor() == 1 && !s_formats);
    pad(0x40); until(14, 4); assert(s_port[slot]->format); END(1);
    assert(find(s_port[slot], SAVE_DIR "/BISLPSP02020AC3ES"));
    restart_console(); card_ensure((int)slot);
    assert(card_formatted((int)slot) && dir_find((int)slot, "BISLPSP02020AC3ES"));
    assert(s_port[slot]->formats == 1);
    /* a card that had been in the slot before does not hide files that must be written */
    START(new_card(0)); until(13, 1); pad(0x40); until(14, 4); END(1);      /* (the same pilot's: the same file) */
    { Card *const was = s_port[slot], *const now = new_card(0);
      s_port[slot] = NULL; s_slot[slot].changed = 1; steps(60); s_port[slot] = now; steps(200);
      mem_w32(STATE + 0x4C, 13); until(13, 1); pad(0x40); until(14, 4); END(2);
      assert(now->formats == 1 && was->formats == 1 && find(now, SAVE_DIR "/BISLPSP02020AC3ES")); }
    /* no */
    START(new_card(0)); until(13, 1); pad(0x20); until(7, 0); END(0); assert(!s_port[slot]->format);
    /* the card says no, at once or only when asked again: a message, no file, and no second try */
    for (int half = 0; half < 2; ++half) {
        START(new_card(0)); s_port[slot]->fail_format = !half; s_port[slot]->half_format = half;
        until(13, 1); pad(0x40); until(14, 6); END(1); assert(major() == 14 && minor() == 6);
        assert(!card_formatted((int)slot) && !s_slot[slot].usable && t1_card_status(slot) == 3);
        s_port[slot]->fail_format = s_port[slot]->half_format = 0;      /* ... which is another question to the player */
        mem_w32(STATE + 0x4C, 13); until(13, 1); pad(0x40); until(14, 4); END(2); assert(s_port[slot]->format);
    }
    /* pulled out, or another one put in: before he answers, and at each step after his answer */
    for (int what = 0; what < 3; ++what) for (int when = -1; when < 12; ++when) {
        START(new_card(0)); until(13, 1);
        if (when >= 0) { pad(0x40); steps(when); }
        if (s_formats) { END(1); break; }
        Card *const was = s_port[slot], *const now = what == 0 ? NULL : what == 1 ? with_saves() : new_card(1);
        s_port[slot] = now;
        if (when < 0) { steps(60); pad(0x40); }
        steps(150);
        assert(!s_formats && !was->format);
        assert(major() == 9 || (major() == 14 && minor() == 6));
        if (what == 1) { kept(now); assert(card_formatted((int)slot) && dir_find((int)slot, "BISLPS-OTHER")); }
        END(0);
    }
    /* a slot there is none of */
    START(new_card(0)); assert(t1_card_format(2) == -1 && t1_card_format(0x100) == -1); END(0);
}

/* after a mission: what stands there is pilots.c, and its screen only asks about a card without a format */
static void mission(u32 slot)
{
    const u32 other = 1 - slot;
    for (int what = 0; what < 5; ++what) {
        Card *const guard = with_saves(), *const blank = new_card(0);
        s_formats = 0; s_port[slot] = blank; s_port[other] = guard;
        begin(slot);
        mem_w32(K_PILOTS, mem_r32(K_CARDS));
        o2_cards_poll_begin();
        for (int k = 0; k < 200; ++k) o2_card_poll();
        if (what == 1) blank->fail_format = 1;
        if (what == 2) s_port[slot] = with_saves();
        if (what == 3) s_port[slot] = NULL;
        if (what == 4) { s_port[slot] = with_saves(); for (int k = 0; k < 200; ++k) o2_card_poll(); }      /* ... and it has been read already */
        u32 r = 0;
        for (int k = 0; k < 200 && !r; ++k) { o2_card_poll(); r = o2_card_format(slot); }
        assert(r == (what ? 0xFFFFFFFFu : 1u) && blank->format == !what && s_formats == (what < 2));
        for (int k = 0; what && k < 60; ++k) card_store_tick();
        if (what == 2 || what == 4) kept(s_port[slot]);
        kept(guard);
        if (what) continue;
        for (int k = 0; k < 200; ++k) o2_card_poll();
        assert(o2_card_file_create(slot) == 0 || 1);
        for (int k = 0; k < 60; ++k) { o2_card_poll(); if (o2_cards_poll_end()) break; }
        assert(o2_card_file_create(slot) == 1);
        for (int k = 0; k < 60; ++k) card_store_tick();
        assert(find(blank, SAVE_DIR "/BISLPSP02020AC3ES") && s_formats == 1);
    }
}

int main(int n, char **v)
{
    (void)v; s_loud = n > 1; g_mem_ram = g_ram;
    for (u32 slot = 0; slot < 2; ++slot) { title(slot); mission(slot); }
    assert(!s_missing);
    puts("cards: formatted only when asked, both slots, in New Game and after a mission");
    return 0;
}
