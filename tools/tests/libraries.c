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
    Plane item = {0};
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
    m.palettes=0;
    assert(!unit_texture_valid(&m));
    m.palettes=9;
    assert(!unit_texture_valid(&m));
    m.palettes=1; m.squares=2;
    assert(!unit_texture_valid(&m));
}
