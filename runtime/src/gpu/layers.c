/* Included by gpu_hooks.c. A bit marks a world slot whose consumers must
 * see exactly the scene submitted so far. Build this after the last edits,
 * before draw_world consumes any heads. Only the current picture matters. */
uint32_t g_layer_stops, g_layer_runs, g_layer_deferred, g_layer_copies;

#ifdef DL_WORLD
static uint32_t s_barrier[DL_WORLD / 32];
static void layer_stop(uint32_t slot)
{
    s_barrier[slot >> 5] |= 1u << (slot & 31);
}

/* Inclusive on the high side. Near tiles precede the records of their own
 * slot, so a transfer at the current slot still blocks the following tiles. */
static int layer_limit(unsigned slot)
{
    int w = (int)(slot >> 5);
    uint32_t bits = s_barrier[w] & (0xffffffffu >> (31 - (slot & 31)));
    while (!bits && w) bits = s_barrier[--w];
    return bits ? 32 * w + 31 - ac3_clz_nonzero(bits) : -1;
}

static int layer_record_stop(const GsRec *r, int band, int slot)
{
    switch (r->kind) {
    case GR_COPY: {
        const GsTransfer *t = &r->transfer;
        const int sx = t->source & 1023, sy = t->source >> 16 & 511;
        const int dx = t->dest & 1023, dy = t->dest >> 16 & 511;
        if (sx == dx && sy == dy) return 0; /* sync, see copy_region */
        const int set = layer_fog_copy(sx, sy, dx, dy, ((t->size - 1) & 1023) + 1,
                                       (((t->size >> 16) - 1) & 511) + 1);
        if (set >= 0 && band >= 0 && s_bands[band].ready && s_bands[band].slot[set] == slot) return 0;
        ++g_layer_copies;
        return 1;
    }
    case GR_POLY:
        return !(r->poly.notes & NOTE_DEPTHS) || layer_ordered(r->poly.op, r->poly.tpage);
    case GR_WORLD_QUAD:
        return layer_ordered(r->quad.op, r->quad.tpage);
    default:
        /* Includes state, uploads, fills, particles, clouds and lines. */
        return 1;
    }
}

static int layer_chain_stop(const NativePoly *pool, uint16_t head)
{
    for (uint16_t i = head; i; i = pool[i-1].next) {
        const NativePoly *p = &pool[i-1];
        const unsigned op = p->w[0] >> 24;
        /* native_far_corner falls back to entry depth if any used corner
         * is missing. Triangles have no fourth sample. */
        if ((op & 2) || !layer_has_depth(op, p->vz)) return 1;
        if ((op & 4) && layer_ordered(op, p->w[(op & 16) ? 5 : 4] >> 16)) return 1;
    }
    return 0;
}

static int layer_items_stop(const NativePoly *pool, uint16_t head, int k, int slot)
{
    for (uint32_t i = head; i; i = s_dl.item[i-1].next) {
        const DrawItem *it = &s_dl.item[i-1];
        /* Linked tables can contain a haze copy, decals and late effects.
         * Treat each as one ordered unit, even if currently empty. */
        if (it->kind != DI_RECORDS || layer_chain_stop(pool, it->polys)) return 1;
        if (it->a > s_gr_pos || it->count > s_gr_pos - it->a) return 1;
        for (unsigned j = 0; j < it->count; ++j)
            if (layer_record_stop(&s_gr[it->a+j], k, slot)) return 1;
    }
    return 0;
}

static void layer_plan(const NearList *nl, const NativePoly *pool, const uint16_t *heads)
{
    const int k = bands_of(nl->base);
    memset(s_barrier, 0, sizeof s_barrier);
    for (int i = 0; i < FAR_SLOTS; ++i) {
        const unsigned off = s_far[i].node - nl->base;
        if (s_far[i].lists && off < 4094 * 4) layer_stop(off >> 2);
    }
    for (unsigned w = 0; w < DL_WORLD / 32; ++w)
        for (uint32_t bits = s_dl.used[w]; bits; bits &= bits - 1) {
            const unsigned e = w * 32 + ac3_low_bit(bits);
            if (!e || e > 4094) continue;
            const unsigned slot = e - 1;
            if (layer_chain_stop(pool, heads[slot]) || layer_items_stop(pool, s_dl.world[e], k, slot))
                layer_stop(slot);
        }
}

#else
/* tools/tests/host_gs extracts just the tile code. No world records. */
static int layer_limit(unsigned slot) { (void)slot; return -1; }
#endif

/* Advance one contiguous prefix. Never compact a list around a translucent
 * tile or move a later opaque group in front of it. The regular walk always
 * visits the first slot left behind, including slots without any records. */
static void near_interval(NearList *nl, int slot)
{
    int gsb_fog_use(int set, const uint32_t *lights, int n);
    void gsb_fog_keep(void), gsb_fog_back(void), gsb_vu_far_near(int near);
    const int k = bands_of(nl->base);
    if (nl->next == nl->n || k < 0 || !s_bands[k].ready) return;
    const int limit = layer_limit((unsigned)slot);
    int active = -1, kept = 0;
    while (nl->next < nl->n) {
        const uint32_t from = nl->next;
        const int target = (int)near_slot(nl->slot[from]);
        if (target <= limit) { ++g_layer_stops; break; }
        const int set = near_set(k, target);
        uint32_t end = from;
        while (end < nl->n && (int)near_slot(nl->slot[end]) == target) {
            unsigned flags = MAT_DEPTH;
            if (set < 0) flags |= MAT_PALETTE_CHANGE;
            if (nl->tiles[end].fade) flags |= MAT_FADE;
            if (!near_eligible(nl, &nl->tiles[end])) flags |= MAT_ORDERED;
            if (!(layer_material(0, 0, flags) & MAT_BATCH)) goto done;
            ++end;
        }
        if (!kept) { gsb_fog_keep(); kept = 1; }
        if (active != set && !gsb_fog_use(set, s_bands[k].light[set], s_bands[k].n[set])) break;
        active = set;
        while (nl->next < end) {
            const uint32_t start = nl->next++;
            while (nl->next < end && nl->slot[nl->next] == nl->slot[start]) ++nl->next;
            gsb_vu_far_near(nl->slot[start] & NEAR_PLAIN ? 2 : 1);
            gsb_vu_far(&s_rs, nl->frame, nl->tiles + start, (int)(nl->next - start));
            ++g_layer_runs;
        }
        g_near_once_tiles += end - from;
    }
done:
    if (kept) { gsb_vu_far_near(0); gsb_fog_back(); }
    if (nl->next < nl->n) ++g_layer_deferred;
}
