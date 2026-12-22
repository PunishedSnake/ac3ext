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
#include <string.h>
#include "ac3/gs_rec.h"

void ot_link_chain(u32 ot, u32 first, u32 last);
int gr_staged(u32 a, u32 *at);
void rt_log(const char *fmt, ...);

/* the records start.. (to the ring's position) as packets from cursor,
 * linked after ot: the new cursor */
static u32 gr_to_packets(u32 ot, u32 start, u32 cursor)
{
    const u32 end = gr_pos();
    if (start == end) return cursor;
    const u32 first = cursor;
    u32 last = cursor;
    for (u32 n = start; n < end; n++) {
        const GsRec *r = gr_at(n);
        uint32_t w[16];
        int k = r->kind == GR_POLY ? gs_poly_words(&r->poly, w) : r->kind == GR_RECT ? gs_rect_words(&r->rect, w) : (w[0] = gs_state_word(r->state), 1);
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
                const int na = old.kind == GR_POLY ? gs_poly_words(&old.poly, a) : old.kind == GR_RECT ? gs_rect_words(&old.rect, a) : (a[0] = gs_state_word(old.state), 1);
                const int nb = r->kind == GR_POLY ? gs_poly_words(&r->poly, b) : r->kind == GR_RECT ? gs_rect_words(&r->rect, b) : (b[0] = gs_state_word(r->state), 1);
                int d = 0;
                while (d < na && d < nb && a[d] == b[d]) d++;
                snprintf(why, sizeof why, "record %u: packet %06X word %d %08X, record %08X", n - start, p & 0xFFFFFF, d, d < na ? a[d] : 0, d < nb ? b[d] : 0);
                same = 0; break;
            }
            n++; i += (u32)k;
        }
        if (!same || (p & 0xFFFFFF) == (last & 0xFFFFFF) || (tag & 0x800000u)) break;
        if (!gr_staged(tag & 0xFFFFFF, &p)) p = tag & 0xFFFFFF;   /* (a staged chain: its links are in the stage) */
    }
    if (same && n != end) { snprintf(why, sizeof why, "packets end, %u records left", end - n); same = 0; }
    checks++;
    if (!same && bad++ < 12) rt_log("draw records: %s differs from its packets: %s\n", who, why);
    if (!(checks % 600)) rt_log("draw records: %s checked %u frames, %u differ\n", who, checks, bad);
    return same;
}
#endif

/* ---- staged producers ----
 * draw_passes (exe_a/frame_draw.c) opens a stage around a pass: the pass's
 * packet cursor starts at GR_STAGE_BASE, so every packet its producers
 * build is in EE memory. Their links to ordering-table nodes become staged
 * native links (display_link_staged); links to anything else (scratch
 * buckets, their own packets) are written in that memory as the PS1 does.
 * When the stage closes each staged link's chain (followed through its
 * tags, links written into it after included) becomes records, its
 * polygons carrying the sub-pixel notes their packets got (fx_record and
 * the others). */
int g_fx_records = 1;
static int s_stage_on;
static int32_t s_staged[4096];
static int s_nstaged;
int gte_packet_take(uint32_t cmd_addr, int n, uint8_t f[4], uint16_t z[4]);
/* 0: the staged polygons' depths by position, as before (native_batch +128) */
int g_own_depth = 1;
u32 g_own_depth_polys, g_entry_depth_polys;   /* (per heartbeat window) */

/* a in the stage (by its 24-bit link as tags hold it, too): its stage address */
int gr_staged(u32 a, u32 *at)
{
    if (!s_stage_on) return 0;
    if ((a >> 24) == (GR_STAGE_BASE >> 24) && (a & 0xFFFFFF) < GR_STAGE_SIZE) { *at = a; return 1; }
    if (((a >> 24) == 0x80 || (a >> 24) == 0) && (a & 0xFFFFFF) < GR_STAGE_SIZE) { *at = GR_STAGE_BASE | (a & 0xFFFFFF); return 1; }
    return 0;
}
void gte_stage_begin(void);
__attribute__((weak)) void gte_stage_begin(void) {}
u32 gr_stage_open(void)
{
    gte_stage_begin();
    s_stage_on = 1;
    s_nstaged = 0;
    return GR_STAGE_BASE + 16;
}
/* ot_link / ot_link_chain of staged packets: 1 done (a staged link: the
 * chain's end gets the end-of-list link, as a table entry holds) */
int gr_stage_link(u32 node, u32 first, u32 last)
{
    if (s_nstaged >= (int)(sizeof s_staged / sizeof s_staged[0])) return 0;
    const int32_t r = display_link_staged(node, first, last);
    if (r < 0) return 0;
    s_staged[s_nstaged++] = r;
    mem_w32(last, (mem_r32(last) & 0xFF000000u) | 0x00FFFFFFu);
    return 1;
}

int g_transfer_records = 1;

static void rec_transfer(u32 p, u32 at, u32 op, u32 n)
{
    GsRec *r = gr_add();
    r->src = p & 0xFFFFFF;
    r->kind = op == 2 ? GR_FILL : op == 0x80 ? GR_COPY : GR_UPLOAD;
    GsTransfer *t = &r->transfer;
    if (op == 2) t->color = mem_r32(at) & 0xFFFFFF;
    if (op == 0x80) t->source = mem_r32(at + 4);
    t->dest = mem_r32(at + (op == 0x80 ? 8 : 4));
    t->size = mem_r32(at + (op == 0x80 ? 12 : 8));
    if (n) {
        uint32_t *dst = gr_words(n, &t->at);
        memcpy(dst, mem_ptr(at + 12, 4*n), 4*n);
    }
}

static void rec_cmd(u32 p, u32 at, u32 k)
{
    GsRec *r = gr_add();
    r->kind = GR_CMD; r->src = p & 0xFFFFFF;
    uint32_t *w = gr_words(k, &r->cmd.at);
    r->cmd.n = k;
    for (u32 j = 0; j < k; j++) w[j] = mem_r32(at + 4 * j);
}
static void rec_line(u32 p, u32 op, u32 c0, u32 xy0, u32 c1, u32 xy1)
{
    GsRec *r = gr_add();
    r->kind = GR_LINE; r->src = p & 0xFFFFFF;
    r->line.op = (u8)(op & ~0x08u);
    r->line.rgb[0] = c0 & 0xFFFFFF; r->line.rgb[1] = ((op & 0x10) ? c1 : c0) & 0xFFFFFF;
    r->line.xy[0] = xy0; r->line.xy[1] = xy1;
}
/* the commands of the packet at p (words after its tag) as records */
static void gr_decode_packet(u32 p, u32 words)
{
    if (!words) {   /* an ordering table's entry (a staged table): a marker, its hooks (keyed polygons) at its place */
        GsRec *r = gr_add();
        r->kind = GR_CMD; r->src = p & 0xFFFFFF; r->cmd.n = 0; r->cmd.at = 0;
        return;
    }
    for (u32 i = 1; i <= words; ) {
        const u32 at = p + 4 * i, w0 = mem_r32(at), op = w0 >> 24;
        const u32 left = words - i + 1;
        const u32 need = op >= 0x40 && op < 0x60 ? 3 + !!(op & 0x10) :
                         op == 0x80 ? 4 : op == 0x02 || op == 0xA0 ? 3 : (u32)gr_command_words(w0);
        if (need > left) { rec_cmd(p, at, left); break; }
        if (op >= 0x40 && op < 0x60) {   /* lines; a polyline to its end word */
            const int g = (op & 0x10) != 0;
            u32 c = w0, xy = mem_r32(at + 4), k = 2;
            if (!(op & 0x08)) {
                const u32 c1 = g ? mem_r32(at + 8) : w0, xy1 = mem_r32(at + (g ? 12 : 8));
                rec_line(p, op, c, xy, c1, xy1);
                i += g ? 4 : 3;
                continue;
            }
            /* A split polyline must stay together in the streaming parser. */
            while (k < left && (mem_r32(at + 4*k) & 0xF000F000u) != 0x50005000u)
                k += 1 + g;
            if (k >= left) { rec_cmd(p, at, left); break; }
            k = 2;
            while (k < left) {
                const u32 v = mem_r32(at + 4 * k);
                if ((v & 0xF000F000u) == 0x50005000u) { k++; break; }
                u32 c1 = c, xy1;
                if (g) { c1 = v; xy1 = mem_r32(at + 4 * (k + 1)); k += 2; }
                else { xy1 = v; k++; }
                rec_line(p, op, c, xy, c1, xy1);
                c = c1; xy = xy1;
            }
            i += k;
            continue;
        }
        if ((op >= 0x20 && op < 0x40) || (op >= 0x60 && op < 0x80) || (op >= 0xE1 && op <= 0xE6)) {
            const u32 k = need;
            uint32_t w[16];
            const u8 *bytes = mem_ptr(at, 4*k);
            if (!bytes) { rec_cmd(p, at, left); break; }
            memcpy(w, bytes, 4*k);
            GsRec *r = gr_add();
            gs_rec_from_words(r, w);
            r->src = p & 0xFFFFFF;
            if (r->kind == GR_POLY) {   /* its notes (fx_record, the GTE's own by packet) */
                r->poly.notes = (u8)gte_packet_take(at, r->poly.n, r->poly.frac, r->poly.z);
                if (!g_own_depth) r->poly.notes &= NOTE_FRACTIONS;
                else if ((r->poly.notes & NOTE_DEPTH) == NOTE_DEPTH_OWN) ++g_own_depth_polys;
                else if ((r->poly.notes & NOTE_DEPTH) == NOTE_DEPTH_ENTRY) ++g_entry_depth_polys;
            }
            i += (u32)k;
            continue;
        }
        if (op == 0x80 || op == 0x02 || op == 0xA0) {
            const u32 n = op == 0xA0 ? (gs_upload_pixels(mem_r32(at + 8)) + 1) / 2 : 0;
            if (n > left - need) { rec_cmd(p, at, left); break; }
            if (g_transfer_records) rec_transfer(p, at, op, n);
            else rec_cmd(p, at, need + n);
            i += need + n;
            continue;
        }
        if (op == 0x01 || op == 0x00 || op == 0xE0 || op == 0xE7) { rec_cmd(p, at, 1); i++; continue; }   /* (a cache clear, a NOP) */
#ifdef AC3_TEST_SCRIPT
        { static int told; if (told++ < 8) rt_log("draw records: staged packet %06X word %u %08X: not a command they know\n", p & 0xFFFFFF, i, w0); }
#endif
        rec_cmd(p, at, words - i + 1);   /* (the rest as words, to the GPU as before) */
        break;
    }
}
/* the chain from first, through its tags, to the end of the list (a packet
 * met again ends it: a loop, which the PS1's GPU would follow forever) */
u32 g_stage_truncated;
static u32 s_seen[GR_STAGE_SIZE / 4 / 32];
static void gr_decode_chain(u32 first)
{
    u32 p = first, prev = 0;
    /* Most chains touch only one or two words. Clear just those at exit. */
    u16 touched[32];
    unsigned used = 0;
    for (int guard = 0; guard < 65536; guard++) {
        const u32 o = (p - GR_STAGE_BASE) >> 2;
        if (s_seen[o >> 5] & (1u << (o & 31))) {
#ifdef AC3_TEST_SCRIPT
            { static int told; if (told++ < 8) rt_log("draw records: a staged chain from %06X loops at %06X (after %06X, tag %08X, words %08X %08X)\n", first & 0xFFFFFF, p & 0xFFFFFF, prev & 0xFFFFFF, prev ? mem_r32(prev) : 0, prev ? mem_r32(prev + 4) : 0, prev ? mem_r32(prev + 8) : 0); }
#endif
            break;
        }
        if (!s_seen[o >> 5] && used < AC3_COUNT(touched)) touched[used++] = (u16)(o >> 5);
        s_seen[o >> 5] |= 1u << (o & 31);
        const u32 tag = mem_r32(p);
        if (!mem_ptr(p, 4 + 4 * (tag >> 24))) { ++g_stage_truncated; break; }
        gr_decode_packet(p, tag >> 24);
        const u32 link = tag & 0xFFFFFF;
        if (link == 0xFFFFFF) break;
        u32 next;
        if (!gr_staged(link, &next)) {
#ifdef AC3_TEST_SCRIPT
            { static int told; if (told++ < 8) rt_log("draw records: a staged chain goes on to %06X (outside the stage): cut there\n", link); }
#endif
            break;
        }
        prev = p;
        p = next;
    }
    if (used == AC3_COUNT(touched)) memset(s_seen, 0, sizeof s_seen);
    else while (used) s_seen[touched[--used]] = 0;
}
void gr_stage_close(u32 cursor)
{
    for (int k = 0; k < s_nstaged; k++) {
        const u32 start = gr_pos();
        gr_decode_chain(display_staged_first(s_staged[k]));
        display_staged_done(s_staged[k], start);
    }
#ifdef AC3_TEST_SCRIPT
    if (cursor - GR_STAGE_BASE > GR_STAGE_SIZE) rt_log("draw records: the stage overflowed (%08X)\n", cursor);
    {   static u32 most, closes;
        if (cursor - GR_STAGE_BASE > most && cursor - GR_STAGE_BASE <= GR_STAGE_SIZE) most = cursor - GR_STAGE_BASE;
        if (!(++closes % 600)) rt_log("draw records: stage use at most %u bytes of %u\n", most, GR_STAGE_SIZE);
    }
#endif
    s_nstaged = 0;
    s_stage_on = 0;
}
