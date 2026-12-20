/* Link the real logical field clock to the shadow sampler on the host.
 * gcc -O2 -DAC3_NATIVE_PS2 -DAC3_TEST_SCRIPT -ffunction-sections -fdata-sections \
 * -Igame -Igame/include tools/tests/render_clock.c game/core/mem.c game/platform/machine.c \
 * -Wl,--gc-sections -o /tmp/clock && /tmp/clock
 */
#include <assert.h>
#include "logic/smooth.c"
#include "platform/machine.h"
#include "platform/ps2/hardware_stats.h"
struct hardware_stats hw_stats;
PictureBudget flight_budget = {.eligible=1};
u32 g_map_generation;
static u8 ram[MEM_RAM_SIZE], expected[MEM_RAM_SIZE],scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram=ram,*g_mem_scratch=scratch;
/* No native link table in this isolated clock/pose fixture. */
int g_nl_watch;
void nl_watch_write(u32 a,u32 v){abort();}
u32 mem_slow_read(u32 a,u32 n){abort();}
void mem_slow_write(u32 a,u32 v,u32 n){abort();}
unsigned cd,spu,blanks,debt;
void dev_cd_tick(void){cd++;if(debt)debt--;}
int dev_cd_debt_frames(void){return debt;}
void dev_spu_pump(void){spu++;}
void blank(u32 f){assert(f==blanks);blanks++;}
void psx_cd_catch_up(int);
int main(void){
 const u32 w=0x80010000,v=w+2048,sc=w+8192;
 mem_w16(G_SIN_COS+8192,16384);
 psx_machine_init();g_psx.on_vblank=blank;
 mem_w32(G_WORLD,w);mem_w32(G_SCENE,sc);mem_w32(w+40,v);
 for(u32 i=0;i<1800;i++){
   mem_w32(w+12,i);mem_w32(v+4,i*20);
   memcpy(expected,ram,sizeof ram);
   smooth_capture(0x80033EF0u);
   assert(psx_vsync(1)==0);
   assert(psx_vsync(2)==526);
   assert(!memcmp(expected,ram,sizeof ram));
   assert(g_shadow_real==i+1 && g_shadow_mid==i);
 }
 assert(blanks==3600 && spu==3600 && cd==3600 && hw_stats.paced_fields==3600);
 debt=3;assert(psx_vsync(1)==789);
 assert(hw_stats.debt_fields==3 && cd==3603 && spu==3603 && blanks==3603);
 psx_cd_catch_up(7);
 assert(hw_stats.extra_cd_ticks==7 && cd==3610 && spu==3603 && blanks==3603);
 mem_w32(w+12,1800);smooth_capture(0x80033EF0u);assert(!smooth_ready());
 /* Both field and world counters wrap. An interrupted pair must be dropped. */
 smooth_reset();
 g_psx.field=g_psx.vsync_ref=blanks=0xfffffffeu;
 mem_w32(w+12,0xffffffffu);smooth_capture(0x80033EF0u);
 psx_vsync(2);assert(!blanks);
 mem_w32(w+12,0);smooth_capture(0x80033EF0u);
 assert(smooth_ready());psx_vsync(0);
 smooth_reset();psx_vsync(0);
 assert(g_shadow_mid==1800 && g_shadow_real==1801);
 /* Under pressure consume only the endpoint, once. */
 mem_w32(w+12,1);smooth_capture(0x80033EF0u);psx_vsync(2);
 flight_budget.eligible=0;
 mem_w32(w+12,2);smooth_capture(0x80033EF0u);assert(smooth_ready());
 const u32 lost=g_shadow_dropped;
 psx_vsync(2);
 assert(g_shadow_mid==1800 && g_shadow_real==1803 && g_shadow_dropped==lost+1);
 printf("total midpoints %u real %u debt %u extra %u\n",g_shadow_mid,g_shadow_real,hw_stats.debt_fields,hw_stats.extra_cd_ticks);
}
