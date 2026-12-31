/* Model tables retry only at a load boundary. */
#include <assert.h>
#include "logic/planes.h"
#include "logic/own_mission.h"
static int opens;
void rt_log(const char *fmt, ...) {}
FILE *storage_open_mode(const char *name, const char *mode)
{
    if (++opens <= 2) return NULL;
    FILE *f = tmpfile();
    unsigned head[] = {name[0]=='U' ? 0x55334341u : 0x50334341u,1,1,0};
    Plane item = {.like = 1};
    UnitModel unit = {.details=1,.squares=1,.palettes=1,.model_size=32};
    if (name[0]=='U') memcpy(&item,&unit,sizeof unit);
    assert(f && fwrite(head,sizeof head,1,f) && fwrite(&item,sizeof item,1,f));
    rewind(f);
    return f;
}
int main(void)
{
    assert(!planes() && !unit_models() && !planes() && !unit_models() && opens==2);
    planes_retry(); unit_models_retry();
    assert(planes()==1 && unit_models()==1);
    planes_retry(); unit_models_retry();
    assert(planes()==1 && unit_models()==1 && opens==4);
    UnitModel m = {.squares=4,.palettes=8};
    assert(unit_texture_valid(&m));
    assert(!unit_record_valid(&m));
    m.details=4; m.model_size=128;
    for (int i=0;i<4;i++) m.detail_at[i]=32*i;
    assert(unit_record_valid(&m));
    m.details=5;
    assert(!unit_record_valid(&m));
    m.details=4; m.detail_at[3]=128;
    assert(!unit_record_valid(&m));
    m.palettes=0;
    assert(!unit_texture_valid(&m));
    m.palettes=9;
    assert(!unit_texture_valid(&m));
    m.palettes=1; m.squares=2;
    assert(!unit_texture_valid(&m));
}
