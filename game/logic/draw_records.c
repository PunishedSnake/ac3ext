/*
 * logic/draw_records.c - the flight's draw records on their way out
 * (logic/draw.h): into the picture's draw list, or, without one, into guest
 * RAM as PS1 packets.
 */
#include "logic/draw.h"

int g_world_quads_on = 1;       /* (native_batch +524288 off: draw.h) */
int g_own_depth = 1;            /* 0: depths by position, as before (native_batch +128) */
u32 g_own_depth_polys, g_entry_depth_polys;   /* (per heartbeat window) */

void dr_notes(GsPoly *q, const u16 *frac, const u16 *z, int kind)
{
    int have = frac != NULL;
    for (int i = 0; have && i < q->n; i++) if (!(frac[i] & 0x100)) have = 0;
    if (have) for (int i = 0; i < q->n; i++) q->frac[i] = (u8)frac[i];
    if (!g_own_depth) kind = NOTE_DEPTH_BY_POSITION;
    if (kind == NOTE_DEPTH_OWN) {
        for (int i = 0; i < q->n; i++) q->z[i] = z[i];
        ++g_own_depth_polys;
        if (gte_terrain_tag) kind |= NOTE_TERRAIN;
    } else if (kind == NOTE_DEPTH_ENTRY) ++g_entry_depth_polys;
    q->notes = (u8)(kind | (have ? NOTE_FRACTIONS : 0));
}

/* one record as a packet at p: its words */
static u32 packet_words(const GsRec *r, u32 p)
{
    uint32_t w[16];
    int n = 0;
    switch (r->kind) {
    case GR_POLY: n = gs_poly_words(&r->poly, w); break;
    case GR_RECT: n = gs_rect_words(&r->rect, w); break;
    case GR_STATE: w[n++] = gs_state_word(r->state); break;
    case GR_LINE:
        w[n++] = (u32)r->line.op << 24 | r->line.rgb[0]; w[n++] = r->line.xy[0];
        if (r->line.op & 0x10) w[n++] = r->line.rgb[1];
        w[n++] = r->line.xy[1];
        break;
    case GR_FILL: w[n++] = 0x02000000u | r->transfer.color; w[n++] = r->transfer.dest; w[n++] = r->transfer.size; break;
    case GR_COPY: w[n++] = 0x80000000u; w[n++] = r->transfer.source; w[n++] = r->transfer.dest; w[n++] = r->transfer.size; break;
    case GR_UPLOAD: {
        const u32 k = (gs_upload_pixels(r->transfer.size) + 1) / 2;
        const uint32_t *data = gr_words_at(r->transfer.at, k);
        if (!data || k > 252) return 0;
        mem_w32(p + 4, 0xA0000000u); mem_w32(p + 8, r->transfer.dest); mem_w32(p + 12, r->transfer.size);
        for (u32 i = 0; i < k; i++) mem_w32(p + 16 + 4 * i, data[i]);
        return 3 + k;
    }
    }
    for (int i = 0; i < n; i++) mem_w32(p + 4 + 4 * (u32)i, w[i]);
    if (r->kind == GR_POLY && r->poly.notes) {
        u16 f[4];
        for (int i = 0; i < r->poly.n; i++) f[i] = 0x100u | r->poly.frac[i];
        gte_packet_note_depth(p + 4, (r->poly.notes & NOTE_FRACTIONS) ? f : NULL, r->poly.z, r->poly.n, r->poly.notes & NOTE_DEPTH);
    }
    return (u32)n;
}

/* the records from run on at the entry ot. Returns the packet cursor. */
u32 dr_link(u32 ot, u32 run, u32 packet)
{
    const u32 end = gr_pos();
    if (run == end || display_link_records(ot, run)) return packet;
    const u32 first = packet;
    u32 last = packet;
    for (u32 n = run; n < end; n++) {
        const GsRec *r = gr_at(n);
        if (r->kind == GR_DOTS) {   /* seven to a packet */
            const uint32_t *w = gr_words_at(r->dots.at, 2 * r->dots.n);
            for (u32 k = 0; w && k < r->dots.n; k += 7) {
                const u32 words = 2 * AC3_MIN(7u, r->dots.n - k);
                last = packet;
                for (u32 i = 0; i < words; i++) mem_w32(packet + 4 + 4 * i, w[2 * k + i]);
                packet += 4 + 4 * words;
                mem_w32(last, (words << 24) | (packet & 0x00FFFFFFu));
            }
            continue;
        }
        last = packet;
        const u32 words = packet_words(r, packet);
        packet += 4 + 4 * words;
        mem_w32(last, (words << 24) | (packet & 0x00FFFFFFu));
    }
    gr_drop(run);
    if (packet == first) return packet;
    ot_link_chain(ot, first, last);
    return packet;
}
