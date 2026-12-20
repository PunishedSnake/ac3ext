/* Capture-only flight regression. From the repository root:
 * gcc -O2 -DAC3_TEST_SCRIPT -ffunction-sections -fdata-sections -Igame -Igame/include \
 * tools/tests/render_poses.c game/core/mem.c -Wl,--gc-sections -o /tmp/poses && /tmp/poses
 */
#include <assert.h>
#include "logic/smooth.c"
u32 g_map_generation, clock_field;
u32 psx_field_count(void){return clock_field;}
static u8 ram[MEM_RAM_SIZE], expected[MEM_RAM_SIZE],scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram=ram,*g_mem_scratch=scratch;
/* No native link table in this isolated clock/pose fixture. */
int g_nl_watch;
void nl_watch_write(u32 a,u32 v){abort();}
u32 mem_slow_read(u32 a,u32 n){abort();}
void mem_slow_write(u32 a,u32 v,u32 n){abort();}
int main(void){
 const u32 w=0x80010000,v=w+2048,e=w+4096,sc=w+8192,t=w+12288,we=w+16384;
 mem_w16(G_SIN_COS+8192,16384);
 mem_w32(G_WORLD,w);mem_w32(G_SCENE,sc);mem_w32(G_SLOTS,t);mem_w32(t,e);mem_w16(e,0x4000);
 mem_w32(w+40,v);mem_w32(v+80,1);mem_w32(v+52,e+8);mem_w32(G_WEAPONS,we);mem_w32(we+5448,1);
 const u32 pool=0x80040000; mem_w32(G_TRAILS,pool);mem_w32(pool,1);mem_w32(pool+4,1);mem_w32(pool+74020,1);mem_w32(pool+74024,1);
 for(unsigned i=0;i<1000;i++){
   mem_w32(w+12,i);mem_w32(e+8,i*100);mem_w32(we+228,i*10);mem_w32(v+4,i*20);
   mem_w32(pool+268,12*i);mem_w32(pool+74020+268,24*i);
   memcpy(expected,ram,sizeof ram);
   smooth_capture(0x80033EF0u);
   if(i) {
     assert(shadow_next(clock_field)==&midpoint);
     assert(midpoint.tick==i && midpoint.world==w);
     assert(midpoint.view_basis.m[0][0]==1 && midpoint.player_valid);
     assert(midpoint.player_basis.m[2][2]==1);
     transform_points(&visual_points,&midpoint);
     assert(visual_points.active[0]==1 && visual_points.active[1]==0 && visual_points.active[2]==1);
     assert(visual_points.xyz[0][0]*4096==80*i-40);
     assert(visual_points.xyz[64][0]*4096==5-(int)i*10);
   }
   assert(!shadow_next(clock_field));
   assert(shadow_next(clock_field+1)==&history[newest]);
   assert(!shadow_next(clock_field+1));
   clock_field+=2;
   assert(!memcmp(expected,ram,sizeof ram));
   if(i){assert(smooth_ready()&&midpoint.bodies[0].xyz[0]==i*100-50);
   assert(midpoint.weapons[0].xyz[0]==i*10-5&&midpoint.camera.xyz[0]==i*20-10);}
 }
 assert(g_pose_trails==1998);assert(midpoint.trails[0].xyz[0][0]==11982);assert(midpoint.trails[32].xyz[0][0]==23964);
 assert(g_pose_pairs==999&&g_pose_objects==1998);
 mem_w32(w+12,1000);
 mem_w32(e+4,42); /* same slot, new model */
 mem_w32(pool+4,5); /* skip several samples */
 smooth_capture(0x80033EF0u);
 assert(smooth_ready() && !midpoint.bodies[0].identity);
 assert(!midpoint.trails[0].ring && !midpoint.trails[32].ring);
 assert(shadow_next(clock_field+1)==&history[newest] && g_shadow_dropped==1);
 clock_field+=2;
 mem_w32(w+12,1001);mem_w32(v+80,2);smooth_capture(0x80033EF0u);assert(!smooth_ready());
 assert(!shadow_next(clock_field));smooth_shadow_field(clock_field+1);
 assert(g_shadow_real==1);
 clock_field+=3;mem_w32(w+12,1002);smooth_capture(0x80033EF0u);
 assert(!smooth_ready());smooth_shadow_field(clock_field+1);
 clock_field+=2;mem_w32(w+12,1003);smooth_capture(0x80033EF0u);
 assert(smooth_ready());smooth_shadow_field(clock_field);assert(g_shadow_mid==1);
 mem_w32(sc,0x20000000);smooth_capture(0x80033EF0u);assert(!smooth_ready());
 Basis b;
 /* A half turn about Y. Antipodal quaternions represent one orientation. */
 assert(visual_basis(&b,(Orientation){0,0,0,1},(Orientation){0,1,0,0}));
 assert(b.m[0][2]==1 && b.m[2][0]==-1);
 assert(visual_basis(&b,(Orientation){0,1,0,0},(Orientation){0,-1,0,0}));
 assert(b.m[0][0]==-1 && b.m[2][2]==-1);
 mem_w16(G_SIN_COS+4096,11585);mem_w16(G_SIN_COS+12288,11585);
 RenderPose up={.rot={4096,0,0}};
 Orientation q=orientation(&up);
 assert(visual_basis(&b,q,q) && b.m[1][2]<-0.999f && b.m[2][1]>0.999f);
 puts("1000 RAM checks, trail discontinuities and model changes passed");
}
