/* Included by render_dense. Exercise the real producers against synthetic
 * retained templates, including the radar strip and the static chain. */
#include "logic/draw_records.c"
#include "logic/ports/exe_c/hud_packets.c"

int g_native_links = 1, g_ordered_queue = 1;
static uint32_t queued[GS_ORDER_MAX], count_queued;
void display_ordered_run(const uint32_t *order, uint32_t count) {
    assert(count <= GS_ORDER_MAX);
    memcpy(queued,order,count*sizeof *order);
    count_queued = count;
}
void ot_link_chain(u32 ot,u32 first,u32 last) {
    mem_w32(last,(mem_r32(last)&0xff000000u)|(mem_r32(ot)&0xffffff));
    mem_w32(ot,(mem_r32(ot)&0xff000000u)|(first&0xffffff));
}
static GsRec records[256];
static u32 nr, payload_words[255];
GsRec *gr_add(void)
{
    assert(nr < AC3_COUNT(records));
    memset(&records[nr], 0, sizeof records[nr]);
    return &records[nr++];
}
u32 gr_pos(void) { return nr; }
u32 *gr_words(u32 n, u32 *at) { assert(n <= 255); *at = 0; return payload_words; }
int32_t display_link_staged(u32 node, u32 first, u32 last) { return node ? 7 : -1; }
void display_staged_done(int32_t link, u32 start) { assert(link == 7 && start < nr); }

static void record_tests(void)
{
    const u32 t = 0x80140000, c = t + 0x1000;
    const u8 ops[] = {0x2a,0x32,0x2e,0x42,0x52,0x5e,0x66,0x66};
    mem_w32(t, 1u<<24);
    mem_w32(t+4, 0xe1000236u);
    for (u32 i = 0; i < AC3_COUNT(groups); ++i) {
        const HudGroup g = groups[i];
        mem_w32(c+8+4*i, 1);
        mem_w32(t+g.offset, (g.stride/4u-1)<<24);
        mem_w32(t+g.offset+4, (u32)ops[i]<<24);
    }
    const u32 strip = t+2168;
    for (u32 i = 0; i < 4; ++i) mem_w32(strip+8+i*8, 41+i);
    mem_w32(strip+36, 0x55555555);
    assert(!hud_run(0,t,c,0) && !nr);
    assert(hud_run(1,t,c,0) && nr == 11);
    assert(records[0].kind == GR_STATE && records[1].src == (t+2368)%MEM_RAM_SIZE);
    for (u32 i = 0; i < 3; ++i) {
        const GsLine *l = &records[3+i].line;
        assert(l->op == 0x56 && l->xy[0] == 41+i && l->xy[1] == 42+i);
    }
    assert(records[10].poly.op == 0x2a);
    for (u32 i = 0; i < 4; ++i) {
        u32 b = t + 2388 + 32*i;
        mem_w32(b, (7u<<24) | ((b+32)&0xffffff));
        mem_w32(b+4, 0x26000000);
    }
    assert(hud_run(1,t,0,1) && nr == 15);
    assert((mem_r32(t+2388)&0xffffff) == ((t+2420)&0xffffff));
    mem_w32(strip+36, 0);
    assert(!hud_run(1,t,c,0) && nr == 15);
    const u32 ot=c+128;
    g_native_links=0;
    mem_w32(ot,0x33abcde);
    assert(hud_run(ot,t,c,0) && count_queued==9 && nr==15);
    assert(mem_r32(ot)==((3u<<24)|(t&0xffffff)));
    for(unsigned i=1;i<9;i++){
        assert(queued[i]==t+groups[8-i].offset);
        assert((mem_r32(queued[i-1])&0xffffff)==(queued[i]&0xffffff));
    }
    assert((mem_r32(queued[8])&0xffffff)==0x3abcde);
    assert(hud_run(ot,t,0,1) && count_queued==4 && nr==15);
    assert((mem_r32(t+2484)&0xffffff)==(t&0xffffff));
    assert((mem_r32(t+2388)&0xffffff)==((t+2420)&0xffffff));
    g_native_links=1;
    const u32 p = gr_stage_open();
    mem_w32(p, (5u<<24) | (p&0xffffff)); /* self-loop */
    mem_w32(p+4, 0xa0000000);
    mem_w32(p+8, 17);
    mem_w32(p+12, 0x10003);
    mem_w32(p+16, 0x321);
    mem_w32(p+20, 0x777);
    for (int i = 0; i < 2; ++i) gr_decode_chain(p);
    assert(nr == 17 && records[16].kind == GR_UPLOAD && payload_words[1] == 0x777);
    mem_w32(p+12, 0);
    gr_decode_chain(p);
    assert(nr == 18 && records[17].kind == GR_CMD && records[17].cmd.n == 5);
    assert(!mem_ptr(p, ~0u) && !mem_ptr(t, ~0u));
    const u32 last = GR_STAGE_BASE+GR_STAGE_SIZE-4;
    mem_w32(last, 0xffffffffu);
    gr_decode_chain(last);
    assert(g_stage_truncated == 1 && nr == 18);
    s_stage_on = 0;
}
