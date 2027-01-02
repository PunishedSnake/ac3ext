/* Clip through the actual GS coordinate guard and compare the surviving
 * vertices with native submission, including the ground-object offset. */
#include <assert.h>
#include <string.h>
#include "../../runtime/src/gs/gs_depth.h"
#include "../../runtime/src/gs/gs_cut.c"

static void materials(void)
{
    for (unsigned op=0x20;op<=0x3f;op++) for (unsigned page=0;page<=511;page++) {
        const unsigned m=layer_material(op,page,MAT_DEPTH);
        assert(!!(m & MAT_ADDITIVE)==!!((op & 2) && (page & 32)));
        assert(!!(m & MAT_CUTOUT)==!!(op & 4));
        assert(!!(m & MAT_WRITE)==!(op & 2));
        assert(!!(m & MAT_ORDERED)==!!((op & 2) || ((op & 4) && (page & 256))));
        assert(!!(m & MAT_BATCH)==!(m & MAT_ORDERED));
        assert(layer_depth_mode(layer_material(op,page,0))==0);
    }
    const unsigned stop[]={MAT_APPROX,MAT_FB_MASK,MAT_SAMPLE,MAT_PALETTE_CHANGE,MAT_FADE,MAT_ORDERED};
    for (unsigned i=0;i<sizeof stop/sizeof *stop;i++) {
        const unsigned m=layer_material(0x24,0,MAT_DEPTH|stop[i]);
        assert(!(m & MAT_BATCH) && (m & MAT_ORDERED));
        assert(layer_depth_mode(m)==((stop[i] & MAT_APPROX) ? 2 : 1));
    }
}

static unsigned rng=123;
static float coord(void)
{
    rng=rng*1664525u+1013904223u;
    return (float)((int)(rng%110000)-21000);
}

static void compare_cut(const CutCorner *in,int part,int flat,int reuse)
{
    CutCorner actual[CUT_CORNERS], ref[CUT_CORNERS];
    memcpy(ref,in,3*sizeof *in);
    int n=triangle_cut(ref);
    assert(n==effect_cut(actual,in,part,flat,reuse));
    assert(!memcmp(ref,actual,n*sizeof *actual));
}

static void reuse_fans(void)
{
    for (int j=0;j<4096;j++) {
        CutCorner in[4];
        int flat=j&1;
        for (int i=0;i<4;i++) {
            float x=coord(),y=coord(),r=flat ? 127 : i+1;
            in[i]=(CutCorner){{x,y},{r,32,55},1,2,3,4};
        }
        for (int t=0;t<2;t++) compare_cut(in+t,t,flat,1);
        unsigned hits=g_cut_hits, probes=g_cut_tests;
        if (flat) for (int i=0;i<4;i++) in[i].rgb[1]=151;
        for (int t=0;t<2;t++) compare_cut(in+t,t,flat,1);
        assert(g_cut_hits==hits+2 && g_cut_tests==probes+2);
        in[1].u++; compare_cut(in,0,flat,1);
        in[2].v++; compare_cut(in,0,flat,1);
        in[0].q++; compare_cut(in,0,flat,1);
        in[0].depth++; compare_cut(in,0,flat,1);
        in[1].at[0]++; compare_cut(in,0,flat,1);
        if (!flat) { in[0].rgb[1]++; compare_cut(in,0,flat,1); }
        assert(g_cut_hits==hits+2);
        probes=g_cut_tests;
        compare_cut(in,0,flat,0);
        assert(g_cut_tests==probes);
    }
}

int main(void)
{
    /* Clip at exactly 25% of the segment, including a descending Z. */
    float line_at[2][2] = {{0, 40}, {64, 40}}, line_rgb[2][3] = {{0}, {128}};
    uint32_t line_z[2] = {600, 200};
    assert(line_cut(line_at, line_rgb, line_z));
    assert(line_at[0][0] == CUT_LOW && line_rgb[0][0] == 32);
    assert(line_z[0] == 500 && line_z[1] == 200);
    materials();
    reuse_fans();
    assert(layer_zmode(0,0)==0 && layer_zmode(0,1)==0);
    assert(layer_zmode(1,0)==1 && layer_zmode(1,1)==2);
    for (unsigned shift=0;shift<16;shift++)
        for (unsigned vz=1;vz<=65535;vz++) {
            const unsigned flags=shift|ZS_STANDS;
            const unsigned plain=zval_model(vz,shift), standing=zval_model(vz,flags);
            assert(standing>=plain && standing<=65535);
            assert(cut_z_out(cut_z_in(vz,flags,1),flags,1)==standing);
            assert(cut_z_out(cut_z_in(vz,shift,1),shift,1)==plain);
        }
    for (int side=0;side<2;side++) {
        const float edge=side ? CUT_HIGH : CUT_LOW, delta=side ? -64 : 64;
        const unsigned zs=ZS_STANDS|1, za=zval_model(4000,zs), zb=zval_model(5000,zs);
        CutCorner c[CUT_CORNERS]={0};
        for (int i=0;i<3;i++) {
            c[i].at[0]=edge+(i ? delta : -delta);
            c[i].at[1]=1000+i*10;
            c[i].depth=cut_z_in(i ? 5000 : 4000,zs,1);
        }
        const int n=triangle_cut(c);
        assert(n==4);
        for (int i=0;i<n;++i)
            assert(cut_z_out(c[i].depth,zs,1)==(c[i].at[0]==edge ? (za+zb)/2 : zb));
    }
    assert(cut_z_out(cut_z_in(4096,ZS_STANDS,0),ZS_STANDS,0)==zval_sz(4096));
    return 0;
}
