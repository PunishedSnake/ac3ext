/* Exercise translated C against a synthetic guest memory image. */
#include <assert.h>
#include "logic/replay_ring.h"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
struct ac3_state g_ac3 = {.sp=0x801ff000};
int g_seat, g_smooth_now;
void ot_watch_write(u32 a, u32 v) { abort(); }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
u64 udivdi3(u64 a, u64 b) { return a/b; }
static unsigned tiles;
u32 tile_set(u32 x,u32 z,s32 tile) { assert(x==3 && z==5 && tile==7); ++tiles; return 0; }

static void playback(void)
{
    const u32 r=0x80010000, start=r+0x3000, end=start+16;
    mem_w32(0x800BD0B8u,r);
    mem_w32(r,1); mem_w32(r+4,start); mem_w32(r+8,end); mem_w32(r+16,start);
    mem_w32(start,0x42u | (7u<<23)); mem_w32(start+4,0x0503);
    mem_w32(start+8,1);
    replay_tiles(1); assert(tiles==1);
    /* Last record extends into the reserved tail, then the end tag wraps. */
    mem_w32(r+16,end-4); mem_w32(end-4,mem_r32(start)); mem_w32(end,0x0503);
    mem_w32(start,1); replay_tiles(1); assert(tiles==2);
    mem_w32(r+16,start);
    for (u32 p=start;p<end;p+=4) mem_w32(p,0x71);
    replay_tiles(1); assert(tiles==2);   /* no terminator */
    mem_w32(start,0); replay_tiles(1);
    recorder_drop(1); assert(mem_r32(r+16)==start+4 && mem_r32(r)==1);
    mem_w32(start+4,1); recorder_drop(1); assert(!mem_r32(r));
    const u32 wp=0x80020000;
    mem_w32(G_WEAPONS,wp);
    missile_replay_show(31,2,r);
    assert(mem_r32(wp+0x1548)==0x80000000u);
    missile_replay_show(32,3,r); missile_replay_hide(63);
    assert(mem_r32(wp+0x1548)==0x80000000u && !mem_r8(wp+200+164*32+0x34));
}

static void messages(void)
{
    const u32 st=0x80022000, line=st+512, s=line+32, fmt=s+1024, buf=fmt+64;
    mem_w32(0x800BCFECu,st); mem_w32(line+4,s);
    mem_w32(st+264,0xdeadbeef);
    for (u32 i=0;i<600;++i) mem_w8(s+i,'A');
    message_layout(line);
    assert(mem_r32(st+272)==32 && mem_r32(st+264)==0xdeadbeef);
    mem_w8(fmt,'%'); mem_w8(fmt+1,'s'); mem_w32(line,s);
    mem_w32(buf+512,0xdeadbeef);
    assert(lib_vsprintf(buf,fmt,line)==511 && !mem_r8(buf+511));
    assert(mem_r32(buf+512)==0xdeadbeef);
    mem_w8(s+4,0);
    assert(lib_vsprintf(buf,fmt,line)==4 && mem_r32(buf)==0x41414141 && !mem_r8(buf+4));
    mem_w8(fmt+1,'*'); mem_w8(fmt+2,'s'); mem_w32(line,0x80000000u);
    assert(lib_vsprintf(buf,fmt,line)==511 && mem_r32(buf+512)==0xdeadbeef);
    const u32 scene=0x80028000;
    mem_w32(G_SCENE,scene); mem_w8(scene+0xc1d,255); mem_w8(scene+0xc1e,1);
    t1_ranks(buf); assert(mem_r8(buf)==1 && mem_r8(buf+51)==5);
}

static void sequence(void)
{
    const u32 seq=0x80030000, source=seq+0x1000, name=seq+0x2000;
    mem_w32(0x80112E04u,seq); mem_w32(0x80112E08u,source);
    mem_w8(source+10,65);
    for (u32 i=0;i<60;++i) mem_w8(name+i,'B');
    for (u32 i=0;i<65;++i) {
        mem_w8(source+0x390+8*i,i%9);
        mem_w32(0x8010E560u+4*(i%9),name);
    }
    mem_w32(seq+0x270,0xdeadbeef);
    assert(o2_sequence_events() && !o2_sequence_events());
    assert(mem_r8(seq+1)==64 && mem_r8(seq+0x3d0)==8);
    assert(mem_r32(seq+0x270)==0xdeadbeef);
    for (u32 i=0;i<8;++i) {
        const u32 row=seq+0x110+44*i;
        assert(mem_r8(row+38)=='B' && !mem_r8(row+39) && mem_r8(row+40)==i);
        assert(mem_r8(row+41)==(i ? 7 : 8));
    }
}

int main(void)
{
    playback(); messages(); sequence();
    assert(voice_start(1,24)==255 && voice_start(255,1)==255);
    assert(pair_add(64,1)==255 && pair_add(1,64)==255);
    assert(trail_a_push(-2,0)==-1 && trail_b_push(32,0)==-1);
    assert(trail_a_replace(32,0)==-1 && trail_b_replace(-1,0)==-1);
    assert(g_ac3.sp==0x801ff000);
}
