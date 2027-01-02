/* Stage S. This table remembers recent demand, never a trusted address.
 * All slot, tile, epoch, palette and memo validation stays in the renderer.
 * One record per canonical page identity, including recently evicted pages. */
typedef struct {
    uint32_t last;
    uint8_t uses, reads;
} PageHeat;
static PageHeat s_heat[128];

static inline void residency_touch(unsigned key, uint32_t reads)
{
    PageHeat *p = &s_heat[key];
    const unsigned gap = s_use_clock - p->last;
    if (gap > 128) p->uses = p->reads = 0;
    else if (gap > 32) { p->uses >>= 1; p->reads >>= 1; }
    if (p->uses < 4) ++p->uses;
    if (reads) {
        p->reads = reads > 3 ? 3 : reads;
        ++ep_stats.cost_reads;
    } else if (p->reads && gap > 8) --p->reads;
    p->last = s_use_clock;
}

/* Return a small credit in use-clock ticks. Do not retain something
 * indefinitely on the strength of old use or one GS readback. */
static inline unsigned residency_credit(const TexSlot *s, uint32_t age, int width)
{
    if (age >= 64) return 0;
    if (s->tpx == -2) return 8;    /* shared image or mip storage */
    unsigned credit = width - 1;
    if (page_indexable(s->tpx, s->tpy, s->depth)) {
        const PageHeat *p = &s_heat[page_key(s->tpx, s->tpy, s->depth)];
        if (p->uses > 1) credit += p->uses;
        credit += 3 * p->reads;
    }
    return credit;
}

/* Compare aligned runs. Prefer free, then non-replay, then previous
 * pictures. The newest owner sets the age, every distinct owner adds
 * recovery cost. A tail cannot hide its pinned head or a pinned sibling. */
static int residency_choose(int span)
{
    int best = -1, plain = -1, best_class = 4;
    uint32_t best_score = 0, oldest = 0;
    const uint64_t mask = (1ull << span) - 1;
    ++ep_stats.cost_asks;
    for (int i = 0; i + span <= TEXC_SLOTS; i += span) {
        if (pinned_slots & (mask << i)) continue;
        int tier = 0;
        uint32_t age = UINT32_MAX;
        unsigned credit = 0;
        for (int j = i; j < i + span;) {
            const TexSlot *q = &s_slots[j];
            if (!q->valid) { ++j; continue; }
            const int h = q->tpx == -1 ? q->head : j;
            const TexSlot *s = &s_slots[h];
            const int n = s->tpx == -2 ? 1 : slot_span(s->depth);
            if (pinned_slots & (((1ull << n) - 1) << h)) {
                ++ep_stats.cost_pins;
                tier = 4;
                break;
            }
            const uint32_t a = s_use_clock - s->used;
            if (a < age) age = a;
            if (s_world.state > 0 && (int32_t)(s->used - s_world.clock) > 0) tier = 3;
            else if (tier < 2 && (int32_t)(s->used - s_clut_frame) > 0) tier = 2;
            else if (!tier) tier = 1;
            credit += residency_credit(s, a, n);
            j = h + n;
        }
        if (!tier) return i;
        if (tier == 4) continue;
        if (plain < 0 || age > oldest) { oldest = age; plain = i; }
        /* Offset the maximum credit so recent candidates still differ. */
        const unsigned bias = credit > 24 ? 24 : credit;
        const uint32_t score = age > UINT32_MAX - 24 ? UINT32_MAX : age + 24 - bias;
        if (tier < best_class || (tier == best_class && score > best_score)) {
            best = i;
            best_class = tier;
            best_score = score;
        }
    }
    if (best < 0) ++ep_stats.cost_forced;   /* mandatory base page, existing fallback */
    else if (best != plain) ++ep_stats.cost_changed;
    return best;
}
