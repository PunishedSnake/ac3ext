/*
 * draw_list.c - part of the GPU front end (runtime/src/gpu.c): the flight
 * picture's draw list, native.
 *
 * The PS1 game orders a picture with an ordering table of 4,096 words in
 * guest RAM: cleared every frame, packets linked into it by address, and all
 * of it walked by the GPU's DMA. Here the table is a list in EE memory. The
 * table's guest address stays the name of its entries (the game computes
 * them: ot + 4 * depth), nothing is written there and nothing is walked.
 *
 * An entry holds items, newest first, as AddPrim left packets:
 *   - a run of draw records (ac3/gs_rec.h), what producers write now;
 *   - packets in guest RAM, first to last through their tags: the HUD's
 *     retained templates, which the game patches in place;
 *   - an aircraft's own small table (39 entries), drawn whole at its place.
 * Native polygons (display_native_poly) that arrive while an entry has an
 * item are drawn just before the newest of them; those that found the entry
 * empty at the entry's start. That is the order the walk of the guest table
 * gave (gpu_hooks.c, still used by the menus and with g_draw_list 0).
 *
 * One list is enough: a picture is built, submitted (frame_present) and only
 * then the next begun. Links to anything the list does not know (the frame's
 * own table, a menu's) stay in guest RAM: display_link_chain returns 0.
 *
 * Compiled as part of gpu.c (shares its private state); not built on its own.
 */
#define DL_ENTRIES 4096
#define DL_ITEMS 2048
#define DL_TABLES 64
#define DL_LOCAL 39
enum { DI_RECORDS, DI_PACKETS, DI_TABLE };
typedef struct {
    uint16_t next;                      /* the item linked before it (index + 1, 0 the last) */
    uint16_t polys;                     /* native polygons drawn just before it (NativePool index + 1) */
    uint16_t kind;
    uint16_t count;                     /* records in the run; the table's number */
    uint32_t a, b;                      /* the run's first record; the chain's first and last packet */
} DrawItem;
typedef struct {
    uint32_t addr;                      /* its guest address: names, as the world's */
    uint16_t polys[DL_LOCAL], head[DL_LOCAL];
} DrawTable;
static struct {
    uint32_t ot;                        /* the world table's guest address (24 bits; 0: no list) */
    int open;                           /* links are taken */
    int built;                          /* and not drawn yet */
    uint32_t n, tables;
    uint32_t used[DL_ENTRIES / 32];     /* entries with anything to do */
    uint16_t head[DL_ENTRIES];
    DrawItem item[DL_ITEMS];
    DrawTable table[DL_TABLES];
} s_dl;
int g_draw_list = 1;                    /* 0 (native_batch +16384): the flight's table in guest RAM, walked */
/* items this window by kind; what had no room (drawn nowhere: loud) */
uint32_t g_dl_items[3], g_dl_lost, g_dl_raw, g_dl_pictures, g_dl_peak;

#ifdef AC3_TEST_SCRIPT
int g_ot_watch;                         /* (mem_w32 calls ot_watch_write, below) */
#endif
static inline void dl_use(uint32_t e) { s_dl.used[e >> 5] |= 1u << (e & 31); }

/* A new picture: the world's table is at ot. Returns 1 when the game's own
 * table there must be made (gpu_clear_otag_r), as every frame without the
 * list: here once, and again after a pause in the flight's pictures, since
 * the memory may have held something else. It then stays empty, so a
 * producer that reads an entry's word and a walk that strays there find an
 * empty table. */
int display_list_open(uint32_t ot)
{
    static struct { uint32_t ot, field; } made[2];
    s_dl.open = s_dl.built = 0;
    if (!g_draw_list) { made[0].ot = made[1].ot = 0; return 1; }
    ot &= 0xFFFFFF;
    for (int w = 0; w < DL_ENTRIES / 32; ++w) {
        if (!s_dl.used[w]) continue;    /* (what the last picture left: all, if it was never drawn) */
        s_dl.used[w] = 0;
        memset(&s_dl.head[32 * w], 0, 32 * sizeof s_dl.head[0]);
    }
    s_dl.ot = ot;
    s_dl.n = s_dl.tables = 0;
    s_dl.open = s_dl.built = 1;
    gr_drop(0);
#ifdef AC3_TEST_SCRIPT
    g_ot_watch = 1;
#endif
    ++g_dl_pictures;
    const int k = made[0].ot == ot ? 0 : made[1].ot == ot ? 1 : made[0].field - made[1].field < 0x80000000u ? 1 : 0;
    const int fresh = made[k].ot == ot && s_frame - made[k].field < 16;
    made[k].ot = ot; made[k].field = s_frame;
    return !fresh;
}
/* the picture is complete (frame_present, before it is submitted) */
void display_list_close(void) { s_dl.open = 0; }

/* where node's newest item is kept: an entry of the world's table or of an
 * aircraft's; NULL, not this list's */
static uint16_t *dl_node(uint32_t node)
{
    const uint32_t off = (node & 0xFFFFFF) - s_dl.ot;
    if (off < 4 * DL_ENTRIES) { dl_use(off >> 2); return &s_dl.head[off >> 2]; }
    for (uint32_t t = s_dl.tables; t-- > 0; ) {
        const uint32_t k = (node & 0xFFFFFF) - s_dl.table[t].addr;
        if (k < 4 * DL_LOCAL) return &s_dl.table[t].head[k >> 2];
    }
    return NULL;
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
    ++g_dl_items[kind];
    return it;
}

/* packet (or the chain packet ... last, linked through their tags) after
 * node: 1, or 0 when the caller must link it in guest RAM */
int display_link_chain(uint32_t node, uint32_t packet, uint32_t last)
{
    if (!s_dl.open) return 0;
    uint16_t *h = dl_node(node);
    if (!h) return 0;
    /* the end of the list, as an entry's tag holds: what the game links
     * after the last packet later is found through it */
    uint32_t *t = &((uint32_t *)g_ram)[(last & 0x1FFFFC) >> 2];
    *t = (*t & 0xFF000000u) | 0xFFFFFFu;
    DrawItem *it = dl_add(h, DI_PACKETS);
    if (it) { it->a = packet & 0xFFFFFF; it->b = last & 0xFFFFFF; }
    return 1;
}
int display_link(uint32_t node, uint32_t packet) { return display_link_chain(node, packet, packet); }

/* the records from start to the newest after node */
int display_link_records(uint32_t node, uint32_t start)
{
    if (!s_dl.open) return 0;
    uint16_t *h = dl_node(node);
    if (!h) return 0;
    const uint32_t count = s_gr_pos - start;
    if (!count) return 1;
    DrawItem *it = dl_add(h, DI_RECORDS);
    if (it) { it->a = start; it->count = (uint16_t)count; }
    return 1;
}

/* An aircraft's table of 39 entries at addr (model_draw.c), then its place
 * in the world. One that is never linked is not drawn. */
int display_table_open(uint32_t addr)
{
    if (!s_dl.open) return 0;
    if (s_dl.tables == DL_TABLES) return 0;     /* (more, the game's own way: a table in guest RAM, a chain of packets here) */
    DrawTable *t = &s_dl.table[s_dl.tables++];
    t->addr = addr & 0xFFFFFF;
    memset(t->polys, 0, sizeof t->polys);
    memset(t->head, 0, sizeof t->head);
    return 1;
}
int display_table_link(uint32_t node, uint32_t addr)
{
    if (!s_dl.open) return 0;
    for (uint32_t t = s_dl.tables; t-- > 0; )
        if (s_dl.table[t].addr == (addr & 0xFFFFFF)) {
            uint16_t *h = dl_node(node);
            DrawItem *it = h ? dl_add(h, DI_TABLE) : NULL;
            if (it) it->count = (uint16_t)t;
            return h != NULL;
        }
    return 0;
}

/* the chain head for native polygons: at world entry slot (its base: ot) as
 * it stands now, or at a node of an aircraft's table. NULL: the pool's own */
static uint16_t *dl_polys(uint32_t ot, uint32_t slot)
{
    if (!s_dl.open || ot != s_dl.ot + 4 || slot >= DL_ENTRIES - 1) return NULL;
    dl_use(slot + 1);
    const uint16_t top = s_dl.head[slot + 1];
    return top ? &s_dl.item[top - 1].polys : NULL;
}
/* polygons were added to the pool's own chain at slot, the list being drawn */
static void dl_slot_used(uint32_t ot, uint32_t slot)
{
    if (ot == s_dl.ot + 4 && slot < DL_ENTRIES - 1) dl_use(slot + 1);
}
static uint16_t *dl_table_polys(uint32_t node)
{
    if (!s_dl.open) return NULL;
    for (uint32_t t = s_dl.tables; t-- > 0; ) {
        const uint32_t k = (node & 0xFFFFFF) - s_dl.table[t].addr;
        if (k < 4 * DL_LOCAL) return &s_dl.table[t].polys[k >> 2];
    }
    return NULL;
}

/* ---- drawing it ---- */
static void dl_draw_polys(NativePool *pl, uint16_t *polys)
{
    if (!*polys || !pl) return;
#ifdef AC3_GS
    gsb_native_polys(&s_rs, pl->p, *polys, pl->done);
#endif
    *polys = 0;
}
static void dl_draw_packets(uint32_t p, uint32_t last)
{
    (void)last;
    for (int guard = 0; guard < 4096; ++guard) {
        const uint32_t tag = ((const uint32_t *)g_ram)[(p & 0x1FFFFC) >> 2];
        if (s_walk_pl && s_walk_pl->pending) key_node(p);
        walk_packet(p, tag >> 24);
        if (tag & 0x800000u) return;
        p = tag & 0xFFFFFF;
    }
    static int told;
    if (told++ < 8) rt_log("draw list: a packet chain to %06X has no end\n", last);
}
static void dl_draw_items(NativePool *pl, uint16_t first)
{
    for (uint32_t i = first; i; i = s_dl.item[i - 1].next) {
        DrawItem *it = &s_dl.item[i - 1];
        dl_draw_polys(pl, &it->polys);
        if (it->kind == DI_RECORDS) {
            WALK_TRACE("records %u x%u", (unsigned)it->a, it->count);
            draw_records(it->a, it->count);
        } else if (it->kind == DI_PACKETS) dl_draw_packets(it->a, it->b);
        else {
            DrawTable *t = &s_dl.table[it->count];
            for (int k = DL_LOCAL - 1; k >= 0; --k) {
                dl_draw_polys(pl, &t->polys[k]);
                if (t->head[k]) dl_draw_items(pl, t->head[k]);
            }
        }
    }
}

/* addr is the last entry of the flight's table, where its walk begins, and
 * its list waits to be drawn */
static inline int list_top(uint32_t addr)
{
    return s_dl.built && (addr & 0xFFFFFF) == s_dl.ot + 4 * (DL_ENTRIES - 1);
}
/* the walk reached the world's table: all of it */
static void draw_list_run(void)
{
    s_dl.built = s_dl.open = 0;
    WALK_TRACE("draw list at %06X", (unsigned)s_dl.ot);
    NativePool *pl = NULL;
    for (int k = 0; k < 2; k++) if (s_np[k].ot == s_dl.ot + 4 && pool_busy(&s_np[k])) pl = &s_np[k];
    dl_use(0);                          /* the HUD's entry: the world ends there */
    if (pl) dl_use(4094);               /* the world begins, whatever is in it */
    for (int k = 0; k < FAR_SLOTS; k++) {
        const uint32_t off = s_far[k].node - s_dl.ot;
        if (s_far[k].lists && off < 4 * DL_ENTRIES) dl_use(off >> 2);
    }
#ifdef AC3_TEST_SCRIPT
    for (uint32_t e = 1; e < DL_ENTRIES; ++e) {   /* a producer still linking in guest RAM: lost here */
        const uint32_t *t = &((const uint32_t *)g_ram)[((s_dl.ot & 0x1FFFFC) >> 2) + e];
        if (*t != s_dl.ot + 4 * (e - 1)) {
            static int told;
            if (told++ < 16) rt_log("draw list: raw link at entry %u: %08X\n", (unsigned)e, (unsigned)*t);
            ++g_dl_raw;
        }
    }
#endif
    for (int w = DL_ENTRIES / 32 - 1; w >= 0; --w)
        while (s_dl.used[w]) {          /* (read again: a tile that VU1 does not take adds polygons below) */
            const uint32_t bit = 31 - (uint32_t)ac3_clz_nonzero(s_dl.used[w]), e = 32 * (uint32_t)w + bit;
            const uint32_t at = s_dl.ot + 4 * e;
            s_dl.used[w] &= ~(1u << bit);
            int world_entry = 0;
            if (pl && e && pool_busy(pl)) world_entry = world_hooks(pl, (int)e - 1, at, s_dl.head[e] != 0);
            if (s_hud_lists && (at == s_hud_ot[0] || at == s_hud_ot[1])) leave_world(at);
            if (!world_entry) far_node(at);
            if (s_dl.head[e]) { dl_draw_items(pl, s_dl.head[e]); s_dl.head[e] = 0; }
        }
    if (s_hooks) vut_finish();
    if (s_gr_pos > g_gr_peak) g_gr_peak = s_gr_pos;
    if (s_dl.n > g_dl_peak) g_dl_peak = s_dl.n;
    gr_drop(0);
}

#ifdef AC3_TEST_SCRIPT
/* Test builds: who writes into the table a list stands for (mem_w32 calls
 * this while a picture is open). Such a link is lost. */
__attribute__((noinline)) void ot_watch_write(uint32_t addr, uint32_t value)
{
    const uint32_t off = (addr & 0xFFFFFF) - s_dl.ot;
    if (!s_dl.open || !off || off >= 4 * DL_ENTRIES || value == ((addr - 4) & 0xFFFFFF)) return;
    static uint32_t told;
    if (told++ < 32) rt_log("draw list: written in guest RAM: entry %u = %08X, from %08X\n", (unsigned)(off >> 2), (unsigned)value,
                            (unsigned)(uintptr_t)__builtin_return_address(0));
}
#endif
