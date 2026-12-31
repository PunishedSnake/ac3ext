/* A fully unlocked simulator, including IDs above signed-byte range. */
#include <assert.h>
#include "logic/planes.h"
#include "logic/skins.h"
#include "logic/settings.h"
static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
struct ac3_state g_ac3 = {.sp=0x801ff000};
int g_setting[SETTING_COUNT];
void ot_watch_write(u32 a, u32 v) { abort(); }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
static u32 next = 0x80040000;
u32 mem_alloc(u32 n) { u32 at = next; next += n; return at; }
bool jailbroken(void) { return false; }
u32 planes(void) { return IMPORT_LIMIT; }
const Plane *plane(s32 id)
{
    static const Plane p = {.like=36};
    return id >= PLANE_FIRST && id < SKIN_FIRST ? &p : NULL;
}
static const Ace reward = {.plane=1};
u32 aces(void) { return ACE_LIMIT; }
const Ace *ace(u32 k) { return k < ACE_LIMIT ? &reward : NULL; }
bool ace_beaten(u32 k) { return k < ACE_LIMIT; }
u32 unit_models(void) { return 1; }

int main(void)
{
    const u32 menu=0x80010000, scene=0x80012000, world=0x80015000;
    mem_w32(0x80112DC4u,menu); mem_w32(G_SCENE,scene); mem_w32(G_WORLD,world);
    mem_w32(scene+0x96C,16);
    g_setting[SET_RESEARCH_SIMULATOR]=1;
    for (u32 k=0x260;k<0x300;k+=4) mem_w32(menu+k,0xdeadbeef);
    const u32 n=o2x_hangar_list();
    assert(n==35+ACE_LIMIT+IMPORT_LIMIT);
    bool seen[256]={0};
    for (u32 i=0;i<n;++i) {
        const s32 id=o2x_hangar_id(i);
        assert(id>0 && id<=ROSTER_LIMIT && !seen[id]);
        seen[id]=true;
        if (i<64) assert(mem_r16(menu+0x1e0+2*i)==o2x_hangar_base(i));
    }
    assert(seen[223] && !seen[24] && !o2x_hangar_id(n));
    for (u32 k=0x260;k<0x300;k+=4) assert(mem_r32(menu+k)==0xdeadbeef);
    assert(o2x_hangar_id(n-1)==159 && o2x_hangar_base(n-1)==36);
    mem_w16(menu+0x262,n); mem_w32(menu+0xc0,n-1);
    assert(o2x_hangar_step(8) && !mem_r32(menu+0xc0));
    o2x_hangar_only(24);
    assert(o2x_hangar_id(0)==24 && !o2x_hangar_id(1));
    assert(!o2x_hangar_step(8));

    mem_w32(scene+0x96C,0);
    const u32 story=0x80111784u;
    mem_w8(story+4,255); mem_w8(story+5,36); mem_w8(story+6,200); mem_w8(story+12,3);
    assert(o2_aircraft_count(60,0)==7 && o2_aircraft_id(60,0)==36);
    u8 ids[7]; assert(o2_story_aircraft(0,ids)==1 && ids[0]==36);
    o2_aircraft_unlock_mission(0);
    assert(mem_r8(scene+0x974+36)==1 && !mem_r8(scene+0x974+200) && !mem_r8(scene+0x974+3));
    assert(!o2_panel_scene_alloc());
    const u32 table=mem_r32(world+0x250);
    for (u32 k=0;k<64;++k) {
        const u32 entry=mem_r32(table+4*k);
        assert(entry==table+256+28*k && entry+28<=next);
        mem_w32(entry,k);
    }
    for (u32 k=0;k<64;++k) assert(mem_r32(mem_r32(table+4*k))==k);
}
