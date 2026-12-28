/* Project two banks through the real spray and sprite producers. The
 * optional centre depth must leave every emitted packet word intact. */
#include <assert.h>
#include <string.h>
#include "logic/ports/exe_c/particle_projection.c"
#include "logic/ports/exe_c/particle_sprites.c"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
struct ac3_state g_ac3;
s32 g_view_squeeze = 65536, g_haze_shift;
int g_smooth_half;
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
void unported(u32 addr, const char *what) { abort(); }
static GsRec rec[128];
static u32 used, slots[64], links;
GsRec *gr_add(void) { assert(used < 128); return rec + used++; }
u32 gr_pos(void) { return used; }
int display_link_records(u32 node, u32 start)
{
    assert(links<64 && rec[start].kind==GR_POLY);
    slots[links++]=node;
    return 1;
}

int main(void)
{
    const u32 bank=0x80010000, table=0x80020000;
    g_ac3.sp=0x801fff00;
    geom.rot[0]=geom.rot[4]=geom.rot[8]=4096;
    geom.h=296;
    mem_w32(G_WORLD,0x80040000);
    mem_w32(0x80040000+616,0x80050000);
    mem_w32(0x80050000+16,0x705020);
    mem_w32(K_SCRATCH,table);
    mem_w16(K_SCRATCH+26,64);
    for (int j=0;j<3;j++) mem_w32(bank+4*j,~0u);
    for (unsigned i=0;i<96;i++) {
        const u32 p=bank+12+28*i;
        mem_w16(p+2,100);
        mem_w32(p+12,(i&1 ? 2049 : 321)<<12);
        mem_w16(p+24,0x100 | (i&3)<<4);
        mem_w16(p+26,128);
    }
    u32 packet[64][12]={{0}}, original[64];
    for (int exact=0;exact<=1;exact++) {
        g_layer_particles=exact;
        used=links=0;
        particle_spray_draw(bank);
        assert(!g_particle_depth && links==64 && used==64);
        for (unsigned i=0;i<64;i++) {
            const GsPoly *q=&rec[i].poly;
            const unsigned sz=i&1 ? 2049 : 321;
            assert(q->notes==(NOTE_FRACTIONS | (exact ? NOTE_SPRITE_Z : 0)));
            assert(slots[i]==table+4*((sz>>3)-1));
            if (!exact) {
                gs_poly_words(q,packet[i]);
                original[i]=slots[i];
            } else {
                u32 actual[12]={0};
                gs_poly_words(q,actual);
                assert(q->z[0]==sz && slots[i]==original[i]);
                assert(!memcmp(packet[i],actual,sizeof actual));
            }
        }
    }
    assert(g_particle_exact==64 && !g_particle_fallback);
    return 0;
}
