/* Included by render_dense: the HUD's retained templates as one chain, and
 * draw records written out as PS1 packets (native_batch +16384). */
#include "logic/draw_records.c"
#include "logic/ports/exe_c/hud_packets.c"

int g_ordered_queue = 1, g_draw_list;
static uint32_t queued[GS_ORDER_MAX], count_queued;
void display_ordered_run(const uint32_t *order, uint32_t count) {
    assert(count <= GS_ORDER_MAX);
    memcpy(queued,order,count*sizeof *order);
    count_queued = count;
}
static u32 s_taken;   /* (the draw list: links taken) */
int display_link_chain(uint32_t ot, uint32_t first, uint32_t last)
{
    if (!g_draw_list) return 0;
    ++s_taken;
    mem_w32(last, mem_r32(last) | 0xffffffu);
    return 1;
}
int display_link_records(uint32_t node, uint32_t start) { return 0; }
void ot_link_chain(u32 ot,u32 first,u32 last) {
    if (display_link_chain(ot, first, last)) return;
    mem_w32(last,(mem_r32(last)&0xff000000u)|(mem_r32(ot)&0xffffff));
    mem_w32(ot,(mem_r32(ot)&0xff000000u)|(first&0xffffff));
}
static GsRec records[256];
static u32 nr;
static uint32_t payload_words[256], np;
GsRec *gr_add(void) { assert(nr < AC3_COUNT(records)); memset(&records[nr], 0xCD, sizeof records[nr]); return &records[nr++]; }
uint32_t gr_pos(void) { return nr; }
GsRec *gr_at(uint32_t n) { assert(n < nr); return &records[n]; }
void gr_drop(uint32_t n) { nr = n; }
uint32_t *gr_words(uint32_t n, uint32_t *at) { assert(np + n <= 256); *at = np; np += n; return payload_words + *at; }
const uint32_t *gr_words_at(uint32_t at, uint32_t n) { return at + n <= 256 ? payload_words + at : NULL; }

/* The records of a run as packets, linked before what the entry had, their
 * words those the GPU's parser takes back as the same records */
static void packets_of_records(void)
{
    const u32 ot = 0x80150000u, at = 0x80151000u;
    mem_w32(ot, 0x00123456u);
    const u32 run = gr_pos();
    GsPoly *q = dr_poly(0x3E112233u);
    dr_rgb4(q, 0xFF445566u, 0x778899u, 0xAABBCCu); dr_xy4(q, 1, 2, 3, 4); dr_tex(q, 0x4ED60102u, 0x00390304u, 0x0506u, 0x0708u);
    dr_xy3(dr_poly(0x20010203u), 5, 6, 7);
    GsRect *t = dr_rect(0x64030201u, 8, 0x00F00140u); t->uv = 0x1234; t->clut = 0x4ED6;
    dr_line(0x52060504u, 9, 0x0A0B0Cu, 10);
    dr_state(0xE1000220u);
    dr_copy(11, 12, 0x00010002u);
    uint32_t *w = dr_upload(13, 0x00010003u); w[0] = 0x22221111u; w[1] = 0x33333333u;
    GsRec *dots = dr_dots();
    for (u32 i = 0; i < 9; ++i) dr_dot(dots, 0x68000000u | i, 100 + i);
    GsRec copy[3]; memcpy(copy, &records[run], sizeof copy);
    const u32 end = dr_link(ot, run, at);
    static const u32 want[] = {
        12, 0x3E112233, 1, 0x4ED60102, 0x445566, 2, 0x00390304, 0x778899, 3, 0x0506, 0xAABBCC, 4, 0x0708,
        4, 0x20010203, 5, 6, 7, 4, 0x64030201, 8, 0x4ED61234, 0x00F00140, 4, 0x52060504, 9, 0x0A0B0C, 10,
        1, 0xE1000220, 4, 0x80000000, 11, 12, 0x00010002, 5, 0xA0000000, 13, 0x00010003, 0x22221111, 0x33333333,
        14, 0x68000000, 100, 0x68000001, 101, 0x68000002, 102, 0x68000003, 103, 0x68000004, 104, 0x68000005, 105, 0x68000006, 106,
        4, 0x68000007, 107, 0x68000008, 108 };
    assert(nr == run && end == at + sizeof want && (mem_r32(ot) & 0xFFFFFFu) == (at & 0xFFFFFFu));
    for (u32 i = 0, tag = 0; i < AC3_COUNT(want); ++i) {
        const u32 got = mem_r32(at + 4 * i);
        if (i != tag) { assert(got == want[i]); continue; }
        tag += want[i] + 1;
        assert(got >> 24 == want[i] && (got & 0xFFFFFFu) == (tag < AC3_COUNT(want) ? (at + 4 * tag) & 0xFFFFFFu : 0x123456u));
    }
    uint32_t words[12];
    for (u32 i = 0, p = at + 4; i < 3; p += 4 * (mem_r32(p - 4) >> 24) + 4, ++i) {
        GsRec back;
        for (u32 k = 0; k < 12; ++k) words[k] = mem_r32(p + 4 * k);
        assert(gs_rec_from_words(&back, words) && gs_rec_same(&back, &copy[i]));
    }
    assert(dr_link(ot, gr_pos(), end) == end);   /* (nothing: no link) */
}

static void record_tests(void)
{
    const u32 t = 0x80140000, c = t + 0x1000, ot = c + 128;
    mem_w32(t, 1u<<24);
    mem_w32(t+4, 0xe1000236u);
    for (u32 i = 0; i < AC3_COUNT(groups); ++i) {
        const HudGroup g = groups[i];
        mem_w32(c+8+4*i, 1);
        mem_w32(t+g.offset, (g.stride/4u-1)<<24);
    }
    for (u32 i = 0; i < 4; ++i) {
        u32 b = t + 2388 + 32*i;
        mem_w32(b, (7u<<24) | ((b+32)&0xffffff));
        mem_w32(b+4, 0x26000000);
    }
    for (g_draw_list = 0; g_draw_list < 2; ++g_draw_list) {
        count_queued = 0;
        mem_w32(ot,0x33abcde);
        assert(hud_run(ot,t,c,0) && count_queued==(g_draw_list ? 0 : 9));
        assert(mem_r32(ot)==(g_draw_list ? 0x33abcde : ((3u<<24)|(t&0xffffff))));
        u32 at = t;
        for(unsigned i=1;i<9;i++){
            const u32 next = t+groups[8-i].offset;
            assert(g_draw_list || queued[i]==next);
            assert((mem_r32(at)&0xffffff)==(next&0xffffff));
            at = next;
        }
        assert((mem_r32(at)&0xffffff)==(g_draw_list ? 0xffffff : 0x3abcde));
        assert(hud_run(ot,t,0,1) && count_queued==(g_draw_list ? 0 : 4));
        assert((mem_r32(t+2484)&0xffffff)==(g_draw_list ? 0xffffff : (t&0xffffff)));
        assert((mem_r32(t+2388)&0xffffff)==((t+2420)&0xffffff));
        mem_w32(c+8+4*3, 65);                     /* more than the templates there are */
        assert(!hud_run(ot,t,c,0));
        mem_w32(c+8+4*3, 1);
    }
    assert(s_taken == 2 && g_hud_runs == 4 && g_hud_fallback == 2);
    g_draw_list = 0;
    g_ordered_queue = 0;
    assert(!hud_run(ot,t,c,0));
    g_ordered_queue = 1;
    packets_of_records();
    assert(!mem_ptr(t, ~0u));
}
