/* Clip through the actual GS coordinate guard and compare the surviving
 * vertices with native submission, including the ground-object offset. */
#include <assert.h>
#include <string.h>
#include "../../runtime/src/gs/gs_depth.h"
#include "../../runtime/src/gs/gs_cut.c"

int main(void)
{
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
