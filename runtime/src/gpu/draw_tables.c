/*
 * draw_tables.c - part of the GPU front end (runtime/src/gpu.c): what a
 * picture consists of and in which order, native.
 *
 * The PS1 game ordered a picture with ordering tables in guest RAM: cleared
 * every frame, packets linked into their entries by address, and all of it
 * walked by the GPU's DMA. Here a table is a list in EE memory. Its guest
 * address only stays the name of its entries, because the game computes them
 * (table + 4 * depth): nothing is written there and nothing is walked.
 *
 * A picture's tables: the screen's own (3 entries, flow/display.c), the
 * flight's world (4,096), an aircraft's (39), the menus' (1 to 256). An entry
 * holds items, the newest first, as AddPrim left packets:
 *   - a run of draw records (ac3/gs_rec.h), what producers write;
 *   - another table, from one of its entries down.
 * A table is drawn from its last entry to its first (draw_list.c).
 *
 * The world's polygons that wait beside the list (display_native_poly) and
 * arrive while an entry has an item are drawn just before the newest of
 * them; those that found the entry empty at the entry's start.
 *
 * A picture is built, drawn (frame_present; a film draws its own table in
 * between) and only then the next begun: one list is enough.
 *
 * Compiled as part of gpu.c, and by tools/tests/flight_compare/driver.c.
 */

/* ---- draw records (ac3/gs_rec.h): primitives without PS1 words ----
 * One picture's, in EE memory: written while it is built, drawn when its
 * list is, begun again with the next. Full, a producer writes into a spare
 * record that is not drawn: loud. */
#define GR_N 4096
#define GRW_N 24576                     /* (Dision's embers in Electrosphere: up to 9,000 dots of two words) */
static GsRec s_gr[GR_N + 1];
static uint32_t s_gr_pos;
static uint32_t s_grw[GRW_N], s_grw_pos;   /* the pixels of image uploads, dots */
uint32_t g_gr_peak, g_gr_lost;
GsRec *gr_add(void)
{
    if (s_gr_pos == GR_N) {
        static int told;
        if (!g_gr_lost++ && told++ < 8) rt_log("draw records: full at %d\n", GR_N);
        return &s_gr[GR_N];
    }
    return &s_gr[s_gr_pos++];
}
uint32_t gr_pos(void) { return s_gr_pos; }
GsRec *gr_at(uint32_t n) { return &s_gr[n < GR_N ? n : GR_N]; }
/* back to position n: what came after is gone */
void gr_drop(uint32_t n) { s_gr_pos = n; if (!n) s_grw_pos = 0; }
/* room for n words; at: their place (GsTransfer.at, GsDots.at) */
uint32_t *gr_words(uint32_t n, uint32_t *at)
{
    static uint32_t none[GRW_N / 8];
    if (n > GRW_N - s_grw_pos) { ++g_gr_lost; *at = ~0u; return n <= GRW_N / 8 ? none : NULL; }
    *at = s_grw_pos;
    s_grw_pos += n;
    return &s_grw[*at];
}
const uint32_t *gr_words_at(uint32_t at, uint32_t n) { return at <= GRW_N && n <= GRW_N - at ? &s_grw[at] : NULL; }

/* ---- the tables ---- */
#define DL_WORLD 4096
#define DL_ITEMS 4096
#define DL_TABLES 192
#define DL_INLINE 32                    /* common case, no allocation */
typedef struct { uint32_t node; uint16_t start, count; } TickLink;
#define DL_ENTRIES 8192                 /* of all tables but the world's */
enum { DI_RECORDS, DI_TABLE };
typedef struct {
    uint16_t next;                      /* the item linked before it (index + 1, 0 the last) */
    uint16_t polys;                     /* polygons drawn just before it (NativePool index + 1) */
    uint16_t kind;
    uint16_t count;                     /* records in the run; the table's number (DL_TABLES: the world) */
    uint32_t a;                         /* the run's first record; the entry a table is drawn from */
} DrawItem;
typedef struct { uint32_t addr; uint16_t n, at; } DrawTable;   /* its guest address, its entries: s_dl.head[at ...] */
static struct {
    uint32_t ot;                        /* the world table's guest address (24 bits; 0: none) */
    int open;                           /* links to the world are taken */
    int built;                          /* and it is not drawn yet */
    uint32_t n, tables, heads;
    uint32_t live;                      /* items linked and not drawn */
    uint32_t used[DL_WORLD / 32];       /* the world's entries with anything to do */
    uint16_t world[DL_WORLD];
    DrawItem item[DL_ITEMS];
    DrawTable table[DL_TABLES];
    uint16_t head[DL_ENTRIES], polys[DL_ENTRIES];
    /* Retired table generations remain drawable by index, never by address. */
    uint8_t retired[DL_TABLES];
    struct EarlyLinks {
        uint32_t n, recs, words, capacity;
        TickLink small[DL_INLINE], *extra;
        int pending;
    } last;
} s_dl;
/* items this window by kind; what had no room (drawn nowhere: loud) */
uint32_t g_dl_heads_peak, g_dl_resize, g_tick_peak, g_tick_held, g_tick_lost;
uint32_t g_dl_items[2], g_dl_lost, g_dl_raw, g_dl_pictures, g_dl_peak;

#ifdef AC3_TEST_SCRIPT
int g_ot_watch;                         /* (mem_w32 calls ot_watch_write, below) */
#endif
static inline void dl_use(uint32_t e) { s_dl.used[e >> 5] |= 1u << (e & 31); }

/* the number of the table with an entry at addr (24 bits), and that entry */
static inline int dl_find(uint32_t addr, uint32_t *entry)
{
    uint32_t off = addr - s_dl.ot;
    if (off < 4 * DL_WORLD && s_dl.ot) { *entry = off >> 2; return DL_TABLES; }
    for (uint32_t t = s_dl.tables; t-- > 0; ) {
        off = addr - s_dl.table[t].addr;
        if (off < 4u * s_dl.table[t].n && !s_dl.retired[t]) { *entry = off >> 2; return (int)t; }
    }
    return -1;
}

static void dl_empty_world(void)
{
    for (int w = 0; w < DL_WORLD / 32; ++w) {
        if (!s_dl.used[w]) continue;    /* (what the last picture left: all, if it was never drawn) */
        s_dl.used[w] = 0;
        memset(&s_dl.world[32 * w], 0, 32 * sizeof s_dl.world[0]);
    }
}

/* A new picture (flow/display.c): the last one's tables, items and records
 * are gone. */
void display_picture_begin(void)
{
    dl_empty_world();
    s_dl.ot = 0;
    s_dl.open = s_dl.built = 0;
    s_dl.n = s_dl.tables = s_dl.heads = s_dl.live = 0;
    if (!s_dl.last.pending) s_dl.last.recs = 0;
    s_dl.last.pending = 0;
    gr_drop(0);
}

/* what an item list held is not drawn after all */
static void dl_forget(uint16_t *head)
{
    for (uint32_t i = *head; i; i = s_dl.item[i - 1].next) --s_dl.live;
    *head = 0;
}

/* The table of n entries at addr, empty (the game's ClearOTagR). */
void draw_table_open(uint32_t addr, uint32_t n)
{
    addr &= 0xFFFFFF;
    uint32_t t = 0;
    while (t < s_dl.tables && (s_dl.retired[t] || s_dl.table[t].addr != addr)) ++t;
    DrawTable *old = t < s_dl.tables ? &s_dl.table[t] : NULL;
    if (old && old->n == n) {
        for (uint32_t e = 0; e < n; ++e) { dl_forget(&s_dl.head[old->at + e]); s_dl.polys[old->at + e] = 0; }
        return;
    }
    /* A pending link stores the table index and its old top entry. Preserve
     * that generation on resize, including its polygons. With no references
     * reclaim the range instead. Check capacity before changing either. */
    int pinned = 0;
    if (old) for (uint32_t i = 0; i < s_dl.n; ++i) {
        const DrawItem *it = &s_dl.item[i];
        if (it->kind == DI_TABLE && it->count == t) { pinned = 1; break; }
    }
    const uint32_t reclaim = old && !pinned ? old->n : 0;
    if (!n || ((!old || pinned) && s_dl.tables == DL_TABLES) ||
        n > DL_ENTRIES - (s_dl.heads - reclaim)) {
        static int told;
        if (!g_dl_lost++ && told++ < 8) rt_log("draw list: no room for a table of %u, %u tables with %u entries\n", (unsigned)n, (unsigned)s_dl.tables, (unsigned)s_dl.heads);
        return;
    }
    if (old) ++g_dl_resize;
    if (reclaim) {
        const uint32_t end = old->at + reclaim, tail = s_dl.heads - end;
        for (uint32_t i = old->at; i < end; ++i) dl_forget(&s_dl.head[i]);
        memmove(s_dl.head + old->at, s_dl.head + end, tail * sizeof s_dl.head[0]);
        memmove(s_dl.polys + old->at, s_dl.polys + end, tail * sizeof s_dl.polys[0]);
        for (uint32_t i = 0; i < s_dl.tables; ++i)
            if (s_dl.table[i].at >= end) s_dl.table[i].at -= reclaim;
        s_dl.heads -= reclaim;
    } else {
        if (pinned) s_dl.retired[t] = 1;
        t = s_dl.tables++;
        s_dl.retired[t] = 0;
    }
    s_dl.table[t] = (DrawTable){ addr, (uint16_t)n, (uint16_t)s_dl.heads };
    memset(&s_dl.head[s_dl.heads], 0, n * sizeof s_dl.head[0]);
    memset(&s_dl.polys[s_dl.heads], 0, n * sizeof s_dl.polys[0]);
    s_dl.heads += n;
    if (s_dl.heads > g_dl_heads_peak) g_dl_heads_peak = s_dl.heads;
#ifdef AC3_TEST_SCRIPT
    g_ot_watch = 1;
#endif
}

/* The flight's world: its table of 4,096 entries at addr, empty. */
void draw_world_open(uint32_t addr)
{
    dl_empty_world();
    s_dl.ot = addr & 0xFFFFFF;
    s_dl.open = s_dl.built = 1;
#ifdef AC3_TEST_SCRIPT
    g_ot_watch = 1;
#endif
    ++g_dl_pictures;
}
/* the picture is complete (frame_present, before it is drawn) */
void display_list_close(void) { s_dl.open = 0; }

/* where node's newest item is kept; NULL: no table's */
static inline uint16_t *dl_node(uint32_t node)
{
    uint32_t e;
    const int t = dl_find(node & 0xFFFFFF, &e);
    if (t < 0) return NULL;
    if (t < DL_TABLES) return &s_dl.head[s_dl.table[t].at + e];
    if (!s_dl.open) return NULL;
    dl_use(e);
    return &s_dl.world[e];
}
static DrawItem *dl_add(uint16_t *head, int kind)
{
    if (s_dl.n == DL_ITEMS) {
        static int told;
        if (!g_dl_lost++ && told++ < 8) rt_log("draw list: full at %d items, the rest of the picture is not drawn\n", DL_ITEMS);
        return NULL;
    }
    DrawItem *it = &s_dl.item[s_dl.n++];
    it->next = *head; it->polys = 0; it->kind = (uint16_t)kind;
    *head = (uint16_t)s_dl.n;
    ++s_dl.live;
    ++g_dl_items[kind];
    return it;
}

/* The records from start to the newest, or the table at addr, after node:
 * 1 if accepted, 0 for an invalid link or an exhausted list. */
int display_link_records(uint32_t node, uint32_t start)
{
    uint16_t *h = dl_node(node);
    if (!h || start > s_gr_pos) { ++g_dl_lost; return 0; }
    const uint32_t count = s_gr_pos - start;
    if (!count) return 1;
    DrawItem *it = dl_add(h, DI_RECORDS);
    if (!it) return 0;
    it->a = start; it->count = (uint16_t)count;
    return 1;
}
int display_link_table(uint32_t node, uint32_t addr)
{
    uint32_t e;
    const int t = dl_find(addr & 0xFFFFFF, &e);
    uint16_t *h = t < 0 ? NULL : dl_node(node);
    if (!h) { ++g_dl_lost; return 0; }
    DrawItem *it = dl_add(h, DI_TABLE);
    if (!it) return 0;
    it->count = (uint16_t)t; it->a = t < DL_TABLES ? s_dl.table[t].n - 1u : DL_WORLD - 1u;
    return 1;
}
/* What a tick draws itself, before the draw passes (noise, a fade, a flash):
 * with FRAME RATE 60 both of its pictures have it (logic/frame.c). After the
 * tick: what has been linked so far is that. Then, in the tick's second
 * picture just begun: the same records linked again (they still lie at the
 * start, nothing has been written yet), the nodes of the tables at from[] now
 * at to[]. The tick made them for the other buffer: what names a place in it
 * rather than on the screen (the area drawn into, a letterbox's; images; the
 * last picture as a texture, of a fade or Bug Hunt's virus) moves down by
 * `lines`. The 16 lines below either picture are the game's own. */
/* Only snapshot when an intermediate picture is actually requested. Walk
 * live chains (newest first) and prepend in reverse on the second picture.
 * No per-link work in 30 Hz mode. Keep spill storage across pictures. */
static void tick_save(uint32_t node, uint16_t head, TickLink *links)
{
    for (uint32_t i = head; i; i = s_dl.item[i-1].next) {
        const DrawItem *it = &s_dl.item[i-1];
        if (it->kind == DI_RECORDS)
            links[s_dl.last.n++] = (TickLink){ node, (uint16_t)it->a, it->count };
    }
}
int display_tick_noted(void)
{
    struct EarlyLinks *was = &s_dl.last;
    was->n = was->recs = was->pending = 0;
    if (!s_gr_pos) return 1;
    if (s_dl.live > DL_INLINE && s_dl.live > was->capacity) {
        TickLink *extra = realloc(was->extra, s_dl.live * sizeof *extra);
        if (!extra) { ++g_tick_held; return 0; } /* render the tick once, intact */
        was->extra = extra;
        was->capacity = s_dl.live;
    }
    TickLink *links = was->extra ? was->extra : was->small;
    for (uint32_t w = 0; w < DL_WORLD / 32; ++w) if (s_dl.used[w])
        for (uint32_t e = 32*w; e < 32*w+32; ++e)
            if (s_dl.world[e]) tick_save(s_dl.ot + 4*e, s_dl.world[e], links);
    for (uint32_t t = 0; t < s_dl.tables; ++t) {
        const DrawTable *tab = &s_dl.table[t];
        for (uint32_t e = 0; e < tab->n; ++e)
            if (s_dl.head[tab->at+e]) tick_save(tab->addr + 4*e, s_dl.head[tab->at+e], links);
    }
    if (was->n > g_tick_peak) g_tick_peak = was->n;
    was->pending = 1; was->recs = s_gr_pos; was->words = s_grw_pos;
    return 1;
}
static uint32_t other_buffer(uint32_t at, int lines)
{
    const uint32_t x = at & 0x3FF, y = at >> 16 & 0x1FF;
    return x < 320 && (y & 255) < 240 ? (at & 0xFFFF) | ((y + (uint32_t)lines) & 0x1FF) << 16 : at;
}
/* a texture page's bits (15-bit colour, x under 320): the page of the other picture */
static uint32_t other_page(uint32_t page) { return (page >> 7 & 3) >= 2 && (page & 15) < 5 ? page ^ 0x10u : page; }
void display_tick_again(const uint32_t from[2], const uint32_t to[2], int lines)
{
    const struct EarlyLinks *was = &s_dl.last;
    if (s_gr_pos || !was->recs) return;
    s_gr_pos = was->recs; s_grw_pos = was->words;
    const TickLink *links = was->extra ? was->extra : was->small;
    for (uint32_t i = 0; i < was->recs; ++i) {
        GsRec *r = gr_at(i);
        uint32_t *v = &r->state.value;
        if (r->kind == GR_COPY) { r->transfer.source = other_buffer(r->transfer.source, lines); r->transfer.dest = other_buffer(r->transfer.dest, lines); }
        else if (r->kind == GR_FILL || r->kind == GR_UPLOAD) r->transfer.dest = other_buffer(r->transfer.dest, lines);
        else if (r->kind == GR_POLY) { if (r->poly.op & 4) r->poly.tpage = (uint16_t)other_page(r->poly.tpage); }
        else if (r->kind != GR_STATE) continue;
        else if (r->state.reg == GS_DRAW_PAGE) *v = other_page(*v);
        else if (r->state.reg == GS_DRAW_MIN || r->state.reg == GS_DRAW_MAX) *v = (*v & ~0xFFC00u) | ((*v + ((uint32_t)lines << 10)) & 0xFFC00u);
        else if (r->state.reg == GS_DRAW_OFFSET) *v = (*v & ~0x3FF800u) | ((*v + ((uint32_t)lines << 11)) & 0x3FF800u);
    }
    for (uint32_t i = was->n; i-- > 0; ) {
        const uint32_t node = links[i].node & 0xFFFFFF, world = node - (from[0] & 0xFFFFFF);
        const uint32_t at = world < 4 * DL_WORLD ? to[0] + world : to[1] + (node - (from[1] & 0xFFFFFF));
        uint16_t *h = dl_node(at);
        DrawItem *it = h ? dl_add(h, DI_RECORDS) : NULL;
        if (it) { it->a = links[i].start; it->count = links[i].count; }
        else ++g_tick_lost;
    }
}

#ifdef AC3_TEST_SCRIPT
/* Test builds: who writes into guest RAM where a table is named (mem_w32
 * calls this). Such a link is lost. */
__attribute__((noinline)) void ot_watch_write(uint32_t addr, uint32_t value)
{
    uint32_t e;
    const int t = dl_find(addr & 0xFFFFFF, &e);
    if (t < 0) return;
    static uint32_t told;
    ++g_dl_raw;
    if (told++ < 32) rt_log("draw list: written in guest RAM: entry %u of %06X = %08X, from %08X\n", (unsigned)e,
                            (unsigned)(t < DL_TABLES ? s_dl.table[t].addr : s_dl.ot), (unsigned)value, (unsigned)(uintptr_t)__builtin_return_address(0));
}
#endif
