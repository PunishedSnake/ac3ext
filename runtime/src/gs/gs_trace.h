#ifndef AC3_TRACE_H
#define AC3_TRACE_H
/* AC v1. One non-empty mip picture between reports. Do not mix the
 * tail of a picture with the next one if a report falls mid-picture. */
typedef struct { uint32_t page, palette, stamp[5]; } TraceKey;
static struct {
    TraceKey keys[16];
    uint16_t events[256];
    uint32_t frame, used, count, lost, ready;
    char levels[17];
} s_mip_trace;

static inline int trace_active(void)
{
    return (ep_stats.stages & EP_TRACE) && !s_mip_trace.ready;
}

static int trace_key(int x, int y, int palette, const uint32_t *stamp)
{
    const TraceKey key={((uint32_t)y<<16) | (uint32_t)x, (uint32_t)palette,
                        {stamp[0],stamp[1],stamp[2],stamp[3],stamp[4]}};
    for (unsigned i=0; i<s_mip_trace.used; ++i)
        if (!memcmp(&s_mip_trace.keys[i], &key, sizeof key)) return (int)i;
    if (s_mip_trace.used == 16) return -1;
    s_mip_trace.keys[s_mip_trace.used] = key;
    return (int)s_mip_trace.used++;
}

/* High nibble key, next nibble result, low byte slot or FF. */
static void trace_event(int key, unsigned result, int slot)
{
    if (key<0 || s_mip_trace.count==256) { ++s_mip_trace.lost; return; }
    s_mip_trace.events[s_mip_trace.count++] = (uint16_t)((key<<12) | (result<<8) | (uint8_t)slot);
}

static void trace_finish(uint32_t frame)
{
    if (!s_mip_trace.ready && (s_mip_trace.count || s_mip_trace.lost)) {
#ifdef AC3_TERRAIN_DEMAND_H
        /* Freeze the union before demand_finish clears it. Uncertain,
         * unobserved, over-budget and independent chains get all levels. */
        for (unsigned i=0;i<s_mip_trace.used;++i) {
            const uint32_t palette=s_mip_trace.keys[i].palette;
            const unsigned layer=~palette;
            unsigned levels=15;
            if ((ep_mode & EP_LEVELS) && !demand_pressure() && !s_demand.paused &&
                layer<DEMAND_LAYERS && (s_demand.seen & (1u<<layer)))
                levels=s_demand.levels[layer] | 1u;
            s_mip_trace.levels[i]="0123456789ABCDEF"[levels&15];
        }
        s_mip_trace.levels[s_mip_trace.used]=0;
#endif
        s_mip_trace.frame = frame;
        s_mip_trace.ready = 1;
    }
}

void gsb_trace_report(void)
{
    const unsigned n=s_mip_trace.ready ? s_mip_trace.count : 0;
    if (n && s_mip_trace.levels[0])
        rt_log("trace levels: frame %u masks %s\n",s_mip_trace.frame,s_mip_trace.levels);
    rt_log("trace sample: frame %u keys %u events %u lost %u v1\n", s_mip_trace.frame,
           n ? s_mip_trace.used : 0, n, s_mip_trace.ready ? s_mip_trace.lost : 0);
    if (!s_mip_trace.ready) return;
    for (unsigned i=0; i<s_mip_trace.used; ++i) {
        const TraceKey *k=&s_mip_trace.keys[i];
        rt_log("tk %u %08X%08X%08X%08X%08X%08X%08X\n", i, k->page, k->palette,
               k->stamp[0], k->stamp[1], k->stamp[2], k->stamp[3], k->stamp[4]);
    }
    for (unsigned i=0; i<n; i+=32) {
        char hex[129];
        unsigned a=0;
        for (unsigned j=i; j<i+32 && j<n; ++j)
            for (int b=12; b>=0; b-=4)
                hex[a++]="0123456789ABCDEF"[(s_mip_trace.events[j]>>b)&15];
        hex[a]=0;
        rt_log("te %u %s\n", i, hex);
    }
    rt_log("trace end %u\n", s_mip_trace.frame);
    memset(&s_mip_trace, 0, sizeof s_mip_trace);
}
#endif
