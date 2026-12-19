/*
 * logic/draw_records.c - game-side help for producers that write draw
 * records (ac3/gs_rec.h) instead of PS1 packets.
 *
 * A producer fills records (gr_add) and links the run to an ordering-table
 * node (gr_link). Where that node is in no table the walk knows, or native
 * links are off (g_native_links 0), the run is written out as PS1 packets
 * and linked in guest RAM the old way, so every switch combination draws.
 *
 * Test builds check a converted producer against its packet path in the
 * same frame (gr_check_*): the old path builds its packets without linking
 * them, they are read back as records, and the two runs must be the same
 * record for record. Mismatches are counted and the first ones logged.
 */
#include "logic/port.h"
#include "ac3/gs_rec.h"

void ot_link_chain(u32 ot, u32 first, u32 last);
void rt_log(const char *fmt, ...);

/* the records start.. (to the ring's position) as packets from cursor,
 * linked after ot: the new cursor */
static u32 gr_to_packets(u32 ot, u32 start, u32 cursor)
{
    extern GsRec *gr_at(u32 n);
    const u32 end = gr_pos();
    if (start == end) return cursor;
    const u32 first = cursor;
    u32 last = cursor;
    for (u32 n = start; n < end; n++) {
        const GsRec *r = gr_at(n);
        uint32_t w[16];
        int k = r->kind == GR_POLY ? gs_poly_words(&r->poly, w) : r->kind == GR_RECT ? gs_rect_words(&r->rect, w) : (w[0] = r->state, 1);
        last = cursor;
        mem_w32(cursor, ((u32)k << 24) | ((cursor + 4 + 4 * (u32)k) & 0x00FFFFFFu));
        for (int i = 0; i < k; i++) mem_w32(cursor + 4 + 4 * (u32)i, w[i]);
        cursor += 4 + 4 * (u32)k;
    }
    ot_link_chain(ot, first, last);
    return cursor;
}

u32 gr_link(u32 ot, u32 start, u32 cursor)
{
    if (display_link_records(ot, start)) return cursor;
    return gr_to_packets(ot, start, cursor);
}

/* the length in words of the GPU command whose first word is w (0: not one
 * a producer of records writes) */
static int gr_command_words(u32 w)
{
    const u32 op = w >> 24;
    if (op >= 0x20 && op < 0x40) {
        const int n = (op & 0x08) ? 4 : 3, tex = (op & 0x04) != 0, g = (op & 0x10) != 0;
        return n * (1 + tex) + (g ? n : 1);
    }
    if (op >= 0x60 && op < 0x80) return 2 + ((op & 0x04) != 0) + !(op & 0x18);
    if (op >= 0xE1 && op <= 0xE6) return 1;
    if (op == 0) return 1;   /* (a NOP word) */
    return 0;
}

#ifdef AC3_TEST_SCRIPT
/* the packets first .. last (chained by their tags) against the records
 * start.. : 1 the same */
int gr_check_packets(const char *who, u32 first, u32 last, u32 start)
{
    extern GsRec *gr_at(u32 n);
    static u32 checks, bad;
    const u32 end = gr_pos();
    u32 n = start, p = first;
    int same = 1;
    char why[96] = "";
    for (int guard = 0; guard < 4096 && same; guard++) {
        const u32 tag = mem_r32(p), words = tag >> 24;
        for (u32 i = 1; i <= words && same; ) {
            uint32_t w[16];
            const int k = gr_command_words(mem_r32(p + 4 * i));
            if (!k || i + (u32)k - 1 > words) { snprintf(why, sizeof why, "packet %06X word %u %08X not a command", p & 0xFFFFFF, i, mem_r32(p + 4 * i)); same = 0; break; }
            if ((mem_r32(p + 4 * i) >> 24) == 0) { i++; continue; }
            for (int j = 0; j < k; j++) w[j] = mem_r32(p + 4 * (i + (u32)j));
            GsRec old;
            gs_rec_from_words(&old, w);
            if (n >= end) { snprintf(why, sizeof why, "records end at %u, packet %06X has more", n - start, p & 0xFFFFFF); same = 0; break; }
            if (!gs_rec_same(&old, gr_at(n))) {
                uint32_t a[16], b[16];
                const GsRec *r = gr_at(n);
                const int na = old.kind == GR_POLY ? gs_poly_words(&old.poly, a) : old.kind == GR_RECT ? gs_rect_words(&old.rect, a) : (a[0] = old.state, 1);
                const int nb = r->kind == GR_POLY ? gs_poly_words(&r->poly, b) : r->kind == GR_RECT ? gs_rect_words(&r->rect, b) : (b[0] = r->state, 1);
                int d = 0;
                while (d < na && d < nb && a[d] == b[d]) d++;
                snprintf(why, sizeof why, "record %u: packet %06X word %d %08X, record %08X", n - start, p & 0xFFFFFF, d, d < na ? a[d] : 0, d < nb ? b[d] : 0);
                same = 0; break;
            }
            n++; i += (u32)k;
        }
        if (!same || (p & 0xFFFFFF) == (last & 0xFFFFFF) || (tag & 0x800000u)) break;
        p = tag & 0xFFFFFF;
    }
    if (same && n != end) { snprintf(why, sizeof why, "packets end, %u records left", end - n); same = 0; }
    checks++;
    if (!same && bad++ < 12) rt_log("draw records: %s differs from its packets: %s\n", who, why);
    if (!(checks % 600)) rt_log("draw records: %s checked %u frames, %u differ\n", who, checks, bad);
    return same;
}
#endif
